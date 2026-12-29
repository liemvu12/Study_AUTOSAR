# Chuyên Đề 06: Thiết Kế & Tích Hợp ECU Thực Chiến: BMS, VCU & Body Control Module
## Sổ Tay Kỹ Nghệ Ứng Dụng AUTOSAR Classic Cho Kỹ Sư BSW Integration & ECU Software Engineer (VinFast / Bosch / FPT Automotive Standards) - Universal Learning Resource

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Định hướng nghề nghiệp:** **BSW Integration Engineer** & **ECU Software Engineer (BMS / VCU / Body)**  
> **Mã nguồn đối chiếu thực tế:** Kho mã nguồn [Study_AUTOSAR-main/as/](../../as) (`com/as.infrastructure/`)  
> **Vị trí tài liệu:** [docs/theory/06_Real_World_ECU_Applications_BMS_VCU_Body.md](../../docs/theory/06_Real_World_ECU_Applications_BMS_VCU_Body.md)

---

## Mục Lục

1. [Định Vị Nghề Nghiệp: BSW Integration vs ECU Software Engineer](#1-định-vị-nghề-nghiệp-bsw-integration-vs-ecu-software-engineer)
2. [Thiết Kế Hộp Quản Trị Pin Xe Điện (BMS ECU)](#2-thiết-kế-hộp-quản-trị-pin-xe-điện-bms-ecu---battery-management-system)
3. [Thiết Kế Hộp Điều Khiển Trung Tâm Xe Điện (VCU ECU)](#3-thiết-kế-hộp-điều-khiển-trung-tâm-xe-điện-vcu-ecu---vehicle-control-unit)
4. [Thiết Kế Hộp Điều Khiển Thân Xe (BCM ECU)](#4-thiết-kế-hộp-điều-khiển-thân-xe-bcm-ecu---body-control-module)
5. [Trách Nhiệm & Kỹ Năng Debug BSW Integration Engineer](#5-trách-nhiệm--kỹ-năng-cốt-lõi-của-bsw-integration-engineer)
6. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)](#6-bộ-câu-hỏi-phỏng-vấn-thực-chiến-góc-nhìn-senior-vn-hỏi-dân-nhúng--rtos--linux-chuyển-sang-autosar)

---

## 1. Định Vị Nghề Nghiệp: BSW Integration vs ECU Software Engineer


Để tránh lan man vào các công việc ngoài luồng (như viết MCAL từ đầu cho chip mới hay làm HIL test thuần túy), bạn cần hiểu rõ phạm vi trách nhiệm của 2 vị trí mục tiêu:

```text
┌──────────────────────────────────────────────┐       ┌──────────────────────────────────────────────┐
│     VỊ TRÍ 1: BSW INTEGRATION ENGINEER       │       │  VỊ TRÍ 2: ECU SOFTWARE ENGINEER (BMS/VCU)   │
├──────────────────────────────────────────────┤       ├──────────────────────────────────────────────┤
│ • Cấu hình toàn bộ ngăn xếp BSW              │◄─────►│ • Thiết kế mô hình SWC & Cổng giao tiếp RTE  │
│   (ComStack, DiagStack, MemStack, OS)        │       │                                              │
│ • Nạp file ARXML từ OEM & sinh mã Rte.c      │◄─────►│ • Lập trình thuật toán điều khiển            │
│                                              │       │   (C / Simulink)                             │
│ • Tích hợp & Debug hệ thống lúc Boot/Runtime │◄─────►│ • Tích hợp mã lỗi DEM & Lưu trữ NvM          │
└──────────────────────────────────────────────┘       └──────────────────────────────────────────────┘
```

#### Minh Họa Cụ Thể Bằng Mã Nguồn Thực Tế Trong Dự Án `as` (`BOARD="stm32f107vc"`)

Thay vì đọc khái niệm trừu tượng, hãy xem **cùng 1 tính năng trong repo `as`** (*gửi `% pin (BatterySoc)` qua mạng CAN và báo lỗi/lưu nhớ*) được chia cho 2 vị trí như thế nào:

1. **Cặp 1 — "Cấu hình ngăn xếp BSW" vs "Thiết kế SWC & cổng RTE"**
   * **BSW Integration Engineer** *(điền bảng thông số — không phải viết lại `Com.c`/`Can.c` từ đầu)*:
     * **`ComStack`:** khai báo khung tin `TxMsgBmsStatus` dùng CAN ID `0x200`, độ dài `8` byte tại [`CanIf_Cfg.c: L185-L187`](../../as/build/nt/stm32f107vc/ascore/config/CanIf_Cfg.c#L185-L187); tín hiệu `BatterySoc` nằm ở bit `0`, rộng `8` bit, kiểu `COM_SIGNAL_TYPE_UINT8`, giá trị khởi tạo `85` tại [`Com_PbCfg.c: L308-L320`](../../as/build/nt/stm32f107vc/ascore/config/Com_PbCfg.c#L308-L320) và chu kỳ phát `COM_PERIODIC` mỗi `20ms` tại [`Com_PbCfg.c: L486-L503`](../../as/build/nt/stm32f107vc/ascore/config/Com_PbCfg.c#L486-L503).
     * **`DiagStack`:** khai báo mã lỗi `DEM_EVENT_ID_AIRBAG_FAILED` tại [`Dem_Cfg.c: L240`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L240) và gắn block lưu trữ `NVM_BLOCK_ID_DemEvent` tại [`Dem_Cfg.c: L281`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L281).
     * **`MemStack`:** khai báo block `NvM_Block_DemEvent_DataGroup_RAM` tại [`NvM_Cfg.c: L113`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.c#L113) và độ dài block thời gian `sizeof(NvM_Block_Time_DataGroupType)` tại [`NvM_Cfg.c: L128`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.c#L128).
     * **`OS`:** tạo `Task_Bms_Tx_20ms` với stack `Task_Bms_Tx_20ms_Stack` cỡ `1024` nhân `OS_STK_SIZE_SCALER` ([`Os_Cfg.c: L50`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c#L50)), độ ưu tiên `OS_PTHREAD_PRIORITY + 7` ([`Os_Cfg.c: L544-L546`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c#L544-L546)) và `Alarm_Bms_Tx_20ms_Action` gọi `ActivateTask(TASK_ID_Task_Bms_Tx_20ms);` ([`Os_Cfg.c: L697-L699`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c#L697-L699)).
   * **ECU Software Engineer** *(không quan tâm CAN ID hay địa chỉ Flash)*: chỉ thiết kế các cổng giao tiếp ở tầng ứng dụng — ví dụ đèn báo trong [`Swc_Telltale.c: L26-L38`](../../as/com/as.application/swc/telltale/Swc_Telltale.c#L26-L38) chỉ khai báo và ghi vào cổng `Rte_Write_Telltale_AirbagState`, `Rte_Write_Telltale_HighBeamState`... mà không biết đèn nối vào chân GPIO nào của chip.

2. **Cặp 2 — "Nạp ARXML & sinh mã `Rte.c`" vs "Lập trình thuật toán điều khiển"**
   * **BSW Integration Engineer:** nạp file cấu hình [`autosar.arxml`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml) rồi chạy toolchain sinh tự động ra các file `*_Cfg.c`, `*_PbCfg.c` và header cổng RTE như [`Rte_Telltale.h`](../../as/build/nt/lm3s6965evb/ascore/config/Telltale/Rte_Telltale.h#L17-L26) (trong công nghiệp dùng Vector DaVinci / EB tresos; trong `as` dùng script sinh mã Python khi chạy `scons -h`).
   * **ECU Software Engineer:** viết logic nghiệp vụ xe — ví dụ hàm `Swc_Bms_Tx_Step()` trong [`app.c: L573-L586`](../../as/release/ascore/app/app.c#L573-L586) tính toán giảm `simulated_soc` sau mỗi 50 chu kỳ rồi đẩy `COM_SID_BatterySoc`, `COM_SID_BatteryVoltage`, `COM_SID_BatteryCurrent` xuống qua `Com_SendSignal`. *(Lưu ý `(Riêng dự án as)`: do trình sinh RTE của `as` chưa tự động phủ hết Sender-Receiver Com interface, `app.c` gọi thẳng `Com_SendSignal` thay vì `Rte_Write` như chuẩn AUTOSAR công nghiệp.)*

3. **Cặp 3 — "Tích hợp & Debug lúc Boot/Runtime" vs "Tích hợp mã lỗi DEM & Lưu trữ NvM"**
   * **BSW Integration Engineer:** tích hợp toàn bộ BSW + file sinh tự động + SWC để biên dịch ra firmware duy nhất (`ascore`), kiểm tra bản đồ bộ nhớ `.map`, stack và trạng thái truyền nhận CAN/UDS lúc chạy (ví dụ 5 kịch bản lỗi thực tế tại **Mục 5.2** bên dưới).
   * **ECU Software Engineer:** quyết định **khi nào báo lỗi và khi nào đọc/ghi dữ liệu** — ví dụ trong [`nvm_test.c: L206-L216`](../../as/com/as.application/common/test/nvm_test.c#L206-L216) ứng dụng gọi `Dem_ReportErrorStatus(DEM_EVENT_ID_AIRBAG_FAILED,DEM_EVENT_STATUS_FAILED);` khi phát hiện lỗi hoặc `DEM_EVENT_STATUS_PASSED` khi hết lỗi *(BSW lo cấu hình "cái hộp chứa" trong `Dem_Cfg.c`/`NvM_Cfg.c`, còn ứng dụng quyết định "lúc nào bỏ gì vào hộp")*.

🔧 **API Reference:** Các API phổ biến `Rte_Write_<Port>_<Data>`, `Rte_Read_<Port>_<Data>`, `Dem_SetEventStatus`.
✅ **Best Practice:** Phân tách rõ ràng giữa thuật toán (App) và phần cứng (BSW) theo chuẩn AUTOSAR. Ứng dụng tuyệt đối không gọi trực tiếp thanh ghi vi điều khiển mà phải thông qua RTE.

### NÂNG CAO
Ở cấp độ chuyên gia, BSW Integrator phải hiểu sâu về kiến trúc phần cứng (Multicore OS, Memory Protection Unit - MPU) và ECU Dev phải nắm rõ tiêu chuẩn an toàn ISO 26262 ASIL.
📊 **Data / Statistics:** Thời gian thực thi của một Task BSW thường phải nhỏ hơn 50% chu kỳ (ví dụ Task 10ms chỉ nên chạy mất max 5ms). Nếu vượt quá, Task bị trễ (Deadline Miss) dẫn đến jitter trên mạng CAN.
💀 **Critical Bug:** Lỗi cấu hình OS Priority Inversion làm hệ thống bị reset bởi Watchdog do task ưu tiên thấp chiếm dụng resource (Spinlock) của task ưu tiên cao trong một thời gian dài.

---

## 2. Thiết Kế Hộp Quản Trị Pin Xe Điện (BMS ECU - Battery Management System)

> [!NOTE]
> **Phân Định Chuẩn Công Nghiệp vs Codebase Dự Án `as`:**  
> Các mô hình `SWC_BatteryState`, `SWC_SafetyManager` (Mục 2.2–2.3), `PedalSensor` / `TorqueCoordinator` (Mục 3) và `WiperControl` (Mục 4.1) là **Mẫu Kiến Trúc Chuẩn AUTOSAR Classic Trong Công Nghiệp** (không biên dịch trong `as`). Riêng phần hiện thực hóa **chạy thật trong kho mã nguồn `as`** (SWC BMS Tx, SWC Telltale Body/Cluster, SWC Gauge, `Dio_WriteChannel` STM32F1) được đối chiếu trực tiếp bên dưới tại **Mục 2.5**!

#### 2.1 Sơ Đồ Khối & Phân Rã Phần Mềm BMS Thành Các SWCs

Hộp **BMS ECU** chịu trách nhiệm giám sát sự an toàn của pack pin cao áp (400V - 800V). Kiến trúc phần mềm AUTOSAR của BMS được chia thành các SWCs độc lập:

```text
┌─────────────────────────────────────────────────────────────────────────────────────────────────┐
│                          APPLICATION LAYER: BMS SWCs                                            │
├─────────────────────────────────────────────────────────────────────────────────────────────────┤
│  1. SWC_CellSensing         2. SWC_BatteryState        3. SWC_SafetyManager   4. SWC_Contactor  │
│     Đọc áp từng cell (mV)      Tính dung lượng            Bảo vệ quá áp,         Control        │
│     & nhiệt độ (°C)            SoC (%), SoH (%)           quá dòng, báo DEM      Đóng/ngắt HV   │
└──────────▲──┬────────────────────────▲────────────────────────▲──┬────────────────────▲─────────┘
           │  │ Rte_Write:             │ Rte_Read:              │  │ Rte_Write:         │ Rte_Read:
           │  │ CellVoltages           │ CellVoltages           │  │ SafeToClose        │ SafeToClose
           │  ▼                        │                        │  ▼                    │
┌──────────┴───────────────────────────┴────────────────────────┴───────────────────────┴─────────┐
│                             TẦNG RTE (Runtime Environment)                                      │
└────────────────────────────────────▲──────────────────────────────────────┬─────────────────────┘
                                     │                                      │
┌────────────────────────────────────┴───────────────────┐                  │
│          IoHwAb / SPI / ADC Drivers (BSW)              │                  │
└─────────────────▲────────────────────────▲─────────────┘                  │
                  │                        │                                │
┌─────────────────┴──────┐  ┌──────────────┴───────────┐  ┌─────────────────▼─────────────────────┐
│ Cell Monitoring IC     │  │ Cảm Biến Nhiệt NTC       │  │ Rơ-le Cao Áp Main Contactor           │
│ (AFE qua SPI)          │  │ (qua ADC)                │  │ (qua High-side Driver)                │
└────────────────────────┘  └──────────────────────────┘  └───────────────────────────────────────┘
                  HARDWARE: CELL SENSORS & ACTUATORS
```

#### 2.2 Thuật Toán Tính Toán SoC/SoH với NvM Save/Restore
Dưới đây là mã nguồn C thực tế của Runnable trong `SWC_BatteryState` thực hiện thuật toán đếm Coulomb (*Coulomb Counting*) kết hợp kiểm tra an toàn và lưu trữ trạng thái SoC khi tắt xe:

```c
#include "Rte_BatteryState.h"
#include "NvM.h"

/* Biến lưu trữ phi bốc hơi (Non-Volatile) lưu trong Flash qua NvM */
static uint32 Accumulated_Discharge_mAs = 0;
static boolean is_nvm_restored = FALSE;

void BatteryState_Init_Runnable(void)
{
    // Restore giá trị từ Flash khi khởi động thông qua NvM (Non-Volatile Memory)
    Std_ReturnType result = NvM_ReadBlock(NvMConf_NvMBlockDescriptor_SoC_Block, &Accumulated_Discharge_mAs);
    if(result == E_OK) {
        is_nvm_restored = TRUE;
    }
}

void BatteryState_CalculateSoC_Runnable(void)
{
    if(!is_nvm_restored) return;

    Std_ReturnType status;
    sint32 pack_current_mA;       // Dòng điện pack pin (Dương = Sạc, Âm = Xả)
    uint16 pack_voltage_mV;       // Điện áp tổng pack pin
    uint8  calculated_soc_percent;

    // 1. Đọc dữ liệu cảm biến chuẩn hóa từ các cổng RTE Sender-Receiver
    status  = Rte_Read_RpPackCurrent_Current_mA(&pack_current_mA);
    status |= Rte_Read_RpPackVoltage_Voltage_mV(&pack_voltage_mV);

    if (status != RTE_E_OK) {
        // Nếu lỗi giao tiếp RTE, chuyển sang chế độ an toàn Limp-Home
        Rte_Write_PpBMSStatus_State(BMS_STATE_FAULT);
        return;
    }

    // 2. Thuật toán Coulomb Counting (Tích phân dòng điện theo chu kỳ 10ms)
    // Delta_Q = I * dt = pack_current_mA * 0.01s = pack_current_mA * 10 ms
    Accumulated_Discharge_mAs += (pack_current_mA * 10) / 1000;

    // 3. Tính toán SoC % (Giả định Pack dung lượng 100 Ah = 360,000,000 mAs)
    #define TOTAL_BATTERY_CAPACITY_mAs 360000000UL
    calculated_soc_percent = (uint8)((TOTAL_BATTERY_CAPACITY_mAs - Accumulated_Discharge_mAs) * 100 / TOTAL_BATTERY_CAPACITY_mAs);

    // 4. Ghi giá trị SoC ra cổng RTE để truyền sang VCU
    Rte_Write_PpBatterySoC_SoC(calculated_soc_percent);
}

void BatteryState_Shutdown_Runnable(void)
{
    // Lưu ý kiến trúc AUTOSAR: NvM_WriteBlock là API BẤT ĐỒNG BỘ (Asynchronous)
    // Hàm nạp yêu cầu vào hàng đợi và trả về E_OK ngay lập tức với trạng thái NVM_REQ_PENDING.
    // Thao tác ghi vật lý xuống chip Flash thực tế do Fee_MainFunction() & Fls_MainFunction() xử lý ngầm.
    // ECU chỉ được phép cắt nguồn hoàn toàn khi NvM_GetErrorStatus() trả về NVM_REQ_OK!
    NvM_WriteBlock(NvMConf_NvMBlockDescriptor_SoC_Block, &Accumulated_Discharge_mAs);
}
```

> 🔍 **Đối Chiếu Mã Nguồn Ứng Dụng SWC Trong Dự Án `as` (`[CODEBASE REALITY]`):**
> Trong kho mã nguồn thực tế, các thành phần phần mềm ứng dụng được tổ chức tại thư mục [`as/com/as.application/swc/`](../../as/com/as.application/swc/) và [`as/release/ascore/app/app.c`](../../as/release/ascore/app/app.c):
> - **Đồng hồ táp-lô:** [`Swc_Gauge.c`](../../as/com/as.application/swc/gauge/Swc_Gauge.c#L48-L78) tiêu thụ `COM_SID_TachoSpeed` và `COM_SID_VehicleSpeed` qua `Com_ReceiveSignal`.
> - **Đèn cảnh báo Telltale:** [`Swc_Telltale.c`](../../as/com/as.application/swc/telltale/Swc_Telltale.c#L26-L38) và [`Rte_SwcTelltale.c`](../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c#L52-L87) chạy qua **100% mã sinh tự động từ `autosar.arxml`** (`Rte.c` + `IoHwAb_Cfg.c`, xem bản vá chuẩn hóa [`task_fix/12_task_6_2_arxml_rte_iohwab_codegen/`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/README.md)).
> - **Chu kỳ phát tín hiệu BMS:** Được điều phối trong [`app.c`](../../as/release/ascore/app/app.c#L572-L603) thông qua `TASK(Task_Bms_Tx_20ms)` gọi `Com_SendSignal`.

#### 2.2.1 Luồng Thực Thi Function-Call-Function (SWC BMS Tx & SWC Body Telltale $\rightarrow$ IoHwAb $\rightarrow$ MCAL DIO)

> 📁 **File tham chiếu trong luồng** *(lược bỏ trích dẫn nguyên văn dài để tập trung vào luồng gọi hàm)*:
> - **BMS Tx (riêng dự án `as`):** [`app.c: L572-L603`](../../as/release/ascore/app/app.c#L572-L603) — `Swc_Bms_Tx_Step()` gọi thẳng `Com_SendSignal` (bỏ qua lớp vỏ RTE `Rte_Write_*` do trình sinh RTE của `as` chưa sinh đầy đủ Sender-Receiver Com interface, xem [`Rte_SwcTelltale.c: L15-L18`](../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c#L15-L18)). Luồng chi tiết từ `Com_SendSignal` xuống bus CAN đã trace hai chiều tại Bài 03.
> - **Body Telltale (chuẩn AUTOSAR — sinh tự động 100% từ [`autosar.arxml`](../../as/com/as.application/common/autosar.arxml#L739-L814)):** [`GenRte.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenRte.py), [`GenIoHwAb.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenIoHwAb.py), mẫu sinh ra tại [`Rte.c`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/generated_sample/Rte.c) & [`IoHwAb_Cfg.c`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/generated_sample/IoHwAb_Cfg.c), mã SWC [`Swc_Telltale.c: L26-L38`](../../as/com/as.application/swc/telltale/Swc_Telltale.c#L26-L38), [`Rte_SwcTelltale.c: L52-L87`](../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c#L52-L87), [`arch/stm32f1/mcal/Dio.c: L150-L169`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Dio.c#L150-L169).

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: ĐIỀU KHIỂN ĐÈN BÁO TELLTALE (ARXML -> RTE -> IoHwAb -> MCAL DIO)           │
├──────────────────────────────────┬───────────────────────────────────────────────────────────────┤
│ TASK / PERIOD (CALL #)           │ FLOW TỔNG QUAN & CHUYỂN ĐỔI DỮ LIỆU                           │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ OSEK OS Task (20ms, Call #1)     │ Rte_Step_Rte_Runnable -> Telltale_run() (Rte.c: L252-L263)    │
│   [GĐ1: SWC -> RTE Buffer]       │   └─► Rte_Write_Telltale_<Name>Status(data) (sinh từ ARXML)   │
│                                  │       (kiểm tra < 5u -> ghi Rte_Buf_Telltale_*)               │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ OSEK OS Task/SchM (5ms, Call #2) │ Rte_Step_Rte_Runnable -> Swc_TelltaleManager() (L52-L87)      │
│   [GĐ2: PWM 5ms -> Rte_Call ->   │   ├─► Đọc Rte_Read_TelltaleManager_* (TelltaleReadPort[])     │
│         IoHwAb -> MCAL DIO]      │   ├─► Tính TellatleLevel[0..4] (IOHWAB_LOW / IOHWAB_HIGH)     │
│                                  │   ├─► Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale     │
│                                  │   │   (Rte.c: L242-L247 -> IoHwAb_Cfg.c: L47-L58)             │
│                                  │   └─► Dio_WriteChannel -> Dio_ReadPort -> bitwise R-M-W       │
│                                  │       -> Dio_WritePort (Dio_Reg.Level[] / GPIOx->ODR) ✔       │
└──────────────────────────────────┴───────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi gọi hàm Function-Call-Function hoàn chỉnh khi tín hiệu điều khiển đèn báo Telltale được phát từ SWC Body (`Telltale_run` / `Swc_TelltaleManager`) qua **mã sinh tự động từ ARXML (`Rte.c` $\rightarrow$ `IoHwAb_Cfg.c`)** ra chân xuất nhập số MCAL DIO, được đối chiếu chi tiết theo từng Target Build:

```text
====================================================================================================
AUTOSAR BODY TELLTALE -> RTE (GEN) -> IOHWAB (GEN) -> MCAL DIO TWO-WAY EXECUTION CHAIN
Phạm vi: Telltale_run / Swc_TelltaleManager -> Rte.c -> IoHwAb_Cfg.c -> MCAL (Dio.c) -> Hardware
Target A: BOARD="posix" (Dio_Reg giả lập RAM) | Target B: BOARD="stm32f107vc" (GPIO STM32F10x)
====================================================================================================
```

**Giai đoạn 1: SWC Telltale cập nhật trạng thái nhấp nháy vào RTE Buffer (Chu kỳ 20ms)**

```text
─── [CONTEXT: Rte_Step_Rte_Runnable (20ms) — Call #1: Telltale_run() (Rte.c: L252-L263)] ───

Telltale_run() [Swc_Telltale.c: L26]
  │
  ▼
──► Gọi: Rte_Write_Telltale_<Name>Status(data) [sinh bởi GenRte.py trong Rte.c]
    - Lưu ý tên port: `Swc_Telltale.c` gốc gọi `Rte_Write_Telltale_<Name>State(OnOff_...)`, còn `GenRte.py` sinh chuẩn theo `autosar.arxml` là `Rte_Write_Telltale_Telltale<Name>Status(OnOff_T data)`.
    - Nhiệm vụ: Kiểm tra biên (`if(data < (OnOff_T)5u)`) và lưu vào biến đệm tĩnh `Rte_Buf_Telltale_Telltale<Name>Status` (khởi tạo từ `C_TELLTALE_OFF_IV`).
◄── Trả về (Return): Std_ReturnType (E_OK nếu hợp lệ; E_NOT_OK nếu vượt biên).

[Unwind Call Stack] -> Kết thúc Telltale_run() trả về Rte_Step_Rte_Runnable().
```

**Giai đoạn 2: SWC `TelltaleManager` đọc S/R port, tính PWM 5ms và gọi qua `Rte_Call_*` $\rightarrow$ `IoHwAb_SetTelltale` $\rightarrow$ MCAL `Dio_WriteChannel`**

```text
─── [CONTEXT: Rte_Step_Rte_Runnable (5ms) — Call #2: Swc_TelltaleManager() (Rte_SwcTelltale.c: L52-L87)] ───

Swc_TelltaleManager() [Rte_SwcTelltale.c: L52-L87]
  │ ▼ (Vòng lặp 1: Cập nhật 5 mức duty TellatleLevel[0..4] dùng IOHWAB_LOW / IOHWAB_HIGH)
  │ ▼ (Vòng lặp 2: Quét i = 0 .. eTelltaleMax - 1; KHÔNG còn #include "Dio.h" hay gọi thẳng IoHwAb)
──► Gọi: TelltaleReadPort[i](&status) [bảng con trỏ hàm tại Rte_SwcTelltale.c: L39-L50 -> Rte_Read_TelltaleManager_* trong Rte.c]
    - Nhiệm vụ: Kiểm tra `if(data != NULL)` và sao chép giá trị từ `Rte_Buf_Telltale_*` vào `status`.
◄── Trả về (Return): E_OK (hoặc E_NOT_OK nếu NULL).
    │
    ▼
──► Gọi: (void)Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale((IoHwAb_TelltaleIdType)i, TellatleLevel[status]); [Rte_SwcTelltale.c: L80-L83 -> Rte.c: L242-L247]
    - Nhiệm vụ: DelegationConnector (`Conn_IoHwAb_Telltale`) định tuyến lời gọi từ SWC xuống server function của tầng ECU Abstraction.
    │
    ▼
──► Gọi: IoHwAb_SetTelltale(telltaleId, level); [Rte.c: L246 -> IoHwAb_Cfg.c: L47-L58]
    - Nhiệm vụ: Kiểm tra biên an toàn (`telltaleId < eTelltaleMax` và `level` là `IOHWAB_LOW` hoặc `IOHWAB_HIGH`).
    - Tra cứu ánh xạ phần cứng: `IoHwAb_TelltaleChannel[telltaleId]` (`IoHwAb_Cfg.c: L10-L22`) đổi từ ID logic sang `DIO_CHL_Telltale*`.
    │
    ▼
──► Gọi: Dio_WriteChannel(IoHwAb_TelltaleChannel[telltaleId], (Dio_LevelType)level); [IoHwAb_Cfg.c: L53]
    [Target A - POSIX: posix/mcal/Dio.c: L160-L179] | [Target B - STM32F107VC: stm32f1/mcal/Dio.c: L150-L169]
    - Nhiệm vụ: Thực hiện Read-Modify-Write trên thanh ghi cổng số tương ứng với channelId.
    │
    ▼
──► Gọi: Dio_ReadPort(DIO_GET_PORT_FROM_CHANNEL_ID(channelId))
    - Tham số: Port ID suy ra từ channelId (chia 8 trên POSIX; chia 16 trên STM32F1).
◄── Trả về (Return): portVal (Dio_PortLevelType — trạng thái 8-bit/16-bit hiện tại của toàn Port).
    [Caller xử lý bitwise]: Tính mask `bit = DIO_GET_BIT_FROM_CHANNEL_ID(channelId);`.
    Nếu `level == STD_HIGH`: `portVal |= bit;` ngược lại `portVal &= ~bit;`.
    │
    ▼
──► Gọi: Dio_WritePort(DIO_GET_PORT_FROM_CHANNEL_ID(channelId), portVal)
    - Hành động phần cứng / mô phỏng: Ghi giá trị mới portVal xuống lớp dưới.
◄── Trả về (Return): void.

◄── Trả về (Return): void (từ Dio_WriteChannel về IoHwAb_SetTelltale).
◄── Trả về (Return): E_OK (hoặc E_NOT_OK nếu sai biên) từ IoHwAb_SetTelltale về Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale -> Swc_TelltaleManager().

[Unwind Call Stack] -> Swc_TelltaleManager() tiếp tục vòng lặp cho tới hết eTelltaleMax rồi thoát hàm trả CPU về Rte_Step_Rte_Runnable().
```

| Tầng | Target A (`BOARD="posix"`) | Target B (`BOARD="stm32f107vc"`) |
| :--- | :--- | :--- |
| **MCAL `Dio_ReadPort`** | Đọc biến RAM giả lập `Dio_Reg.Level[portId]` ([`posix/mcal/Dio.c: L186`](../../as/com/as.infrastructure/arch/posix/mcal/Dio.c#L186)) | Gọi ST StdPeriph `GPIO_ReadInputData(GPIO_ports[portId])` đọc thanh ghi `GPIOx->IDR` ([`stm32f1/mcal/Dio.c: L110`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Dio.c#L110)) |
| **MCAL `Dio_WritePort`** | Cập nhật `Dio_Reg.Level[portId]` bằng `level` | Gọi ST StdPeriph `GPIO_Write(GPIO_ports[portId], level)` ghi thanh ghi `GPIOx->ODR` ([`stm32f1/mcal/Dio.c: L122`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Dio.c#L122)) |

#### 💡 Tổng Hợp Bản Chất Chu Trình Điều Khiển Đèn Báo `Telltale` (`ARXML` $\rightarrow$ `RTE` $\rightarrow$ `IoHwAb` $\rightarrow$ `DIO`)

> **🎯 Một câu chốt bản chất:** Để code ứng dụng bật/tắt đèn báo trên táp-lô hoàn toàn sạch khỏi header/ID của MCAL và không phải sửa tay hợp đồng giao tiếp `.h`, chuỗi `Telltale` **khai báo toàn bộ port, connector và kênh đèn trong `autosar.arxml`**, để tool sinh tự động `Rte.c` + `IoHwAb_Cfg.c`, rồi dùng Read-Modify-Write trong `Dio_WriteChannel` để chỉ sửa đúng 1 bit trên thanh ghi `GPIOx->ODR`.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Đặc thù phần cứng GPIO (chủ đạo):** Thanh ghi `GPIOx->ODR` điều khiển chung cả Port 8–16 chân $\Rightarrow$ `Dio_WriteChannel` buộc phải đọc–sửa 1 bit–ghi lại (Read-Modify-Write) để không làm hỏng trạng thái các chân khác.<br>• **Tách tầng & Model-Driven chuẩn AUTOSAR Classic:** SWC tuyệt đối không được `#include "Dio.h"` hay biết `DIO_CHL_*`; toàn bộ hợp đồng S/R, C/S và bảng kênh phải sinh từ `autosar.arxml` ra `Rte.c` và `IoHwAb_Cfg.c`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Quyết định trạng thái (`Telltale_run` — `20ms`):** SWC gọi `Rte_Write_Telltale_<Name>Status`, ghi vào buffer tĩnh `Rte_Buf_Telltale_*` sinh trong `Rte.c`.<br>• **Chặng 2 — Tạo nhịp nháy & chuyển tầng (`Swc_TelltaleManager` — `5ms`):** Đọc qua `Rte_Read_TelltaleManager_*`, tính `IOHWAB_LOW`/`IOHWAB_HIGH`, rồi gọi `Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale`.<br>• **Chặng 3 — Ánh xạ & sửa đúng 1 bit (`IoHwAb_SetTelltale` $\rightarrow$ `Dio_WriteChannel`):** Kiểm tra biên ID/level, tra `IoHwAb_TelltaleChannel[telltaleId]` (`IoHwAb_Cfg.c`), gọi `Dio_ReadPort`, sửa 1 bit (`portVal |= bit;` hoặc `portVal &= ~bit;` tại `Dio.c:L157,L159`), rồi gọi `Dio_WritePort` ghi xuống `GPIOx->ODR`. |
| **3. Lợi ích đạt được** | • **SWC sạch 100% khỏi MCAL & file trung gian viết tay:** Đổi sơ đồ chân hay thêm đèn chỉ sửa `autosar.arxml` rồi generate lại.<br>• **An toàn & tái sử dụng:** Chặn lỗi `Unconnected Port` ngay lúc generate, chặn ID/level sai ngay tại `IoHwAb_SetTelltale`, và bảo vệ các chân GPIO lân cận. |

> [!NOTE]
> **Bản vá chuẩn hóa sinh mã tự động từ ARXML (`task_fix/12`):** Xem chi tiết đối chiếu 1-1 ARXML $\rightarrow$ C, [`fix.diff`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/fix.diff) và [`README.md`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/README.md) (đã pass 4/4 negative validation tests, 3/3 `gcc -Wall -Wextra -Werror` end-to-end runtime tests `34` ticks, và `arm-none-eabi-gcc` compile check `Rte=0`, `IoHwAb_Cfg=0`, `Rte_SwcTelltale=0`).

#### 📌 Phân Vai Trong Mục 2.2.1 (Chuẩn AUTOSAR — Sinh Tự Động Từ ARXML): Đâu Là Việc Của BSW, Đâu Là Việc Của ECU Software?

| Đoạn Code / Hàm Trong 2.2.1 | Ai Phụ Trách? | Phần Việc Cụ Thể |
| :--- | :---: | :--- |
| **`Swc_Bms_Tx_Step()`**<br>[`app.c: L573-L586`](../../as/release/ascore/app/app.c#L573-L586) | **ECU Software Engineer** | Viết logic pin (`simulated_soc--` mỗi 50 chu kỳ) và quyết định gửi `COM_SID_BatterySoc`, `COM_SID_BatteryVoltage`, `COM_SID_BatteryCurrent` đi. *(Chuẩn AUTOSAR gọi `Rte_Write_*`; riêng dự án `as` tạm gọi thẳng `Com_SendSignal`.)* |
| **`TASK(Task_Bms_Tx_20ms)`**<br>[`app.c: L599-L603`](../../as/release/ascore/app/app.c#L599-L603) & `Os_Cfg.c` | **BSW Integration Engineer** | Cấu hình lịch chạy: tạo Task, cấp Stack, đặt ưu tiên và gán Alarm 20ms trong [`Os_Cfg.c: L534-L546`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c#L534-L546). |
| **`Com_SendSignal` $\rightarrow$ CAN**<br>`Com_PbCfg.c` & `CanIf_Cfg.c` | **BSW Integration Engineer** | Cấu hình tín hiệu `BatterySoc` ([`Com_PbCfg.c: L308-L320`](../../as/build/nt/stm32f107vc/ascore/config/Com_PbCfg.c#L308-L320)) và gắn vào `CAN ID 0x200` ([`CanIf_Cfg.c: L185-L187`](../../as/build/nt/stm32f107vc/ascore/config/CanIf_Cfg.c#L185-L187)). |
| **`Telltale_run()` & logic PWM 5ms trong `Swc_TelltaleManager()`**<br>[`Swc_Telltale.c: L26-L38`](../../as/com/as.application/swc/telltale/Swc_Telltale.c#L26-L38), [`Rte_SwcTelltale.c: L52-L87`](../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c#L52-L87) | **ECU Software Engineer** | Chọn chế độ đèn (`OnOff_On`, `OnOff_3Hz`...) và tính mức logic `IOHWAB_LOW`/`IOHWAB_HIGH`, gọi `Rte_Read_TelltaleManager_*` và `Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale` — **không `#include "Dio.h"` và không biết `DIO_CHL_*`**. |
| **`Rte_Cfg.h` & `Rte.c`**<br>[`generated_sample/Rte.c`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/generated_sample/Rte.c) | **BSW Integration Engineer** *(Tool tự sinh từ ARXML)* | Sinh tự động bởi `GenRte.py` từ `<Rte>` trong `autosar.arxml`: buffer S/R tĩnh, `Rte_Write_*`, `Rte_Read_*`, `Rte_Call_*` và `Rte_Step_Rte_Runnable`. |
| **`IoHwAb_Cfg.h` & `IoHwAb_Cfg.c`**<br>[`generated_sample/IoHwAb_Cfg.c`](../hands_on_tasks/task_fix/12_task_6_2_arxml_rte_iohwab_codegen/generated_sample/IoHwAb_Cfg.c) | **BSW / ECU Abstraction** *(Tool tự sinh từ ARXML)* | Sinh tự động bởi `GenIoHwAb.py` từ `<IoHwAb>` trong `autosar.arxml`: `enum IoHwAb_TelltaleIdType`, bảng `IoHwAb_TelltaleChannel[]`, `IoHwAb_Init()` và `IoHwAb_SetTelltale`. |
| **`Dio_WriteChannel`, `Dio_ReadPort`, `Dio_WritePort`**<br>[`Dio.c: L150-L169`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Dio.c#L150-L169) | **MCAL Vendor / BSW** *(ECU Dev không đụng)* | Code Read-Modify-Write (`portVal |= bit;` / `portVal &= ~bit;`) lên thanh ghi `GPIOx->IDR` / `GPIOx->ODR` do hãng chip (ST/NXP/Infineon) cấp sẵn. |

> **Quy tắc 1 câu để nhớ:** **ECU Software Engineer** trả lời *"khi nào và giá trị bao nhiêu?"*; **BSW Integration / IoHwAb** trả lời *"chạy trong Task nào, ánh xạ ID/chân vật lý nào, và nối dây kiểu gì?"*.

#### 2.3 Tích Hợp Chẩn Đoán Lỗi DEM Cho BMS (Quá Áp, Quá Dòng, Quá Nhiệt)

Khi một Cell pin vượt quá ngưỡng an toàn (ví dụ: Điện áp > 4.25V hoặc Nhiệt độ > 60°C), `SWC_SafetyManager` phải báo cáo trực tiếp cho module **DEM** để ghi mã lỗi DTC và ra lệnh ngắt rơ-le tức thì:

```c
#include "Rte_SafetyManager.h"
#include "Dem.h"

void SafetyManager_CheckOverTemperature_Runnable(void)
{
    sint8 max_cell_temp_celsius;
    Rte_Read_RpMaxTemperature_Temp(&max_cell_temp_celsius);

    if (max_cell_temp_celsius > 60) {
        // 1. Báo lỗi chẩn đoán DEM: Mã DTC P0A7E (Battery Over-temperature)
        Dem_SetEventStatus(DemConf_DemEventParameter_BMS_OVER_TEMPERATURE, DEM_EVENT_STATUS_FAILED);

        // 2. Yêu cầu mở khẩn cấp Rơ-le cao áp Contactor để chống cháy nổ
        Rte_Write_PpContactorCommand_OpenEmergency(TRUE);
    } else {
        Dem_SetEventStatus(DemConf_DemEventParameter_BMS_OVER_TEMPERATURE, DEM_EVENT_STATUS_PASSED);
        Rte_Write_PpContactorCommand_OpenEmergency(FALSE);
    }
}
```

#### 2.4 Tích Hợp ComStack: Đóng Gói I-PDU Truyền Tin Sang VCU

Dữ liệu BMS I-PDU layout chi tiết với signal encoding (factor, offset):
```text
[KHUNG TRUYỀN I-PDU: BMS_Status_PDU (CAN ID: 0x180, DLC: 8 Bytes, Chu Kỳ: 10ms)]
+-----------+-----------+-----------------------+-----------------------+-----------+
| Byte 0    | Byte 1    | Byte 2 & Byte 3       | Byte 4 & Byte 5       | Byte 6..7 |
+-----------+-----------+-----------------------+-----------------------+-----------+
| SoC       | SoH       | Pack Voltage          | Pack Current          | Cờ Lỗi/CRC|
+-----------+-----------+-----------------------+-----------------------+-----------+

Encoding chi tiết trên file ARXML:
Byte 0: SoC (%) - Factor: 0.5, Offset: 0 (Phạm vi: 0-100%) -> Giá trị RAW 0-200
Byte 1: SoH (%) - Factor: 0.5, Offset: 0 (Phạm vi: 0-100%) -> Giá trị RAW 0-200
Byte 2 & 3: Pack Voltage - Factor: 0.1V/bit, Offset: 0 (Ví dụ: truyền giá trị 4000 = 400.0V)
Byte 4 & 5: Pack Current - Factor: 0.1A/bit, Offset: -500A (Ví dụ: truyền giá trị 5000 = 0A, 6000 = 100A đang sạc, 4000 = -100A đang xả)
```

### NÂNG CAO
📊 **Real-world numbers:** 
- Cell voltage range: Giới hạn vật lý của pin Lithium-ion thường từ 2.5V (cạn kiệt) đến 4.25V (đầy). Nếu sạc vượt 4.25V sẽ gây cháy nổ, xả dưới 2.5V sẽ gây hỏng cell vĩnh viễn.
- Max current: Có thể lên tới 500A lúc xe tăng tốc kịch kim.
- Temperature limits: Thường hoạt động từ -20°C đến 60°C. Vượt qua 60°C hệ thống tản nhiệt chất lỏng phải chạy hết công suất.

Thuật toán ước lượng SoC trên thực tế không chỉ dùng phương pháp đếm Coulomb (Coulomb Counting) thuần túy do sai số tích phân $\int I dt$ tích lũy theo thời gian từ dòng rò và nhiễu cảm biến Shunt/Hall. Ở cấp độ chuyên gia ô tô, hệ thống kết hợp **Bộ lọc Kalman mở rộng (Extended Kalman Filter - EKF)** hoặc **Unscented Kalman Filter (UKF)** để khử nhiễu cảm biến, tự động bù trừ độ trôi (drift compensation) và hiệu chuẩn liên tục dựa trên đường đặc tính điện áp mạch hở OCV (Open Circuit Voltage).

⚠️ **5 DEM DTCs Phổ Biến Cho BMS:**
1. `P0A7E`: Battery Over-temperature (>60°C) - Kích hoạt ngắt contactor ngay lập tức.
2. `P0A7F`: Battery Pack Deterioration (SoH < 70%) - Chỉ cảnh báo trên màn hình thay pin.
3. `P0AFA`: Battery Cell Voltage Imbalance (Lệch áp giữa các cell > 300mV) - Kích hoạt thuật toán Cell Balancing (cân bằng cell chủ động hoặc bị động).
4. `P0A01`: BMS Contactor Relay Stuck Closed (Tiếp điểm dính) - Vô cùng nguy hiểm, không thể ngắt nguồn, báo lỗi đỏ cấm lái.
5. `P0AA6`: High Voltage Isolation Fault (Lỗi rò điện rớt cách ly) - Vỏ xe có rò điện cao áp do dây cáp bị xước, điện trở cách ly < 100 kOhm.

💀 **Common Pitfalls:** 
- Lỗi logic: thiếu Precharge. Trước khi đóng Main Contactor, phải đóng Precharge Relay để nạp tụ Inverter. Nếu không có tụ giảm chấn, dòng inrush current có thể lên đến hàng ngàn Ampere gây hàn dính tiếp điểm rơ-le (Contactor không đóng do thiếu precharge).
- SoC drift do chưa calibrate bằng OCV khi xe nghỉ đủ lâu. Bạn phải lập trình sao cho xe tắt máy sau 4-6 tiếng, cell pin ổn định thì mới đo OCV để update lại mốc 100%.
- NvM không kịp lưu khi có sự cố Power Cut đột ngột (ví dụ va chạm đứt cáp bình 12V). Cần phần cứng có tụ điện bù (Super Capacitor) giữ cho MCU sống thêm 200ms đủ để ghi xong Flash.

---

## 3. Thiết Kế Hộp Điều Khiển Trung Tâm Xe Điện (VCU ECU - Vehicle Control Unit)


#### 3.1 Xử Lý Tín Hiệu Kép Bàn Đạp Ga/Phanh (Sensor Plausibility Check)

Theo tiêu chuẩn an toàn **ISO 26262 ASIL-D**, cảm biến chân ga không bao giờ dùng 1 dây tín hiệu vì nếu đứt dây, xe có thể phóng đi ngoài kiểm soát. Cảm biến chân ga luôn có **2 đường tín hiệu biến trở độc lập (Sensor 1: 0.5V - 4.5V; Sensor 2: 0.25V - 2.25V)**. VCU phải kiểm tra tính hợp lý (*Plausibility Check*) trước khi cấp ga cho động cơ:

```text
                        ┌─────────────────────────┐
                        │    Bàn Đạp Chân Ga      │
                        └───────┬─────────┬───────┘
                                │         │
                                ▼         ▼
          ┌─────────────────────────┐   ┌───────────────────────────────┐
          │ Sensor 1 (0.5V .. 4.5V) │   │ Sensor 2 (0.25V .. 2.25V      │
          └────────────┬────────────┘   │           = S1 / 2)           │
                       │                └──────────────┬────────────────┘
                       ▼                               ▼
          ┌─────────────────────────┐   ┌───────────────────────────────┐
          │      ADC Channel 1      │   │        ADC Channel 2          │
          └────────────┬────────────┘   └──────────────┬────────────────┘
                       └───────────────┬───────────────┘
                                       ▼
                ┌──────────────────────────────────────────────┐
                │          Kiểm Tra Tính Hợp Lý:               │
                │   | S1 - (2 * S2) | < Sai Số Cho Phép        │
                └──────────────┬────────────────┬──────────────┘
                               │                │
                     HỢP LỆ    │                │  BẤT THƯỜNG / ĐỨT DÂY
                               ▼                ▼
   ┌────────────────────────────────────┐   ┌────────────────────────────────────┐
   │ Tính % Vị Trí Chân Ga              │   │ Báo Lỗi DEM DTC P2138              │
   │ ──► Cấp Mô-men Xoắn                │   │ ──► Cắt Ga Về 0% (Safe State)      │
   └────────────────────────────────────┘   └────────────────────────────────────┘
```

**Code C Đầy Đủ: Plausibility Check 2 Cảm Biến Chân Ga (Tạo mã DTC P2138)**
```c
#include "Rte_PedalSensor.h"
#include "Dem.h"

#define PLAUSIBILITY_TOLERANCE_MV 150 // Cho phép lệch 150mV giữa cảm biến 1 và cảm biến 2 (sau khi nhân hệ số)

void PedalSensor_Read_Runnable(void)
{
    uint16 sensor1_mV;
    uint16 sensor2_mV;
    uint8  pedal_percent = 0;
    
    Rte_Read_RpADC_Sensor1_mV(&sensor1_mV);
    Rte_Read_RpADC_Sensor2_mV(&sensor2_mV);
    
    // ISO 26262: Kiểm tra chéo S1 và S2
    // Vì S2 thiết kế phần cứng luôn bằng S1 / 2, nên ta lấy S1 trừ đi (2 * S2)
    sint32 diff = (sint32)sensor1_mV - (sint32)(sensor2_mV * 2);
    if(diff < 0) diff = -diff; // Absolute value
    
    if (diff > PLAUSIBILITY_TOLERANCE_MV) {
        // Lỗi không đồng nhất 2 cảm biến (có thể đứt 1 dây hoặc ngắn mạch)
        Dem_SetEventStatus(DemConf_DemEventParameter_DTC_P2138, DEM_EVENT_STATUS_FAILED);
        pedal_percent = 0; // Fail-safe: Cắt ga về 0%
    } else {
        Dem_SetEventStatus(DemConf_DemEventParameter_DTC_P2138, DEM_EVENT_STATUS_PASSED);
        // Map 0.5V - 4.5V sang 0-100%
        if(sensor1_mV < 500) pedal_percent = 0;
        else if (sensor1_mV > 4500) pedal_percent = 100;
        else pedal_percent = (uint8)(((sensor1_mV - 500) * 100) / 4000);
    }
    
    Rte_Write_PpPedalPos_Percent(pedal_percent);
}
```

#### 3.2 Thuật Toán Phân Bổ Mô-Men Xoắn (Torque Coordination) & Phanh Tái Sinh

Hỗ trợ cả 4 gear modes (P/R/N/D) và logic Phanh Tái Sinh (Regenerative Braking).
```c
#include "Rte_TorqueCoordinator.h"

void TorqueCoordinator_CalculateTorque_Runnable(void)
{
    uint8  gas_pedal_percent;
    uint8  brake_pedal_percent;
    uint8  current_gear;
    sint16 calculated_torque_Nm = 0;

    Rte_Read_RpGasPedal_Percent(&gas_pedal_percent);
    Rte_Read_RpBrakePedal_Percent(&brake_pedal_percent);
    Rte_Read_RpGearSelector_Gear(&current_gear);

    switch(current_gear) {
        case GEAR_PARK:
        case GEAR_NEUTRAL:
            calculated_torque_Nm = 0; // Không có mô men, xe trôi tự do hoặc bị khóa bánh
            break;
        case GEAR_DRIVE:
            if (brake_pedal_percent > 0) {
                // Phanh tái sinh (Regenerative Braking) - Tạo mô men âm để sạc lại pin
                // Ví dụ: max regen torque là -100 Nm
                calculated_torque_Nm = (sint16)(-1 * brake_pedal_percent * 100 / 100); 
            } else {
                // Tăng tốc: max drive torque là 300 Nm
                calculated_torque_Nm = (sint16)((gas_pedal_percent * 300) / 100);
            }
            break;
        case GEAR_REVERSE:
            // Lùi xe: Giới hạn tốc độ và giới hạn mô-men âm (VD: -50Nm tối đa)
            calculated_torque_Nm = (sint16)(-1 * (gas_pedal_percent * 50) / 100);
            break;
    }

    // Gửi lệnh mô-men xoắn sang Motor Inverter qua ComStack
    Rte_Write_PpMotorTorque_TorqueDemand(calculated_torque_Nm);
}
```

### NÂNG CAO
🎯 **Use Case:** Quản Lý Chế Độ Lái (P-R-N-D) Qua BswM & Mode-Switch Interface.
Mode-Switch Interface là cơ chế mạnh mẽ trong AUTOSAR cho phép một SWC (như Mode Manager) báo cho tất cả các SWC khác biết chế độ hiện tại của xe, để chúng chuyển đổi logic phù hợp mà không cần truyền biến liên tục.

```c
// Mode-Switch Interface Example (VCU báo Mode cho các SWC khác)
void ModeManager_SetGear_Runnable(void)
{
    uint8 driver_request;
    uint16 VehicleSpeed;
    Rte_Read_RpDriverGear_Req(&driver_request);
    Rte_Read_RpVehicleSpeed_Speed(&VehicleSpeed);
    
    // Check an toàn: Chỉ cho phép chuyển từ D/R sang P khi tốc độ = 0 km/h
    // Chống vỡ hộp số khi tài xế vô tình gạt số P khi xe đang chạy
    if (driver_request == GEAR_PARK && VehicleSpeed == 0) {
        Rte_Switch_ModePort_GearMode_PARK();
    }
}
```
⚠️ **Common Pitfalls:** Phanh tái sinh ở mức pin 100% gây over-voltage có thể làm hỏng Inverter. Khi pin đã đầy, nếu mô-tơ vẫn phát điện đẩy ngược về pin thì điện áp sẽ vọt lên quá giới hạn. Cần có thuật toán giảm dần (derate) Regen torque tuyến tính về 0 khi SoC > 95%.

---

## 4. Thiết Kế Hộp Điều Khiển Thân Xe (BCM ECU - Body Control Module)


#### 4.1 Điều Khiển Đèn Tự Động, Gạt Mưa & Khóa Cửa Trung Tâm
* **Giao tiếp ngoại vi:** Đọc cảm biến ánh sáng/gạt mưa (Rain/Light Sensor) qua bus **LIN**, điều khiển rơ-le đèn pha qua chân **Dio**, điều khiển băm xung gạt mưa qua **Pwm**.

**Code C: PWM Control Gạt Mưa 3 Tốc Độ (OFF/LOW/HIGH)**
```c
#include "Rte_WiperControl.h"
#include "Pwm.h"

#define WIPER_PWM_CHANNEL PwmConf_PwmChannel_WiperMotor

void WiperControl_Runnable(void)
{
    uint8 wiper_switch_state;
    Rte_Read_RpWiperSwitch_State(&wiper_switch_state);
    
    switch(wiper_switch_state) {
        case WIPER_OFF:
            Pwm_SetDutyCycle(WIPER_PWM_CHANNEL, 0x0000); // 0% Duty
            break;
        case WIPER_LOW_SPEED:
            Pwm_SetDutyCycle(WIPER_PWM_CHANNEL, 0x4000); // 50% Duty (0x8000 là 100%)
            break;
        case WIPER_HIGH_SPEED:
            Pwm_SetDutyCycle(WIPER_PWM_CHANNEL, 0x8000); // 100% Duty
            break;
    }
}
```

#### Central Lock Sequence Diagram
Khi tài xế bấm nút khóa từ xa (Smartkey), có cả một hệ thống mã hóa phức tạp diễn ra để chống trộm.

```text
  Tài Xế                Chìa Khóa Smartkey              Hộp BCM                 Mô-tơ Khóa Cửa
    │                           │                          │                          │
    │─── 1. Bấm Lock ──────────►│                          │                          │
    │                           │─ 2. RF Signal            │                          │
    │                           │  (Encrypted Rolling Code)│                          │
    │                           │─────────────────────────►│                          │
    │                           │                          │── 3. Giải mã & Xác thực  │
    │                           │                          │      Crypto (Csm Module) │
    │                           │                          │                          │
    │                           │                          │── 4. Dio_WriteChannel    │
    │                           │                          │  (DO_LOCK, HIGH, 100ms) ─►│
    │                           │                          │                          │
    │                           │                          │◄─ 5. Cửa đã chốt vật lý ─│
    │                           │                          │  (Cảm biến chốt cửa)     │
    │                           │                          │                          │
    │                           │                          │── 6. Dio_WriteChannel    │
    │                           │                          │      (DO_LOCK, LOW) ────►│
    ▼                           ▼                          ▼                          ▼
```

#### 4.2 Chu Trình Đi Ngủ & Đánh Thức Tiết Kiệm Điện (EcuM Sleep & Wakeup)

Khi xe đỗ tắt máy qua đêm, BCM phải chuyển sang chế độ ngủ sâu (*Deep Sleep / Halt*) để không làm cạn ắc-quy. Đây là chức năng quan trọng bậc nhất của BCM.

```text
  Tài Xế             Hộp BCM (EcuM / BswM)              Mạng CAN Bus          MCU Power Management
    │                          │                             │                        │
    │── 1. Tắt máy (Key-Off)   │                             │                        │
    │      & Khóa cửa ────────►│                             │                        │
    │                          │─ [BswM chuyển trạng thái    │                        │
    │                          │   sang PREPARE_SLEEP]       │                        │
    │                          │─ 2. NvM_WriteAll() lưu toàn │                        │
    │                          │     bộ Odometer/Settings    │                        │
    │                          │─ 3. CanIf_SetControllerMode │                        │
    │                          │     (SLEEP) ───────────────►│                        │
    │                          │─ 4. EcuM_GoHalt() -> Đưa    │                        │
    │                          │     CPU vào Low Power Mode ─┼───────────────────────►│
    │                          │                             │   [CPU dừng, chỉ giữ   │
    │                          │                             │    ngắt CAN Rx / Cửa]  │
    │── 5. Bấm mở cửa          │                             │                        │
    │  (Smartkey / CAN Wakeup)─┼─────────────────────────────┼───────────────────────►│
    │                          │◄─ 6. Ngắt Wakeup Interrupt ─┼────────────────────────│
    │                          │─ 7. EcuM_SetWakeupEvent     │                        │
    │                          │     (ECUM_WKSOURCE_CAN)     │                        │
    │                          │─ 8. EcuM_ValidateWakeupEvent│                        │
    │                          │     -> Đánh thức toàn BSW   │                        │
    │                          │─ [ECU trở lại RUN, sẵn sàng]│                        │
    ▼                          ▼                             ▼                        ▼
```

### NÂNG CAO
📊 **Power Consumption:** Trong chế độ ngủ sâu (Deep Sleep), BCM phải tiêu thụ dưới **100µA** (100 Micro-Ampe). Nếu cao hơn, ắc-quy 12V (dung lượng khoảng 45Ah) sẽ cạn sạch sau 2-3 tuần đỗ xe ở bãi, tài xế sẽ không thể khởi động được xe.
💀 **Critical Bug:** Chu trình EcuM Sleep thất bại do một SWC nào đó liên tục giữ cờ Wakeup (Ví dụ lỗi logic nút bấm bị dính, không trả về trạng thái nhả). Hệ quả: MCU không thể vào trạng thái ngủ (lệnh `EcuM_GoHalt` trong chuẩn AUTOSAR 4.x; lưu ý trong codebase `as` dùng [`EcuM.h`](../../as/com/as.infrastructure/include/EcuM.h) bản 3.1.5 nên không có hàm `EcuM_GoHalt`, việc chuyển ngủ thực hiện qua `enter_go_sleep_mode()` tại [`EcuM_Main.c: L243-L260`](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c#L243-L260) và `BswM.c` là stub trống).

*(Ghi chú thực hành trên STM32F107VC: ví dụ điều khiển LED GPIO thực tế của board nằm tại [`leds_app.c: L27-L55`](../../as/com/as.application/board.stm32f107vc/leds/leds_app.c#L27-L55), sử dụng state machine `KSM(LEDsAPP, Running)` gọi `Dio_WriteChannel(DIO_CHL_LED1, ioStsLed1)` mỗi 500ms).*

---

## 5. Trách Nhiệm & Kỹ Năng Cốt Lõi Của BSW Integration Engineer


#### 5.1 Quy Trình Nạp ARXML, Cấu Hình Stacks & Sinh Mã

Một **BSW Integrator** thực hiện chuỗi công việc chuẩn hóa trên công cụ (Vector DaVinci / EB Tresos / AS Studio):

1. **Nhập mô tả hệ thống (Import System Description):** Nạp file `EcuExtract.arxml` (từ nhà sản xuất xe - OEM) để công cụ tự động nhận dạng danh sách CAN ID, PDU và Signals.
2. **Cấu hình ComStack:**
   * Cấu hình Mailbox HTH/HRH trong module `Can`.
   * Cấu hình bộ lọc ID trong `CanIf`.
   * Cấu hình bảng định tuyến Routing Table trong `PduR`.
   * Cấu hình chu kỳ phát `TxPeriod` là `10ms` trong `Com`.
3. **Cấu hình DiagStack (UDS/DCM/DEM):**
   * Định nghĩa danh sách các DID (`0x22`, `0x2E`).
   * Cấu hình thuật toán Debounce và gắn mã DTC trong `Dem`.
4. **Cấu hình OS & Tasks:**
   * Tạo `Task_10ms` (Basic Task) gán các hàm Runnable chu kỳ 10ms.
   * Tạo `Task_Diag` (Extended Task) xử lý UDS bất đồng bộ (ví dụ routine kiểm tra Flash).
5. **Chạy Code Generator:** Sinh mã `Rte.c`, `Rte.h`, `<Module>_Cfg.h`, `<Module>_PBcfg.c`.

🛠️ **Hands-On Exercise:** 
**Mục tiêu:** Implement mini BMS SWC với 3 DTC (OverVoltage, UnderVoltage, OverTemp).
**Các bước thực hiện:**
1. Mở DaVinci Developer, tạo `SWC_MiniBMS` với 3 Sender Receiver ports để đọc ADC.
2. Tạo 3 sự kiện trong Dem: `DTC_OV`, `DTC_UV`, `DTC_OT`.
3. Viết mã C đọc ADC, so sánh ngưỡng (>4.2V, <2.5V, >60C), gọi `Dem_SetEventStatus`.
4. Viết Test Script bằng ngôn ngữ CAPL trên phần mềm CANoe để tự động gửi tín hiệu CAN ép lỗi:
```c
// CAPL Script mô phỏng bơm nhiệt độ lên 65 độ
on key 't' {
    message BMS_Sim_Msg msg;
    msg.Temperature = 65; // Vượt ngưỡng 60
    output(msg);
    write("Injecting Over-temperature fault!");
}
```

### NÂNG CAO
#### 5.2 Kỹ Năng Debug Tích Hợp Hệ Thống Thực Tế

**5 Debug Scenarios Mới & Phổ Biến Kèm Root Cause Analysis:**

| Vấn Đề Gặp Phải Khi Tích Hợp | Nguyên Nhân Kỹ Thuật (Root Cause Analysis) | Phương Pháp Điều Tra & Xử Lý |
|---|---|---|
| 1. **Lỗi Linker: Undefined Reference to `Rte_Read_...`** | File SWC gọi cổng RTE nhưng trong file `SWCD.arxml` chưa khai báo cổng đó hoặc chưa kết nối (Unconnected Port). Tầng RTE generator không sinh ra hàm implement. | Mở DaVinci Developer, kiểm tra tab Port Connections, kéo thả kết nối và chạy lại Run RTE. |
| 2. **ECU bị Reset liên tục lúc khởi động** | Tràn bộ nhớ Stack của Task khởi động, Task 10ms chạy mất 12ms (Deadline Miss), hoặc Watchdog hết hạn trước khi kịp gọi `StartOS`. Việc này làm MCU kích hoạt Hard Fault. | Cắm Lauterbach, bật Stack Watermark. Tăng kích thước `OS_STACK_SIZE` và kiểm tra lệnh refresh Watchdog trong `EcuM_Init()`. Tránh vòng lặp `while` chờ IO trong SWC. |
| 3. **Không nhận được gói tin CAN từ bus, ECU chìm vào Bus-Off** | Cấu hình sai Bit Timing (Sample Point lệch quá 5%), thiếu điện trở đầu cuối 120 Ohm vật lý, hoặc sai bộ lọc phần cứng Can Hardware Filter. ECU liên tục phát sinh Error Frame. | Dùng máy đo dao động Oscilloscope kiểm tra mức điện áp vi sai CAN_H/CAN_L (từ 1.5V - 2.5V - 3.5V). Kiểm tra mảng HTH/HRH trong `Can_PBcfg.c`. |
| 4. **Gói tin UDS dài > 8 bytes (như nạp Flash) bị nghẽn ngắt quãng** | Module `CanTp` cấu hình sai tham số `STmin` (bên phát gửi quá nhanh bên nhận không kịp đọc) hoặc buffer PduR bị tràn. Bên nhận gửi frame FC (Flow Control) báo Wait liên tục. | Bắt log CANoe, kiểm tra tham số `BlockSize (BS)` và `STmin` trong khung Flow Control (FC) của CanTp. Tăng `STmin` từ 0ms lên 10ms trong cấu hình CanTp. |
| 5. **Contactor của pin không đóng được khi bật khóa** | Thiếu logic Precharge. Hệ thống không đóng Precharge Relay trước khi đóng Main Contactor, dẫn đến Inverter báo lỗi (do không có tụ bù) hoặc hàn dính tiếp điểm vật lý do inrush current cực lớn. | Kiểm tra lại logic sequence của Mode Manager. Bắt buộc kích hoạt Precharge Relay 150-300ms, theo dõi điện áp hai đầu contactor cân bằng rồi mới đóng Main Contactor. |

---

## 6. Bộ Câu Hỏi Phỏng Vấn Thực Chiến (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)

> **Bối cảnh buổi phỏng vấn:** Bạn xuất thân từ làm Bare-metal / FreeRTOS / Embedded Linux, nay ứng tuyển vào dự án ECU thực tế (BMS, VCU, Body Control). Anh Senior BSW/System ở công ty Việt Nam không đánh đố lý thuyết suông mà hỏi xoáy vào các tình huống đụng độ giữa thói quen lập trình nhúng truyền thống với kiến trúc an toàn trên xe.

---

### Vòng 1: Chuyển Đổi Tư Duy Từ Bare-metal / RTOS Sang Bài Toán Xe Thật

**Câu 1 (Senior hỏi):** *"Làm nhúng bình thường muốn đo tốc độ hay nhiệt độ pin thì đọc thẳng thanh ghi ADC hay biến toàn cục là xong. Sang xe thật làm BMS/VCU, sao phải đẻ ra tầng chuẩn hóa tín hiệu phần cứng rồi RTE, sao không cho code tính pin gọi thẳng hàm đọc ADC cho lẹ?"*
* **Gợi ý trả lời ghi điểm:**
  * Ở dự án nhỏ một mình một chip thì gọi thẳng rất nhanh, nhưng trên xe một phần mềm BMS chạy nhiều năm có thể đổi cảm biến nhiệt độ NTC hoặc đổi dòng MCU khác.
  * Tầng chuẩn hóa I/O (IoHwAb) làm nhiệm vụ quy đổi điện áp ADC thô thành đơn vị vật lý (mV, độ C) hoặc lọc nhiễu phần cứng. Nhờ vậy, code thuật toán tính pin (SWC) phía trên chỉ làm việc với giá trị vật lý sạch qua cổng RTE mà không dính dáng tới thanh ghi hay chân pin nào. Khi đổi phần cứng, nhóm thuật toán gần như không phải sửa code.

**Câu 2 (Senior hỏi):** *"Trong FreeRTOS hay làm biến toàn cục (global variable) để hai task đọc ghi chung, có thêm `mutex` bảo vệ. Sang AUTOSAR không cho dùng biến toàn cục trần giữa các module, vậy em chia sẻ dữ liệu giữa hai hàm chạy chu kỳ khác nhau kiểu gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Dùng biến toàn cục trần rất dễ bị *tranh chấp dữ liệu* (race condition) hoặc vỡ cấu trúc khi cấu hình lại lịch chạy Task mà dev không để ý.
  * Trong cùng một thành phần phần mềm (SWC), hai hàm định kỳ (Runnable) trao đổi qua biến nội bộ do công cụ sinh ra (*Inter-Runnable Variable* — IRV). Nếu chọn chế độ implicit, bộ sinh mã RTE tự tạo bản sao dữ liệu trước khi hàm chạy hoặc tự bọc vùng khóa bảo vệ ngắt/tài nguyên, giúp giữ dữ liệu nhất quán mà dev không phải tự viết `mutex` tay.
  * Nếu giữa hai SWC khác nhau, dữ liệu đi qua cổng Sender-Receiver trên RTE; nếu hai SWC nằm trên hai nhân CPU khác nhau, RTE tự bọc cơ chế truyền liên nhân (IOC) ở bên dưới.

**Câu 3 (Senior hỏi):** *"Ở dự án BMS/VCU, ví dụ gói tin dung lượng pin gửi qua CAN bị rớt mạng 100ms do nhiễu, nếu làm Bare-metal em tự viết biến đếm timer check timeout. Sang AUTOSAR thì tầng nào lo việc này và ứng dụng nhận biết lỗi bằng cách nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Không cần tự viết bộ đếm tay trong code ứng dụng. Tầng `COM` có sẵn cơ chế *giám sát hạn nhận tin* (Deadline Monitoring), cấu hình ngưỡng timeout (ví dụ 50ms) cho từng gói tin I-PDU.
  * Khi quá hạn mà không có gói tin mới về, `COM` tự kích hoạt callback báo hết giờ (như `Com_RxTimeoutNotification`), hoặc trả cờ lỗi `RTE_E_TIMEOUT` khi ứng dụng gọi `Rte_Read`.
  * Khi thấy cờ này, VCU không dùng giá trị cũ đóng băng nữa mà chuyển sang chế độ chạy an toàn giới hạn công suất (*Limp-Home*), đồng thời gọi `Dem_SetEventStatus` để ghi mã lỗi mất kết nối mạng.

---

### Vòng 2: Bài Toán Bất Đồng Bộ, Ghi Nhớ & Chạy Đa Nhân

**Câu 4 (Senior hỏi):** *"Dân làm Linux hay RTOS quen gọi hàm ghi flash kiểu chờ xong mới đi tiếp (`blocking` hoặc ngủ chờ semaphore). Trên xe đang chạy 100 km/h, tại sao lưu tổng số km (Odometer) hay mã lỗi vào bộ nhớ mà lại cấm chờ đồng bộ?"*
* **Gợi ý trả lời ghi điểm:**
  * Xóa/ghi NOR Flash vật lý tốn từ vài mili-giây đến cả trăm mili-giây. Nếu dừng Task điều khiển chính để chờ Flash xong thì các vòng lặp 10ms điều khiển mô-tơ hay phanh sẽ bị trễ hạn (*deadline miss*), cực kỳ nguy hiểm.
  * Do đó, trên xe ghi nhớ theo kiểu bất đồng bộ: lúc chạy bình thường, ứng dụng cập nhật dữ liệu lên vùng đệm RAM (*RAM Mirror*) và gọi `NvM_WriteBlock` để xếp yêu cầu vào hàng đợi rồi thoát ra ngay. Hàm nền `NvM_MainFunction` và các tầng dưới (`Fee`, `Fls`) tự chia nhỏ từng mảnh vài byte ghi dần trong các chu kỳ 10ms, và thường chỉ dồn ghi toàn bộ dữ liệu lớn lúc tắt khóa xe (*Shutdown Phase*).

**Câu 5 (Senior hỏi):** *"Trong BMS hay có bài toán ghi tổng số km hoặc dữ liệu pin lúc tắt máy, nhỡ khách hàng rút chìa khóa hoặc sập nguồn đột ngột đúng lúc Flash đang ghi dở thì có bị hỏng luôn dữ liệu cũ không?"*
* **Gợi ý trả lời ghi điểm:**
  * Nếu ghi đè trực tiếp lên một chỗ duy nhất như kiểu nhúng đơn giản thì chắc chắn hỏng trắng dữ liệu.
  * Trên ECU thực tế giải quyết cả phần cứng lẫn phần mềm: phần cứng có tụ bù giữ nguồn đủ vài trăm mili-giây khi mất điện khóa để kịp ghi nốt; phần mềm cấu hình khối NvM dự phòng 2 bản sao (Redundant Block) kèm mã kiểm tra CRC, kết hợp tầng `Fee` ghi xoay vòng kiểu nhật ký (*append-only*) — chỉ đánh dấu bản mới hợp lệ ở bước cuối cùng. Nhờ vậy dù mất điện giữa chừng thì lần sau bật máy vẫn đọc lại được bản cũ nguyên vẹn.

**Câu 6 (Senior hỏi):** *"Ở FreeRTOS hay Linux anh hay thấy dùng `pthread_mutex` hay `Semaphore` khóa tài nguyên chung. Lên chip ô tô đa nhân (ví dụ Core 0 chạy mạng CAN, Core 1 chạy điều khiển động cơ), nếu Core 1 cần đọc/ghi chung vùng nhớ với Core 0 thì `DisableInterrupt` có ăn thua không?"*
* **Gợi ý trả lời ghi điểm:**
  * Không ăn thua, vì tắt ngắt chỉ chặn được ngắt trên chính nhân đang chạy, nhân còn lại vẫn chạy song song và sửa bộ nhớ bình thường.
  * Trên đa nhân phải dùng *khóa xoay* phần cứng (Spinlock, gọi qua dịch vụ OS như `GetSpinlock` / `ReleaseSpinlock`) cho các đoạn cực ngắn, hoặc chuẩn hơn là tách riêng dữ liệu theo từng nhân và giao tiếp qua kênh *IOC* (Inter-OS-Application Communicator) do OS/RTE quản lý để tránh khóa chết và giảm nghẽn bus bộ nhớ.

---

### Vòng 3: Kiến Trúc An Toàn Thực Chiến Trên Xe (BMS / VCU / OTA)

**Câu 7 (Senior hỏi):** *"Nhìn sơ đồ phần cứng BMS thấy có con Precharge Relay mắc nối tiếp điện trở trước khi đóng Main Relay. Em giải thích dưới góc nhìn phần mềm xem tại sao MCU phải điều khiển tuần tự chứ không đóng thẳng Main Relay?"*
* **Gợi ý trả lời ghi điểm:**
  * Trong bộ biến tần (Inverter/VCU) có dàn tụ điện dung lượng rất lớn đang ở 0V. Nếu đóng thẳng Main Relay nối nguồn pin vài trăm Volt vào tụ rỗng, dòng điện nạp tức thời (*inrush current*) sẽ vọt lên hàng nghìn Ampe gây hồ quang điện, hàn dính chết tiếp điểm relay.
  * Phần mềm BMS phải đóng rơ-le phụ (Precharge) qua điện trở hạn dòng trước, liên tục đọc cảm biến điện áp hai đầu tụ. Chỉ khi điện áp tụ lên xấp xỉ điện áp pack pin (ví dụ đạt 90–95%) mới đóng Main Relay rồi ngắt Precharge. Nếu quá thời gian chờ mà điện áp không lên (tụ chập hoặc đứt dây), BMS hủy đóng và báo lỗi ngay.

**Câu 8 (Senior hỏi):** *"Làm Embedded Linux em quen kiểu cập nhật file qua mạng rồi reboot. Với ECU ô tô cập nhật từ xa (OTA), nếu đang nạp firmware mới mà xe mất sóng hoặc hết bình thì làm sao không biến cái hộp thành 'cục gạch' (brick)?"*
* **Gợi ý trả lời ghi điểm:**
  * Phải tách riêng vùng *Bootloader* bất biến và dùng kiến trúc phân vùng đôi *A/B Dual-Bank* (hoặc tối thiểu vùng tải tạm + vùng chạy chính).
  * Khi xe đang chạy bản A, firmware mới được tải âm thầm vào vùng B. Chỉ sau khi tải đủ 100%, kiểm tra chữ ký số và mã băm (Hash/Signature) khớp hoàn toàn thì Bootloader mới đổi cờ cho lần khởi động sau nhảy sang vùng B. Nếu đang tải mà rớt mạng hay mất nguồn, lần bật khóa tiếp theo Bootloader vẫn chạy lại bản A ổn định bình thường.

---

### Vòng 4: Góc Nhìn Mở Rộng — Thuật Toán Thực Chiến, Chẩn Đoán & Tối Ưu Năng Lượng

**Câu 9 (Senior hỏi):** *"Trong BMS, phương pháp đếm dòng (Coulomb Counting) để tính % pin (SoC) chạy vài ngày là bị trôi sai số (SoC drift). Em xử lý bài toán hiệu chỉnh lại SoC bằng cách nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Sai số cảm biến dòng tích lũy theo thời gian làm SoC lệch dần. Cách khắc phục chuẩn là kết hợp hiệu chỉnh bằng **đường cong điện áp hở mạch (OCV — Open Circuit Voltage)**: khi xe đỗ nghỉ đủ lâu (ví dụ > 2–4 tiếng cho hóa học pin ổn định), BMS đo điện áp tĩnh từng cell, tra bảng OCV–SoC theo nhiệt độ để hiệu chỉnh lại mốc SoC chuẩn rồi lưu xuống `NvM`.

**Câu 10 (Senior hỏi):** *"Trên chân ga điện tử gửi về VCU, sao người ta không dùng 1 cảm biến biến trở cho rẻ mà luôn phải kéo 2 dây tín hiệu (ví dụ một dây 0.5–4.5V, một dây 0.25–2.25V)?"*
* **Gợi ý trả lời ghi điểm:**
  * Chân ga liên quan trực tiếp đến tính mạng (ASIL D — tránh xe tự tăng ga ngoài ý muốn). Nếu chỉ có 1 dây, khi dây bị chập nguồn 5V hoặc đứt mass, VCU sẽ tưởng tài xế đạp hết ga.
  * Dùng 2 kênh độc lập có tỉ lệ chéo nhau giúp phần mềm `IoHwAb`/SWC luôn kiểm tra tính hợp lý (**Plausibility Check**): điện áp kênh 1 phải luôn bằng đúng 2 lần kênh 2 (trong sai số cho phép). Nếu lệch tỷ lệ, VCU lập tức cắt mô-men kéo hoặc chuyển sang chế độ *Limp-Home* chạy chậm an toàn và ghi mã lỗi `DEM`.

**Câu 11 (Senior hỏi):** *"Với hộp điều khiển thân xe (BCM), xe đỗ trong bãi cả tháng mà ắc quy 12V vẫn phải còn điện để đề nổ. Phần mềm quản lý mạng và ngủ nghỉ (`ComM` / `Nm`) đóng vai trò gì ở đây?"*
* **Gợi ý trả lời ghi điểm:**
  * Nếu giữ toàn bộ ECU thức thì dòng rò sẽ làm cạn bình ắc quy chỉ sau vài ngày.
  * Nhờ cơ chế **Network Management (CanNm)** và **ComM**: khi không còn chức năng nào yêu cầu giữ mạng (cửa đã khóa, đèn đã tắt), các ECU phối hợp gửi bản tin `Nm` thống nhất cho phép toàn mạng đi ngủ đồng bộ (`Prepare Bus-Sleep` -> `Bus-Sleep`), ngắt xung clock MCU và đưa CAN Transceiver về trạng thái chờ dòng cực thấp (vài trăm micro-ampe).

**Câu 12 (Senior hỏi):** *"Nếu một tín hiệu quan trọng như mô-men xoắn yêu cầu từ VCU gửi sang Inverter bị kẹt giá trị cũ do lỗi phần mềm bên gửi (nhưng gói CAN vẫn phát đều mỗi 10ms nên không bị Timeout), bên nhận phát hiện bằng cách nào?"*
* **Gợi ý trả lời ghi điểm:**
  * `Deadline Monitoring` của `COM` không bắt được lỗi này vì gói tin vẫn tới đều đặn. Cần bật bảo vệ **E2E (End-to-End Protection)**: bên gửi nhúng thêm bộ đếm **Alive Counter** (tăng sau mỗi lần cập nhật) và **CRC** vào payload. Bên nhận kiểm tra nếu thấy Counter đứng yên quá số chu kỳ cho phép hoặc CRC sai thì loại bỏ giá trị đó ngay lập tức.

**Câu 13 (Senior hỏi):** *"Khi một hộp BMS báo lỗi quá nhiệt pin lúc xe đang leo dốc rồi nguội đi hết lỗi, thợ sửa xe cắm máy vào đọc làm sao biết được lúc lỗi xảy ra dòng xả đang bao nhiêu A và nhiệt độ bao nhiêu độ?"*
* **Gợi ý trả lời ghi điểm:**
  * Nhờ tính năng **Freeze Frame (Snapshot Data)** của module `DEM`: ngay khoảnh khắc điều kiện lỗi chuyển sang thất bại, `DEM` tự động chụp lại các tín hiệu môi trường đã cấu hình sẵn (nhiệt độ cell cao nhất, dòng điện pack, điện áp, tốc độ xe) gắn kèm vào bản ghi DTC và lưu xuống `NvM`, giúp kỹ sư/thợ chẩn đoán tái hiện đúng bối cảnh lúc lỗi phát sinh.

**Câu 14 (Senior hỏi):** *"Khi nhiệt độ biến tần hoặc pin bắt đầu vượt ngưỡng an toàn (ví dụ > 65°C), tại sao VCU thường giảm công suất từ từ (Thermal Derating) thay vì ngắt phụp rơ-le cao áp ngay lập tức?"*
* **Gợi ý trả lời ghi điểm:**
  * Ngắt nguồn cao áp đột ngột khi xe đang chạy cao tốc hoặc đang vượt xe khác sẽ làm mất lực kéo tức thì, gây nguy hiểm cho người lái.
  * Chiến lược chuẩn là phân tầng cảnh báo: ở ngưỡng cảnh báo vừa phải, VCU thực hiện **Derating** (giới hạn dòng xả / công suất mô-tơ giảm dần) kèm bật đèn cảnh báo cho tài xế kịp tấp vào lề; chỉ khi chạm ngưỡng nguy hiểm cháy nổ hoặc ngắn mạch thì BMS mới buộc phải mở contactor ngắt khẩn cấp.
