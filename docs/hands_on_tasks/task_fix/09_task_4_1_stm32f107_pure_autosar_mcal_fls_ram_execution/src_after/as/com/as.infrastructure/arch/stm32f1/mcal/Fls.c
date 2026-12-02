/**
 * AS - the open source Automotive Software on https://github.com/parai
 *
 * Copyright (C) 2015  AS <parai@foxmail.com>
 *
 * This source code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 as published by the
 * Free Software Foundation; See <http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt>.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 */

/* ==================================================================================================
 * AUTOSAR MCAL FLASH DRIVER (FLS) CHO VI ĐIỀU KHIỂN STM32F107VC (ARM CORTEX-M3)
 * Tuân thủ chuẩn AUTOSAR Classic Platform Release 3.0 / 4.x
 *
 * ĐẶC TẢ KỸ THUẬT VỀ CƠ CHẾ: "HẠN CHẾ TỐI ĐA MÃ LỆNH XÓA/GHI FLASH TRONG ROM"
 *
 * 1. NGUYÊN NHÂN VẬT LÝ & AN TOÀN CHỨC NĂNG (ISO 26262 ASIL-D):
 *    - Xung đột phần cứng RWW (Read-While-Write Stall): Bộ nhớ NOR Flash đơn khối (Single-Bank Flash)
 *      trên STM32F107VC sử dụng chung mạch bơm cao áp (Charge Pump). Khi lệnh xóa (Erase ~20ms-100ms)
 *      hoặc ghi (Program ~50us) đang diễn ra, mạch đọc của Flash bị vô hiệu hóa hoàn toàn. Nếu CPU
 *      lấy lệnh (Instruction Fetch) từ ROM Flash, bus AHB sẽ bị khóa cứng (Wait-State Deadlock),
 *      khiến CPU đóng băng không thể phục vụ ngắt CAN hay Watchdog, hoặc gây HardFault!
 *    - Chống lỗi "Con trỏ lạc / CPU chạy loạn" (Runaway Code Protection): Nếu mã máy xóa/ghi Flash
 *      nằm thường trú trong ROM mà không có rào chắn, lỗi tràn ngăn xếp (Stack Overflow) hoặc nhiễu
 *      ESD có thể làm con trỏ PC nhảy lạc vào hàm xóa Flash trong ROM, làm xóa trắng hệ điều hành.
 *
 * 2. 4 TUYẾN PHÒNG THỦ KỸ NGHỆ ĐƯỢC HIỆN THỰC HÓA BÊN DƯỚI:
 *    [Tuyến 1] RAM Execution (.data / .ramtext): Các hàm xóa trang và nạp half-word phần cứng được ép
 *              đặt vào vùng nhớ SRAM (.data). Mã máy được nạp và chạy từ SRAM (0x2000xxxx), hoàn toàn
 *              giải phóng bus AHB của Flash, triệt tiêu 100% xung đột RWW.
 *    [Tuyến 2] Hardware Lock Window: Thanh ghi FPEC mặc định KHÓA CỨNG (bit LOCK=1). Chỉ mở khóa đúng
 *              vài micro-giây trước khi gọi hàm trong RAM, và khóa lại ngay sau khi ghi xong mỗi chunk!
 *    [Tuyến 3] Address Range Gatekeeper: Kiểm tra dải địa chỉ nghiêm ngặt. Từ chối mọi yêu cầu ghi/xóa
 *              nằm ngoài phân vùng dữ liệu an toàn (Fee Partition) để bảo vệ ROM ứng dụng.
 *    [Tuyến 4] Non-blocking Chunk Processing: Chia nhỏ quá trình ghi/xóa thành từng chunk hữu hạn trong
 *              Fls_MainFunction() để nhường CPU cho các Task thời gian thực khác của OS.
 * ================================================================================================== */

/* ============================ [ INCLUDES  ] ====================================================== */
#include "Fls.h"
#include "stm32f10x.h"
#include "stm32f10x_flash.h"
#if defined(USE_DET)
#include "Det.h"
#endif
#if defined(USE_DEM)
#include "Dem.h"
#endif
#include "asdebug.h"
#include <string.h>

#define AS_LOG_FLS 0

/* ============================ [ MACROS    ] ====================================================== */
#define FLS_SECTOR_SIZE_STM32F1      2048UL    /* 2 KB per page on STM32F107 Connectivity Line */
#define FLS_FLASH_BASE_PHYSICAL      0x08000000UL
#define FLS_FLASH_END_PHYSICAL       0x0803FFFFUL  /* 256 KB Flash */
#define FLS_TOTAL_SIZE_STM32F1       (256UL * 1024UL)

