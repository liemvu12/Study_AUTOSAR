# CHUYÊN ĐỀ 13: Kiến Trúc Đơn Nhân (Single-Core) & Đa Nhân (Multi-Core) Trong AUTOSAR Classic
## Masterclass Kỹ Nghệ Tầng Sâu: Cơ Chế Thực Thi Đơn Nhân, Lập Lịch Tĩnh Đa Nhân, Đồng Bộ Hóa Liên Nhân (Spinlock / IOC), Phân Bổ BSW Master-Satellite & Khám Nghiệm Thực Tế Mã Nguồn `as`

> 📚 **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> 🎯 **Định vị:** Dành cho BSW Integration Engineer, OS/RTE Architect, ECU Software Engineer (BMS / VCU / Gateway / ADAS)  
> 🔧 **Source Code đối chiếu thực tế:**  
> • [`as/build/nt/stm32f107vc/ascore/config/autosar.arxml`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml) & [`Os_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.h) (Cấu hình sạch & mã sinh target Silicon STM32F107VC)  
> • [`as/com/as.application/common/autosar.arxml`](../../as/com/as.application/common/autosar.arxml) & [`GenOS.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py) (Template `#ifdef USE_SMP` & bộ sinh cấu hình OS)  
> • [`as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h), [`kernel.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c), [`sched-fifo-smp.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/sched-fifo-smp.c) (Nhân `askar` OS & nhánh thử nghiệm SMP)  
> • [`as/com/as.infrastructure/system/kernel/askar/portable/arm64/portable.c`](../../as/com/as.infrastructure/system/kernel/askar/portable/arm64/portable.c) & [`startup.S`](../../as/com/as.infrastructure/system/kernel/askar/portable/arm64/startup.S) (Port ARM64 SMP)  
> • [`as/com/as.infrastructure/arch/common/arm/smp.c`](../../as/com/as.infrastructure/arch/common/arm/smp.c), [`spinlock.c`](../../as/com/as.infrastructure/arch/common/arm/spinlock.c), [`arch/virt/bsp/interrupt.c`](../../as/com/as.infrastructure/arch/virt/bsp/interrupt.c) (PSCI, Atomic Spinlock, GIC SGI)  
> • [`as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c) (Chiến lược Non-blocking Chunking trên Flash đơn nhân)  
> 📑 **Tiêu chuẩn tham chiếu:** AUTOSAR SWS OS / EcuM / RTE / Guide to BSW Distribution (R4.0 – R4.4), OSEK/VDX OS 2.2.3, ISO 26262-6 (Freedom From Interference)  
> 📍 **Vị trí tài liệu:** [`docs/theory/13_Single_Core_And_Multi_Core_AUTOSAR_Classic.md`](../../docs/theory/13_Single_Core_And_Multi_Core_AUTOSAR_Classic.md)

---

