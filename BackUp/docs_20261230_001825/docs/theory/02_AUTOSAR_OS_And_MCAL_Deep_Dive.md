# Chuyên Đề 02: AUTOSAR OS (OSEK/VDX Standard) & MCAL Core Deep Dive
## Masterclass Phân Tích Nhân Hệ Điều Hành Thời Gian Thực OSEK/VDX, Cơ Chế Quản Trị Task/Resource, ISR Cat 1/2 và Các Phân Hệ Trình Điều Khiển MCAL Cốt Lõi

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Newbie to Expert)  
> **Tiêu chuẩn tham chiếu:** AUTOSAR OS SWS (Specification of Operating System Release 4.x), OSEK/VDX OS 2.2.3, AUTOSAR MCAL Drivers Specification  
> **Mã nguồn đối chiếu thực tế:** Kho mã nguồn [Study_AUTOSAR-main/as/](../../as) (`com/as.infrastructure/system/kernel/trampoline/`, `com/as.infrastructure/include/`)  
> **Vị trí tài liệu:** [Study_AUTOSAR-main/docs/theory/02_AUTOSAR_OS_And_MCAL_Deep_Dive.md](../../docs/theory/02_AUTOSAR_OS_And_MCAL_Deep_Dive.md)

---

## 📖 Hệ Thống Biểu Tượng (Icon System)
- 📖 Glossary / Định nghĩa thuật ngữ lõi
- 💡 Ví dụ minh họa / Real-world Example
- ⚠️ Warning / Pitfall cần tránh
- ✅ Best Practice (Nên làm)
- ❌ Bad Practice (Không nên làm)
- 🎯 Use Case (Ứng dụng thực tế)
- 🔧 API Reference (Giao diện lập trình)
- 📊 Data / Statistics (Dữ liệu thống kê)
- 🛠️ Hands-On Exercise (Thực hành)
- 🔴 NÂNG CAO (Nội dung chuyên sâu & Deep Dive)
- 💀 Critical Bug (Lỗi nghiêm trọng)
- 🌟 Pro Tip (Mẹo chuyên gia)

---

## Mục Lục
0. [Bức Tranh Toàn Cảnh: Mạng Lưới 100+ ECU & Hệ Sinh Thái Linh Kiện Điện Tử Trên Xe Hơi](#0-bức-tranh-toàn-cảnh-mạng-lưới-100-ecu--hệ-sinh-thái-linh-kiện-điện-tử-trên-xe-hơi)
1. [Mô Hình Hai Loại Tác Vụ Cốt Lõi: Basic Task vs Extended Task (Kèm Mã Nguồn Gốc)](#1-mô-hình-hai-loại-tác-vụ-cốt-lõi-basic-task-vs-extended-task-kèm-mã-nguồn-gốc)
   - [1.1 Bảng So Sánh Chi Tiết Giữa Basic Task & Extended Task](#11--bảng-so-sánh-chi-tiết-giữa-basic-task--extended-task)
   - [1.2 Mã Nguồn C Gốc Của Basic Task & Extended Task Trong Dự Án as](#12--mã-nguồn-c-gốc-của-basic-task--extended-task-trong-dự-án-as)
   - [1.3 Vòng Đời Siêu Tốc Của 1 Basic Task & Cơ Chế Kích Hoạt](#13--vòng-đời-siêu-tốc-của-1-basic-task--cơ-chế-kích-hoạt-trigger-without-waiting)
   - [1.4 Vòng Đời Bất Tử Của 1 Extended Task: Bản Chất Vòng Lặp while(1) / for(;;) & Cơ Chế Giải Phóng CPU Tại WaitEvent()](#14--vòng-đời-bất-tử-của-1-extended-task-bản-chất-vòng-lặp-while1--for-cơ-chế-giải-phóng-cpu-tại-waitevent)
   - [1.5 ECU Đơn Nhân vs. Đa Nhân & Cơ Chế Thực Thi Đa Tác Vụ](#15-️-ecu-đơn-nhân-vs-đa-nhân--cơ-chế-thực-thi-đa-tác-vụ-single-core-vs-multi-core)
   - [1.6 So Sánh Toàn Diện: AUTOSAR / OSEK Task vs. FreeRTOS / POSIX Thread](#16-️-so-sánh-toàn-diện-autosar--osek-task-vs-freertos--posix-thread)
   - [1.7 Bảng Ma Trận 4 Lớp Khả Năng Mở Rộng AUTOSAR OS (Scalability Classes SC1 — SC4) & Cơ Chế Timing Protection](#17-️-bảng-ma-trận-4-lớp-khả-năng-mở-rộng-autosar-os-scalability-classes-sc1--sc4--cơ-chế-timing-protection)
2. [Phân Tích Task Autostart SchM_Startup & Chuỗi Function-Call-Function Khởi Tạo Task Khi Boot ECU](#2-phân-tích-task-autostart-schm_startup--chuỗi-function-call-function-khởi-tạo-task-khi-boot-ecu)
4. [Bản Chất Resource Trong AUTOSAR/OSEK & Giao Thức Immediate Priority Ceiling Protocol (IPCP)](#4-bản-chất-resource-trong-autosarosek--giao-thức-immediate-priority-ceiling-protocol-ipcp)
   - [4.0 Bản Chất Cốt Tử: "Resource Trong AUTOSAR/OSEK Thực Chất Là Gì?"](#40-bản-chất-cốt-tử-resource-trong-autosarosek-thực-chất-là-gì)
   - [4.1 Hiện Tượng Đảo Ngược Độ Ưu Tiên (Priority Inversion) & Bài Học Mars Pathfinder 1997](#41-hiện-tượng-đảo-ngược-độ-ưu-tiên-priority-inversion--bài-học-mars-pathfinder-1997)
   - [4.2 Giao Thức Trần Ưu Tiên Tức Thì (Immediate Priority Ceiling Protocol - IPCP)](#42-giao-thức-trần-ưu-tiên-tức-thì-immediate-priority-ceiling-protocol---ipcp)
   - [4.3 Mổ Xẻ Mã Nguồn Kernel resource.c & Bộ Sinh Mã GenOS.py](#43-mổ-xẻ-mã-nguồn-kernel-resourcec--bộ-sinh-mã-genospy)
   - [4.4 Bảng So Sánh Toàn Diện: AUTOSAR Resource vs FreeRTOS Mutex vs POSIX Mutex](#44-bảng-so-sánh-toàn-diện-autosar-resource-vs-freertos-mutex-vs-posix-mutex)
   - [4.5 Các Quy Tắc Vàng & Điều Cấm Kỵ Tuyệt Đối Khi Dùng Resource Trong Kỹ Nghệ Xe Hơi](#45-các-quy-tắc-vàng--điều-cấm-kỵ-tuyệt-đối-khi-dùng-resource-trong-kỹ-nghệ-xe-hơi)
6. [Cơ Chế Định Thời: Counter, Alarm & Schedule Table](#6-cơ-chế-định-thời-counter-alarm--schedule-table)
7. [Hệ Thống Hàm Hook Quản Trị Trạng Thái (Hook Routines) & Cơ Chế Giám Sát Nhân Hệ Điều Hành](#7-hệ-thống-hàm-hook-quản-trị-trạng-thái-hook-routines--cơ-chế-giám-sát-nhân-hệ-điều-hành)
   - [7.1 Bức Tranh Toàn Cảnh: Vòng Đời & Bản Chất Kỹ Nghệ Của OS Hooks](#71-bức-tranh-toàn-cảnh-vòng-đời--bản-chất-kỹ-nghệ-của-os-hooks)
   - [7.2 Mổ Xẻ Chi Tiết Từng Loại Hook & Call-Site Trong Mã Nguồn Kernel askar](#72-mổ-xẻ-chi-tiết-từng-loại-hook--call-site-trong-mã-nguồn-kernel-askar)
   - [7.3 Cơ Chế Quản Trị Mức Gọi Kernel (CallLevel / TCL_*) & Kỹ Thuật Chống Đệ Quy Vô Hạn](#73-cơ-chế-quản-trị-mức-gọi-kernel-calllevel--tcl_-kỹ-thuật-chống-đệ-quy-vô-hạn)
   - [7.4 Cơ Chế Bắt & Chẩn Đoán Lỗi Tập Trung: OSErrorGetServiceId & Union _ErrorHook_Par](#74-cơ-chế-bắt--chẩn-đoán-lỗi-tập-trung-oserrorgetserviceid--union-_errorhook_par)
   - [7.5 Ma Trận Thẩm Quyền Gọi API Chuẩn OSEK/AUTOSAR OS (API Calling Permissions Matrix)](#75-ma-trận-thẩm-quyền-gọi-api-chuẩn-osekautosar-os-api-calling-permissions-matrix)
   - [7.6 Bốn Ứng Dụng Thực Chiến Chuẩn ASIL-D Trong Kỹ Nghệ Ô Tô](#76-bốn-ứng-dụng-thực-chiến-chuẩn-asil-d-trong-kỹ-nghệ-ô-tô)
8. [Tầng Trừu Tượng Vi Điều Khiển (MCAL Layer Architecture & SWS Patterns)](#8-tầng-trừu-tượng-vi-điều-khiển-mcal-layer-architecture--sws-patterns)
9. [Phân Tích Chi Tiết Các Module MCAL Cốt Lõi: Cấu Trúc File, Cẩm Nang Đọc Hiểu & Phân Tích Chức Năng Theo Các Function Quan Trọng](#9-phân-tích-chi-tiết-các-module-mcal-cốt-lõi-cấu-trúc-file-cẩm-nang-đọc-hiểu--phân-tích-chức-năng-theo-các-function-quan-trọng)
   - [9.0 Cẩm Nang Đọc Hiểu, Cấu Trúc File Driver & Các Nhóm Function Cốt Lõi](#90-cẩm-nang-đọc-hiểu-cấu-trúc-file-driver--các-nhóm-function-cốt-lõi)
   - [9.1 Trọng Trách Kỹ Nghệ: Thứ Tự Khởi Tạo Chuẩn Của 9 Module MCAL Trong Chu Trình EcuM](#91-trọng-trách-kỹ-nghệ-thứ-tự-khởi-tạo-chuẩn-của-9-module-mcal-trong-chu-trình-ecum-hardware-dependency--power-on-sequencing)
   - [9.2 Module 1 — Mcu Driver (Mcu.h)](#92-module-1--microcontroller-driver-mcuh-khối-clock-gen-pll-reset--power-management)
   - [9.3 Module 2 — Wdg Driver (Wdg.h & WdgIf.h)](#93-module-2--watchdog-driver-wdgh--wdgifh-khối-hardware-watchdog-timers)
   - [9.4 Module 3 — Port Driver (Port.h)](#94-module-3--port-driver-porth-khối-pin-multiplexer-pinmux--io-pad-control)
   - [9.5 Module 4 — Dio Driver (Dio.h)](#95-module-4--digital-io-driver-dioh-khối-gpio-data-registers)
   - [9.6 Module 5 — Gpt Driver (Gpt.h)](#96-module-5--general-purpose-timer-driver-gpth-khối-hardware-timers--prescalers)
   - [9.7 Module 6 — Fls Driver (Fls.h)](#97-module-6--flash-driver-flsh-khối-flash-memory-controller--high-voltage-charge-pump)
   - [9.8 Module 7 — Spi Driver (Spi.h)](#98-module-7--serial-peripheral-interface-driver-spih-khối-spi-controller-shift-registers--fifos)
   - [9.9 Module 8 — Adc Driver (Adc.h)](#99-module-8--analog-to-digital-converter-driver-adch-khối-adc-core-analog-mux--sequencer--dma)
   - [9.10 Module 9 — Can Driver (Can.h)](#910-module-9--controller-area-network-driver-canh-khối-can-protocol-engine--message-ram--mailboxes)
   - [9.11 Ma Trận Ánh Xạ Tổng Thể: MCAL Driver vs Khối Phần Cứng Ngoại Vi (Silicon IP)](#911-ma-trận-ánh-xạ-tổng-thể-mcal-driver-vs-khối-phần-cứng-ngoại-vi-silicon-ip)
10. [Cơ Chế Bắt Lỗi Phát Triển (Default Error Tracer - DET) & Common Pitfalls](#10-cơ-chế-bắt-lỗi-phát-triển-default-error-tracer---det--common-pitfalls)
11. [Bảng So Sánh AUTOSAR OS vs FreeRTOS Chi Tiết](#11-bảng-so-sánh-autosar-os-vs-freertos-chi-tiết)
12. [🛠️ Hands-On Exercises Thực Chiến](#12-️-hands-on-exercises-thực-chiến)
13. [Bộ Câu Hỏi Phỏng Vấn (Q&A 3 Levels)](#13-bộ-câu-hỏi-phỏng-vấn-qa-3-levels)

---

## 0. Bức Tranh Toàn Cảnh: Mạng Lưới 100+ ECU & Hệ Sinh Thái Linh Kiện Điện Tử Trên Xe Hơi

Trong một chiếc ô tô hiện đại, hệ thống điều khiển không vận hành trên một bộ vi xử lý duy nhất mà là một **"xã hội phân cấp" đa tầng vi điều khiển** — từ những con chip 8-bit/16-bit siêu nhỏ (chỉ có 512 Bytes đến 1KB RAM) cho đến những siêu chip 32-bit/64-bit đa lõi xử lý hàng tỷ phép tính mỗi giây.

---

### 0.1 📊 Quy Mô ECU & Số Lượng Linh Kiện Điều Khiển Trên Một Chiếc Xe:

* **Số lượng ECU theo từng phân khúc xe:**
  * 🚗 **Xe Phổ Thông / Giá Rẻ (Hạng A/B):** `20 – 40 ECUs` (Toyota Vios, Hyundai Grand i10).
  * 🚙 **Xe Tầm Trung & Xe Điện EV Phổ Thông (Hạng C/D):** `50 – 80 ECUs` (Mazda CX-5, VinFast VF8, Tesla Model 3).
  * 🚘 **Xe Hạng Sang / Xe Công Nghệ Cao (Hạng E/F):** `100 – 150+ ECUs` (Mercedes-Benz S-Class, BMW 7-Series, Audi A8).
* **Số lượng linh kiện điện - điện tử mà mạng lưới ECU trực tiếp "care" (giám sát & điều khiển):**
  * **300 – 600+ Cảm Biến (Sensors):** Cảm biến nhiệt độ cell pin BMS, cảm biến dòng Shunt, áp suất lốp TPMS, tốc độ bánh xe ABS, góc đánh lái EPS, vị trí chân ga/phanh, cảm biến mưa/ánh sáng, Radar sóng milimet, Camera ADAS, Siêu âm lùi.
  * **200 – 500+ Cơ Cấu Chấp Hành (Actuators):** Động cơ kéo Inverter, Van phanh thủy lực ESP, Trợ lực lái điện, Rơ-le cao áp Contactor, Động cơ nâng kính, Động cơ chỉnh ghế, Motor gạt mưa, Cốp điện, Đèn LED ma trận pha tự động.

---

### 0.2 🗺️ Bản Đồ Phân Bổ 5 Vùng Chức Năng (Domain Architecture) & Cấu Hình Phần Cứng:

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│                         BẢN ĐỒ PHÂN BỔ ECU THEO VÙNG CHỨC NĂNG TRÊN XE                         │
├────────────────────────────────────────────────────────────────────────────────────────────────┤
│ 1. NHÓM THÔNG MINH CẤP THẤP (Smart Sensors / LIN Slaves)                                       │
│    • TPMS (Lốp), Nút cửa kính, Cảm biến gạt mưa, Chỉnh gương                                   │
│    • Chip: 8/16-bit MCU (STM8, PIC, Cypress)  │ RAM: 512 B - 4 KB   │ OS: OSEK BCC1 / Bare-metal│
│                                                                                                │
│ 2. NHÓM THÂN XE & TIỆN NGHI (Body & Comfort)                                                   │
│    • BCM, Điều hòa (HVAC), Cửa điện, Cửa sổ trời, Ghế điện                                     │
│    • Chip: 16/32-bit Cortex-M0+/M4            │ RAM: 8 KB - 64 KB   │ OS: AUTOSAR BCC2 / ECC1   │
│                                                                                                │
│ 3. NHÓM ĐỘNG LỰC & AN TOÀN CAO NHẤT (Powertrain & Chassis - ASIL D)                            │
│    • BMS (Pin), VCU (Điều khiển xe), Inverter Motor, ABS/ESP (Phanh), EPS (Lái)                │
│    • Chip: 32-bit TriCore (AURIX), Renesas    │ RAM: 256 KB - 2 MB  │ OS: AUTOSAR Classic ECC2  │
│                                                                                                │
│ 4. NHÓM HỖ TRỢ LÁI TỰ HÀNH (ADAS & Autonomous Driving - ASIL B/D)                              │
│    • Forward Camera, Imaging Radar, ADAS Domain Controller                                     │
│    • Chip: Multi-core SoC (NVIDIA, Mobileye)  │ RAM: 8 GB - 32 GB   │ OS: Adaptive AUTOSAR/Linux│
│                                                                                                │
│ 5. NHÓM GIẢI TRÍ & KẾT NỐI TỪ XA (Infotainment & Telematics - QM)                              │
│    • Màn hình giải trí trung tâm (IVI), Hộp đen 4G/5G GPS (T-Box)                              │
│    • Chip: 64-bit ARM Cortex-A76 (Qualcomm)   │ RAM: 4 GB - 16 GB   │ OS: Android Automotive/QNX│
└────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

### 0.3 🔬 Bảng Đối Chiếu Các Dòng Chip ECU Thực Tế Ngoài Đời Thật:

| Tên ECU Trên Xe | Nhiệm Vụ Cụ Thể | Dòng Vi Điều Khiển Thực Tế | Dung Lượng RAM | Dung Lượng Flash/ROM | Cấp Độ OS Sử Dụng |
| :--- | :--- | :--- | :---: | :---: | :---: |
| **TPMS Sensor** | Đo áp suất và nhiệt độ trong lốp xe | NXP FXTH87 (8-bit) | **512 Bytes** | 8 KB | **Bare-metal (Không OS)** |
| **Door Module (DCM)** | Nâng hạ kính, khóa chốt cửa, sấy gương | ST STM8AF / Microchip PIC | **2 KB – 4 KB** | 32 KB – 64 KB | **OSEK BCC1** |
| **BCM (Body Controller)** | Điều khiển đèn xe, xi nhan, gạt mưa, còi | NXP S32K144 (Cortex-M4F) | **64 KB** | 512 KB | **AUTOSAR Classic BCC2/ECC1** |
| **BMS (Quản lý Pin EV)** | Giám sát 96 cell pin, cân bằng cell, tính SoC | Infineon AURIX TC397 (32-bit 6 lõi) | **1.5 MB – 2 MB** | 16 MB | **AUTOSAR Classic ECC2 (ASIL D)** |
| **VCU / MCU (Inverter)** | Tính toán mô-men xoắn, điều khiển động cơ điện | Renesas RH850 / AURIX TC387 | **1 MB – 2 MB** | 10 MB | **AUTOSAR Classic ECC2 (ASIL D)** |
| **ADAS Controller** | Xử lý ảnh camera AI, phanh khẩn cấp AEB | NVIDIA DRIVE Orin / TI TDA4 | **16 GB – 32 GB** | 128 GB UFS | **AUTOSAR Adaptive (QNX / Linux)** |

> 🎯 **Tại sao phải có chuẩn AUTOSAR OS & Conformance Classes?**  
> Chính vì sự chênh lệch phần cứng từ 512 Bytes RAM đến 32 GB RAM, không một hệ điều hành đơn lẻ nào có thể bao quát toàn bộ. Chuẩn **AUTOSAR OS chia thành 4 Conformance Classes (BCC1 $\rightarrow$ ECC2)** để có thể chuẩn hóa phần mềm từ vi điều khiển cửa kính 1KB RAM nhỏ nhất cho tới ECU điều khiển động cơ mạnh nhất!

---

## 1. Mô Hình Hai Loại Tác Vụ Cốt Lõi: Basic Task vs Extended Task (Kèm Mã Nguồn Gốc)

Trong chuẩn hệ điều hành thời gian thực ô tô OSEK/VDX và AUTOSAR OS, tác vụ (Task) được chia làm **2 loại hình kiến trúc độc lập**:

```mermaid
stateDiagram-v2
    [*] --> Suspended
    
    state "1. Basic Task (3 Trạng Thái - Non-Blocking)" as BTSM {
        Suspended --> Ready: ActivateTask() / Alarm
        Ready --> Running: Scheduler Dispatch
        Running --> Ready: Preempted by Higher Prio
        Running --> Suspended: TerminateTask()
    }
    
    state "2. Extended Task (4 Trạng Thái - Event-Driven Blocking)" as ETSM {
        state Suspended_Ext as "Suspended"
        state Ready_Ext as "Ready"
        state Running_Ext as "Running"
        state Waiting_Ext as "Waiting (Blocked)"
        
        Suspended_Ext --> Ready_Ext: ActivateTask()
        Ready_Ext --> Running_Ext: Scheduler Dispatch
        Running_Ext --> Waiting_Ext: WaitEvent(Mask)
        Waiting_Ext --> Ready_Ext: SetEvent(Mask) từ ISR/Task
        Running_Ext --> Suspended_Ext: TerminateTask()
    }
```

---

### 1.1 📊 Bảng So Sánh Chi Tiết Giữa Basic Task & Extended Task:

| Tiêu Chí Kỹ Thuật | 🟢 Basic Task (Tác Vụ Cơ Sở) | 🔴 Extended Task (Tác Vụ Mở Rộng) |
| :--- | :--- | :--- |
| **Số lượng trạng thái** | **3 trạng thái:** `SUSPENDED`, `READY`, `RUNNING`. | **4 trạng thái:** `SUSPENDED`, `READY`, `RUNNING`, `WAITING`. |
| **Cơ chế chờ đợi (Blocking)**| ❌ **Không thể ngủ chờ (Non-blocking)**. Chạy 1 mạch từ đầu hàm đến lệnh `TerminateTask()`. | ✅ **Có thể chủ động dừng ngủ chờ sự kiện** bằng lệnh `WaitEvent(EventMask)`. |
| **Quản trị Stack (RAM)** | **Dùng chung 1 Stack (Single Shared Stack):** Nhiều Basic Task có thể dùng chung 1 vùng RAM Stack $= \max(	ext{Stack}_{T1..Tn})$. $\rightarrow$ **Cực kỳ tiết kiệm RAM**. | **Bắt buộc có Stack riêng (Dedicated Stack):** Khi bị block ở `WaitEvent()`, Context phải lưu trên Stack riêng của Task đó. 10 Tasks $= \sum 	ext{Stack}$ $\rightarrow$ **Tốn RAM**. |
| **Mã nguồn Kernel (`kernel_internal.h`)** | `pEventVar` bằng `NULL` trong `TaskConstType`. Không tốn bộ nhớ lưu Event. | `pEventVar` trỏ tới `&Task_EventVar` chứa 2 trường `set` và `wait`. |
| **Ứng dụng thực tế trên xe** | Xử lý chu kỳ định kỳ: `Com_MainFunctionTx`, `Can_Write`, `Adc_Read`, `WdgM_MainFunction`. | Xử lý sự kiện ngắt bất đồng bộ: `TaskNmInd` (chờ gói tin NM), `TaskDiag` (chờ gói tin UDS). |

---

### 1.2 🔍 Mã Nguồn C Gốc Của Basic Task & Extended Task Trong Dự Án `as`:

#### 🅰️ Mã Nguồn Gốc Basic Task: [`TASK(SchM_BswService)`](../../as/com/as.infrastructure/system/SchM/SchM.c#L491-L555) (File: `SchM.c`)
```c
/* as/com/as.infrastructure/system/SchM/SchM.c: Dòng 491-555 */
/* Đặc điểm: Không có trạng thái WAITING, chạy 1 mạch xử lý các hàm chu kỳ rồi kết thúc */
TASK(SchM_BswService)
{
    OS_TASK_BEGIN();
    
    /* 1. Thực thi chu kỳ các module truyền thông BSW */
    SCHM_MAINFUNCTION_COMTX();
    SCHM_MAINFUNCTION_COMRX();
    SCHM_MAINFUNCTION_CAN_WRITE();
    SCHM_MAINFUNCTION_CAN_READ();
    
    /* 2. Kết thúc Task: Giải phóng CPU và chuyển thẳng về trạng thái SUSPENDED */
    OsTerminateTask(SchM_BswService);
    OS_TASK_END();
}
```

#### 🅱️ Mã Nguồn Gốc Extended Task: [`TASK(TaskNmInd)`](../../as/com/as.application/common/config/OsekNm_Cfg.c#L93-L122) (File: `OsekNm_Cfg.c`)
```c
/* as/com/as.application/common/config/OsekNm_Cfg.c: Dòng 93-122 */
/* Đặc điểm: Có Stack riêng, chủ động gọi WaitEvent() để dừng chờ tín hiệu Quản trị mạng */
TASK(TaskNmInd)
{
    StatusType ercd;
    EventMaskType mask;
    OS_TASK_BEGIN();
    
    /* 1. Dừng chờ một trong các sự kiện NM kích hoạt từ ngắt CAN (Trạng thái WAITING) */
    ercd = WaitEvent(EventNmNormal | EventNmLimphome | EventNmStatus | EventRingData);
    if(E_OK == ercd)
    {
        /* 2. Đọc sự kiện kích hoạt và xử lý */
        GetEvent(TASK_ID_TaskNmInd, &mask);
        if((mask & EventNmNormal) != 0)
        {
            printf("In NM normal state, config changed.\n");
        }
        if((mask & EventNmStatus) != 0)
        {
            printf("NM network status changed.\n");
        }
        /* 3. Xóa cờ sự kiện sau khi xử lý xong */
        ClearEvent(EventNmNormal | EventNmLimphome | EventNmStatus | EventRingData);
    }
    OsTerminateTask(TaskNmInd);
    OS_TASK_END();
}
```

---

### 1.3 🔄 Vòng Đời Siêu Tốc Của 1 Basic Task & Cơ Chế Kích Hoạt (Trigger Without WAITING):

> ❓ **Câu hỏi kinh điển:** *Basic Task không có trạng thái WAITING thì nó nhận Trigger kiểu gì? Vòng đời của nó có phải rất ngắn?*

#### 1. Bản Chất Vòng Đời Basic Task: "Vào Việc ──► Làm Thần Tốc ──► Tự Sát (Terminate)"
Khác với Thread trong FreeRTOS (sống vĩnh viễn trong vòng lặp `while(1)` và ngủ ở `BLOCKED/WAITING`), một **Basic Task trong AUTOSAR/OSEK** được thiết kế để sống chớp nhoáng:
* Khi không có việc: Nằm "chết lâm sàng" ở trạng thái `SUSPENDED` (**0 bytes RAM Stack, 0% CPU**).
* Khi có sự kiện kích hoạt: Bật dậy chuyển sang `READY` $\rightarrow$ `RUNNING` $\rightarrow$ Thực thi logic trong khoảng **vài Micro-giây ($\mu s$)** $\rightarrow$ Gọi `TerminateTask()` tự sát về lại `SUSPENDED`!

```mermaid
sequenceDiagram
    autonumber
    participant Timer as Phần Cứng SysTick Counter (portable.c / Mcu.c)
    participant Counter as Kernel SignalCounter() (counter.c)
    participant AlarmAction as Alarm_BswService_Action() (Os_Cfg.c)
    participant Scheduler as Kernel Sched_GetReady() (sched-bubble.c)
    participant Task as TASK(SchM_BswService) (SchM.c)

    Note over Task: [t = 0.00ms] Trạng Thái: SUSPENDED (0 bytes Stack RAM)
    Timer->>Counter: SysTick ngắt mỗi 1ms -> Gọi SignalCounter(COUNTER_ID_OsClock)
    Note over Counter: [t = 10.00ms] Counter đếm đủ 10ms -> Alarm hết hạn (Expired)
    Counter->>AlarmAction: Thực thi Action callback AlarmConstArray[ALARM_ID_Alarm_BswService].Action()
    AlarmAction->>Scheduler: Gọi ActivateTask(TASK_ID_SchM_BswService)
    Note over Task: [t = 10.00ms] Trạng Thái: READY (Đưa vào Binary Heap)
    Scheduler->>Task: Dispatch cấp CPU thực thi (Trạng Thái: RUNNING)
    Note over Task: [t = 10.01ms - 10.05ms] Thực thi hàm ComTx, ComRx, CanWrite
    Task->>Scheduler: Gọi OsTerminateTask(SchM_BswService)
    Note over Task: [t = 10.05ms] Trạng Thái: SUSPENDED (Giải phóng 100% Stack RAM)
    Note over Task: [t = 10.05ms -> 20.00ms] Ngủ sâu với 0% tài nguyên CPU/RAM
```

---

#### 2. Minh Chứng Vòng Đời Thực Tế Của `SchM_BswService` Qua Mã Nguồn Dự Án `as`:

##### 1️⃣ Bước 1: Khởi động bộ đếm chu kỳ 10ms trong [`SchM.c: L410-L485`](../../as/com/as.infrastructure/system/SchM/SchM.c#L410-L485)
```c
/* as/com/as.infrastructure/system/SchM/SchM.c */
TASK(SchM_Startup)
{
    OS_TASK_BEGIN();
    EcuM_StartupTwo();
    
    /* Cài đặt Alarm chu kỳ: Bắt đầu sau 10 tick và lặp lại mỗi 10 tick (10ms) */
    SetRelAlarm(ALARM_ID_Alarm_BswService, 10, 10);
    
    OsTerminateTask(SchM_Startup);
    OS_TASK_END();
}
```

##### 2️⃣ Bước 2: Chuỗi Ngắt Phần Cứng Timer Đánh Thức `SignalCounter()` & Cơ Chế Phân Định Ngắt (Core Exception vs External IRQ tisr_pc)

> 💡 **Bản chất phần cứng & Câu hỏi phân định sâu:**  
> *"Hàm ngắt phần cứng Timer thực chất là hàm nào trong mã nguồn? Nó được đăng ký ở đâu trong Vector Table? Tại sao nó không đi qua `knl_isr_handler` và mảng con trỏ hàm `tisr_pc` như ngắt ngoại vi thông thường?"*

###### 🔬 1. Giải Phẫu Đường Đi Của Ngắt Lõi SysTick (Core Exception 15) Trong Mã Nguồn Thực Tế:
Trong kiến trúc ARM Cortex-M của vi điều khiển ô tô, nhịp thời gian hệ điều hành (OS Tick) được điều khiển bởi bộ đếm **SysTick Timer** tích hợp sẵn trong nhân CPU. SysTick là một **Ngoại lệ nội tại của lõi CPU (Core Exception)** mang mã số **Exception 15**, hoàn toàn độc lập với các ngắt ngoại vi thông thường (External IRQs từ 16 trở đi):

```
+===================================================================================================+
|               CHUỖI GỌI HÀM TỪ PHẦN CỨNG SYSTICK ĐẾN BỘ ĐẾM COUNTER TRONG ASCORE                 |
+===================================================================================================+

[1. PHẦN CỨNG BẬT BỘ ĐẾM SYSTICK TRONG MCAL]
   Mcu_DistributePllClock() (as/com/as.infrastructure/arch/lm3s/mcal/Mcu.c: L128-L130)
   ├── SysTickPeriodSet(McuE_GetSystemClock() / 1000);  // Nạp chu kỳ 1ms
   ├── SysTickIntEnable();                              // Kích hoạt ngắt Exception 15 trong NVIC
   └── SysTickEnable();                                 // Kích hoạt bộ đếm
        │
        ▼ (Mỗi khi đếm hết 1ms, phần cứng NVIC kích hoạt Exception 15)
[2. BẢNG VECTOR TABLE TRỎ VÀO ENTRY 15]
   __vector_table[15] (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S: L64)
   └── .word knl_system_tick   <-- Gắn cứng địa chỉ hàm hợp ngữ knl_system_tick (Địa chỉ map: 0x00012586)
        │
        ▼
[3. HÀM WRAPPER HỢP NGỮ XỬ LÝ NGẮT]
   knl_system_tick (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S: L226-L230)
   ├── bl EnterISR                  // Chuyển ngăn xếp sang ISR Stack, tăng biến l_nested_isr_cnt
   ├── bl knl_system_tick_handler   // Gọi trực tiếp hàm C xử lý Tick (Địa chỉ map: 0x00012248)
   └── b  ExitISR                   // Thoát ngắt, kiểm tra cướp quyền (Preemption)
        │
        ▼
[4. HÀM C ĐIỀU HÀNH NHỊP TICK CỦA KERNEL]
   knl_system_tick_handler() (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portable.c: L132-L141)
   └── if (knl_dispatch_started) {
           OsTick();                // Tăng bộ đếm tick toàn cục
           SignalCounter(0);        // <=== GỌI HÀM KÍCH HOẠT COUNTER CỦA OS! (Địa chỉ map: 0x00010f1c)
       }
+===================================================================================================+
```

###### ⚖️ 2. So Sánh Phân Định Rõ Ràng: Ngắt SysTick vs Ngắt Ngoại Vi Đi Qua `knl_isr_handler` & `tisr_pc`:

Kỹ sư thường thắc mắc: *"Tại sao ngắt SysTick lại không đi qua hàm `knl_isr_handler` và bảng con trỏ `tisr_pc`?"* — Câu trả lời nằm ở thiết kế phần cứng vi điều khiển:

| Tiêu Chí So Sánh | Ngắt Nhịp Hệ Thống (SysTick Timer) | Ngắt Ngoại Vi Khác (CAN, UART, Timer Ngoại Vi) |
| :--- | :--- | :--- |
| **Bản Chất Ngắt** | **Core Exception 15** (Ngoại lệ nội tại của nhân CPU ARM). | **External Interrupt (IRQ 0+)** từ ngoại vi phần cứng ngoài lõi. |
| **Vị Trí Vector Table** | Nằm cố định tại **Entry [15]** (`startup.S: L64`). | Nằm từ **Entry [16] trở đi** (`startup.S: L67-L110`). |
| **Hàm Đăng Ký Assembly** | Gắn thẳng con trỏ `.word knl_system_tick`. | Toàn bộ các vector 16+ đều trỏ chung vào `.word knl_isr_process`. |
| **Đường Đi Xử Lý** | `knl_system_tick` ──► Gọi trực tiếp `knl_system_tick_handler()` ──► `SignalCounter(0)`. **Cực nhanh, tối ưu chu kỳ CPU!** | `knl_isr_process` ──► Đọc thanh ghi `IPSR` lấy `intno` ──► Gọi `knl_isr_handler(intno)`. |
| **Cơ Chế Tra Bảng `tisr_pc`** | **KHÔNG DÙNG** (Vì `intno` bằng `15` $\le 15$). | **CÓ DÙNG**: Hàm `knl_isr_handler` kiểm tra `if (intno > 15)` rồi gọi hàm đăng ký `tisr_pc[intno - 16]()`. |
| **Khi Nào Timer Dùng `tisr_pc`?** | Không bao giờ. | **Khi ECU không dùng SysTick mà dùng Hardware General Purpose Timer (GPT)** như Timer0 hoặc PIT trên chip MPC56xx! Lúc này GPT Timer được cấu hình là ISR Category 2 trong ARXML, hàm ISR của nó nằm trong `tisr_pc` và chính hàm đó sẽ gọi `SignalCounter(0)`. |

###### 📁 3. Bằng Chứng Thực Tế 100% Trong File Map (`lm3s6965evb.map`):
Khi biên dịch dự án `ascore`, file bản đồ liên kết bộ nhớ minh chứng tuyệt đối chuỗi gọi hàm này đã được nạp vào vi điều khiển:
```text
Offset 0x0000003C (Entry 15): .word knl_system_tick
Địa chỉ 0x00012586: knl_system_tick         (trong portableS.o)
Địa chỉ 0x00012248: knl_system_tick_handler (trong portable.o)
Địa chỉ 0x00010f1c: SignalCounter           (trong counter.o)
```

* Trong kernel [`as/com/as.infrastructure/system/kernel/askar/kernel/counter.c: L24-L65`](../../as/com/as.infrastructure/system/kernel/askar/kernel/counter.c#L24-L65):
  ```c
  /* as/com/as.infrastructure/system/kernel/askar/kernel/counter.c */
  StatusType SignalCounter(CounterType CounterID)
  {
      /* 1. Tăng giá trị thời gian thực tế của Counter */
      CounterVarArray[CounterID].value++;
      curValue = CounterVarArray[CounterID].value;

      #if (ALARM_NUM > 0)
      /* 2. Quét danh sách Alarm đang chờ trên Counter */
      while(NULL != (pVar = TAILQ_FIRST(&CounterVarArray[CounterID].head)))
      {
          if (pVar->value == curValue) /* Alarm đã đến hạn (Expired) */
          {
              AlarmID = pVar - AlarmVarArray;
              TAILQ_REMOVE(&CounterVarArray[CounterID].head, &AlarmVarArray[AlarmID], entry);
              OS_STOP_ALARM(&AlarmVarArray[AlarmID]);
              
              /* 3. Tự động nạp lại chu kỳ 10ms tiếp theo (Periodic Reload) */
              if(AlarmVarArray[AlarmID].period != 0)
              {
                  Os_StartAlarm(AlarmID, (TickType)(curValue + AlarmVarArray[AlarmID].period),
                                AlarmVarArray[AlarmID].period);
              }

              /* 4. Thực thi Action Callback của Alarm */
              AlarmConstArray[AlarmID].Action();
          }
          else { break; }
      }
      #endif
  }
  ```
* Hàm Action Callback được sinh mã tự động trong [`as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c: L267-L270`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L267-L270):
  ```c
  /* as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c */
  static void Alarm_BswService_Action(void)
  {
      /* Đánh thức Basic Task SchM_BswService từ SUSPENDED -> READY */
      (void)ActivateTask(TASK_ID_SchM_BswService);
  }
  ```

##### 3️⃣ Bước 3: Basic Task thực thi trong $50\mu s$ rồi tự sát trong [`SchM.c: L491-L555`](../../as/com/as.infrastructure/system/SchM/SchM.c#L491-L555)
```c
/* as/com/as.infrastructure/system/SchM/SchM.c */
TASK(SchM_BswService)
{
    OS_TASK_BEGIN();
    
    /* 1. Xử lý các gói tin truyền thông BSW */
    SCHM_MAINFUNCTION_COMTX();
    SCHM_MAINFUNCTION_COMRX();
    SCHM_MAINFUNCTION_CAN_WRITE();
    SCHM_MAINFUNCTION_CAN_READ();
    
    /* 2. Tự sát: Giải phóng CPU và quay về SUSPENDED */
    OsTerminateTask(SchM_BswService);
    OS_TASK_END();
}
```

---

### 1.4 🔄 Vòng Đời Bất Tử Của 1 Extended Task: Bản Chất Vòng Lặp `while(1)` / `for(;;)` & Cơ Chế Giải Phóng CPU Tại `WaitEvent()`:

> ❓ **Câu hỏi kỹ nghệ kinh điển:**  
> *"Tại sao trong các Extended Task (như `Task_CanRxHandler`, `TaskShell`, `TaskNmInd`), ta luôn thấy có một vòng lặp vô hạn `while(1)` hoặc `for(;;)` mà không có điều kiện thoát? Nếu không thoát được vòng lặp thì làm sao nó nhường CPU cho các task khác chạy?"*

#### 1. Bản Chất Vòng Đời Extended Task: "Worker Daemon Bất Tử" (Lifecycle-Persistent Server):
Khác hoàn toàn với Basic Task mang tính chất "chớp nhoáng" (Transient), một **Extended Task** trong hệ điều hành thời gian thực OSEK/AUTOSAR đóng vai trò là một **Event Server / Worker Daemon**:
* **Khởi tạo 1 lần duy nhất lúc Boot (`Autostart = True`):** Task thức dậy, thiết lập biến, đăng ký tài nguyên.
* **Sống vĩnh viễn:** Task không bao giờ kết thúc hàm suốt vòng đời hoạt động của ECU (từ khi bật chìa khóa xe cho đến khi tắt máy).
* **Cơ chế "Nhả CPU tại chỗ" (Blocking Call Mechanism):** Task không nhả CPU bằng cách gọi `TerminateTask()` thoát hàm, mà tự phanh hãm đưa mình vào trạng thái **`WAITING`** ngay tại dòng lệnh **`WaitEvent()`**!

```text
TASK(Task_Extended)
{
    while(1)
    {
        WaitEvent(Event_A | Event_B); ───► [TASK DỪNG LẠI TẠI ĐÂY!]
                                           1. Kernel đóng băng Task, chuyển từ RUNNING -> WAITING.
                                           2. Toàn bộ thanh ghi CPU và Stack của Task được giữ nguyên.
                                           3. CPU được bàn giao 100% cho Task khác.
                                           Task tiêu tốn đúng 0% CPU trong lúc chờ!
                                           
        /* --- ĐOẠN DƯỚI NÀY ĐỨNG YÊN, CHỈ CHẠY KHI ĐƯỢC ĐÁNH THỨC --- */
        GetEvent(Task_Extended, &active_events);
        ClearEvent(active_events);        /* Bắt buộc dọn cờ sự kiện */
        /* Xử lý dữ liệu */
    }
    (void)TerminateTask();                /* Điểm thoát danh nghĩa (MISRA-C / Graceful Shutdown) */
}
```

---

#### 2. Minh Chứng Thực Tế 100% Từ Mã Nguồn Dự Án `as`: Case Study `TaskShell` & `EventShellInput`:

Để đối chiếu với mã nguồn chuẩn mực đang vận hành thực tế trong kho code `Study_AUTOSAR-main`, hãy khảo sát module Shell điều khiển dòng lệnh qua cổng nối tiếp UART:
* **File cấu hình XML:** [`as/com/as.infrastructure/system/shell/shell.xml`](../../as/com/as.infrastructure/system/shell/shell.xml)
* **File mã nguồn C:** [`as/com/as.infrastructure/system/shell/shell.c`](../../as/com/as.infrastructure/system/shell/shell.c)
* **File ánh xạ macro:** [`as/com/as.infrastructure/system/kernel/Os.h`](../../as/com/as.infrastructure/system/kernel/Os.h)

##### 🅰️ Triển khai C Thực Tế Của `TaskShell` ([`shell.c: L543-L560`](../../as/com/as.infrastructure/system/shell/shell.c#L543-L560)):
```c
/* as/com/as.infrastructure/system/shell/shell.c */
TASK(TaskShell)
{
    OS_TASK_BEGIN();
    SHELL_Mainloop();            /* Nhảy vào vòng lặp bất tử của Shell */
    OsTerminateTask(TaskShell);  /* Điểm thoát danh nghĩa (MISRA-C / Defensive) */
    OS_TASK_END();
}

void SHELL_Mainloop(void)
{
    SHELL_puts("AS Shell version 0.1\n");
    doPrompt();

    for(;;)                      /* VÒNG LẶP VÔ HẠN (LIFECYCLE PERSISTENT DAEMON) */
    {
        c = SHELL_getc();        /* ĐỌC KÝ TỰ — NƠI TASK SẼ NGỦ GIẢI PHÓNG CPU */

        /* Khi thức dậy và nhận được ký tự, xử lý lệnh */
        if( c == '\n' ) {
            cmdLine[lineIndex] = '\0';
            SHELL_RunCmd(cmdLine, &cmdRv);
            doPrompt();
        } else {
            cmdLine[lineIndex++] = c;
            SHELL_putc(c);       /* Echo lại ký tự lên màn hình */
        }
    }
}
```

##### 🅱️ Trọng Tâm Giải Phóng CPU Tại `SHELL_getc()` ([`shell.c: L191-L218`](../../as/com/as.infrastructure/system/shell/shell.c#L191-L218)):
```c
static char SHELL_getc(void)
{
    char c;
    rb_size_t r;
    imask_t imask;

    do
    {
        Irq_Save(imask);
        r = RB_POP(shin, &c, 1);    /* 1. Thử lấy ký tự từ bộ đệm RingBuffer */
        Irq_Restore(imask);

        if(0 == r)                  /* 2. BUFFER RỖNG (CHƯA CÓ AI GÕ PHÍM) */
        {
            /* 3. TỰ ĐỘNG CHUYỂN SANG TRẠNG THÁI WAITING — GIẢI PHÓNG 100% CPU! */
            StatusType ercd = OsWaitEvent(TaskShell, EventShellInput);

            /* 4. KHI CÓ PHÍM BẤM ĐƯỢC ĐÁNH THỨC DẬY -> XÓA CỜ NGAY TẠI ĐÂY */
            OsClearEvent(TaskShell, EventShellInput);
        }
    } while(0 == r);

    return c;
}
```

##### 🆎 Ngắt Ngoại Vi Trigger Sự Kiện ([`shell.c: L159-L189`](../../as/com/as.infrastructure/system/shell/shell.c#L159-L189)):
```c
void SHELL_input(char c)
{
    Irq_Save(imask);
    r = RB_PUSH(shin, &c, 1);                  /* Đẩy ký tự vào RingBuffer */
    Irq_Restore(imask);

    /* BẮN SỰ KIỆN ĐÁNH THỨC TaskShell ĐANG NGỦ TRONG WaitEvent()! */
    ercd = OsSetEvent(TaskShell, EventShellInput); 
}
```

---

#### 3. Sơ Đồ Tuần Tự (Sequence Diagram) 5 Giai Đoạn Từ File XML Đến Runtime Trigger:

```mermaid
sequenceDiagram
    autonumber
    participant XML as shell.xml (Thiết Kế Tĩnh)
    participant Gen as ArGen (GenOS.py)
    participant App as TaskShell (Consumer Daemon)
    participant Kernel as OSEK OS Kernel (TCB)
    participant HW as UART RX / Stdio (Producer)

    Note over XML,Gen: GIAI ĐOẠN 1 & 2: THIẾT KẾ TĨNH & SINH MÃ
    XML->>Gen: Khai báo TaskShell (Priority 1) + EventShellInput (Mask 0x01)
    Gen->>Gen: Sinh EVENT_MASK_TaskShell_EventShellInput = 0x01
    Gen->>Gen: Bật #define EXTENDED_TASK & sinh macro OsWaitEvent / OsSetEvent

    Note over App,Kernel: GIAI ĐOẠN 3: KHỞI ĐỘNG HỆ THỐNG (BOOT-UP)
    Kernel->>App: Autostart=True -> TaskShell vào RUNNING
    App->>App: Vào for(;;) -> gọi SHELL_getc() -> RingBuffer rỗng
    App->>Kernel: Gọi OsWaitEvent(TaskShell, EventShellInput)
    Kernel->>Kernel: Đặt TaskShell = WAITING, đóng băng Context & Stack
    Note over Kernel: Task tiêu tốn đúng 0% CPU, nhường CPU cho các Task khác!

    Note over HW,App: GIAI ĐOẠN 4 & 5: RUNTIME TRIGGER TỪ PHẦN CỨNG
    HW->>HW: Người dùng gõ phím 'h' trên terminal -> Ngắt UART RX kích hoạt!
    HW->>App: Gọi SHELL_input('h') -> PUSH 'h' vào RingBuffer shin
    HW->>Kernel: Gọi OsSetEvent(TaskShell, EventShellInput)
    Kernel->>Kernel: Bật bit 0x01 trong TCB, chuyển TaskShell từ WAITING -> READY
    Kernel->>App: Cấp CPU -> TaskShell thức dậy TIẾP TỤC NGAY SAU OsWaitEvent()!
    App->>Kernel: Gọi OsClearEvent(TaskShell, EventShellInput) xóa bit dọn cờ
    App->>App: POP 'h' từ RingBuffer -> In ra terminal & Xử lý lệnh
    App->>Kernel: Hết ký tự -> Vòng for(;;) lặp lại -> Gọi OsWaitEvent() ngủ tiếp!
```

---

#### 4. Vai Trò Thực Sự Của `TerminateTask()` Ở Cuối Hàm:
Nếu vòng lặp `while(1)` / `for(;;)` không bao giờ thoát, tại sao ở cuối hàm luôn có `TerminateTask()`?
1. **Tuân thủ chuẩn MISRA-C & Tránh Warning của Compiler:** Trình biên dịch (GCC, Tasking, IAR) và công cụ phân tích tĩnh (Coverity, Polyspace) yêu cầu mọi hàm `TASK()` phải có điểm kết thúc chuẩn mực.
2. **Kịch bản Tắt máy ECU (Graceful ECU Shutdown):** Khi xe tắt chìa khóa hoặc chuyển sang chế độ ngủ (Sleep Mode), BSW gửi sự kiện tắt máy (`Event_Shutdown`). Lúc này code thực hiện `break;` thoát khỏi vòng lặp và gọi `TerminateTask()` để đưa task về `SUSPENDED` an toàn trước khi ngắt nguồn.

---

#### 5. Giải Phẫu Cơ Chế Mặt Nạ Sự Kiện (Event Masking Mechanics): Biến `&active_events`, Kiểu `EventMaskType` & Các Phép Toán Bit (`|`, `&`, `~`):

> ❓ **Câu hỏi kỹ nghệ kinh điển:**  
> *"Lệnh `WaitEvent(Event_CanFrameRx | Event_CanError)` chờ sự kiện xong thì đọc mask sự kiện đã kích hoạt như thế nào? Biến `&active_events` ở đâu ra, và bản chất 'Mask sự kiện kích hoạt' là gì bên trong bộ nhớ vi điều khiển?"*

##### 🔬 1. `&active_events` Là Gì & Được Khai Báo Ở Đâu?
* **Bản chất biến:** `active_events` **không phải biến toàn cục của hệ điều hành**, mà là **một biến cục bộ (Local Variable / Auto Variable)** do chính kỹ sư phần mềm khai báo ngay tại dòng đầu tiên của hàm `TASK()`:
  ```c
  TASK(Task_CanRxHandler)
  {
      EventMaskType active_events = 0; /* <--- KHAI BÁO BIẾN CỤC BỘ TẠI ĐÂY! */
      StatusType ercd;
      
      while(1)
      {
          /* Chờ một trong 2 sự kiện: Frame nhận (0x01) hoặc Lỗi bus (0x02) */
          WaitEvent(Event_CanFrameRx | Event_CanError);
          
          /* Nhận diện xem sự kiện nào thực sự vừa đánh thức Task */
          ercd = GetEvent(TASK_ID_Task_CanRxHandler, &active_events);
          ...
      }
  }
  ```
* **Kiểu dữ liệu `EventMaskType`:** Trong chuẩn OSEK OS và file định nghĩa [`kernel.h: L63`](../../as/com/as.infrastructure/system/kernel/askar/include/kernel.h#L63), `EventMaskType` thực chất là một số nguyên không dấu 32-bit:
  ```c
  typedef uint32_t        EventMaskType;    /* Mặt nạ 32-bit: Mỗi bit đại diện cho 1 Event duy nhất */
  typedef EventMaskType*  EventMaskRefType; /* Con trỏ trỏ tới mặt nạ sự kiện */
  ```
* **Vì sao phải truyền con trỏ dấu `&` (`&active_events`)?**
  Chữ ký hàm chuẩn OSEK của [`GetEvent()`](../../as/com/as.infrastructure/system/kernel/askar/kernel/event.c#L147-L173) là:
  ```c
  StatusType GetEvent(TaskType TaskID, EventMaskRefType Mask);
  ```
  Tham số thứ 2 là **Tham số đầu ra (Output Parameter)** nhận địa chỉ vùng nhớ `&active_events`. Kernel sẽ ghi đè giá trị các bit sự kiện hiện tại của Task vào ô nhớ này trên Stack của Task.

---

##### 🧮 2. "Mask Sự Kiện Đã Được Kích Hoạt" (Active Event Mask) Là Gì?
Trong lập trình vi điều khiển, một **"Mask" (Mặt nạ bit)** là kỹ thuật gán mỗi sự kiện tương ứng với **đúng 1 bit nhị phân độc lập** (Bit flag):

Khi ta khai báo trong file XML cấu hình (ví dụ [`config.xml`](../../as/com/as.application/common/config/config.xml#L18-L23)):
```xml
<EventList>
    <Event Name="Event_CanFrameRx" Mask="0x01" />  <!-- Bit 0: 0000 0001 -->
    <Event Name="Event_CanError"   Mask="0x02" />  <!-- Bit 1: 0000 0010 -->
    <Event Name="Event_CanTxDone"  Mask="0x04" />  <!-- Bit 2: 0000 0100 -->
</EventList>
```
Công cụ sinh mã ArGen tạo ra các hằng số macro nhị phân trong `Os_Cfg.h`:
* `Event_CanFrameRx` = `0x01` (`0b00000001`)
* `Event_CanError`   = `0x02` (`0b00000010`)
* `Event_CanTxDone`  = `0x04` (`0b00000100`)

Khi Task gọi:
```c
WaitEvent(Event_CanFrameRx | Event_CanError); /* 0x01 | 0x02 = 0x03 (Chờ bit 0 HOẶC bit 1) */
```
Task sẽ rơi vào ngủ vì đang chờ **1 trong 2 sự kiện**. Khi được đánh thức dậy, Task **hoàn toàn chưa biết ai vừa đánh thức mình**:
* Có phải vừa nhận được frame CAN mới (`0x01`)?
* Hay do đường truyền chập mạch gây lỗi Bus-Off (`0x02`)?
* Hay ngẫu nhiên cả hai sự kiện cùng xuất hiện đồng thời (`0x03`)?

Lúc này, Task gọi `GetEvent(Task_CanRxHandler, &active_events)`. Con số Kernel trả về trong biến `active_events` chính là **Mặt nạ sự kiện kích hoạt (Active Event Mask)**:

| Giá trị `active_events` (Hex) | Dạng Nhị Phân (Binary) | Trạng Thái Kích Hoạt Thực Tế | Hành Vi Xử Lý Của Task |
| :---: | :---: | :--- | :--- |
| **`0x01`** | `0000 0001` | **Chỉ có `Event_CanFrameRx` bật.** | Đọc gói tin CAN từ Mailbox/FIFO. |
| **`0x02`** | `0000 0010` | **Chỉ có `Event_CanError` bật.** | Phục hồi lỗi truyền thông Bus-Off. |
| **`0x03`** | `0000 0011` | **CẢ HAI ĐỀU BẬT ĐỒNG THỜI!** | Chạy cả 2 nhánh: Đọc gói tin xong rồi reset bộ đếm lỗi CAN. |

Task sử dụng phép toán **Bitwise AND (`&`)** để trích xuất từng cờ sự kiện:
```c
if ((active_events & Event_CanFrameRx) != 0) {
    /* Đúng là bit 0 đã bật -> Xử lý frame CAN */
}
if ((active_events & Event_CanError) != 0) {
    /* Đúng là bit 1 đã bật -> Xử lý lỗi bus */
}
```

---

##### ⚙️ 3. Giải Phẫu Cấu Trúc Dữ Liệu Lõi & 4 Hàm Quản Trị Sự Kiện Của Kernel:

Trong mã nguồn lõi của hệ điều hành AS Core ([`kernel_internal.h: L276-L289`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L276-L289)), mỗi Extended Task quản lý sự kiện bằng struct 2 trường trong RAM:

```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h */
typedef struct
{
    EventMaskType set;   /* Chứa các bit sự kiện ĐÃ ĐƯỢC BẬT (Bởi SetEvent) */
    EventMaskType wait;  /* Chứa các bit sự kiện MÀ TASK ĐANG CHỜ (Bởi WaitEvent) */
} EventVarType;
```

Bốn hàm API sự kiện OSEK trong [`askar/kernel/event.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/event.c) thao tác trực tiếp trên 2 thanh ghi mềm này:

```
[1. WaitEvent(Mask)] (event.c: L230-L268)
   ├── Kiểm tra nếu (Mask & pEventVar->set) == 0:
   │   ├── Ghi nhận: pEventVar->wait = Mask;  // Lưu mặt nạ các bit task đang chờ
   │   ├── Chuyển trạng thái: Task.state = WAITING;
   │   └── Bàn giao CPU: Sched_GetReady() -> Os_PortDispatch();
   └── Nếu sự kiện đã bật sẵn từ trước: Không ngủ, tiếp tục thực thi ngay!

[2. SetEvent(TaskID, Mask)] (event.c: L53-L96)
   ├── Bật bit cờ: Task.pEventVar->set |= Mask;  // Phép OR nhị phân bật bit lên 1
   └── Kiểm tra điều kiện đánh thức:
       if (0 != (pEventVar->set & pEventVar->wait))
       {
           pEventVar->wait = 0;
           Task.state = READY;
           Sched_AddReady(TaskID);  // Đưa Task vào hàng đợi sẵn sàng / Preempt nếu ưu tiên cao hơn
       }

[3. GetEvent(TaskID, Mask)] (event.c: L173-L203)
   └── Copy giá trị: *Mask = Task.pEventVar->set;  // Đọc toàn bộ các bit sự kiện đang bật gán vào biến active_events

[4. ClearEvent(Mask)] (event.c: L117-L144)
   └── Xóa bit cờ: Task.pEventVar->set &= ~Mask;  // Phép AND với NOT để hạ bit về 0 an toàn!
```

---

##### 📁 4. Trích Dẫn Mã Nguồn Thực Tế Trong Dự Án `as`:

###### 🅰️ Minh chứng trọn vẹn chu trình `mask` trong [`OsekNm_Cfg.c: L93-L122`](../../as/com/as.application/common/config/OsekNm_Cfg.c#L93-L122):
```c
/* as/com/as.application/common/config/OsekNm_Cfg.c */
TASK(TaskNmInd)
{
    StatusType ercd;
    EventMaskType mask;  /* 1. KHAI BÁO BIẾN LOCAL HỨNG MASK SỰ KIỆN */
    OS_TASK_BEGIN();
    
    /* 2. Dừng chờ 4 sự kiện mạng cùng lúc (Bitwise OR: 0x01 | 0x02 | 0x04 | 0x08 = 0x0F) */
    ercd = WaitEvent(EventNmNormal | EventNmLimphome | EventNmStatus | EventRingData);
    if(E_OK == ercd)
    {
        /* 3. Đọc cờ sự kiện hiện có vào &mask */
        GetEvent(TASK_ID_TaskNmInd, &mask);
        
        /* 4. Dùng toán tử AND (&) để kiểm tra từng bit độc lập */
        if((mask & EventNmNormal) != 0)
        {
            printf("In NM normal state,config changed.\n");
        }
        if((mask & EventNmLimphome) != 0)
        {
            printf("In NM limphome state,config changed.\n");
        }
        if((mask & EventNmStatus) != 0)
        {
            printf("NM network status changed.\n");
        }
        if((mask & EventRingData) != 0)
        {
            printf("NM Ring Data ind.\n");
        }
        
        /* 5. Dập tắt toàn bộ các cờ sự kiện đã xử lý */
        ClearEvent(EventNmNormal | EventNmLimphome | EventNmStatus | EventRingData);
    }
    OsTerminateTask(TaskNmInd);
    OS_TASK_END();
}
```

---

#### 6. Phân Biệt 2 Trường Phái Thiết Kế Extended Task: Worker Daemon Bất Tử `while(1)` vs. One-Shot Extended Task (Giải Mã `TaskNmInd`):

> ❓ **Câu hỏi phản biện sâu sắc:**  
> *"Tại sao nói Extended Task phải có vòng lặp vô hạn `while(1)` để sống vĩnh viễn, nhưng trong `TASK(TaskNmInd)` ở trên lại không có vòng lặp mà kết thúc bằng `OsTerminateTask()`?"*

##### 1. Phân Loại 2 Trường Phái Thiết Kế:

| Tiêu Chí So Sánh | 🔄 Trường Phái 1: Worker Daemon Bất Tử (`while(1)`) *(Chuẩn Công Nghiệp OEM)* | ⚡ Trường Phái 2: One-Shot Extended Task *(Mã Mẫu Demo Như `TaskNmInd`)* |
| :--- | :--- | :--- |
| **Cấu trúc mã nguồn** | Bắt buộc có `while(1)` hoặc `for(;;)` bao quanh `WaitEvent()`. | Không có vòng lặp. Chạy 1 lượt rồi kết thúc bằng `TerminateTask()`. |
| **Vòng đời (Lifecycle)** | Sống vĩnh viễn suốt chu trình xe chạy (`WAITING` $\leftrightarrow$ `READY` $\leftrightarrow$ `RUNNING`). Không bao giờ chuyển về `SUSPENDED`. | Chạy xong 1 lượt $\to$ Tự sát chuyển về **`SUSPENDED`**! |
| **Cơ chế tái kích hoạt (Re-trigger)** | Dùng **`SetEvent()`** từ ngắt phần cứng hoặc Task khác. Cực nhanh vì Stack và Context luôn được giữ nguyên. | **Bắt buộc dùng `ActivateTask()`** để hồi sinh Task từ `SUSPENDED`! |
| **Hậu quả nếu dùng sai** | Nếu quên `ClearEvent()` sẽ rơi vào bẫy spinlock 100% CPU. | Nếu Task đã về `SUSPENDED` mà bên ngoài gọi `SetEvent()` thì **Hệ điều hành sẽ văng lỗi `E_OS_STATE` (0x07)**! |
| **Ví dụ trong codebase** | [`TASK(TaskShell)`](../../as/com/as.infrastructure/system/shell/shell.c#L442-L460), `Task_CanRxHandler` (Task 2.4). | [`TASK(TaskNmInd)`](../../as/com/as.application/common/config/OsekNm_Cfg.c#L93-L122). |

##### 2. Bằng Chứng Kỹ Nghệ: Cơ Chế "Hồi Sinh" Của OSEK NM Trong [`OsekNm.c`](../../as/com/as.infrastructure/communication/OsekNm/OsekNm.c#L195-L213):
Vì `TaskNmInd` tự sát về `SUSPENDED`, nên khi có sự kiện mạng tiếp theo, module Quản trị mạng OSEK NM **không thể gọi `SetEvent()`** mà buộc phải gọi **`ActivateTask()`** để khởi động lại Task từ đầu:

```c
/* as/com/as.infrastructure/communication/OsekNm/OsekNm.c: L195-L213 */
if(NM_ControlBlock[NetId].nmIndDeltaConfig.normal.SMode == SignalActivation)
{
    /* HỒI SINH TASK TỪ SUSPENDED BẰNG ACTIVATETASK (VÌ TASK KHÔNG CÓ WHILE(1)) */
    (void)ActivateTask(NM_ControlBlock[NetId].nmIndDeltaConfig.normal.TaskId);
}
else
{
    /* BẮN SỰ KIỆN SETEVENT KHI TASK ĐANG SỐNG TRONG VÒNG LẶP (SIGNAL EVENT) */
    (void)SetEvent(NM_ControlBlock[NetId].nmIndDeltaConfig.normal.TaskId, ...);
}
```

> 💡 **Kết luận thực tế Tier-1 / OEM:**  
> Đoạn code `TASK(TaskNmInd)` trong `OsekNm_Cfg.c` là một **file code ví dụ mẫu (Stub/Sample Demo)** của tác giả dự án (chú thích tại dòng 124: `/* This is an example of how to write NMInit() */`).  
> Trong các dự án phần mềm ô tô thương mại (Bosch, Continental, LG VS), **99.9% Extended Task xử lý sự kiện (CAN RX, UDS Diagnostic, Shell) đều bắt buộc phải dùng vòng lặp `while(1)`** để bảo đảm tính tất định, tránh lãng phí thời gian nạp lại ngữ cảnh Stack và triệt tiêu lỗi `E_OS_STATE`.

---

### 1.5 🏎️ ECU Đơn Nhân vs. Đa Nhân & Cơ Chế Thực Thi Đa Tác Vụ (Single-Core vs. Multi-Core):

> ❓ **Câu hỏi:** *ECU là đơn nhân hay đa nhân? Khi có nhiều Basic Task thì chúng chạy đồng thời hay tuần tự?*

#### 1. Phân Loại Phần Cứng ECU Trên Xe Hơi:
* **ECU Đơn Nhân (Single-Core MCU):** Cửa điện, gạt mưa, đèn xe BCM, điều hòa HVAC — sử dụng các chip nhỏ 16/32-bit như ARM Cortex-M0+/M4 (NXP S32K144, STM32F1).
* **ECU Đa Nhân (Multi-Core MCU - 2 đến 6 Cores):** Quản lý Pin BMS, Điều khiển xe điện VCU, Động cơ Inverter, Hộp đen Gateway, ADAS — sử dụng các chip cao cấp như **Infineon AURIX TC397 (6 lõi TriCore 300MHz)** hoặc **Renesas RH850 (Multi-core)**.

---

#### 2. Cơ Chế Thực Thi Đa Tác Vụ Trên 1 Lõi Đơn (Single-Core Execution):
Trên một lõi CPU đơn, tại một chu kỳ xung nhịp vật lý **CHỈ CÓ DUY NHẤT 1 TASK ĐƯỢC CHẠY**. Cách các Task kết thúc phụ thuộc vào cơ chế lập lịch:

##### 🅰️ Chế Độ Không Tiếm Quyền (Non-Preemptive — Chạy Tuần Tự Tuyệt Đối):
Task A đang chạy thì Task B (ưu tiên cao hơn) xuất hiện $\rightarrow$ Task B **buộc phải chờ xếp hàng**. Task A chạy xong đến `TerminateTask()` thì Task B mới được chạy.
```
CPU Core 0: [──── Task A chạy từ đầu đến cuối ────] ──► [──── Task B mới được chạy ────]
```

##### 🅱️ Chế Độ Có Tiếm Quyền (Preemptive — Chạy Lồng Nhau Kiểu Ngăn Xếp LIFO):
Task A (Priority 2) đang chạy dở dang thì Task B (Priority 8) xuất hiện $\rightarrow$ Kernel **tạm dừng Task A**, lưu ngữ cảnh vào Stack và trao CPU cho Task B chạy ngay lập tức. Sau khi Task B kết thúc (`TerminateTask`), CPU **quay lại chạy nốt phần còn lại của Task A**.
```
Task B (Prio 8):                       [── Chạy B ──] (Terminate)
                                             ▲              │
                                   Preempt   │              │ Return
                                             │              ▼
Task A (Prio 2): [── Chạy A dở dang ─────────┘              └────── Chạy nốt A ──] (Terminate)
```

---

### 1.6 ⚖️ So Sánh Toàn Diện: AUTOSAR / OSEK Task vs. FreeRTOS / POSIX Thread:

| Tiêu Chí Kỹ Thuật | 🚗 AUTOSAR / OSEK OS Task | 💻 FreeRTOS Task / POSIX Thread / Linux |
| :--- | :--- | :--- |
| **1. Triết lý Vòng Đời (Lifecycle)** | **Chạy một mạch rồi Kết Thúc (`TerminateTask`)**. Khi cần thì Kích hoạt lại (`ActivateTask`). Hầu như không dùng `while(1)`. | **Chạy Vòng Lặp Vô Hạn (`while(1)`)**. Khi không có việc thì tự `vTaskDelay()` hoặc Block chờ Queue/Semaphore. |
| **2. Cơ Chế Cấp Phát Bộ Nhớ** | **Tĩnh 100% lúc Compile-time (Static Allocation)**. Khai báo sẵn trong ARXML. Tuyệt đối **cấm dùng `malloc()`** hoặc tạo Task động lúc chạy. | **Động lúc Runtime (Dynamic Creation)**. Có các hàm tạo luồng động như `xTaskCreate()`, `pthread_create()`, `osThreadNew()`. |
| **3. Cơ Chế Ngăn Xếp (Stack Memory)** | **Single Shared Stack (Dùng chung Stack)**: Toàn bộ Basic Task có thể dùng chung 1 vùng RAM duy nhất $= \max(	ext{Stack})$. Tiết kiệm RAM khủng khiếp cho MCU nhỏ. | **Dedicated Stack (Mỗi Thread 1 Stack riêng)**: Bắt buộc cấp phát RAM Stack riêng cho từng Thread. 10 Threads tốn gấp 10 lần RAM. |
| **4. Cơ Chế Đồng Bộ & Tránh Deadlock** | **Giao thức Trần Ưu Tiên Tĩnh (Priority Ceiling Protocol - PCP)**: Mọi quyền truy cập Resource được tính toán sẵn từ file cấu hình. **Triệt tiêu Deadlock 100% từ thiết kế**. | Dùng **Mutex / Semaphore động** với cơ chế Thừa kế ưu tiên (Priority Inheritance). Vẫn có nguy cơ Deadlock nếu lập trình viên lock sai thứ tự. |
| **5. Tính Tất Định & Chuẩn An Toàn** | **Hard Real-Time Cực Khắt Khe**. Đạt chứng chỉ an toàn chức năng cao nhất của ô tô **ISO 26262 ASIL-D**. | Phù hợp thiết bị IoT / Embedded thông thường. Bản gốc FreeRTOS chỉ là Soft Real-Time (cần bản SafeRTOS thương mại để đạt an toàn). |

---

### 1.7 🛡️ Bảng Ma Trận 4 Lớp Khả Năng Mở Rộng AUTOSAR OS (Scalability Classes SC1 — SC4) & Cơ Chế Timing Protection

Trong kiến trúc AUTOSAR Classic, hệ điều hành **AUTOSAR OS** không phải là một khối phần mềm nguyên khối cố định mà được phân chia thành **4 Lớp Khả Năng Mở Rộng (Scalability Classes: SC1, SC2, SC3, SC4)**. Thiết kế này kế thừa nền tảng OSEK/VDX OS đồng thời bổ sung các cơ chế bảo vệ phần cứng tiên tiến để đáp ứng tiêu chuẩn An toàn chức năng **ISO 26262 ASIL-D**.

#### 1. Bảng Ma Trận Ánh Xạ: Từ Lớp Tuân Thủ OSEK Đến Scalability Classes AUTOSAR OS

| Scalability Class | Nền Tảng OSEK (BCC / ECC) | Bổ Sung Schedule Table & Đồng Bộ | Cơ Chế Timing Protection (Bảo Vệ Thời Gian) | Cơ Chế Memory Protection (Bảo Vệ Bộ Nhớ MPU) | Ứng Dụng Thực Tế & Cấp ASIL Khuyến Nghị |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **SC1** *(Standard OSEK)* | Hỗ trợ đầy đủ BCC1/BCC2 & ECC1/ECC2, Counter, Alarm, Event, Resource (IPCP). | ❌ Không | ❌ Không | ❌ Không | ECU thân xe đơn giản, đèn, gạt mưa, rèm cửa (**ASIL-QM / ASIL-A**).<br>*Nhân kernel `askar` / `trampoline` trong dự án `as` cấu hình mặc định tương ứng với SC1.* |
| **SC2** *(Timing Protected)* | Đầy đủ tính năng SC1. | ✅ **Schedule Tables** (hỗ trợ đồng bộ hóa với mạng ngoài FlexRay/CAN/Time-Triggered). | ✅ **Có đầy đủ Timing Protection** (Giám sát ngân sách thực thi & bão ngắt). | ❌ Không | ECU điều khiển động cơ bước, đo góc quay encoder cần độ chính xác micro-giây nhưng không có phần cứng MPU (**ASIL-B**). |
| **SC3** *(Memory Protected)* | Đầy đủ tính năng SC1. | ❌ Không | ❌ Không | ✅ **Có đầy đủ Memory Protection** (Dùng khối MPU phần cứng phân vùng OS-Applications). | ECU tích hợp đa chức năng trên vi điều khiển đơn nhân có MPU, chạy lẫn lộn giữa module ASIL-D và mã thư viện QM không an toàn (**ASIL-C / ASIL-D**). |
| **SC4** *(Full Safety ASIL-D)* | Đầy đủ tính năng SC1. | ✅ **Schedule Tables & Global Synchronization**. | ✅ **Đầy đủ Timing Protection**. | ✅ **Đầy đủ Memory Protection (MPU)**. | Chuẩn mực cao nhất của xe hơi: Quản lý Pin BMS cao áp, Biến tần Inverter động cơ kéo, Điều khiển ổn định thân xe ESP/ESC, Trợ lực lái điện EPS, Radar ADAS (**ASIL-D**). |

> 📌 **Đối chiếu Lớp Tuân Thủ OSEK OS (Conformance Classes):**
> - **BCC1 (Basic Conformance Class 1):** Chỉ có Basic Task, tối đa 1 kích hoạt đồng thời cho mỗi Task, không có 2 Task cùng chung một mức ưu tiên.
> - **BCC2:** Như BCC1 nhưng cho phép nhiều Task có cùng mức ưu tiên và hỗ trợ kích hoạt nhiều lần (Multiple Activations per Task).
> - **ECC1 (Extended Conformance Class 1):** Bổ sung Extended Task với cơ chế Event (`WaitEvent`, `SetEvent`), mỗi mức ưu tiên 1 Task.
> - **ECC2:** Đầy đủ Extended Task, Event, cho phép nhiều Task cùng ưu tiên và hỗ trợ kích hoạt nhiều lần cho Basic Task.

---

#### 2. Cơ Chế Bảo Vệ Thời Gian Thực (Timing Protection Deep-Dive)

> 💡 **Vấn nạn chí mạng trong hệ thống ô tô:**  
> Nếu một hàm tính toán mức pin hoặc giải mã bản tin CAN bị kẹt vòng lặp vô hạn `while(1)`, hoặc một ngắt phần cứng bị chập chân dao động liên tục hàng triệu lần mỗi giây (**Interrupt Storm / Babbling Idiot**), CPU sẽ bị tê liệt hoàn toàn, dẫn đến xe mất lái hoặc không thể ngắt rơ-le pin cao áp.  
> **Timing Protection trong SC2 và SC4 sinh ra để tiêu diệt tận gốc hiểm họa này!**

AUTOSAR OS triển khai Timing Protection dựa trên một **bộ định thời phần cứng chuyên dụng (Hardware Budget Timer)** độc lập với bộ đếm tick của OS, kiểm soát 4 khía cạnh thời gian nghiêm ngặt:

```
┌─────────────────────────────────────────────────────────────────────────────────────────────────┐
│                    4 TRỤ CỘT BẢO VỆ CỦA AUTOSAR OS TIMING PROTECTION (SC2 / SC4)                │
├─────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                 │
│  [1. EXECUTION BUDGET]          [2. RESOURCE LOCK TIME]       [3. INTERRUPT LOCK TIME]          │
│  Giới hạn tổng thời gian        Giới hạn thời gian tối đa     Giới hạn thời gian tối đa         │
│  CPU tối đa mà một Task/ISR     Task/ISR được phép chiếm      đoạn code được phép gọi hàm       │
│  được phép chạy trong 1 chu kỳ  giữ một OsResource (IPCP).    DisableAllInterrupts() hoặc       │
│  (OsTaskExecutionBudget).       (OsResourceLockingTime).      SuspendAllInterrupts().           │
│                                                                                                 │
│  [4. INTER-ARRIVAL TIME PROTECTION (CHỐNG BÃO NGẮT / BABBLING IDIOT)]                           │
│  Bắt buộc khoảng cách thời gian tối thiểu giữa 2 lần kích hoạt liên tiếp của một Task            │
│  (OsTaskTimeFrame) hoặc giữa 2 lần xảy ra ngắt ISR Cat 2 (OsIsrTimeFrame).                     │
│  Nếu ngắt nổ dồn dập vượt quá ngưỡng cho phép -> OS chặn đứng và xử lý vi phạm!                │
└─────────────────────────────────────────────────────────────────────────────────────────────────┘
```

##### 4 Trụ Cột Giám Sát Cụ Thể:
1. **Execution Time Protection (Bảo vệ thời gian chạy):**
   - Mỗi Task hoặc ISR Cat 2 được cấu hình thông số `OsTaskExecutionBudget` (ví dụ: $2.5\text{ ms}$).
   - Khi Task chiếm CPU, OS nạp giá trị này vào Timer đếm lùi phần cứng. Nếu bộ đếm về 0 trước khi Task gọi `TerminateTask()` hay `WaitEvent()`, Timer ngắt lập tức và OS bắt quả tang vi phạm `OS_STATUS_TIMEOUT`.
2. **Resource Locking Time Protection (Bảo vệ thời gian giữ tài nguyên):**
   - Khi Task gọi `GetResource(Res_Lock)`, OS kích hoạt bộ đếm `OsResourceLockingTime`.
   - Nếu Task giữ Resource quá lâu mà quên gọi `ReleaseResource()`, hệ thống phát hiện vi phạm ngay lập tức, ngăn chặn hoàn toàn nguy cơ biến tướng làm chậm các Task ưu tiên thấp hơn.
3. **Interrupt Locking Time Protection (Bảo vệ thời gian khóa ngắt toàn cục):**
   - Lập trình viên gọi `DisableAllInterrupts()` để bảo vệ đoạn mã tới hạn. OS giám sát không cho phép đoạn mã này kéo dài quá thông số `OsTaskAllInterruptLockingTime` (ví dụ: tối đa $50\ \mu\text{s}$).
4. **Inter-Arrival Time Protection (Bảo vệ khoảng cách kích hoạt — Chống bão ngắt):**
   - Cấu hình thông số `OsTaskTimeFrame` hoặc `OsIsrTimeFrame`.
   - Nếu cảm biến Hall bánh xe hoặc ngoại vi CAN bị chập kích ngắt liên tục với tần số quá cao, OS so sánh thời điểm ngắt hiện tại với lần kích hoạt trước. Nếu khoảng cách nhỏ hơn `TimeFrame`, ngắt bị phong tỏa ngay lập tức, bảo vệ hệ thống khỏi hiện tượng nghẽn CPU (*CPU Starvation*).

##### Cơ Chế Can Thiệp Khẩn Cấp Qua `ProtectionHook()`:
Khi bất kỳ một trong 4 quy tắc trên bị vi phạm, Kernel AUTOSAR OS ngay lập tức chặn đứng luồng thực thi bình thường và triệu hồi hàm callback an toàn cấp hệ thống:

```c
/* Chữ ký hàm Hook an toàn chuẩn AUTOSAR OS SWS */
ProtectionReturnType ProtectionHook(StatusType Fatalerror);
```

Hàm `ProtectionHook()` trả về một trong 4 chỉ thị hành động chuẩn hóa để Kernel thi hành:
- **`PRO_IGNORE`:** Bỏ qua vi phạm (chỉ dùng trong giai đoạn đo kiểm phát triển / ghi log chẩn đoán DEM).
- **`PRO_TERMINATETASKISR`:** Buộc kết thúc ngay lập tức Task hoặc ISR đang chạy vi phạm (`Force Terminate`), giải phóng các Resource nó đang chiếm giữ để cứu sống các Task khác.
- **`PRO_TERMINATEAPPL`:** Khai tử toàn bộ phân vùng phần mềm (**OS-Application**) chứa Task vi phạm và đưa phân vùng đó vào chế độ khởi động lại (*Application Restart*).
- **`PRO_SHUTDOWN`:** Kịch bản phòng thủ cao nhất: Ra lệnh gọi `ShutdownOS()` đưa toàn bộ ECU về trạng thái dừng an toàn (**Safe State**) theo chuẩn ISO 26262 ASIL-D.

---

## 2. Phân Tích Task Autostart SchM_Startup & Chuỗi Function-Call-Function Khởi Tạo Task Khi Boot ECU

> ❓ **Câu hỏi:** *Task bình thường với Task Autostart `SchM_Startup` có gì khác nhau? Các Task này được khởi tạo và kích hoạt bằng code như thế nào khi ECU khởi động?*

---

### 2.1 📊 So Sánh 4 Loại Task Thực Tế Trong Dự Án `as`:

Trong file cấu hình sinh ra [`as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c), có 4 loại Task với vai trò và cơ chế kích hoạt hoàn toàn khác nhau:

| Tên Task Trong `Os_Cfg.c` | Loại Task | Thuộc Tính Autostart (`appModeMask`) | Độ Ưu Tiên (`initPriority`) | Cơ Chế Kích Hoạt (Trigger Mechanism) |
| :--- | :---: | :---: | :---: | :--- |
| **`SchM_Startup`** | **Basic Task** | ✅ `OSDEFAULTAPPMODE` | **Priority = 7** | **Tự động chạy ngay khi gọi `StartOS()`** để khởi tạo BSW Phase 2 rồi `TerminateTask`. |
| **`TaskIdle`** | **Basic Task** | ✅ `OSDEFAULTAPPMODE` | **Priority = 0 (Thấp nhất)** | **Tự động chạy khi hệ thống rảnh rỗi** (không có Task nào khác cần CPU). |
| **`SchM_BswService`** | **Basic Task** | ❌ `0 (Không Autostart)` | **Priority = 8** | **Kích hoạt định kỳ chu kỳ 10ms bởi `Alarm_BswService`**. |
| **`TaskNmInd`** | **Extended Task** | ✅ `OSDEFAULTAPPMODE` | **Priority = 7** | **Autostart vào chạy trước rồi rơi vào trạng thái `WAITING`** chờ Event từ ngắt CAN. |

---

### 2.2 🌳 Chuỗi Gọi Hàm Function-Call-Function Khởi Tạo Và Thực Thi Task Khi Boot ECU:

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: KHỞI TẠO & CHẠY TASK ĐẦU TIÊN KHI BOOT ECU (StartOS -> SchM_Startup)       │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / CONTEXT               │ FLOW TỔNG QUAN & CHUYỂN ĐỔI NGỮ CẢNH CPU                          │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ Pre-OS (Boot / main Stack)   │ StartOS(OSDEFAULTAPPMODE) (kernel.c:L183)                         │
│   [Bước 1-2 — Kernel Init]   │   ├─► Irq_Disable() -> Os_PortInit()                              │
│                              │   └─► Os_TaskInit() quét TaskConstArray[] lọc Task Autostart      │
│                              │                                                                   │
│ Pre-OS (Dựng Stack & Queue)  │ ActivateTask(TASK_ID_SchM_Startup) -> InitContext()               │
│   [Bước 3-5 — First Dispatch]│   ├─► Gán state = READY; priority = 7; nạp Stack + Sched_AddReady │
│                              │   └─► Sched_GetReady() -> Os_PortStartFirstDispatch() chuyển SP   │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TASK(SchM_Startup) [Prio 7]  │ EcuM_StartupTwo() -> SetRelAlarm(Alarm_BswService, 10, 10)        │
│   [Bước 6 — Post-OS Init]    │   └─► Com_IpduGroupStart() -> OsTerminateTask() (về SUSPENDED) ✔  │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi thực thi thực tế 100% trong mã nguồn C từ khi gọi `StartOS()` đến khi CPU nhảy vào thực thi `TASK(SchM_Startup)`:

```
─── [CONTEXT: Pre-OS (main -> EcuM_Init -> StartOS) | Khóa ngắt & dựng ReadyQueue trên RAM] ────
[Điểm Vào Bootloader / main.c]
   │
   ▼
1. StartOS(OSDEFAULTAPPMODE)  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c: L183)
   │  ├── Irq_Disable()
   │  ├── Os_PortInit()
   │  │
   │  ▼
2. Os_TaskInit(OSDEFAULTAPPMODE)  (as/com/as.infrastructure/system/kernel/askar/kernel/task.c: L606-L628)
   │  │  [Vòng lặp quét mảng TaskConstArray từ id = 0 đến TASK_NUM - 1 (stm32f107vc/ascore: TASK_NUM = 18)]
   │  │  ├── id = 0  (TaskApp):         appModeMask = 0                     ──► Bỏ qua (SUSPENDED)
   │  │  ├── id = 12 (TaskCanIf):       appModeMask = 0                     ──► Bỏ qua (SUSPENDED)
   │  │  ├── id = 13 (TaskNmInd):       appModeMask = (0 | (OSDEFAULTAPPMODE)) ──► ActivateTask(TASK_ID_TaskNmInd)
   │  │  ├── id = 14 (TaskIdle):        appModeMask = (0 | (OSDEFAULTAPPMODE)) ──► ActivateTask(TASK_ID_TaskIdle)
   │  │  ├── id = 16 (SchM_Startup):    appModeMask = (0 | (OSDEFAULTAPPMODE)) ──► ActivateTask(TASK_ID_SchM_Startup)
   │  │  ├── id = 17 (SchM_BswService): appModeMask = 0                     ──► Bỏ qua (SUSPENDED)
   │  │  └── (Ngoài ra còn các Task autostart khác trong Os_Cfg.c: Task_QueueTester id=2, Task_CanRxHandler id=3, Task_Low id=4, TaskShell id=15)
   │  │
   │  ▼
3. ActivateTask(TASK_ID_SchM_Startup)  (task.c: L143-L167)
   │  ├── InitContext(&TaskVarArray[TASK_ID_SchM_Startup]) (task.c: L33)
   │  │     ├── pTaskVar->state = READY;
   │  │     ├── pTaskVar->priority = pTaskVar->pConst->initPriority; (= 7 cho SchM_Startup)
   │  │     └── Os_PortInitContext(pTaskVar)  (Nạp con trỏ hàm TaskMainSchM_Startup vào Stack)
   │  └── Sched_AddReady(TASK_ID_SchM_Startup) (sched-bubble.c: L138-L149) (Đưa vào hàng đợi Ready)
   │
   ▼
4. Sched_GetReady()  (kernel.c: L206 -> sched-bubble.c: L176-L192)
   │  └── Lấy phần tử đỉnh heap ReadyQueue.heap[0] gán cho ReadyVar (chưa gán RunningVar; trên stm32f107vc/ascore, Task_CanRxHandler prio=10 chạy trước khi nhường cho SchM_Startup prio=7)
   │
   ▼
5. Os_PortStartFirstDispatch()  (kernel.c: L182, L207 -> portable/cortex-m/portable.c: L110-L116 & portableS.S: L73-L95)
   │  └── Os_PortStartDispatch() đặt `RunningVar` bằng `NULL` -> kích PendSV (`SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;` tại L104) -> `knl_dispatch_entry` (`portableS.S: L99-L104`) thấy `RunningVar` bằng `0` -> nhảy `knl_start_dispatch` (`L80-L81` gán `RunningVar` bằng `ReadyVar`) -> `knl_activate` (`L56-L61`) nạp thanh ghi nhảy vào Task!
   │
   ▼
─── [CONTEXT: TASK(SchM_Startup) (Priority 7 — Task đầu tiên) | Dựng BSW & bật Alarm 10ms] ───
6. TASK(SchM_Startup)  (as/com/as.infrastructure/system/SchM/SchM.c: L410-L485)
   │  ├── EcuM_StartupTwo()  ──► Khởi tạo BSW Phase 2: PduR_Init(), Can_Init(), Com_Init(), Rte_Start()
   │  ├── SetRelAlarm(ALARM_ID_Alarm_BswService, 10, SCHM_MAIN_ALARM_CYCLE);  (SchM.c: L433)
   │  ├── Com_IpduGroupStart(COM_DEFAULT_IPDU_GROUP,True);  (SchM.c: L441)
   │  └── OsTerminateTask(SchM_Startup);  (SchM.c: L485) ──► Hoàn tất nhiệm vụ, chuyển về SUSPENDED nhường CPU cho Task khác!
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Khởi Tạo & Chạy Task Đầu Tiên (`StartOS` $\rightarrow$ `SchM_Startup`)

> **🎯 Một câu chốt bản chất:** Vì AUTOSAR cấm tạo Task động và CPU lúc mới bật nguồn chưa có khung thanh ghi của Task, OS phải **khóa ngắt để dựng sẵn toàn bộ Stack + `ReadyQueue` trên RAM** rồi mới bẻ con trỏ `SP` nhảy vào `SchM_Startup` chạy một chiều.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Kiến trúc Static (chủ đạo):** Cấu hình Task nằm cố định trên Flash (`.rodata`), cấm cấp phát động khi chạy $\Rightarrow$ phải quét sẵn bảng tĩnh lúc `StartOS()` để kích hoạt các Task `Autostart`.<br>• **Phần cứng CPU:** Lúc mới reset, CPU dùng Boot Stack và chưa có khung thanh ghi của Task $\Rightarrow$ phải khóa ngắt, dựng sẵn khung thanh ghi giả + `ReadyQueue` trên RAM rồi mới chuyển `SP` chạy `SchM_Startup`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 (`StartOS` $\rightarrow$ `Os_TaskInit`):** Khóa ngắt (`Irq_Disable`), quét Flash lọc các Task `Autostart` (`TaskNmInd`, `TaskIdle`, `SchM_Startup`).<br>• **Chặng 2 (`ActivateTask` $\rightarrow$ `InitContext`):** Dựng khung thanh ghi giả trên Stack RAM của từng Task và xếp vào `ReadyQueue`.<br>• **Chặng 3 (`Sched_GetReady` $\rightarrow$ `SchM_Startup`):** Bẻ `SP` sang Task ưu tiên cao nhất (`Priority 7`) chạy một chiều để dựng BSW, bật Alarm 10ms rồi tự rút lui (`OsTerminateTask`). |
| **3. Lợi ích đạt được** | • **Khởi động tiền định 100%:** Không bị ngắt ngoài hay Task ưu tiên thấp chen ngang khi `ReadyQueue` chưa xong.<br>• **Tách sạch Boot vs Runtime:** Chuyển sang Stack riêng từng Task ngay từ đầu để chạy đa nhiệm ổn định. |

---

### 2.3 🔬 Case Study Thực Chiến: Vòng Đời & Chuỗi Gọi Hàm Của `TaskIdle` (Mã Nguồn Gốc 100%)

> ❓ **Câu hỏi kỹ nghệ:** *Khi `SchM_Startup` hoàn thành nhiệm vụ và gọi `TerminateTask()`, hệ điều hành sẽ chuyển sang chạy cái gì? `TaskIdle` được cấu hình, khởi tạo, nhận CPU và bị ngắt quyền (preempt) như thế nào theo mã nguồn C gốc?*

---

#### 1. Khai Báo Cấu Hình Gốc (Single Source of Truth):
Trong file cấu hình kiến trúc [`as/com/as.application/common/infrastructure.xml: L59`](../../as/com/as.application/common/infrastructure.xml#L59) (hoặc `autosar.arxml`), `TaskIdle` được định nghĩa là một **Basic Task** có cờ `Autostart="True"`, độ ưu tiên thấp nhất hệ thống (`Priority="0"`) và chiếm 1 quyền kích hoạt:
```xml
<!-- as/com/as.application/common/infrastructure.xml -->
<Task Name="TaskIdle" Priority="0" Activation="1" Autostart="True" StackSize="512" Schedule="FULL" />
```

---

#### 2. Dữ Liệu Cấu Hình Sinh Tự Động Trong `Os_Cfg.h` & `Os_Cfg.c`:
Bộ sinh mã `GenOS.py` tự động xuất thông số cấu hình tĩnh của `TaskIdle` ra thư mục build:
* **Định danh ID (`Os_Cfg.h: L54`):**
  ```c
  #define TASK_ID_TaskIdle    3   /* priority = 0 (Thấp nhất trong 6 Tasks) */
  ```
* **Bản ghi cấu hình tĩnh trong `TaskConstArray` ([`Os_Cfg.c: L187-L203`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L187-L203)):**
  ```c
  /* as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c */
  const TaskConstType TaskConstArray[TASK_NUM] = {
      /* ... [0]: TaskApp, [1]: TaskCanIf, [2]: TaskNmInd ... */
      [TASK_ID_TaskIdle] = {
          /*.pStack =*/         TaskIdle_Stack,
          /*.stackSize =*/      sizeof(TaskIdle_Stack),
          /*.entry =*/          TaskMainTaskIdle,
          #ifdef EXTENDED_TASK
          /*.pEventVar =*/      NULL,                     /* Basic Task -> Không có Event */
          #endif
          /*.appModeMask =*/    (0 | (OSDEFAULTAPPMODE)), /* Cờ Autostart khi khởi động */
          /*.name =*/           "TaskIdle",
          /*.initPriority =*/   OS_PTHREAD_PRIORITY + 0,  /* Độ ưu tiên khởi tạo = 0 */
          /*.runPriority =*/    OS_PTHREAD_PRIORITY + 0,
          #ifdef MULTIPLY_TASK_ACTIVATION
          /*.maxActivation =*/  1,
          #endif
      },
      /* ... [4]: SchM_Startup, [5]: SchM_BswService ... */
  };
  ```

---

#### 3. Chuỗi Gọi Hàm Function-Call-Function Của `TaskIdle` Từ Boot Đến Thực Thi:

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: VÒNG ĐỜI TASKIDLE (KHỞI TẠO TẠI BOOT -> NHƯỜNG CPU -> VÒNG LẶP NỀN)        │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / CONTEXT               │ FLOW TỔNG QUAN & CHUYỂN ĐỔI TRẠNG THÁI                            │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ Pre-OS (StartOS -> TaskInit) │ StartOS(OSDEFAULTAPPMODE) -> Os_TaskInit() (id = 14: TaskIdle)    │
│   [Giai đoạn 1 — Boot Init]  │   ├─► ActivateTask(TASK_ID_TaskIdle) -> InitContext() (Prio = 0)  │
│                              │   └─► Sched_AddReady() xếp chờ (SchM_Startup/TaskNmInd cao hơn)   │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TASK(SchM_Startup) / App     │ TerminateTask() (task.c:L276 -> SUSPENDED) / WaitEvent() (WAITING)│
│   [Giai đoạn 2a — Nhường CPU]│   └─► Sched_GetReady() lấy TaskIdle -> ReadyVar -> Os_PortStart   │
│                              │       Dispatch() kích PendSV nạp Stack của TaskIdle               │
│                              │                                                                   │
│ TASK(TaskIdle) [Priority 0]  │ for(;;) chạy nền: Irq_Enable() -> KSM_EXECUTE() -> Schedule()     │
│   [Giai đoạn 2b — Vòng nền]  │   └─► TaskIdleHook() (WFI / đá Watchdog), nhường CPU khi có Task ✔│
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

```
─── [CONTEXT: Pre-OS (StartOS -> Os_TaskInit) | Nạp TaskIdle (Priority 0) vào ReadyQueue] ────────
[GIAI ĐOẠN 1: KHỞI TẠO TẠI BOOT ECU]
1. StartOS(OSDEFAULTAPPMODE)  (kernel.c: L183)
   │
   ▼
2. Os_TaskInit(OSDEFAULTAPPMODE)  (task.c: L606-L628)
   │  └── Quét tới id = 14 (TaskIdle trên stm32f107vc/ascore): Có cờ appModeMask = (0 | (OSDEFAULTAPPMODE))
   │      ──► Gọi ActivateTask(TASK_ID_TaskIdle) (task.c: L143)
   │
   ▼
3. ActivateTask(TASK_ID_TaskIdle)  (task.c: L143-L167)
   ├── InitContext(&TaskVarArray[TASK_ID_TaskIdle]) (task.c: L33)
   │     ├── pTaskVar->state = READY;
   │     ├── pTaskVar->priority = 0;
   │     └── Os_PortInitContext(pTaskVar)  (Nạp con trỏ hàm TaskMainTaskIdle vào Stack)
   └── Sched_AddReady(TASK_ID_TaskIdle) (sched-bubble.c: L138-L149)
         └── Đưa TaskIdle vào hàng đợi ReadyQueue.heap[] với Priority = 0.
             (Lúc này các Task ưu tiên cao hơn như SchM_Startup và TaskNmInd có Priority = 7 nên chiếm CPU chạy trước,
              TaskIdle tạm thời nằm chờ ở trạng thái READY).

─── [CONTEXT: TASK(SchM_Startup) TerminateTask() -> Sched_GetReady() -> TASK(TaskIdle) Priority 0] ─
[GIAI ĐOẠN 2: CHUYỂN GIAO QUYỀN VÀ THỰC THI TASKIDLE]
4. TASK(SchM_Startup) hoàn thành Phase 2 -> Gọi OsTerminateTask(SchM_Startup) -> TerminateTask() (task.c: L246-L288)
   │  ├── Chuyển SchM_Startup sang trạng thái SUSPENDED (task.c: L276).
   │  └── TaskNmInd (Priority 7) gọi WaitEvent() -> Chuyển sang trạng thái WAITING.
   │  └── Gọi hàm lập lịch Sched_GetReady() (task.c: L279).
   │
   ▼
5. Sched_GetReady()  (sched-bubble.c: L176-L192)
   │  └── Đọc đỉnh heap ReadyQueue.heap[0]: Không còn Task nào ưu tiên cao hơn
   │      ──► Task duy nhất ở trạng thái READY là TaskIdle (Priority = 0)!
   │      ──► Gán ReadyVar = &TaskVarArray[TASK_ID_TaskIdle]
   │
   ▼
6. Os_PortStartDispatch()  (task.c: L281 -> portable/cortex-m/portable.c: L110-L116 & portableS.S: L73-L104)
   │  └── Đặt RunningVar = NULL -> kích PendSV (`SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;` tại L104) -> `knl_dispatch_entry` -> `knl_start_dispatch` gán `RunningVar = ReadyVar` và nhảy vào TASK(TaskIdle)!
   │
   ▼
7. TASK(TaskIdle)  (as/com/as.infrastructure/system/kernel/Os.c: L100-L124)
   ├── ASLOG(STDOUT, ("TaskIdle is running\n"))  ──► Xuất chuỗi log: "STDOUT :TaskIdle is running"
   └── for(;;)  [VÒNG LẶP NỀN VÔ TẬN]
         ├── Irq_Enable();        ──► Luôn mở ngắt để sẵn sàng nhận ngắt CAN / Timer ngoại vi
         ├── KSM_EXECUTE();       ──► Thực thi các máy trạng thái phi thời gian thực (KSM)
         ├── (void)Schedule();    ──► Điểm nhường CPU tự nguyện nếu có Task khác vừa được kích hoạt
         └── TaskIdleHook();      ──► Điểm móc nối hook MCU (ngủ tiết kiệm điện WFI / xóa Watchdog)
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Vòng Đời `TaskIdle`

> **🎯 Một câu chốt bản chất:** Vì CPU không thể dừng trỏ lệnh vào khoảng trống khi mọi Task nghiệp vụ đều đang nghỉ, OS dùng **`TaskIdle` (`Priority = 0`) làm "tấm lưới đáy" chạy vòng `for(;;)`** và sẵn sàng nhường CPU ngay lập tức khi có Task mới thức dậy.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Phần cứng CPU (chủ đạo):** Thanh ghi `PC` luôn phải trỏ vào lệnh hợp lệ kể cả khi mọi Task khác đã `SUSPENDED` hoặc `WAITING` $\Rightarrow$ buộc phải có một Task đáy (`Priority = 0`) chạy vòng `for(;;)` để CPU không bao giờ rơi vào khoảng trống.<br>• **Tách tầng lập lịch:** Tách trạng thái rỗi thành một Basic Task chuẩn (`TaskIdle_Stack[512]`) thay vì giấu `while(1)` trong kernel $\Rightarrow$ luôn mở ngắt, gọi `Schedule()` nhường CPU tức thì và chừa chỗ cho `TaskIdleHook()`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 (Boot `Os_TaskInit` $\rightarrow$ `ActivateTask`):** Kích hoạt `TaskIdle` ngay từ đầu nhưng xếp ở `Priority = 0` thấp nhất để nhường mọi Task khác.<br>• **Chặng 2 (Runtime `Sched_GetReady` $\rightarrow$ `TASK(TaskIdle)`):** Khi không còn Task nào cao hơn, `TaskIdle` chạy vòng `for(;;)` luôn mở ngắt (`Irq_Enable()`), gọi `Schedule()` để nhường CPU và gọi `TaskIdleHook()` (ngủ `WFI` / đá Watchdog). |
| **3. Lợi ích đạt được** | • **Scheduler không bao giờ rỗng hàng đợi:** Tránh treo CPU hoặc khóa nhầm ngắt CAN/SysTick.<br>• **Tiết kiệm điện & Phản hồi tức thì:** Đưa MCU vào chế độ ngủ nhẹ lúc rỗi nhưng vẫn bị preempt ngay khi có ngắt/Alarm mới. |

---

#### 4. Mã Nguồn Thực Thi Gốc `TASK(TaskIdle)` Trong [`Os.c: L96-L124`](../../as/com/as.infrastructure/system/kernel/Os.c#L96-L124):

```c
/* as/com/as.infrastructure/system/kernel/Os.c */

#ifndef __POSIX_OSAL__
#if !defined(__HIWARE__)
/* Hook mặc định kiểu weak, cho phép MCAL override để đưa CPU vào chế độ Sleep */
void __weak TaskIdleHook(void)
{
}
#endif

TASK(TaskIdle)
{
#if !defined(USE_TINYOS) && !defined(USE_CONTIKI)
    /* 1. In thông báo hệ thống đã vào chế độ hoạt động bình thường */
    ASLOG(STDOUT, ("TaskIdle is running\n"));
    for(;;)
    {
#endif
        /* 2. Đảm bảo cờ ngắt toàn cục luôn được mở để không treo vi điều khiển */
        Irq_Enable(); /* for robustness */

        /* 3. Thực thi bộ máy trạng thái nền của hệ thống */
        KSM_EXECUTE();

#if defined(__FREEOSEK__) || defined(__UCOSII_OS__) || defined(__RTTHREAD_OS__) || defined(__ASKAR_OS__)
        /* 4. Điểm kiểm tra lập lịch: Nếu có Task ưu tiên cao hơn sẵn sàng, lập tức nhường CPU */
        (void)Schedule();
#endif

        /* 5. Gọi Hook tiết kiệm điện (Ví dụ thực thi lệnh ARM Assembly __WFI() hoặc hook EcuM_SleepActivity) */
        TaskIdleHook();

#if !defined(USE_TINYOS) && !defined(USE_CONTIKI)
    }
#endif
}
#endif /* __POSIX_OSAL__ */
```

---

#### 5. Cơ Chế Bị Cướp Quyền (Preemption) & Khôi Phục Ngữ Cảnh:
* **Khi có ngắt phần cứng (Ví dụ: SysTick Timer 1ms hết hạn):**
  1. Ngắt gọi chuỗi `knl_system_tick_handler()` $\rightarrow$ `SignalCounter(SysTimer)`.
  2. `Alarm_BswService` đạt chu kỳ 10ms $\rightarrow$ Kích hoạt `ActivateTask(SchM_BswService)` (**Priority = 8**).
  3. Nhân OS phát hiện ưu tiên của `SchM_BswService` (bằng `8`) lớn hơn ưu tiên của `TaskIdle` (bằng `0`) $\rightarrow$ Thực hiện **Ngắt quyền (Preemption)**: Đẩy toàn bộ thanh ghi CPU của `TaskIdle` vào `TaskIdle_Stack`, chuyển CPU sang chạy `TASK(SchM_BswService)`.
* **Khi `SchM_BswService` kết thúc (`TerminateTask`):**
  * Nhân OS gọi `Sched_GetReady()`, lấy lại `TaskIdle` từ hàng đợi Ready, khôi phục thanh ghi CPU từ `TaskIdle_Stack` và tiếp tục vòng lặp `for(;;)` của `TaskIdle` ngay tại vị trí bị ngắt trước đó!

---

## 3. Bản Chất 4 Cấp Độ Tuân Thủ (Conformance Classes: BCC1, BCC2, ECC1, ECC2) Qua Mã Nguồn C

### 3.1 ❓ Bản Chất Kỹ Nghệ: Thứ Gì Tuân Thủ Và Tại Sao Phải Phân Chia?
* **Thứ gì tuân thủ?**
  1. **Nhân hệ điều hành RTOS (`askar`, `trampoline`):** Mã nguồn C của Kernel phải cài đặt chính xác các thuật toán lập lịch, cấu trúc dữ liệu theo đúng đặc tả chuẩn ISO 17356-3.
  2. **File Cấu hình sinh ra (`Os_Cfg.h`, `Os_Cfg.c`):** Toolchain đọc file ARXML và sinh ra các cờ tiền xử lý (`#define`) phù hợp với cấp độ được chọn.
* **Tại sao phân chia 4 cấp độ?** Nhằm tối ưu hóa triệt để phần cứng (**Hardware Scalability**):
  * Một chip vi điều khiển nhỏ 8-bit/16-bit chỉ có **1 KB RAM** (cảm biến lốp TPMS, công tắc cửa) $\rightarrow$ Dùng **BCC1** để toàn bộ OS chỉ chiếm $<500	ext{ Bytes RAM}$.
  * Một ECU 32-bit cao cấp (BMS, VCU, ADAS) có **512 KB - vài MB RAM** $\rightarrow$ Dùng **ECC2** để tận dụng tối đa cơ chế đa nhiệm Event-Driven và hàng đợi Task FIFO.

---

### 3.2 📊 Bảng So Sánh Toàn Diện Về Định Nghĩa & Đặc Tính Chức Năng (BCC1 vs BCC2 vs ECC1 vs ECC2):

Bảng dưới đây chuẩn hóa các tiêu chí định nghĩa, giới hạn chức năng và hành vi của 4 cấp độ tuân thủ theo đúng đặc tả chuẩn **ISO 17356-3 (OSEK/VDX OS 2.2.3)** và **AUTOSAR OS Specification Release 4.x**:

| Tiêu Chí So Sánh (Specification Criteria) | 🟢 BCC1 *(Basic Class 1)* | 🟡 BCC2 *(Basic Class 2)* | 🟠 ECC1 *(Extended Class 1)* | 🔴 ECC2 *(Extended Class 2)* |
| :--- | :--- | :--- | :--- | :--- |
| **1. Định nghĩa chuẩn (Full Specification Name)** | **Basic Conformance Class 1** | **Basic Conformance Class 2** | **Extended Conformance Class 1** | **Extended Conformance Class 2** |
| **2. Loại Task được phép hỗ trợ (Supported Tasks)** | **Chỉ Basic Tasks** | **Chỉ Basic Tasks** | **Cả Basic Tasks & Extended Tasks** | **Cả Basic Tasks & Extended Tasks** |
| **3. Số Task trên mỗi mức ưu tiên (Tasks per Priority)** | **Chỉ 1 Task duy nhất** ($O(1)$) | **Nhiều Task** có thể chung mức ưu tiên | **Chỉ 1 Task duy nhất** ($O(1)$) | **Nhiều Task** có thể chung mức ưu tiên |
| **4. Cơ chế giải quyết trùng ưu tiên** | Không có (Mỗi mức Priority là duy nhất) | **Hàng đợi FIFO** (Task nào kích hoạt trước chạy trước) | Không có (Mỗi mức Priority là duy nhất) | **Hàng đợi FIFO** (Task nào kích hoạt trước chạy trước) |
| **5. Số lần kích hoạt gối đầu (Multiple Activations per Task)** | **Chỉ 1 lần** (Gọi `ActivateTask` khi Task đang bận sẽ trả về lỗi `E_OS_LIMIT`) | **Nhiều lần ($> 1$)** (Xếp hàng đợi theo tham số `maxActivation`) | **Chỉ 1 lần** (Cho cả Basic và Extended Tasks) | **Nhiều lần ($> 1$)** cho Basic Tasks (Extended Tasks luôn bằng 1) |
| **6. Cơ chế Sự kiện (Event Mechanism & Synchronization)** | ❌ **Không hỗ trợ** (Cấm tuyệt đối gọi `WaitEvent()`) | ❌ **Không hỗ trợ** (Cấm tuyệt đối gọi `WaitEvent()`) | ✅ **Hỗ trợ đầy đủ** (`SetEvent`, `WaitEvent`, `ClearEvent`) | ✅ **Hỗ trợ đầy đủ** (`SetEvent`, `WaitEvent`, `ClearEvent`) |
| **7. Không gian trạng thái của Task (State Machine)** | **3 trạng thái:**<br>`SUSPENDED` $\rightarrow$ `READY` $\rightarrow$ `RUNNING` | **3 trạng thái:**<br>`SUSPENDED` $\rightarrow$ `READY` $\rightarrow$ `RUNNING` | **4 trạng thái:**<br>`SUSPENDED` $\rightarrow$ `READY` $\rightarrow$ `RUNNING` $\leftrightarrow$ `WAITING` | **4 trạng thái:**<br>`SUSPENDED` $\rightarrow$ `READY` $\rightarrow$ `RUNNING` $\leftrightarrow$ `WAITING` |
| **8. Cơ chế Ngăn xếp (Stack Allocation Strategy)** | **Single Shared Stack**: Toàn bộ Task dùng chung **1 vùng Stack duy nhất** $= \max(\text{Stack}_{Task})$. Cực kỳ tiết kiệm RAM! | **Shared Stack**: Có thể dùng chung Stack cho các Task không tiếm quyền nhau. | **Dedicated Stack**: Extended Task **bắt buộc có Stack riêng**; Basic Task có thể chia sẻ Stack. | **Dedicated Stack**: Toàn bộ Extended Task **bắt buộc có Stack riêng độc lập**. |
| **9. Chi phí RAM / ROM tối thiểu của OS Kernel** | • **RAM:** Cực nhỏ ($< 500\text{ Bytes}$)<br>• **ROM:** Cực nhỏ ($< 4\text{ KB}$) | • **RAM:** Nhỏ ($1 - 4\text{ KB}$)<br>• **ROM:** Nhỏ ($4 - 8\text{ KB}$) | • **RAM:** Vừa ($4 - 16\text{ KB}$)<br>• **ROM:** Vừa ($8 - 16\text{ KB}$) | • **RAM:** Lớn ($> 16\text{ KB} - \text{vài MB}$)<br>• **ROM:** Lớn ($> 32\text{ KB}$) |
| **10. Khối lượng mã nguồn Kernel (Code Footprint)** | Loại bỏ 100% module `event.c`, Scheduler chỉ là bitmap đơn giản. | Loại bỏ `event.c`, nhưng bổ sung mảng quản lý hàng đợi kích hoạt và FIFO. | Bật đầy đủ module `event.c`, cấp phát con trỏ sự kiện cho từng Task. | Đầy đủ toàn bộ module: `event.c`, Binary Heap Scheduler, Multi-activation arrays. |
| **11. Phân khúc vi điều khiển & ECU thực tế trên xe hơi** | **MCU 8/16-bit (RAM < 2KB):**<br>• Cảm biến áp suất lốp TPMS<br>• Nút bấm cửa, công tắc gạt mưa LIN slave | **MCU 16/32-bit (RAM 4-16KB):**<br>• Hộp điều khiển cửa xe (DCM)<br>• Điều khiển đèn xe (Lighting)<br>• Motor nâng kính xe | **MCU 32-bit tầm trung (RAM 16-64KB):**<br>• Điều hòa nhiệt độ ô tô (HVAC)<br>• Bảng đồng hồ taplo cơ bản<br>• Hộp Body Control Module (BCM) | **MCU 32-bit cao cấp / Multi-core:**<br>• Quản lý Pin xe điện (BMS)<br>• Bộ điều khiển xe điện (VCU)<br>• Động cơ Inverter / Phanh ABS-ESP<br>*(Cấu hình thực tế của dự án `ascore`!)* |
| **12. Quan hệ bao hàm (Inclusion Hierarchy)** | Là nền tảng cơ bản nhất (**Base Subset**). | Mở rộng từ **BCC1** (thêm Multi-Prio & Multi-Act). | Mở rộng từ **BCC1** (thêm Extended Task & Events). | Là cấp độ tối thượng, chứa trọn vẹn mọi tính năng của cả 3 cấp trên (**Superset**). |

---

#### 🗺️ Sơ Đồ Trực Quan 1: Quan Hệ Bao Hàm & Tính Tương Thích Ngược (Inclusion Hierarchy):

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│             SƠ ĐỒ PHÂN CẤP BAO HÀM 4 CẤP ĐỘ TUÂN THỦ (INCLUSION HIERARCHY)                    │
├────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                │
│   ┌────────────────────────────────────────────────────────────────────────────────────────┐   │
│   │                        🔴 ECC2 (Extended Conformance Class 2)                          │   │
│   │   • Hỗ trợ trọn vẹn: Basic Tasks + Extended Tasks                                      │   │
│   │   • Nhiều Task chung Priority (FIFO) + Kích hoạt lặp (Multiple Activation > 1)         │   │
│   │                                                                                        │   │
│   │   ┌───────────────────────────────────┐    ┌───────────────────────────────────┐       │   │
│   │   │  🟡 BCC2 (Basic Class 2)          │    │  🟠 ECC1 (Extended Class 1)       │       │   │
│   │   │  • Chỉ Basic Tasks                │    │  • Basic + Extended Tasks         │       │   │
│   │   │  • Nhiều Task chung Priority      │    │  • Chỉ 1 Task / Priority          │       │   │
│   │   │  • Multi-Activation > 1           │    │  • Chỉ 1 Activation / Task        │       │   │
│   │   │  • Không hỗ trợ Event             │    │  • Có hỗ trợ WaitEvent()          │       │   │
│   │   │                                   │    │                                   │       │   │
│   │   │   ┌───────────────────────────┐   │    │                                   │       │   │
│   │   │   │ 🟢 BCC1 (Basic Class 1)   │   │    │                                   │       │   │
│   │   │   │ • Chỉ Basic Tasks         │───┼────┘ (Kế thừa nền tảng từ BCC1)        │       │   │
│   │   │   │ • 1 Task / Priority       │   │                                        │       │   │
│   │   │   │ • 1 Activation / Task     │   │                                        │       │   │
│   │   │   │ • Dùng chung 1 Stack      │   │                                        │       │   │
│   │   │   └───────────────────────────┘   │                                        │       │   │
│   │   └───────────────────────────────────┘    └───────────────────────────────────┘       │   │
│   └────────────────────────────────────────────────────────────────────────────────────────┘   │
│                                                                                                │
│   📌 NGUYÊN TẮC VÀNG: Ứng dụng chạy được trên BCC1 thì LUÔN chạy được trên BCC2, ECC1 và ECC2! │
└────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

#### 🔄 Sơ Đồ Trực Quan 2: So Sánh Vòng Đời Trạng Thái (Task State Models):

```
  [BCC1 & BCC2: MÔ HÌNH 3 TRẠNG THÁI]                 [ECC1 & ECC2: MÔ HÌNH 4 TRẠNG THÁI]
  (Chỉ Basic Task - Không thể ngủ chờ)                (Có Extended Task - Cho phép WaitEvent)

        ┌─────────────┐                                     ┌─────────────┐
        │  SUSPENDED  │                                     │  SUSPENDED  │
        └──────┬──────┘                                     └──────┬──────┘
       Activate│ ▲ Terminate                               Activate│ ▲ Terminate
               ▼ │                                                 ▼ │
        ┌─────────────┐                                     ┌─────────────┐      SetEvent()
        │    READY    │                                     │    READY    │◄─────────────────┐
        └──────┬──────┘                                     └──────┬──────┘                  │
       Dispatch│ ▲ Preempt                                 Dispatch│ ▲ Preempt               │
               ▼ │                                                 ▼ │                       │
        ┌─────────────┐                                     ┌─────────────┐  WaitEvent()   ┌─┴───────────┐
        │   RUNNING   │                                     │   RUNNING   ├───────────────►│   WAITING   │
        └─────────────┘                                     └─────────────┘                └─────────────┘
```

---

### 3.3 🔬 So Sánh Cấu Trúc Mã Nguồn C Của 4 Cấp Độ Trong Kernel `askar`:

Bảng dưới đây chỉ ra chính xác cách 4 cấp độ được cấu hình trong `Os_Cfg.h` và cách mã nguồn C của Kernel thay đổi tương ứng:

| Cấp Độ Tuân Thủ | Cờ Cấu Hình Trong `Os_Cfg.h` | Cấu Trúc Dữ Liệu Task (`TaskConstType` / `TaskVarType`) | Thuật Toán Scheduler (`sched-bubble.c`) | Quản Lý Bộ Nhớ Stack |
| :--- | :--- | :--- | :--- | :--- |
| 🟢 **BCC1** *(Basic Class 1)* | `/* Không define EXTENDED_TASK */`<br>`/* Không define MULTIPLY_TASK_PER_PRIORITY */`<br>`/* Không define MULTIPLY_TASK_ACTIVATION */` | • `pEventVar` **không tồn tại** (tiết kiệm ROM/RAM).<br>• `activation` **không tồn tại**.<br>• `event.c` **bị loại bỏ 100% khi biên dịch**. | • Hàng đợi Ready là mảng Bitmap đơn giản $O(1)$.<br>• Mỗi Priority có đúng 1 Task duy nhất. | • Cho phép **1 Stack dùng chung** (`Task_SharedStack`) cho tất cả các Task. |
| 🟡 **BCC2** *(Basic Class 2)* | `/* Không define EXTENDED_TASK */`<br>`#define MULTIPLY_TASK_PER_PRIORITY`<br>`#define MULTIPLY_TASK_ACTIVATION` | • `pEventVar` **không tồn tại**.<br>• Bật biến đếm `uint8 activation` trong `TaskVarType`.<br>• Bật biến `uint8 maxActivation` trong `TaskConstType`. | • Hàng đợi Ready dùng cơ chế FIFO Heap / Ring Buffer.<br>• Priority được mã hóa kèm số thứ tự kích hoạt: `(((prio)<<3) | (--PrioSeqVal[prio]))`. | • Dùng chung Stack cho các Basic Task không ngắt lẫn nhau. |
| 🟠 **ECC1** *(Extended Class 1)* | `#define EXTENDED_TASK`<br>`/* Không define MULTIPLY_TASK_PER_PRIORITY */`<br>`/* Không define MULTIPLY_TASK_ACTIVATION */` | • Bật con trỏ `EventVarType* pEventVar`.<br>• Bật đầy đủ `event.c` (`WaitEvent`, `SetEvent`, `ClearEvent`). | • Lập lịch ưu tiên tĩnh, mỗi mức Priority chỉ có đúng 1 Task. | • Basic Task có thể chung Stack, nhưng Extended Task **bắt buộc có Dedicated Stack riêng**. |
| 🔴 **ECC2** *(Extended Class 2)* | `#define EXTENDED_TASK`<br>`#define MULTIPLY_TASK_PER_PRIORITY`<br>`#define MULTIPLY_TASK_ACTIVATION` | • Bật đầy đủ `pEventVar` cho Extended Tasks.<br>• Bật đầy đủ `maxActivation` và `activation` cho Basic Tasks. | • Đầy đủ hàng đợi FIFO đa mức ưu tiên kết hợp máy trạng thái 4 trạng thái. | • Toàn bộ các Extended Task có Dedicated Stack riêng. |

---

### 3.4 📂 Trích Dẫn Mã C Của 4 Cấp Độ Từ Mã Nguồn Gốc:

#### 1. Cấu trúc Task thay đổi theo Cờ Cấu hình ([`kernel_internal.h: L280-L345`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L280-L345)):
```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h */

typedef struct
{
    void* pStack;
    uint32_t stackSize;
    TaskMainEntryType entry;
    
    #ifdef EXTENDED_TASK
    /* CHỈ CÓ TRONG ECC1 VÀ ECC2: Quản lý con trỏ sự kiện Set/Wait */
    EventVarType* pEventVar;
    #endif
    
    PriorityType initPriority;
    PriorityType runPriority;
    
    #ifdef MULTIPLY_TASK_ACTIVATION
    /* CHỈ CÓ TRONG BCC2 VÀ ECC2: Giới hạn số lần kích hoạt gối đầu */
    uint8 maxActivation;
    #endif
} TaskConstType;

typedef struct TaskVar
{
    TaskContextType context;
    PriorityType priority;
    const TaskConstType* pConst;
    
    #ifdef MULTIPLY_TASK_ACTIVATION
    /* CHỈ CÓ TRONG BCC2 VÀ ECC2: Đếm số yêu cầu kích hoạt đang xếp hàng */
    uint8 activation;
    #endif
    
    volatile StatusType state; /* SUSPENDED, READY, RUNNING, WAITING */
    ResourceType currentResource;
} TaskVarType;
```

#### 2. Mã Nguồn Cấu Hình Thực Tế Của Dự Án `ascore` Đang Chạy Ở Chuẩn **ECC2** ([`Os_Cfg.h: L40-L72`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h#L40-L72)):
```c
/* as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h */

#define OS_STATUS EXTENDED
#define EXTENDED_TASK               /* Bật tính năng Extended Task -> Nhóm ECC */
#define MULTIPLY_TASK_PER_PRIORITY  /* Cho phép nhiều Task chung 1 Priority -> Cấp 2 */
#define MULTIPLY_TASK_ACTIVATION    /* Cho phép kích hoạt lặp gối đầu -> Cấp 2 */
```

---

### 3.5 🔬 Giải Thích Chi Tiết Thuật Toán Scheduler & Quản Trị Bộ Nhớ Stack Trong Mã Nguồn C:

Trong mã nguồn của nhân hệ điều hành `askar`, sự khác nhau giữa 4 cấp độ tuân thủ được cài đặt ở mức vi kiến trúc mã nguồn C như sau:

---

#### 🅰️ 1. Thuật Toán Lập Lịch (Scheduler Algorithm — File: [`sched-bubble.c: L37-L120`](../../as/com/as.infrastructure/system/kernel/askar/kernel/sched-bubble.c#L37-L120)):

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│                     THUẬT TOÁN ĐIỀU PHỐI HÀNG ĐỢI READY (BINARY HEAP SCHEDULER)                 │
├────────────────────────────────────────────────────────────────────────────────────────────────┤
│ 1. CẤP ĐỘ 1 (BCC1 / ECC1 — 1 Task/Priority):                                                   │
│    • NEW_PRIORITY(prio) = prio  ──► So sánh trực tiếp giá trị Priority (O(1)).                │
│                                                                                                │
│ 2. CẤP ĐỘ 2 (BCC2 / ECC2 — Nhiều Task chung Priority):                                         │
│    • NEW_PRIORITY(prio) = (prio << SEQUENCE_SHIFT) | (--PrioSeqVal[prio] & SEQUENCE_MASK)     │
│    • Nhúng bộ đếm thứ tự kích hoạt giảm dần vào các bits thấp nhất.                            │
│    • Task nào gọi ActivateTask() trước ──► Sequence cao hơn ──► Nằm ở đỉnh Heap ──► Chạy trước!│
└────────────────────────────────────────────────────────────────────────────────────────────────┘
```

* **Mã nguồn thực tế thuật toán phân xử thứ tự FIFO (`sched-bubble.c: L37-L73`):**
  ```c
  /* as/com/as.infrastructure/system/kernel/askar/kernel/sched-bubble.c */

  #ifdef MULTIPLY_TASK_PER_PRIORITY
  /* Dịch trái độ ưu tiên 3 bits và nhúng số thứ tự kích hoạt PrioSeqVal vào 3 bits cuối */
  #define NEW_PRIORITY(prio) (((uint16)(prio)<<SEQUENCE_SHIFT)|((--PrioSeqVal[prio])&SEQUENCE_MASK))
  #define REAL_PRIORITY(prio) Sched_RealPriority(prio)
  #else
  #define NEW_PRIORITY(prio) (prio)
  #define REAL_PRIORITY(prio) (prio)
  #endif
  ```
* **Cách thức vận hành Binary Heap (`Sched_BubbleUp` & `Sched_BubbleDown`):**  
  Khi `ActivateTask(TaskNmInd)` và `ActivateTask(SchM_Startup)` cùng có Priority 7 được kích hoạt:
  * Task kích hoạt trước nhận giá trị `NEW_PRIORITY` tính theo `(7 << 3) | 7` (bằng `63`).
  * Task kích hoạt sau nhận giá trị `NEW_PRIORITY` tính theo `(7 << 3) | 6` (bằng `62`).
  * Hàm `Sched_BubbleUp()` đẩy phần tử có giá trị 63 lên đỉnh mảng `ReadyQueue.heap[0]`. Khi Scheduler gọi `Sched_GetReady()`, Task kích hoạt trước được nhả ra chạy trước, đảm bảo **100% nguyên tắc hàng đợi FIFO** của chuẩn OSEK!

---

#### 🅱️ 2. Cơ Chế Quản Trị Bộ Nhớ Stack (RAM Management — File: [`Os_Cfg.c: L30-L37`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L30-L37)):

* **Nhóm BCC (BCC1 / BCC2) — Cơ Chế Dùng Chung Một Ngăn Xếp (Single Shared Stack):**
  * *Tại sao Basic Task có thể dùng chung Stack?*  
    Vì Basic Task không có lệnh `WaitEvent()` (không bao giờ ngủ giữa chừng). Khi một Basic Task chạy, nó thực thi từ đầu đến cuối rồi gọi `TerminateTask()` $\rightarrow$ toàn bộ khung ngăn xếp (Stack Frame) của hàm được giải phóng hoàn toàn. Con trỏ Stack Pointer (SP) quay trở về đáy ngăn xếp.
  * *Hiệu quả tiết kiệm RAM:* Hệ thống 10 Basic Tasks không cần 10 mảng RAM mà chỉ cần **1 mảng Stack duy nhất** bằng kích thước của Task lớn nhất ($pprox 512	ext{ Bytes}$).
* **Nhóm ECC (ECC1 / ECC2) — Cơ Chế Ngăn Xếp Riêng Biệt (Dedicated Stacks):**
  * *Tại sao Extended Task bắt buộc phải có Stack riêng?*  
    Khi Extended Task gọi `WaitEvent()`, nó chuyển sang trạng thái `WAITING` và nhường CPU cho Task khác. Toàn bộ các biến cục bộ (Local Variables) và thanh ghi CPU của nó **phải được bảo lưu nguyên vẹn trên Stack**. Nếu dùng chung Stack, Task khác chạy xen vào sẽ ghi đè và làm hỏng (corrupt) bộ nhớ của Task đang ngủ!
  * *Minh chứng trong mã C sinh ra ([`Os_Cfg.c: L30-L37`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L30-L37)):*
    ```c
    /* as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c */
    
    /* Mỗi Extended Task được cấp phát riêng một mảng RAM độc lập */
    static uint32_t TaskApp_Stack[(2048*OS_STK_SIZE_SCALER+sizeof(uint32_t)-1)/sizeof(uint32_t)];
    static EventVarType TaskApp_EventVar;
    
    static uint32_t TaskNmInd_Stack[(2048*OS_STK_SIZE_SCALER+sizeof(uint32_t)-1)/sizeof(uint32_t)];
    static EventVarType TaskNmInd_EventVar;
    ```

---

### 3.6 📂 Thư Mục Chứng Minh Thực Chiến & Hướng Dẫn Cấu Hình 4 Cấp Độ Trong Mã Nguồn:

Để xem toàn bộ mã nguồn cấu hình mẫu XML, các file `.h`/`.c` sinh ra và phân tích sâu thuật toán lập lịch cho từng cấp độ, xem bộ tài liệu chuyên biệt tại:
* 📑 [**`00_CONFORMANCE_CLASSES_MASTER_PROOF.md`**](02_conformance_classes_proof/00_CONFORMANCE_CLASSES_MASTER_PROOF.md): Tổng quan cơ chế tính toán cấp độ của Toolchain `GenOS.py`.
* 🟢 [**`01_BCC1_Proof_And_Config.md`**](02_conformance_classes_proof/01_BCC1_Proof_And_Config.md): Cấu hình ARXML, Single Shared Stack, loại bỏ 100% `event.c` cho vi điều khiển < 1KB RAM.
* 🟡 [**`02_BCC2_Proof_And_Config.md`**](02_conformance_classes_proof/02_BCC2_Proof_And_Config.md): Cấu hình nhiều Task trùng Priority, Hàng đợi kích hoạt `activation`, thuật toán FIFO Sequence Shift trong `sched-bubble.c`.
* 🟠 [**`03_ECC1_Proof_And_Config.md`**](02_conformance_classes_proof/03_ECC1_Proof_And_Config.md): Cấu hình Extended Task với `WaitEvent()`, Dedicated Stack.
* 🔴 [**`04_ECC2_Proof_And_Config.md`**](02_conformance_classes_proof/04_ECC2_Proof_And_Config.md): Bằng chứng mã nguồn cấu hình thực tế của dự án `ascore` (6 Tasks thỏa mãn trọn vẹn chuẩn ECC2).

---

## 4. Bản Chất Resource Trong AUTOSAR/OSEK & Giao Thức Immediate Priority Ceiling Protocol (IPCP)

### 4.0 Bản Chất Cốt Tử: "Resource Trong AUTOSAR/OSEK Thực Chất Là Gì?"

> ❓ **Câu hỏi kỹ nghệ bản lề (The Core Architectural Question):**  
> *"Trong Task 2.5, chúng ta cấu hình `<Resource Name="Res_SharedBuffer" Priority="3" />` và gọi `GetResource()` / `ReleaseResource()`. Vậy **Resource ở đây thực chất là cái gì**? Nó có phải là một mảng dữ liệu RAM, một file, hay là một Mutex như trong Linux/FreeRTOS?"*

#### 1. Định Nghĩa Thực Chất: Resource KHÔNG PHẢI Là Dữ Liệu!
- **Quan niệm sai lầm phổ biến:** Nhiều kỹ sư mới tiếp cận AUTOSAR thường nhầm tưởng `Resource` là một bộ đệm (buffer) chứa dữ liệu hay một đối tượng chứa con trỏ trỏ đến RAM.
- **Bản chất kỹ nghệ chuẩn mực:**  
  Trong tiêu chuẩn **OSEK/VDX OS 2.2.3** và **AUTOSAR OS SWS**:
  > **Resource là một "Điều Phối Viên Vùng Găng" (Critical Section Coordinator)** hay một **"Chiếc Khóa Nâng Quyền Ưu Tiên Tĩnh" (Priority Locking Ticket)** do hệ điều hành quản lý.  
  > Bản thân `Resource` **KHÔNG CHỨA BẤT KỲ BYTE DỮ LIỆU NGHIỆP VỤ NÀO**, và **HOÀN TOÀN KHÔNG CÓ HÀNG ĐỢI CHỜ (WAIT QUEUE / BLOCKED LIST)**!

#### 2. Đối Tượng Thực Tế Trên Xe Hơi Mà Resource Đứng Ra Bảo Vệ Là Gì?
Dữ liệu cần bảo vệ là **biến toàn cục, mảng RAM hoặc thanh ghi phần cứng ngoại vi do kỹ sư tự định nghĩa bên ngoài**. Cặp hàm `GetResource()` và `ReleaseResource()` đóng vai trò là chiếc cổng an toàn bảo vệ 4 nhóm đối tượng thực tế, có minh chứng trực tiếp từ mã nguồn BSW của dự án:

1. **Bộ đệm dữ liệu chia sẻ giữa nhiều Task (Shared Memory Buffer — Ví dụ từ Task 2.5):**
   - *Vị trí mã nguồn:* Được định cấu hình tại [`as/release/ascore/app/app.xml`](../../as/release/ascore/app/app.xml) và triển khai tại [`as/release/ascore/app/app.c`](../../as/release/ascore/app/app.c).
   - *Thực thể được bảo vệ:* Mảng dữ liệu RAM `static uint8 Shared_CAN_TxBuffer[8]` và biến biến đếm `static uint32 Shared_Data_Counter`:
     - `Task_Low` (Priority 1): Đang từ từ ghi 8 bytes dữ liệu frame CAN vào bộ đệm.
     - `Task_High` (Priority 3): Được kích hoạt để đọc dữ liệu từ bộ đệm bắn ra bus CAN.
   - *Mã nguồn minh họa thực tế:*
     ```c
     /* Dữ liệu RAM nghiệp vụ cần bảo vệ khỏi Race Condition */
     static uint8  Shared_CAN_TxBuffer[8];
     static uint32 Shared_Data_Counter = 0;

     TASK(Task_Low)
     {
         /* 1. Xin cấp vé Resource: Độ ưu tiên vọt từ 1 -> 3 ngay lập tức */
         GetResource(Res_SharedBuffer);

         /* 2. VÙNG GĂNG (CRITICAL SECTION): Ghi an toàn tuyệt đối, Task_High không thể chen ngang */
         for(int i = 0; i < 8; i++) {
             Shared_CAN_TxBuffer[i] = (uint8)(Shared_Data_Counter + i);
         }
         Shared_Data_Counter++;

         /* 3. Trả vé: Độ ưu tiên hạ từ 3 -> 1. Lúc này nếu Task_High đang chờ, Context Switch mới nổ ra */
         ReleaseResource(Res_SharedBuffer);
         TerminateTask();
     }
     ```
   - *Nguy cơ nếu không có Resource:* `Task_High` chen ngang lúc `Task_Low` mới ghi được 3 byte $\rightarrow$ `Task_High` đọc dữ liệu chắp vá (nửa cũ nửa mới), gửi thông điệp sai lệch lên mạng xe hơi!

2. **Bộ điều phối lập lịch của Kernel (`RES_SCHEDULER`) — Minh chứng từ BSW Module EcuM ([`EcuM_Main.c: L315-L318`](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c#L315-L318)):**
   - *Vị trí mã nguồn thực tế:* Trong module quản lý trạng thái xe hơi chuẩn AUTOSAR BSW **EcuM (ECU State Manager)** tại [`as/com/as.infrastructure/system/EcuM/EcuM_Main.c`](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c).
   - *Thực thể được bảo vệ:* Chuỗi chuyển đổi trạng thái ngủ/thức (Sleep/Wakeup Sequence) của toàn bộ hộp ECU.
   - *Mã nguồn BSW gốc:*
     ```c
     /* as/com/as.infrastructure/system/EcuM/EcuM_Main.c: L315-L320 */
     /* Let no one else run */
     #if !defined(USE_CONTIKI)
         GetResource(RES_SCHEDULER);
     #endif
         set_current_state(ECUM_STATE_SLEEP);
     ```
     Và sau khi thức dậy, khởi động lại driver phần cứng (`EcuM_AL_DriverRestart()`), EcuM mới trả tự do cho Scheduler:
     ```c
     /* as/com/as.infrastructure/system/EcuM/EcuM_Main.c: L576-L579 */
         EcuM_World.killAllRequest = false;  /* Enable run request again */
         ReleaseResource(RES_SCHEDULER);
     ```
   - *Ý nghĩa kiến trúc:* `RES_SCHEDULER` có mức trần tĩnh bằng `PRIORITY_NUM`. Khi EcuM gọi `GetResource(RES_SCHEDULER)`, **toàn bộ mọi Task khác trong ECU đều bị chặn lập lịch** ("Let no one else run"), giúp quá trình tính toán kiểm tra RAM Hash và đưa vi điều khiển vào Low Power Sleep Mode diễn ra bất khả xâm phạm. Tuy nhiên, ngắt phần cứng ISR vẫn có thể chạy để phát hiện sự kiện Wakeup!

3. **Vùng găng bộ đệm mạng truyền thông (Protocol Stack Buffer) — Minh chứng từ LwIP DoIP ([`sys_arch.c: L118-L132`](../../as/com/as.infrastructure/arch/common/lwip/sys_arch.c#L118-L132)):**
   - *Vị trí mã nguồn thực tế:* Trong tầng kiến trúc cổng chuyển tiếp mạng Ethernet ô tô tại [`as/com/as.infrastructure/arch/common/lwip/sys_arch.c`](../../as/com/as.infrastructure/arch/common/lwip/sys_arch.c).
   - *Thực thể được bảo vệ:* Cấu trúc Mailbox và hàng đợi gói tin socket TCP/IP.
   - *Mã nguồn gốc:*
     ```c
     /* as/com/as.infrastructure/arch/common/lwip/sys_arch.c: L118-L132 */
     sys_prot_t sys_arch_protect(void)
     {
         return GetResource(RES_SCHEDULER);
     }

     void sys_arch_unprotect(sys_prot_t pval)
     {
         ReleaseResource(RES_SCHEDULER);
     }
     ```

4. **Thanh ghi ngoại vi phần cứng chia sẻ & Hàm không tái nhập (Shared Hardware / Non-reentrant Algorithms):**
   - Một vi điều khiển chỉ có 1 khối SPI Controller hoặc 1 bộ đồng xử lý mật mã (Crypto Hardware Accelerator SecOC). Nếu hai tác vụ độc lập cùng ghi vào thanh ghi dữ liệu `SPI_DR` hoặc thanh ghi chế độ `SPI_CR` cùng lúc, xung Clock sẽ bị méo dạng và phần cứng bị treo. Cặp `GetResource / ReleaseResource` đóng vai trò khóa bảo vệ thanh ghi này một cách tất định.

---

#### 3. Giải Phẫu Cấu Trúc Bộ Nhớ Của Resource: Vì Sao Resource Chỉ Tốn 2 Bytes RAM?
Để thấy rõ sự tinh gọn đến kinh ngạc của hệ điều hành ô tô, hãy nhìn trực tiếp vào cấu trúc mã nguồn C của `askar` Kernel:

##### Trong RAM ([`kernel_internal.h: L270-L274`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L270-L274)):
```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h */
typedef struct
{
    PriorityType prevPrio; /* 1 byte: Lưu lại độ ưu tiên cũ của Task trước khi lấy Resource */
    ResourceType prevRes;  /* 1 byte: ID của Resource trước đó (Hỗ trợ chiếm giữ lồng nhau LIFO) */
} ResourceVarType;

static ResourceVarType ResourceVarArray[RESOURCE_NUM];
```

##### Trong ROM / Flash ([`Os_Cfg.c`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c)):
```c
/* as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c */
const ResourceConstType ResourceConstArray[RESOURCE_NUM] =
{
    { /*.ceilPrio =*/ PRIORITY_NUM },        /* RES_SCHEDULER (ID = 0) */
    { /*.ceilPrio =*/ OS_PTHREAD_PRIORITY + 3 }, /* Res_SharedBuffer (ID = 1) */
};
```

> 💡 **Khám Phá Kỹ Nghệ Đắt Giá:**  
> - Một đối tượng Mutex trong FreeRTOS hoặc POSIX tốn từ **32 đến 80 bytes RAM** (bao gồm danh sách liên kết kép các Task bị chặn, cờ đếm, con trỏ Task đang giữ).  
> - Một `Resource` trong AUTOSAR **chỉ tốn đúng 2 bytes RAM** (`prevPrio` và `prevRes`)!  
> - Vì sao? Vì cơ chế IPCP đảm bảo Resource luôn rảnh khi được gọi, **hệ điều hành không bao giờ cần tạo hàng đợi Task bị chặn (Zero Wait Queue)**!

---

#### 4. Phân Loại Các Nhóm Resource Trong Chuẩn OSEK / AUTOSAR:
1. **Standard Resource (Tài nguyên tiêu chuẩn):**
   - Được khai báo trong XML (`<Resource Name="Res_SharedBuffer" />`).
   - Kỹ sư chủ động gọi `GetResource()` khi vào vùng găng và `ReleaseResource()` khi thoát vùng găng trong mã C.
2. **Internal Resource (`INTERNAL_RESOURCE`):**
   - Không thể gọi bằng API `GetResource()`. Thay vào đó, Kernel **tự động gán Resource cho Task ngay khi Task chuyển sang RUNNING**, và **tự động trả Resource khi Task kết thúc qua `TerminateTask()`**.
   - *Ứng dụng:* Dùng để gom một nhóm Task vào cùng một "Non-preemptive Group" mà lập trình viên không sợ bị quên gọi `ReleaseResource()`, giúp các Task này có thể chia sẻ chung 1 vùng Stack duy nhất (Single Shared Stack).
3. **Linked Resource:**
   - Resource kế thừa cấu hình trần ưu tiên từ một Resource khác.
4. **Scheduler Resource (`RES_SCHEDULER`):**
   - Tài nguyên định nghĩa sẵn toàn hệ thống để khóa bộ lập lịch.

---

### 4.1 Hiện Tượng Đảo Ngược Độ Ưu Tiên (Priority Inversion) & Bài Học Mars Pathfinder 1997


Trong hệ thống đa nhiệm thời gian thực:
- `Task_Low` (Prio 1) chiếm giữ tài nguyên chung `Res_SharedBuffer`.
- `Task_High` (Prio 3) cần `Res_SharedBuffer` nên bị chặn.
- Bất ngờ `Task_Mid` (Prio 2, hoàn toàn không cần tài nguyên này) được kích hoạt. Vì $2 > 1$, `Task_Mid` cướp quyền CPU từ `Task_Low`.
- **Hậu quả thảm khốc (Priority Inversion):** `Task_High` (ưu tiên cao nhất) bị treo gián tiếp bởi `Task_Mid` (ưu tiên trung bình) trong thời gian không thể xác định (*Unbounded Priority Inversion*)!
- **Bài học lịch sử NASA Mars Pathfinder (1997):** Xe tự hành trên Sao Hỏa liên tục bị Watchdog reset do tác vụ thu thập dữ liệu thời tiết (Low) bị tác vụ truyền thông tin (Mid) cướp quyền, khiến tác vụ điều khiển bus dữ liệu cao tần (High) bị trễ deadline. NASA đã phải nạp bản vá từ Trái Đất để kích hoạt cơ chế Priority Ceiling!

---

### 4.2 Giao Thức Trần Ưu Tiên Tức Thì (Immediate Priority Ceiling Protocol - IPCP)

AUTOSAR OS / OSEK OS giải quyết triệt để vấn đề này bằng giao thức **IPCP**:

1. **Trần ưu tiên tĩnh (Static Ceiling Priority) — Chỉ Nâng Lên Mức MAX Của Các Task Dùng Chung:**  
   Mỗi Resource được tính toán sẵn một mức trần ưu tiên tĩnh tại thời điểm cấu hình XML/OIL theo đặc tả `[SWS_Os_00052]`:
   $$\text{Ceiling}(R) = \max_{T \in \text{Users}(R)} (\text{Priority}(T))$$
   > ⚠️ **Quy tắc vàng:** Hệ điều hành **CHỈ NÂNG LÊN MỨC MAX CỦA CÁC TASK ĐƯỢC CẤP QUYỀN DÙNG CHUNG RESOURCE ĐÓ**, tuyệt đối **KHÔNG NÂNG LÊN MAX HỆ THỐNG**!  
   > *Ví dụ Task 2.5:* `Res_SharedBuffer` được dùng bởi `Task_Low` (Prio 1) và `Task_High` (Prio 3) $\rightarrow$ $\text{Ceiling} = 3$.  
   > *Ý nghĩa sống còn về Schedulability (ISO 26262):* Nếu trong ECU có một tác vụ túi khí `Task_Airbag` (Priority 10) hoàn toàn không dùng `Res_SharedBuffer`, khi xe xảy ra va chạm, `Task_Airbag` ($10 > 3$) **vẫn được phép tiếm quyền lập tức để cứu mạng tài xế**! Nếu nâng mù quáng lên Max toàn hệ thống (10), tác vụ túi khí sẽ bị chặn đứng bởi một tác vụ đọc dữ liệu tầm thường.

2. **Hai (02) Ngoại Lệ Cốt Tử Trong OSEK / AUTOSAR:**
   - **`RES_SCHEDULER` (`[SWS_Os_00054]`):** Resource đặc biệt của Kernel, có Ceiling bằng `PRIORITY_NUM` (cao nhất toàn bộ Task trong hệ thống), dùng để khóa bộ lập lịch khi chuyển trạng thái ECU (EcuM Sleep).
   - **Resource dùng chung với ISR Category 2 (`[SWS_Os_00053]`):** Trần ưu tiên được nâng vượt cấp Task, lên bằng **mức ưu tiên ngắt phần cứng (Hardware Interrupt Level)** của ISR Cat 2 cao nhất, khóa ngắt tại CPU (`BASEPRI`) khi Task nắm giữ.

3. **Kế thừa ưu tiên tức thì (Immediate Elevation):**  
   Khi bất kỳ Task nào gọi `GetResource(Res_SharedBuffer)`, hệ điều hành **lập tức nâng độ ưu tiên thực thi (`RunningVar->priority`) lên mức Ceiling (3)** mà không cần chờ đợi xảy ra tranh chấp!

4. **Triệt tiêu tranh chấp:** Vì độ ưu tiên hiện tại là 3:
   - `Task_Mid` (Prio 2) không thể tiếm quyền vì $2 < 3$.
   - `Task_High` (Prio 3) dù có sẵn sàng cũng không thể tiếm quyền vì độ ưu tiên ngang bằng không thể ngắt Task đang chạy.

5. **Hạ độ ưu tiên tại `ReleaseResource()`:**  
   Khi `Task_Low` gọi `ReleaseResource()`, Kernel hạ độ ưu tiên của nó trở lại `1`, đồng thời gọi Scheduler để trao ngay CPU cho `Task_High`. Khi `Task_High` chạy vào `GetResource()`, tài nguyên **đã được giải phóng sẵn 100%**!

---

### 4.3 Mổ Xẻ Mã Nguồn Kernel `resource.c` & Bộ Sinh Mã `GenOS.py`

#### 🔬 1. Vì Sao `GetResource()` Là Lệnh Hằng Số $O(1)$ & Tuyệt Đối Không Gây Context Switch?
Hãy nhìn vào mã nguồn gốc của nhân [`resource.c: L95-L103`](../../as/com/as.infrastructure/system/kernel/askar/kernel/resource.c#L95-L103):

```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/resource.c */
LOCK_KERNEL(imask);
ResourceVarArray[ResID].prevRes = RunningVar->currentResource;
ResourceVarArray[ResID].prevPrio = RunningVar->priority;
RunningVar->currentResource = ResID;
if(RunningVar->priority < ResourceConstArray[ResID].ceilPrio)
{
    RunningVar->priority = ResourceConstArray[ResID].ceilPrio; /* GÁN ĐỘ ƯU TIÊN LÊN CEILING */
}
UNLOCK_KERNEL(imask);
```
- Lệnh `GetResource()` **chỉ thực hiện vài thao tác gán biến bộ nhớ** trong RAM.
- Kernel **HOÀN TOÀN KHÔNG GỌI `Sched_Schedule()`** và **KHÔNG GỌI `Os_PortDispatch()`**!
- Vì tài nguyên luôn rảnh, Task không bao giờ bị đưa vào hàng đợi chờ, không bao giờ bị block $\rightarrow$ **Zero Context Switch, thời gian thực thi $O(1)$ tuyệt đối!**

#### 🔬 2. Context Switch Thực Sự Xảy Ra Ở Đâu?
Chính là tại [`resource.c: L180-L189`](../../as/com/as.infrastructure/system/kernel/askar/kernel/resource.c#L180-L189):

```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/resource.c */
RunningVar->currentResource = ResourceVarArray[ResID].prevRes;
RunningVar->priority = ResourceVarArray[ResID].prevPrio; /* HẠ ƯU TIÊN VỀ LẠI MỨC CŨ */
ResourceVarArray[ResID].prevPrio = INVALID_PRIORITY;

if(PRIORITY_NUM != RunningVar->priority)
{
    if(Sched_Schedule()) /* KIỂM TRA READYQUEUE: THẤY TASK_HIGH (PRIO 3) */
    {
        Os_PortDispatch(); /* KÍCH HOẠT CONTEXT SWITCH TẠI ĐÂY! */
    }
}
```
Tại thời điểm `ReleaseResource()`, Kernel nhận thấy `Task_High` đang đứng ở đỉnh ReadyQueue $\rightarrow$ Context Switch lập tức chuyển giao CPU sang `Task_High`.

#### 🔬 3. Vì Sao File XML Bắt Buộc Phải Khai Báo `<ResourceList>` Trong Thẻ `<Task>`?
Trong file cấu hình của bài 2.5:
- Nếu chỉ khai báo `<Resource Name="Res_SharedBuffer" />` ở cấp OS mà quên khai báo `<ResourceList>` bên trong `Task_Low` và `Task_High`:
  1. [`GenOS.py: L41-L51`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py#L41-L51) dùng hàm `fixupRes()` quét `ResourceList` của Task để tính toán trần ưu tiên. Nếu không có Task nào khai báo, trần ưu tiên của `Res_SharedBuffer` bị gán về `0`!
  2. [`GenOS.py: L300-L314`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py#L300-L314) sinh ra hàm `Task_Low_CheckAccess(ResID)`. Vì thiếu cấu hình, hàm này trả về `FALSE`.
  3. Khi chạy, [`resource.c: L85`](../../as/com/as.infrastructure/system/kernel/askar/kernel/resource.c#L85) kiểm tra `FALSE == RunningVar->pConst->CheckAccess(ResID)` và từ chối cấp tài nguyên với mã lỗi **`E_OS_ACCESS`**!

---

### 4.4 Bảng So Sánh Toàn Diện: AUTOSAR Resource vs FreeRTOS Mutex vs POSIX Mutex

| Tiêu Chí So Sánh | 🚗 AUTOSAR OS / OSEK Resource | 📟 FreeRTOS Mutex | 💻 Linux POSIX Mutex (`pthread_mutex_t`) |
| :--- | :--- | :--- | :--- |
| **Bản chất đồng bộ** | **Priority Ceiling (IPCP):** Khóa nâng quyền tĩnh | **Priority Inheritance (PIP):** Kế thừa ưu tiên động | **Sleeping Lock / Futex:** Chặn và đưa luồng vào giấc ngủ |
| **Hành vi khi gọi `GetResource / Lock`** | **Không bao giờ bị Block**, tài nguyên luôn luôn rảnh | Nếu bận $\to$ Task bị Block và ngủ | Nếu bận $\to$ Thread bị chặn và ngủ (trừ Spinlock) |
| **Thời điểm xảy ra Context Switch** | **Không bao giờ xảy ra khi lấy**, chỉ xảy ra khi `Release` | Xảy ra ngay lập tức tại lệnh `take()` nếu Mutex bận | Xảy ra tại lệnh `lock()` nếu Mutex bận |
| **Độ phức tạp thuật toán** | Hằng số tuyệt đối **$O(1)$** | $O(N)$ do phải duyệt và cập nhật danh sách chờ | $O(1)$ fast path qua Atomic, $O(N)$ slow path qua Kernel |
| **Hàng đợi chờ (Wait Queue in RAM)** | ❌ **Zero Wait Queue (Không có hàng đợi)** | ✅ Bắt buộc có mảng Event List lưu các Task chờ | ✅ Bắt buộc có hàng đợi Waiters trong Kernel |
| **Bộ nhớ RAM tiêu tốn cho 1 Lock** | **Cực nhỏ: Đúng 2 bytes** (`prevPrio` + `prevRes`) | **Lớn: 76 - 84 bytes** (`StaticQueue_t` struct) | **Trung bình: 40 bytes** trong User Space + Kernel node |
| **Nguy cơ Deadlock** | ❌ **Bị triệt tiêu hoàn toàn 100% từ thiết kế** | ⚠️ Rất dễ xảy ra nếu tranh chấp chéo Mutex | ⚠️ Rất dễ xảy ra nếu tranh chấp chéo Mutex |

> 📚 **Tài liệu chuyên đề đối chiếu toàn diện (Must-Read Masterclass):**  
> Để hiểu sâu sắc hơn sự khác biệt bản chất giữa **Mutex (có Ownership), Binary/Counting Semaphore (báo hiệu Signalling) và AUTOSAR Resource**, giải mã chi tiết các khái niệm: *Khóa nâng quyền tĩnh (IPCP), Kế thừa ưu tiên động (PIP), Cơ chế chặn đưa luồng vào giấc ngủ, Giải phẫu phần cứng Context Switch thanh ghi Cortex-M, Cấu trúc Hàng đợi chờ trong RAM (Wait Queue), Chứng minh toán học vì sao tài nguyên luôn rảnh, và Kịch bản Deadlock chéo AB-BA*, mời bạn đọc chuyên đề đặc biệt tại:  
> 👉 [`docs/supplementary_knowledge/04_Mutex_Semaphore_vs_AUTOSAR_Resource_Deep_Dive.md`](../supplementary_knowledge/04_Mutex_Semaphore_vs_AUTOSAR_Resource_Deep_Dive.md).

---

### 4.5 Các Quy Tắc Vàng & Điều Cấm Kỵ Tuyệt Đối Khi Dùng Resource Trong Kỹ Nghệ Xe Hơi

Chuẩn **ISO 17356-3** và tài liệu an toàn chức năng **ISO 26262 ASIL-D** quy định 4 luật thép bắt buộc kỹ sư phải tuân thủ:

1. **Quy Tắc Ngăn Xếp LIFO Nghiêm Ngặt (Strict Stacking Rule):**
   - Khi một Task cần sử dụng nhiều Resource lồng nhau, thứ tự trả Resource bắt buộc phải là **thứ tự đảo ngược chính xác** lúc lấy:
     $$\text{Get}(R_1) \longrightarrow \text{Get}(R_2) \longrightarrow \text{Release}(R_2) \longrightarrow \text{Release}(R_1)$$
   - *Lý do:* Trường `prevRes` trong `ResourceVarType` hoạt động như một ngăn xếp liên kết đơn. Nếu gọi `Release(R_1)` trước khi gọi `Release(R_2)`, Kernel [`resource.c: L168`](../../as/com/as.infrastructure/system/kernel/askar/kernel/resource.c#L168) sẽ phát hiện `RunningVar->currentResource != ResID` và trả về lỗi **`E_OS_NOFUNC`**!

2. **TUYỆT ĐỐI CẤM Gọi Các Hàm Đổi Ngữ Cảnh Bên Trong Resource Critical Section (`[SWS_Os_00093]`):**
   - Bên trong phạm vi giữa `GetResource()` và `ReleaseResource()`, **NGHIÊM CẤM** gọi:
     - `WaitEvent()`
     - `TerminateTask()`
     - `ChainTask()`
     - `Schedule()`
   - *Hậu quả nếu vi phạm:* Task bị đưa vào giấc ngủ hoặc kết thúc trong khi vẫn đang giữ mức trần ưu tiên Ceiling cao ngất ngưởng, khiến hệ điều hành bị "đóng băng" độ ưu tiên và toàn bộ các task khác bị bỏ đói (Starvation)!

3. **CẤM Lồng Chính Mình (No Self-Nesting):**
   - Một Task đang giữ `ResA` không được phép gọi lại `GetResource(ResA)`. Kernel sẽ phát hiện `ResourceVarArray[ResID].prevPrio != INVALID_PRIORITY` và trả về lỗi **`E_OS_ACCESS`** ([`resource.c: L80`](../../as/com/as.infrastructure/system/kernel/askar/kernel/resource.c#L80)).

4. **CẤM Giữ Resource Vượt Quá Biên Giới Task hoặc ISR:**
   - Một Resource được lấy trong hàm Task nào thì bắt buộc phải được giải phóng trước khi Task đó kết thúc.
   - Resource được lấy trong ngắt ISR Cat 2 thì bắt buộc phải được giải phóng trước khi thoát khỏi ngắt. Không bao giờ được phép chia sẻ quyền trả Resource sang một luồng khác!

---

## 5. Phân Cấp Ngắt Phần Cứng: ISR Category 1 vs ISR Category 2


Để cân bằng giữa **độ trễ phản hồi ngắt cực ngắn** và **tính toàn vẹn của OS**, hệ thống chia ISR thành:

```mermaid
sequenceDiagram
    participant HW as Hardware
    participant OS as OS Wrapper
    participant ISR2 as ISR Cat 2 Function
    participant Task as OS Task

    HW->>OS: Hardware Interrupt Triggered
    Note over OS: Lưu ngữ cảnh CPU (Save Context)
    OS->>ISR2: Gọi hàm ISR C-Code User
    ISR2->>OS: SetEvent(TaskA, Event1)
    Note over OS: Cập nhật trạng thái TaskA thành Ready
    ISR2-->>OS: Kết thúc hàm ISR C-Code
    Note over OS: Scheduler đánh giá lại Priority
    OS-->>Task: Context Switch sang TaskA
```

#### 📊 Bảng So Sánh Toàn Diện 8 Tiêu Chí Kỹ Thuật Chuẩn OEM Giữa ISR Cat 1 & Cat 2:

| STT | Tiêu Chí So Sánh | ISR Category 1 (Direct Hardware ISR) | ISR Category 2 (OS-Managed ISR) |
| :---: | :--- | :--- | :--- |
| **1** | **Bản chất kiến trúc** | Ngắt phần cứng thuần túy, hoàn toàn bypass tầng OS Kernel. | Ngắt được bao bọc bởi OS Prologue/Epilogue Wrapper (`Os_IsrEntry` / `Os_IsrExit`). |
| **2** | **Định tuyến Vector Table** | Bảng vector của NVIC trỏ **trực tiếp** vào hàm C handler của người dùng. | Bảng vector của NVIC trỏ vào hàm **Wrapper hợp ngữ** của OS trước khi nhảy vào handler C. |
| **3** | **Độ trễ phản hồi (Latency)** | **Cực thấp (~12-16 cycles)** trên Cortex-M, chỉ phụ thuộc vào phần cứng auto-stacking. | **Lớn hơn (vài chục đến hàng trăm cycles)** do OS phải lưu full context và cập nhật trạng thái ngắt. |
| **4** | **Quyền gọi OS API** | **TUYỆT ĐỐI CẤM** gọi bất kỳ OS API nào (`SetEvent`, `ActivateTask`, `GetResource`...). | **ĐƯỢC PHÉP** gọi các OS API thuộc nhóm Interrupt-Safe (`SetEvent`, `ActivateTask`...). |
| **5** | **Điểm lập lịch lại (Reschedule)** | **Không bao giờ**. Lệnh thoát ngắt `bx lr` đưa CPU quay lại đúng luồng lệnh bị gián đoạn. | **Có hỗ trợ**. Tại `Os_IsrExit`, nếu có task ưu tiên cao hơn được đánh thức, OS lập lịch đổi sang task đó ngay. |
| **6** | **Quản trị Ngăn xếp (Stack)** | Sử dụng chung Main Stack Pointer (MSP) của MCU / IRQ Stack phần cứng. | Có thể dùng MSP hoặc chuyển sang ngăn xếp ngắt chuyên dụng (OS Dedicated ISR Stack). |
| **7** | **Khai báo trong Toolchain** | Cấu hình trực tiếp trên thanh ghi NVIC/MCAL, không cần thẻ `<Isr>` trong file XML. | Bắt buộc phải khai báo thẻ `<Isr Category="2">` trong ARXML/OIL để ArGen sinh Wrapper và ID. |
| **8** | **Trường hợp sử dụng điển hình** | Điều khiển góc đánh lửa/phun xăng động cơ, ngắt góc quay cảm biến Hall, bảo vệ ngắt mạch tức thì. | Nhận frame mạng CAN/LIN/Ethernet, ngắt Timer định thời OS, ngắt truyền nhận dữ liệu SPI/UART. |

---

#### 💣 "Thảm Họa Cat 1" (The Cat 1 Catastrophe — Vì Sao Cấm Gọi OS API Trong Cat 1?):

> ❓ **Câu hỏi phỏng vấn Senior BSW:**  
> *"Điều gì thực sự xảy ra ở cấp độ phần cứng nếu lập trình viên cố tình gọi `SetEvent` hoặc `ActivateTask` bên trong một ngắt ISR Category 1?"*

1. **Sự nhầm lẫn ngữ cảnh của Kernel:**  
   Trong ISR Cat 1, CPU đang ở **Handler Mode** và con trỏ ngăn xếp đang trỏ vào **MSP** với khung ngắt phần cứng (Hardware Stack Frame: R0-R3, R12, LR, PC, xPSR). Tuy nhiên, vì ISR Cat 1 bypass qua OS, biến trạng thái ngắt của nhân OS (`nested_isr_count`) vẫn giữ giá trị `0`. Kernel ngộ nhận rằng CPU đang thực thi trong **Thread Mode** bình thường của một Task!
2. **Xung đột chuyển dịch con trỏ ngăn xếp (Stack Pointer Corrupt):**  
   Khi `SetEvent` phát hiện một task có độ ưu tiên cao hơn đang sẵn sàng, OS cố gắng kích hoạt cơ chế đổi ngữ cảnh (Dispatching). OS sẽ tìm cách lưu trạng thái của "task hiện tại" bằng cách đọc hoặc điều chỉnh con trỏ ngăn xếp (PSP/MSP).
3. **Phá hủy khung trả về (Stack Frame Corruption):**  
   Thao tác ghi đè hoặc tráo đổi con trỏ ngăn xếp của OS sẽ làm hỏng khung trả về mà phần cứng NVIC đã tự động tạo ra lúc nhận ngắt.
4. **Hậu quả tức thì — HardFault / InvState Exception:**  
   Khi hàm ISR Cat 1 kết thúc và thực hiện lệnh `bx lr` (với mã EXC_RETURN `0xFFFFFFF9`), vi điều khiển cố gắng nạp lại PC và xPSR từ một vùng stack đã bị sai lệch. CPU lập tức nhảy vào ngoại lệ **HardFault Exception**, rơi vào vòng lặp vô tận `HardFault_Handler` và toàn bộ ECU bị treo cứng!

---

#### 💡 CÂU HỎI PHỎNG VẤN KIẾN TRÚC SƯ BSW (Architect Interview — Phiên Bản Trả Lời Ngắn Gọn 45 Giây):

> ❓ **Câu hỏi:** *"Tại sao không thiết kế 100% ngắt thành Cat 1 để hệ thống siêu nhanh? Vì sao bắt buộc phải có Cat 2?"*

#### 🎯 Câu Trả Lời Chuẩn Mực (3 Điểm Cốt Tử):
Thiết kế 100% Cat 1 là sai lầm vì **Cat 1 chỉ nhanh lúc vào ngắt, nhưng phá nát hệ thống thời gian thực** do 3 lý do cốt tử:

1. **Không thể đánh thức Task (Mất mô hình Top-Half / Bottom-Half):**
   - Cat 1 bị cấm gọi OS API (`SetEvent`, `ActivateTask`).
   - Nếu dùng Cat 1, kỹ sư buộc phải ôm toàn bộ logic nặng (ComStack, CRC, tính toán) vào trong ngắt gây **nghẽn CPU, tăng Jitter và bỏ đói các ngắt khác**; hoặc phải dùng cờ Polling **lãng phí 30–50% CPU**.
   - *Cat 2 giải quyết:* Ngắt Cat 2 chỉ làm việc nhẹ 2µs rồi gọi `SetEvent` giao việc nặng lại cho Task chạy dưới quyền Scheduler.
2. **Không thể tiếm quyền đổi Task khi thoát ngắt (Mất Immediate Preemption):**
   - Cat 1 thoát ngắt (`bx lr`) **bắt buộc phải quay về Task cũ đang chạy dở** (dù đó là Task Idle).
   - *Cat 2 giải quyết:* Hàm bọc `ExitISR` kiểm tra và **lập tức chuyển quyền sang Task ưu tiên cao hơn** (ví dụ: Task Phanh khẩn cấp vừa nhận tín hiệu) mà không cần đợi Task cũ chạy xong.
3. **Lãng phí RAM Stack (Stack Bloat):**
   - Cat 1 chạy trực tiếp trên ngăn xếp của Task bị ngắt, khiến mọi Task đều phải phình to kích thước Stack để phòng ngắt lồng nhau (Nested IRQ).
   - *Cat 2 giải quyết:* Tự động tráo sang **1 ngăn xếp ngắt dùng chung duy nhất (System ISR Stack)**, tiết kiệm 40–60% RAM tĩnh toàn vi điều khiển.

---

### NÂNG CAO

Dưới đây là phân tích chi tiết cơ chế xử lý từ **tín hiệu kích hoạt vật lý (Hardware Trigger)**, qua các tầng phần mềm và nhân hệ điều hành, đến điểm thực thi hàm logic trong mã nguồn gốc của dự án `as`.

---

#### 🅰️ CASE STUDY 1: MINH CHỨNG MÃ NGUỒN GỐC CHO ISR CATEGORY 1 (NGẮT PHẦN CỨNG TRỰC TIẾP ZERO OS OVERHEAD)

Trong codebase thực tế của dự án `as`, cơ chế ngắt **ISR Category 1** được hiện thực chuẩn mực qua 2 ví dụ thực tế:

---

##### 🔹 Ví Dụ 1 (Mức Ngoại Vi Phần Cứng Thực Chiến): Ngắt Bảo Vệ Quá Dòng Cầu H Motor `PWMFaultIntRegister`

Trong hệ thống điều khiển biến tần (Inverter) hoặc điều khiển động cơ ô tô (Motor Controller), khi xảy ra hiện tượng quá dòng hoặc ngắn mạch cầu H, vi điều khiển **bắt buộc phải ngắt các chân kích PWM trong vòng vài trăm nanosecond** để tránh nổ transistor công suất MOSFET/IGBT. Đây chính là mục đích sinh ra của ISR Category 1.

Chuỗi mắt xích đăng ký ngắt Cat 1 trực tiếp vào Vector Table trong mã nguồn MCAL DriverLib:

1. **API Đăng ký ngắt ngoại vi Cat 1** trong [`as/com/as.infrastructure/arch/lm3s/DriverLib/src/pwm.c: L879-L890`](../../as/com/as.infrastructure/arch/lm3s/DriverLib/src/pwm.c#L879-L890):
   ```c
   /* as/com/as.infrastructure/arch/lm3s/DriverLib/src/pwm.c */
   void PWMFaultIntRegister(unsigned long ulBase, void (*pfnIntHandler)(void))
   {
       /* Kiểm tra tính hợp lệ của Base Address */
       ASSERT((ulBase == PWM0_BASE) || (ulBase == PWM1_BASE));

       /* ĐĂNG KÝ TRỰC TIẾP VÀO VECTOR TABLE PHẦN CỨNG BẰNG IntRegister */
       IntRegister(INT_PWM_FAULT, pfnIntHandler);
   }
   ```

2. **Cơ chế nạp thẳng Vector Table NVIC** trong [`as/com/as.infrastructure/arch/lm3s/DriverLib/src/interrupt.c: L181-L220`](../../as/com/as.infrastructure/arch/lm3s/DriverLib/src/interrupt.c#L181-L220):
   ```c
   /* as/com/as.infrastructure/arch/lm3s/DriverLib/src/interrupt.c */
   void IntRegister(unsigned long ulInterrupt, void (*pfnHandler)(void))
   {
       ...
       /* Sao chép Vector Table từ Flash lên RAM và trỏ NVIC vào bảng RAM */
       HWREG(NVIC_VTABLE) = (unsigned long)g_pfnRAMVectors;

       /* GHI ĐÈ TRỰC TIẾP ĐỊA CHỈ HÀM C CỦA NGƯỜI DÙNG VÀO VECTOR PHẦN CỨNG! */
       g_pfnRAMVectors[ulInterrupt] = pfnHandler;
   }
   ```

3. **Mã nguồn hàm xử lý ngắt Cat 1 chuẩn mực (Autonomous C Handler):**
   ```c
   /* Hàm phục vụ ngắt Cat 1: Tối giản, siêu tốc, TUYỆT ĐỐI CẤM gọi OS API */
   void Emergency_Motor_PWM_Fault_ISR(void)
   {
       /* BƯỚC 1: Thao tác thanh ghi phần cứng ngắt ngay xung PWM (< 100ns) */
       HWREG(PWM0_BASE + PWM_O_CTL) &= ~PWM_CTL_ENABLE;

       /* BƯỚC 2: Xóa cờ ngắt phần cứng trên thanh ghi ngoại vi */
       HWREG(PWM0_BASE + PWM_O_INTSTAT) = PWM_INT_FAULT;

       /* BƯỚC 3: ❌ TUYỆT ĐỐI CẤM:
        *    - Không gọi SetEvent()
        *    - Không gọi ActivateTask()
        *    - Không can thiệp vào TCB hay Scheduler
        * Kết thúc hàm: Lệnh bx lr tự động kích hoạt Hardware Auto-Unstacking */
   }
   ```

* 👉 **Bản chất kỹ nghệ:** Hàm `Emergency_Motor_PWM_Fault_ISR` hoàn toàn **không đi qua `knl_isr_process`**, không gọi `EnterISR()`, không chuyển đổi sang `knl_system_stack_top`, không tốn chu kỳ lưu thanh ghi `{r4-r11}` của Task. Khi có sự cố, NVIC nhảy thẳng vào hàm trong 12 chu kỳ clock, dập tắt xung kích và quay về với zero OS latency!

---

##### 🔹 Ví Dụ 2 (Mức Nhân Kernel): Core Exception Vector Bỏ Qua Hoàn Toàn OS Wrapper

Trong nhân hệ điều hành `askar`, hãy đối chiếu giữa ngắt ngoại vi Cat 2 và ngắt ngoại lệ Cat 1 trong file khởi động [`as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S: L45-L68`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S#L45-L68):

```arm
/* as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S */
__vector_table:
    /* [CÁC NGẮT CAT 1: TRỎ THẲNG HÀM C THUẦN TÚY, BỎ QUA HOÀN TOÀN OS] */
    .word     knl_system_stack_top    /* 00: Top of Main Stack */
    .word     reset_handler          /* 01: Reset Handler */
    .word     nmi_handler            /* 02: NMI Handler */
    .word     hard_fault_handler     /* 03: Hard Fault Handler (Cat 1 nguyên bản) */
    .word     bus_fault_handler      /* 05: Bus Fault Handler */
    .word     usage_fault_handler    /* 06: Usage Fault Handler */
    ...
    /* [CÁC NGẮT CAT 2: BẮT BUỘC TRỎ VÀO OS WRAPPER knl_isr_process] */
    .word     knl_isr_process        /* 16: External IRQ 0  (OS Managed) */
    .word     knl_isr_process        /* 17: External IRQ 1  (OS Managed) */
    .word     knl_isr_process        /* 18: External IRQ 2  (OS Managed) */
```

* Hàm `hard_fault_handler` tại [`as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portable.c: L177-L180`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portable.c#L177-L180) là hàm C thuần túy:
  ```c
  void hard_fault_handler(void)
  {
      asAssert(0); /* Bẫy dừng chip ngay lập tức */
  }
  ```
  Nó thực thi trực tiếp từ bảng Vector Table mà không qua bất kỳ thủ tục wrapper nào của hệ điều hành.

---

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  ⚡ SƠ ĐỒ ĐỐI CHIẾU THỰC CHIẾN: DÒNG CHẢY ISR CAT 1 VS CAT 2 TRONG CODEBASE as:               │
└────────────────────────────────────────────────────────────────────────────────────────────────┘

[ISR CATEGORY 1: Direct Vector — PWMFaultIntRegister / hard_fault_handler]
Hardware Trigger
       │
       ▼ (NVIC Auto-Stacking: Push R0-R3, R12, LR, PC, xPSR trong 12 cycles)
Vector Table NVIC (g_pfnRAMVectors) ──► NHẢY TRỰC TIẾP VÀO HÀM C (Emergency_Motor_PWM_Fault_ISR)
                                                 │
                                                 ▼ (Thao tác thanh ghi phần cứng cực nhanh < 100ns)
                                        Lệnh BX LR (Thoát ngắt)
                                                 │
       ┌─────────────────────────────────────────┘
       ▼ (NVIC Auto-Unstacking: Pop R0-R3, R12, LR, PC, xPSR trong 12 cycles)
Quay lại thực thi tiếp Task cũ (ZERO OS OVERHEAD!)

──────────────────────────────────────────────────────────────────────────────────────────────────

[ISR CATEGORY 2: OS-Managed Vector — knl_isr_process / CAN1_RX0_IRQHandler]
Hardware Trigger
       │
       ▼ (NVIC Auto-Stacking)
Vector Table NVIC ──► Nhảy vào knl_isr_process (Assembly OS Wrapper trong portableS.S)
                               │
                               ├─► 1. bl EnterISR (Lưu R4-R11, chuyển SP sang knl_system_stack_top)
                               ├─► 2. Gọi hàm C: SetEvent(Task_Worker, Event_Rx)
                               └─► 3. b  ExitISR (Kiểm tra Scheduler, chuyển ngay sang Task mới nếu Prio cao!)
```

---

#### 🅱️ CASE STUDY 2: DÒNG CHẢY ISR CATEGORY 2 CHO MÔ HÌNH USB-CAN GATEWAY (ECU ──► MÁY TÍNH PC) TRÊN BOARD THẬT `board.stm32f107vc`

> ⚠️ **ĐẶC TẢ KIẾN TRÚC MỤC TIÊU (ARCHITECTURE NOTICE):**  
> • **Bản chất luồng:** Đây là **Luồng USB-CAN Gateway (Giao tiếp giữa ECU với máy tính PC qua USB CDC)**, KHÔNG PHẢI là luồng AUTOSAR ComStack chuẩn truyền thống trên ECU độc lập.  
> • **Mục đích:** Bản build này cấu hình vi điều khiển STM32F107VC đóng vai trò một thiết bị phần cứng **USB-CAN Dongle / Adapter** (tương tự như CANable hoặc PCAN-USB) nhằm thu thập các khung tin CAN từ mạng vật lý rồi chuyển tiếp lên phần mềm phân tích trên máy tính PC (như SavvyCAN / BusMaster) qua cổng USB.  
> • **Tệp cấu hình ngắt USB-CAN Dongle:** [`as/release/download/stm32f107vc/Src/can1_isr.xml: L5`](../../as/release/download/stm32f107vc/Src/can1_isr.xml#L5) khai báo `<ISR Name='CAN1_RX0_IRQHandler' Vector='20' Application="OsDefaultApp"/>` (khi bật `'USB_CAN'`/`'SCAN'` thay cho `'CAN'` trong `board.stm32f107vc/SConscript`).  
> • **Lưu ý đối chiếu artifact trên đĩa hiện tại:** Sau khi `board.stm32f107vc/SConscript: L10-L19` chuyển sang `'CAN'` chuẩn AUTOSAR, [`as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c: L29 & L1047-L1048`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c#L1047-L1048) sinh ra `tisr_pc[ 67 ]` với `ISR_ADDR(Can_1_TxIsr)` (`L1047`) và `ISR_ADDR(Can_1_RxIsr)` (`L1048`). Luồng dưới đây tái hiện kiến trúc **USB-CAN Gateway (`can1_isr.xml` + STM32CubeMX HAL)** để đối chiếu trực tiếp với mô hình AUTOSAR chuẩn.

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: DÒNG CHẢY ISR CAT2 USB-CAN GATEWAY (STM32F107VC — CAN1_RX0 -> USB CDC)     │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / ISR                   │ FLOW TỔNG QUAN & CHUYỂN ĐỔI NGỮ CẢNH CPU                          │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ Task đang chạy (Pre-ISR)     │ NVIC Stacking {R0-R3, R12, LR, PC, xPSR} -> EXC_RETURN 0xFFFFFFF9 │
│   [Bước 1-2 — Vector 36]     │   └─► Vector 36 (startup.S:L87) nhảy vào knl_isr_process          │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ CAN1_RX0 ISR2 (TCL_ISR2)     │ EnterISR -> knl_isr_handler(36) -> tisr_pc[20]()                  │
│   [Bước 3-9 — HAL Gateway]   │   ├─► CAN1_RX0_IRQHandler -> HAL_CAN_IRQHandler -> CAN_Receive_IT │
│                              │   ├─► HAL_CAN_RxCpltCallback -> RB_PUSH(canout) + LED_CANRTX HIGH │
│                              │   └─► Không gọi SetEvent/ActivateTask -> ReadyVar không đổi       │
│                              │                                                                   │
│ ExitISR (TCL_ISR2->TCL_TASK) │ Kiểm tra ReadyVar vs RunningVar -> nhánh bge l_nopreempt          │
│   [Bước 10-12 — Thoát ngắt]  │   └─► Phục hồi {r4-r11} + bx lr -> trả CPU về Task cũ             │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ Background (CDC_MainFunction)│ CDC_MainFunction() thăm dò RB_POLL(canout) (usbd_cdc_if.c:L425)   │
│   [Đẩy lên USB Host PC]      │   └─► CDC_Transmit_FS() gửi frame CAN lên SavvyCAN qua USB ✔      │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  ⚡ DÒNG CHẢY ISR CATEGORY 2 THỰC TẾ TRÊN STM32F107VC (OS WRAPPER ──► HAL ──► RX CALLBACK):    │
│  [Mã Nguồn C & Assembly Đã Biên Dịch Trong Dự Án: startup.S -> portable.c -> Os_Cfg.c -> it.c]│
└────────────────────────────────────────────────────────────────────────────────────────────────┘

─── [CONTEXT: Task đang chạy -> NVIC Exception 36 (CAN1_RX0 ISR2) | Chuyển sang system stack] ───

1. [TÍN HIỆU VẬT LÝ TRÊN DÂY MẠNG CAN & NVIC HARDWARE STACKING]
   • Khối phần cứng CAN Controller nhận bản tin CAN ID 0x400 vào Mailbox FIFO0.
   • CAN Controller giương cờ ngắt FMP0 > 0 và kéo line ngắt IRQ 20 (CAN1_RX0) lên mức tích cực.
   • Khối NVIC (ARM Cortex-M3) tự động push 8 thanh ghi {R0-R3, R12, LR, PC, xPSR} xuống stack hiện
     tại (12 chu kỳ xung nhịp) và gán LR = 0xFFFFFFF9 (EXC_RETURN).
        │
        ▼
2. [BẢNG VECTOR TABLE TRỎ VÀO OS WRAPPER]
   • Mã nguồn startup.S (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S: L87):
     .word     knl_isr_process                      /* 36: */
   • NVIC xác định Exception 36 (16 core + 20 external = IRQ 20 CAN1_RX0), nạp địa chỉ knl_isr_process vào PC.
        │
        ▼
3. [ASSEMBLY OS WRAPPER: LƯU NGỮ CẢNH TASK & CHUYỂN CALLLEVEL SANG TCL_ISR2]
   • Mã nguồn portableS.S (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S: L235-L240):
     knl_isr_process:
     	mov r3,lr
     	bl EnterISR
     	mrs     r0, ipsr                             /* r0 = dintno */
     	bl knl_isr_handler
     	b  ExitISR
   • (EnterISR tại L126-L150 lưu {r4-r11} vào RunningVar, tăng ISR2Counter++, chuyển SP sang knl_system_stack_top, đặt CallLevel = TCL_ISR2; ExitISR kiểm tra cướp quyền khi trả về).
        │
        ▼
4. [OS C DISPATCHER: TÍNH TOÁN CHỈ SỐ VECTOR & GỌI HÀM QUA CON TRỎ]
   • Mã nguồn portable.c (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portable.c: L118-L130):
     void knl_isr_handler(int intno)
     {
     #if (ISR_NUM > 0)
     	if( (intno>15) &&  (intno<(16+ISR_NUM)) && (tisr_pc[intno-16]!=NULL))
     	{
     		tisr_pc[intno-16]();
     	}
     	else
     #endif
     	{
     		ShutdownOS(0xFF);
     	}
     }
   • Với intno = 36: intno - 16 = 20 -> gọi tisr_pc[20]().
        │
        ▼
5. [CẤU HÌNH CON TRỎ HÀM NGẮT USB-CAN DONGLE (can1_isr.xml -> tisr_pc[20])]
   • Cấu hình nguồn can1_isr.xml (as/release/download/stm32f107vc/Src/can1_isr.xml: L5):
     <ISR Name='CAN1_RX0_IRQHandler' Vector='20' Application="OsDefaultApp"/>
   • Khi cấu hình bật USB_CAN/SCAN, GenOS.py sinh tisr_pc[20] = ISR_ADDR(CAN1_RX0_IRQHandler) (trên bản build 'CAN' chuẩn hiện tại ở Os_Cfg.c:L1048, tisr_pc[20] là ISR_ADDR(Can_1_RxIsr)).
   • Lệnh tisr_pc[20]() gián tiếp gọi hàm CAN1_RX0_IRQHandler.
        │
        ▼
6. [HÀM XỬ LÝ NGẮT TRUNG GIAN GỌI HAL DRIVER]
   • Mã nguồn stm32f1xx_it.c (as/release/download/stm32f107vc/Src/stm32f1xx_it.c: L214-L223):
     void CAN1_RX0_IRQHandler(void)
     {
       HAL_CAN_IRQHandler(&hcan1);
       NVIC_ClearPendingIRQ(CAN1_RX0_IRQn);
     }
        │
        ▼
7. [HAL CAN IRQ HANDLER: KIỂM TRA CỜ FIFO0 & GỌI HÀM NHẬN DỮ LIỆU]
   • Mã nguồn stm32f1xx_hal_can.c (as/release/download/stm32f107vc/Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_can.c: L1279-L1286):
     tmp1 = __HAL_CAN_MSG_PENDING(hcan, CAN_FIFO0);
     tmp2 = __HAL_CAN_GET_IT_SOURCE(hcan, CAN_IT_FMP0);
     /* Check End of reception flag for FIFO0 */
     if((tmp1 != 0U) && tmp2)
     {
       /* Call receive function */
       CAN_Receive_IT(hcan, CAN_FIFO0);
     }
        │
        ▼
8. [ĐỌC THANH GHI PHẦN CỨNG FIFO0 MAILBOX & GIẢI PHÓNG BỘ ĐỆM]
   • Mã nguồn stm32f1xx_hal_can.c (as/release/download/stm32f107vc/Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_can.c: L1584, L1593, L1599, L1611, L1680-L1684):
     pRxMsg->StdId = 0x000007FFU & (hcan->Instance->sFIFOMailBox[FIFONumber].RIR >> 21U);
     pRxMsg->DLC = (uint8_t)0x0FU & hcan->Instance->sFIFOMailBox[FIFONumber].RDTR;
     pRxMsg->Data[0] = (uint8_t)0xFFU & hcan->Instance->sFIFOMailBox[FIFONumber].RDLR;
     __HAL_CAN_FIFO_RELEASE(hcan, CAN_FIFO0);
     HAL_CAN_RxCpltCallback(hcan);
     return HAL_OK;
        │
        ▼
9. [XỬ LÝ DỮ LIỆU TIẾP NHẬN TẠI APPLICATION GATEWAY CALLBACK]
   • Mã nguồn usbd_cdc_if.c (as/release/download/stm32f107vc/Src/usbd_cdc_if.c: L492-L546):
     pdu.busid = 1;
     SETSCANID(pdu.canid, pRxMsg->StdId);
     pdu.dlc = pRxMsg->DLC;
     memcpy(pdu.data, pRxMsg->Data, pRxMsg->DLC);
     r = RB_PUSH(canout, &pdu, sizeof(pdu));
     Dio_WriteChannel(LED_CANRTX,STD_HIGH);
   • Tác động quan sát được (Observed Effect):
     - Gói tin CAN nhận từ mạng vật lý được nạp vào bộ đệm vòng `canout` và kích hoạt LED báo hiệu (`LED_CANRTX`).
     - Dữ liệu trong `canout` sau đó được tác vụ nền `CDC_MainFunction()` (usbd_cdc_if.c: L425) thăm dò
       qua `RB_POLL(canout, &pdu)` và gọi `CDC_Transmit_FS()` để truyền qua cổng USB lên máy tính PC (SavvyCAN).
     - Kiểm chứng trạng thái OS: Chuỗi ngắt CAN phần cứng này của `board.stm32f107vc` đóng vai trò ngoại vi Gateway,
       KHÔNG gọi các dịch vụ OS (`SetEvent`, `ActivateTask`). Do đó `ReadyVar` không thay đổi trong ngắt này.
        │
        ▼
─── [CONTEXT: ExitISR (TCL_ISR2 -> TCL_TASK) | Kiểm tra ReadyVar vs RunningVar (l_nopreempt)] ──
10. [CALL STACK QUAY LUI VỀ LỆNH HỢP NGỮ CUỐI CỦA KNL_ISR_PROCESS]
    • Chuỗi hàm C trả về lần lượt theo Call Stack:
      HAL_CAN_RxCpltCallback ──► CAN_Receive_IT ──► HAL_CAN_IRQHandler ──►
      CAN1_RX0_IRQHandler ──► knl_isr_handler ──► Quay về lệnh hợp ngữ cuối trong portableS.S (L239-L240):
      bl knl_isr_handler
      b  ExitISR
        │
        ▼
11. [EXITISR PHỤC HỒI NGỮ CẢNH & KIỂM TRA LẬP LỊCH PREEMPTION]
    • Mã nguồn portableS.S (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S: L173-L215):
      ExitISR:
      	cpsid   i
      	pop    {r3}
      	ldr     r1, = CallLevel
      	str     r3, [r1]
      	...
      	ldr     r1, = ReadyVar
      	ldr     r1, [r1]
      	cmp     r0, r1
      	beq     l_nopreempt
      	ldrb    r2, [r1, #8]  /* priority of ReadyVar */
      	ldrb    r3, [r0, #8]  /* priority of RunningVar */
      	cmp     r3, r2
      	bge     l_nopreempt
      	bl      Sched_Preempt
      	b       knl_start_dispatch
      l_nopreempt:
      	b       knl_start_dispatch_from_isr
    • Phân tích rẽ nhánh thực tế tại ExitISR:
      - Trong chuỗi ngắt CAN Gateway hiện tại của board: Do không có hàm OS API nào đánh thức Task mới,
        `ReadyVar` vẫn trỏ vào Task đang chạy trước đó. Lệnh `cmp r3, r2` dẫn tới rẽ nhánh `bge l_nopreempt`,
        CPU khôi phục ngữ cảnh và tiếp tục thực thi Task cũ mà không xảy ra cướp quyền.
      - Đối với trường hợp ngắt có kích hoạt OS API (như driver MCAL nguyên bản gọi `SetEvent`):
        Nếu Task được đánh thức có độ ưu tiên cao hơn, `r3 < r2` -> thực thi `bl Sched_Preempt`
        và chuyển sang `knl_start_dispatch` để trao quyền CPU ngay lập tức cho Task mới.
        │
        ▼
─── [CONTEXT: Task nền -> CDC_MainFunction() | Thăm dò RB_POLL(canout) gửi USB lên PC] ────────────
12. [TASK ĐƯỢC PHỤC HỒI HOẶC ĐƯỢC CẤP CPU TIẾP TỤC THỰC THI]
    • Lệnh `knl_start_dispatch` (hoặc `l_nopreempt`) khôi phục {r4-r11} và thực hiện `bx lr` để trả CPU về Task.
```

---

#### 🔬 Đối Chiếu Pháp Y: 2 Kiến Trúc Tiếp Nhận Dữ Liệu CAN Trong Codebase (`USB-CAN Gateway` vs `Native MCAL Driver`)

Nhằm minh định tuyệt đối giữa mã nguồn ứng dụng thực tế trên board và kiến trúc AUTOSAR chuẩn:

```mermaid
graph TD
    subgraph ModelA["Mô hình A: Bản Build Thực Tế board.stm32f107vc (USB-CAN Gateway / Dongle)"]
        A1["CAN Physical Bus"] -->|IRQ 20| A2["CAN1_RX0_IRQHandler"]
        A2 --> A3["HAL_CAN_IRQHandler"]
        A3 --> A4["CAN_Receive_IT"]
        A4 --> A5["HAL_CAN_RxCpltCallback"]
        A5 -->|RB_PUSH| A6["Hàng đợi canout"]
        A6 -->|CDC_MainFunction| A7["USB CDC Transmit -> Máy tính PC (SavvyCAN)"]
        
        B1["Máy tính PC (Mô phỏng)"] -->|USB CDC Receive| B2["CDC_Receive_FS"]
        B2 -->|RB_PUSH| B3["Hàng đợi canin"]
        B3 -->|Can_MainFunction_Read| B4["CanIf_RxIndication"]
        B4 --> B5["CanIf_OsekNmUserRxIndication"]
        B5 --> B6["SetEvent(TASK_ID_TaskNmInd)"]
    end

    subgraph ModelB["Mô hình B: Driver AUTOSAR MCAL Chuẩn Truyền Thống (arch/stm32f1/mcal/Can.c)"]
        C1["CAN Physical Bus"] -->|IRQ 20| C2["Can_1_RxIsr (tisr_pc[20])"]
        C2 --> C3["Can_RxIsr(CAN_CTRL_1)"]
        C3 -->|CAN_Receive| C4["CanIf_RxIndication (Top-Half)"]
        C4 --> C5["CanIf_OsekNmUserRxIndication"]
        C5 --> C6["SetEvent(TASK_ID_TaskNmInd)"]
        C6 -->|ExitISR| C7["Preemption: Sched_Preempt -> TaskNmInd nhận CPU ngay lập tức"]
    end

    style ModelA fill:#f9f9f9,stroke:#333,stroke-width:1px
    style ModelB fill:#eef9ff,stroke:#0066cc,stroke-width:2px
```

1. **Bản chất của 2 hàng đợi `canin` và `canout` trong `board.stm32f107vc`:**
   - **Cấu hình biên dịch:** File [`as/com/as.application/board.stm32f107vc/SConscript: L10-L18`](../../as/com/as.application/board.stm32f107vc/SConscript#L10-L18) nạp 2 module `'SCAN'` (Serial CAN) và `'USB_CAN'`. Board được thiết kế hoạt động như một USB-CAN Dongle.
   - **Tuyến `canout` (Physical CAN $\rightarrow$ PC):** Ngắt phần cứng `CAN1_RX0_IRQHandler` thu thập frame từ bus vật lý và đẩy vào `canout` ([`usbd_cdc_if.c: L532`](../../as/release/download/stm32f107vc/Src/usbd_cdc_if.c#L532)). Tác vụ nền USB `CDC_MainFunction()` ([`usbd_cdc_if.c: L425`](../../as/release/download/stm32f107vc/Src/usbd_cdc_if.c#L425)) đọc `canout` và gửi lên PC qua USB CDC. Tuyến này phục vụ việc bắt gói tin (CAN Sniffer) cho các phần mềm chẩn đoán trên máy tính.
   - **Tuyến `canin` (PC $\rightarrow$ AUTOSAR ComStack):** Khi người dùng gửi frame CAN ảo từ PC xuống board qua cổng USB CDC, hàm `CDC_Receive_FS()` ([`usbd_cdc_if.c: L358`](../../as/release/download/stm32f107vc/Src/usbd_cdc_if.c#L358)) đẩy dữ liệu vào `canin`. Định kỳ, hàm `Can_MainFunction_Read()` ([`SCan.c: L158-L174`](../../as/com/as.infrastructure/arch/common/mcal/SCan.c#L158-L174)) lấy dữ liệu từ `canin` và kích hoạt `CanIf_RxIndication()`, đưa frame lên tầng ComStack (`OsekNm`) và gọi `SetEvent(TASK_ID_TaskNmInd)`.
   - **Minh định quan hệ:** Tuyến ngắt CAN phần cứng (IRQ 20) và tuyến đọc `canin` là hai tuyến xử lý **độc lập và phân ly hoàn toàn** trong kiến trúc Gateway. Ngắt CAN phần cứng chỉ đẩy vào `canout`, không ghi và không đọc `canin`.

2. **Sự khác biệt với Driver AUTOSAR MCAL Nguyên Bản (`arch/stm32f1/mcal/Can.c`):**
   - Trong kiến trúc AUTOSAR MCAL thuần túy (khi kích hoạt module `'CAN'` và nạp `isr_can.xml`), hàm xử lý ngắt là `Can_1_RxIsr()` ([`Can.c: L222, L308-L355`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L308)).
   - `Can_RxIsr()` không thông qua USB, không thông qua ringbuffer trung gian `canout`/`canin`, mà đọc thanh ghi phần cứng `CAN_Receive()` và gọi trực tiếp `CanIf_RxIndication()` ngay trong ngữ cảnh ngắt (Top-Half).
   - Tiếp đó, `CanIf_OsekNmUserRxIndication()` gọi `SetEvent(TASK_ID_TaskNmInd, EventNmNormal)`. Lời gọi này đánh thức Task nhận tin và khiến hàm `ExitISR` thực hiện lập lịch cướp quyền (`Sched_Preempt`) ngay tại điểm kết thúc ngắt.

> 💡 **Xem tiếp luồng ComStack chuẩn truyền thống từ Hardware đến Tầng Ứng dụng:**  
> Nhằm tránh trùng lặp nội dung giữa các chuyên đề và đảm bảo tính phân định module chuẩn mực của AUTOSAR, toàn bộ chuỗi gọi hàm chi tiết từ chân chip vật lý qua MCAL `Can_RxIsr` ──► `CanIf_RxIndication` ──► `PduR` ──► `Com_RxIndication` ──► Application SWC táp-lô (`Swc_Gauge`) và OSEK NM (`TaskNmInd`) được trình bày chuyên sâu tại [Chuyên Đề 03: Communication Stack & CAN Protocol (Mục 4.3)](./03_Communication_Stack_And_CAN_Protocol.md#43--case-study-chuyên-sâu-chuỗi-gọi-hàm-thực-tế-trong-codebase-cho-luồng-nhận-tín-hiệu-chuẩn-truyền-thống-hardware-mcal-canif-pdur-com-swc-gauge).

---

#### 📊 Bảng So Sánh Chi Tiết Cơ Chế Thực Thi Mã Nguồn:

| Tiêu Chí Kỹ Thuật | ISR Category 1 (Direct Vector / `hard_fault_handler` & Peripheral Cat 1) | ISR Category 2 (`knl_isr_process` $\rightarrow$ `Can_RxIsr`) |
| :--- | :--- | :--- |
| **Bảng Vector Ngắt (`startup.S`)** | Trỏ trực tiếp đến địa chỉ hàm C MCAL. | Trỏ vào nhãn OS Wrapper `knl_isr_process`. |
| **Thao Tác Stack** | Tận dụng Stack hiện tại của CPU. | Tự động đổi con trỏ SP sang `knl_system_stack_top`. |
| **Lưu Trữ Ngữ Cảnh (Context Save)** | Chỉ 8 thanh ghi do phần cứng Cortex-M tự lưu. | Lưu bổ sung `{r4-r11}` vào `RunningVar` qua `EnterISR`. |
| **Trạng Thái `CallLevel`** | Giữ nguyên mức trước đó (Không đổi). | Thiết lập `CallLevel = TCL_ISR2` (2). |
| **Khả Năng Gọi OS API** | ❌ **Bị cấm 100%** (Gây hỏng trạng thái nhân OS). | ✅ **Được phép gọi**: `SetEvent()`, `ActivateTask()`. |
| **Điểm Preemption (Cướp Quyền)** | Không có. Luôn quay lại lệnh bị ngắt ban đầu. | Thực hiện ngay trong `ExitISR` nếu `ReadyVar > RunningVar`. |
| **Độ Trễ Phản Hồi (Latency)** | Cực nhỏ ($< 100\text{ ns}$ / 12 chu kỳ lệnh). | $\approx 1\ \mu\text{s}$ (Do chi phí push/pop thanh ghi và scheduler). |

---

## 6. Cơ Chế Định Thời: Counter, Alarm & Schedule Table


✅ **Best Practice: Ví dụ WaitEvent() bắt buộc có bảo vệ Timeout (Watchdog nội bộ)**

Trong lập trình ô tô an toàn (ISO 26262), **không bao giờ WaitEvent vĩnh viễn**. Nếu ngoại vi hỏng (ví dụ đứt dây CAN), Task sẽ bị kẹt mãi mãi (Deadlock). Ta dùng Alarm làm Timeout Watchdog.

```c
TASK(Wait_CAN_With_Timeout) {
    // Đặt Alarm 100 Ticks (ví dụ 100ms), nếu hết giờ Alarm sẽ SetEvent(TIMEOUT_EVENT)
    SetRelAlarm(Alarm_Timeout, 100, 0); 
    
    // Chờ 1 trong 2 sự kiện: Có CAN RX Event hoặc Timeout Event
    WaitEvent(CAN_RX_EVENT | TIMEOUT_EVENT); 
    
    EventMaskType events;
    GetEvent(Wait_CAN_With_Timeout, &events);
    ClearEvent(CAN_RX_EVENT | TIMEOUT_EVENT);
    
    if (events & CAN_RX_EVENT) {
        CancelAlarm(Alarm_Timeout); // Hủy báo thức vì đã nhận được thư an toàn
        Process_CAN_Data();
    } else if (events & TIMEOUT_EVENT) {
        Report_Error("CRITICAL: CAN Reception Timeout, Cable Broken?");
        Go_To_Safe_State();
    }
}
```

### NÂNG CAO
**Tại sao phải dùng Schedule Table thay vì mảng các Alarm?**
Trong các hệ thống phức tạp (Vd: Engine Control Unit), có hàng trăm tác vụ cần kích hoạt (Ví dụ Task 1ms, Task 5ms, Task 10ms). Nếu dùng Alarm, OS phải duyệt một Array tuyến tính tất cả các Alarm trong mỗi Timer Tick $\rightarrow$ Tốn hàng nghìn CPU Cycles $\rightarrow$ Jitter thời gian cao.
**Schedule Table** biên dịch trước (Pre-calculate) toàn bộ lịch trình kích hoạt tác vụ (Activation Schedule) thành các *Expiry Points* (Mốc sự kiện) theo cơ chế Offset. Quan trọng hơn, Schedule Table hỗ trợ **Explicit Synchronization** (Đồng bộ thời gian chuẩn) với Global Time Master qua mạng FlexRay hoặc Automotive Ethernet (gọi qua API `SyncScheduleTable()`).

---

## 7. Hệ Thống Hàm Hook Quản Trị Trạng Thái (Hook Routines) & Cơ Chế Giám Sát Nhân Hệ Điều Hành

> **Tiêu chuẩn tham chiếu:** OSEK/VDX Operating System Specification Release 2.2.3 (Mục 11 — Hook routines), AUTOSAR OS SWS Release 4.x (`[SWS_Os_00092]`, `[SWS_Os_00093]`, `[SWS_Os_00494]`).  
> **Mã nguồn lõi đối chiếu:**  
> - Header nội bộ & Macro Wrapper: [`as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h: L57-L209`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L57-L209)  
> - Điểm bẫy Assembly ARM Cortex-M: [`as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S: L82-L121`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S#L82-L121)  
> - Chu kỳ Boot & Shutdown: [`as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c: L183-L218`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L183-L218)  
> - Bóc tách tham số lỗi: [`as/com/as.infrastructure/system/kernel/askar/include/kernel.h: L94-L176`](../../as/com/as.infrastructure/system/kernel/askar/include/kernel.h#L94-L176)  
> - File cấu hình & Ứng dụng: [`as/com/as.application/common/autosar.arxml: L5`](../../as/com/as.application/common/autosar.arxml#L5) & [`as/release/ascore/app/app.c: L418-L478`](../../as/release/ascore/app/app.c#L418-L478)

---

### 7.1 📖 Bức Tranh Toàn Cảnh: Vòng Đời & Bản Chất Kỹ Nghệ Của OS Hooks

#### 1. Định nghĩa chuẩn mực OSEK / AUTOSAR
Trong hệ điều hành thời gian thực ô tô, **Hook Routines** là các hàm callback do người dùng cài đặt (User-defined functions) nhưng quyền kiểm soát và kích hoạt hoàn toàn thuộc về nhân Kernel tại các thời điểm chuyển dịch trạng thái quyết định của hệ thống.

Không giống như các hàm Application Task hay ISR chạy nhằm xử lý nghiệp vụ, Hook Routines đóng vai trò là **hạ tầng giám sát & phòng vệ (Instrumentation, Diagnostics & Safety Guard Layer)**:
- Cho phép mã ứng dụng can thiệp vào các biến cố trọng đại của vi điều khiển mà **không cần sửa đổi mã nguồn đóng kín của Kernel**.
- Chạy ở mức đặc quyền cao (Kernel Privilege Level), ngắt thường xuyên bị khóa tạm thời (`Irq_Save`) nhằm bảo toàn tính tất định và nguyên tử (Atomic Execution).
- Nếu không được cấu hình trong XML/ARXML, các macro Hook sẽ biên dịch thành rỗng (Empty macro), đạt mức **0% CPU Overhead và 0 bytes ROM Footprint**.

> [!IMPORTANT]
> **Bản Chất Cốt Lõi Về Phân Định Trách Nhiệm Kiến Trúc (Core Architectural Division of Responsibility):**
> 
> Một ngộ nhận rất phổ biến của kỹ sư nhúng là nghĩ rằng *"mã nguồn Kernel do Tool tự động sinh ra nên không được sửa, và Tool sinh ra các Hook để lập trình viên chèn code"*. Thực tế kỹ nghệ xe hơi (Vector MICROSAR, ETAS RTA-OS, EB tresos) hoàn toàn khác biệt:
> 
> 1. **Mã nguồn Kernel là Tĩnh và Đóng kín (Frozen / Pre-compiled ASIL-D IP):**  
>    Kernel **TUYỆT ĐỐI KHÔNG do Tool sinh ra**. Toàn bộ mã nguồn nhân ([`kernel.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c), [`task.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/task.c)) và hợp ngữ chuyển ngữ cảnh ([`portableS.S`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S)) là tài sản trí tuệ tĩnh đã được kiểm định và cấp chứng nhận an toàn chức năng quốc tế (ISO 26262 ASIL-D SEooC). Nếu kỹ sư tự ý sửa đổi dù chỉ một dòng mã trong Kernel, toàn bộ chứng chỉ an toàn của ECU sẽ bị vô hiệu hóa (TÜV SÜD audit fail). Nhiều hãng thương mại thậm chí chỉ cung cấp Kernel dưới dạng file thư viện nhị phân đóng gói sẵn (`Os.a` / `Os.lib`).
> 
> 2. **Kernel Đã Đặt Sẵn Điểm Bẫy Gọi (Strategic Hard-coded Call-sites):**  
>    Tất cả các điểm kích hoạt Hook đều do các kiến trúc sư OS **tính toán và mã hóa cứng tại các "tử huyệt" nhạy cảm nhất** của vi điều khiển (hợp ngữ nạp/nhả thanh ghi CPU, chu trình boot `StartOS`, chu trình tắt máy khẩn cấp `ShutdownOS`, bẫy lỗi API).  
>    👉 **Kỹ sư nhúng KHÔNG CẦN và KHÔNG ĐƯỢC PHÉP tự chọn thời điểm hay vị trí để gọi Hook.**
> 
> 3. **Trách Nhiệm Duy Nhất Của Kỹ Sư Nhúng: Định Nghĩa Thân Hàm (Implement Function Body):**  
>    Kỹ sư chỉ việc:  
>    - **Bật công tắc (Configure):** Bật các macro `OS_USE_*_HOOK` (giá trị `TRUE`) trong tool cấu hình (tool chỉ sinh ra file header `#define OS_USE_*_HOOK` trong `Os_Cfg.h` để mở cổng biên dịch).  
>    - **Viết thân hàm (Define):** Cài đặt thân hàm C thực tế trong file ứng dụng (như [`app.c`](../../as/release/ascore/app/app.c#L657)).  
> 
> 4. **Nguyên Lý Open-Closed (SOLID) & Liên Kết Tầng Linker (Linker-level Binding):**  
>    Bên trong Kernel đã đóng kín, OS chỉ khai báo nguyên mẫu ngoài:  
>    ```c
>    /* Nằm trong mã nguồn bất biến của Kernel */
>    #if defined(OS_USE_PRETASK_HOOK)
>        extern void PreTaskHook(void);
>        PreTaskHook(); /* Điểm bẫy gọi cố định */
>    #endif
>    ```  
>    Khi biên dịch ra file nhị phân (`.elf`/`.hex`), **Linker** sẽ tự động khớp lời gọi hàm cố định từ thư viện Kernel vào thân hàm mà bạn tự viết trong `app.c`. Cơ chế này cho phép bạn nhúng sâu mã nghiệp vụ xe hơi vào tận lõi CPU mà **không cần chạm một ngón tay vào mã nguồn đóng kín của Kernel**, bảo toàn nguyên vẹn 100% chứng chỉ an toàn ASIL-D.
>

#### 2. 📊 Bảng Mô Tả Chi Tiết Thời Điểm Khởi Tạo & Chức Năng Của Từng Hook

Bảng tổng hợp dưới đây mô tả chính xác bằng lời thời điểm kích hoạt, nhiệm vụ kỹ nghệ thực tế và các quy tắc an toàn bắt buộc của 5 hàm Hook tiêu chuẩn (kèm Hook mở rộng AUTOSAR):

| Tên Hàm Hook & Prototype | Thời Điểm Kích Hoạt Chính Xác (Mô Tả Bằng Lời) | Chức Năng & Nhiệm Vụ Kỹ Nghệ Cốt Lõi | Mức Gọi (`CallLevel`) & Quy Tắc Cấm Kỵ |
| :--- | :--- | :--- | :--- |
| **`StartupHook(void)`** | Được Kernel tự động gọi trong chu trình `StartOS()`, **ngay sau khi** toàn bộ cấu trúc dữ liệu nội bộ của hệ điều hành (Port, Task, Resource, Counter, Alarm) đã hoàn tất khởi tạo, nhưng **ngay trước khi** Scheduler chọn và kích hoạt Task đầu tiên (`Sched_GetReady()` & `Os_PortStartFirstDispatch()`). | • Khởi tạo các driver ngoại vi phần cứng tầng MCAL (Port, Dio, Spi, Can).<br>• Gieo mầm kiểm tra an toàn bộ nhớ (**Stack Watermark** `0xDEADBEEFU` tại `pStack[0]`) cho tất cả các Task theo chuẩn ASIL-D.<br>• Khởi tạo biến toàn cục trạng thái hệ thống trước giờ G. | **`TCL_STARTUP (0x10)`**<br>• Ngắt bị khóa tạm thời (`Irq_Save`).<br>❌ **CẤM TUYỆT ĐỐI:** Không được gọi API gây điều phối Scheduler (`ActivateTask`, `WaitEvent`, `Schedule`) vì Scheduler chưa chính thức chạy. |
| **`PreTaskHook(void)`** | Được Kernel gọi trong đường ống hợp ngữ điều phối (`knl_start_dispatch`), **ngay trước khoảnh khắc một Task bước vào trạng thái `RUNNING`** (sau khi Scheduler đã chọn xong Task, nhưng trước khi nạp con trỏ Stack Pointer `SP` và nhảy lệnh `bx r1` vào thân Task). | • Lấy ID Task chuẩn bị chạy qua `GetTaskID()`.<br>• Đọc Hardware Timer (GPT Timer) để ghi nhận Timestamp bắt đầu thực thi ($T_{\text{start}}$), phục vụ đo tải CPU (CPU Load Profiling).<br>• Bắn tín hiệu Instrumentation sang công cụ đo kiểm thời gian thực (Tracealyzer / Vector CANoe). | **`TCL_PREPOST (0x08)`**<br>• Đang thực thi trong ngữ cảnh chuyển giao thanh ghi CPU.<br>❌ **CẤM TUYỆT ĐỐI:** Không gọi API chặn hoặc gây lập lịch (`WaitEvent`, `TerminateTask`, `GetResource`) vì sẽ phá hủy đường ống nạp ngữ cảnh CPU. |
| **`PostTaskHook(void)`** | Được Kernel gọi **ngay khi một Task rời khỏi trạng thái `RUNNING`**, rơi vào 1 trong 3 tình huống:<br>1. Task tự nguyện kết thúc bằng lệnh `TerminateTask()` / `ChainTask()` (gọi từ C).<br>2. Task tự nguyện đi ngủ (`WaitEvent()`) hoặc nhường CPU (`Schedule()`) qua ngoại lệ ngắt mềm PendSV (gọi từ Assembly `knl_dispatch_entry`).<br>3. Task đang chạy bị ngắt phần cứng ISR Category 2 chèn ngang (gọi từ Assembly `EnterISR`). | • **Bảo vệ an toàn bộ nhớ ASIL-D (Task 2.7):** Soi ô nhớ đáy Stack của Task vừa rời CPU (`stack_bottom[0]` còn giữ giá trị `0xDEADBEEFU` hay không). Nếu sai khác $\rightarrow$ phát hiện ngay lỗi tràn ngăn xếp (Stack Overflow) và chuyển về Safe State bằng `ShutdownOS(E_OS_SYS_STACK)`.<br>• **Đo tải CPU:** Tính thời gian chiếm dụng CPU $\Delta t = T_{\text{end}} - T_{\text{start}}$, cộng dồn để chứng minh CPU Load không vượt quá 80%. | **`TCL_PREPOST (0x08)`**<br>• Chạy khi ngữ cảnh Task cũ vừa được đóng gói lên Stack.<br>❌ **CẤM TUYỆT ĐỐI:** Không gọi các API làm thay đổi trạng thái điều phối của Scheduler (`ActivateTask`, `WaitEvent`, `Schedule`). |
| **`ErrorHook(StatusType Error)`** | Được hệ điều hành tự động kích hoạt **ngay lập tức khi bất kỳ API nào của OS trả về mã lỗi khác `E_OK`** (vd: truyền sai TaskID, vi phạm Calling Level, vượt quá giới hạn kích hoạt `E_OS_LIMIT`...). | • Trích xuất ID dịch vụ gây lỗi qua macro `OSErrorGetServiceId()` và các tham số truyền vào qua `OSError_<API>_<Param>()`.<br>• Chuyển tiếp mã lỗi sang phân hệ **DET (Default Error Tracer)** chuẩn AUTOSAR qua `Det_ReportError(MODULE_ID_OS, 0, service_id, Error)`.<br>• Quyết định dừng hệ thống khẩn cấp (`ShutdownOS`) nếu gặp lỗi nghiêm trọng vi phạm ngữ cảnh gọi (`E_OS_CALLEVEL`). | **`TCL_ERROR (0x04)`**<br>• Có cơ chế chống đệ quy vô hạn (Kernel tự động chặn không gọi lồng `ErrorHook` lần 2 nếu trong Hook xảy ra lỗi).<br>❌ **CẤM TUYỆT ĐỐI:** Không gọi các API gây block hoặc deadlock hệ thống. |
| **`ShutdownHook(StatusType Error)`** | Được hệ điều hành gọi khi ứng dụng hoặc Kernel chủ động yêu cầu dừng hệ thống qua lệnh `ShutdownOS(StatusType Error)` (do phát hiện lỗi chí mạng về an toàn chức năng, hoặc nhận tín hiệu tắt khóa điện xe Ignition OFF). | • **Thực thi Fail-Safe State (ISO 26262 ASIL-D):** Đưa cơ cấu chấp hành (Inverter động cơ, van phanh thủy lực, relay nguồn pin cao áp) về trạng thái an toàn ngắt mạch.<br>• Yêu cầu Flash/EEPROM hoàn tất ghi khẩn cấp các biến chẩn đoán, mã lỗi DTC cuối cùng trước khi mất nguồn.<br>• Chuyển chip thu phát mạng (CAN/LIN Transceivers) sang Sleep Mode. | **`TCL_SHUTDOWN (0x20)`**<br>• Thao tác một chiều (One-way): Sau khi Hook chạy xong, Kernel sẽ khóa ngắt vĩnh viễn (`Irq_Disable()`) và treo CPU trong `while(1)`.<br>❌ **CẤM TUYỆT ĐỐI:** Không gọi API kích hoạt Task hay Alarm mới. |
| **`ProtectionHook(StatusType Fatalerror)`** *(AUTOSAR OS Mở Rộng — SC2/3/4)* | Được Kernel kích hoạt khi phần cứng MPU phát hiện vi phạm phân vùng bộ nhớ (Memory Access Violation), hoặc Timer phần cứng phát hiện Task chạy quá thời gian cam kết (Execution Time Budget Exceeded / Task Lock Time Limit). | • Trả về hành động xử lý an toàn theo chuẩn AUTOSAR: `PRO_TERMINATETASKISR` (tiêu diệt task vi phạm), `PRO_TERMINATEAPPL` (tiêu diệt OS-Application vi phạm), hoặc `PRO_SHUTDOWN` (dừng toàn bộ ECU). | **`TCL_PROTECTION`**<br>• Chạy ở mức đặc quyền tối cao của Microkernel.<br>❌ **CẤM TUYỆT ĐỐI:** Không gọi các API thông thường của OS. |

> ⚠️ **Làm Rõ Ngộ Nhận Kiến Trúc (Critical Misconception Clarification):**  
> *"Có phải hầu hết các Hook đã được Toolchain tự động sinh ra (Generated), và kỹ sư chỉ cần viết ErrorHook hoặc Custom Hook?"*  
> **Hoàn toàn KHÔNG!** Trong thực tế kỹ nghệ xe hơi:  
> 1. **Cái gì được Toolchain tự động sinh ra (Generated Code):** Duy nhất file header cấu hình `Os_Cfg.h` chứa các macro bật tính năng (`#define OS_USE_STARTUP_HOOK`, `#define OS_USE_POSTTASK_HOOK`...). Toolchain **tuyệt đối không bao giờ sinh mã thân hàm `.c`** cho bất kỳ Hook nào.  
> 2. **Cái gì do Kernel cung cấp sẵn (Kernel Infrastructure):** Nhân OS chỉ cung cấp các điểm bẫy gọi (Call-sites trong C và Assembly) cùng cơ chế bảo vệ `CallLevel`.  
> 3. **Trách nhiệm của Kỹ sư Nhúng (100% Hand-written):** Thân hàm của **TẤT CẢ 5 HÀM HOOK TIÊU CHUẨN** (`StartupHook`, `PreTaskHook`, `PostTaskHook`, `ErrorHook`, `ShutdownHook`) **bắt buộc kỹ sư phải tự tay viết mã C trong file ứng dụng (như `app.c`)**.  
>    *(Sở dĩ bạn thấy chúng có sẵn trong `ascore/app/app.c` là vì tác giả đã đặt sẵn các khung rỗng (Skeleton / Dummy Stubs) để code mẫu có thể biên dịch mà không bị lỗi Linker `undefined reference`).*  
>    Bởi vì logic an toàn (ngắt rơ-le pin cao áp, đo tải CPU bằng GPT, soi Watermark đáy Stack ASIL-D, ghi hộp đen NVRAM) phụ thuộc hoàn toàn vào phần cứng và nghiệp vụ cụ thể của từng dòng xe, không một công cụ tự động nào có thể sinh mã thay con người.

---

#### 3. Chuỗi Gọi Hàm Function-Call-Function: Vòng Đời Kích Hoạt Của 5 Hook Tiêu Chuẩn

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: VÒNG ĐỜI 5 OS HOOK TIÊU CHUẨN (STARTUP / PRE-POST TASK / ERROR / SHUTDOWN) │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ CALLLEVEL / CONTEXT          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI NGỮ CẢNH                              │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TCL_STARTUP (Pre-OS Boot)    │ StartOS() -> OSStartupHook() -> StartupHook() (app.c:L81)         │
│   [Giai đoạn 1 — Boot]       │   └─► Gieo Stack Watermark & init phần cứng sớm                   │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TCL_PREPOST (PendSV Dispatch)│ TerminateTask() / WaitEvent() / Schedule() -> PendSV_Handler      │
│   [Giai đoạn 2 — Switch]     │   ├─► OSPostTaskHook() -> PostTaskHook() (đo tải CPU / Stack cũ)  │
│                              │   └─► Đổi RunningVar = ReadyVar -> OSPreTaskHook() -> PreTaskHook │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TCL_ERROR (OS API Fail)      │ ActivateTask()/... lỗi (ercd != E_OK) -> OSErrorOne()             │
│   [Giai đoạn 3 — Error]      │   └─► ErrorHook(ercd) -> DET / DEM DTC / Blackbox / Safe State    │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TCL_SHUTDOWN (Fatal / Off)   │ ShutdownOS(Error) -> OSShutdownHook() -> ShutdownHook(Error)      │
│   [Giai đoạn 4 — Shutdown]   │   └─► Ngắt chấp hành, Irq_Disable(), while(1); Safe State ✔       │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi thực thi thực tế 100% trong mã nguồn C và Hợp ngữ Assembly của nhân hệ điều hành `askar`, thể hiện chính xác cách 5 hàm Hook được triệu hồi qua 4 giai đoạn vòng đời của ECU:

```
====================================================================================================
[GIAI ĐOẠN 1: BOOT ECU & KHỞI TẠO HỆ ĐIỀU HÀNH ──► KÍCH HOẠT STARTUPHOOK]
====================================================================================================
─── [CONTEXT: Pre-OS Boot (StartOS) -> CallLevel = TCL_STARTUP (0x10)] ─────────────────────────────
main() / EcuM_Init()
   │
   ▼
StartOS(Mode)  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c: L183)
   ├── Irq_Disable()
   ├── Os_MiscInit()
   ├── Os_PortInit()
   ├── Os_TaskInit(Mode)
   ├── Os_ResourceInit()
   ├── Os_CounterInit()
   ├── Os_AlarmInit(Mode)
   │
   ├──► OSStartupHook()  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h: L151)
   │       ├── Irq_Save(mask)
   │       ├── CallLevel = TCL_STARTUP (0x10)
   │       │
   │       ├──► StartupHook()  (as/release/ascore/app/app.c: L81-L150)
   │       │       └── Thực tế trong `ascore`: log khởi động, `KSM` / test init (trên ECU thương mại, kỹ sư có thể gắn thêm khởi tạo Stack Watermark hoặc ngoại vi sớm tại đây)
   │       │
   │       ├── CallLevel = savedLevel
   │       └── Irq_Restore(mask)
   │
   ├── Sched_GetReady()
   └── Os_PortStartFirstDispatch()  ──► Bắt đầu chuyển giao sang Task đầu tiên

────────────────────────────────────────────────────────────────────────────────────────────────────
[GIAI ĐOẠN 2: CHUYỂN NGỮ CẢNH ĐIỀU PHỐI TÁC VỤ ──► KÍCH HOẠT PRETASKHOOK & POSTTASKHOOK]
────────────────────────────────────────────────────────────────────────────────────────────────────
─── [CONTEXT: Task / PendSV Exception 14 -> CallLevel = TCL_PREPOST (0x08)] ────────────────────────
Có 2 luồng chuyển ngữ cảnh từ tầng C xuống Hợp ngữ Assembly thông qua CẦU NỐI NGẮT PHẦN CỨNG PENDSV:

▶ LUỒNG 2A: Task Kết Thúc Bằng TerminateTask() (as/com/as.infrastructure/system/kernel/askar/kernel/task.c: L246)
TerminateTask()
   ├── RunningVar->state = SUSPENDED;           (Chuyển trạng thái Task cũ thành SUSPENDED)
   ├── Sched_GetReady();                        (Scheduler chọn Task sẵn sàng có độ ưu tiên cao nhất)
   │
   ├──► OSPostTaskHook()                        (task.c: L280 ──► Gọi PostTaskHook cho Task vừa kết thúc)
   │       └── PostTaskHook()                   (app.c: L755-L762 — gọi `GetTaskID` & `Trace_PerfStop` nếu bật `USE_TRACE`)
   │
   └── Os_PortStartDispatch()                   (as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portable.c: L110)
          ├── RunningVar = NULL;                (Xóa con trỏ RunningVar vì Task cũ đã kết thúc)
          │
          └── Os_PortDispatch()                 (portable.c: L102-L108)
                 ├── SCB->ICSR = SCB_ICSR_PENDSVSET_Msk; /* GHI CỜ PENDSV VÀO THANH GHI PHẦN CỨNG ARM */
                 ├── __asm("cpsie   i");        /* Mở ngắt toàn cục */
                 ├── __asm("nop");              /* ──► PHẦN CỨNG NVIC PHÁT HIỆN NGẮT PENDSV (EXCEPTION 14)! */
                 └── __asm("cpsid   i");
                        │
                        ▼ [CẦU NỐI PHẦN CỨNG: BẢNG VECTOR TABLE TRONG startup.S: L63]
                        /* Vector #14 ánh xạ thẳng tới: .word knl_dispatch_entry */
                        │
                        ▼
                 knl_dispatch_entry             (portableS.S: L99-L104)
                    ├── ldr r1, =RunningVar; ldr r2, [r1]; cmp r2, #0;
                    └── beq knl_start_dispatch  (Vì RunningVar == NULL nên BỎ QUA cất context, nhảy thẳng!)

▶ LUỒNG 2B: Task Ngủ / Nhường Quyền / Bị Cướp Quyền: WaitEvent() / Schedule() / Preemption
WaitEvent() (event.c: L230, gọi Os_PortDispatch tại L260) HOẶC Schedule() (task.c: L471, gọi Os_PortDispatch tại L494)
   │
   └── Os_PortDispatch()                        (Kích hoạt ngắt phần cứng PendSV)
          ├── SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
          └── __asm("cpsie   i");               ──► PHẦN CỨNG NVIC NHẢY VÀO VECTOR 14 (knl_dispatch_entry)!
                 │
                 ▼
          knl_dispatch_entry                    (portableS.S: L99-L120)
             ├── push {r4-r11}                  (Lưu 8 thanh ghi tĩnh vào Stack của Task cũ)
             ├── str sp, [r2, #0x0]             (Lưu Stack Pointer vào pTaskVar->sp)
             ├── ldr r12, =knl_resume           (portableS.S: L110 — nạp địa chỉ hồi sinh)
             ├── str r12, [r2, #0x04]           (Gán điểm hồi sinh = knl_resume)
             │
             ├──► [Kích hoạt PostTaskHook trong Assembly]
             │       ├── CallLevel = TCL_PREPOST (0x08)
             │       push {r0-r3, lr}
             │       │
             │       ├──► PostTaskHook()        (app.c: L755-L762 ──► nếu bật USE_TRACE: GetTaskID(&TaskID) + Trace_PerfStop(TaskID))
             │       │
             │       pop {r0-r3, lr}
             │       └── CallLevel = savedLevel
             │
             ▼
          knl_start_dispatch                    (portableS.S: L73-L95)
             ├── cpsid i                        (Khóa ngắt)
             ├── RunningVar = ReadyVar          (Cập nhật Task mới chuẩn bị chạy)
             │
             ├──► [Kích hoạt PreTaskHook trong Assembly]
             │       ├── CallLevel = TCL_PREPOST (0x08)
             │       push {r0-r3, lr}
             │       │
             │       ├──► PreTaskHook()         (app.c: L747-L754 ──► nếu bật USE_TRACE: GetTaskID(&TaskID) + Trace_PerfStart(TaskID))
             │       │
             │       pop {r0-r3, lr}
             │       └── CallLevel = savedLevel
             │
             ├── ldr sp, [r0, #0x0]             (Nạp Stack Pointer của Task mới)
             ├── ldr r1, [r0, #0x04]            (Nạp Entry Point của Task mới)
             └── bx r1                          ──► CPU nhảy vào thực thi Task mới!

────────────────────────────────────────────────────────────────────────────────────────────────────
[GIAI ĐOẠN 3: PHÁT HIỆN SAI PHẠM OS API ──► KÍCH HOẠT ERRORHOOK: HỘP ĐEN PHÁP Y, DEM/DTC & DET]
────────────────────────────────────────────────────────────────────────────────────────────────────
─── [CONTEXT: Task / ISR (ercd != E_OK) -> CallLevel = TCL_ERROR (0x04)] ───────────────────────────
Task / ISR gọi OS API bất kỳ (Vd: ActivateTask, WaitEvent, SetRelAlarm...)
   │
   ▼
ActivateTask(TaskID)  (as/com/as.infrastructure/system/kernel/askar/kernel/task.c: L143)
   ├── Kiểm tra tham số & Calling Level: Phát hiện TaskID >= TASK_NUM (hoặc vi phạm CalLevel)
   ├── ercd = E_OS_ID (hoặc E_OS_CALLEVEL)
   │
   ▼
OSErrorOne(ActivateTask, TaskID)  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h: L94)
   ├── if (ercd != E_OK)
   │      ├── Irq_Save(mask)
   │      ├── _errorhook_svcid = OSServiceId_ActivateTask (kernel.h: L66 -> Service ID = 0)
   │      ├── OSError_ActivateTask_TaskID() = TaskID      (Lưu TaskID lỗi vào union _ErrorHook_Par)
   │      ├── CallLevel = TCL_ERROR (0x04)                (Ngăn chặn đệ quy vô hạn)
   │      │
   │      ├──► ErrorHook(ercd)  (as/release/ascore/app/app.c: L703-L745)
   │      │       ├── Thực tế trong `ascore`:
   │      │       │     ├── ASLOG(OS, ...) ghi log tên Service + mã lỗi ercd
   │      │       │     └── if(E_OS_CALLEVEL == ercd) { ShutdownOS(E_OS_CALLEVEL); } (`app.c: L739-L742`)
   │      │       └── (Trên ECU sản xuất chuẩn AUTOSAR/ISO 26262: có thể bổ sung `Det_ReportError`, `Dem_SetEventStatus`, lưu Blackbox NVRAM hoặc gọi `ShutdownOS(ercd)` tùy mức ASIL)
   │      │
   │      ├── CallLevel = savedLevel
   │      └── Irq_Restore(mask)
   └── return ercd

────────────────────────────────────────────────────────────────────────────────────────────────────
[GIAI ĐOẠN 4: LỖI CHÍ MẠNG HOẶC TẮT MÁY ──► KÍCH HOẠT SHUTDOWNHOOK & SAFE STATE]
────────────────────────────────────────────────────────────────────────────────────────────────────
─── [CONTEXT: ShutdownOS(Error) -> CallLevel = TCL_SHUTDOWN (0x20) -> Irq_Disable() -> while(1);] ─
Phát hiện lỗi nghiêm trọng (`E_OS_CALLEVEL` trong `ErrorHook`) HOẶC Nhận lệnh tắt ECU (`ShutdownOS`)
   │
   ▼
ShutdownOS(E_OS_CALLEVEL)  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c: L211)
   │
   ├──► OSShutdownHook(Error)  (as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h: L166)
   │       ├── Irq_Save(mask)
   │       ├── CallLevel = TCL_SHUTDOWN (0x20)
   │       │
   │       ├──► ShutdownHook(Error)  (as/release/ascore/app/app.c: L764-L769)
   │       │       ├── Thực tế trong `ascore`: `printf("ShutdownHook(%X)\n",ercd);` & `asAssert(0);`
   │       │       └── (Trên ECU sản xuất: ngắt cơ cấu chấp hành về Fail-Safe, đồng bộ NvM/Sleep CAN)
   │       │
   │       ├── CallLevel = savedLevel
   │       └── Irq_Restore(mask)
   │
   ├── Irq_Disable()                (Khóa toàn bộ ngắt phần cứng vĩnh viễn)
   └── while(1);                    ──► CPU rơi vào vòng lặp bẫy dừng an toàn (Trap)
```

#### 💡 Tổng Hợp Bản Chất Chu Trình 5 OS Hook Tiêu Chuẩn

> **🎯 Một câu chốt bản chất:** 5 OS Hook là **5 điểm cắm callback** mà nhân OS chừa sẵn tại các mốc sống còn (khởi động, trước/sau khi đổi Task, lỗi API, tắt khẩn cấp) để code từng dự án ECU (`app.c`) tự gắn logic giám sát và an toàn (soi tràn Stack, ghi lỗi `Det`/`Dem`, ngắt tải về Safe State) mà **không cần sửa code nhân OS dùng chung**; khi chạy hook, kernel khóa ngắt và nâng `CallLevel` để ngăn hook gọi API gây ngủ hoặc đệ quy làm sập nhân.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Tách Kernel vs App (chủ đạo):** Nhân `askar` dùng chung cho mọi ECU, không thể viết cứng code soi tràn Stack hay cắt tải vào `kernel.c` $\Rightarrow$ phải mở 5 điểm cắm callback (`StartupHook`, `Pre/PostTaskHook`, `ErrorHook`, `ShutdownHook`) sang `app.c`.<br>• **Ràng buộc RAM & Tốc độ:** Hook chạy ngay trong lúc chuyển ngữ cảnh/lỗi nên không cấp Stack riêng $\Rightarrow$ dùng ké Stack hiện hành, đồng thời khóa ngắt và nâng `CallLevel` để chống đệ quy. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Điểm neo trong Kernel (`OS*Hook`):** Khóa ngắt (`Irq_Save`), gán `CallLevel` trên RAM để cấm gọi đệ quy hoặc gọi API gây ngủ (`WaitEvent()`).<br>• **Chặng 2 — Nghiệp vụ an toàn ở `app.c`:** `StartupHook` gieo Stack Watermark `0xDEADBEEFU`; `Pre/PostTaskHook` kiểm tra tràn Stack; `ErrorHook` ghi `Det`/`Dem`; `ShutdownHook` đưa về Safe State + `NvM_WriteAll()` trước khi `while(1);`. |
| **3. Lợi ích đạt được** | • **Kernel sạch, tái sử dụng 100%:** Đổi dự án xe không cần sửa mã nguồn nhân RTOS.<br>• **Đạt chuẩn an toàn ASIL-D:** Giám sát được mọi chuyển đổi Task, lỗi API và tràn Stack mà không tốn thêm RAM cấp Stack riêng. |

---

### 7.2 🔬 Mổ Xẻ Chi Tiết Từng Loại Hook & Call-Site Trong Mã Nguồn Kernel `askar`

#### 1. `StartupHook()` — Khởi Tạo Toàn Vẹn Hệ Thống Trước Giờ G
* **Đặc tả SWS:** Được gọi tự động trong hàm `StartOS()` ngay sau khi toàn bộ cấu trúc dữ liệu nội bộ của OS đã được khởi tạo hoàn tất, nhưng **ngay trước khi Scheduler chọn và kích hoạt Task đầu tiên**.
* **Call-site thực tế trong mã nguồn C ([`kernel.c: L183-L209`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L183-L209)):**
  ```c
  /* as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c */
  void StartOS ( AppModeType Mode )
  {
      DECLARE_SMP_PROCESSOR_ID();
      appMode = Mode;
      Irq_Disable();

      Os_MiscInit();
      Os_PortInit();
      Os_TaskInit(Mode);
      Os_ResourceInit();
  #if (COUNTER_NUM > 0)
      Os_CounterInit();
  #endif
  #if (ALARM_NUM > 0)
      Os_AlarmInit(Mode);
  #endif

      OSStartupHook(); /* <── CALL-SITE CỦA STARTUPHOOK TẠI ĐÂY! */

  #ifdef USE_SMP
      Os_PortSpinLock();
  #endif
      Sched_GetReady();
      Os_PortStartFirstDispatch();
      while(1);
  }
  ```
* **Nhiệm vụ kỹ nghệ trọng yếu:**
  1. **Khởi tạo mầm bảo vệ bộ nhớ (Watermarking):** Duyệt mảng `TaskConstArray[]` để ghi giá trị `0xDEADBEEFU` vào đáy mảng ngăn xếp `pStack[0]` của từng Task (như triển khai tại Task 2.7).
  2. **Khởi tạo tầng MCAL bậc thấp:** Cấu hình Port Pin, SPI, DIO, CAN Controller trước khi các Task nghiệp vụ chạy.
  3. **Khởi tạo bộ biến toàn cục trạng thái xe.**
* ⚠️ **Điều cấm kỵ:** Tuyệt đối không được gọi các API điều phối Task (`ActivateTask`, `WaitEvent`, `Schedule`) vì Scheduler chưa chính thức vận hành.

---

#### 2. `ShutdownHook(StatusType Error)` — Chuyển Hệ Thống Về Trạng Thái An Toàn (Safe State)
* **Đặc tả SWS:** Được kích hoạt khi ứng dụng hoặc Kernel chủ động gọi `ShutdownOS(StatusType Error)`. Đây là hành động một chiều (One-way operation) — sau khi Hook này thực thi xong, hệ điều hành sẽ vô hiệu hóa ngắt toàn cục và dừng hẳn CPU.
* **Call-site thực tế trong mã nguồn C ([`kernel.c: L211-L218`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L211-L218)):**
  ```c
  /* as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c */
  void ShutdownOS( StatusType Error )
  {
      DECLARE_SMP_PROCESSOR_ID();

      OSShutdownHook(Error); /* <── KÍCH HOẠT SHUTDOWN HOOK CÙNG MÃ LỖI */
      Irq_Disable();         /* Khóa ngắt phần cứng vĩnh viễn */
      while(1);              /* Đưa CPU vào vòng lặp khóa cứng (Trap) */
  }
  ```
* **Nhiệm vụ kỹ nghệ trọng yếu:**
  1. **Thực thi quy trình An Toàn Chức Năng (ISO 26262 ASIL-D):** Đưa toàn bộ cơ cấu chấp hành (Inverter động cơ, van phanh thủy lực, relay nguồn pin cao áp) về trạng thái mở/ngắt an toàn (Fail-Safe State).
  2. **Bảo toàn dữ liệu khẩn cấp:** Yêu cầu Flash/EEPROM hoàn tất ghi các mã lỗi DTC (Diagnostic Trouble Codes) trước khi mất nguồn hoàn toàn.
  3. **Chuyển các Transceiver mạng (CAN/LIN/Ethernet) sang Sleep Mode.**

---

#### 3. `PostTaskHook()` & `PreTaskHook()` — Cặp Mắt Thần Giám Sát Vòng Đời Tác Vụ

> ❓ **"PostTaskHook có phải là một OS Hook chính thức không?"**  
> **CÓ 100%!** Theo chuẩn OSEK OS 2.2.3 (Mục 11.2) và AUTOSAR OS SWS (`[SWS_Os_00092]`), `PostTaskHook(void)` và `PreTaskHook(void)` là cặp Hook chuẩn hóa bắt buộc.
> - **`PostTaskHook()`**: Kích hoạt mỗi khi một Task **rời khỏi trạng thái `RUNNING`** (chuyển sang `SUSPENDED`, `WAITING`, hoặc bị hạ bệ về `READY`).
> - **`PreTaskHook()`**: Kích hoạt mỗi khi một Task **bước vào trạng thái `RUNNING`** (được trao quyền điều khiển CPU).

---

##### 🔍 Giải Phẫu 3 Luồng Kích Hoạt Thực Tế Của `PostTaskHook()` Trong Nhân `askar`:

Trong toàn bộ kiến trúc nhân `askar`, `PostTaskHook()` được cài đặt để bắt trọn mọi tình huống Task nhả CPU qua **3 kịch bản cụ thể**:

```
                               ┌─────────────────────────────────────────────────────────────┐
                               │             3 KỊCH BẢN KÍCH HOẠT POSTTASKHOOK()             │
                               └──────────────────────────────┬──────────────────────────────┘
                                                              │
         ┌────────────────────────────────────────────────────┼────────────────────────────────────────────────────┐
         │                                                    │                                                    │
         ▼ (KỊCH BẢN 1 - TẦNG C)                              ▼ (KỊCH BẢN 2 - HỢP NGỮ PENDSV)                      ▼ (KỊCH BẢN 3 - HỢP NGỮ ISR2)
┌─────────────────────────────────┐                 ┌─────────────────────────────────┐                  ┌─────────────────────────────────┐
│     Task Kết Thúc Tự Nguyện     │                 │    Task Ngủ / Nhường CPU /      │                  │   Task Bị Ngắt Phần Cứng Chèn   │
│   TerminateTask() / ChainTask() │                 │    WaitEvent() / Schedule()     │                  │      ISR Category 2 Đến Ngắt    │
└────────────────┬────────────────┘                 └────────────────┬────────────────┘                  └────────────────┬────────────────┘
                 │                                                   │                                                    │
                 ▼ (task.c: L280, L429)                              ▼ (portableS.S: L118)                                ▼ (portableS.S: L158)
         OSPostTaskHook()                                    bl PostTaskHook                                      bl PostTaskHook
       (Gọi trực tiếp trong C)                             (Trong knl_dispatch_entry)                           (Trong EnterISR trước khi vào ngắt)
```

1. **Kịch bản 1 — Task Tự Nguyện Kết Thúc (Tầng C: [`task.c: L280`](../../as/com/as.infrastructure/system/kernel/askar/kernel/task.c#L280) & [`L429`](../../as/com/as.infrastructure/system/kernel/askar/kernel/task.c#L429)):**
   - Khi Task gọi `TerminateTask()` hoặc `ChainTask()`, Task đó sẽ chuyển sang `SUSPENDED`.
   - Kernel gọi trực tiếp macro `OSPostTaskHook()` trong C để kiểm tra ngăn xếp lần cuối trước khi chuyển `RunningVar = NULL` và gọi `Os_PortStartDispatch()`.

2. **Kịch bản 2 — Task Ngủ hoặc Nhường Quyền (Hợp ngữ Dispatcher: [`portableS.S: L118`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S#L118)):**
   - Khi Task gọi `WaitEvent()` hoặc `Schedule()`, Task chưa chết (`RunningVar != NULL`) mà chỉ tạm thời rời khỏi `RUNNING`.
   - Lệnh `Os_PortDispatch()` kích hoạt ngoại lệ phần cứng PendSV $\rightarrow$ nhảy vào `knl_dispatch_entry`.
   - Hợp ngữ cất `{r4-r11}`, lưu `sp`, và thực thi lệnh `bl PostTaskHook`!

3. **Kịch bản 3 — Task Bị Cướp Quyền Bởi Ngắt Phần Cứng (Hợp ngữ ISR Cat 2: [`portableS.S: L158`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S#L158)):**
   - Khi một ngắt phần cứng ISR Cat 2 xuất hiện chèn ngang Task đang chạy, vi điều khiển nhảy vào hàm `EnterISR`.
   - Tại đây, CPU cất ngữ cảnh Task cũ, tráo sang ngăn xếp hệ thống `knl_system_stack_top`, và ngay lập tức gọi `bl PostTaskHook` trước khi cho phép mã ngắt chạy!

---

##### 🔍 Luồng Kích Hoạt Của `PreTaskHook()` Trong Hợp Ngữ `portableS.S: L89`:
* Bất kể Task mới được chọn đến từ Bootloader (`StartOS`), sau `TerminateTask()`, sau `WaitEvent()`, hay sau khi ngắt ISR2 kết thúc:
* Bộ điều phối hợp ngữ đều hội tụ về nhãn **`knl_start_dispatch`** ([`portableS.S: L71-L96`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/portableS.S#L71-L96)):
  1. Gán `RunningVar = ReadyVar` (Cập nhật con trỏ Task sắp chạy).
  2. Đặt `CallLevel` bằng `TCL_PREPOST` (`8`).
  3. Bảo vệ thanh ghi Scratch `{r0-r3, lr}`.
  4. Thực thi lệnh `bl PreTaskHook`!
  5. Sau khi `PreTaskHook()` hoàn tất, nạp lại con trỏ `SP` của Task mới từ `pTaskVar->sp` và nhảy `bx r1` vào thực thi Task mới!

* **Nhiệm vụ kỹ nghệ trọng yếu của cặp Hook:**
  1. **Đo lường thời gian thực thi (Execution Time Profiling) & Tải CPU:** Ghi nhận Tick phần cứng tại `PreTaskHook`, tính hiệu thời gian ($\Delta t$) tại `PostTaskHook`.
  2. **Bảo vệ an toàn bộ nhớ ASIL-D (Task 2.7):** Trong `PostTaskHook()`, soi `stack_bottom[0]` xem có còn giữ giá trị `0xDEADBEEFU` không. Nếu bị biến đổi, khẳng định Task vừa chạy đã gây **Stack Overflow** và lập tức gọi `ShutdownOS(E_OS_SYS_STACK)`.
  3. **Tracealyzer / ASAM Instrumentation:** Bắn thông điệp sang cổng UART/RTT mỗi khi CPU chuyển giao giữa các Task.

---

#### 4. `ErrorHook(StatusType ercd)` — Điểm Bẫy & Tập Trung Lỗi Toàn Hệ Điều Hành
* **Đặc tả SWS:** Được tự động kích hoạt bất cứ khi nào một API của OS phát hiện tham số không hợp lệ, vi phạm ngữ cảnh gọi, hoặc tràn tài nguyên dẫn tới mã trả về khác `E_OK`.
* **Cơ chế nhúng mã nguồn qua Macro `OSErrorX` ([`kernel_internal.h: L79-L148`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L79-L148)):**  
  Trong nhân `askar`, mã nguồn của từng API không tự viết tay logic gọi `ErrorHook`. Thay vào đó, nó sử dụng bộ 4 Macro sinh mã tự động theo số lượng tham số đầu vào:
  - `OSErrorNone(api)`: Áp dụng cho API không tham số (Vd: `TerminateTask`, `Schedule`).
  - `OSErrorOne(api, param)`: Áp dụng cho API 1 tham số (Vd: `ActivateTask`, `CancelAlarm`, `GetResource`).
  - `OSErrorTwo(api, param0, param1)`: Áp dụng cho API 2 tham số (Vd: `SetEvent`, `GetEvent`, `GetAlarmBase`).
  - `OSErrorThree(api, param0, param1, param2)`: Áp dụng cho API 3 tham số (Vd: `SetRelAlarm`, `SetAbsAlarm`).

  *Ví dụ minh họa luồng gọi trong [`task.c: L203`](../../as/com/as.infrastructure/system/kernel/askar/kernel/task.c#L203):*
  ```c
  StatusType ActivateTask(TaskType TaskID)
  {
      StatusType ercd = E_OK;
      /* Kiểm tra tính hợp lệ của TaskID, Calling Level, Max Activation... */
      if (TaskID >= TASK_NUM) {
          ercd = E_OS_ID;
      }
      /* ... Các nhánh logic kiểm tra khác ... */

      OSErrorOne(ActivateTask, TaskID); /* <── TỰ ĐỘNG BẪY ERRORHOOK NẾU ERCD != E_OK */
      return ercd;
  }
  ```

---

### 7.3 ⚙️ Cơ Chế Quản Trị Mức Gọi Kernel (`CallLevel` / `TCL_*`) & Kỹ Thuật Chống Đệ Quy Vô Hạn

Một trong những bài toán hóc búa nhất của hệ điều hành Real-Time là: **"Làm thế nào để hệ thống không bị treo hoặc tràn Stack do đệ quy vô hạn khi hàm xử lý lỗi lại tiếp tục gây ra lỗi?"**

Hệ điều hành `askar` giải quyết bài toán này bằng cơ chế **Kernel Call Level State Machine** định nghĩa tại [`kernel_internal.h: L57-L68`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h#L57-L68):

```c
#define TCL_NULL        ((unsigned int) 0x00)   /* Mức không hợp lệ */
#define TCL_TASK        ((unsigned int) 0x01)   /* Đang chạy trong ngữ cảnh Task */
#define TCL_ISR2        ((unsigned int) 0x02)   /* Đang chạy trong ngắt ISR Category 2 */
#define TCL_ERROR       ((unsigned int) 0x04)   /* Đang chạy trong ErrorHook */
#define TCL_PREPOST     ((unsigned int) 0x08)   /* Đang chạy trong Pre/PostTaskHook */
#define TCL_STARTUP     ((unsigned int) 0x10)   /* Đang chạy trong StartupHook */
#define TCL_SHUTDOWN    ((unsigned int) 0x20)   /* Đang chạy trong ShutdownHook */
#define TCL_LOCK        ((unsigned int) 0x40)   /* Bộ điều phối đang bị khóa */
```

#### Mẫu Thiết Kế Wrapper Nguyên Tử (Atomic Hook Wrapper Pattern):
Toàn bộ các lệnh gọi Hook trong Kernel đều bắt buộc tuân theo mẫu thực thi an toàn 8 bước sau:

```c
/* as/com/as.infrastructure/system/kernel/askar/kernel/kernel_internal.h */

#define OSErrorOne(api, param) do { \
    if(ercd != E_OK) { \
        unsigned int savedLevel; \
        imask_t mask; \
        Irq_Save(mask);                      /* Bước 1: Khóa ngắt tạm thời để đảm bảo tính nguyên tử */ \
        _errorhook_svcid = OSServiceId_##api;/* Bước 2: Lưu lại Service ID gây lỗi */ \
        OSError_##api##_##param() = param;   /* Bước 3: Lưu lại giá trị tham số truyền vào */ \
        savedLevel = CallLevel;              /* Bước 4: Lưu CallLevel hiện tại vào biến cục bộ */ \
        CallLevel = TCL_ERROR;               /* Bước 5: Chuyển CallLevel sang ngữ cảnh TCL_ERROR */ \
        ErrorHook(ercd);                     /* Bước 6: Gọi hàm ErrorHook của người dùng! */ \
        CallLevel = savedLevel;              /* Bước 7: Phục hồi CallLevel gốc ban đầu */ \
        Irq_Restore(mask);                   /* Bước 8: Mở lại cờ ngắt phần cứng */ \
    } \
} while(0)
```

#### 🛡️ Cơ chế Chống Đệ Quy Vô Hạn (Anti-Recursion Protection) Hoạt Động Như Thế Nào?
1. Giả sử Task 1 gọi `ActivateTask(99)` (ID không hợp lệ) $\rightarrow$ `ercd = E_OS_ID`.
2. Kernel thực thi `OSErrorOne`: Đổi `CallLevel = TCL_ERROR` rồi nhảy vào `ErrorHook(E_OS_ID)`.
3. Giả sử lập trình viên viết code ẩu trong `ErrorHook`:
   ```c
   void ErrorHook(StatusType ercd) {
       /* LỖI NGUY HIỂM: Gọi WaitEvent() bên trong ErrorHook! */
       WaitEvent(EVENT_MASK_APP); 
   }
   ```
4. Khi `WaitEvent()` được gọi, nó kiểm tra điều kiện đầu vào:
   ```c
   if ((CallLevel & (TCL_TASK)) == 0) {
       ercd = E_OS_CALLEVEL; /* Không cho phép gọi WaitEvent ngoài Task! */
   }
   ```
5. Vì lúc này `CallLevel` đang là `TCL_ERROR` (khác `TCL_TASK`), lệnh `WaitEvent()` lập tức trả về `E_OS_CALLEVEL`.
6. Tuy nhiên, trước khi gọi `ErrorHook` lần 2, macro `OSErrorOne` kiểm tra thấy `CallLevel` đang bằng `TCL_ERROR`, hệ thống **tuyệt đối không cho phép kích hoạt lồng `ErrorHook`**. Nhờ đó, ngăn chặn triệt để thảm họa tràn Stack do đệ quy lặp vô tận (Infinite Stack Overflow)!

---

### 7.4 🔍 Cơ Chế Bắt & Chẩn Đoán Lỗi Tập Trung: `OSErrorGetServiceId` & Union `_ErrorHook_Par`

Khi `ErrorHook(ercd)` được gọi, tham số duy nhất truyền trực tiếp qua thanh ghi CPU là mã lỗi `StatusType ercd` (Vd: `E_OS_ID` bằng `2`, `E_OS_LIMIT` bằng `4`, `E_OS_CALLEVEL` bằng `8`).  
Tuy nhiên, để chẩn đoán xem **API nào đã gây ra lỗi** và **tham số truyền vào là gì**, OSEK và AUTOSAR OS cung cấp một cơ chế phản chiếu (Reflection) tinh vi mà không làm tiêu tốn bộ nhớ động Heap.

#### 1. Cấu Trúc Hợp Nhất (Union Type) Tiết Kiệm RAM Tuyệt Đối
Trong [`as/com/as.infrastructure/system/kernel/askar/include/kernel.h: L155-L170`](../../as/com/as.infrastructure/system/kernel/askar/include/kernel.h#L155-L170), Kernel định nghĩa kiểu `union _ErrorHook_Par`:

```c
/* as/com/as.infrastructure/system/kernel/askar/include/kernel.h */
typedef union {
    TaskType            tskid;      /* Dùng khi API nhận tham số Task ID */
    TaskRefType         p_tskid;    /* Dùng khi API nhận con trỏ Task ID */
    TaskStateRefType    p_state;    /* Dùng khi API nhận con trỏ Task State */
    ResourceType        resid;      /* Dùng khi API nhận Resource ID */
    EventMaskType       mask;       /* Dùng khi API nhận Event Mask */
    EventMaskRefType    p_mask;     /* Dùng khi API nhận con trỏ Event Mask */
    AlarmType           almid;      /* Dùng khi API nhận Alarm ID */
    AlarmBaseRefType    p_info;     /* Dùng khi API nhận con trỏ Alarm Base */
    TickRefType         p_tick;     /* Dùng khi API nhận con trỏ Tick */
    TickType            incr;       /* Dùng khi API nhận khoảng tăng Tick */
    TickType            cycle;      /* Dùng khi API nhận chu kỳ Alarm */
    TickType            start;      /* Dùng khi API nhận mốc bắt đầu Alarm */
    AppModeType         mode;       /* Dùng khi API nhận AppMode */
    CounterType         cntid;      /* Dùng khi API nhận Counter ID */
} _ErrorHook_Par;

/* Khai báo 3 biến toàn cục lưu tối đa 3 tham số lỗi của bất kỳ OS API nào */
extern OSServiceIdType _errorhook_svcid;
extern _ErrorHook_Par  _errorhook_par1, _errorhook_par2, _errorhook_par3;
```

* **Ưu điểm kiến trúc:** Bất kể hàm API có nhận vào con trỏ struct phức tạp hay số nguyên 8-bit, toàn bộ dữ liệu lưu vết chỉ chiếm đúng **3 x 4 = 12 Bytes RAM** trên toàn bộ hệ thống!

#### 2. Hệ Thống Macro Bóc Tách Chẩn Đoán (Diagnostic Retrieval Macros)
Tại [`kernel.h: L97-L123`](../../as/com/as.infrastructure/system/kernel/askar/include/kernel.h#L97-L123), Kernel cung cấp các macro chuẩn hóa:
```c
#define OSErrorGetServiceId()                   (_errorhook_svcid)

#define OSError_ActivateTask_TaskID()           (_errorhook_par1.tskid)
#define OSError_GetResource_ResID()             (_errorhook_par1.resid)
#define OSError_SetEvent_TaskID()               (_errorhook_par1.tskid)
#define OSError_SetEvent_Mask()                 (_errorhook_par2.mask)
#define OSError_SetRelAlarm_AlarmID()           (_errorhook_par1.almid)
#define OSError_SetRelAlarm_Increment()         (_errorhook_par2.incr)
#define OSError_SetRelAlarm_Cycle()             (_errorhook_par3.cycle)
```

#### 3. Hệ Sinh Thái Ứng Dụng Đa Tầng Của `ErrorHook` Trong Kỹ Nghệ Xe Hơi (Không Chỉ Là DET!)

> 💡 **Thực Tế Ngành Ô Tô (Production Truth):**  
> Phân hệ **DET (Default Error Tracer)** chủ yếu phục vụ giai đoạn phát triển và kiểm thử (Development / Testing). Khi một ECU được xuất xưởng ra thị trường (Production Series Release), DET thường bị tắt qua cờ cấu hình `#define DEV_ERROR_DETECT STD_OFF` để tối ưu hóa ROM và tốc độ CPU.  
> Vậy trên một chiếc xe thương mại đang lăn bánh ngoài đường, **`ErrorHook` nắm giữ những trọng trách sống còn nào?**

Trong các hệ thống ECU chuẩn mực (Bosch, Continental, Denso, LG VS, VinFast), `ErrorHook` đóng vai trò là **Bộ Trọng Tài Lỗi Tối Cao & Hộp Đen Pháp Y (Master Error Arbiter & Blackbox Recorder)** với 6 trụ cột ứng dụng thiết yếu:

```
┌────────────────────────────────────────────────────────────────────────────────────────────────────────┐
│                        6 TRỤ CỘT ỨNG DỤNG CỦA ERRORHOOK TRONG HỆ THỐNG XE HƠI THỰC TẾ                  │
├────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│  1. HỘP ĐEN PHÁP Y (BLACKBOX)       : Đóng băng Snapshot {Task, ServiceID, Params, PC, LR, Timestamp}  │
│  2. CHẨN ĐOÁN XE THƯƠNG MẠI (DEM)   : Báo lỗi sang DEM sinh mã lỗi DTC (OBD-II / UDS) & bật đèn táp-lô │
│  3. AN TOÀN CHỨC NĂNG (ASIL-D)      : Cắt ngắt khẩn cấp, đưa ECU về Safe State khi vi phạm CALLEVEL    │
│  4. TỰ PHỤC HỒI (SELF-HEALING)      : Hồi sinh phân hệ, flush CAN buffer khi gặp E_OS_LIMIT            │
│  5. BẮT LỖI TASK OVERRUN            : Cảnh báo sớm vi phạm chu kỳ (Deadline Miss) trước khi Watchdog cắn│
│  6. BẮT LỖI PHÁT TRIỂN (DET / R&D)  : Chuyển tiếp lỗi sang DET và công cụ TRACE32 / Tracealyzer       │
└────────────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

##### 🏛️ TRỤ CỘT 1: Hộp Đen Pháp Y Tai Nạn (Blackbox Flight Data Recorder / Freeze Frame)
* Khi xe xảy ra sự cố trên đường, `ErrorHook` hoạt động như chiếc **hộp đen máy bay**:
* Nó lập tức bắt trọn **ảnh chụp đóng băng (Freeze Frame Snapshot)**:
  - Task nào đang chạy (`GetTaskID(&currentTask)`).
  - Hàm OS nào bị thất bại (`OSErrorGetServiceId()`).
  - Tham số cụ thể truyền vào là gì (`OSError_<API>_<Param>()`).
  - Địa chỉ lệnh gây lỗi (`PC`), thanh ghi quay về (`LR`), và Timestamp phần cứng.
* Toàn bộ dữ liệu này được ghi khẩn cấp vào vùng RAM không bị xóa khi khởi động lại (**Non-Init RAM**) hoặc nạp vào Flash/NVRAM. Khi xe vào xưởng dịch vụ, kỹ sư đại lý cắm thiết bị chẩn đoán qua cổng OBD-II (UDS Service `$19` — *ReadDTCInformation*) để trích xuất nguyên nhân gốc rễ (Root Cause Analysis).

---

##### 🏛️ TRỤ CỘT 2: Cầu Nối Chuẩn Hóa Sang DEM (Diagnostic Event Manager) & Bật Đèn Táp-Lô (MIL)
* Trong bản build xe thương mại (Production Release), thay vì gọi DET, `ErrorHook` sẽ gửi tín hiệu sang tầng **DEM (Diagnostic Event Manager)**:
  ```c
  /* Báo cáo sự cố hệ điều hành sang tầng Chẩn đoán DEM chuẩn AUTOSAR */
  Dem_SetEventStatus(DemConf_DemEventParameter_OS_Internal_Fault, DEM_EVENT_STATUS_FAILED);
  ```
* Tầng DEM sẽ:
  1. Ghi nhận mã lỗi chẩn đoán tiêu chuẩn quốc tế **DTC** (Diagnostic Trouble Code, ví dụ: `P0606` — *ECU Internal Performance / Microprocessor Integrity Fault*).
  2. Kích hoạt bật **Đèn Cảnh Báo Lỗi Động Cơ / Hệ Thống (MIL — Malfunction Indicator Lamp)** trên bảng đồng hồ táp-lô (Cluster) để tài xế đem xe đi kiểm tra.

---

##### 🏛️ TRỤ CỘT 3: Chốt Chặn An Toàn Chức Năng (ISO 26262 ASIL-D Safe State Transition)
* Trong các hệ thống an toàn tính mạng cao nhất như Phanh tự động (AEB), Lái điện tử (EPS), Biến tần động cơ (Inverter), Pin cao áp (BMS), việc tiếp tục thực thi khi Kernel bị hỏng ngữ cảnh là **mối nguy hiểm chết người**.
* Nếu `ErrorHook` phát hiện:
  - `ercd == E_OS_CALLEVEL`: Có một ISR hoặc Task đã gọi sai ngữ cảnh cấm (tiềm ẩn nguy cơ Data Race và phá hủy bảng định thời).
  - `ercd == E_OS_RESOURCE`: Một Task kết thúc hoặc bị hủy mà vẫn quên chưa nhả Resource/Spinlock (lỗi này sẽ gây Deadlock / Starvation làm treo toàn bộ các Task còn lại trên xe vĩnh viễn!).
* $\rightarrow$ `ErrorHook` lập tức thực thi chuỗi phản ứng an toàn tối cao:
  ```c
  if (ercd == E_OS_CALLEVEL || ercd == E_OS_RESOURCE)
  {
      /* 1. Ngắt ngay lập tức các cơ cấu chấp hành nguy hiểm */
      Dio_WriteChannel(DIO_CHANNEL_HV_CONTACTOR_ENABLE, STD_LOW); /* Mở rơ-le pin cao áp */
      Pwm_SetOutputToIdle(PWM_CHANNEL_INVERTER_GATE);             /* Triệt tiêu mô-men động cơ */
      
      /* 2. Cưỡng chế đưa ECU về Trạng thái An toàn (Safe State) */
      ShutdownOS(ercd);
  }
  ```

---

##### 🏛️ TRỤ CỘT 4: Chiến Lược Tự Phục Hồi & Tự Tái Sinh (Self-Healing & Runtime Recovery)
* Không phải mọi lỗi đều phải Shutdown xe. Đối với các lỗi tắc nghẽn tài nguyên cục bộ:
  - Khi nhận mã lỗi **`E_OS_LIMIT`** (Hàng đợi kích hoạt Task bị đầy $\rightarrow$ Task đang bị treo hoặc quá tải):
* `ErrorHook` có thể triển khai cơ chế **Self-Healing**:
  1. Yêu cầu tầng giao tiếp mạng xóa sạch hàng đợi truyền CAN (`CanIf_CancelTransmit` / Buffer Flush) nếu kênh CAN bị kẹt bus.
  2. Gửi tín hiệu thông báo cho bộ quản lý chế độ **BswM (Basic Software Mode Manager)** để khởi động lại phân hệ bị tắc nghẽn (Subsystem Reset) mà không làm sập toàn bộ vi điều khiển xe.
  3. Báo hiệu cho Watchdog Manager (`WdgM`) ghi nhận để xử lý checkpoint phân vùng.

---

##### 🏛️ TRỤ CỘT 5: Cảnh Báo Sớm Vi Phạm Ranh Giới Thời Gian (Task Overrun & Deadline Miss)
* Khi một Task chu kỳ 10ms nhưng bị chạy quá thời gian (chạy mất 12ms do vướng vòng lặp dài):
  - Alarm chu kỳ 10ms tiếp tục gọi `ActivateTask(Task_10ms)` $\rightarrow$ Kernel phát hiện Task cũ chưa chạy xong $\rightarrow$ Trả về mã lỗi **`E_OS_LIMIT`**.
* Nhờ `ErrorHook` đón đầu lỗi `E_OS_LIMIT` này, hệ thống phát hiện được tình trạng **Task Overrun** ngay tức khắc, trước cả khi Hardware Watchdog đếm tràn. Hệ thống có thể chủ động hạ tải (Shedding non-critical load) như tắt bớt các tính năng tiện nghi để bảo vệ các tác vụ an toàn cốt lõi.

---

##### 🏛️ TRỤ CỘT 6: Chẩn Đoán Giai Đoạn Phát Triển & Băng Thử R&D (DET / TRACE32 / Tracealyzer)
* Trong giai đoạn lập trình và chạy thử nghiệm HIL (Hardware-In-the-Loop) 24/7:
  - Chuyển tiếp toàn diện sang `Det_ReportError(MODULE_ID_OS, 0, service_id, ercd)`.
  - Xuất log sang cổng UART / Segger RTT / Lauterbach TRACE32 để các kỹ sư R&D bắt gọn các vi phạm Calling Level và Race Conditions.

---

##### 💻 Mẫu Cài Đặt Thực Chiến Toàn Diện Cho `ErrorHook` Chuẩn ASIL-D:

```c
/* as/release/ascore/app/app.c */
void ErrorHook(StatusType ercd)
{
    OSServiceIdType service_id = OSErrorGetServiceId();
    TaskType current_task;
    GetTaskID(&current_task);

    /* 1. [DEV / R&D] Chuyển tiếp sang tầng DET nếu cấu hình bật */
#if defined(USE_DET)
    Det_ReportError(MODULE_ID_OS, 0, (uint8)service_id, (uint8)ercd);
#endif

    /* 2. [FORENSIC BLACKBOX] Lưu ảnh đóng băng Snapshot vào Non-Init RAM */
    g_CrashDump.failed_task    = current_task;
    g_CrashDump.failed_service = service_id;
    g_CrashDump.error_code     = ercd;
    g_CrashDump.param1         = _errorhook_par1.tskid;
    g_CrashDump.timestamp      = Gpt_GetTimeElapsed(HW_TIMER_CH_1);

    /* 3. [PRODUCTION DEM] Báo cáo lỗi sang Diagnostic Event Manager */
#if defined(USE_DEM)
    Dem_SetEventStatus(DemConf_DemEventParameter_OS_InternalFault, DEM_EVENT_STATUS_FAILED);
#endif

    /* 4. [SELF-HEALING] Cơ chế tự phục hồi cho lỗi quá tải hàng đợi */
    if (ercd == E_OS_LIMIT)
    {
        /* Task bị nghẽn: Kích hoạt hạ tải mạng và thông báo WdgM */
        CanIf_ClearTransmitQueue(0);
        printf("[WARN] Task %u Overrun Detected! Triggering Queue Flush.\n", (unsigned int)current_task);
        return; /* Cho phép hệ thống tiếp tục chạy tự phục hồi */
    }

    /* 5. [ISO 26262 ASIL-D FAIL-SAFE] Xử lý lỗi chí mạng làm sập tính toàn vẹn hệ thống */
    if ((ercd == E_OS_CALLEVEL) || (ercd == E_OS_RESOURCE))
    {
        printf("\n[CRITICAL ASIL-D] Catastrophic OS Violation (ercd=%u, svc=%u)! Entering Fail-Safe...\n", 
               (unsigned int)ercd, (unsigned int)service_id);

        /* Ngắt ngay cơ cấu chấp hành nguy hiểm */
        Dio_WriteChannel(DIO_CHANNEL_SAFETY_RELAY, STD_LOW);

        /* Cưỡng chế đưa toàn bộ ECU về Trạng thái An toàn */
        ShutdownOS(ercd);
    }
}
```

---

### 7.5 📋 Ma Trận Thẩm Quyền Gọi API Chuẩn OSEK/AUTOSAR OS (API Calling Permissions Matrix)

Đặc tả **AUTOSAR OS SWS (Table 8.1 — "System services which can be called from specific levels")** quy định cực kỳ nghiêm ngặt về quyền gọi các API bên trong Hook Routines.

Việc gọi sai một API bị cấm bên trong Hook là một trong những nguyên nhân hàng đầu khiến vi điều khiển bị treo hoặc rơi vào trạng thái HardFault:

| Nhóm Dịch Vụ Hệ Thống (OS APIs) | Task Level (`TCL_TASK`) | ISR Cat 2 (`TCL_ISR2`) | `ErrorHook` (`TCL_ERROR`) | `PreTaskHook` / `PostTaskHook` (`TCL_PREPOST`) | `StartupHook` (`TCL_STARTUP`) | `ShutdownHook` (`TCL_SHUTDOWN`) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`ActivateTask()`, `ChainTask()`** | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
| **`TerminateTask()`** | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| **`Schedule()`** | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| **`GetTaskID()`, `GetTaskState()`** | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ |
| **`SetEvent()`** | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
| **`ClearEvent()`, `WaitEvent()`** | ✅ *(Ext Task)* | ❌ | ❌ | ❌ | ❌ | ❌ |
| **`GetResource()`, `ReleaseResource()`** | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
| **`SetRelAlarm()`, `CancelAlarm()`** | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
| **`GetActiveApplicationMode()`** | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| **`OSErrorGetServiceId()`, `OSError_*`** | ❌ | ❌ | ✅ | ❌ | ❌ | ❌ |
| **`ShutdownOS()`** | ✅ | ✅ | ✅ | ❌ *(Custom Port)* | ✅ | ❌ |

> 📌 **Quy Tắc Vàng Bất Di Bất Dịch:**  
> 1. Tuyệt đối **KHÔNG BAO GIỜ** được gọi các API làm thay đổi trạng thái điều phối của Scheduler (`ActivateTask`, `TerminateTask`, `Schedule`, `WaitEvent`) bên trong bất kỳ Hook Routine nào!  
> 2. Các hàm Hook được thiết kế để **quan sát (Observer Pattern)** chứ không phải để điều khiển luồng thực thi (Execution Controller).

---

### 7.6 🚗 Bốn Ứng Dụng Thực Chiến Chuẩn ASIL-D Trong Kỹ Nghệ Ô Tô

#### Ứng Dụng 1: Kiểm Tra Toàn Vẹn Ngăn Xếp ASIL-D Bằng Stack Watermark (Hiện Thực Hóa Task 2.7)
* **Nguyên lý:** Vi điều khiển ARM Cortex-M sử dụng mô hình ngăn xếp **Full Descending Stack** (phát triển từ địa chỉ RAM cao lùi dần về địa chỉ RAM thấp `pStack[0]`).
* **Triển khai:**
  1. Trong `StartupHook()`: Ghi mầm `0xDEADBEEFU` vào `stack_bottom[0]` cho toàn bộ Task qua `TaskConstArray[id].pStack`.
  2. Trong `PostTaskHook()`: Khi bất kỳ Task nào vừa thực thi xong nhả CPU, Hook lập tức kiểm tra `stack_bottom[0]`. Nếu giá trị bị ghi đè, hệ thống lập tức bắt được lỗi **Stack Overflow** và chuyển về Trạng thái An toàn thông qua `ShutdownOS(E_OS_SYS_STACK)`.

#### Ứng Dụng 2: Đo Đạc Tải CPU Chính Xác Tuyệt Đối (Deterministic CPU Load Profiling)
* **Nguyên lý:** Sử dụng GPT Hardware Timer (độ phân giải nano-giây hoặc micro-giây) phối hợp giữa cặp `PreTaskHook` và `PostTaskHook`.
* **Triển khai:**
  ```c
  static uint32 TaskStartTime[TASK_NUM];
  static uint32 TaskAccumulatedTime[TASK_NUM];

  void PreTaskHook(void) {
      TaskType id;
      GetTaskID(&id);
      if (id < TASK_NUM) {
          TaskStartTime[id] = Gpt_GetTimeElapsed(GPT_CHANNEL_PROFILING);
      }
  }

  void PostTaskHook(void) {
      TaskType id;
      GetTaskID(&id);
      if (id < TASK_NUM) {
          uint32 duration = Gpt_GetTimeElapsed(GPT_CHANNEL_PROFILING) - TaskStartTime[id];
          TaskAccumulatedTime[id] += duration;
      }
  }
  ```

#### Ứng Dụng 3: Chuyển Tiếp Báo Cáo Lỗi Phát Triển DET (Default Error Tracer)
* **Nguyên lý:** Tất cả các lỗi bất thường của tầng OS được gom tập trung về `ErrorHook()` và chuyển sang tầng DET chuẩn AUTOSAR qua `Det_ReportError(MODULE_ID_OS, 0, service_id, ercd)`.

#### Ứng Dụng 4: Đưa Xe Về Trạng Thái An Toàn Khẩn Cấp (Emergency Fail-Safe State)
* **Nguyên lý:** Khi xảy ra các lỗi vi phạm nghiêm trọng (Memory Corruption, Calling Level Violation), `ShutdownHook()` là chốt chặn cuối cùng ngắt nguồn động cơ, đóng rơ-le an toàn và vô hiệu hóa ngắt trước khi hệ thống ngừng hoạt động.

---

## 8. Tầng Trừu Tượng Vi Điều Khiển (MCAL Layer Architecture & SWS Patterns)


Tất cả các mô-đun MCAL phải tuân thủ khắt khe định dạng AUTOSAR:
```
[QUY TẮC ĐẶT TÊN API VÀ FILE CHUẨN TRONG MCAL]
- Tên File Header:       <Module>.h (Ví dụ: Port.h, Dio.h, Can.h)
- Tên File Cấu Hình:    <Module>_Cfg.h, <Module>_Lcfg.c, <Module>_PBcfg.c
- Tên Hàm API:           <Module>_<FunctionName>() (Ví dụ: Dio_WriteChannel, Port_Init)
- Tên Mã Lỗi Service:    <MODULE>_E_<ERROR_NAME> (Ví dụ: DIO_E_PARAM_INVALID_CHANNEL_ID)
```

### NÂNG CAO
**Code Generation trong AUTOSAR (Tự động hóa):**
Thực tế kỹ sư không tự gõ tay các file cấu hình `Port_PBcfg.c`. Họ sử dụng công cụ như **EB Tresos** hoặc **Vector DaVinci Configurator**. Tool sẽ parse file ARXML (chứa mô tả xe) và Generate ra C-code tương ứng cho chip. MCAL phân tách làm 3 cấp cấu hình:
1. **Pre-Compile (PC):** Định nghĩa qua `#define`. Tốc độ chạy nhanh nhất, nhưng compile xong là chết cứng.
2. **Link-Time (LT):** Định nghĩa bằng biến `extern const`. Cho phép thay thế module ở giai đoạn Linker.
3. **Post-Build (PB):** Cấu hình là một con trỏ vùng nhớ truyền vào hàm `Init`. Cho phép nạp (flash) một cấu hình mới vào xe ngay cả sau khi xe xuất xưởng mà không cần build lại code!

---

> 💡 **Khảo cứu chuyên sâu về Linker Script & Memory Layout trong AUTOSAR:**  
> Để tối ưu hóa cấu trúc tài liệu và đặt đúng trọng tâm chuyên môn, phân tích toàn diện về **"Nghịch lý Linker Script trong AUTOSAR"**, bảng so sánh đối chiếu 7 tiêu chí kỹ thuật giữa *AUTOSAR vs Bare-Metal vs Linux/Zephyr*, cùng minh chứng pháp y 3 file `.lds` trong `Study_AUTOSAR` (`linker-app.lds`, `linker-boot.lds`, `linker-flsdrv.lds`) được trình bày chuyên sâu tại [Chuyên Đề 05: Toolchain Engineering & ECU Integration (Mục 3.5)](./05_Toolchain_ARXML_And_ECU_Integration.md#35--nghịch-lý-linker-script-trong-toolchain--ecu-integration-so-sánh-toàn-diện-autosar-linker-vs-bare-metal-vs-linuxzephyr).

---

## 9. Phân Tích Chi Tiết Các Module MCAL Cốt Lõi: Cấu Trúc File, Cẩm Nang Đọc Hiểu & Phân Tích Chức Năng Theo Các Function Quan Trọng

---

### 9.0 Cẩm Nang Đọc Hiểu, Cấu Trúc File Driver & Các Nhóm Function Cốt Lõi

Khi tiếp cận tầng MCAL (Microcontroller Abstraction Layer) trong AUTOSAR, kỹ sư nhúng thường bị ngợp bởi số lượng file đồ sộ và các tầng macro trừu tượng. Để làm chủ bất kỳ module driver MCAL nào (từ vector DaVinci, EB Tresos, NXP S32 Design Studio cho đến mã nguồn mở `parai/as`), bạn cần nắm vững **3 trụ cột phương pháp luận**: Hệ sinh thái file cấu thành, Giải phẫu nội tại file source code, và Phân loại 6 nhóm Function cốt lõi.

---

#### 1. Hệ Sinh Thái Tập Tin Của Một Module MCAL (File Hierarchy & Deliverables)

Một module MCAL trong AUTOSAR **không bao giờ chỉ tồn tại dưới dạng một file `.c` đơn độc**. Chuẩn AUTOSAR quy định mỗi module là một gói bàn giao (Deliverable Package) gồm 5 đến 6 file có vai trò phân định rạch ròi giữa **Mã nguồn tĩnh (Static Code)** và **Dữ liệu cấu hình (Configuration Code)**:

```
┌────────────────────────────────────────────────────────────────────────────────────────┐
│                        HỆ SINH THÁI TẬP TIN CỦA MỘT MODULE MCAL                        │
├────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                        │
│  [STATIC DRIVER CODE] (Cố định theo kiến trúc chip, do nhà sản xuất Silicon cung cấp)   │
│  ├── <Module>.h           : Giao diện API công khai, Error Codes, Service IDs, Enums   │
│  ├── <Module>.c           : Thân hàm triển khai API, thao tác trực tiếp thanh ghi HW   │
│  ├── <Module>_Types.h     : Định nghĩa kiểu dữ liệu struct, enum, typedef riêng biệt   │
│  └── <Module>_Cbk.h       : Khai báo prototype các hàm callback gọi ngược lên BSW      │
│                                                                                        │
│  [GENERATED CONFIGURATION CODE] (Sinh ra tự động từ công cụ cấu hình DaVinci / Tresos)  │
│  ├── <Module>_Cfg.h       : Pre-Compile Switches (#define DEV_ERROR_DETECT STD_ON...)  │
│  └── <Module>_Cfg.c       : Mảng cấu hình Link-Time / Post-Build nạp vào thanh ghi HW  │
│     (hoặc _PBcfg.c)                                                                    │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

| Tên Tập Tin | Phân Loại | Vai Trò & Bản Chất Kỹ Nghệ |
| :--- | :--- | :--- |
| **`<Module>.h`** | Static Header | **Giao diện công khai (Public Interface):** Khai báo prototype của tất cả các hàm chuẩn AUTOSAR; định nghĩa Vendor ID, Module ID, mã lỗi phát triển (DET Error Codes), và các macro phiên bản phần mềm. |
| **`<Module>.c`** | Static Source | **Thực thi logic (Implementation):** Chứa mã nguồn C thao tác trực tiếp lên vùng nhớ ánh xạ thanh ghi ngoại vi (Memory-Mapped I/O Registers), máy trạng thái nội bộ của driver, và các trình phục vụ ngắt (ISR). |
| **`<Module>_Types.h`** | Static Header | **Kiểu dữ liệu:** Chứa các cấu trúc dữ liệu cấu hình (`<Module>_ConfigType`), các kiểu dữ liệu trạng thái (`<Module>_StateType`), và các mã định danh kênh phần cứng. |
| **`<Module>_Cfg.h`** | Generated Header | **Cấu hình tiền biên dịch (Pre-Compile):** Chứa các macro bật/tắt tính năng (vd: `#define CAN_DEV_ERROR_DETECT STD_ON`, `#define PORT_SET_PIN_DIRECTION_API STD_ON`), số lượng kênh/controller phần cứng được kích hoạt trên board mạch. |
| **`<Module>_Cfg.c`** | Generated Source | **Bảng dữ liệu cấu hình:** Chứa các mảng `const` struct định nghĩa chi tiết từng chân pin, baudrate, mailbox, buffer size. Tùy chế độ mà có thể là **Link-Time (LT)** hoặc **Post-Build (PB)** (`<Module>_PBcfg.c`). |
| **`<Module>_Cbk.h`** | Static Header | **Giao tiếp tầng trên (Notification Interface):** Khai báo các hàm callback mà MCAL sẽ gọi ngược lên BSW khi có sự kiện (vd: `CanIf_RxIndication`, `Spi_JobEndNotification`). |

---

#### 💡 Câu Hỏi Thực Chiến: Vì Sao Mở File `Port.c` Không Thấy `#include "Port_Cfg.h"` Hay `_Types.h`? Cơ Chế Bao Hàm Bắc Cầu (Transitive Inclusion Rule)

> **Vấn đề đặt ra:** Khi mở file mã nguồn thực tế `as/com/as.infrastructure/arch/stm32f1/mcal/Port.c`, bạn sẽ thấy các dòng include ở đầu file như sau:
> ```c
> #include "Port.h" /** @req PORT131 */
> #include "stm32f10x.h"
> #if defined(USE_DET)
> #include "Det.h"
> #endif
> #include "string.h"
> #include "stm32f10x_gpio.h"
> ```
> Hoàn toàn **không hề có** dòng `#include "Port_Cfg.h"` hay `#include "Port_Types.h"`. Vậy làm sao khẳng định được chúng có liên quan, phụ thuộc và gắn kết hữu cơ với nhau trong dự án?

##### 1. Chuỗi Bao Hàm Bắc Cầu Chuẩn AUTOSAR (Inclusion Waterfall)
Trong chuẩn AUTOSAR, file `.c` của một module MCAL **không bao giờ include trực tiếp từng file cấu hình con**. Thay vào đó, kiến trúc áp dụng mô hình **Master Inclusion Hub (Trục Bao Hàm Trung Tâm)** thông qua header chính `<Module>.h`.

Đặc tả **AUTOSAR SWS Port Driver** quy định 2 yêu cầu bắt buộc bằng tiêu chuẩn:
* **`[SWS_Port_00131]` (`PORT131`):** *"The source file Port.c shall include the header file Port.h."* (Source file `Port.c` bắt buộc phải include `Port.h`).
* **`[SWS_Port_00130]` (`PORT130`):** *"The header file Port.h shall include the header file Port_Cfg.h."* (Header file `Port.h` bắt buộc phải include `Port_Cfg.h`).

Khi lần theo chuỗi gọi trong codebase `Study_AUTOSAR`, ta thấy một thác nước bao hàm bắc cầu (Transitive Inclusion Chain) như sau:

```
┌────────────────────────────────────────────────────────────────────────────────────────┐
│                   CHUỖI BAO HÀM BẮC CẦU (TRANSITIVE INCLUSION CHAIN)                   │
├────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                        │
│  Port.c (as/com/as.infrastructure/arch/stm32f1/mcal/Port.c)                            │
│    └── L17: #include "Port.h" /** @req PORT131 */                                      │
│               │                                                                        │
│               └── Port.h (as/com/as.infrastructure/include/Port.h)                     │
│                     └── L35: #include "Port_Cfg.h" /** @req PORT130 */                 │
│                                │                                                       │
│                                └── Port_Cfg.h (board.stm32f107vc/common/Port_Cfg.h)    │
│                                      └── L25: #include "Port_ConfigTypes.h"            │
│                                            ├── L39-L57: GpioPinCnfMode_Type            │
│                                            ├── L80    : typedef uint8 Port_PinType     │
│                                            └── L83-L95: typedef struct Port_ConfigType │
│                                                                                        │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

##### 2. 4 Bằng Chứng Pháp Y Khẳng Định Sự Ràng Buộc Giữa `Port.c` Và `Port_Cfg.h`
1. **Bằng chứng Kiểu Dữ Liệu Struct (`Type Dependency`):**
   * Trong [Port.c: L53](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L53): `static Port_ConfigType * _configPtr = NULL;`
   * Trong [Port.c: L98](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L98): `void Port_Init(const Port_ConfigType *configType)`
   * Kiểu struct `Port_ConfigType` hoàn toàn **không** được khai báo trong `Port.c` hay `Port.h`, mà nằm tại [Port_ConfigTypes.h: L83-L95](../../as/com/as.application/board.stm32f107vc/common/Port_ConfigTypes.h#L83-L95). Nếu không có chuỗi include bắc cầu từ `Port_Cfg.h`, trình biên dịch C (GCC) sẽ văng lỗi ngay lập tức: `error: unknown type name 'Port_ConfigType'`.
2. **Bằng chứng Macro Tiền Biên Dịch (`Preprocessor Macro Check`):**
   * Trong [Port.c: L56](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L56): `#if (PORT_DEV_ERROR_DETECT == STD_ON)`
   * Trong [Port.c: L130](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L130): kiểm tra `#if` xem `PORT_SET_PIN_DIRECTION_API` có bằng `STD_ON` hay không.
   * Hai macro này được định nghĩa trực tiếp tại [Port_Cfg.h: L28-L29](../../as/com/as.application/board.stm32f107vc/common/Port_Cfg.h#L28-L29). `Port.c` sử dụng các macro này để đóng/mở mã nguồn runtime.
3. **Bằng chứng Cơ Chế Build System & Đường Dẫn Include (`-I` Flags):**
   * File `Port.c` là mã tĩnh dùng chung cho mọi board STM32 (`arch/stm32f1/mcal/Port.c`).
   * File `Port_Cfg.h` là mã cấu hình riêng cho từng board (nằm trong thư mục board, ví dụ `board.stm32f107vc/common/Port_Cfg.h` hoặc `board.posix/common/Port_Cfg.h`).
   * Trong kịch bản build của SCons/Makefile, cờ `-Ias/com/as.application/board.stm32f107vc/common` được nạp vào GCC. Khi `Port.h` gọi `#include "Port_Cfg.h"`, trình biên dịch tự động tìm thấy đúng file cấu hình của board đang build. Khi chuyển sang board khác, SCons chỉ cần đổi cờ `-I` sang board đó mà không cần sửa một dòng nào trong `Port.c`! Đây chính là tinh hoa của tính **Portability (Khả năng di chuyển mã nguồn)** trong AUTOSAR.
4. **Bằng chứng Giai Đoạn Tiền Xử Lý (Preprocessed Output `gcc -E`):**
   * Khi chạy lệnh tiền xử lý của trình biên dịch: `arm-none-eabi-gcc -E Port.c -o Port.i`
   * Mở file trung gian `Port.i`, toàn bộ khai báo từ `Port_ConfigTypes.h`, `Port_Cfg.h`, `Port.h` đều được bộ tiền xử lý copy và trải phẳng (flatten) đặt ngay phía trên mã nguồn của `Port.c` trước khi trình biên dịch tạo ra mã máy `.o`.

---

##### 💡 Kiến Trúc Cốt Lõi: Vì Sao AUTOSAR MCAL Không Dùng Macro Đăng Ký Driver (Như Linux module_init hay Zephyr DEVICE_DEFINE)?

Một câu hỏi kinh điển mà các kỹ sư chuyển từ mảng Linux nhúng hoặc RTOS (FreeRTOS, Zephyr, RT-Thread) sang AUTOSAR thường đặt ra là:  
*"Trong Linux có `module_platform_driver()`, trong Zephyr có `DEVICE_DEFINE()`, trong RT-Thread có `INIT_DEVICE_EXPORT()`. Vậy trong AUTOSAR MCAL, macro nào dùng để đăng ký driver vào hệ thống?"*

Câu trả lời là: **Trong chuẩn AUTOSAR Classic MCAL, HOÀN TOÀN KHÔNG CÓ macro đăng ký driver động!**  
*(Lưu ý: Bạn có thể từng thấy các macro đăng ký đối tượng trong AUTOSAR như `TASK(TaskName)`, `ISR(IsrName)`, `ISR_ADDR()` — nhưng đó là macro thuộc tầng Hệ Điều Hành OSEK OS, hoàn toàn không thuộc tầng MCAL Driver).*

Sự vắng mặt này là một **quyết định thiết kế có chủ đích (Deliberate Architectural Decision)** nhằm phục vụ tiêu chuẩn an toàn chức năng ô tô cao nhất (**ISO 26262 ASIL-D**):

```
┌────────────────────────────────────────────────────────────────────────────────────────┐
│               VÌ SAO AUTOSAR CLASSIC NÓI "KHÔNG" VỚI MACRO ĐĂNG KÝ DRIVER?             │
├────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                        │
│ 1. THỨ TỰ CẤP NGUỒN & CLOCK BẮT BUỘC XÁC ĐỊNH 100% (Deterministic Power Sequencing)   │
│    • Cơ chế Linker Section tự động đăng ký của Linux/Zephyr khiến thứ tự nạp driver    │
│      phụ thuộc vào Linker hoặc vị trí file biên dịch.                                  │
│    • Trên xe hơi: Mcu (cấp Clock) phải chạy trước -> Port (khóa chân PinMux về mức an  │
│      toàn) phải chạy ngay sau -> rồi mới tới Dio, Gpt, Can.                            │
│    • Nếu để tự đăng ký ngẫu nhiên: Chân IC trôi nổi (Floating) có thể đóng nhầm relay  │
│      bơm xăng, kích nhầm van phanh ABS hoặc nổ túi khí ngay khi vừa bật chìa khóa!     │
│                                                                                        │
│ 2. TRIỆT TIÊU RỦI RO BẢNG CON TRỎ HÀM ĐỘNG TRONG RAM (Zero Dynamic Function Tables)   │
│    • Đăng ký động đòi hỏi RAM phải lưu trữ mảng struct con trỏ hàm driver.            │
│    • Môi trường xe hơi đầy rẫy xung sét, nhiễu điện từ (EMI) và hạt neutron vũ trụ    │
│      gây hiện tượng nhảy bit ngẫu nhiên trong RAM (Single Event Upset - SEU).          │
│    • Nếu con trỏ hàm driver bị nhảy bit -> CPU nhảy vào vùng nhớ rác -> ECU crash khi  │
│      xe đang chạy ở vận tốc 120 km/h. AUTOSAR ép buộc 100% Direct Function Call cố định│
│      tại vùng nhớ Flash Code (Read-Only).                                              │
│                                                                                        │
│ 3. CƠ CHẾ KHỞI TẠO TẬP TRUNG TƯỜNG MINH QUA EcuM (Centralized Deterministic Sequence)  │
│    • Thay vì driver tự "len lén" đăng ký mình vào hệ thống, AUTOSAR giao quyền chỉ huy │
│      tuyệt đối cho module EcuM (ECU State Manager).                                    │
│    • EcuM gọi trực tiếp các hàm Init theo 2 giai đoạn thiết quân luật:                  │
│        Giai đoạn 1: EcuM_AL_DriverInitZero()  (Chỉ chạy Det, trước khi bật OS)         │
│        Giai đoạn 2: EcuM_AL_DriverInitOne()   (Mcu -> Port -> Gpt -> Wdg -> Adc -> Can)│
│                                                                                        │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

**Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**  
Hãy kiểm chứng file [as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c: L220-L285](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L220-L285). Toàn bộ các driver MCAL được khởi tạo bằng lời gọi hàm trực tiếp tường minh, nhận cấu hình tĩnh từ struct `ConfigPtr`, không hề qua bất kỳ macro đăng ký trung gian nào:

```c
// File: as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c
void EcuM_AL_DriverInitOne(const EcuM_ConfigType *ConfigPtr)
{
#if defined(USE_MCU)
    Mcu_Init(ConfigPtr->McuConfig);                   /* Bước 1: Khởi động PLL Clock */
    (void) Mcu_InitClock(ConfigPtr->McuConfig->McuDefaultClockSettings);
    while (Mcu_GetPllStatus() != MCU_PLL_LOCKED);    /* Chờ Clock khóa pha ổn định */
    Mcu_DistributePllClock();
#endif

#if defined(USE_PORT)
    Port_Init(ConfigPtr->PortConfig);                 /* Bước 2: Khóa chân PinMux về trạng thái an toàn */
#endif

#if defined(USE_GPT)
    Gpt_Init(ConfigPtr->GptConfig);                   /* Bước 3: Bật Hardware Timers */
#endif

#if defined(USE_WDG)
    Wdg_Init(ConfigPtr->WdgConfig);                   /* Bước 4: Kích hoạt chó canh cổng Watchdog */
#endif

#if defined(USE_ADC)
    Adc_Init(ConfigPtr->AdcConfig);                   /* Bước 5: Bật bộ chuyển đổi ADC */
#endif

#if defined(USE_CAN)
    Can_Init(ConfigPtr->CanConfig);                   /* Bước 6: Khởi tạo CAN Controller */
#endif
}
```

---

#### 2. Giải Phẫu Cấu Trúc Nội Tại Của Một File Driver `<Module>.c`

Mọi file triển khai MCAL chuẩn mực (như `Port.c`, `Can.c`, `Dio.c`, `Mcu.c`) đều tuân thủ nghiêm ngặt **bố cục 8 phân vùng kinh điển (8-Section Blueprint)**:

```c
/* =================================================================================================
 * PHÂN VÙNG 1: FILE HEADER, TRACEABILITY & REVISION
 * Ghi nhận bản quyền, lịch sử chỉnh sửa, và liên kết mã định danh tiêu chuẩn AUTOSAR SWS (@req)
 * ================================================================================================= */
/** @file Can.c
 *  @brief CAN MCAL Driver Implementation for STM32F1 / MPC56xx
 *  @req CAN001, CAN011, CAN024 (Ánh xạ trực tiếp tới đặc tả AUTOSAR SWS CAN Driver)
 */

/* =================================================================================================
 * PHÂN VÙNG 2: INCLUDES (HỆ THỐNG HEADER PHỤ THUỘC)
 * Tuân thủ thứ tự: Types chuẩn -> Header module -> Error Trace (DET/DEM) -> Phần cứng (CMSIS/IP)
 * ================================================================================================= */
#include "Std_Types.h"       /* Kiểu dữ liệu chuẩn AUTOSAR (uint8, Std_ReturnType, E_OK...) */
#include "Can.h"             /* Giao diện chuẩn của chính module */
#include "Can_Cbk.h"         /* Prototype callback gọi lên CanIf */
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"             /* Trình bắt lỗi phát triển Default Error Tracer */
#endif
#include "stm32f10x_can.h"   /* Thanh ghi phần cứng chip (Hardware Register Map / CMSIS) */

/* =================================================================================================
 * PHÂN VÙNG 3: VERSION CHECKING & MISRA-C PRAGMAS
 * Đảm bảo file .c và file .h hoàn toàn khớp phiên bản tại thời điểm biên dịch
 * ================================================================================================= */
#if (CAN_SW_MAJOR_VERSION != CAN_H_SW_MAJOR_VERSION)
#error "Can.c and Can.h version mismatch!"
#endif

/* =================================================================================================
 * PHÂN VÙNG 4: LOCAL MACROS & HARDWARE REGISTER BITMASKS
 * Định nghĩa các mặt nạ bit phục vụ thao tác trực tiếp lên thanh ghi ngoại vi
 * ================================================================================================= */
#define CAN_MCR_INRQ_BIT      ((uint32)0x00000001)  /* Bit yêu cầu vào chế độ Initialization */
#define CAN_TSR_TME0_BIT      ((uint32)0x04000000)  /* Cờ báo Mailbox 0 đang trống (Empty) */

/* =================================================================================================
 * PHÂN VÙNG 5: STATIC LOCAL VARIABLES & STATE MACHINE
 * Biến trạng thái toàn cục nội bộ (Private) quản trị vòng đời driver
 * ================================================================================================= */
static Can_DriverStateType  _Can_DriverState = CAN_UNINIT; /* Trạng thái khởi tạo của driver */
static const Can_ConfigType *_Can_ConfigPtr   = NULL_PTR;   /* Con trỏ lưu cấu hình Post-Build */

/* =================================================================================================
 * PHÂN VÙNG 6: LOCAL / PRIVATE FUNCTION DECLARATIONS (STATIC)
 * Các hàm tiện ích thao tác phần cứng cấp thấp, không export ra bên ngoài
 * ================================================================================================= */
static void Can_Hw_EnterInitMode(uint8 controllerId);
static void Can_Hw_LeaveInitMode(uint8 controllerId);

/* =================================================================================================
 * PHÂN VÙNG 7: STANDARD PUBLIC AUTOSAR API DEFINITIONS
 * Các API chuẩn được quy định trong tài liệu AUTOSAR SWS. Mỗi hàm đều gồm 3 bước chuẩn:
 * 1. DET Validation -> 2. Critical Section & Hardware Register Access -> 3. State Transition
 * ================================================================================================= */
void Can_Init(const Can_ConfigType *Config)
{
    /* Bước 1: DET Validation (Kiểm tra tham số đầu vào và trạng thái driver) */
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    if (Config == NULL_PTR) {
        Det_ReportError(MODULE_ID_CAN, 0, CAN_INIT_API_ID, CAN_E_PARAM_POINTER);
        return;
    }
    if (_Can_DriverState != CAN_UNINIT) {
        Det_ReportError(MODULE_ID_CAN, 0, CAN_INIT_API_ID, CAN_E_TRANSITION);
        return;
    }
#endif

    /* Bước 2: Thao tác thanh ghi phần cứng (Ghi cấu hình Bit Timing, Filters, Mailboxes) */
    Can_Hw_EnterInitMode(0);
    /* Ghi các thanh ghi phần cứng thực tế */
    Can_Hw_LeaveInitMode(0);

    /* Bước 3: Cập nhật trạng thái driver sang READY */
    _Can_ConfigPtr = Config;
    _Can_DriverState = CAN_READY;
}

/* =================================================================================================
 * PHÂN VÙNG 8: HARDWARE INTERRUPT SERVICE ROUTINES (ISRs)
 * Điểm đón ngắt phần cứng, xóa cờ ngắt, đọc dữ liệu và bắn tín hiệu lên tầng trên
 * ================================================================================================= */
void Can_RxIsr(void)
{
    /* Đọc dữ liệu từ thanh ghi FIFO/Mailbox phần cứng */
    /* Xóa cờ ngắt phần cứng */
    /* Gọi hàm thông báo ngược lên Interface: CanIf_RxIndication() */
}
```

---

#### 3. Cẩm Nang 4 Bước Đọc Hiểu & Trace Code Một File MCAL Dành Cho Kỹ Sư

Khi bắt đầu nghiên cứu một file driver MCAL mới, **tuyệt đối không đọc tuần tự từ dòng đầu tiên đến dòng cuối cùng**. Hãy áp dụng quy trình 4 bước chuẩn sau:

* 🧭 **Bước 1: Đọc `<Module>_Types.h` (hoặc `<Module>_ConfigTypes.h`) và `<Module>_Cfg.h` trước tiên (Data-First Approach)**
  * 💡 *Lưu ý thực chiến:* Trong file source `<Module>.c`, bạn sẽ không thấy dòng `#include "<Module>_Cfg.h"` trực tiếp mà nó được bao hàm gián tiếp qua `<Module>.h` (theo quy tắc bắc cầu `@req PORT131` & `@req PORT130`).
  * Tìm hiểu cấu trúc struct `ConfigType` để biết driver cần những tham số gì từ phần cứng (Địa chỉ base register, tần số clock, baudrate, số lượng kênh).
  * Kiểm tra các cờ `#define` trong `_Cfg.h` để biết tính năng nào đang bật (`STD_ON`) hoặc tắt (`STD_OFF`).
* 🧭 **Bước 2: Phân tích hàm `<Module>_Init()` trong `<Module>.c` (Hardware-Binding)**
  * Đây là hàm quan trọng nhất trong file! Tìm xem driver ghi vào thanh ghi điều khiển nào của chip để cấp clock, chọn chế độ (Run/Reset), và ánh xạ chân vật lý.
  * Mở datasheet / Reference Manual của chip đối chiếu trực tiếp địa chỉ offset và các bit trong thanh ghi.
* 🧭 **Bước 3: Phân tích các hàm nghiệp vụ chính (Task-Driven Control)**
  * Nếu là module I/O: Đọc hàm `Read` và `Write`.
  * Nếu là module truyền thông: Đọc hàm `Write / Transmit` để xem dữ liệu từ phần mềm được nhồi vào Mailbox / Buffer phần cứng như thế nào.
* 🧭 **Bước 4: Phân tích luồng bất đồng bộ (Event-Driven & Scheduled Flow)**
  * Tìm các hàm `MainFunction` (nếu driver chạy chế độ Polling theo chu kỳ) hoặc các hàm `_Isr` (nếu driver chạy chế độ ngắt).
  * Chú ý điểm bàn giao dữ liệu: MCAL gọi hàm callback nào của tầng trên (`<Module>If_...`) để đẩy dữ liệu lên hệ thống.

---

#### 4. 6 Nhóm Function Cốt Lõi Xuất Hiện Trong Mọi Driver MCAL (Function Archetypes)

Mọi API trong toàn bộ đặc tả MCAL của AUTOSAR đều thuộc về một trong 6 nhóm chức năng nền tảng sau:

```
┌────────────────────────────────────────────────────────────────────────────────────────┐
│                        6 NHÓM FUNCTION CỐT LÕI CỦA DRIVER MCAL                         │
├────────────────────────────────────────────────────────────────────────────────────────┤
│ 1. Initialization & Lifecycle : <Mod>_Init(), <Mod>_DeInit()                           │
│ 2. Mode & State Control       : <Mod>_SetMode(), <Mod>_GetStatus()                     │
│ 3. Runtime Data Transfer      : <Mod>_Read...(), <Mod>_Write...(), <Mod>_Transmit...() │
│ 4. Scheduled Polling Functions: <Mod>_MainFunction...()                                │
│ 5. Interrupt & Callbacks      : <Mod>_Isr(), <Mod>_EnableNotification()                │
│ 6. Dynamic Reconfiguration    : <Mod>_Set...Direction(), <Mod>_Set...Mode()            │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

1. **Nhóm Khởi tạo & Vòng đời (Initialization & Lifecycle):**
   * Đại diện: `<Mod>_Init(const <Mod>_ConfigType *ConfigPtr)`, `<Mod>_DeInit(void)`.
   * Vai trò: Đưa ngoại vi từ trạng thái Reset vào trạng thái vận hành chuẩn; thiết lập các thanh ghi cấu hình cơ bản. Bắt buộc kiểm tra `DET` và lưu con trỏ cấu hình nội bộ.
2. **Nhóm Quản lý Chế độ & Trạng thái (Mode & State Control):**
   * Đại diện: `<Mod>_SetMode(<Mod>_ModeType Mode)`, `<Mod>_GetStatus(void)`.
   * Vai trò: Chuyển đổi trạng thái nguồn/hoạt động của ngoại vi (vd: Normal, Sleep, Stop, Standby) và trả về trạng thái máy trạng thái nội bộ.
3. **Nhóm Thao tác Dữ liệu Runtime (Data Transfer):**
   * Đại diện: `<Mod>_ReadChannel()`, `<Mod>_WriteChannel()`, `<Mod>_Write()`, `<Mod>_SyncTransmit()`, `<Mod>_AsyncTransmit()`.
   * Vai trò: Tương tác trực tiếp với thanh ghi đệm dữ liệu (Data Buffers, FIFOs, Latches). Thực thi theo cơ chế đồng bộ (chặn chờ hoàn tất) hoặc bất đồng bộ (ghi vào hàng đợi phần cứng rồi thoát ngay).
4. **Nhóm Lập lịch Phần cứng & Polling (Scheduled MainFunctions):**
   * Đại diện: `<Mod>_MainFunction()`, `<Mod>_MainFunction_Read()`, `<Mod>_MainFunction_Write()`.
   * Vai trò: Được SchM (Basic Software Scheduler) hoặc OS Task gọi định kỳ (chu kỳ 1ms, 5ms, 10ms) để thăm dò trạng thái cờ phần cứng, quét timeout hoặc quản lý máy trạng thái nền khi không sử dụng ngắt.
5. **Nhóm Xử lý Ngắt & Thông báo (ISRs & Notification Callbacks):**
   * Đại diện: `<Mod>_Isr()`, `<Mod>_EnableNotification()`, `<Mod>_DisableNotification()`.
   * Vai trò: Trực tiếp tiếp nhận cờ ngắt phần cứng từ NVIC/Interrupt Controller, xóa cờ ngắt, và bắn tín hiệu callback lên BSW Interface (`CanIf`, `Spi`, `Dio`).
6. **Nhóm Cấu hình Lại Runtime (Dynamic Reconfiguration):**
   * Đại diện: `Port_SetPinDirection()`, `Port_SetPinMode()`, `Adc_SetupResultBuffer()`.
   * Vai trò: Cho phép thay đổi cấu hình phần cứng ngay trong khi ECU đang chạy (nếu tính năng này được cấp phép bằng macro `STD_ON` trong file `_Cfg.h`).

---

Dưới đây là phân tích chi tiết từng module MCAL cốt lõi, bám sát **Khối phần cứng đại diện (Silicon IP)** và **chức năng cụ thể theo từng nhóm Function quan trọng**.

---

### 9.1 Trọng Trách Kỹ Nghệ: Thứ Tự Khởi Tạo Chuẩn Của 9 Module MCAL Trong Chu Trình EcuM (Hardware Dependency & Power-On Sequencing)

> 📌 **Ghi chú ranh giới kiến trúc (Architectural Scope Notice):**  
> Chuyên đề 02 xoáy sâu chuyên biệt vào **Nhân hệ điều hành (AUTOSAR OS)** và **Tầng trừu tượng vi điều khiển (MCAL Drivers)**.  
> • **Bản chất bị động của MCAL (Passive Implementation):** Các module MCAL (`Mcu`, `Wdg`, `Port`, `Dio`, `Gpt`, `Fls`, `Spi`, `Adc`, `Can`) chỉ là tập hợp các hàm thao tác trực tiếp lên thanh ghi phần cứng vi điều khiển. Chúng **hoàn toàn không có tiến trình độc lập và không thể tự khởi chạy**.  
> • **EcuM là nhạc trưởng điều phối (Active Orchestrator):** Việc phân tích các giai đoạn `DriverInitZero`, `DriverInitOne`, `StartupTwo` là để mô tả **ngữ cảnh thực thi (Caller Context)** do tầng dịch vụ quản lý trạng thái xe **`EcuM` (ECU State Manager — thuộc Tầng BSW Service Layer)** chủ động điều phối.  
> • **Quy tắc chú thích:** Trong toàn bộ mục này, mọi hàm và module **không thuộc tầng MCAL** (như `EcuM`, `StartOS`, `CanIf`, `Com`, `PduR`, `NvM`, `Fee`, `BswM`) đều được **mở ngoặc ghi chú rõ tầng kiến trúc** để bạn đọc phân định rạch ròi ranh giới phân tầng chuẩn AUTOSAR.

---

Trong các hệ điều hành thông thường (Linux, Windows, RTOS đơn giản), các driver thiết bị thường có thể được nạp động hoặc khởi tạo theo thứ tự bất kỳ thông qua danh sách liên kết hoặc macro gom section (`.initcall`). Tuy nhiên, trong kiến trúc ô tô **AUTOSAR Classic (ISO 26262 ASIL-D)**, **thứ tự khởi tạo các module MCAL là một quy trình xác định tuyệt đối (Strict Deterministic Sequencing)** do `EcuM` `[BSW Service Layer]` chỉ huy. 

Nếu kỹ sư gọi sai thứ tự khởi tạo dù chỉ một bước (ví dụ: gọi `Can_Init()` trước `Port_Init()`, hoặc gọi `Port_Init()` trước `Mcu_Init()`), hệ thống sẽ đối mặt với các lỗi phần cứng nghiêm trọng: **Bus Fault**, **Data Abort**, **Lockup Core**, hoặc **bắn tín hiệu rác (Glitch) gây chập mạng toàn xe**.

---

#### 1. Sơ Đồ Chuỗi Phụ Thuộc Phần Cứng (Silicon Dependency Pipeline)

Mỗi vi điều khiển (Microcontroller) vận hành theo một cây phụ thuộc vật lý từ mức Silicon: không thể truy cập thanh ghi nếu chưa có Clock; không thể truyền tín hiệu ra chân chip nếu PinMux chưa nối; không thể giao tiếp mạng nếu transceiver chưa được cấp điện.

```
┌────────────────────────────────────────────────────────────────────────────────────────────────────────┐
│                      CHUỖI PHỤ THUỘC PHẦN CỨNG 3 GIAI ĐOẠN CỦA 9 MODULE MCAL CỐT LÕI                   │
├────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                        │
│  [GIAI ĐOẠN 1: EcuM_AL_DriverInitZero (Callout thuộc BSW Service Layer — Pre-OS Early)]                │
│  ┌────────────────────────┐      ┌────────────────────────┐                                            │
│  │ 1. Mcu Driver (Mcu.h)  │ ───► │ 2. Wdg Driver (Wdg.h)  │                                            │
│  │ [MCAL] Cấp Clock, PLL  │      │ [MCAL] Bật Wdg an toàn │                                            │
│  └────────────────────────┘      └────────────────────────┘                                            │
│                │                                                                                       │
│                ▼                                                                                       │
│  [GIAI ĐOẠN 2: EcuM_AL_DriverInitOne (Callout thuộc BSW Service Layer — Pre-OS Infrastructure)]        │
│  ┌────────────────────────┐      ┌────────────────────────┐      ┌────────────────────────┐            │
│  │ 3. Port Driver (Port.h)│ ───► │ 4. Dio Driver (Dio.h)  │ ───► │ 5. Gpt Driver (Gpt.h)  │            │
│  │ [MCAL] PinMux, nối chân│      │ [MCAL] Mức logic an toàn│     │ [MCAL] Nhịp OS Tick    │            │
│  └────────────────────────┘      └────────────────────────┘      └────────────────────────┘            │
│                │                                                                                       │
│                ▼                                                                                       │
│  ┌────────────────────────┐                                                                            │
│  │ 6. Fls Driver (Fls.h)  │                                                                            │
│  │ [MCAL] Mở Flash Memory │                                                                            │
│  └────────────────────────┘                                                                            │
│                │                                                                                       │
│                ▼ ──► [StartOS(OSDEFAULTAPPMODE) — Lời gọi hàm thuộc Tầng AUTOSAR OS Kernel]            │
│                                                                                                        │
│  [GIAI ĐOẠN 3: EcuM_StartupTwo (Task khởi động thuộc BSW Service Layer — Post-OS Runtime)]             │
│  ┌────────────────────────┐      ┌────────────────────────┐      ┌────────────────────────┐            │
│  │ 7. Spi Driver (Spi.h)  │ ───► │ 8. Adc Driver (Adc.h)  │ ───► │ 9. Can Driver (Can.h)  │            │
│  │ [MCAL] Giao tiếp SBC   │      │ [MCAL] Đo điện áp bình │      │ [MCAL] Mở CAN Bus xe   │            │
│  └────────────────────────┘      └────────────────────────┘      └────────────────────────┘            │
│                                                                                                        │
└────────────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

#### 2. Bóc Tách Bản Chất Kỹ Nghệ Từng Giai Đoạn Khởi Tạo Trong EcuM

##### 🔹 Giai đoạn 1: `EcuM_AL_DriverInitZero` `[BSW Service Layer Callout — Pre-OS Early]`
Thực thi ngay sau `Reset_Handler` trong ngữ cảnh của `main()`, khi CPU vừa bật nguồn, Stack Pointer ở mức tối thiểu, chưa có biến cấu hình phức tạp:
1. **Module 1 — `Mcu_Init(&Mcu_Config)` `[Tầng MCAL]`: (Bắt buộc vị trí Số 1)**  
   - **Tại sao bắt buộc đầu tiên?** Khi MCU vừa được cấp điện, CPU chạy bằng mạch dao động nội RC tốc độ thấp (ví dụ STM32 chạy HSI 8 MHz, AURIX chạy EVR 100 MHz). Mọi khối ngoại vi (CAN, SPI, ADC, Port) **đều bị ngắt clock hoàn toàn (Clock Gating) để tiết kiệm điện**.  
   - Nếu bạn cố tình đọc/ghi thanh ghi của bất kỳ module nào khác trước khi `Mcu_Init()` cấu hình thạch anh ngoài (HSE/OSC) và khóa xung bộ nhân tần PLL (`Mcu_DistributePllClock()`), CPU sẽ phát sinh lỗi **Bus Fault** hoặc thanh ghi không nhận giá trị do không có xung nhịp điều khiển Flip-Flop!
2. **Module 2 — `Wdg_Init(&Wdg_Config)` `[Tầng MCAL]`: (Bắt buộc vị trí Số 2)**  
   - **Tại sao phải kích hoạt sớm?** Ngay sau khi MCU có xung nhịp ổn định, Watchdog phần cứng nội bộ (như STM32 IWDG nuôi bằng thạch anh độc lập LSI, hoặc Infineon Safety Watchdog SWT) phải được cấu hình ngay lập tức với một ngưỡng thời gian đủ dài (Initial Timeout, vd: 500ms).  
   - Điều này đảm bảo: Nếu quá trình khởi tạo các module phức tạp phía sau bị kẹt vòng lặp vô tận (Infinite Loop / Deadlock), phần cứng Watchdog sẽ tự động cưỡng chế Reset chip để đưa xe về trạng thái an toàn (Fail-Safe), không để ECU bị "chết đơ" (Bricked state).

---

##### 🔹 Giai đoạn 2: `EcuM_AL_DriverInitOne` `[BSW Service Layer Callout — Pre-OS Infrastructure]`
Thực thi trước lệnh `StartOS()`, chịu trách nhiệm chuẩn bị đầy đủ hạ tầng I/O và định thời phần cứng:
3. **Module 3 — `Port_Init(&Port_Config)` `[Tầng MCAL]`: (Bắt buộc trước Dio, Can, Spi, Adc)**  
   - **Tại sao phải trước tất cả ngoại vi giao tiếp?** Con chip vật lý chỉ có một số lượng chân IC hữu hạn, nhưng bên trong có hàng trăm kênh ngoại vi. Khối **Pin Multiplexer (PinMux / AFIO)** chính là chiếc cầu dao quyết định chân vật lý số $N$ đang được nối vào mạch GPIO, chân CAN_TX, hay chân SPI_CLK.  
   - Nếu `Can_Init()` hoặc `Spi_Init()` chạy trước `Port_Init()`, ngoại vi bên trong dù có gửi bit dữ liệu thì tín hiệu cũng bị chặn lại ở khối dồn kênh nội bộ, chân chip vẫn ở trạng thái thả nổi (Floating / High-Z) hoặc sai mức logic!
4. **Module 4 — `Dio_Init()` `[Tầng MCAL]`: (Ngay sau Port)**  
   - Sau khi `Port_Init()` đã mở mạch đệm xuất cho các chân I/O số, `Dio` thiết lập ngay các giá trị logic mặc định ban đầu: bật nguồn Transceiver ngoài, hạ mức chân Reset của IC ngoại vi, tắt rơ-le cao áp.
5. **Module 5 — `Gpt_Init(&Gpt_Config)` `[Tầng MCAL]`: (Trước StartOS)**  
   - Khởi tạo các bộ đếm phần cứng (Hardware Timer / Prescalers). Điều này là bắt buộc để chuẩn bị bộ đếm thời gian thực cho OS Timer Tick (khi OS không dùng SysTick mà dùng Hardware Timer kênh riêng), hoặc dùng làm timebase đo đạc hiệu năng boot.
6. **Module 6 — `Fls_Init(&Fls_Config)` `[Tầng MCAL]`: (Khởi tạo bộ nhớ Flash)**  
   - Khởi tạo bộ điều khiển bộ nhớ Flash (Flash Memory Controller), cấu hình thời gian trễ đọc Flash (Wait States) tương thích với tần số PLL mới, và cấp nguồn cho Charge Pump để sẵn sàng cho các dịch vụ bộ nhớ `Fee` `[Tầng ECU Abstraction Layer]` và `NvM` `[Tầng BSW Service Layer]` ở giai đoạn sau.
   - ⚠️ *(Lưu ý: `Fls` là driver MCAL duy nhất ở đây; các module quản lý dữ liệu như `Fee` và `NvM` thuộc các tầng trên, không thuộc MCAL).*

> 🚪 **Điểm chuyển giao quyền lực:**  
> Sau khi `EcuM_AL_DriverInitOne()` kết thúc, hàm `main()` gọi **`StartOS(OSDEFAULTAPPMODE)`** `[Thuộc Tầng AUTOSAR OS Kernel — không thuộc MCAL]`. Lệnh này chuyển CPU từ chế độ chạy tuần tự đơn luồng sang chế độ đa nhiệm thời gian thực với phân quyền Task/Stack. Hàm này không bao giờ trả về (Never Returns).

---

##### 🔹 Giai đoạn 3: `EcuM_StartupTwo` `[BSW Service Layer Task — Post-OS Runtime]`
Thực thi bên trong Task khởi động đầu tiên (vd: `Task_Startup` hoặc `SchM_Startup`) sau khi nhân hệ điều hành `StartOS()` đã vận hành đa nhiệm:
7. **Module 7 — `Spi_Init(&Spi_Config)` `[Tầng MCAL]`: (Bus đồng bộ chip ngoại vi)**  
   - Giao tiếp bus đồng bộ tốc độ cao với các chip ngoại vi trên bo mạch: System Basis Chip (SBC nguồn đa kênh), chip giám sát an toàn ngoài, hoặc bộ điều khiển cầu H. Phải khởi tạo SPI trước để đánh thức SBC và bật nguồn cho các mạng truyền thông ngoài.
8. **Module 8 — `Adc_Init(&Adc_Config)` `[Tầng MCAL]`: (Bộ đọc tương tự - số)**  
   - Cấu hình bộ chuyển đổi tương tự - số, bộ tuần tự Sequencer và DMA Stream. Khi này nguồn điện trên bo mạch đã đạt trạng thái ổn định tuyệt đối (Power Supply Settling Time), đảm bảo kết quả đo điện áp ắc-quy (KL30/KL15) và cảm biến không bị sai lệch do sụt áp lúc khởi động.
9. **Module 9 — `Can_Init(&Can_Config)` `[Tầng MCAL]`: (Module khởi tạo cuối cùng)**  
   - **Tại sao CAN lại khởi tạo cuối cùng?** Bộ điều khiển CAN kết nối trực tiếp vào xương sống mạng toàn xe. Nếu bạn khởi tạo CAN quá sớm khi mà các hàm Callback của `CanIf` `[Tầng ECU Abstraction Layer]`, bộ định tuyến của `PduR` `[Tầng BSW Service Layer]`, và các tín hiệu logic xe của `Com` `[Tầng BSW Service Layer]` chưa sẵn sàng, CAN controller có thể vô tình gửi ra các bản tin rác hoặc phản hồi ACK sai, gây nhiễu loạn toàn bộ mạng CAN xe và kích hoạt lỗi Bus Off.  
   - Do đó, `Can_Init()` luôn được gọi trong `EcuM_StartupTwo`, ngay trước khi `CanIf_Init()` `[ECU Abstraction]` và `Com_Init()` `[BSW Service Layer]` bắt đầu chu kỳ gửi nhận dữ liệu.

---

#### 3. Bảng Tổng Hợp 9 Module MCAL Theo Thứ Tự Khởi Tạo Khắt Khe Của EcuM

| Thứ Tự | Module MCAL | Tệp Header | Khối Silicon IP Đại Diện | Giai Đoạn EcuM *(BSW Service Caller)* | Hậu Quả Phần Cứng Nếu Khởi Tạo Sai Thứ Tự |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | **Mcu Driver** `[MCAL]` | `Mcu.h` | Clock Gen (CGM, PLL), Reset & PMU | `DriverInitZero` `[Service Callout]` | **Bus Fault / Data Abort:** Ngoại vi khác không có clock, thanh ghi bị khóa cứng. |
| **2** | **Wdg Driver** `[MCAL]` | `Wdg.h` | Hardware Watchdogs (IWDG / SWT) | `DriverInitZero` `[Service Callout]` | **Bricked ECU:** Mất bảo vệ an toàn nếu chuỗi khởi tạo bị kẹt vòng lặp vô tận. |
| **3** | **Port Driver** `[MCAL]`| `Port.h` | Pin Multiplexer (PinMux) & AFIO | `DriverInitOne` `[Service Callout]` | **Tín hiệu cô lập:** Chân chip không nối với ngoại vi, tín hiệu CAN/SPI bị thả nổi. |
| **4** | **Dio Driver** `[MCAL]` | `Dio.h` | GPIO Data Registers & Atomic Bits | `DriverInitOne` `[Service Callout]` | **Sai trạng thái an toàn:** Rơ-le hoặc nguồn cảm biến bật sai thời điểm gây sốc điện. |
| **5** | **Gpt Driver** `[MCAL]` | `Gpt.h` | Hardware Timers & Prescalers | `DriverInitOne` `[Service Callout]` | **Mất nhịp OS:** OS không có Hardware Counter để tính Timer Tick và Alarms. |
| **6** | **Fls Driver** `[MCAL]` | `Fls.h` | Flash Memory Controller & Charge Pump | `DriverInitOne` `[Service Callout]` | **Flash Wait State sai:** CPU đọc sai opcode khi tăng tốc PLL, crash hệ thống. |
| **7** | **Spi Driver** `[MCAL]` | `Spi.h` | Synchronous Serial Controller & DMA | `StartupTwo` `[Service Task]` | **Chip ngoại vi không hoạt động:** IC nguồn SBC hoặc transceiver chưa được kích hoạt. |
| **8** | **Adc Driver** `[MCAL]` | `Adc.h` | ADC Core, S&H, Analog Mux, Sequencer | `StartupTwo` `[Service Task]` | **Đo sai số:** Đọc ADC khi điện áp nguồn chưa ổn định sinh ra giá trị rác. |
| **9** | **Can Driver** `[MCAL]` | `Can.h` | CAN Protocol Engine & Message RAM | `StartupTwo` `[Service Task]` | **Bắn frame rác mạng xe:** Bắn frame lỗi lên CAN bus khi BSW ComStack chưa sẵn sàng. |

---

### 9.2 Module 1 — Microcontroller Driver (`Mcu.h`): Khối Clock Gen (PLL), Reset & Power Management

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Clock Generation Module (CGM: Oscillators, Phase-Locked Loop - PLL, Clock Trees), Reset Generation Module (RGM), & Power Management Controller (PMC/PMU)**.
  * **STM32 (ST):** Khối **RCC (Reset and Clock Control)** và **PWR (Power Control)**.
  * **MPC56xx / S32K (NXP):** Khối **CGM**, **ME (Mode Entry Controller)**, và **RGM**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **SCU (System Control Unit)** gồm CCU và RCUC.

* **Bản chất phần cứng:** Tiếp nhận dao động thạch anh ngoại (HSE), nhân tần qua mạch analog PLL lên tần số lõi (72MHz đến 300MHz), chia xung xuống các bus AHB/APB. Mạch giám sát điện áp Brown-Out Reset bảo vệ bộ nhớ và mạch Power Management điều khiển các chế độ Sleep/Stop/Standby.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo Xung Nhịp (`Mcu_Init`, `Mcu_InitClock`, `Mcu_DistributePllClock`):**
    * `void Mcu_Init(const Mcu_ConfigType *ConfigPtr);`
    * `Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting);`
    * `Std_ReturnType Mcu_DistributePllClock(void);`
    * **Chức năng:** Kích hoạt bộ dao động ngoại HSE, thiết lập hệ số nhân chia của mạch PLL và chuyển đổi nguồn cấp xung nhịp chính của CPU sang PLL sau khi xung nhịp đã ổn định.
  * 🔧 **Nhóm Giám sát Khóa Pha & Truy vấn Reset (`Mcu_GetPllStatus`, `Mcu_GetResetReason`):**
    * `Mcu_PllStatusType Mcu_GetPllStatus(void);`
    * `Mcu_ResetType Mcu_GetResetReason(void);`
    * **Chức năng:** Kiểm tra xem PLL đã khóa pha thành công hay chưa (`MCU_PLL_LOCKED`); đọc thanh ghi cờ reset phần cứng để biết nguyên nhân khởi động lại của ECU (Power-on, Watchdog, Software Reset) giúp `EcuM` xử lý Cold/Warm Start.
  * 🔧 **Nhóm Cưỡng bức Reset & Chế độ Nguồn (`Mcu_PerformReset`, `Mcu_SetMode`):**
    * `void Mcu_PerformReset(void);`
    * `void Mcu_SetMode(Mcu_ModeType McuMode);`
    * **Chức năng:** Kích hoạt chân reset nội của vi điều khiển bằng lệnh phần mềm (Software System Reset) hoặc chuyển vi điều khiển vào trạng thái tiết kiệm điện năng.

* **Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**
  * Trong [Mcu.c: L180-L240](../../as/com/as.infrastructure/arch/stm32f1/mcal/Mcu.c#L180-L240): Bật HSE, kiểm tra cờ `RCC_FLAG_HSERDY`, kích hoạt PLL với hệ số nhân 9 (`RCC_PLLMul_9` cho 72MHz) và chờ cờ `RCC_FLAG_PLLRDY` trước khi cấp cho hệ thống.

---

### 9.3 Module 2 — Watchdog Driver (`Wdg.h` & `WdgIf.h`): Khối Hardware Watchdog Timers

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Hardware Watchdog Timers (Independent Watchdog - IWDG, Window Watchdog - WWDG, Safe Watchdog - SWT)**.
  * **STM32 (ST):** Khối `IWDG` (thạch anh độc lập LSI 40kHz) và `WWDG` (APB1 clock).
  * **MPC56xx / S32K (NXP):** Khối **SWT (Software Watchdog Timer)**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **SMU (Safety Management Unit)** kết hợp CPU / System Watchdogs.

* **Bản chất phần cứng:** Bộ đếm lùi phần cứng (Free-running Down-Counter) chạy bằng xung nhịp riêng rẽ LSI. Nếu CPU bị treo hoặc main clock sập, Watchdog vẫn đếm và Reset cứng MCU. Window Watchdog cưỡng bức phải nạp lại trong một khung cửa sổ thời gian ($T_{min} < T < T_{max}$).

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Cấu hình Chế độ (`Wdg_Init`, `Wdg_SetMode`):**
    * `void Wdg_Init(const Wdg_ConfigType *ConfigPtr);`
    * `Std_ReturnType Wdg_SetMode(WdgIf_ModeType Mode);`
    * **Chức năng:** Khởi tạo thanh ghi timeout của Watchdog; hỗ trợ chuyển giữa 3 chế độ: `WDGIF_OFF_MODE`, `WDGIF_SLOW_MODE` (chu kỳ dài khi boot/flash), và `WDGIF_FAST_MODE` (chu kỳ nghiêm ngặt khi xe chạy).
  * 🔧 **Nhóm Nạp Lại Bộ Đếm / Đá Chó (`Wdg_SetTriggerCondition`):**
    * `void Wdg_SetTriggerCondition(uint16 timeout);`
    * **Chức năng:** Nạp lại giá trị đếm phần cứng (Reload counter / Kick dog) qua chuỗi ghi key chuyên dụng (vd: ghi `0xAAAA` vào `IWDG->KR`). Nếu hàm này không được gọi kịp thời bởi `WdgM`, phần cứng sẽ lập tức cưỡng chế Reset vi điều khiển.

---

### 9.4 Module 3 — Port Driver (`Port.h`): Khối Pin Multiplexer (PinMux) & I/O Pad Control

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Pin Multiplexer (PinMux) / I/O Pad Configuration Unit**.
  * **STM32 (ST):** Khối **AFIO (Alternate Function I/O)** (`AFIO->MAPR`) trên STM32F1; hoặc **Alternate Function Multiplexer** (`GPIOx_AFRL`/`GPIOx_AFRH`) trên STM32F4/F7/H7.
  * **MPC56xx / S32K (NXP):** Khối **SIU (System Integration Unit)** hoặc **SIUL2**, điều khiển bởi các thanh ghi **PCR (Pad Configuration Register)** hoặc **MSCR (Multiplexed Signal Configuration Register)**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **Port Logic & Pad Control** (`Pn_IOCRm` và `Pn_PDISC`).
  * **TI (Texas Instruments):** Khối **PINMUX / IOMUX Matrix**.

* **Bản chất phần cứng & Nguyên lý dồn kênh:**
  * Mạng lưới Multiplexers nằm giữa các module ngoại vi và các đệm chân vật lý (I/O Pads).
  * Quyết định: Chức năng dồn kênh (GPIO vs CAN vs SPI vs UART), đặc tính điện trở kéo (Pull-up / Pull-down / Floating), kiểu mạch ngõ ra (Push-Pull / Open-Drain), tốc độ quét xung (Slew Rate), và cô lập mạch đệm số (Analog Pad Disconnect khi chân làm đầu vào ADC).

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo (`Port_Init`):**
    * `void Port_Init(const Port_ConfigType *ConfigPtr);`
    * **Chức năng:** Duyệt qua toàn bộ danh sách cấu hình chân trong `ConfigPtr`, ghi trực tiếp vào các thanh ghi PinMux (`AFIO_MAPR`, `SIU_PCR`, `Pn_IOCR`) để ấn định chức năng ban đầu cho toàn bộ chân IC của ECU. Phải được gọi đầu tiên tại `StartupHook` trước mọi driver khác.
  * 🔧 **Nhóm Cấu hình Lại Runtime (`Port_SetPinDirection`, `Port_SetPinMode`):**
    * `void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);`
    * `void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);`
    * **Chức năng:** Cho phép phần mềm thay đổi hướng chân (*PORT_PIN_IN* sang *PORT_PIN_OUT*) hoặc chuyển đổi mode dồn kênh của chân pin trong lúc chạy (chỉ khả dụng khi macro `PORT_SET_PIN_DIRECTION_API` hoặc `PORT_SET_PIN_MODE_API` bật `STD_ON`).
  * 🔧 **Nhóm Khôi phục Cấu hình (`Port_RefreshPortDirection`):**
    * `void Port_RefreshPortDirection(void);`
    * **Chức năng:** Quét lại toàn bộ các chân không cho phép thay đổi hướng runtime và nạp lại giá trị hướng ban đầu, bảo vệ ECU trước lỗi nhiễu điện từ làm biến đổi thanh ghi.

* **Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**
  * Trên STM32F1, [Port.c: L116-L119](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L116-L119) nạp cấu hình remap PinMux AFIO:
    ```c
    for (int portIndex = 0; portIndex < configType->remapCount; portIndex++) {
        GPIO_PinRemapConfig(configType->remaps[portIndex], ENABLE);
    }
    ```
  * Cấu hình board STM32F107VC trong [Port_Cfg.c: L22-L27](../../as/com/as.application/board.stm32f107vc/common/Port_Cfg.c#L22-L27) dồn kênh chân CAN1 sang PB8/PB9 qua mảng `remaps[]` chứa phần tử `GPIO_Remap2_CAN1`.
  * Trên chip NXP MPC56xx, [Port.c: L98](../../as/com/as.infrastructure/arch/mpc56xx/mcal/Port.c#L98) ghi trực tiếp vào thanh ghi dồn kênh SIU: `SIU.PCR[configType->padConfig[i].pinId].R = configType->padConfig[i].regV;`.

---

### 9.5 Module 4 — Digital I/O Driver (`Dio.h`): Khối GPIO Data Registers

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **GPIO Data Input / Output Registers & Atomic Bit Manipulation Unit**.
  * **STM32 (ST):** Thanh ghi `GPIOx->IDR` (Input Data), `GPIOx->ODR` (Output Data), `GPIOx->BSRR` (Atomic Bit Set/Reset).
  * **MPC56xx / S32K (NXP):** Thanh ghi `SIU.GPDO` (Output Data), `SIU.GPDI` (Input Data).
  * **AURIX TC2xx/TC3xx (Infineon):** Thanh ghi `Pn_OUT` (Output), `Pn_IN` (Input), `Pn_OMR` (Output Modification).

* **Bản chất phần cứng & Tính nguyên tử (Atomic):**
  * Khối DIO nối thẳng vào Flip-Flop đầu vào/đầu ra của khối GPIO, đọc/ghi mức điện thế logic số (0V = `STD_LOW`, 3.3V/5V = `STD_HIGH`).
  * Sử dụng cơ chế Atomic Bit Set/Reset (`BSRR` trên STM32, `OMR` trên AURIX) để lật trạng thái 1 chân trong đúng 1 chu kỳ bus, loại trừ 100% rủi ro Race Condition khi bị ngắt ISR chen ngang.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Đọc Dữ liệu Runtime (`Dio_ReadChannel`, `Dio_ReadPort`, `Dio_ReadChannelGroup`):**
    * `Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);`
    * `Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);`
    * `Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr);`
    * **Chức năng:** Đọc trực tiếp từ thanh ghi đệm đầu vào phần cứng (`IDR` / `GPDI`). Hỗ trợ đọc theo 1 chân đơn lẻ (`Channel`), toàn bộ cả port 16/32-bit (`Port`), hoặc tập hợp các bit liền kề qua mặt nạ lọc (`ChannelGroup`).
  * 🔧 **Nhóm Ghi Dữ liệu Runtime (`Dio_WriteChannel`, `Dio_WritePort`, `Dio_WriteChannelGroup`):**
    * `void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);`
    * `void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);`
    * `void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level);`
    * **Chức năng:** Ghi giá trị logic trực tiếp vào thanh ghi Flip-Flop ngõ ra phần cứng (`ODR` / `BSRR` / `GPDO`), điều khiển đóng ngắt Relay, đèn báo, hoặc kích còi xe.
  * 🔧 **Nhóm Đảo Trạng Thái Logic (`Dio_FlipChannel`):**
    * `Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);`
    * **Chức năng:** Đọc trạng thái hiện tại của chân, đảo ngược mức logic và ghi ngược lại phần cứng, trả về giá trị logic mới.

* **Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**
  * Trong [Dio.c: L105-L140](../../as/com/as.infrastructure/arch/stm32f1/mcal/Dio.c#L105-L140):
    ```c
    Dio_PortLevelType Dio_ReadPort(Dio_PortType portId) {
        return GPIO_ReadInputData(GPIO_ports[portId]); // Đọc thanh ghi IDR
    }
    void Dio_WritePort(Dio_PortType portId, Dio_PortLevelType level) {
        GPIO_Write(GPIO_ports[portId], level);          // Ghi thanh ghi ODR
    }
    ```

---

### 9.6 Module 5 — General Purpose Timer Driver (`Gpt.h`): Khối Hardware Timers & Prescalers

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Hardware Timers / Counters, Clock Prescalers & Auto-Reload Registers**.
  * **STM32 (ST):** Timers đa dụng (`TIM2`, `TIM3`, `TIM4`, `TIM5`).
  * **MPC56xx / S32K (NXP):** Khối **PIT (Periodic Interrupt Timer)**, **FTM**, hoặc **eTimer**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **STM (System Timer)** hoặc **GTM (Generic Timer Module)**.

* **Bản chất phần cứng:** Mạch đếm số nhị phân Up/Down Counter đồng bộ với xung clock sau bộ chia tần Prescaler. Khi đạt ngưỡng Auto-Reload / Compare Register thì sinh cờ ngắt phần cứng hoàn toàn độc lập với CPU.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Vòng đời (`Gpt_Init`, `Gpt_DeInit`):**
    * `void Gpt_Init(const Gpt_ConfigType *configPtr);`
    * **Chức năng:** Thiết lập bộ chia tần Prescaler, nạp cấu hình kênh timer và gắn hàm callback thông báo.
  * 🔧 **Nhóm Điều khiển Định thời (`Gpt_StartTimer`, `Gpt_StopTimer`):**
    * `void Gpt_StartTimer(Gpt_ChannelType channel, Gpt_ValueType value);`
    * `void Gpt_StopTimer(Gpt_ChannelType channel);`
    * **Chức năng:** Nạp số tick phần cứng (`value`) vào thanh ghi tải trước và kích hoạt bộ đếm chạy (`GPT_CH_MODE_ONESHOT` hoặc `GPT_CH_MODE_CONTINUOUS`).
  * 🔧 **Nhóm Truy vấn Thời gian (`Gpt_GetTimeElapsed`, `Gpt_GetTimeRemaining`):**
    * `Gpt_ValueType Gpt_GetTimeElapsed(Gpt_ChannelType channel);`
    * `Gpt_ValueType Gpt_GetTimeRemaining(Gpt_ChannelType channel);`
    * **Chức năng:** Đọc trực tiếp giá trị thanh ghi đếm `CNT` phần cứng để tính toán thời gian trễ vi giây (benchmarking) hoặc thời gian còn lại trước khi hết hạn.
  * 🔧 **Nhóm Thông báo Callback (`Gpt_EnableNotification`, `Gpt_DisableNotification`):**
    * `void Gpt_EnableNotification(Gpt_ChannelType channel);`
    * **Chức năng:** Kích hoạt ngắt cờ phần cứng để gọi hàm callback người dùng khi timer đếm hết chu kỳ.

---

### 9.7 Module 6 — Flash Driver (`Fls.h`): Khối Flash Memory Controller & High-Voltage Charge Pump

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Embedded Flash Memory Controller (FMC / Flash Sequencer) & High-Voltage Charge Pump Unit**.
  * **STM32 (ST):** Khối **FLASH Programming/Erase Controller** (`FLASH_CR`, `FLASH_SR`, `FLASH_KEYR`).
  * **MPC56xx / S32K (NXP):** Khối **C55FMC** hoặc **FTFC**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **DMU (Data Memory Unit)** & **PMU (Program Memory Unit)**.

* **Bản chất phần cứng:** Bơm áp cao (Charge Pump) tạo điện áp ion hóa qua lớp điện môi để Xóa theo Sector và Ghi theo Word. Khối FMC áp đặt chuỗi khóa bảo vệ (Unlock Key Sequence) chống ghi đè dữ liệu sai lệch. Do hiện tượng Read-While-Write (RWW), mã nguồn thực thi của Flash Driver bắt buộc phải được copy và chạy trên SRAM.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Mở khóa (`Fls_Init`):**
    * `void Fls_Init(const Fls_ConfigType *ConfigPtr);`
    * **Chức năng:** Ghi chuỗi mã khóa mở khóa thanh ghi điều khiển Flash (`FLASH_KEYR`), xóa các cờ bận/lỗi từ lần chạy trước.
  * 🔧 **Nhóm Thao tác Dữ liệu Bất Đồng Bộ (`Fls_Erase`, `Fls_Write`, `Fls_Read`):**
    * `Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress, Fls_LengthType Length);`
    * `Std_ReturnType Fls_Write(Fls_AddressType TargetAddress, const uint8 *SourceAddressPtr, Fls_LengthType Length);`
    * `Std_ReturnType Fls_Read(Fls_AddressType SourceAddress, uint8 *TargetAddressPtr, Fls_LengthType Length);`
    * **Chức năng:** Gửi lệnh xóa sector hoặc ghi dữ liệu xuống thanh ghi phần cứng Flash Controller rồi thoát ngay (Non-blocking), không làm đơ CPU trong thời gian xóa flash kéo dài hàng chục mili giây.
  * 🔧 **Nhóm Quản lý Tiến trình Chu kỳ (`Fls_MainFunction`):**
    * `void Fls_MainFunction(void);`
    * **Chức năng:** Được OS Task gọi theo chu kỳ để thăm dò cờ phần cứng bận (`FLASH_BSY`), nạp tiếp các từ nhớ tiếp theo vào hàng đợi ghi, và gọi callback báo hoàn tất lên module `Fee` (Flash EEPROM Emulation) khi xong việc.
  * 🔧 **Nhóm Truy vấn Trạng thái & Kết quả Tác vụ (`Fls_GetStatus`, `Fls_GetJobResult`):**
    * `MemIf_StatusType Fls_GetStatus(void);`
    * `MemIf_JobResultType Fls_GetJobResult(void);`
    * **Chức năng:** Báo cáo trạng thái bận/rỗi (`MEMIF_BUSY`, `MEMIF_IDLE`) và kết quả tác vụ gần nhất (`MEMIF_JOB_OK`, `MEMIF_JOB_FAILED`).

* **Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**
  * Trong [Flash.c: L35-L65](../../as/com/as.infrastructure/arch/stm32f1/mcal/Flash.c#L35-L65): Mở khóa Flash Controller qua `FLASH_Unlock()`, xóa cờ trạng thái `FLASH_ClearFlag`, và điều khiển hàm `FlashErase()`, `FlashWrite()`.

---

### 9.8 Module 7 — Serial Peripheral Interface Driver (`Spi.h`): Khối SPI Controller, Shift Registers & FIFOs

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **Synchronous Serial Controller, Shift Registers, Baud Rate Generator & Hardware Tx/Rx FIFOs / DMA Engine**.
  * **STM32 (ST):** Khối `SPI1`, `SPI2`, `SPI3`.
  * **MPC56xx / S32K (NXP):** Khối **DSPI** hoặc **LPSPI**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **QSPI (Queued SPI)**.

* **Bản chất phần cứng:** Giao tiếp 4 dây đồng bộ (`SCK`, `MOSI`, `MISO`, `CS`). Khối Shift Register đẩy và kéo bit trên cạnh xung nhịp. Hàng đợi FIFO phần cứng lưu trữ dòng byte truyền tốc độ cao (10-50 Mbps) mà không ngắt tràn CPU.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Ghi Bộ Đệm Nội (`Spi_Init`, `Spi_WriteIB`, `Spi_ReadIB`):**
    * `void Spi_Init(const Spi_ConfigType *ConfigPtr);`
    * `Std_ReturnType Spi_WriteIB(Spi_ChannelType Channel, const Spi_DataBufferType *DataBufferPtr);`
    * `Std_ReturnType Spi_ReadIB(Spi_ChannelType Channel, Spi_DataBufferType *DataBufferPointer);`
    * **Chức năng:** Khởi tạo thanh ghi SPI; nạp dữ liệu từ phần mềm vào bộ đệm nội (Internal Buffer - IB) trước khi truyền hoặc đọc dữ liệu nhận về sau khi bus chạy xong.
  * 🔧 **Nhóm Truyền Dữ liệu Runtime (`Spi_SyncTransmit`, `Spi_AsyncTransmit`):**
    * `Std_ReturnType Spi_SyncTransmit(Spi_SequenceType Sequence);`  /* Đồng bộ chặn CPU */
    * `Std_ReturnType Spi_AsyncTransmit(Spi_SequenceType Sequence);` /* Bất đồng bộ qua FIFO/DMA/Ngắt */
    * **Chức năng:** Thực thi truyền chuỗi Job theo mức độ ưu tiên. `SyncTransmit` bắt CPU quay vòng chờ thanh ghi cờ truyền xong; `AsyncTransmit` giao việc cho DMA/FIFO phần cứng và thoát ngay, ngắt ISR sẽ gọi callback báo hiệu hoàn tất.
  * 🔧 **Nhóm Truy vấn Trạng thái Chuỗi (`Spi_GetSequenceResult`):**
    * `Spi_SeqResultType Spi_GetSequenceResult(Spi_SequenceType Sequence);`
    * **Chức năng:** Kiểm tra kết quả truyền (`SPI_SEQ_OK`, `SPI_SEQ_PENDING`, `SPI_SEQ_FAILED`).

---

### 9.9 Module 8 — Analog to Digital Converter Driver (`Adc.h`): Khối ADC Core, Analog Mux & Sequencer / DMA

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **ADC Peripheral Core (SAR / Sigma-Delta), Analog Multiplexer (AMUX), Sample & Hold (S&H), Conversion Sequencer & DMA Engine**.
  * **STM32 (ST):** Khối `ADC1`, `ADC2`, `ADC3` (12-bit SAR ADC).
  * **MPC56xx / S32K (NXP):** Khối **ADC SAR**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **EVADC (Enhanced Versatile ADC)**.

* **Bản chất phần cứng:** Mạch S&H nạp điện áp tương tự từ cảm biến vào tụ điện nội bộ. Bộ so sánh SAR xấp xỉ liên tiếp chuyển đổi điện áp thành số nguyên số hóa. Khối Sequencer kết hợp DMA quét tự động nhiều kênh analog và đổ thẳng mảng kết quả vào RAM.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Cấp Vùng Đệm (`Adc_Init`, `Adc_SetupResultBuffer`):**
    * `void Adc_Init(const Adc_ConfigType *ConfigPtr);`
    * `Std_ReturnType Adc_SetupResultBuffer(Adc_GroupType Group, Adc_ValueGroupType *DataBufferPtr);`
    * **Chức năng:** Cấu hình bộ chia xung clock ADC, tốc độ lấy mẫu (Sample Time), và gán con trỏ RAM nhận dữ liệu chuyển đổi từ DMA/Sequencer.
  * 🔧 **Nhóm Kích hoạt Chuyển đổi (`Adc_StartGroupConversion`, `Adc_StopGroupConversion`):**
    * `Std_ReturnType Adc_StartGroupConversion(Adc_GroupType Group);`
    * `void Adc_StopGroupConversion(Adc_GroupType Group);`
    * **Chức năng:** Bắt đầu tiến trình chuyển đổi nhóm kênh bằng phần mềm (`ADC_TRIGG_SRC_SW`) hoặc chờ tín hiệu kích phần cứng (`ADC_TRIGG_SRC_HW` từ timer/PWM).
  * 🔧 **Nhóm Đọc Kết quả & Trạng thái (`Adc_ReadGroup`, `Adc_GetGroupStatus`):**
    * `Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType *DataBufferPtr);`
    * `Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group);`
    * **Chức năng:** Sao chép các giá trị số hóa gần nhất từ thanh ghi dữ liệu ADC (`DR` / `CDR`) hoặc bộ đệm RAM vào con trỏ người dùng và trả về trạng thái (`ADC_IDLE`, `ADC_BUSY`, `ADC_COMPLETED`).

---

### 9.10 Module 9 — Controller Area Network Driver (`Can.h`): Khối CAN Protocol Engine & Message RAM / Mailboxes

* **Khối phần cứng đại diện trên chip (Silicon IP):**
  * **Generic Silicon IP:** **CAN Protocol Engine (MAC, Bit Timing Logic, Error Management) & Message RAM / Hardware Mailboxes**.
  * **STM32 (ST):** Khối **bxCAN** hoặc **FDCAN**.
  * **MPC56xx / S32K (NXP):** Khối **FlexCAN Controller Module**.
  * **AURIX TC2xx/TC3xx (Infineon):** Khối **MultiCAN+** hoặc **MCMCAN**.

* **Bản chất phần cứng:** Máy trạng thái xử lý 100% giao thức CAN trên đường truyền (Bit stuffing, CRC, Arbitration, ACK, Retransmission). Vùng nhớ Message RAM / Mailboxes chứa ID, DLC, Payload, Timestamp. Bộ Acceptance Filters lọc frame bằng phần cứng trực tiếp vào Mailbox.

* **Chức năng theo các Function quan trọng:**
  * 🔧 **Nhóm Khởi tạo & Chế độ (`Can_Init`, `Can_SetControllerMode`):**
    * `void Can_Init(const Can_ConfigType *Config);`
    * `Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_StateTransitionType Transition);`
    * **Chức năng:** Đưa controller vào chế độ Init, ghi các tham số Bit Timing ($T_q, Sync, Prop, Phase1, Phase2, SJW$) vào thanh ghi `BTR`, cấu hình Filter Banks; và chuyển đổi giữa các trạng thái `CAN_CS_STARTED`, `CAN_CS_STOPPED`, `CAN_CS_SLEEP`.
  * 🔧 **Nhóm Gửi Dữ liệu Phi Chặn (`Can_Write`):**
    * `Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo);`
    * **Chức năng:** Copy ID, DLC và Payload từ `PduInfo` vào thanh ghi Tx Mailbox phần cứng (HTH) rồi set cờ yêu cầu truyền. Trả về `CAN_OK` ngay lập tức mà không chờ frame phát xong lên bus.
  * 🔧 **Nhóm Quản lý Lập lịch Polling (`Can_MainFunction_Write`, `Can_MainFunction_Read`, `Can_MainFunction_BusOff`):**
    * `void Can_MainFunction_Write(void);`
    * `void Can_MainFunction_Read(void);`
    * `void Can_MainFunction_BusOff(void);`
    * **Chức năng:** Chạy theo chu kỳ từ OS Task để quét cờ Tx hoàn tất, kiểm tra Mailbox nhận dữ liệu khi chạy chế độ Polling, và giám sát cờ Bus-Off để thực hiện thuật toán khôi phục mạng CAN.
  * 🔧 **Nhóm Ngắt Phần Cứng (`Can_RxIsr`, `Can_TxIsr`, `Can_ErrorIsr`):**
    * **Chức năng:** Khi Mailbox nhận frame hoặc truyền xong, ngắt phần cứng nhảy vào, đọc frame, xóa cờ ngắt và gọi ngược lên tầng trên qua `CanIf_RxIndication()` hoặc `CanIf_TxConfirmation()`.

* **Minh chứng mã nguồn thực tế trong `Study_AUTOSAR` (`parai/as`):**
  * Trong [Can.c: L125-L165](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L125-L165):
    ```c
    canHw->MCR = CAN_MCR_INRQ; // Vào chế độ Init
    canHw->BTR = (tq_sjw << 24) | (tq_ts2 << 20) | (tq_ts1 << 16) | (brp - 1); // Nạp Bit Timing
    ```

---

### 9.11 Ma Trận Ánh Xạ Tổng Thể: MCAL Driver vs Khối Phần Cứng Ngoại Vi (Silicon IP)

Bảng tổng hợp dưới đây đối chiếu trực tiếp giữa các module MCAL chuẩn AUTOSAR và khối phần cứng Silicon IP tương ứng trên 3 dòng vi điều khiển ô tô phổ biến nhất hiện nay:

| Thứ Tự | Module MCAL | Khối Phần Cứng Đại Diện (Silicon IP) | STM32 (ST) | MPC56xx / S32K (NXP) | AURIX TC2xx/TC3xx (Infineon) | Thanh Ghi Tiêu Biểu | Nhiệm Vụ Cốt Lõi Trên Xe |
| :---: | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **1** | **Mcu** | **Clock Generator (PLL), Reset & PMU** | RCC & PWR | CGM, ME, RGM | SCU (CCU & RCUC) | `RCC->CR`, `RCC->CFGR`, `CGM_FMPLL_CR` | Khởi tạo xung nhịp gốc PLL, phân phối clock bus, đọc nguyên nhân Reset, quản lý chế độ nguồn. |
| **2** | **Wdg** | **Hardware Watchdog Timers** | IWDG / WWDG | SWT (Safe Watchdog) | SMU Core Watchdogs | `IWDG->KR`, `IWDG->RLR`, `SWT_SR` | Giám sát chống treo hệ thống, reset phần cứng MCU nếu phần mềm bị đơ hoặc nhảy sai luồng. |
| **3** | **Port** | **Pin Multiplexer (PinMux) & Pad Control** | AFIO / AFR | SIU / SIUL2 | Port Logic & Pad Control | `AFIO->MAPR`, `SIU.PCR[x]`, `Pn_IOCRm` | Cấu hình dồn kênh chức năng chân IC, pull-up/down, slew rate. Chạy trước mọi ngoại vi giao tiếp. |
| **4** | **Dio** | **GPIO Data Registers & Atomic Logic** | GPIO Data Regs | SIU GPDO / GPDI | Port Input/Output Regs | `GPIOx->IDR`, `GPIOx->ODR`, `GPIOx->BSRR` | Đọc/ghi logic số 0/1 mức cao, đọc nút bấm, điều khiển đóng ngắt Relay còi, đèn. |
| **5** | **Gpt** | **Hardware Timers & Prescalers** | TIM2..TIM5 | PIT / FTM / eTimer | STM / GTM (TOM/ATOM) | `TIMx->CNT`, `TIMx->PSC`, `PIT.CH[x].LDVAL` | Tạo chu kỳ định thời vi giây chính xác, đo khoảng thời gian trễ, cung cấp nhịp tick cho OS. |
| **6** | **Fls** | **Flash Memory Controller & Charge Pump** | FLASH Controller | C55FMC / FTFC | DMU / PMU Flash | `FLASH->CR`, `FLASH->KEYR`, `FTFC_FSTAT` | Xóa và ghi các trang Flash nội chip phục vụ lưu trữ thông số cân chỉnh xe và mã lỗi DTC. |
| **7** | **Spi** | **Synchronous Serial Controller & FIFOs** | SPI1..SPI3 | DSPI / LPSPI | QSPI | `SPIx->DR`, `SPIx->CR1`, `DSPI.PUSHR` | Giao tiếp tốc độ cao (10-50 Mbps) với IC nguồn SBC, chip nhớ EEPROM ngoài, IC driver cầu H. |
| **8** | **Adc** | **ADC Core, Analog Mux & Sequencer** | ADC1..ADC3 | ADC SAR | EVADC | `ADCx->SQR`, `ADCx->DR`, `ADC_SAR.CDR` | Đo điện áp tương tự từ cảm biến chân ga, cảm biến nhiệt độ nước làm mát, áp suất dầu. |
| **9** | **Can** | **CAN Protocol Engine & Message RAM** | bxCAN / FDCAN | FlexCAN Module | MultiCAN+ / MCMCAN | `CAN_MCR`, `CAN_BTR`, `FLEXCAN_MB[x]` | Giao tiếp mạng điều khiển toàn xe (Body, Chassis, Powertrain), xử lý arbitration và CRC phần cứng. |

---



## 10. Cơ Chế Bắt Lỗi Phát Triển (Default Error Tracer - DET) & Common Pitfalls


Trong mọi API MCAL, AUTOSAR quy định kiểm tra `NULL_PTR`, tham số hợp lệ, trạng thái Init. Nếu sai, gọi hàm:
```c
Std_ReturnType Det_ReportError(
    uint16 ModuleId,       // Vd: MODULE_ID_DIO = 120
    uint8 InstanceId,      // Vd: Chip số 0
    uint8 ApiId,           // Vd: DIO_WRITECHANNEL_ID = 0x01
    uint8 ErrorId          // Vd: DIO_E_PARAM_INVALID_CHANNEL_ID = 10
);
```

### NÂNG CAO
⚠️ **Common Pitfalls (5 Lỗi Điển Hình Gây Crash Hệ Thống):**
1. **Quên gọi `Port_Init` trước các thao tác I/O**: Gây lỗi Trap (HardFault, Data Bus Error) do thanh ghi ngoại vi chưa được cấp điện hoặc Clock.
2. **Gọi `WaitEvent` bên trong ISR hoặc Basic Task**: Hệ thống sẽ phát hiện hành vi sai trái và nhảy vào `ErrorHook()` kèm mã lỗi `E_OS_CALLEVEL` (Calling Level sai lệch).
3. **Quên gọi `ClearEvent` sau khi `WaitEvent` thức dậy**: Task sẽ rơi vào một vòng lặp vô hạn (Infinite Loop) vì Event cờ vẫn dựng mức 1 $\rightarrow$ Gây Starvation cho toàn hệ thống.
4. **Cấu hình kích thước Stack của Extended Task quá nhỏ**: Vì Extended Task phải tự lưu trữ toàn bộ Context Stack (Có thể lên tới 512 bytes trên chip lõi ARM Cortex-M/R). Khai báo quá nhỏ gây Stack Overflow phá hủy biến cục bộ của OS.
5. **Gán ISR Hardware Priority lớn hơn OS Priority Threshold**: Hành động này phá vỡ toàn bộ cấu trúc bảo vệ thời gian của Hệ điều hành, ISR sẽ tùy ý chèn ngang các hoạt động nhạy cảm của Kernel.

---

## 11. Bảng So Sánh AUTOSAR OS vs FreeRTOS Chi Tiết

| Đặc tính | AUTOSAR OS (Automotive) | FreeRTOS (General IoT) | Nhận xét Chuyên Gia |
|:---|:---|:---|:---|
| **Cấp phát bộ nhớ** | Tĩnh 100% (Build time) | Động (Heap) và Tĩnh | Ô tô tuyệt đối cấm dùng Heap rò rỉ bộ nhớ. |
| **Quản trị rủi ro Deadlock** | OSEK PCP | Priority Inheritance | PCP của AUTOSAR vượt trội hoàn toàn về mặt Determinism, không có rủi ro trễ thời gian khôi phục. |
| **Chế độ bảo vệ bộ nhớ** | OS-Applications (MPU partitions) | FreeRTOS-MPU (Addon phụ) | Kiến trúc AUTOSAR tích hợp sâu MPU vào hệ điều hành lõi (Microkernel). |
| **Bảo vệ thời gian** | LockTime, ExecutionTime | Không hỗ trợ Native | AUTOSAR có thể phạt Task nào giữ Spinlock hoặc chạy quá lâu bằng cách giết Task đó qua ProtectionHook. |
| **Chứng chỉ An Toàn** | ISO 26262 ASIL-D Native | Cần nâng cấp bản SafeRTOS | FreeRTOS thuần không được phép chạy cho ABS/Airbag. |

---

## 12. 🛠️ Hands-On Exercises Thực Chiến

**🛠️ Bài Tập 1: Tạo Basic Task Chớp Tắt Đèn**
- **Mục tiêu:** Hiểu chu trình Lifecycle của một Basic Task.
- **Mô tả:** Viết C-code cho một Basic Task `Task_BlinkLED`. OS có một Alarm định kỳ 500ms kích hoạt Task này.
- **Yêu cầu:** Dùng API của MCAL Dio để lật trạng thái chân (Ví dụ: `DIO_CHANNEL_LED_RED`), sau đó trả CPU về OS.
- **Gợi ý Code:**
```c
TASK(Task_BlinkLED) {
    Dio_FlipChannel(DIO_CHANNEL_LED_RED); // API AUTOSAR MCAL 4.0
    TerminateTask(); // Giải phóng CPU ngay lập tức
}
```

**🛠️ Bài Tập 2: Phân Tích Hiện Tượng Priority Inversion Bằng Diagram**
- **Mục tiêu:** Thực hành giao thức OSEK PCP.
- **Mô tả:** Giả định MCU có 3 Task (T1 prio=1, T2 prio=2, T3 prio=3). T1 và T3 dùng chung Mutex/Resource tên là `RES_I2C`.
- **Yêu cầu:** Hãy xác định Ceiling Priority cho `RES_I2C` trong file `.oil`. Vẽ Sequence Diagram mô tả việc T3 kích hoạt khi T1 đang cầm `RES_I2C`. Liệu T2 có thể ngắt ngang T1 được không?
- **Gợi ý:** Ceiling của `RES_I2C` bắt buộc phải là 3 (Max priority của các task sử dụng). Khi T1 gọi GetResource, nó lên Prio 3, T2 (Prio 2) vô phương ngắt ngang.

**🛠️ Bài Tập 3: Lập Trình Extended Task Chờ Sự Kiện Kép**
- **Mục tiêu:** Xử lý Timer/Timeout an toàn cho Extended Task.
- **Mô tả:** Viết Extended Task chờ tin nhắn mạng CAN. Nếu trong vòng 20ms mạng CAN không gửi tin đến, kích hoạt trạng thái báo lỗi mạng.
- **Yêu cầu:** Dùng `SetRelAlarm` để cài Timeout, `WaitEvent(CAN_RX | TIMEOUT)`. Hủy Alarm nếu CAN đến sớm. Dùng `GetEvent` và bitwise Mask để phân nhánh logic.

---

## 13. Bộ Câu Hỏi Phỏng Vấn (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)

**🟢 Level 1: Basic Task vs Thread RTOS**
* **Câu hỏi:** Ở FreeRTOS/Linux em quen viết mỗi Task là một vòng `while(1)` chạy mãi rồi `vTaskDelay` hoặc ngủ chờ. Sao sang AUTOSAR lại hay cấm viết `while(1)` trong Basic Task?
* **Gợi ý trả lời:** Basic Task theo chuẩn OSEK là mô hình **chạy một mạch tới cuối rồi thoát** (`TerminateTask()`), không có trạng thái Waiting (`WaitEvent`) và có thể dùng chung stack hệ thống. Nếu viết `while(1)`, Task đó sẽ chiếm CPU vĩnh viễn không bao giờ trả stack, làm toàn bộ Task ưu tiên thấp hơn chết đói cho đến khi Watchdog reset cả ECU.

**🟡 Level 2: Ngắt phần cứng (ISR Cat 1 vs Cat 2)**
* **Câu hỏi:** Làm bare-metal/RTOS em hay viết ngắt UART/CAN đẩy thẳng vào queue trong ISR. Sang AUTOSAR có 2 loại ngắt là Cat 1 và Cat 2 — khi nào dùng loại nào, và tại sao không biến hết thành Cat 1 cho nhanh?
* **Gợi ý trả lời:**
  * **ISR Cat 1:** Bỏ qua OS hoàn toàn để đạt độ trễ nano-giây (ví dụ ngắt PWM điều khiển động cơ 50µs), **cấm tuyệt đối** gọi API của OS (`ActivateTask`, `SetEvent`) vì sẽ làm hỏng con trỏ stack trả về (HardFault).
  * **ISR Cat 2:** Đi qua lớp bọc OS nên được phép gọi `SetEvent` / `ActivateTask` đánh thức Task xử lý nặng bên trên (mô hình Top-Half / Bottom-Half cho CAN, SPI, UART) và cho phép OS đổi sang Task ưu tiên cao ngay khi thoát ngắt.

**🔴 Level 3: Mutex RTOS vs Priority Ceiling (`GetResource`)**
* **Câu hỏi:** Trên FreeRTOS/Linux khi 2 thread tranh nhau một tài nguyên dùng chung, gọi `Lock` có thể khiến thread bị ngủ và gây Context Switch. Sao trong AUTOSAR OS, khi gọi `GetResource` lại nói không bao giờ có Context Switch ở bước lấy khóa?
* **Gợi ý trả lời:**
  1. **Cơ chế bắt buộc cứng (IPCP — Immediate Priority Ceiling Protocol):** Khác với Mutex ngủ/chờ trên FreeRTOS/POSIX, AUTOSAR OS không có hàng đợi chờ cho Resource.
  2. **Vì sao không có Context Switch ở `GetResource`:** Khi một Task ưu tiên thấp đang giữ Resource $R$, độ ưu tiên của nó lập tức được nâng lên bằng mức trần `Ceiling(R)` ($\ge$ mọi Task có thể dùng $R$). Do đó mọi Task khác dùng $R$ đều bị chặn không thể giành CPU; tới lúc một Task nào đó chạy được tới lệnh `GetResource`, chắc chắn 100% $R$ đã rảnh sẵn. Kernel chỉ tốn vài chu kỳ CPU nâng mức ưu tiên hiện tại của Task trong `GetResource`, **không đổi stack, không đổi PC**.
  3. **Context Switch chỉ xảy ra ở `ReleaseResource`:** Khi Task nhả Resource, độ ưu tiên hạ về mức ban đầu và Kernel gọi `Schedule()` để nhường CPU cho Task ưu tiên cao hơn đang chờ trong Ready Queue.

---

### Mở Rộng Góc Nhìn: OS Hooks, Bảo Vệ Thời Gian/Bộ Nhớ & Tầng MCAL

* **Câu 4 (Extended Task vs Basic Task — đánh đổi RAM):** *"Tại sao không biến tất cả Task trong ECU thành Extended Task có `WaitEvent` cho giống hệt thread của FreeRTOS mà vẫn phải giữ Basic Task làm gì?"*
  * *Gợi ý trả lời:* Mỗi Extended Task bắt buộc phải có **ngăn xếp riêng (private stack)** sống suốt vòng đời để lưu trạng thái khi đang ngủ ở `WaitEvent`, rất tốn RAM. Còn Basic Task có thể **dùng chung một ngăn xếp (Shared Stack)** vì chạy xong là trả sạch stack ngay, giúp vi điều khiển ô tô có ít RAM vẫn chạy được hàng chục Task định kỳ (5ms, 10ms, 20ms, 100ms).

* **Câu 5 (Alarm vs Schedule Table):** *"Trong FreeRTOS em hay dùng nhiều `Software Timer` chạy rời rạc. Sang AUTOSAR OS thấy có thêm khái niệm `Schedule Table` — nó khác gì với việc tạo nhiều `Alarm` riêng lẻ?"*
  * *Gợi ý trả lời:* Nếu tạo nhiều `Alarm` rời rạc kích hoạt các Task 5ms, 10ms, 20ms, chúng dễ bị trôi pha (*drift*) hoặc dồn cục chạy cùng một thời điểm gây quá tải CPU tức thời. **`Schedule Table`** gom toàn bộ các điểm kích hoạt vào một bảng lịch đồng bộ chung trên cùng một Counter phần cứng (ví dụ mốc 0ms kích Task A, mốc 2ms kích Task B, mốc 5ms kích Task C), đảm bảo tải CPU dàn đều và các gói tin đi ra đúng nhịp tuyệt đối.

* **Câu 6 (OS Hooks & Bắt lỗi lúc chạy):** *"Khi phần mềm chạy trên xe thật bị tràn stack hay gọi sai API OS (ví dụ gọi `WaitEvent` trong Basic Task), hệ thống phản ứng thế nào để kỹ sư biết chỗ sửa?"*
  * *Gợi ý trả lời:* Khi phát hiện lỗi cấu hình/trạng thái ở mức nhân, OS gọi về hàm **`ErrorHook`** (kèm mã lỗi và ID dịch vụ lỗi); khi kiểm tra mẫu canary ở đáy stack bị ghi đè thì báo lỗi tràn stack; và nếu hệ thống sập không thể phục hồi (tràn stack hoặc lỗi phần cứng nghiêm trọng) thì đi qua **`ShutdownHook`** để kịp lưu thông tin chẩn đoán vào vùng RAM giữ nguồn/Flash rồi mới reset an toàn qua Watchdog.

* **Câu 7 (OS Scalability Class SC1 → SC4):** *"Nghe nói AUTOSAR OS chia làm 4 cấp độ SC1, SC2, SC3, SC4. Dân nhúng chuyển sang cần nhớ điểm khác biệt thực tế nào giữa các cấp này?"*
  * *Gợi ý trả lời:* **SC1** là bản cơ bản (OSEK OS + Schedule Table); **SC2** bổ sung *Timing Protection* (giới hạn thời gian chạy tối đa của từng Task/ISR để không làm treo CPU); **SC3** bổ sung *Memory Protection* (dùng MPU tách vùng RAM giữa các `OsApplication` để code QM không ghi bậy vào vùng ASIL); và **SC4** gộp đủ cả Timing lẫn Memory Protection cho các hệ thống an toàn cao nhất.

* **Câu 8 (MCAL `Port` vs `Dio`):** *"Làm STM32 HAL bình thường em gọi `HAL_GPIO_Init` rồi `HAL_GPIO_WritePin` trong cùng một module GPIO. Sao trong AUTOSAR MCAL lại tách riêng ra làm 2 driver là **`Port`** và **`Dio`**?"*
  * *Gợi ý trả lời:* **`Port`** chịu trách nhiệm cấu hình tổng thể toàn bộ chân chip lúc khởi động (`Port_Init`: chọn hướng In/Out, pull-up/down, chức năng thay thế như CAN/SPI/PWM/ADC). Còn **`Dio`** chỉ làm đúng một việc lúc đang chạy là đọc/ghi mức logic 0/1 trên các chân I/O số (`Dio_ReadChannel`, `Dio_WriteChannel`), giúp tách biệt phần cấu hình phần cứng cố định khỏi phần điều khiển logic an toàn.

* **Câu 9 (MCAL `Mcu` & Nguyên nhân Reset):** *"Khi ECU đang chạy ngoài đường bị tự reset lại, làm sao tầng phần mềm khởi động lại biết được vừa rồi bị reset do bật khóa nguội, do Watchdog cắn hay do sụt áp?"*
  * *Gợi ý trả lời:* Ngay sau khi khởi động, tầng `EcuM` gọi dịch vụ **`Mcu_GetResetReason`** của driver `Mcu` để đọc thanh ghi cờ reset phần cứng trước khi xóa cờ. Dựa vào kết quả (`MCU_POWER_ON_RESET`, `MCU_WATCHDOG_RESET`, `MCU_SW_RESET`), hệ thống quyết định có khôi phục dữ liệu từ RAM giữ nguồn hay ghi thêm mã lỗi chẩn đoán Watchdog Reset vào `DEM`.

* **Câu 10 (MCAL `Spi` & Giao tiếp bất đồng bộ với IC ngoài):** *"Trên xe hay có các IC rời nối qua SPI như chip quản lý pin (AFE), chip nguồn thông minh (SBC) hay EEPROM ngoài. Khi dùng MCAL `Spi`, sao ít khi thấy gọi `Spi_SyncTransmit` chặn chờ xong mới chạy tiếp?"*
  * *Gợi ý trả lời:* Truyền SPI tốc độ vài trăm kHz – vài MHz cho cả chuỗi dài tốn nhiều thời gian CPU; nếu dùng hàm đồng bộ sẽ làm nghẽn Task điều khiển. Do đó MCAL `Spi` cung cấp mô hình **`Spi_AsyncTransmit`** theo *Sequence / Job / Channel* kết hợp ngắt hoặc DMA: đẩy toàn bộ chuỗi lệnh vào hàng đợi rồi trả về ngay, khi truyền xong phần cứng phát callback thông báo hoàn tất lên tầng trên.

* **Câu 11 (MCAL `Adc` — Polling vs Trigger phần cứng):** *"Làm BMS cần đo dòng điện và điện áp đồng bộ rất chính xác theo xung PWM. Trong MCAL `Adc`, em cấu hình đọc ADC kiểu gì để không bị lệch thời điểm lấy mẫu do trễ OS Task?"*
  * *Gợi ý trả lời:* Thay vì dùng phần mềm gọi lệnh đọc theo chu kỳ Task 10ms (dễ bị lệch vài trăm micro-giây do Task khác chiếm CPU), MCAL `Adc` cho phép cấu hình **Hardware Trigger** (nhận xung kích trực tiếp từ bộ Timer/PWM) kết hợp nhóm kênh (**ADC Group**) và DMA hoặc ngắt kết thúc chuyển đổi, đảm bảo mẫu đo luôn khớp chính xác thời điểm phần cứng mong muốn.

* **Câu 12 (MCAL `Wdg` vs Service `WdgM`):** *"Đã có driver `Wdg` ở tầng MCAL điều khiển watchdog phần cứng rồi, sao ở tầng Services lại cần thêm `WdgM` nữa?"*
  * *Gợi ý trả lời:* `Wdg` ở MCAL chỉ biết thao tác thanh ghi bật/tắt chế độ và đá (*trigger*) bộ đếm watchdog cứng của vi điều khiển. Nó không hề biết bên trên có bao nhiêu Task hay các Task đó có chạy đúng trình tự logic hay không. `WdgM` đứng ở tầng Services thu thập trạng thái *Alive / Deadline / Logical* của mọi SWC/BSW quan trọng; chỉ khi tất cả đều khỏe mạnh thì `WdgM` mới ra lệnh cho `WdgIf` $\rightarrow$ `Wdg` đá watchdog cứng, còn nếu phát hiện một hàm bị kẹt thì chủ động ngừng đá để phần cứng reset đưa xe về trạng thái an toàn.