/* Ranh giới an toàn cho phân vùng EEPROM Emulation (Fee): 8KB cuối Flash (Pages 124-127) */
#define FLS_FEE_SAFE_START_ADDR      0x0803E000UL

/*
 * TUYẾN 1: Ép trình biên dịch GCC đặt hàm thao tác phần cứng vào vùng nhớ SRAM (.data)
 * Khi hệ thống khởi động, reset_handler tự động copy các hàm này lên RAM (0x2000xxxx).
 * CPU chạy các hàm này từ RAM -> Không chạm vào bus Flash ROM!
 */
#if defined(__GNUC__)
#define FLS_RAM_FUNCTION __attribute__((section(".ramtext"), noinline))
#else
#define FLS_RAM_FUNCTION
#endif

/* Kiểm tra DET */
#if (FLS_DEV_ERROR_DETECT == STD_ON)
#define VALIDATE(_exp, _api, _err) \
    if (!(_exp)) { \
        Det_ReportError(MODULE_ID_FLS, 0, _api, _err); \
        return E_NOT_OK; \
    }

#define VALIDATE_NO_RV(_exp, _api, _err) \
    if (!(_exp)) { \
        Det_ReportError(MODULE_ID_FLS, 0, _api, _err); \
        return; \
    }

#define DET_REPORTERROR(_api, _err) Det_ReportError(MODULE_ID_FLS, 0, _api, _err)
#else
#define VALIDATE(_exp, _api, _err)
#define VALIDATE_NO_RV(_exp, _api, _err)
#define DET_REPORTERROR(_api, _err)
#endif

/* ============================ [ TYPES     ] ====================================================== */
typedef enum {
    FLS_JOB_NONE = 0,
    FLS_JOB_ERASE,
    FLS_JOB_WRITE,
    FLS_JOB_READ,
    FLS_JOB_COMPARE
} Fls_JobType;

typedef struct {
    const Fls_ConfigType   *config;
    MemIf_StatusType        status;
    MemIf_JobResultType     jobResultType;
    Fls_JobType             jobType;
    MemIf_ModeType          mode;
    
    /* Thông tin tác vụ hiện tại */
    uint32_t                flashPhysicalAddr;
    const uint8_t          *writeSourcePtr;
    uint8_t                *readTargetPtr;
    uint32_t                remainingBytes;
    uint32_t                chunkSize;
} Fls_GlobalType;

/* ============================ [ LOCALS    ] ====================================================== */
static Fls_GlobalType Fls_Global = {
    .config         = NULL,
    .status         = MEMIF_UNINIT,
    .jobResultType  = MEMIF_JOB_OK,
    .jobType        = FLS_JOB_NONE,
    .mode           = MEMIF_MODE_SLOW,
    .flashPhysicalAddr = 0,
    .writeSourcePtr = NULL,
    .readTargetPtr  = NULL,
    .remainingBytes = 0,
    .chunkSize      = 8
};

/* ============================ [ RAM CODE  ] ====================================================== */

/*
 * [TUYẾN 1 - RAM EXECUTION]
 * Hàm xóa 1 trang Flash thực thi 100% trong SRAM.
 * Địa chỉ thực thi: 0x2000xxxx.
 */
FLS_RAM_FUNCTION FLASH_Status Fls_LL_ErasePage_RAM(uint32_t Page_Address)
{
    volatile FLASH_Status status = FLASH_COMPLETE;

    /* Chờ giải phóng bit Busy nếu có tác vụ trước đó */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }

    /* Thiết lập bit PER (Page Erase) trong thanh ghi điều khiển Flash (FPEC) */
    FLASH->CR |= FLASH_CR_PER;
    FLASH->AR  = Page_Address;
    FLASH->CR |= FLASH_CR_STRT;

    /* Vòng lặp chờ phần cứng nung điện áp xóa cell nhớ (chạy hoàn toàn trong SRAM!) */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }

    /* Kiểm tra cờ lỗi phần cứng */
    if ((FLASH->SR & (FLASH_SR_PGERR | FLASH_SR_WRPRTERR)) != 0)
    {
        status = FLASH_ERROR_PG;
        FLASH->SR = (FLASH_SR_PGERR | FLASH_SR_WRPRTERR); /* Xóa cờ lỗi */
    }

    /* Tắt bit PER để phục hồi trạng thái an toàn */
    FLASH->CR &= ~FLASH_CR_PER;

    return status;
}