## Mục Lục
1. [Hệ Thống Đơn Nhân (Single-Core) Trong AUTOSAR Classic](#1-hệ-thống-đơn-nhân-single-core-trong-autosar-classic)
   - [1.1 Mô Hình Thực Thi Đơn Nhân & Lập Lịch OSEK/AUTOSAR](#11-mô-hình-thực-thi-đơn-nhân--lập-lịch-osekautosar)
   - [1.2 Bài Toán Bất Đồng Bộ & Non-Blocking State Machine (RAM vs Flash)](#12-bài-toán-bất-đồng-bộ--non-blocking-state-machine-ram-vs-flash)
   - [1.3 Cơ Chế Đồng Bộ Hóa Trên Đơn Nhân (IRQ Lock & Priority Ceiling)](#13-cơ-chế-đồng-bộ-hóa-trên-đơn-nhân-irq-lock--priority-ceiling)
2. [Hệ Thống Đa Nhân (Multi-Core) Chuẩn AUTOSAR Classic (R4.0 – R4.4+)](#2-hệ-thống-đa-nhân-multi-core-chuẩn-autosar-classic-r40--r44)
   - [2.1 Phá Vỡ Hiểu Nhầm Kinh Điển: SMP (Linux/Windows) vs AUTOSAR Partitioned Multi-Core](#21-phá-vỡ-hiểu-nhầm-kinh-điển-smp-linuxwindows-vs-autosar-partitioned-multi-core)
   - [2.2 Vòng Đời Khởi Động & Tắt Đa Nhân (`StartCore`, Barriers, `ShutdownAllCores`)](#22-vòng-đời-khởi-động--tắt-đa-nhân-startcore-barriers-shutdownallcores)
   - [2.3 Cơ Chế Đồng Bộ Hóa & Giao Tiếp Liên Nhân (`Spinlock`, `IOC`, Cross-Core IRQ)](#23-cơ-chế-đồng-bộ-hóa--giao-tiếp-liên-nhân-spinlock-ioc-cross-core-irq)
   - [2.4 Phân Bổ BSW Trên Đa Nhân (Master-Satellite) & Phần Cứng PFlash/DFlash](#24-phân-bổ-bsw-trên-đa-nhân-master-satellite--phần-cứng-pflashdflash)
   - [2.5 An Toàn Chức Năng ISO 26262 Trên Đa Nhân (FFI, MPU & Lockstep)](#25-an-toàn-chức-năng-iso-26262-trên-đa-nhân-ffi-mpu--lockstep)
3. [Bảng So Sánh Toàn Diện Đơn Nhân vs Đa Nhân Trong AUTOSAR Classic](#3-bảng-so-sánh-toàn-diện-đơn-nhân-vs-đa-nhân-trong-autosar-classic)
4. [Khám Nghiệm Thực Tế Dự Án `as` (`Study_AUTOSAR-main`): Đang Là Gì, Có Gì, Thiếu Gì?](#4-khám-nghiệm-thực-tế-dự-án-as-study_autosar-main-đang-là-gì-có-gì-thiếu-gì)
   - [4.1 Kết Luận Tổng Quát (`[FACT]`)](#41-kết-luận-tổng-quát-fact)
   - [4.2 Bản Đồ Cấu Hình Số Nhân Theo Từng Board Trong `as`](#42-bản-đồ-cấu-hình-số-nhân-theo-từng-board-trong-as)
   - [4.3 Bằng Chứng Những Gì Dự Án `as` Đang Có](#43-bằng-chứng-những-gì-dự-án-as-đang-có)
   - [4.4 Bằng Chứng Những Gì Dự Án `as` Đang Thiếu & Các Lỗi Hiện Hữu](#44-bằng-chứng-những-gì-dự-án-as-đang-thiếu--các-lỗi-hiện-hữu)
   - [4.5 Ma Trận Tổng Kết Thực Trạng & Lộ Trình Nâng Cấp Chuẩn AUTOSAR](#45-ma-trận-tổng-kết-thực-trạng--lộ-trình-nâng-cấp-chuẩn-autosar)
5. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến Đơn Nhân & Đa Nhân (Góc Nhìn Senior VN Hỏi Dân RTOS SMP / Linux Chuyển Sang)](#5-bộ-câu-hỏi-phỏng-vấn-thực-chiến-đơn-nhân--đa-nhân-góc-nhìn-senior-vn-hỏi-dân-rtos-smp--linux-chuyển-sang)

---

## 1. Hệ Thống Đơn Nhân (Single-Core) Trong AUTOSAR Classic

### 1.1 Mô Hình Thực Thi Đơn Nhân & Lập Lịch OSEK/AUTOSAR

Trên một vi điều khiển **đơn nhân (Single-Core)** như ARM Cortex-M3 (`STM32F107VC`, `LM3S6965`), tại bất kỳ thời điểm vật lý $t$ nào, **chỉ có duy nhất 1 luồng lệnh** được CPU thực thi (hoặc 1 Task đang ở trạng thái `RUNNING`, hoặc 1 ISR đang phục vụ ngắt).

Hệ điều hành AUTOSAR OS (kế thừa từ OSEK/VDX OS) vận hành hệ đơn nhân dựa trên các nguyên tắc cốt lõi:
* **Lập lịch ưu tiên chiếm quyền (Preemptive Priority-Based Scheduling):** Task có độ ưu tiên cao hơn khi chuyển sang `READY` sẽ lập tức chiếm CPU từ Task có độ ưu tiên thấp hơn (trừ trường hợp Task cấu hình `NON` preemptive hoặc đang giữ `RES_SCHEDULER`).
* **Hai lớp Task (`BCC1`/`BCC2` vs `ECC1`/`ECC2`):**
  * **Basic Task:** Chỉ có 3 trạng thái (`SUSPENDED`, `READY`, `RUNNING`), chạy xong tới `TerminateTask()`, có thể dùng chung System Stack để tiết kiệm RAM.
  * **Extended Task:** Có thêm trạng thái `WAITING` (`WaitEvent()`), bắt buộc phải cấp phát Stack riêng.
* **Hai cấp ngắt phần cứng (ISR Cat 1 vs ISR Cat 2):**
  * **Category 1:** Không gọi bất kỳ dịch vụ OS nào (`ActivateTask`, `SetEvent`), độ trễ cực thấp, thoát ngắt quay lại đúng điểm cũ.
  * **Category 2:** Được phép gọi dịch vụ OS để kích hoạt Task; khi thoát ISR (`ExitISR`), OS kiểm tra xem có Task ưu tiên cao hơn vừa sẵn sàng không để chuyển ngữ cảnh (Context Switch).

---

### 1.2 Bài Toán Bất Đồng Bộ & Non-Blocking State Machine (RAM vs Flash)

Vì chỉ có 1 CPU phục vụ đồng thời nhiều Task thời gian thực (điều khiển động cơ, đọc cảm biến, giao tiếp CAN, chẩn đoán UDS), **nguyên tắc sống còn trên hệ đơn nhân là không bao giờ để một tác vụ chậm (như xóa/ghi Flash mất 20–50ms) giữ chặt CPU (blocking)**.

Minh họa trực quan qua luồng báo lỗi DEM và lưu bền vững xuống Flash trên ECU đơn nhân:

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TIME-SLICING ĐƠN NHÂN (SINGLE-CORE): GHI RAM TỨC THÌ -> ĐẨY FLASH BẤT ĐỒNG BỘ (32B / CHUNK 8B) │
├──────────┬───────────────────────────┬───────────────────────────────────────────────────────────┤
│ TIME     │ TASK (CALL #)             │ FLOW THỰC THI & BIẾN ĐỔI TRẠNG THÁI (Single-Core)         │
├──────────┼───────────────────────────┼───────────────────────────────────────────────────────────┤
│ t = 0ms  │ TaskApp (Event)           │ SWC -> Dem_ReportErrorStatus()                            │
│          │                           │   ├─► Ghi RAM (eventStatusBuffer[]) [~vài µs]             │
│          │                           │   │   ► Runtime & UDS 0x19 dùng NGAY -> nhả CPU           │
│          │                           │   └─► Fast-Path (NvM rảnh): gọi NvM_WriteBlock() ngay;    │
│          │                           │       Busy-Path (NvM bận): bật FFIsModified = TRUE        │
│ 0..10ms  │ (Task khác / Idle)        │ -- [CPU trả Scheduler cho CAN, điều khiển chạy xen kẽ] -- │
│          │                           │                                                           │
│ t = 10ms │ SchM_BswService (Call #1) │ runMemory() [chạy trước] -> Dem_MainFunction() [chạy sau] │
│          │                           │   • Busy-Path: Dem_Main -> NvM_WriteBlock() (Queue:PEND)  │
│          │                           │   • Fast-Path: NvM -> Fee -> Fls ghi Chunk #1 (8/32B)     │
│ t = 20ms │ SchM_BswService (Call #2) │ Fls_MainFunction() -> [SRAM] Ghi Chunk #2 (16/32B), thoát │
│ t = 30ms │ SchM_BswService (Call #3) │ Fls_MainFunction() -> [SRAM] Ghi Chunk #3 (24/32B), thoát │
│ t = 40ms │ SchM_BswService (Call #4) │ Fls_MainFunction() -> [SRAM] Ghi Chunk #4 (32/32B)        │
│          │                           │   ├─ [Polling=OFF]: FlsJobEndNotification -> Fee -> NvM   │
│          │                           │   └─ [Polling=ON] : Đặt MEMIF_JOB_OK, chờ chu kỳ kế       │
│ t = 50ms │ SchM_BswService (Call #5) │ [Polling=ON] Fee_Main -> Fls_GetJobResult() == OK         │
│          │                           │   └─► NvM_MainFunction() chốt Block: NVM_REQ_OK ✔         │
└──────────┴───────────────────────────┴───────────────────────────────────────────────────────────┘
```

> **⚠️ Điểm kỹ thuật quan trọng với Internal Flash đơn nhân:** Khác với ngoại vi có DMA (SPI, UART, CAN) nơi CPU chỉ ghi thanh ghi rồi rút lui hoàn toàn, trên **Flash nội của MCU như STM32F107**, khi đang nạp/xóa Flash, CPU không được đọc lệnh từ chính vùng Flash đó (tránh treo bus). Do đó [`stm32f1/mcal/Fls.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L497-L553) phải đặt hàm nạp trong SRAM (`Fls_LL_ProgramHalfWord_RAM`) và chia nhỏ tác vụ ghi thành từng lát mỏng `8 byte` mỗi chu kỳ `Fls_MainFunction()`:

```c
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
```
*(Trích nguyên văn từ [`as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c: L497-L553`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L497-L553))*

---

### 1.3 Cơ Chế Đồng Bộ Hóa Trên Đơn Nhân (IRQ Lock & Priority Ceiling)

Trên hệ đơn nhân, tranh chấp tài nguyên (Race Condition) chỉ xảy ra theo **2 kịch bản**:
1. **Task vs ISR (hoặc ISR thấp vs ISR cao):** Cả hai cùng đọc/ghi một biến hoặc RingBuffer (ví dụ `Can_Write` ở Task và `Can_TxIsr` ở ngắt).
   * **Giải pháp:** Khóa ngắt cục bộ trong vùng găng cực ngắn (`DisableAllInterrupts()` / `SuspendAllInterrupts()`, trong codebase `as` là `Irq_Save(imask)` / `Irq_Restore(imask)`). Vì chỉ có 1 nhân, khi đã tắt ngắt thì **chắc chắn 100% không một Task hay ISR nào khác có thể chen ngang**.
2. **Task vs Task:** Hai Task khác độ ưu tiên cùng dùng chung vùng dữ liệu.
   * **Giải pháp:** Dùng **OSEK Resource (`GetResource` / `ReleaseResource`)** theo giao thức **Priority Ceiling Protocol (PCP)** — tự động nâng trần ưu tiên của Task đang giữ Resource lên bằng mức cao nhất của mọi Task dùng Resource đó, triệt tiêu cả **Priority Inversion** lẫn **Deadlock** mà **không cần tắt ngắt phần cứng**.

> **💡 Tại sao KHÔNG dùng Spinlock trên hệ đơn nhân?**  
> Nếu Task A giữ Spinlock rồi bị Task B (ưu tiên cao hơn) chiếm quyền trên cùng 1 nhân CPU, Task B nhảy vào vòng lặp `while` chờ biến `lock` bằng `1` để đợi Task A nhả khóa — nhưng Task A lại không bao giờ được chạy tiếp vì Task B đang chiếm mất CPU duy nhất $\Rightarrow$ **Treo cứng hệ thống (Single-Core Deadlock) ngay lập tức!**

#### 💡 Tổng Hợp Bản Chất Hệ Thống Đơn Nhân AUTOSAR Classic

> **🎯 Một câu chốt bản chất:** Trên ECU đơn nhân chỉ có một dòng thực thi duy nhất tại mọi thời điểm, nên mọi thao tác chậm phải tách khỏi Task nghiệp vụ bằng **RAM đệm + State Machine chia mảnh (`Chunking`)**, và mọi tranh chấp dữ liệu chỉ cần **khóa ngắt ngắn (`Irq_Save`) hoặc trần ưu tiên (`PCP`)** mà tuyệt đối không dùng Spinlock.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Chỉ có 1 CPU vật lý (Single Execution Stream):** Một Task giữ CPU quá lâu sẽ làm trễ toàn bộ hệ thống; còn khóa vòng (`busy-wait`) sẽ tự khóa chết chính CPU duy nhất đó.<br>• **Độ trễ chênh lệch giữa RAM (ns) và Flash (ms):** Flash nội cần hàng chục mili-giây để xóa/nạp và gây treo bus nếu đọc lệnh cùng bank $\Rightarrow$ buộc phải dùng State Machine bất đồng bộ và thực thi hàm nạp trong SRAM. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Tác vụ nhanh (Task App / ISR):** Cập nhật trạng thái runtime ngay vào RAM (`Dem_ReportErrorStatus`) hoặc đẩy hàng đợi rồi trả CPU tức thì.<br>• **Chặng 2 — Điều phối BSW chu kỳ (`MainFunction`):** `NvM` / `Fee` / `Fls` tiến từng bước nhỏ qua từng chu kỳ 10ms (`chunkSize` bằng `8` bytes trong SRAM).<br>• **Chặng 3 — Bảo vệ vùng găng:** Dùng `GetResource` (PCP) giữa các Task và `Irq_Save`/`Irq_Restore` giữa Task và ISR. |
| **3. Lợi ích đạt được** | • **Đảm bảo tính thời gian thực (Real-time Determinism):** Các Task điều khiển khẩn cấp không bao giờ bị nghẽn bởi thao tác ghi Flash.<br>• **Chi phí phần cứng & độ phức tạp thấp:** Không tốn tài nguyên đồng bộ liên nhân, phù hợp ECU cỡ nhỏ/vừa (Body, Seat, BMS phụ, STM32/S32K1). |

---

## 2. Hệ Thống Đa Nhân (Multi-Core) Chuẩn AUTOSAR Classic (R4.0 – R4.4+)

Trong các ECU hiệu năng cao (VCU xe điện, Central Gateway, Powertrain, Chassis/ADAS trên **Infineon AURIX TriCore TC3xx/TC4xx**, **NXP S32K3/S32G**, **Renesas RH850**), kiến trúc AUTOSAR Classic hỗ trợ chính thức hệ **Multi-Core** từ phiên bản R4.0 trở đi.

### 2.1 Phá Vỡ Hiểu Nhầm Kinh Điển: SMP (Linux/Windows) vs AUTOSAR Partitioned Multi-Core

Đây là điểm dễ nhầm lẫn nhất khi kỹ sư chuyển từ lập trình OS đa dụng sang AUTOSAR Classic:

* **Hiểu nhầm phổ biến:** *"Các nhân dùng chung 1 codebase, khi chạy thấy nhân 0 bận thì OS tự bốc Task quăng sang nhân 1 cho cân bằng tải; hoặc bình thường chỉ chạy 1 nhân chính, khi nào có IPC mới đánh thức nhân phụ."*
* **Thực tế chuẩn AUTOSAR Classic (Partitioned / Static Core Assignment):**
  1. **Thường biên dịch từ 1 project / 1 ảnh Flash chung**, mỗi nhân khởi động vào bảng vector và vùng stack riêng của nó.
  2. **KHÔNG CÓ Dynamic Task Migration (không nhảy Task giữa các nhân lúc runtime):** Ngay từ bước cấu hình **ARXML**, mỗi `OsApplication` và mỗi `Task` được **gán cứng (pinning)** vào đúng một `CoreId` (`Core 0`, `Core 1`, `Core 2`...). `Task_Motor_1ms` đã gán cho `Core 1` thì vĩnh viễn chạy trên `Core 1`, kể cả khi `Core 0` đang nhàn rỗi 100%.
  3. **Tất cả các nhân chạy SONG SONG ĐỘC LẬP liên tục:** Mỗi nhân sở hữu một bộ lập lịch OS (Scheduler), bảng Ready Queue, bộ đếm Tick riêng. Tại cùng một thời điểm, `Core 0`, `Core 1`, `Core 2` đồng thời thực thi các Task của riêng mình.

```text
Thời gian (t) ──────────────────────────────────────────────────────────►

Core 0 (OS Core 0): [CanIf]──[NvM_Main]──[Fls_Main (8B)]──[Idle]──[Com]──►
Core 1 (OS Core 1): [Motor_1ms]──[Idle]──[Motor_1ms]──[Motor_1ms]────────►
Core 2 (OS Core 2): [BMS_10ms]────────────[Idle]──────────[BMS_10ms]─────►
                         ▲
                         │ (Chỉ khi Core 1 cần nhờ Core 0 ghi Flash / gửi CAN)
                         └────► Mới đẩy dữ liệu qua IOC / Shared RAM + Spinlock
```

**Vì sao AUTOSAR Classic CẤM Dynamic Task Migration kiểu SMP?**
1. **Tính tất định (Determinism) & WCET:** Nếu Task tự di chuyển giữa các nhân, thời gian thực thi xấu nhất (WCET) không còn đo đạc cố định được do hiệu ứng Cache miss và tranh chấp bus.
2. **Cách ly an toàn ISO 26262 (Freedom From Interference):** Ví dụ `Core 1` chạy phần mềm phanh/lái **ASIL-D** được khóa cứng vùng nhớ bằng MPU, còn `Core 0` chạy truyền thông/lưu trữ **QM/ASIL-B** — nếu Task tự nhảy qua lại giữa các nhân sẽ phá vỡ ranh giới an toàn.
3. **Tối ưu phần cứng cục bộ:** Mỗi nhân trong MCU ô tô có bộ nhớ cục bộ siêu nhanh (Local Scratchpad RAM như DSPR/PSPR trên TriCore) và đường ngắt phần cứng đấu nối trực tiếp vào nhân đó.

---

### 2.2 Vòng Đời Khởi Động & Tắt Đa Nhân (`StartCore`, Barriers, `ShutdownAllCores`)

Để tránh tình trạng nhân phụ chạy vào RAM chưa khởi tạo hoặc truy cập ngoại vi trước khi Master Core thiết lập xong Clock/PLL, chuẩn AUTOSAR OS quy định trình tự khởi động đồng bộ nghiêm ngặt qua **2 Hàng rào đồng bộ (Synchronization Barriers)**:

```text
[Master Core (Core 0)]                              [Slave Core (Core 1, Core 2...)]
  1. Boot ROM / Startup, Init Clock/RAM dùng chung
  2. Gọi StartCore(OS_CORE_ID_1, &status) ──────────►  Reset / Thoát trạng thái Halt
  3. Gọi StartOS(AppMode)                              Chạy startup cục bộ -> StartOS(AppMode)
     │                                                    │
     ▼                                                    ▼
  ══════════════ [SYNCHRONIZATION BARRIER 1] ═════════════ (Chờ mọi AUTOSAR Core vào StartOS)
     │                                                    │
     ▼                                                    ▼
  Chạy StartupHook() cục bộ trên Core 0                Chạy StartupHook() cục bộ trên Core 1
     │                                                    │
     ▼                                                    ▼
  ══════════════ [SYNCHRONIZATION BARRIER 2] ═════════════ (Đảm bảo StartupHook mọi Core đã xong)
     │                                                    │
     ▼                                                    ▼
  Bật lịch Task & Ngắt trên Core 0                     Bật lịch Task & Ngắt trên Core 1
```

* **Các API chuẩn AUTOSAR OS cho vòng đời đa nhân:**
  * `StartCore(CoreID, &Status)` / `StartNonAutosarCore(CoreID, &Status)`: Đánh thức các nhân trước khi gọi `StartOS()`.
  * `GetCoreID(void)`: Trả về ID của nhân đang thực thi (`OS_CORE_ID_MASTER` bằng `0`, `1`, `2`...).
  * `GetNumberOfActivatedCores(void)`: Tổng số nhân AUTOSAR đang hoạt động.
  * `ShutdownAllCores(StatusType Error)`: Khi một nhân phát hiện lỗi nghiêm trọng (ProtectionHook/Fatal Error), ra lệnh tắt đồng bộ toàn bộ các nhân trên ECU.

---

### 2.3 Cơ Chế Đồng Bộ Hóa & Giao Tiếp Liên Nhân (`Spinlock`, `IOC`, Cross-Core IRQ)

Trên hệ đa nhân, **khóa ngắt cục bộ (`Irq_Save`) KHÔNG CÒN ĐỦ**, vì lệnh tắt ngắt trên Core 0 hoàn toàn không ngăn được Core 1 đang chạy song song đọc/ghi vào cùng một vùng Shared RAM. AUTOSAR cung cấp 3 cơ chế chuẩn:

#### A. Spinlock (`GetSpinlock`, `TryToGetSpinlock`, `ReleaseSpinlock`)
* **Bản chất:** Dùng lệnh nguyên tử phần cứng (**Atomic Read-Modify-Write** như `LDREX/STREX` trên ARMv7, `LDAXR/STXR` trên ARMv8, `CMPSWAP` trên TriCore) để xoay vòng kiểm tra cờ khóa cho tới khi chiếm được quyền truy cập Shared RAM.
* **Quy tắc vàng bắt buộc:**
  1. **Chỉ giữ cực ngắn:** Chỉ bọc thao tác copy vài biến/struct trong Shared RAM (vài micro-giây); **tuyệt đối không** gọi hàm chờ hay `TerminateTask` khi đang giữ Spinlock.
  2. **Kết hợp khóa ngắt cục bộ (`LOCK_ALL_INTERRUPTS` / `LOCK_CAT2_INTERRUPTS`):** Nếu Core 0 vừa chiếm Spinlock xong mà bị một ISR ngay trên Core 0 ngắt ngang, và ISR đó cũng đòi chiếm đúng Spinlock ấy (hoặc làm Core 0 chậm nhả khóa khiến Core 1 treo chờ), hệ thống sẽ deadlock!
  3. **Tuân thủ thứ tự khóa lồng nhau (Lock Ordering):** Nếu một Task cần giữ 2 Spinlock cùng lúc, ARXML bắt buộc khai báo thứ tự kế thừa (`OsSpinlockSuccessor`) để OS kiểm tra và chặn lỗi `E_OS_INTERFERENCE_DEADLOCK` / `E_OS_NESTING_DEADLOCK`.

#### B. IOC — Inter-OS-Application Communicator
* **Bản chất:** Khi `SWC_A` (trên Core 1) giao tiếp với `SWC_B` (trên Core 0) qua cổng Sender-Receiver hoặc Client-Server, **bộ sinh mã RTE tự động chuyển lời gọi `Rte_Write` / `Rte_Send` thành `IocWrite` / `IocSend`** thay vì ghi thẳng biến toàn cục.
* **Ưu điểm:** `IOC` là dịch vụ thuộc nhân OS nên được phép vượt qua hàng rào bảo vệ bộ nhớ MPU giữa các `OsApplication` khác nhân, tự động đóng gói hàng đợi (queued 1:N hoặc unqueued last-is-best) và tự quản lý khóa đồng bộ bên trong.

#### C. Cross-Core OS Services & Inter-Core Interrupt (ICI / SGI)
* Khi Core 1 gọi `ActivateTask(Task_On_Core0)` hoặc `SetEvent(Task_On_Core0, EventMask)`:
  1. OS trên Core 1 ghi yêu cầu vào hàng đợi của Core 0 (có Spinlock bảo vệ).
  2. Core 1 kích hoạt **ngắt phần mềm liên nhân (Inter-Core Interrupt / ARM GIC SGI)** bắn sang Core 0.
  3. Core 0 nhận ngắt ICI, chạy bộ lập lịch cục bộ của Core 0 để đánh thức `Task_On_Core0`.

---

### 2.4 Phân Bổ BSW Trên Đa Nhân (Master-Satellite) & Phần Cứng PFlash/DFlash

Một ECU đa nhân **không nhân bản toàn bộ BSW lên mọi nhân** cho những tài nguyên vật lý chỉ có một (1 bộ điều khiển Flash, 1 bộ thu phát CAN/Ethernet). Kiến trúc chuẩn AUTOSAR áp dụng mô hình **Master-Satellite (hoặc Partitioned BSW)**:

* **Master Core (`Core 0`):** Ôm toàn bộ **Memory Stack** (`NvM`, `Fee`, `Fls`), **Communication Stack** (`Com`, `PduR`, `CanIf`, `Can`) và **Master DEM / EcuM**.
* **Satellite Cores (`Core 1`, `Core 2`...):** Chạy các SWC ứng dụng thời gian thực (Motor Control, Inverter, BMS Algorithm) + **Satellite DEM** (hoặc RTE Proxy).
* **Lợi thế phần cứng MCU ô tô (PFlash vs DFlash):** Trên MCU đa nhân ô tô (như AURIX TriCore TC3xx), **PFlash (Program Flash)** chứa mã lệnh và **DFlash (Data Flash)** chứa dữ liệu EEPROM giả lập được tách rời hoàn toàn thành các bank độc lập. Khi `Core 0` ghi DFlash qua `Fls`, `Core 1` và `Core 2` vẫn đọc lệnh từ PFlash chạy song song 100% mà **không bị stall bus**.

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   THỰC THI SONG SONG ĐA NHÂN (MULTI-CORE): SATELLITE CORE 1 (PFLASH) <-> MASTER CORE 0 (DFLASH)  │
├──────────┬───────────────────────────────────────────┬───────────────────────────────────────────┤
│ TIME     │ CORE 1 (App / PFlash)                     │ CORE 0 (Master BSW / DFlash)              │
├──────────┼───────────────────────────────────────────┼───────────────────────────────────────────┤
│ t = 0ms  │ [Task_App_1ms — Call #k]                  │ [Task_BSW_10ms / Idle]                    │
│          │ SWC -> Dem_ReportErrorStatus() (Satellite)│   (Đang chạy tác vụ khác của Core 0)      │
│          │   ├─► Ghi RAM Core 1 (dùng ngay)          │                                           │
│          │   └─► IocSend() / Spinlock ===============╪==► (Nạp vào IOC Queue / Shared RAM)       │
│          │ ► Thoát ngay, chạy tiếp 1ms không dừng    │                                           │
│          │                                           │                                           │
│ t = 10ms │ [Task_App_1ms — Call #k+10]               │ [Task_BSW_10ms — Call #1]                 │
│          │ (Chạy Motor/BMS 1ms song song 100%)       │ Master Dem_Main -> đọc IOC -> NvM_Write() │
│          │                                           │                             └─► PENDING   │
│ t = 20.. │ [Task_App_1ms — Call #k+20..50]           │ [Task_BSW_10ms — Call #2..5]              │
│     50ms │ (Đọc code từ [PFlash] — 0% bị stall!)     │ NvM_Main -> Fee_Main -> Fls_Main -> DFlash│
│          │                                           │                                           │
│ t = 50/  │ [Task_App_1ms]                            │ [Task_BSW_10ms — Call #5/6]               │
│     60ms │ ◄== (Đọc cờ qua IOC nếu cần) =============╪== JobEnd / GetJobResult -> NVM_REQ_OK ✔   │
└──────────┴───────────────────────────────────────────┴───────────────────────────────────────────┘
```

---

### 2.5 An Toàn Chức Năng ISO 26262 Trên Đa Nhân (FFI, MPU & Lockstep)

* **Freedom From Interference (FFI):** Cho phép gộp phần mềm khác mức an toàn (Mixed-Criticality) lên cùng 1 con chip: ví dụ `Core 0` chạy Diagnostics/OTA (**QM / ASIL-B**), `Core 1` chạy điều khiển mô-men xoắn/phanh (**ASIL-D**).
* **MPU (Memory Protection Unit) & Timing Protection:** Mỗi `OsApplication` (thuộc `Trusted` hoặc `Non-Trusted`) chỉ được phép ghi vào vùng RAM được cấp phát trên nhân của mình; mọi hành vi trỏ nhầm con trỏ từ Core 0 sang RAM của Core 1 bị phần cứng MPU chặn đứng và ném vào `ProtectionHook()`.
* **Lockstep Core:** Các nhân chạy ASIL-D thường có một nhân "bóng" (Checker Core) chạy trễ vài chu kỳ clock để so sánh từng kết quả tính toán theo phần cứng nhằm phát hiện lỗi bit ngẫu nhiên (Random Hardware Fault).

#### 💡 Tổng Hợp Bản Chất Kiến Trúc Đa Nhân AUTOSAR Classic

> **🎯 Một câu chốt bản chất:** AUTOSAR Classic Multi-Core không phải là SMP cân bằng tải động như Linux, mà là kiến trúc **gán cứng Task tĩnh theo từng nhân (`Static Core Assignment`)** để mọi nhân chạy song song tất định, giao tiếp qua **hàng rào dữ liệu an toàn (`IOC` / `Spinlock`)**, và tập trung tài nguyên phần cứng dùng chung (`Flash`, `CAN`) về một **Master Core**.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Yêu cầu tất định thời gian thực (WCET) & ISO 26262 FFI:** Không thể để Task tự nhảy ngẫu nhiên giữa các nhân vì sẽ phá vỡ bảo vệ bộ nhớ MPU, mất dữ liệu Local RAM và làm sai lệch thời gian đáp ứng an toàn.<br>• **Phần cứng dùng chung chỉ có một (1 Flash / 1 CAN Controller):** Nhiều nhân cùng ghi trực tiếp sẽ gây xung đột bus và hỏng dữ liệu. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Gán cứng tĩnh (Static Partitioning):** ARXML cố định mỗi Task/SWC vào 1 Core; `StartCore()` + 2 Synchronization Barriers đồng bộ mọi nhân trước khi chạy.<br>• **Chặng 2 — Giao tiếp xuyên nhân an toàn:** Dùng `IOC` (do RTE sinh) hoặc `Shared RAM + Spinlock + khóa ngắt` kèm Cross-Core IRQ (`ICI`/`SGI`).<br>• **Chặng 3 — Phân bổ Master-Satellite:** Master Core (`Core 0`) độc quyền Memory/Com Stack và ghi `DFlash`; Satellite Cores tập trung thuật toán thời gian thực trên `PFlash`. |
| **3. Lợi ích đạt được** | • **Song song thực sự nhưng vẫn tất định:** Tăng mạnh năng lực tính toán (Motor 1ms + BMS + Gateway chạy đồng thời) mà không đánh đổi độ an toàn.<br>• **Hỗ trợ Mixed-Criticality:** Cách ly phần mềm ASIL-D và QM trên cùng một ECU, giảm số lượng ECU vật lý trên xe. |

---

## 3. Bảng So Sánh Toàn Diện Đơn Nhân vs Đa Nhân Trong AUTOSAR Classic

| Tiêu Chí Kỹ Thuật | Hệ Đơn Nhân (Single-Core) | Hệ Đa Nhân (AUTOSAR Classic Multi-Core) |
|---|---|---|
| **Mô hình lập lịch** | 1 Scheduler duy nhất quản lý toàn bộ Task trên 1 CPU. | Mỗi nhân có 1 Scheduler & Ready Queue riêng, chạy song song độc lập. |
| **Phân bổ Task** | Tất cả chạy trên Core 0. | **Gán cứng tĩnh (Static Core Assignment)** trong ARXML (không di cư động kiểu SMP). |
| **Khóa bảo vệ dữ liệu** | `Irq_Save` / `Irq_Restore` (tắt ngắt) + OSEK Resource (PCP). **Cấm dùng Spinlock**. | **Spinlock** (atomic `LDREX`/`STREX` + khóa ngắt cục bộ) cho Shared RAM; `GetResource` chỉ dùng nội bộ 1 nhân. |
| **Giao tiếp giữa các SWC** | Biến toàn cục / RTE Buffer trực tiếp trong RAM. | Trong cùng 1 nhân: RTE Buffer trực tiếp; **Khác nhân: bắt buộc qua `IOC`** (`IocSend`/`IocWrite`). |
| **Khởi động & Tắt ECU** | `EcuM_Init()` $\rightarrow$ `StartOS()` $\rightarrow$ `EcuM_StartupTwo()`. | Master Core gọi `StartCore()` $\rightarrow$ **2 Synchronization Barriers** $\rightarrow$ `ShutdownAllCores()`. |
| **Phân bổ BSW Stack** | 1 nhân chạy toàn bộ `Com`, `Dcm`, `Dem`, `NvM`, `Fee`, `Fls`. | **Master-Satellite:** Core 0 giữ độc quyền Memory/Com Stack; Core phụ dùng Satellite/Proxy. |
| **Ghi Flash & RWW Stall** | 1 khối Flash chung (như STM32F107): phải nhảy vào **SRAM** ghi chunk 8-byte để tránh treo CPU. | MCU đa nhân ô tô tách **PFlash** (code) và **DFlash** (data): Core 0 ghi DFlash không làm stall Core 1/2. |
| **An toàn ISO 26262 (FFI)** | Cách ly hạn chế trên cùng CPU (dùng MPU/Timing Protection đơn nhân). | Cách ly cứng theo từng nhân + MPU từng `OsApplication` + Lockstep Core cho ASIL-D. |
| **Tính tất định (WCET)** | Dễ phân tích nhất vì không có tranh chấp bus liên nhân. | Cao (nhờ gán cứng tĩnh), nhưng cần tính thêm độ trễ bus/Shared RAM & Spinlock wait. |
| **Độ phức tạp Debug** | Thấp: 1 Program Counter, 1 Call Stack. | Cao: nhiều PC/Stack song song, dễ gặp lỗi Cache Coherency, Deadlock Spinlock, lệch Barrier. |
| **Phân khúc ECU điển hình** | Body, Cửa, Ghế, Đèn, Cảm biến thông minh, ECU học tập/prototype. | VCU, BMS chính, Inverter, ADAS Domain Controller, Central Gateway, Powertrain. |

---

## 4. Khám Nghiệm Thực Tế Dự Án `as` (`Study_AUTOSAR-main`): Đang Là Gì, Có Gì, Thiếu Gì?

Áp dụng phương pháp **Strict Forensic Mode** (`code-trace-forensic`), toàn bộ kết luận dưới đây được xác thực trực tiếp trên mã nguồn C, ARXML, Assembly và Python Generator của dự án `as`.

### 4.1 Kết Luận Tổng Quát (`[FACT]`)

1. **Toàn bộ các target build chính thức của dự án `as`** (`stm32f107vc`, `lm3s6965evb`, `posix`) hiện tại là **hệ thống ĐƠN NHÂN 100%** với `CPU_CORE_NUMBER = 1`.
2. **Dự án `as` CÓ chứa một nhánh thử nghiệm đa nhân (`USE_SMP`)** trong nhân OS tự viết `askar` (dành riêng cho kiến trúc **ARM64 QEMU `board.virt`**), nhưng **nhánh này đi theo hướng Hybrid SMP (có `OS_ON_ANY_CPU` + Big Kernel Spinlock)** chứ **không phải** chuẩn AUTOSAR Classic Static Partitioned Multi-Core, và hiện **đang dang dở / có lỗi chặn thực thi**.
3. **Ở tầng BSW (`Com`, `CanIf`, `Dcm`, `Dem`, `NvM`, `Fee`, `Fls`, `EcuM`, `SchM`) và RTE:** Dự án `as` **thiếu 100%** cơ chế đa nhân (0 file có hỗ trợ Multi-Core).

---

### 4.2 Bản Đồ Cấu Hình Số Nhân Theo Từng Board Trong `as`

| Board Target | Kiến Trúc CPU | Nhân OS Mặc Định | Cấu Hình Đa Nhân Thực Tế | Bằng Chứng Mã Nguồn |
|---|---|---|---|---|
| **`stm32f107vc`** (Silicon thật) | ARM Cortex-M3 | `ASKAR` | **Đơn nhân (`CPU_CORE_NUMBER = 1`)** | [`board.stm32f107vc/SConscript: L10-L22`](../../as/com/as.application/board.stm32f107vc/SConscript#L10-L22), [`Os_Cfg.h: L39`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.h#L39) |
| **`lm3s6965evb`** (QEMU) | ARM Cortex-M3 | `ASKAR` | **Đơn nhân (`CPU_CORE_NUMBER = 1`)** | [`board.lm3s6965evb/SConscript: L20-L33`](../../as/com/as.application/board.lm3s6965evb/SConscript#L20-L33), [`Os_Cfg.h: L39`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h#L39) |
| **`posix`** (Windows/Linux Host) | x86 / x64 Host | `ASKAR` | **Đơn nhân** (không bật `USE_SMP`) | [`board.posix/SConscript: L70-L80`](../../as/com/as.application/board.posix/SConscript#L70-L80) |
| **`virt`** (QEMU ARM64) | ARM Cortex-A57 (`-smp 2`) | `ASKAR` | **Có hạ tầng SMP thử nghiệm, nhưng chưa bật `'SMP'` trong `MODULES` mặc định** | [`board.virt/SConscript: L23-L61`](../../as/com/as.application/board.virt/SConscript#L23-L61), [`arch/virt/Kconfig: L3-L5`](../../as/com/as.infrastructure/arch/virt/Kconfig#L3-L5) |
| **`s3c2440a`** | ARM920T | `TRAMPOLINE` | Đơn nhân (chỉ port cho `s3c2440a`) | [`board.s3c2440a/SConscript: L22-L29`](../../as/com/as.application/board.s3c2440a/SConscript#L22-L29), [`trampoline/SConscript: L27-L35`](../../as/com/as.infrastructure/system/kernel/trampoline/SConscript#L27-L35) |

---

### 4.3 Bằng Chứng Những Gì Dự Án `as` Đang Có

#### 1. Cấu hình Đơn nhân thực tế trên Target chính (ARXML sạch + Generated C Code)
Trên target `stm32f107vc`, file ARXML sạch sau tiền xử lý xác định rõ hệ thống chỉ có 1 nhân và mọi Task đều gắn `Cpu="0"`:

```xml
<OS>
<General Comment="Not Used" Conformance="ECC1" ErrorHook="ErrorHook" PTHREAD="32" PTHREAD_PRIORITY="32" PostTaskHook="PostTaskHook" PreTaskHook="PreTaskHook" ProtectionHook="NULL" ShutdownHook="ShutdownHook" StartupHook="StartupHook" Status="EXTENDED"
CPU_CORE_NUMBER="1"
/>
<ApplicationModeList Max="TBD">
<ApplicationMode Comment="*" Name="OSDEFAULTAPPMODE" />
</ApplicationModeList>
<ApplicationList Max="TBD">
<Application Comment="*" Name="OsDefaultApp" RestartTask="SchM_Startup" Trusted="True" UseRestartTask="True" />
</ApplicationList>
<TaskList Max="TBD">
<Task Activation="1" Application="OsDefaultApp" Autostart="True" Comment="*" Cpu="0" Name="SchM_Startup" Priority="7" Schedule="FULL" StackSize="2048">
<ApplicationModeList Max="TBD">
<ApplicationMode Comment="*" Name="OSDEFAULTAPPMODE" />
</ApplicationModeList>
</Task>
<Task Activation="1" Application="OsDefaultApp" Autostart="False" Comment="*" Cpu="0" Name="SchM_BswService" Priority="8" Schedule="FULL" StackSize="2048">
</Task>
</TaskList>
```
*(Trích nguyên văn từ [`as/build/nt/stm32f107vc/ascore/config/autosar.arxml: L3-L21`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml#L3-L21))*

Và đây là **Generated C Code** sinh ra tương ứng tại [`as/build/nt/stm32f107vc/ascore/config/Os_Cfg.h: L39-L48`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.h#L39-L48):

```c
#define CPU_CORE_NUMBER 1
#define OS_STATUS EXTENDED


#define PRIORITY_NUM (OS_PTHREAD_PRIORITY+10)
#define ACTIVATION_SUM (23+OS_PTHREAD_NUM)
#define MULTIPLY_TASK_PER_PRIORITY
#define SEQUENCE_MASK 0x7u
#define SEQUENCE_SHIFT 3
#define MULTIPLY_TASK_ACTIVATION
```

#### 2. Template `#ifdef USE_SMP` trong ARXML gốc & Bộ sinh mã `GenOS.py`
Trong file template tiền xử lý [`as/com/as.application/common/autosar.arxml: L5-L37`](../../as/com/as.application/common/autosar.arxml#L5-L37), tác giả đã dự phòng nhánh `USE_SMP` với `CPU_CORE_NUMBER="2"` và một Task nhàn rỗi cho nhân 1 (`TaskIdle2`, `Cpu="1"`):

```xml
<General Comment="Not Used" Conformance="ECC1" ErrorHook="ErrorHook" PTHREAD="32" PTHREAD_PRIORITY="32" PostTaskHook="PostTaskHook" PreTaskHook="PreTaskHook" ProtectionHook="NULL" ShutdownHook="ShutdownHook" StartupHook="StartupHook" Status="EXTENDED" 
#ifdef USE_SMP
CPU_CORE_NUMBER="2"
#else
CPU_CORE_NUMBER="1"
#endif
/>
```
```xml
#ifdef USE_SMP
<Task Activation="1" Application="OsDefaultApp" Autostart="True" Comment="*" Cpu="1" Name="TaskIdle2" Priority="0" Schedule="FULL" StackSize="2048" >
<ApplicationModeList Max="TBD">
<ApplicationMode Comment="*" Name="OSDEFAULTAPPMODE" />
</ApplicationModeList>
</Task>
#endif
```

Bộ sinh mã [`GenOS.py: L363-L372`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py#L363-L372) hỗ trợ đọc thuộc tính `Cpu` của Task; nếu không gán hoặc đặt `'ANY'` thì gán `OS_ON_ANY_CPU`:

```python
        if(CPU_CORE_NUMBER > 1):
            try:
                cpu = GAGet(task,'Cpu')
                if(cpu == 'ANY'):
                    cpu = 'OS_ON_ANY_CPU'
            except:
                cpu = 'OS_ON_ANY_CPU'
            fp.write('\t\t/*.cpu =*/ %s,\n'%(cpu))
            if((maxAct>1) and (cpu=='OS_ON_ANY_CPU')):
                raise Exception('Task<%s>: must be assigned to one specific CPU as max activation is %s > 1'%(GAGet(task,'Name'), maxAct))
```

#### 3. Hạ tầng lõi `USE_SMP` trong nhân `askar` & Port ARM64 (`board.virt`)
* **Mảng biến trạng thái theo nhân & Big Kernel Spinlock:** Tại [`kernel_internal.h: L239-L257`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L239-L257), khi bật `USE_SMP`, `RunningVar`/`ReadyVar`/`CallLevel` được ánh xạ qua mảng theo `smp_processor_id()`, và khóa nhân chuyển từ `Irq_Save` sang `Os_LockKernel()`:

```c
#ifdef USE_SMP
#define DECLARE_SMP_PROCESSOR_ID() int cpuid = smp_processor_id()
#define GET_SMP_PROCESSOR_ID() cpuid = smp_processor_id()
#define SMP_PROCESSOR_ID() cpuid
#define RunningVar  RunningVars[cpuid]
#define ReadyVar    ReadyVars[cpuid]
#define CallLevel   CallLevels[cpuid]

#define LOCK_KERNEL(imask )  imask = Os_LockKernel()
#define UNLOCK_KERNEL(imask) Os_UnLockKernel(imask)
#else
#define DECLARE_SMP_PROCESSOR_ID()
#define GET_SMP_PROCESSOR_ID()
#define SMP_PROCESSOR_ID() 0
#define LOCK_KERNEL(imask )  Irq_Save(imask)
#define UNLOCK_KERNEL(imask) Irq_Restore(imask)
#endif

#define OS_ON_ANY_CPU CPU_CORE_NUMBER
```

* **Bộ lập lịch Hybrid SMP (`sched-fifo-smp.c`):** Cho phép Task chạy theo 2 chế độ: gắn cứng `cpuid` hoặc dùng chung hàng đợi `OS_ON_ANY_CPU` (nhân nào rảnh thì lấy chạy — kiểu Hybrid SMP khác với AUTOSAR Static Multi-Core chuẩn). Trích từ [`sched-fifo-smp.c: L342-L356`](../../as/com/as.infrastructure/system/kernel/askar/kernel/sched-fifo-smp.c#L342-L356):

```c
	priority1 = Sched_GetReadyBit(cpuid);
	priority2 = Sched_GetReadyBit(OS_ON_ANY_CPU);

	if(priority1 >= priority2)
	{
		priority = priority1;
		oncpu = cpuid;
	}
	else
	{
		priority = priority2;
		oncpu = OS_ON_ANY_CPU;
	}

	fifo = &ReadyFIFO[oncpu][priority];
```

* **Khởi động nhân phụ ARM64 & Atomic Spinlock phần cứng:**
  * Đọc ID nhân từ thanh ghi hệ thống ARM64 `mpidr_el1` ([`startup.S: L74-L78`](../../as/com/as.infrastructure/system/kernel/askar/portable/arm64/startup.S#L74-L78)).
  * Đánh thức nhân 1 qua PSCI (`psci_cpu_on`) tại [`arch/common/arm/smp.c: L26-L31`](../../as/com/as.infrastructure/arch/common/arm/smp.c#L26-L31) và [`portable/arm64/portable.c: L146-L170`](../../as/com/as.infrastructure/system/kernel/askar/portable/arm64/portable.c#L146-L170).
  * Spinlock phần cứng bằng lệnh atomic `ldaxr`/`stxr` (AArch64) và `ldrex`/`strex` (ARM32) kèm memory barrier `smp_mb()` tại [`arch/common/arm/spinlock.c: L27-L62`](../../as/com/as.infrastructure/arch/common/arm/spinlock.c#L27-L62).
* **Mã nguồn OS bên thứ 3 nằm sẵn trong kho:** Kho `as` có chứa source của [`trampoline`](../../as/com/as.infrastructure/system/kernel/trampoline/os/tpl_os_multicore_kernel.c) (có `StartCore`, `TryToGetSpinlock`) và [`toppers-atk/atk2-sc4`](../../as/com/as.infrastructure/system/kernel/toppers-atk/atk2-sc4/kernel/ioc_manage.c) (có `IocSend`/`IocReceive`), nhưng chúng **không được dùng cho các board chính** (`trampoline/SConscript: L27-L35` chỉ hỗ trợ `s3c2440a`).

---

### 4.4 Bằng Chứng Những Gì Dự Án `as` Đang Thiếu & Các Lỗi Hiện Hữu

#### A. Các lỗi & giới hạn ngay trong nhánh `askar` `USE_SMP` thử nghiệm (`[FACT]`)
1. **Đứt gãy đánh thức liên nhân (`Ipc_KickTo` bị comment vô hiệu hóa):**  
   Khi Core 0 cần yêu cầu Core 1 lập lịch lại (`Os_PortRequestSchedule(oncpu)` tại `sched-fifo-smp.c:L284`), nó gọi `Ipc_KickTo()`. Tuy nhiên trong [`arch/virt/bsp/interrupt.c: L463-L469`](../../as/com/as.infrastructure/arch/virt/bsp/interrupt.c#L463-L469), lệnh ghi thanh ghi GIC SGI đã bị comment lại thành hàm rỗng:
   ```c
   void Ipc_KickTo(int cpu, int irqno)
   {
   	assert(irqno<16);

   //	gicv3_write_sgi1r((1<<(cpu+24)) | irqno);
   	isb();
   }
   ```
2. **Không bật `'SMP'` mặc định & lệch đường dẫn `SConscript`:**  
   [`board.virt/SConscript: L23-L44`](../../as/com/as.application/board.virt/SConscript#L23-L44) chạy QEMU với `-smp 2` nhưng trong `MODULES` mặc định **không có `'SMP'`**. Đồng thời [`arch/virt/SConscript: L18-L19`](../../as/com/as.infrastructure/arch/virt/SConscript#L18-L19) ghi `objs += Glob('bsp/smp.c')` trong khi thư mục `arch/virt/bsp/` không hề có `smp.c` (file thực tế nằm ở `arch/common/arm/smp.c`).
3. **Hardcode giới hạn 2 nhân trong `kernel.c`:**  
   Tại [`askar/kernel/kernel.c: L288`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L288), biểu thức `cpuid?0:1` giả định cứng hệ thống chỉ có đúng 2 nhân (`0` và `1`), không mở rộng được cho 3–6 nhân như AURIX TriCore.
4. **Lỗi biên dịch tiềm ẩn trong `sched-fifo-smp.c` khi `PRIORITY_NUM > 63`:**  
   Tại [`sched-fifo-smp.c: L118`](../../as/com/as.infrastructure/system/kernel/askar/kernel/sched-fifo-smp.c#L118), `ReadyGroup` là mảng `ReadyGroup[CPU_CORE_NUMBER+1]` (`L31`), nhưng code lại viết `ReadyGroup &= ~(1u << (priority >> 6));` (thiếu chỉ số `[oncpu]`).
5. **Dùng Big Kernel Spinlock & `OS_ON_ANY_CPU` thay vì AUTOSAR Static Multi-Core:**  
   Mọi nhân đều tranh giành chung 1 `knlSpinlock` khi vào OS kernel (`Os_LockKernel`), làm giảm tính song song thực sự và chưa phải mô hình phân vùng độc lập chuẩn AUTOSAR.

#### B. Bằng chứng phủ định trên Cortex-M (`stm32f107vc`, `lm3s6965evb`)
* Quét toàn bộ thư mục [`askar/portable/cortex-m/`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m) cho kết quả **`0` dòng mã** liên quan đến `SMP`, `SpinLock`, hay `CPU_CORE_NUMBER`.

#### C. Thiếu toàn bộ bộ API AUTOSAR Multi-Core OS & Safety Isolation trong `askar`
* Thiếu API chuẩn AUTOSAR: `StartCore()`, `StartNonAutosarCore()`, `GetCoreID()`, `GetNumberOfActivatedCores()`, `ShutdownAllCores()`, 2 Synchronization Barriers.
* Thiếu User-level Spinlock chuẩn AUTOSAR (`GetSpinlock`, `TryToGetSpinlock`, `ReleaseSpinlock`) kèm kiểm tra thứ tự khóa chống deadlock.
* Thiếu hoàn toàn **IOC** (`IocSend` / `IocReceive` / `IocWrite` / `IocRead`) và **MPU / OS-Application Isolation** (Freedom From Interference theo ISO 26262).

#### D. Thiếu 100% ở tầng BSW & RTE
* Kết quả quét toàn bộ các thư mục `communication/`, `diagnostic/`, `memory/`, `system/EcuM/`, `system/SchM/` cho thấy **`0` dòng mã** hỗ trợ đa nhân:
  * Không có **Multi-Core `EcuM`** (chỉ có 1 `EcuM_Init()` / `EcuM_StartupTwo()` đơn nhân).
  * Không có **Master-Satellite `Dem`**, không có `SchM` Spinlock cho BSW, không có RTE tự động sinh `IOC` giữa các SWC khác nhân.

---

### 4.5 Ma Trận Tổng Kết Thực Trạng & Lộ Trình Nâng Cấp Chuẩn AUTOSAR

| Thành Phần | Trạng Thái Trong `as` | Đánh Giá Kỹ Thuật |
|---|---|---|
| **Target chính (`stm32f107vc`, `lm3s6965evb`, `posix`)** | **Đơn nhân (`CPU_CORE_NUMBER = 1`)** | Chạy ổn định theo chuẩn OSEK/AUTOSAR đơn nhân. |
| **Nhân `askar` trên `board.virt` (ARM64)** | **Thử nghiệm Hybrid SMP (dang dở)** | Có `RunningVars[]`, `Os_PortSpinLock`, `psci_cpu_on`, nhưng `Ipc_KickTo` bị comment, thiếu `'SMP'` ở `SConscript`, hardcode 2 nhân. |
| **AUTOSAR Multi-Core OS APIs (`StartCore`, `GetCoreID`, `IOC`, User `Spinlock`)** | **Thiếu (trong `askar`)** | Chỉ có mã nguồn tham khảo bên trong `trampoline` / `atk2-sc4` chưa tích hợp vào stack chính. |
| **BSW & RTE Multi-Core (`EcuM`, `SchM`, `Dem`, `NvM`, `Com`)** | **Thiếu 100%** | Toàn bộ BSW được thiết kế cho ngữ cảnh đơn nhân. |
| **An toàn ISO 26262 (MPU, FFI, Timing Protection)** | **Thiếu** | Chưa cô lập bộ nhớ giữa các `OsApplication`. |

**Nếu muốn nâng cấp `as` lên Multi-Core chuẩn AUTOSAR Classic (Lộ trình 5 bước):**
1. Hoàn thiện & sửa các lỗi ở lớp OS `askar` (kích hoạt lại GIC SGI trong `Ipc_KickTo()`, bỏ `OS_ON_ANY_CPU` nếu đi theo chuẩn Static Core Assignment, bỏ hardcode 2 nhân, tách Spinlock theo từng hàng đợi thay vì Big Kernel Lock).
2. Bổ sung bộ API chuẩn AUTOSAR OS: `StartCore`, `GetCoreID`, Synchronization Barriers, `ShutdownAllCores`, User `GetSpinlock`/`ReleaseSpinlock`.
3. Triển khai bộ sinh `IOC` trong `GenOS.py` / RTE Generator cho giao tiếp xuyên nhân & xuyên MPU.
4. Nâng cấp `EcuM` và `SchM` phân biệt nhánh khởi tạo dùng chung trên Master Core và nhánh cục bộ trên từng Satellite Core.
5. Áp dụng mô hình **Master-Satellite BSW** (giữ `NvM`/`Fee`/`Fls` và `CanIf`/`Com` trên Core 0, tách `Dem` hoặc SWC nặng sang Core 1+).

---

## 5. Bộ Câu Hỏi Phỏng Vấn Thực Chiến Đơn Nhân & Đa Nhân (Góc Nhìn Senior VN Hỏi Dân RTOS SMP / Linux Chuyển Sang)

> **Bối cảnh buổi phỏng vấn:** Bạn đã quen lập trình đa luồng trên Linux (`pthread_mutex`) hoặc FreeRTOS SMP (hệ điều hành tự cân bằng tải các task qua lại giữa các nhân). Khi chuyển sang vi điều khiển đa nhân dùng **AUTOSAR Classic** (như Infineon AURIX, NXP S32K3/S32G), anh Senior sẽ kiểm tra xem bạn có tránh được các "bẫy tư duy SMP" hay làm treo cứng hệ thống khi đồng bộ liên nhân hay không.

---

### Vòng 1: Khác Biệt Tư Duy Lập Lịch Đa Nhân (SMP vs Static Partitioning)

**Câu 1 (Senior hỏi):** *"Trên Linux hay FreeRTOS SMP, nếu Core 0 đang bận quá thì bộ lập lịch tự đẩy bớt Thread sang Core 1 chạy cho đều tải. Sang AUTOSAR Classic đa nhân (Multi-Core), OS có tự động cân bằng tải như vậy không, và tại sao?"*
* **Gợi ý trả lời ghi điểm:**
  * **Không.** AUTOSAR Classic sử dụng mô hình **gán cứng theo nhân từ lúc cấu hình (Static Core Assignment)** trong ARXML: Task nào nằm ở Core nào là cố định suốt đời.
  * Lý do là vì ô tô ưu tiên **tính tất định thời gian (WCET)** và **an toàn chức năng (ISO 26262)** hơn là tận dụng tối đa CPU: chạy cố định giúp tính chính xác thời gian đáp ứng xấu nhất, tận dụng bộ nhớ đệm/RAM cục bộ (*Local Scratchpad RAM*) của từng nhân và giữ nguyên ranh giới cách ly phần cứng (MPU) giữa các vùng an toàn khác nhau.

---

### Vòng 2: Đồng Bộ Hóa Liên Nhân (`Spinlock`, Ngắt & `IOC`)

**Câu 2 (Senior hỏi):** *"Ở RTOS đơn nhân em hay dùng `DisableInterrupt` để bảo vệ biến dùng chung. Tại sao lên đa nhân thì tắt ngắt lại mất tác dụng, và vì sao ngược lại trên đơn nhân lại cấm tuyệt đối không được dùng **Spinlock**?"*
* **Gợi ý trả lời ghi điểm:**
  * Trên đa nhân, lệnh tắt ngắt chỉ khóa ngắt trên **chính nhân đang chạy lệnh đó**, nhân còn lại vẫn chạy song song bình thường nên vẫn có thể đọc/ghi vào vùng nhớ dùng chung gây hỏng dữ liệu. Vì vậy đa nhân phải dùng **Spinlock** (dựa trên lệnh phần cứng nguyên tử để khóa chéo giữa các nhân).
  * Ngược lại, trên **đơn nhân**, nếu Task ưu tiên cao chạy vòng lặp chờ `while` (*busy-wait*) đợi Task ưu tiên thấp nhả Spinlock, thì Task ưu tiên thấp không bao giờ được cấp lại CPU duy nhất để chạy tiếp và nhả khóa $\Rightarrow$ hệ thống treo cứng (*Deadlock*) ngay lập tức.

**Câu 3 (Senior hỏi):** *"Khi gọi `GetSpinlock` trên đa nhân, tại sao AUTOSAR thường cấu hình đi kèm khóa ngắt cục bộ (`LOCK_CAT2_INTERRUPTS` hoặc `LOCK_ALL_INTERRUPTS`)?"*
* **Gợi ý trả lời ghi điểm:**
  * Để tránh trường hợp một ngắt (ISR) trên chính nhân đang giữ Spinlock nhảy vào chen ngang: nhẹ thì làm kéo dài thời gian giữ khóa khiến các nhân khác đứng đợi lãng phí CPU, nặng thì nếu ISR đó cũng đòi chiếm lại đúng Spinlock ấy sẽ gây tự khóa chết (*Self-Deadlock*) trên chính nhân đó.

**Câu 4 (Senior hỏi):** *"Trên Linux em quen dùng `pthread_mutex` hoặc hàng đợi để hai thread ở hai core trao đổi dữ liệu. Trong AUTOSAR Multi-Core, khi nào mình dùng **Spinlock** và khi nào nên để RTE sinh ra **IOC (Inter-OS-Application Communicator)**?"*
* **Gợi ý trả lời ghi điểm:**
  * **Spinlock** là cơ chế khóa mức thấp để bảo vệ vùng Shared RAM (thường dùng nội bộ trong tầng BSW hoặc các đoạn truy cập cực ngắn tính bằng vài micro-giây).
  * **IOC** là kênh truyền thông điệp/hàng đợi chuẩn do OS/RTE tự động sinh ra khi hai thành phần phần mềm (SWC) nằm ở hai nhân hoặc hai phân vùng bảo vệ MPU khác nhau. Dùng IOC giúp dữ liệu đi xuyên qua rào chắn MPU một cách an toàn mà lập trình viên ứng dụng không cần tự viết khóa tay hay lo lỗi race condition.

---

### Vòng 3: Bẫy Phần Cứng Đa Nhân & Ghi Nhớ Flash

**Câu 5 (Senior hỏi):** *"Nếu ECU có 3 nhân đều cần lưu dữ liệu cấu hình hoặc mã lỗi, sao không cho cả 3 nhân tự gọi thẳng `Fls_Write` xuống Flash cho nhanh mà phải gom hết về 1 nhân?"*
* **Gợi ý trả lời ghi điểm:**
  * Vì phần cứng vật lý thường chỉ có **1 bộ điều khiển Flash** dùng chung (1 bộ FPEC nội hoặc 1 bus SPI ngoài). Nếu nhiều nhân cùng phát lệnh xóa/ghi đồng thời sẽ xung đột phần cứng và hỏng dữ liệu.
  * Theo kiến trúc chuẩn AUTOSAR (*Master-Satellite BSW Distribution*), toàn bộ Memory Stack (`NvM` $\rightarrow$ `Fee` $\rightarrow$ `Fls`) thường được đặt tập trung trên **1 Master Core** (ví dụ Core 0); các nhân khác muốn lưu dữ liệu sẽ gửi yêu cầu qua cơ chế giao tiếp liên nhân (IOC/Satellite) về Master Core xử lý tuần tự.

**Câu 6 (Senior hỏi):** *"Ở vi điều khiển đơn nhân giá rẻ (như STM32F1), khi ghi Flash nội hàm `Fls_MainFunction` phải nhảy vào SRAM chạy và cắt nhỏ từng mảnh 8-byte để không làm treo CPU. Tại sao lên các dòng chip ô tô đa nhân chuyên dụng (như AURIX TriCore) thì nhân này ghi Flash lại không làm treo các nhân khác đang chạy?"*
* **Gợi ý trả lời ghi điểm:**
  * Các MCU phổ thông đơn bank dùng chung 1 khối Flash cho cả mã lệnh lẫn dữ liệu, nên khi nạp/xóa Flash thì mạch đọc lệnh bị khóa (*Read-While-Write Stall*), ép CPU phải chạy hàm nạp từ SRAM.
  * Ngược lại, các vi điều khiển ô tô đa nhân chuyên dụng thường tách riêng vật lý **PFlash** (Program Flash chứa mã lệnh) và **DFlash** (Data Flash chuyên lưu dữ liệu `Fee`/`NvM`) với bộ điều khiển độc lập. Nhờ vậy khi Core 0 đang xóa/ghi trên DFlash, các nhân khác vẫn đọc lệnh từ PFlash chạy mượt mà không bị đóng băng bus.

---

### Vòng 4: Góc Nhìn Mở Rộng — Khởi Động, Ngắt Liên Nhân, Tối Ưu Bộ Nhớ & Tắt Máy

**Câu 7 (Senior hỏi):** *"Khi ECU đa nhân vừa cấp nguồn bật lên, các nhân có cùng nhảy thẳng vào chạy ứng dụng mạnh ai nấy chạy không? Làm sao tránh việc Core 1 đọc vùng RAM dùng chung khi Core 0 chưa kịp khởi tạo BSW?"*
* **Gợi ý trả lời ghi điểm:**
  * Không chạy tự do. Trong AUTOSAR Multi-Core, **Master Core (thường là Core 0)** khởi động trước, đánh thức các nhân phụ bằng **`StartCore`** rồi gọi **`StartOS`**. Bên trong quá trình khởi tạo OS, các nhân phải dừng chờ nhau tại các **điểm đồng bộ (Synchronization Barriers)** trước khi chính thức bước vào vòng chạy Task, đảm bảo toàn bộ cấu trúc nhân và RAM dùng chung đã sẵn sàng 100%.

**Câu 8 (Senior hỏi):** *"Nếu Core 0 nhận được một gói tin CAN khẩn cấp và đẩy dữ liệu qua `IOC` cho một Task đang nằm bên Core 1, làm sao Core 1 biết ngay lập tức để chạy mà không phải đợi tới chu kỳ polling 10ms?"*
* **Gợi ý trả lời ghi điểm:**
  * Nhờ cơ chế **ngắt liên nhân (Cross-Core Interrupt / SGI — Software Generated Interrupt)**. Khi Core 0 gọi `ActivateTask` hoặc `SetEvent` cho một Task thuộc Core 1 (hoặc ghi xong gói tin `IOC` có gắn sự kiện kích hoạt), OS trên Core 0 bắn một ngắt phần mềm liên nhân sang bộ điều khiển ngắt của Core 1, buộc Core 1 lập tức lập lịch lại và đánh thức Task đích trong vài micro-giây.

**Câu 9 (Senior hỏi):** *"Dân làm đa luồng Linux đều từng gặp lỗi **Deadlock** khi Thread 1 giữ Mutex A chờ Mutex B, còn Thread 2 giữ Mutex B chờ Mutex A. Trong AUTOSAR Multi-Core dùng `Spinlock`, làm sao OS ngăn lập trình viên tự tạo ra Deadlock như vậy?"*
* **Gợi ý trả lời ghi điểm:**
  * Khi cấu hình nhiều Spinlock lồng nhau trong file ARXML, AUTOSAR OS quy định **thứ tự khóa cứng (Spinlock Nesting Order / Successor)** — ví dụ chỉ cho phép lấy `Spinlock A` rồi mới tới `Spinlock B`, cấm tuyệt đối chiều ngược lại `B -> A`. Công cụ sinh mã kiểm tra tĩnh quy tắc này từ lúc cấu hình và nhân OS cũng kiểm tra lúc chạy (Extended Status) để báo lỗi ngay nếu phát hiện vi phạm thứ tự.

**Câu 10 (Senior hỏi):** *"Trên chip đa nhân ô tô hay có **Local RAM (DSPR/PSPR)** riêng cho từng nhân và **Global Shared RAM** dùng chung. Khi tối ưu hiệu năng cho thuật toán điều khiển chạy ở Core 1, em đặt biến cục bộ và stack của Core 1 vào đâu?"*
* **Gợi ý trả lời ghi điểm:**
  * Bắt buộc đặt Stack và biến cục bộ/trạng thái nội bộ của Core 1 vào **Local RAM gắn sát nhân Core 1** qua Linker Script, vì truy cập Local RAM nhanh nhất (0 hoặc rất ít wait-state) và không bị tranh chấp bus với Core 0/Core 2. Chỉ những biến bắt buộc phải chia sẻ chéo (như buffer `IOC`, dữ liệu BSW dùng chung) mới đưa ra Global Shared RAM.

**Câu 11 (Senior hỏi):** *"Ngoài Memory Stack, với Communication Stack (`Can`, `CanIf`, `PduR`, `Com`), nếu SWC gửi nhận tín hiệu nằm ở Core 1 và Core 2, ta có nên nhân bản driver `Can` lên cả 3 nhân không?"*
* **Gợi ý trả lời ghi điểm:**
  * Không thể nhân bản driver `Can` lên cả 3 nhân cho cùng một bộ điều khiển phần cứng CAN vì sẽ tranh chấp thanh ghi Mailbox. Theo mô hình **BSW Master-Satellite**: toàn bộ phần truy cập phần cứng (`Can`, `CanIf`, `PduR`, `Com`) thường đặt gọn trên 1 nhân (ví dụ Core 0), còn dữ liệu từ các SWC trên Core 1/Core 2 được RTE đóng gói đi qua kênh **`IOC`** xuyên nhân về Core 0 để phát ra bus CAN.

**Câu 12 (Senior hỏi):** *"Lúc tài xế tắt chìa khóa xe, nếu Core 0 thực hiện `NvM_WriteAll` để lưu dữ liệu xuống Flash xong rồi tự ngắt nguồn phần cứng trong khi Core 1 vẫn đang chạy dở tác vụ phanh/đóng rơ-le, hậu quả sẽ ra sao và AUTOSAR giải quyết bằng hàm gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Cắt nguồn lúc Core 1 chưa sẵn sàng sẽ làm kẹt rơ-le hoặc mất trạng thái an toàn. AUTOSAR dùng cơ chế tắt đồng bộ qua **`ShutdownAllCores`**: mỗi nhân hoàn tất phần việc tắt an toàn của mình, đồng bộ qua rào chắn (*Shutdown Barrier*) ở `EcuM`, đợi tới khi nhân cuối cùng xác nhận xong hết (và Master Core lưu xong `NvM_WriteAll`) thì mới thực sự ra lệnh ngắt mạch giữ nguồn phần cứng.