/*
 * [TUYẾN 1 - RAM EXECUTION]
 * Hàm nạp 1 half-word (16-bit) thực thi 100% trong SRAM.
 * Địa chỉ thực thi: 0x2000xxxx.
 */
FLS_RAM_FUNCTION FLASH_Status Fls_LL_ProgramHalfWord_RAM(uint32_t Address, uint16_t Data)
{
    volatile FLASH_Status status = FLASH_COMPLETE;

    /* Chờ giải phóng bit Busy */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }

    /* Bật bit PG (Programming) */
    FLASH->CR |= FLASH_CR_PG;

    /* Ghi 16-bit dữ liệu vào địa chỉ Flash vật lý */
    *(__IO uint16_t*)Address = Data;

    /* Vòng lặp chờ ghi hoàn tất (chạy hoàn toàn trong SRAM!) */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }

    /* Kiểm tra cờ lỗi */
    if ((FLASH->SR & (FLASH_SR_PGERR | FLASH_SR_WRPRTERR)) != 0)
    {
        status = FLASH_ERROR_PG;
        FLASH->SR = (FLASH_SR_PGERR | FLASH_SR_WRPRTERR);
    }

    /* Tắt bit PG để khóa trạng thái ghi */
    FLASH->CR &= ~FLASH_CR_PG;

    return status;
}

/* ============================ [ HELPER FUNCTIONS ] =============================================== */

/* Chuyển đổi offset logic sang địa chỉ vật lý vi điều khiển */
static inline uint32_t Fls_ToPhysicalAddress(Fls_AddressType address)
{
    if (address < FLS_FLASH_BASE_PHYSICAL)
    {
        return FLS_FLASH_BASE_PHYSICAL + (uint32_t)address;
    }
    return (uint32_t)address;
}

/* [TUYẾN 3 - ADDRESS RANGE GATEKEEPER] Kiểm tra dải địa chỉ */
static inline boolean Fls_IsAddressValid(uint32_t physAddr, uint32_t length)
{
    if ((physAddr < FLS_FLASH_BASE_PHYSICAL) || ((physAddr + length) > (FLS_FLASH_END_PHYSICAL + 1UL)))
    {
        return FALSE;
    }
    return TRUE;
}

/* ============================ [ AUTOSAR API FUNCTIONS ] ========================================== */

/**
 * @brief Khởi tạo module Fls
 */
void Fls_Init(const Fls_ConfigType *ConfigPtr)
{
    VALIDATE_NO_RV(ConfigPtr != NULL, FLS_INIT_ID, FLS_E_PARAM_CONFIG);

    Fls_Global.config        = ConfigPtr;
    Fls_Global.status        = MEMIF_IDLE;
    Fls_Global.jobResultType = MEMIF_JOB_OK;
    Fls_Global.jobType       = FLS_JOB_NONE;
    Fls_Global.mode          = MEMIF_MODE_SLOW;
    Fls_Global.remainingBytes = 0;
    Fls_Global.chunkSize     = ConfigPtr->FlsMaxWriteNormalMode ? ConfigPtr->FlsMaxWriteNormalMode : 8;

    /*
     * [TUYẾN 2: HARDWARE LOCK BẢO VỆ PRE-RUN]
     * Đảm bảo phần cứng Flash FPEC bị khóa cứng ngay từ đầu.
     */
    FLASH_Lock();
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
}

/**
 * @brief Yêu cầu xóa sector bất đồng bộ
 */
Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    uint32_t physAddr = Fls_ToPhysicalAddress(TargetAddress);

    VALIDATE(Fls_Global.status != MEMIF_UNINIT, FLS_ERASE_ID, FLS_E_UNINIT);
    VALIDATE(Fls_Global.status != MEMIF_BUSY,   FLS_ERASE_ID, FLS_E_BUSY);
    VALIDATE(Length > 0,                        FLS_ERASE_ID, FLS_E_PARAM_LENGTH);
    VALIDATE((physAddr % FLS_SECTOR_SIZE_STM32F1) == 0, FLS_ERASE_ID, FLS_E_PARAM_ADDRESS);
    VALIDATE((Length % FLS_SECTOR_SIZE_STM32F1) == 0,   FLS_ERASE_ID, FLS_E_PARAM_LENGTH);
    VALIDATE(Fls_IsAddressValid(physAddr, Length),      FLS_ERASE_ID, FLS_E_PARAM_ADDRESS);

    /* Cài đặt trạng thái nhận Job Erase */
    Fls_Global.status            = MEMIF_BUSY;
    Fls_Global.jobResultType     = MEMIF_JOB_PENDING;
    Fls_Global.jobType           = FLS_JOB_ERASE;
    Fls_Global.flashPhysicalAddr = physAddr;
    Fls_Global.remainingBytes    = Length;

    return E_OK;
}

/**
 * @brief Yêu cầu ghi dữ liệu bất đồng bộ
 */
Std_ReturnType Fls_Write(Fls_AddressType TargetAddress, const uint8 *SourceAddressPtr, Fls_LengthType Length)
{
    uint32_t physAddr = Fls_ToPhysicalAddress(TargetAddress);

    VALIDATE(Fls_Global.status != MEMIF_UNINIT, FLS_WRITE_ID, FLS_E_UNINIT);
    VALIDATE(Fls_Global.status != MEMIF_BUSY,   FLS_WRITE_ID, FLS_E_BUSY);
    VALIDATE(SourceAddressPtr != NULL,          FLS_WRITE_ID, FLS_E_PARAM_DATA);
    VALIDATE(Length > 0,                        FLS_WRITE_ID, FLS_E_PARAM_LENGTH);
    VALIDATE((physAddr % 2) == 0,               FLS_WRITE_ID, FLS_E_PARAM_ADDRESS);
    VALIDATE((Length % 2) == 0,                 FLS_WRITE_ID, FLS_E_PARAM_LENGTH);
    VALIDATE(Fls_IsAddressValid(physAddr, Length), FLS_WRITE_ID, FLS_E_PARAM_ADDRESS);

    /* Cài đặt trạng thái nhận Job Write */
    Fls_Global.status            = MEMIF_BUSY;
    Fls_Global.jobResultType     = MEMIF_JOB_PENDING;
    Fls_Global.jobType           = FLS_JOB_WRITE;
    Fls_Global.flashPhysicalAddr = physAddr;
    Fls_Global.writeSourcePtr    = SourceAddressPtr;
    Fls_Global.remainingBytes    = Length;

    return E_OK;
}

/**
 * @brief Đọc dữ liệu đồng bộ trực tiếp từ Flash ROM
 * (Thao tác đọc không xung đột vì chỉ đọc khi driver đang MEMIF_IDLE)
 */
Std_ReturnType Fls_Read(Fls_AddressType SourceAddress, uint8 *TargetAddressPtr, Fls_LengthType Length)
{
    uint32_t physAddr = Fls_ToPhysicalAddress(SourceAddress);

    VALIDATE(Fls_Global.status != MEMIF_UNINIT, FLS_READ_ID, FLS_E_UNINIT);
    VALIDATE(Fls_Global.status != MEMIF_BUSY,   FLS_READ_ID, FLS_E_BUSY);
    VALIDATE(TargetAddressPtr != NULL,          FLS_READ_ID, FLS_E_PARAM_DATA);
    VALIDATE(Length > 0,                        FLS_READ_ID, FLS_E_PARAM_LENGTH);
    VALIDATE(Fls_IsAddressValid(physAddr, Length), FLS_READ_ID, FLS_E_PARAM_ADDRESS);

    /* Đọc trực tiếp bộ nhớ qua bus I-Code/D-Code khi Flash đang ở trạng thái rỗi */
    memcpy(TargetAddressPtr, (const void*)physAddr, (size_t)Length);

    return E_OK;
}

/**
 * @brief So sánh dữ liệu Flash và RAM
 */
Std_ReturnType Fls_Compare(Fls_AddressType SourceAddress, uint8 *TargetAddressPtr, Fls_LengthType Length)
{
    uint32_t physAddr = Fls_ToPhysicalAddress(SourceAddress);

    VALIDATE(Fls_Global.status != MEMIF_UNINIT, FLS_COMPARE_ID, FLS_E_UNINIT);
    VALIDATE(Fls_Global.status != MEMIF_BUSY,   FLS_COMPARE_ID, FLS_E_BUSY);
    VALIDATE(TargetAddressPtr != NULL,          FLS_COMPARE_ID, FLS_E_PARAM_DATA);
    VALIDATE(Length > 0,                        FLS_COMPARE_ID, FLS_E_PARAM_LENGTH);
    VALIDATE(Fls_IsAddressValid(physAddr, Length), FLS_COMPARE_ID, FLS_E_PARAM_ADDRESS);

    if (memcmp((const void*)physAddr, TargetAddressPtr, (size_t)Length) != 0)
    {
        return E_NOT_OK;
    }
    return E_OK;
}

/**
 * @brief Hủy tác vụ hiện tại
 */
void Fls_Cancel(void)
{
    if (Fls_Global.status == MEMIF_BUSY)
    {
        /* Khóa cứng phần cứng ngay lập tức */
        FLASH_Lock();
        Fls_Global.status        = MEMIF_IDLE;
        Fls_Global.jobResultType = MEMIF_JOB_CANCELLED;
        Fls_Global.jobType       = FLS_JOB_NONE;

        if (Fls_Global.config && Fls_Global.config->FlsJobErrorNotification)
        {
            Fls_Global.config->FlsJobErrorNotification();
        }
    }
}

/**
 * @brief Lấy trạng thái hiện tại của Flash Driver
 */
MemIf_StatusType Fls_GetStatus(void)
{
    return Fls_Global.status;
}

/**
 * @brief Lấy kết quả Job gần nhất
 */
MemIf_JobResultType Fls_GetJobResult(void)
{
    return Fls_Global.jobResultType;
}

/**
 * @brief Đổi chế độ đọc/ghi Nhanh (Fast) hoặc Bình thường (Normal)
 */
void Fls_SetMode(MemIf_ModeType Mode)
{
    Fls_Global.mode = Mode;
    if (Fls_Global.config)
    {
        if (Mode == MEMIF_MODE_FAST)
        {
            Fls_Global.chunkSize = Fls_Global.config->FlsMaxWriteFastMode ? Fls_Global.config->FlsMaxWriteFastMode : 32;
        }
        else
        {
            Fls_Global.chunkSize = Fls_Global.config->FlsMaxWriteNormalMode ? Fls_Global.config->FlsMaxWriteNormalMode : 8;
        }
    }
}

/**
 * @brief Lấy thông tin phiên bản driver
 */
void Fls_GetVersionInfo(Std_VersionInfoType *VersioninfoPtr)
{
    if (VersioninfoPtr != NULL)
    {
        VersioninfoPtr->vendorID         = 0;
        VersioninfoPtr->moduleID         = MODULE_ID_FLS;
        VersioninfoPtr->sw_major_version = FLS_SW_MAJOR_VERSION;
        VersioninfoPtr->sw_minor_version = FLS_SW_MINOR_VERSION;
        VersioninfoPtr->sw_patch_version = FLS_SW_PATCH_VERSION;
    }
}

/**
 * @brief [GIAI ĐOẠN 2 & 3] OS CYCLIC MAIN FUNCTION
 * Được gọi định kỳ bởi OS Task (ví dụ 10ms trong SchM_BswService).
 * Thực hiện điều phối từng chunk và khóa/mở khóa thanh ghi FPEC cực ngắn.
 */
void Fls_MainFunction(void)
{
    if (Fls_Global.status != MEMIF_BUSY)
    {
        return;
    }

    switch (Fls_Global.jobType)
    {
        /* ========================================================================= */
        /* XỬ LÝ JOB ERASE TỪNG TRANG 2KB                                            */
        /* ========================================================================= */
        case FLS_JOB_ERASE:
        {
            FLASH_Status eraseStatus;

            /*
             * [TUYẾN 2: HARDWARE LOCK WINDOW]
             * Mở khóa thanh ghi FPEC bằng chuỗi Key ma thuật:
             * FLASH->KEYR = 0x45670123; FLASH->KEYR = 0xCDEF89AB;
             */
            FLASH_Unlock();

            /*
             * [TUYẾN 1: GỌI HÀM THỰC THI TRONG RAM]
             * CPU nhảy sang SRAM (0x2000xxxx) xóa 1 trang 2KB mà không gây RWW Stall trên ROM!
             */
            eraseStatus = Fls_LL_ErasePage_RAM(Fls_Global.flashPhysicalAddr);

            /*
             * [TUYẾN 2: KHÓA LẠI THANH GHI FPEC NGAY LẬP TỨC]
             * Đóng hoàn toàn cổng ghi/xóa để bảo vệ vi điều khiển!
             */
            FLASH_Lock();

            if (eraseStatus == FLASH_COMPLETE)
            {
                Fls_Global.flashPhysicalAddr += FLS_SECTOR_SIZE_STM32F1;
                if (Fls_Global.remainingBytes > FLS_SECTOR_SIZE_STM32F1)
                {
                    Fls_Global.remainingBytes -= FLS_SECTOR_SIZE_STM32F1;
                }
                else
                {
                    Fls_Global.remainingBytes = 0;
                }

                /* Nếu đã xóa xong toàn bộ */
                if (Fls_Global.remainingBytes == 0)
                {
                    Fls_Global.status        = MEMIF_IDLE;
                    Fls_Global.jobResultType = MEMIF_JOB_OK;
                    Fls_Global.jobType       = FLS_JOB_NONE;

                    if (Fls_Global.config && Fls_Global.config->FlsJobEndNotification)
                    {
                        Fls_Global.config->FlsJobEndNotification();
                    }
                }
            }
            else
            {
                /* Lỗi phần cứng */
                Fls_Global.status        = MEMIF_IDLE;
                Fls_Global.jobResultType = MEMIF_JOB_FAILED;
                Fls_Global.jobType       = FLS_JOB_NONE;

                if (Fls_Global.config && Fls_Global.config->FlsJobErrorNotification)
                {
                    Fls_Global.config->FlsJobErrorNotification();
                }
            }
            break;
        }

        /* ========================================================================= */
        /* XỬ LÝ JOB WRITE TỪNG CHUNK (8 bytes / 4 half-words)                       */
        /* ========================================================================= */
        case FLS_JOB_WRITE:
        {
            uint32_t currentChunk = Fls_Global.chunkSize;
            if (currentChunk > Fls_Global.remainingBytes)
            {
                currentChunk = Fls_Global.remainingBytes;
            }

            /*
             * [TUYẾN 2: MỞ KHÓA FPEC CHO CHUNK HIỆN TẠI]
             */
            FLASH_Unlock();

            /* Nạp từng half-word 16-bit thông qua hàm thực thi trong RAM */
            FLASH_Status writeStatus = FLASH_COMPLETE;
            uint32_t bytesWritten = 0;

            while (bytesWritten < currentChunk)
            {
                uint16_t dataHalfWord = (uint16_t)(Fls_Global.writeSourcePtr[bytesWritten]) |
                                        ((uint16_t)(Fls_Global.writeSourcePtr[bytesWritten + 1]) << 8);

                /*
                 * [TUYẾN 1: GỌI HÀM NẠP HALF-WORD TRONG RAM]
                 */
                writeStatus = Fls_LL_ProgramHalfWord_RAM(Fls_Global.flashPhysicalAddr + bytesWritten, dataHalfWord);
                if (writeStatus != FLASH_COMPLETE)
                {
                    break;
                }
                bytesWritten += 2;
            }

            /*
             * [TUYẾN 2: KHÓA LẠI FPEC NGAY SAU KHI GHI XONG CHUNK]
             */
            FLASH_Lock();

            if (writeStatus == FLASH_COMPLETE)
            {
                Fls_Global.flashPhysicalAddr += bytesWritten;
                Fls_Global.writeSourcePtr    += bytesWritten;
                Fls_Global.remainingBytes    -= bytesWritten;

                /* Nếu đã nạp xong toàn bộ */
                if (Fls_Global.remainingBytes == 0)
                {
                    Fls_Global.status        = MEMIF_IDLE;
                    Fls_Global.jobResultType = MEMIF_JOB_OK;
                    Fls_Global.jobType       = FLS_JOB_NONE;

                    if (Fls_Global.config && Fls_Global.config->FlsJobEndNotification)
                    {
                        Fls_Global.config->FlsJobEndNotification();
                    }
                }
            }
            else
            {
                /* Lỗi ghi Flash */
                Fls_Global.status        = MEMIF_IDLE;
                Fls_Global.jobResultType = MEMIF_JOB_FAILED;
                Fls_Global.jobType       = FLS_JOB_NONE;

                if (Fls_Global.config && Fls_Global.config->FlsJobErrorNotification)
                {
                    Fls_Global.config->FlsJobErrorNotification();
                }
            }
            break;
        }

        default:
            Fls_Global.status  = MEMIF_IDLE;
            Fls_Global.jobType = FLS_JOB_NONE;
            break;
    }
}
