# Chuyên Đề 04: Diagnostic Stack (UDS ISO 14229, DCM, DEM) & Memory Stack (NvM, MemIf, Fee) Masterclass
## Masterclass Phân Tích Chuyên Sâu Giao Thức Chẩn Đoán UDS, Hệ Thống Quản Lý Mã Lỗi DEM/DCM và Ngăn Xếp Lưu Trữ Bộ Nhớ Phi Bốc Hơi NvM/MemIf/Fee

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Newbie đến Expert)
> **Tiêu chuẩn tham chiếu:** ISO 14229-1 (UDS), ISO 15031 (OBD), AUTOSAR DCM SWS, AUTOSAR DEM SWS, AUTOSAR NvM SWS, AUTOSAR Fee SWS  
> **Mã nguồn đối chiếu thực tế:** Kho mã nguồn [Study_AUTOSAR-main/as/](../../as) (`com/as.infrastructure/diagnostic/`, `com/as.infrastructure/memory/`)  

---

## 📖 Bảng Thuật Ngữ (Glossary) Bắt Buộc Cần Nắm

*   **UDS** (*Unified Diagnostic Services - ISO 14229*): Giao thức chẩn đoán hợp nhất tiêu chuẩn toàn cầu được sử dụng hầu hết trên các phương tiện hiện nay.
*   **DTC** (*Diagnostic Trouble Code*): Mã lỗi chẩn đoán hư hỏng phần cứng/cảm biến/mạng. Giúp kỹ thuật viên nhận diện nhanh nguyên nhân.
*   **DID** (*Data Identifier*): Mã định danh dữ liệu 2-byte dùng để đọc/ghi thông số từ ECU, ví dụ DID 0xF190 để lấy số VIN.
*   **NRC** (*Negative Response Code*): Mã phản hồi âm khi yêu cầu UDS không hợp lệ hoặc không thể thực thi (VD: 0x13, 0x33, 0x78).
*   **Freeze Frame**: Khung dữ liệu đóng băng, lưu lại trạng thái các cảm biến tại khoảnh khắc xảy ra lỗi, cực kỳ hữu ích để tái hiện sự kiện.
*   **DCM** (*Diagnostic Communication Manager*): Module quản lý giao tiếp chẩn đoán, đóng vai trò định tuyến các tin nhắn UDS tới ứng dụng tương ứng. Gồm 3 phân hệ con: **DSL** (*Diagnostic Session Layer*), **DSD** (*Diagnostic Service Dispatcher*), và **DSP** (*Diagnostic Service Processing*).
*   **DEM** (*Diagnostic Event Manager*): Module quản lý sự kiện chẩn đoán, lưu trữ DTC, Freeze Frame và Extended Data vào bộ nhớ.
*   **NvM** (*Non-Volatile Memory Manager*): Module quản lý bộ nhớ phi bốc hơi, trừu tượng hóa các thao tác với EEPROM hoặc Flash.
*   **Fee** (*Flash EEPROM Emulation*): Module giả lập hành vi EEPROM trên chip Flash vật lý, cung cấp thuật toán Wear Leveling để nâng cao tuổi thọ Flash.
*   **Fls** (*Flash Driver*): Driver phần cứng điều khiển chip Flash vật lý (MCAL).
*   **MemIf** (*Memory Abstraction Interface*): Tầng trung gian cho phép NvM giao tiếp với cả Fee (Flash) và Eep (EEPROM vật lý) một cách trong suốt.

### 📌 Bảng So Sánh Kỹ Nghệ: EEPROM vs Flash Trong Kiến Trúc ECU Ô Tô

| Tiêu Chí Kỹ Nghệ | Bộ Nhớ EEPROM (Electrically Erasable PROM) | Bộ Nhớ Flash (NOR / NAND Flash) |
|---|---|---|
| **Cơ Chế Ghi / Xóa Vật Lý** | **Byte-level alterable**: Có thể xóa và ghi trực tiếp trên từng **Byte** riêng lẻ độc lập mà không ảnh hưởng đến các byte lân cận. | **Block / Sector Erase**: Chỉ có thể đổi bit từ 1 về 0 khi ghi. Muốn ghi đè dữ liệu mới, bắt buộc phải **xóa toàn bộ Sector** (trả tất cả bit về 1). |
| **Đơn Vị Thao Tác Nhỏ Nhất** | **1 Byte** (cho cả 3 tác vụ: Đọc, Ghi, Xóa). | **Đọc:** Byte/Word;<br>**Ghi:** Page (ví dụ: 8, 16, 32 Bytes);<br>**Xóa:** Sector/Block (ví dụ: 2KB, 4KB, 64KB). |
| **Thao Tác Xóa Trước Khi Ghi** | **Không cần**: Ghi đè trực tiếp lên đúng địa chỉ mong muốn. | **Bắt buộc**: Không thể sửa 1 byte đơn lẻ nếu không xóa trắng toàn bộ Sector chứa nó. |
| **Tuổi Thọ Chu Kỳ (Endurance)** | **Rất cao**: Thường từ **$1,000,000$ đến $10,000,000$** lần ghi/xóa trên mỗi ô nhớ. | **Giới hạn**: Thường chỉ từ **$10,000$ đến $100,000$** lần xóa/ghi (Erase Cycles) trên mỗi Sector. |
| **Tốc Độ & Độ Trễ Ghi** | Tốc độ ghi trung bình (~ vài ms/byte), nhưng không chịu độ trễ xóa cả khối lớn. | Tác vụ xóa Sector tốn thời gian rất lớn (hàng chục đến hàng trăm ms). Tác vụ ghi Page thì nhanh. |
| **Mật Độ Dung Lượng & Giá Thành** | Cấu trúc cell nhớ phức tạp (thường 2 transistor/cell) $\rightarrow$ **Mật độ dung lượng thấp (vài KB đến vài trăm KB)**, giá thành trên mỗi bit cao. | Cấu trúc cell nhớ gọn (1 transistor/cell) $\rightarrow$ **Mật độ dung lượng rất lớn (vài MB đến hàng GB)**, giá thành trên mỗi bit rẻ. |
| **Hiện Diện Phần Cứng Trên ECU** | Thường là chip nhớ ngoại vi rời (External IC kết nối qua bus SPI/I2C như 24C08, 25LC256) hoặc phân vùng Data EEPROM chuyên biệt trong vi điều khiển. | Tích hợp sẵn trực tiếp bên trong vi điều khiển MCU (On-chip Code/Data Flash) hoặc chip Flash ngoại vi dung lượng lớn (QSPI Flash). |
| **Cách Xử Lý Trong AUTOSAR** | Tầng Memory Stack gọi trực tiếp qua **Module `Eep` (EEPROM Driver)** của tầng MCAL mà không cần thuật toán phức tạp. | Bắt buộc phải thông qua **Module `Fee` (Flash EEPROM Emulation)** để chia Virtual Sectors, Wear Leveling và Garbage Collection trước khi gọi driver **`Fls`**. |
| **Ứng Dụng Điển Hình Trên Ô Tô** | Lưu các thông số biến động nhỏ, ghi liên tục với tần suất cao (VD: Quãng đường Odometer, thông số hiệu chuẩn nhỏ lẻ, số lần nổ túi khí). | Lưu toàn bộ mã thực thi Firmware ECU, bảng hiệu chuẩn động cơ lớn (Calibrations), file nhị phân Bootloader (`asboot`), bản sao lưu FOTA. |

---

## Mục Lục

1. [Tổng Quan Ngăn Xếp Chẩn Đoán (Diagnostic Stack & UDS ISO 14229)](#1-tổng-quan-ngăn-xếp-chẩn-đoán-diagnostic-stack--uds-iso-14229)
2. [Bảng Ma Trận Các Dịch Vụ UDS Cốt Lõi (Core UDS Services)](#2-bảng-ma-trận-các-dịch-vụ-uds-cốt-lõi-core-uds-services)
   - [2.1 Dịch Vụ 0x10: DiagnosticSessionControl](#21-dịch-vụ-0x10-diagnosticsessioncontrol)
   - [2.2 Dịch Vụ 0x27: SecurityAccess (Thuật Toán Seed & Key)](#22-dịch-vụ-0x27-securityaccess-thuật-toán-seed--key)
   - [2.3 Dịch Vụ 0x22 & 0x2E: Read / Write Data By Identifier (DID)](#23-dịch-vụ-0x22--0x2e-read--write-data-by-identifier-did)
   - [2.4 Dịch Vụ 0x19 & 0x14: Read & Clear DTC Information](#24-dịch-vụ-0x19--0x14-read--clear-dtc-information)
   - [2.5 Cấu Trúc Khung Phản Hồi Âm (Negative Response - NRC)](#25-cấu-trúc-khung-phản-hồi-âm-negative-response---nrc)
3. [Module DCM (Diagnostic Communication Manager: DSL, DSD, DSP)](#3-module-dcm-diagnostic-communication-manager-dsl-dsd-dsp)
4. [Ngăn Xếp Bộ Nhớ Phi Bốc Hơi (Memory Stack: NvM, MemIf, Fee, Fls)](#4-ngăn-xếp-bộ-nhớ-phi-bốc-hơi-memory-stack-nvm-memif-fee-fls)
   - [4.1 Kiến Trúc 4 Tầng Của Memory Stack](#41-kiến-trúc-4-tầng-của-memory-stack)
   - [4.2 3 Loại Khối Bộ Nhớ NVRAM Block Types (Native, Redundant, Dataset)](#42-3-loại-khối-bộ-nhớ-nvram-block-types-native-redundant-dataset)
   - [4.3 Chu Trình Đọc/Ghi Bất Đồng Bộ (`NvM_ReadAll`, `NvM_WriteAll`, `NvM_WriteBlock`)](#43-chu-trình-đọcghi-bất-đồng-bộ-nvm_readall-nvm_writeall-nvm_writeblock)
   - [4.4 Cơ Chế Giả Lập Flash EEPROM (Fee: Virtual Sectors, Wear Leveling, Garbage Collection)](#44-cơ-chế-giả-lập-flash-eeprom-fee-virtual-sectors-wear-leveling-garbage-collection)
5. [Module DEM (Diagnostic Event Manager) & Cấu Trúc Quản Lý Mã Lỗi DTC](#5-module-dem-diagnostic-event-manager--cấu-trúc-mã-lỗi-dtc)
   - [5.1 Tổng Quan Kiến Trúc 5 Phân Hệ Cốt Lõi Của Module DEM](#51-tổng-quan-kiến-trúc-5-phân-hệ-cốt-lõi-của-module-dem)
   - [5.2 Cấu Trúc Mã Lỗi DTC 3-Byte & Máy Trạng Thái Byte Trạng Thái 8-Bit (DTC Status Byte)](#52-cấu-trúc-mã-lỗi-dtc-3-byte--máy-trạng-thái-byte-trạng-thái-8-bit-dtc-status-byte)
   - [5.3 Thuật Toán Lọc Rung Lỗi Debounce (Counter-Based vs Time-Based)](#53-thuật-toán-lọc-rung-lỗi-debounce-counter-based-vs-time-based)
   - [5.4 Khung Dữ Liệu Đóng Băng (Freeze Frame Snapshot) & Extended Data Records](#54-khung-dữ-liệu-đóng-băng-freeze-frame-snapshot--extended-data-records)
   - [5.5 Chu Trình Thực Thi Function-Call-Function Chi Tiết Trong Codebase](#55-chu-trình-thực-thi-function-call-function-chi-tiết-trong-codebase)
   - [5.6 Bản Đồ Liên Kết Cấu Hình ARXML & Mã Nguồn Sinh Ra Cho Phân Hệ DEM (1:1 Mapping)](#56-bản-đồ-liên-kết-cấu-hình-arxml--mã-nguồn-sinh-ra-cho-phân-hệ-dem-11-mapping)
6. [Kiến Trúc Bootloader Ô Tô (asboot), Ứng Dụng Chính (ascore) & Vùng Lưu Trữ Firmware Dự Phòng (FOTA / Anti-Brick)](#6-kiến-trúc-bootloader-ô-tô-asboot-ứng-dụng-chính-ascore--vùng-lưu-trữ-firmware-dự-phòng-fota--anti-brick)
   - [6.0 Bản Chất Kỹ Nghệ: Nạp Bàn Thí Nghiệm (JTAG/SWD/QEMU) vs Nạp Xe Thật (UDS Bootloader) & Bản Chất Việc Sửa Linker Script](#60-bản-chất-kỹ-nghệ-nạp-bàn-thí-nghiệm-jtagswdqemu-vs-nạp-xe-thật-uds-bootloader--bản-chất-việc-sửa-linker-script)
   - [6.1 So Sánh Bản Chất Kỹ Nghệ: asboot vs ascore vs Vùng Lưu Trữ Dự Phòng](#61-so-sánh-bản-chất-kỹ-nghệ-asboot-vs-ascore-vs-vùng-lưu-trữ-dự-phòng)
   - [6.2 Giải Phẫu Cấu Trúc Module Của asboot Trong Dự Án as](#62-giải-phẫu-cấu-trúc-module-của-asboot-trong-dự-án-as)
   - [6.3 Chu Trình Nạp Flash Chuẩn UDS ISO 14229 & BSW Integration](#63-chu-trình-nạp-flash-chuẩn-uds-iso-14229--bsw-integration)
   - [6.4 Vùng Lưu Trữ Firmware Dự Phòng & 2 Kiến Trúc Chống Brick ECU](#64-vùng-lưu-trữ-firmware-dự-phòng--2-kiến-trúc-chống-brick-ecu)
   - [6.5 Cơ Chế Bàn Giao Quyền Thực Thi & Tái Định Vị Vector Table](#65-cơ-chế-bàn-giao-quyền-thực-thi--tái-định-vị-vector-table)
   - [6.6 Giải Mã Vòng Lặp for(;;) Trong StartOS() Của asboot, Vòng Đời Task OSEK Và Mô Hình Polling vs Preemptive RTOS](#66-giải-mã-vòng-lặp-for-trong-startos-của-asboot-vòng-đời-task-osek-và-mô-hình-polling-vs-preemptive-rtos)
7. [Thực Chiến & Hands-On Exercise](#7-thực-chiến--hands-on-exercise)
8. [Các Cạm Bẫy Phổ Biến (Common Pitfalls)](#8-các-cạm-bẫy-phổ-biến-common-pitfalls)
9. [Bằng Chứng Mã Nguồn & Định Nghĩa Giao Tiếp](#9-bằng-chứng-mã-nguồn--định-nghĩa-giao-tiếp-trong-paraias)
10. [Đúc Kết Kỹ Nghệ & Bảng Tra Cứu APIs](#10-đúc-kết-kỹ-nghệ--bảng-tra-cứu-apis)
11. [Bộ Câu Hỏi Phỏng Vấn (Interview Questions)](#11-bộ-câu-hỏi-phỏng-vấn)

> [!NOTE]
> **Bản Đồ Tra Cứu Nhanh 3 Chuỗi *Function-Call-Function* Trong Tài Liệu:**
> | Chuỗi | Vị trí | Chức năng chính |
> | :--- | :--- | :--- |
> | **1. Giao tiếp UDS (`DCM`)** | [Mục 3 (`L419`)](../../docs/theory/04_Diagnostic_UDS_And_Memory_Stack.md#L419) | Nhận yêu cầu UDS (`SID 0x10`) từ CAN bus $\rightarrow$ `CanIf` $\rightarrow$ `CanTp` $\rightarrow$ `PduR` $\rightarrow$ `DCM` $\rightarrow$ phát hồi đáp `[0x50, 0x01]` ra CAN bus. |
> | **2. Ghi bộ nhớ Flash (`Memory Stack`)** | [Mục 4.3 (`L1199`)](../../docs/theory/04_Diagnostic_UDS_And_Memory_Stack.md#L1199) | SWC gọi `NvM_WriteBlock` $\rightarrow$ hàng đợi `NvM_MainFunction()` $\rightarrow$ `MemIf` $\rightarrow$ `Fee` $\rightarrow$ `MCAL Fls` (`.ramtext` & FPEC) ghi xuống Flash vật lý. |
> | **3. Quản lý lỗi DTC (`DEM`)** | [Mục 5.5 (`L1918`)](../../docs/theory/04_Diagnostic_UDS_And_Memory_Stack.md#L1918) | SWC báo lỗi `AIRBAG_FAILED` $\rightarrow$ `Dem_SetEventStatus` $\rightarrow$ lọc Debounce $\rightarrow$ lưu Freeze Frame vào `NvM` $\rightarrow$ Tester đọc/xóa DTC qua UDS (`0x19`, `0x14`). |

---

## 1. Tổng Quan Ngăn Xếp Chẩn Đoán (Diagnostic Stack & UDS ISO 14229)


Ngăn xếp chẩn đoán (*Diagnostic Stack*) phục vụ việc giao tiếp giữa **Thiết bị kiểm chuẩn bên ngoài (Diagnostic Tester / Scanner cắm qua cổng OBD-II)** và các hộp **ECU** trên xe hơi để:
1. Đọc và xóa mã lỗi hư hỏng phần cứng/cảm biến (**Diagnostic Trouble Codes - DTCs**).
2. Đọc thông số thời gian thực của xe (Live Sensor Data: Điện áp bình, Nhiệt độ dầu, Tốc độ động cơ).
3. Hiệu chỉnh cấu hình (Calibration), nạp số khung xe (VIN), và cập nhật Firmware (Flashing / FOTA).
4. Khởi chạy các Routine đặc biệt như xả gió phanh, tự học vị trí bướm ga.

```mermaid
graph TD
    Tester["🖥️ Diagnostic Tester (Thiết bị cắm cổng OBD-II)"] <-->|Cáp Mạng CAN / Ethernet| HW["CAN / Eth Controller (ECU)"]
    
    subgraph "BSW: DIAGNOSTIC STACK"
        HW <--> CANTP["CanTp (ISO 15765-2) / DoIP"]
        CANTP <--> PDUR["PDU Router (PduR)"]
        PDUR <--> DCM["Module DCM (Diagnostic Communication Manager)<br>• DSL: Quản trị Session & Bảo Mật<br>• DSD: Phân giải Service ID<br>• DSP: Xử lý nội dung dịch vụ UDS"]
        DCM <--> DEM["Module DEM (Diagnostic Event Manager)<br>• Quản trị mã lỗi DTC<br>• Debouncing Filter<br>• Freeze Frame Data"]
    end
    
    subgraph "APPLICATION & RTE"
        DCM <--> RTE["Tầng RTE"]
        DEM <--> RTE
        RTE <--> SWC["Application SWC<br>(Báo cáo lỗi qua Rte_Call_SetEventStatus)"]
    end
```

### NÂNG CAO
Ở cấp độ kiến trúc hệ thống, Diagnostic Stack phải xử lý các luồng dữ liệu song song và quản lý bộ nhớ đệm (buffer management). Khi nhận một gói lệnh UDS dài qua CanTp (ISO 15765-2 Segmentation), PDUR gọi DCM cung cấp buffer (`Dcm_ProvideRxBuffer`). DCM phải tính toán timeout (P2/P2*). Nếu việc thao tác bộ nhớ kéo dài, DCM phải tự động phát NRC 0x78 (Response Pending) định kỳ để Tester không bị timeout ở Transport Layer. Sự đồng bộ giữa DCM (nhận request), DEM (đọc trạng thái fault hiện tại) và NvM (lấy snapshot data) là cực kỳ quan trọng, thường được đồng bộ thông qua các hàm callback bất đồng bộ được gọi từ BSW Scheduler (SchM).

---

## 2. Bảng Ma Trận Các Dịch Vụ UDS Cốt Lõi (Core UDS Services)


Chuẩn **ISO 14229-1 (Unified Diagnostic Services - UDS)** quy định các mã dịch vụ (*Service Identifier - SID*) chuẩn. Dưới đây là bảng phân loại các Service quan trọng nhất:

| SID Request | SID Positive Response | Tên Dịch Vụ UDS | Mô Tả Kỹ Thuật & Ứng Dụng Thực Tế |
|:---:|:---:|---|---|
| **`0x10`** | `0x50` | **DiagnosticSessionControl** | Chuyển đổi phiên làm việc (Default, Programming, Extended Diagnostic). |
| **`0x11`** | `0x51` | **ECUReset** | Yêu cầu ECU khởi động lại phần cứng (Hard Reset, Soft Reset, Key-Off-On). |
| **`0x14`** | `0x54` | **ClearDiagnosticInformation** | Xóa sạch bộ nhớ lưu trữ mã lỗi DTC và Freeze Frame trong Flash/EEPROM. |
| **`0x19`** | `0x59` | **ReadDTCInformation** | Đọc danh sách mã lỗi, số lượng lỗi, Snapshot dữ liệu lúc xảy ra lỗi. |
| **`0x22`** | `0x62` | **ReadDataByIdentifier (RDBI)** | Đọc dữ liệu biến/thông số từ ECU dựa theo mã định danh 2-byte DID. |
| **`0x2E`** | `0x6E` | **WriteDataByIdentifier (WDBI)** | Ghi dữ liệu cấu hình (VIN, Calibration data) vào bộ nhớ ECU theo DID. |
| **`0x27`** | `0x67` | **SecurityAccess** | Mở khóa bảo mật mức cao (yêu cầu Seed $\rightarrow$ tính toán Key) trước khi nạp Flash. |
| **`0x28`** | `0x68` | **CommunicationControl** | Bật / tắt tạm thời việc phát gói tin thông thường trên mạng CAN. |
| **`0x31`** | `0x71` | **RoutineControl** | Kích hoạt thực thi một hàm chức năng đặc biệt (Xả gió phanh ABS, Kiểm tra kim phun). |
| **`0x34`** | `0x74` | **RequestDownload** | Bắt đầu quy trình nạp phần mềm FOTA: Khai báo địa chỉ và dung lượng binary. |
| **`0x36`** | `0x76` | **TransferData** | Truyền các khối dữ liệu binary nhị phân vào RAM/Flash của ECU. |
| **`0x37`** | `0x77` | **RequestTransferExit** | Kết thúc quá trình truyền dữ liệu và kiểm tra toàn vẹn mã CRC. |

### NÂNG CAO
Các dịch vụ như 0x22, 0x2E, 0x31 đòi hỏi quyền truy cập dựa trên (1) Session, (2) Security Level, (3) Application State. Ma trận quyền truy cập này được định nghĩa tĩnh trong cấu hình DcmDsp (DcmDspDidInfo, DcmDspRoutineInfo). Ví dụ, DID 0xF190 (VIN) có thể cấu hình Read Allowed trong mọi Session, nhưng Write chỉ Allowed trong Extended Session và Security Level 1. Nếu không thỏa mãn, DCM tự động reject request bằng DSD mà không cần DSP xử lý, trả về 0x7F 0x2E 0x33.

### 2.1 Dịch Vụ 0x10: DiagnosticSessionControl
Mỗi ECU luôn khởi động ở chế độ mặc định (**Default Session**). Để thực hiện các tác vụ nguy hiểm, Tester phải yêu cầu chuyển Session. Mỗi session được duy trì bằng bộ đếm timeout (S3_Server, mặc định 5s). Nếu Tester ngắt kết nối không gửi thông điệp TesterPresent (0x3E), session sẽ reset về Default.
* `0x01` — **Default Session:** Phiên cơ bản, chỉ cho phép đọc thông số và đọc lỗi.
* `0x02` — **Programming Session:** Phiên nạp Flash Bootloader (vô hiệu hóa các ứng dụng thông thường).
* `0x03` — **Extended Diagnostic Session:** Cho phép điều khiển cơ cấu chấp hành và cấu hình thông số.

> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L470-L481`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L470-L481)
```xml
    <SessionList Max="TBD">
      <SHORT-NAME>SessionList</SHORT-NAME>
      <Session Comment="*" Identifier="1" Name="DS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
        <SHORT-NAME>DS</SHORT-NAME>
      </Session>
      <Session Comment="*" Identifier="2" Name="PRGS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
        <SHORT-NAME>PRGS</SHORT-NAME>
      </Session>
      <Session Comment="*" Identifier="3" Name="EXTDS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
        <SHORT-NAME>EXTDS</SHORT-NAME>
      </Session>
    </SessionList>
```

> ⚡ **Mã nguồn C được sinh ra (Generated C Code):** [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L105-L127`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L105-L127)
```c
/* Generator tự động ánh xạ thuộc tính XML sang mảng struct Dcm_DspSessionRowType */
static const Dcm_DspSessionRowType DspSessionList[] = {
    {
        .DspSessionLevel = 1,              /* Name="DS" (Default Session 0x01) */
        .DspSessionP2ServerMax = 5000,     /* P2ServerMaxTimeMs="5000" */
        .DspSessionP2StarServerMax = 500,  /* P2StartServerMaxTimeMs="500" */
        .Arc_EOL = FALSE
    },
    {
        .DspSessionLevel = 2,              /* Name="PRGS" (Programming Session 0x02) */
        .DspSessionP2ServerMax = 5000,
        .DspSessionP2StarServerMax = 500,
        .Arc_EOL = FALSE
    },
    {
        .DspSessionLevel = 3,              /* Name="EXTDS" (Extended Session 0x03) */
        .DspSessionP2ServerMax = 5000,
        .DspSessionP2StarServerMax = 500,
        .Arc_EOL = FALSE
    },
    {
        .Arc_EOL = TRUE                    /* Đánh dấu kết thúc mảng */
    }
};
```

### 2.2 Dịch Vụ 0x27: SecurityAccess (Thuật Toán Seed & Key)

Quy trình bắt tay bảo mật 2 bước để ngăn chặn truy cập trái phép vào ECU (ví dụ ngăn chặn Odometer tampering - tua công tơ mét).

> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L482-L493`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L482-L493)
```xml
    <SecurityList Max="TBD">
      <SHORT-NAME>SecurityList</SHORT-NAME>
      <Security Comment="*" CompareKeyCallback="NULL" GetSeedCallback="NULL" Identifier="6" KeySize="4" Name="PRGS" SeedSize="4">
        <SHORT-NAME>PRGS</SHORT-NAME>
      </Security>
      <Security Comment="*" CompareKeyCallback="Diag_CompareKeyEXTDS" GetSeedCallback="Diag_GetSeedEXTDS" Identifier="1" KeySize="4" Name="EXTDS" SeedSize="4">
        <SHORT-NAME>EXTDS</SHORT-NAME>
      </Security>
      <Security Comment="Level 0, is the default for each session when enterred" CompareKeyCallback="NULL" GetSeedCallback="NULL" Identifier="0" KeySize="4" Name="DS" SeedSize="4">
        <SHORT-NAME>DS</SHORT-NAME>
      </Security>
    </SecurityList>
```

> ⚡ **Mã nguồn C được sinh ra (Generated C Code):** [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L56-L99`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L56-L99)
```c
/* Generator tự động liên kết các hàm callback được khai báo trong ARXML */
extern Std_ReturnType Diag_GetSeedEXTDS (uint8 *securityAccessDataRecord, uint8 *seed, Dcm_NegativeResponseCodeType *errorCode);
extern Std_ReturnType Diag_CompareKeyEXTDS (uint8 *key);

static const Dcm_DspSecurityRowType DspSecurityList[] = {
    {
        .DspSecurityLevel = 6,          /* Name="PRGS" (Identifier="6") */
        .DspSecuritySeedSize = 4,       /* SeedSize="4" */
        .DspSecurityKeySize = 4,        /* KeySize="4" */
        .GetSeed = NULL,
        .CompareKey = NULL,
        .Arc_EOL = FALSE
    },
    {
        .DspSecurityLevel = 1,          /* Name="EXTDS" (Identifier="1") */
        .DspSecuritySeedSize = 4,       /* SeedSize="4" */
        .DspSecurityKeySize = 4,        /* KeySize="4" */
        .GetSeed = Diag_GetSeedEXTDS,         /* Gắn hàm callback lấy Seed */
        .CompareKey = Diag_CompareKeyEXTDS,   /* Gắn hàm callback so khớp Key */
        .Arc_EOL = FALSE
    },
    {
        .DspSecurityLevel = 0,          /* Name="DS" (Identifier="0" - Level 0 Default) */
        .DspSecuritySeedSize = 4,
        .DspSecurityKeySize = 4,
        .GetSeed = NULL,
        .CompareKey = NULL,
        .Arc_EOL = FALSE
    },
    {
        .Arc_EOL = TRUE
    }
};
```

```mermaid
sequenceDiagram
    autonumber
    actor Tester as Diagnostic Tester
    participant ECU as Hộp Điều Khiển ECU (DCM)

    Note over Tester,ECU: Bước 1: Yêu cầu mã ngẫu nhiên (Seed)
    Tester->>ECU: Request: 0x27 0x01 (SecurityAccess - Request Seed Level 1)
    Note over ECU: ECU sinh số ngẫu nhiên (VD: 0xA1B2C3D4)
    ECU-->>Tester: Positive Response: 0x67 0x01 0xA1 0xB2 0xC3 0xD4 (Seed)
    
    Note over Tester: Tester dùng thuật toán bí mật f(Seed, SecretKey) -> Key
    Note over ECU: ECU cũng tự tính toán kết quả f(Seed, SecretKey) nội bộ
    
    Note over Tester,ECU: Bước 2: Gửi khóa giải mã (Send Key)
    Tester->>ECU: Request: 0x27 0x02 0x5E 0x89 0xF1 0x02 (Calculated Key)
    
    alt Khóa trùng khớp
        Note over ECU: Mở khóa Security Level 1 thành công!
        ECU-->>Tester: Positive Response: 0x67 0x02 (Access Granted)
    else Khóa sai hoặc quá thời gian
        Note over ECU: Báo lỗi bảo mật và khóa trong 10 giây
        ECU-->>Tester: Negative Response: 0x7F 0x27 0x35 (Invalid Key)
    end
```

> 📁 **Mã nguồn thực tế trong dự án đối chiếu:**  
> - BSW DCM Security Dispatcher: [`as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c: L1705-L1743`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c#L1705-L1743) (`DspUdsSecurityAccess`)  
> - Bootloader Seed/Key Callback: [`as/com/as.infrastructure/boot/common/bl_sessec.c: L29-L65`](../../as/com/as.infrastructure/boot/common/bl_sessec.c#L29-L65) (`BL_GetProgramSessionSeed` & `BL_CompareProgramSessionKey`)

🔧 **Code C Minh Họa Nguyên Lý: Thuật toán f(Seed, Key) và Pitfall Attempt Counter**
```c
// Ví dụ thuật toán XOR/CRC đơn giản (Chỉ mang tính chất minh họa học thuật)
uint32 Calculate_Key(uint32 Seed, uint32 SecretKey) {
    // ⚠️ Warning: Thuật toán thực tế dùng AES-128/RSA, đây chỉ là dummy example
    return (Seed ^ SecretKey) + 0x12345678; 
}

// State Machine trong DCM
static uint8 SecurityAttemptCounter = 0;
static boolean IsLockedOut = FALSE;

Std_ReturnType Dcm_ProcessSecurityAccess(uint32 ReceivedKey) {
    if (IsLockedOut) {
        return E_NOT_OK; // ❌ Phải chờ Delay Timer (ví dụ 10 giây) kết thúc
    }
    
    uint32 ExpectedKey = Calculate_Key(CurrentSeed, APP_SECRET_KEY);
    
    if (ReceivedKey == ExpectedKey) {
        SecurityAttemptCounter = 0; // ✅ Best Practice: Luôn reset counter khi đúng để tránh khóa do tích lũy
        Unlock_Security_Level();
        return E_OK;
    } else {
        SecurityAttemptCounter++;
        if (SecurityAttemptCounter >= 3) {
            IsLockedOut = TRUE;
            Start_Penalty_Timer(10000); // 💀 Critical: Khóa 10 giây (Anti-bruteforce bảo vệ Brute Force Attack)
        }
        return E_NOT_OK;
    }
}
```

### 2.3 Dịch Vụ 0x22 & 0x2E: Read / Write Data By Identifier (DID)
Mỗi thông số được định danh bằng một số nguyên 2-byte (**DID - Data Identifier**):
* `0xF190`: Mã nhận diện xe VIN (17 ký tự ASCII).
* `0xF189`: Phiên bản phần mềm ECU Software Version.
* `0x0100`: Điện áp ắc-quy (Battery Voltage).

💡 **Code Example: Gửi UDS Request 0x22 & 0x2E (Đọc/Ghi VIN)**
```text
[ĐỌC VIN - Service 0x22, DID 0xF190]
Request  (Tester -> ECU): 0x22 0xF1 0x90
Response (ECU -> Tester): 0x62 0xF1 0x90 0x57 0x41 0x55 0x5A 0x5A 0x5A ... (Chuỗi ASCII của WAUZZZ...)

[GHI VIN - Service 0x2E, DID 0xF190]
Request  (Tester -> ECU): 0x2E 0xF1 0x90 0x57 0x41 0x55 0x5A 0x5A 0x5A ...
Response (ECU -> Tester): 0x6E 0xF1 0x90 (Báo hiệu ECU đã nhận và ghi thành công)
```
*(Nếu việc ghi mất thời gian, ECU sẽ trả về NRC 0x78 cho Tester đợi, sau đó trả về 0x6E).*

### 2.4 Dịch Vụ 0x19 & 0x14: Read & Clear DTC Information
* `0x19 0x01`: Yêu cầu báo cáo số lượng mã lỗi theo mặt nạ trạng thái (*reportNumberOfDTCByStatusMask*).
* `0x19 0x02`: Yêu cầu báo cáo danh sách mã lỗi theo mặt nạ trạng thái (*reportDTCByStatusMask*).
* `0x19 0x04`: Đọc dữ liệu đóng băng Snapshot của một mã lỗi cụ thể (*reportDTCSnapshotRecordByDTCNumber*).
* `0x14 0xFF 0xFF 0xFF`: Xóa toàn bộ mã lỗi của tất cả các nhóm lỗi.

### 2.5 Cấu Trúc Khung Phản Hồi Âm (Negative Response - NRC)

Khi một yêu cầu không hợp lệ hoặc bị từ chối, ECU trả về khung lỗi có định dạng 3 byte:
```
+------------+------------------------+---------------------------------+
| Byte 0: 7F | Byte 1: Requested SID  | Byte 2: NRC (Negative Resp Code)|
+------------+------------------------+---------------------------------+
```

| Mã NRC | Tên Mã Lỗi Chuẩn | Ý Nghĩa Kỹ Thuật |
|:---:|---|---|
| **`0x11`** | `serviceNotSupported` | ECU không hỗ trợ Service ID này (ví dụ gửi 0xAA không tồn tại). |
| **`0x12`** | `subFunctionNotSupported` | Sub-function không được hỗ trợ trong phiên hiện tại. |
| **`0x13`** | `incorrectMessageLengthOrInvalidFormat` | Chiều dài byte của gói tin Request bị sai so với cấu hình chuẩn. |
| **`0x22`** | `conditionsNotCorrect` | Điều kiện xe chưa thỏa mãn (ví dụ: đòi xả phanh ABS nhưng xe đang chạy 100km/h). |
| **`0x31`** | `requestOutOfRange` | Tham số DID hoặc Routine ID vượt quá dải cho phép. |
| **`0x33`** | `securityAccessDenied` | Chưa mở khóa dịch vụ `0x27` thành công. |
| **`0x78`** | `responsePending` | ECU đã nhận lệnh hợp lệ nhưng đang bận xử lý tác vụ dài (ví dụ: Ghi Flash/EEPROM), Tester chờ tiếp. |

---

## 3. Module DCM (Diagnostic Communication Manager: DSL, DSD, DSP)

> 💡 **Giải Mã Viết Tắt 3 Phân Hệ Cốt Lõi Của Module DCM:**
> * **DSL (Diagnostic Session Layer):** Tầng Quản trị Phiên Chẩn đoán & Giao tiếp Vận chuyển (quản trị Session, trạng thái Security Level, giám sát các bộ định thời P2/P2* Timer và cấp phát/khóa bộ đệm Rx/Tx Buffer giao tiếp với PduR/CanTp).
> * **DSD (Diagnostic Service Dispatcher):** Tầng Phân phối & Điều phối Dịch vụ (kiểm tra tính hợp lệ của định dạng bản tin, thẩm tra quyền thực thi dịch vụ theo Session/Security hiện hành và định tuyến SID sang hàm xử lý tương ứng).
> * **DSP (Diagnostic Service Processing):** Tầng Hiện thực hóa & Xử lý Nghiệp vụ Dịch vụ (thực thi logic chi tiết của từng SID cụ thể như 0x10, 0x22, 0x2E, 0x27, 0x19... và tương tác với DEM/NvM).  
> ⚠️ *Lưu ý thuật ngữ:* Trong kiến trúc chuẩn AUTOSAR DCM, phân hệ thứ ba luôn là **DSP** (*Processing*), không phải **DCP**. (Nếu gặp chữ *DCP* trong một số câu hỏi hoặc tài liệu ngoài lề, đó thường là gõ nhầm từ DSP, hoặc là viết tắt của *Diagnostic Communication Protocol* / *Data Collection Point*, hoàn toàn không thuộc cấu trúc 3 tầng con nội bộ của AUTOSAR DCM).

Trong mã nguồn thực tế của dự án, module DCM được phân chia thành các tệp chuyên biệt tại thư mục [`as/com/as.infrastructure/diagnostic/Dcm/`](../../as/com/as.infrastructure/diagnostic/Dcm/):
- [`Dcm.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm.c): Bộ điều phối chu kỳ hoạt động chung ([`Dcm_MainFunction()`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm.c#L97)).
- [`Dcm_Dsl.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsl.c) (**DSL**): Quản trị phiên chẩn đoán, P2/P2*/S3 timer, cấp phát bộ đệm và giao tiếp với PduR.
- [`Dcm_Dsd.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsd.c) (**DSD**): Giải mã Service Identifier (SID), thẩm tra quyền Session/Security, điều phối dịch vụ.
- [`Dcm_Dsp.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c) (**DSP**): Hiện thực hóa từng dịch vụ UDS cụ thể (0x10, 0x22, 0x2E, 0x27, 0x19...).

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│              KIẾN TRÚC 3 PHÂN HỆ NỘI BỘ VÀ CHU TRÌNH ĐIỀU PHỐI BUFFER CỦA DCM (ISO 14229)        │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   Yêu Cầu Từ CanTp / PduR (SF/FF)                                 Phát Hồi Đáp Ra CanTp / PduR   │
│            │ (1. Cấp đệm nhận)                                              ▲ (5. Transmit Tx)   │
│            ▼                                                                │                    │
│   ┌─────────────────────────────────────────────────────────────────────────┴────────────────┐   │
│   │ 1. DSL (Diagnostic Session Layer) [Dcm_Dsl.c] - Quản Trị Phiên, Timer & Bộ Đệm Truyền    │   │
│   │    • [Bước 1]: DslProvideRxBufferToPdur() -> Cấp RxBuffer (Buffer1 512B) & dừng S3 timer │   │
│   │    • [Bước 2]: DslRxIndicationFromPduR() -> Giám sát P2 Server Timer & nạp buffer DSD    │   │
│   │    • [Bước 5]: DslMain() -> PduR_DcmTransmit() phát khung phản hồi (Buffer2) ra CAN Bus │   │
│   │    • [Bước 6]: DslTxConfirmation() -> Giải phóng Rx/Tx Buffer về trạng thái AVAILABLE    │   │
│   └─────────────────────────────────────────┬────────────────────────────────────────────────┘   │
│                                             │                                                    │
│                                             ▼ DsdDslDataIndication()                             │
│   ┌──────────────────────────────────────────────────────────────────────────────────────────┐   │
│   │ 2. DSD (Diagnostic Service Dispatcher) [Dcm_Dsd.c] - Điều Phối & Phân Quyền Dịch Vụ     │   │
│   │    • [Bước 3]: Chu kỳ Task gọi DsdMain() -> DsdHandleRequest()                           │   │
│   │    • Thẩm định SID: lookupSid() (Không hỗ trợ -> tạo NRC 0x11: serviceNotSupported)      │   │
│   │    • Thẩm tra phiên: DspCheckSessionLevel() (Sai session -> NRC 0x7E / 0x12)             │   │
│   │    • Thẩm tra bảo mật: DspCheckSecurityLevel() (Chưa giải mã Seed/Key -> NRC 0x33)      │   │
│   │    • Điều phối hàm: selectServiceFunction(currentSid)                                    │   │
│   └─────────────────────────────────────────┬────────────────────────────────────────────────┘   │
│                                             │                                                    │
│                                             ▼ Con trỏ hàm dịch vụ nghiệp vụ                      │
│   ┌──────────────────────────────────────────────────────────────────────────────────────────┐   │
│   │ 3. DSP (Diagnostic Service Processing) [Dcm_Dsp.c] - Hiện Thực Hóa Dịch Vụ Chẩn Đoán    │   │
│   │    • [Bước 4]: Xử lý logic từng SID cụ thể:                                              │   │
│   │      ├── SID 0x10 -> DspUdsDiagnosticSessionControl() (Chuyển Default/Extended/Prog)     │   │
│   │      ├── SID 0x27 -> DspUdsSecurityAccess() (Cấp Seed & xác thực khóa Key)               │   │
│   │      ├── SID 0x22 / 0x2E -> DspUdsReadDataByIdentifier() / DspUdsWriteDataByIdentifier() │   │
│   │      └── SID 0x19 / 0x14 -> DspUdsReadDtcInformation() / DspUdsClearDiagnosticInformation│   │
│   │    • Đóng gói dữ liệu và gọi DsdDspProcessingDone() để nạp SID Response (+ 0x40)        │   │
│   │    • Báo DSL phát bản tin: DslDsdProcessingDone(DSD_TX_RESPONSE_READY)                   │   │
│   └────────────────────────┬─────────────────────────────────────┬───────────────────────────┘   │
│                            │                                     │                               │
│                            ▼ Đọc/Ghi DTC Freeze Frame            ▼ Đọc/Ghi DID NVRAM Block       │
│                 ┌──────────────────────┐             ┌──────────────────────┐                    │
│                 │      Module DEM      │             │      Module NvM      │                    │
│                 │  (Diagnostic Event   │             │ (Non-Volatile Memory │                    │
│                 │       Manager)       │             │       Manager)       │                    │
│                 └──────────────────────┘             └──────────────────────┘                    │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

### Chu Trình Thực Thi Function-Call-Function Chi Tiết Trong Codebase

Dưới đây là chuỗi gọi hàm *Function-Call-Function* hoàn chỉnh hai chiều (Chiều gọi hàm `──► Gọi:` và Chiều hoàn tất trả về `◄── Trả về (Return):`) khi Tester phát một yêu cầu chẩn đoán UDS (ví dụ: chuyển phiên chẩn đoán SID 0x10 DiagnosticSessionControl hoặc đọc dữ liệu SID 0x22 ReadDataByIdentifier) từ bus mạng CAN tới DCM và phát hồi đáp ra mạng, được đối chiếu chi tiết theo từng Target Build:

> 📁 **File tham chiếu trong luồng:** [`CanIf.c`](../../as/com/as.infrastructure/communication/CanIf/CanIf.c) | [`CanTp.c`](../../as/com/as.infrastructure/communication/CanTp/CanTp.c) | [`PduR_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/PduR_Cfg.h) | [`Dcm.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm.c) | [`Dcm_Dsl.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsl.c) | [`Dcm_Lcfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c) | [`Dcm_Dsd.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsd.c) | [`SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c) | [`Dcm_Dsp.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c) | [`Os_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c) | [`Can.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c)

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: LUỒNG CHẨN ĐOÁN UDS (CAN RX ISR -> DCM DSL/DSD/DSP -> CANTP -> CAN TX ISR) │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / ISR (CALL #)          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI TRẠNG THÁI                            │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ CAN1_RX0 ISR2 (Async Event)  │ Can_1_RxIsr -> CanIf_RxIndication -> CanTp_RxIndication (SF)      │
│   [Giai đoạn 1 — Ngắt Rx]    │   ├─► PduR -> DslProvideRxBufferToPdur() cấp Buffer1 (Zero-Copy)  │
│                              │   ├─► Ghi payload [0x10, 0x01] thẳng vào Buffer1                  │
│                              │   └─► DslRxIndicationFromPduR -> DsdDslDataIndication = TRUE      │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ SchM_BswService (Call #1)    │ CanTp_MainFunction() [chạy trước, rỗng] -> Dcm_MainFunction()     │
│   [Giai đoạn 2 & 3a — 10ms]  │   ├─► DsdMain -> DspUdsDiagnosticSessionControl() -> Buffer2 (6B) │
│                              │   ├─► DslDsdProcessingDone() -> DSD_PENDING_RESPONSE_SIGNALED     │
│                              │   └─► DslMain -> CanTp_Transmit() dựng state = TX_WAIT_TRANSMIT   │
│                              │                                                                   │
│ SchM_BswService (Call #2)    │ CanTp_MainFunction() [chạy trước Dcm_Main trong SchM.c:L524]      │
│   [Giai đoạn 3b — 10ms]      │   ├─► sendNextTxFrame -> Dcm_ProvideTxBuffer (lấy Buffer2)        │
│                              │   └─► CanIf_Transmit -> Can_Write() -> state = TX_WAIT_TX_CONF    │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ CAN1_TX ISR2 (Async Event)   │ Can_1_TxIsr -> CanIf_TxConfirmation -> CanTp_TxConfirmation       │
│   [Giai đoạn 4 — Ngắt Tx]    │   └─► Dcm_TxConfirmation -> DslTxConfirmation() giải phóng đệm ✔  │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  🌐 CHUỖI GỌI HÀM XỬ LÝ YÊU CẦU CHẨN ĐOÁN UDS: TỪ CAN BUS ĐẾN DCM VÀ PHÁT HỒI ĐÁP            │
│  [TARGET A: BOARD="lm3s6965evb" (QEMU SLCAN) | TARGET B: BOARD="stm32f107vc" (Silicon bxCAN)] │
└────────────────────────────────────────────────────────────────────────────────────────────────┘

==================================================================================================
  GIAI ĐOẠN 1: TIẾP NHẬN BẢN TIN TỪ CAN BUS VÀO DCM (Rx Call & Return Chain - Ngắt Đồng Bộ)
==================================================================================================

─── [CONTEXT: CAN1_RX0 ISR2 (Async) | Chạy trong ngữ cảnh ngắt -> Cấp Buffer1 & dựng cờ DSD] ────

1. [TẦNG 0: KHỐI PHẦN CỨNG CAN CONTROLLER & BỘ THU PHÁT VẬT LÝ]
   • Thiết bị chẩn đoán ngoại vi (Diagnostic Tester) phát khung tin CAN ID 0x731 chứa payload UDS Session Control [0x02, 0x10, 0x01, ...].
   • CAN Transceiver giải mã mức điện áp vi sai trên bus thành dòng bit số đưa vào CAN Controller.
         │
         ▼
2. [TẦNG 1: TRÌNH ĐIỀU KHIỂN PHẦN CỨNG MCAL CAN DRIVER & VECTOR NGẮT (PHÂN NHÁNH THEO TARGET)]
   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU (lm3s6965evb)     │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Gọi: arch/common/mcal/SCan.c: L171         │ • Phần cứng bxCAN nhận frame vào FIFO 0      │
   │ • Nhận chuỗi ký tự SLCAN từ UART1 ảo:        │ • NVIC kích hoạt ngắt ngoại vi Vector 20     │
   │   "t73180210010000000000\r"                  │   (CAN1_RX0_IRQn, Exception 36)              │
   │ • Giải mã thành struct Can_PduType và gọi:   │ • knl_isr_handler gọi tisr_pc[20]() tại      │
   │   CanIf_RxIndication(pdu.busid,              │   Os_Cfg.c: L1048 -> Can_1_RxIsr()           │
   │                      SCANID(pdu.canid),      │ • Can_1_RxIsr() trong arch/stm32f1/mcal/     │
   │                      pdu.dlc, pdu.data);     │   Can.c: L222 gọi Can_RxIsr(CAN_CTRL_1):     │
   │                                              │   - Đọc phần cứng CAN_Receive(canHw, ...)    │
   │                                              │   - Tra cứu HOH và gọi callback:             │
   │                                              │     GET_CALLBACKS()->RxIndication(...)       │
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘
   ──► Gọi: CanIf_RxIndication(Hrh, CanId, CanDlc, CanSduPtr);
         │
         ▼
3. [TẦNG 2: GIAO DIỆN CAN TRUNG GIAN (CanIf.c & CanIf_Cfg.c)]
   a) CanIf_RxIndication(Hrh, CanId, CanDlc, CanSduPtr) (CanIf.c:L1145):
      - Nhiệm vụ: Xác thực khởi tạo `CanIf_Global.initRun` và dữ liệu hợp lệ.
      ──► Gọi: `scheduleRxIndication(Hrh, CanId, CanDlc, CanSduPtr);` (CanIf.c:L317)

   b) scheduleRxIndication(...) (CanIf.c:L317-L430):
      - Nhiệm vụ: Lọc CAN ID `0x731`, nhận diện `entry->CanIfRxUserType` bằng `CANIF_USER_TYPE_CAN_TP` (CanIf.c:L409).
      - Đóng gói: gán `CanTpRxPdu.SduLength` bằng `CanDlc` và `CanTpRxPdu.SduDataPtr` bằng `(uint8*)CanSduPtr`.
      ──► Gọi: `CanTp_RxIndication(entry->CanIfCanRxPduId, &CanTpRxPdu);` (CanIf.c:L415)
         │
         ▼
4. [TẦNG 3: TẦNG VẬN CHUYỂN CANTP & ĐỊNH TUYẾN PDUR (CanTp.c & PduR_Cfg.h)]
   a) CanTp_RxIndication(CanTpRxPduId, &CanTpRxPdu) (CanTp.c:L1128-L1235):
      - Nhiệm vụ: Giải mã loại khung qua PCI Byte: gán `frameType` từ kết quả gọi `getFrameType(...)`.
      - Phân nhánh `switch (frameType)` (CanTp.c:L1190): nhận diện `SINGLE_FRAME`.
      ──► Gọi: `handleSingleFrame(rxConfigParams, runtimeParams, CanTpRxPduPtr);` (CanTp.c:L1194)

   b) handleSingleFrame(rxConfig, rxRuntime, rxPduData) (CanTp.c:L775-L838):
      - Nhiệm vụ: Trích xuất `pduLength` bằng `2`, đặt `rxRuntime->transferTotal = pduLength;`.
      ──► Gọi: `copySegmentToPduRRxBuffer(rxConfig, rxRuntime, data, pduLength, &bytesWrittenToSduRBuffer);` (CanTp.c:L823)

   c) copySegmentToPduRRxBuffer() (CanTp.c:L343-L379) - Pha 1: Xin Cấp Đệm:
      - Nhiệm vụ: Do đệm nhận chưa được cấp (`rxRuntime->pdurBuffer` bằng `NULL`), gọi lên PduR xin bộ đệm:
      ──► Gọi: `PduR_CanTpProvideRxBuffer(rxConfig->PduR_PduId, rxRuntime->transferTotal, &rxRuntime->pdurBuffer);` (CanTp.c:L361)

   d) Ánh xạ Zero-Cost Routing trong PduR_Cfg.h:L111:
      ```c
      #define PduR_CanTpProvideRxBuffer Dcm_ProvideRxBuffer
      ```
      ──► Gọi: Dcm_ProvideRxBuffer(dcmRxPduId, tpSduLength, pduInfoPtr) (Dcm.c:L110-L122)
      ──► Gọi: `DslProvideRxBufferToPdur(dcmRxPduId, tpSduLength, (const PduInfoType**)pduInfoPtr);` (Dcm_Dsl.c:L698)

   e) DslProvideRxBufferToPdur(...) (Dcm_Dsl.c:L698-L750) — **Đoạn Cấp Phát Bộ Đệm Nhận (Zero-Copy Buffer Provisioning):**
      - **Bản chất:** Đây chính là bước `CanTp` (qua `PduR`) đi **"xin/mượn" địa chỉ vùng nhớ RAM của `DCM`**. `CanTp` truyền vào con trỏ 2 cấp `pduInfoPtr` (trỏ tới `rxRuntime->pdurBuffer` đang `NULL`), còn `DCM` điền địa chỉ vùng RAM `Buffer1` của mình vào đó để `CanTp` ghi thẳng payload UDS mà không cần copy trung gian.
      - **Chi tiết từng bước thực thi:**
        1. **Bảo vệ vùng găng (`L707`):** Gọi `Irq_Save(state);` tạm khóa ngắt cục bộ để tránh xung đột trạng thái bộ đệm.
        2. **Tra cứu cấu hình & bộ đệm (`L708-L709`):** Gọi `findRxPduIdParentConfigurationLeafs(dcmRxPduId, ...)` dò ngược từ `dcmRxPduId` lên `protocolRow` và `runtime`, lấy `externalRxBuffer = protocolRow->DslProtocolRxBufferID` (trỏ tới `Buffer1` kích thước 512 bytes tại Dcm_Lcfg.c:L368-L376).
        3. **Kiểm tra sức chứa (`L710, L741-L743`):** Kiểm tra `externalRxBuffer->pduInfo.SduLength >= tpSduLength` (`512 >= tpSduLength`). Nếu bản tin Tester vượt quá 512 bytes, trả về `BUFREQ_OVFL` (Buffer Overflow).
        4. **Kiểm tra rảnh & Cấp phát bộ đệm theo 3 kịch bản (`L711-L740`):**
           * *Kịch bản chính — `Buffer1` rảnh (`L711-L719`):* Khi `runtime->externalRxBufferStatus == NOT_IN_USE` và `externalRxBuffer->externalBufferRuntimeData->status == BUFFER_AVAILABLE`:
             - Khóa bộ đệm: `externalRxBuffer->externalBufferRuntimeData->status = BUFFER_BUSY;` (`L714`).
             - Gắn vùng RAM đích & độ dài cần nhận: `runtime->diagnosticRequestFromTester.SduDataPtr = externalRxBuffer->pduInfo.SduDataPtr;` (`L715`) và `SduLength = tpSduLength;` (`L716`).
             - **Giao chìa khóa bộ đệm cho `CanTp/PduR`:** `*pduInfoPtr = &(runtime->diagnosticRequestFromTester);` (`L717`) — biến `rxRuntime->pdurBuffer` bên `CanTp` lúc này trỏ thẳng vào `Buffer1`.
             - Chuyển quyền sở hữu: `runtime->externalRxBufferStatus = PROVIDED_TO_PDUR;` (`L718`), đặt `ret = BUFREQ_OK;` (`L719`).
           * *Kịch bản dự phòng — `Buffer1` đang bị `DSD` xử lý service trước đó (`L721-L733`):* Nếu `externalRxBufferStatus == PROVIDED_TO_DSD`, thử cấp phát bộ đệm phụ `runtime->localRxBuffer` (nếu rảnh và `tpSduLength < DCM_DSL_LOCAL_BUFFER_LENGTH`).
           * *Kịch bản bận (`L734-L739`):* Nếu `Buffer1` đang bị `PduR`/`CanTp` giữ cho yêu cầu khác, trả về `BUFREQ_BUSY`.
        5. **Dừng $S_3$ timer & Mở ngắt (`L744-L748`):** Nếu `ret == BUFREQ_OK`, gọi `stopS3SessionTimer(runtime);` (`L745`) để dừng timeout phiên chẩn đoán, sau đó gọi `Irq_Restore(state);` (`L748`).
      ◄── Trả về (Return): return BUFREQ_OK; (Báo cấp phát đệm thành công về cho Dcm_ProvideRxBuffer tại `Dcm.c: L121`)

   f) Trả về chuỗi gọi cấp đệm:
      ◄── Trả về (Return): Dcm_ProvideRxBuffer trả về BUFREQ_OK cho PduR_CanTpProvideRxBuffer.
      ◄── Trả về (Return): PduR_CanTpProvideRxBuffer trả về BUFREQ_OK cho copySegmentToPduRRxBuffer (tại dòng CanTp.c: L361).

   g) copySegmentToPduRRxBuffer() (CanTp.c:L354-L356) - Pha 2: Ghi Trực Tiếp RAM:
      - Nhận được `ret == BUFREQ_OK`, gán `rxRuntime->pdurBufferCount = 0;`.
      - Vòng lặp `while` quay lại, lúc này `rxRuntime->pdurBuffer != NULL`:
        Ghi trực tiếp payload [0x10, 0x01] từ khung CAN vào mảng RAM Buffer1 của DCM:
        ```c
        while ((*bytesWrittenSuccessfully < segmentSize ) && (rxRuntime->pdurBuffer->SduLength > rxRuntime->pdurBufferCount)) {
            rxRuntime->pdurBuffer->SduDataPtr[rxRuntime->pdurBufferCount++] = segment[(*bytesWrittenSuccessfully)++];
        }
        ```
      - Cập nhật số byte đã nhận: `rxRuntime->transferCount += segmentSize;` (CanTp.c:L373).
      ◄── Trả về (Return): return BUFREQ_OK; (Báo sao chép xong về cho handleSingleFrame tại CanTp.c: L823)

   h) handleSingleFrame() (CanTp.c:L825-L828) - Báo Nhận Hoàn Tất:
      - Nhận `ret == BUFREQ_OK`, CanTp xác nhận đã nhận trọn vẹn bản tin UDS Single Frame:
      ──► Gọi: `PduR_CanTpRxIndication(rxConfig->PduR_PduId, NTFRSLT_OK);` (CanTp.c:L826)

   i) Ánh xạ Zero-Cost Routing trong PduR_Cfg.h:L112:
      ```c
      #define PduR_CanTpRxIndication Dcm_RxIndication
      ```
      ──► Gọi: Dcm_RxIndication(dcmRxPduId, result) (Dcm.c:L125-L131)
      ──► Gọi: `DslRxIndicationFromPduR(dcmRxPduId, result);` (Dcm_Dsl.c:L759)

   j) DslRxIndicationFromPduR(...) (Dcm_Dsl.c:L759-L903):
      - Cài đặt timer phản hồi $P_2\_Server$: `runtime->stateTimeoutCount = DCM_CONVERT_MS_TO_MAIN_CYCLES(sessionRow->DspSessionP2ServerMax);` (Dcm_Dsl.c:L856).
      - Chuyển quyền quản lý đệm sang DSD: `runtime->externalRxBufferStatus = PROVIDED_TO_DSD;` (Dcm_Dsl.c:L857).
      ──► Gọi: `DsdDslDataIndication(&(runtime->diagnosticRequestFromTester), protocolRow->DslProtocolSIDTable, protocolRx->DslProtocolAddrType, mainConnection->DslProtocolTx->DcmDslProtocolTxPduId, &(runtime->diagnosticResponseFromDsd), dcmRxPduId);` (Dcm_Dsl.c:L870-L876 -> Dcm_Dsd.c:L391)

   k) DsdDslDataIndication(...) (Dcm_Dsd.c:L391-L401):
      - Ghi nhận dữ liệu vào struct nội bộ `msgData`, bật cờ xử lý: `dsdDslDataIndication = TRUE;` (Dcm_Dsd.c:L400).
      ◄── Trả về (Return): return; (void)

   l) Chuỗi Unwind kết thúc Ngắt tiếp nhận:
      ◄── Trả về (Return): DsdDslDataIndication -> DslRxIndicationFromPduR -> Dcm_RxIndication -> PduR_CanTpRxIndication -> handleSingleFrame -> CanTp_RxIndication -> scheduleRxIndication -> CanIf_RxIndication -> Can_RxIsr.
      - Call Stack ngắt phần cứng được giải phóng hoàn toàn, CPU thoát ngắt trở lại luồng thực thi nền OSEK RTOS!

==================================================================================================
  GIAI ĐOẠN 2: ĐIỀU PHỐI DỊCH VỤ DSD & XỬ LÝ DSP (Task Execution & Service Dispatching)
==================================================================================================

─── [CONTEXT: SchM_BswService — Call #1 (10ms) | Dcm_MainFunction() -> DSD -> DSP] ───────────────

5. [TẦNG 4: ĐIỀU PHỐI DỊCH VỤ DSD & THẨM TRA QUYỀN (Dcm_Dsd.c & Dcm.c)]
   a) Hệ điều hành OSEK RTOS kích hoạt Task định kỳ TASK(SchM_BswService) (SchM.c:L491-L555, gọi `SCHM_MAINFUNCTION_DCM();` tại L526):
      ──► Gọi: Dcm_MainFunction() (Dcm.c:L97-L104)
      ──► Gọi: `DsdMain();` (Dcm_Dsd.c:L291)

   b) DsdMain() (Dcm_Dsd.c:L291-L297):
      - Kiểm tra cờ: Phát hiện `dsdDslDataIndication` bằng `TRUE` -> hạ cờ `dsdDslDataIndication = FALSE;`.
      ──► Gọi: `DsdHandleRequest();` (Dcm_Dsd.c:L300)

   c) DsdHandleRequest() (Dcm_Dsd.c:L300-L360):
      - Trích xuất SID: `currentSid = msgData.pduRxData->SduDataPtr[0];` (giá trị 0x10).
      - Thẩm định quyền: Tra cứu `lookupSid()`, thẩm tra session qua `DspCheckSessionLevel()`, thẩm tra bảo mật qua `DspCheckSecurityLevel()`.
      - Mọi điều kiện hợp lệ, DSD điều hướng sang DSP:
      ──► Gọi: `selectServiceFunction(currentSid);` (Dcm_Dsd.c:L332)
         │
         ▼
6. [TẦNG 5: HIỆN THỰC HÓA DỊCH VỤ DSP & ĐÓNG GÓI PHẢN HỒI (Dcm_Dsp.c)]
   a) selectServiceFunction(sid) (Dcm_Dsd.c:L89-L257):
      - Phân nhánh switch-case: Với SID 0x10:
      ──► Gọi: DspUdsDiagnosticSessionControl(pduRxData, txPduId, pduTxData); (Dcm_Dsp.c:L551)

   b) DspUdsDiagnosticSessionControl(...) (Dcm_Dsp.c:L551-L595):
      - Thực hiện chuyển phiên qua `DslSetSesCtrlType(reqSessionType);` (Dcm_Dsp.c:L568).
      - Với `DCM_UDS_ON_CAN`, đóng gói 6 byte phản hồi vào `pduTxData` (mảng `Buffer2` trên RAM): `[SID_placeholder, 0x01, 0x13, 0x88, 0x00, 0x32]` (`P2=5000ms`, `P2*/10ms=50`, `pduTxData->SduLength = 6;` tại Dcm_Dsp.c:L577-L584).
      ──► Gọi: `DsdDspProcessingDone(DCM_E_POSITIVE_RESPONSE);` (Dcm_Dsp.c:L593 -> Dcm_Dsd.c:L364)

   c) DsdDspProcessingDone(responseCode) (Dcm_Dsd.c:L364-L380):
      - Tự động nạp byte Positive Response SID:
        `msgData.pduTxData->SduDataPtr[0] = currentSid | SID_RESPONSE_BIT;` (0x10 | 0x40 = 0x50).
      ──► Gọi: `DslDsdProcessingDone(msgData.rxPduId, DSD_TX_RESPONSE_READY);` (Dcm_Dsl.c:L358)

   d) DslDsdProcessingDone(...) (Dcm_Dsl.c:L358-L385):
      - Chuyển trạng thái đệm phát: `runtime->externalTxBufferStatus = DSD_PENDING_RESPONSE_SIGNALED;`.
      ◄── Trả về (Return): return; (void)

   e) Trả về chuỗi xử lý nghiệp vụ:
      ◄── Trả về (Return): DslDsdProcessingDone -> DsdDspProcessingDone -> DspUdsDiagnosticSessionControl -> selectServiceFunction -> DsdHandleRequest -> DsdMain.
      - Trở về hàm điều phối chung `Dcm_MainFunction()`, tiếp tục gọi `DspMain()` rồi chuyển sang `DslMain()`.

==================================================================================================
  GIAI ĐOẠN 3: PHÁT BẢN TIN HỒI ĐÁP RA CAN BUS (Tx Transmission Call & Return Chain)
==================================================================================================

─── [CONTEXT: SchM_BswService — Call #1 (tiếp Dcm_MainFunction) | DslMain -> CanTp_Transmit] ────

7. [TẦNG 6: PHÁT BẢN TIN HỒI ĐÁP QUA DSL, PDUR, CANTP & CANIF (Response Transmission)]
   a) Trong DslMain() (Dcm_Dsl.c:L527-L630):
      - Nhận diện cờ: `runtime->externalTxBufferStatus` bằng `DSD_PENDING_RESPONSE_SIGNALED` (Dcm_Dsl.c:L593).
      - Chuyển trạng thái: `runtime->externalTxBufferStatus = DCM_TRANSMIT_SIGNALED;`.
      ──► Gọi: `PduR_DcmTransmit(txPduId, &runtime->diagnosticResponseFromDsd);` (Dcm_Dsl.c:L610)

   b) Ánh xạ Zero-Cost Routing trong PduR_Cfg.h:L151:
      ```c
      #define PduR_DcmTransmit CanTp_Transmit
      ```
      ──► Gọi: CanTp_Transmit(CanTpTxSduId, CanTpTxInfoPtr); (CanTp.c:L991)

   c) CanTp_Transmit() (CanTp.c:L991-L1044) — **Tiếp Nhận Yêu Cầu & Dựng Cờ State Machine (Chưa gọi `CanIf_Transmit` ngay):**
      - Kiểm tra kênh phát đang rảnh (`txRuntime->iso15765.state == IDLE`, `L1014`).
      - Ghi nhận tổng độ dài cần phát: `txRuntime->transferTotal = CanTpTxInfoPtr->SduLength;` (`L1020`, chưa chép payload từ `Buffer2` của DCM).
      - Kích thước payload `<= 7` bytes -> nạp byte PCI của Single Frame vào đầu mảng tạm:
        `txRuntime->canFrameBuffer.data[txRuntime->canFrameBuffer.byteCount++] =` / `ISO15765_TPCI_SF | (uint8)(txRuntime->transferTotal);` (CanTp.c:L1032-L1033).
      - Chuyển máy trạng thái sang chờ phát ở chu kỳ Task: **`txRuntime->iso15765.state = TX_WAIT_TRANSMIT;`** (CanTp.c:L1043).
      ◄── Trả về (Return): `CanTp_Transmit` trả về `E_OK` (CanTp.c:L1042) -> `PduR_DcmTransmit` trả về `E_OK` -> thoát về `DslMain()`.

─── [CONTEXT: SchM_BswService — Call #2 (10ms kế tiếp) | CanTp_MainFunction -> CanIf -> Can_Write] ──
   d) CanTp_MainFunction() (CanTp.c:L1310-L1358) — **Kích Hoạt Phát Thực Sự Trong Chu Kỳ BSW Task:**
      - Nguồn kích hoạt: Trong TASK(SchM_BswService) (SchM.c:L491-L555), hệ điều hành gọi `SCHM_MAINFUNCTION_CANTP();` (SchM.c:L524).
      - Quét qua danh sách N-SDU phát, phát hiện `case TX_WAIT_TRANSMIT:` (`CanTp.c: L1336`):
      ──► Gọi: `sendNextTxFrame(txConfigListItem, txRuntimeListItem);` (CanTp.c:L1337)

   e) sendNextTxFrame() (CanTp.c:L612-L667) & canTansmitPaddingHelper() (CanTp.c:L425-L450):
      - Do `txRuntime->pdurBuffer == 0`, CanTp xin con trỏ đệm phát `Buffer2` (chứa `[0x50, 0x01, 0x13, 0x88, 0x00, 0x32]`) từ DCM:
      ──► Gọi: `PduR_CanTpProvideTxBuffer(txConfig->PduR_PduId, &txRuntime->pdurBuffer, 0);` (CanTp.c:L621)
        (Qua PduR_Cfg.h:L113: `#define PduR_CanTpProvideTxBuffer Dcm_ProvideTxBuffer` -> Dcm.c:L175 -> `DslProvideTxBuffer` tại Dcm_Dsl.c:L915).
      - Vòng lặp `for` (`L618-L640`) chép từng byte payload `[0x50, 0x01, 0x13, 0x88, 0x00, 0x32]` từ `Buffer2` sang `txRuntime->canFrameBuffer.data[]` (`L633`).
      ──► Gọi: `canTansmitPaddingHelper(txConfig, txRuntime, &pduInfo);` (CanTp.c:L646)
      - Bên trong `canTansmitPaddingHelper()`: nếu bật padding (`CANTP_ON`, `L436`), chèn thêm byte `0x55` cho đủ 8 bytes (`L442-L444`), bật timer `Nas` (`L447-L448`), rồi mới phát xuống tầng dưới:
      ──► Gọi: `CanIf_Transmit(txConfig->CanIf_PduId, PduInfoPtr);` (CanTp.c:L449 -> CanIf.c:L774)

   f) CanIf_Transmit() (CanIf.c:L774-L822):
      - Tra cứu `txEntry = CanIf_FindTxPduEntry(CanTxPduId);`, lấy `canPdu.id = txEntry->CanIfCanTxPduIdCanId;` (CAN ID `0x739`).
      ──► Gọi: `rVal = Can_Write(txEntry->CanIfCanTxPduHthRef->CanIfHthIdSymRef, &canPdu);` (CanIf.c:L822)

   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU (lm3s6965evb)     │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Gọi: arch/common/mcal/SCan.c: L83          │ • Gọi: arch/stm32f1/mcal/Can.c: L741         │
   │ • Mã hóa PDU sang chuỗi SLCAN ASCII:         │ • Đóng gói `CanTxMsg TxMessage;` (`L763-L776`)│
   │   "t73980650011388003255\r"                  │   rồi gọi `CAN_Transmit(canHw,&TxMessage)`   │
   │ • Đẩy qua `Can_SendSLCAN()` (`L108`) & lưu   │   (`L779`) để StdPeriph ghi `sTxMailBox[x]`. │
   │   vào ring buffer `RB_PUSH(canout, ...)`     │ • Bật ngắt TX: `CAN_ITConfig(..., ENABLE)`   │
   │ ◄── Trả về: return CAN_OK;                   │ ◄── Trả về: return CAN_OK;                   │
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘

   g) Trả về chuỗi phát bản tin:
      ◄── Trả về (Return): `Can_Write` trả `CAN_OK` -> `CanIf_Transmit` trả `E_OK` -> `canTansmitPaddingHelper` trả `E_OK` về `sendNextTxFrame`.
      - Tại CanTp.c:L647-L650: `sendNextTxFrame` chuyển trạng thái sang **`TX_WAIT_TX_CONFIRMATION`** để chờ ngắt xác nhận phát thành công, trả `BUFREQ_OK` về `CanTp_MainFunction`.
      - Chu kỳ Task `SchM_BswService` kết thúc trọn vẹn, khung tin UDS Response `[0x06, 0x50, 0x01, 0x13, 0x88, 0x00, 0x32, 0x55]` đang được phần cứng phát ra mạng CAN!

==================================================================================================
  GIAI ĐOẠN 4: VÒNG LẶP PHẢN HỒI XÁC NHẬN & GIẢI PHÓNG ĐỆM (Tx Confirmation Loop)
==================================================================================================

─── [CONTEXT: CAN1_TX ISR2 (Async) | Can_1_TxIsr -> CanIf -> CanTp -> Dcm giải phóng Buffer] ───

8. [VÒNG LẶP PHẢN HỒI XÁC NHẬN TRUYỀN THÀNH CÔNG & GIẢI PHÓNG ĐỆM (Tx Confirmation Loop)]
   a) Ngắt phần cứng & MCAL Tx Confirmation:
      - Khi khung tin truyền thành công trên bus, CAN Controller nhận ACK bit từ Tester -> giương cờ ngắt `RQCP0`.
      - Khối NVIC kích hoạt ngắt ngoại vi Vector 19 (`CAN1_TX_IRQn`, Exception 35).
      - `knl_isr_handler` gọi `tisr_pc[19]()` (Os_Cfg.c:L1047) -> gọi `Can_1_TxIsr()` (Can.c:L225) -> gọi `Can_TxIsr(CAN_CTRL_1)` (Can.c:L362).
      - `Can_TxIsr()` gọi callback xác nhận trước (`Can.c:L378`) rồi mới xóa cờ ngắt `CAN_IT_RQCP0/1/2` (`Can.c:L383-L385`):
      ──► Gọi: `GET_CALLBACKS()->TxConfirmation(canUnit->swPduHandle);` (Can.c:L378 -> `CanIf_TxConfirmation` tại CanIf.c:L1120)

   b) CanIf_TxConfirmation(...) (CanIf.c:L1120-L1143):
      - Nếu `CANIF_TASK_FIFO_MODE==STD_ON`, đẩy `canTxPduId` vào `canifTxInd` và gọi `OsActivateTask(TaskCanIf);` (CanIf.c:L1128-L1132); ngược lại gọi `scheduleTxConfirmation(canTxPduId);` (CanIf.c:L1140) để chuyển tiếp:
      ──► Gọi: `CanTp_TxConfirmation(CanTpTxPduId);` (CanTp.c:L1240)

   c) CanTp_TxConfirmation(...) (CanTp.c:L1240-L1270) -> handleNextTxFrameSent(...) (CanTp.c:L673-L720):
      - Khi `txRuntime->iso15765.state == TX_WAIT_TX_CONFIRMATION` (CanTp.c:L1260), gọi `handleNextTxFrameSent(txConfigParams, txRuntime);` (CanTp.c:L1261).
      - Kiểm tra toàn bộ frame đã phát xong: `if (txRuntime->transferTotal <= txRuntime->transferCount)` (CanTp.c:L683).
      ──► Gọi: `PduR_CanTpTxConfirmation(txConfig->PduR_PduId, NTFRSLT_OK);` (CanTp.c:L685)

   d) Ánh xạ Zero-Cost Routing trong PduR_Cfg.h:L114:
      ```c
      #define PduR_CanTpTxConfirmation Dcm_TxConfirmation
      ```
      ──► Gọi: Dcm_TxConfirmation(dcmTxPduId, result); (Dcm.c:L189-L195)
      ──► Gọi: `DslTxConfirmation(dcmTxPduId, result);` (Dcm_Dsl.c:L966)

   e) DslTxConfirmation(...) (Dcm_Dsl.c:L966-L1005):
      - Khởi động lại bộ định thời duy trì phiên $S_3$: `startS3SessionTimer(runtime, protocolRow);`.
      - Thu hồi & giải phóng bộ đệm RAM nhận và phát: gọi `releaseExternalRxTxBuffers(protocolRow, runtime);` (Dcm_Dsl.c:L986), chuyển trạng thái `status` về lại `BUFFER_AVAILABLE`.
      - Báo DSD hoàn tất: `DsdDataConfirmation(...)`.
      ◄── Trả về (Return): return; (void)

   f) Chuỗi Unwind giải phóng Call Stack ngắt Tx:
      ◄── Trả về (Return): DslTxConfirmation -> Dcm_TxConfirmation -> PduR_CanTpTxConfirmation -> CanTp_TxConfirmation -> CanIf_TxConfirmation -> Can_TxIsr -> Can_1_TxIsr.
      - Call Stack ngắt NVIC được giải phóng, khép kín trọn vẹn 100% vòng đời của một yêu cầu chẩn đoán UDS!
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Giao Tiếp UDS Qua DCM (`DSL` / `DSD` / `DSP`)

> **🎯 Một câu chốt bản chất:** Để xử lý các gói chẩn đoán UDS dài và kiểm tra quyền truy cập phức tạp mà không làm trễ ngắt CAN thời gian thực, `DCM` **mượn thẳng 2 mảng RAM tĩnh (`Buffer1`/`Buffer2`) cho `CanTp` ghi dữ liệu theo cơ chế Zero-Copy**, đẩy việc thẩm định và thực thi dịch vụ sang `Dcm_MainFunction()`, rồi mới mở khóa buffer khi ngắt TX báo phát xong.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Ràng buộc thời gian thực của ngắt (chủ đạo):** Ngắt CAN Rx không thể tự giải mã Session/Security hay chạy dịch vụ UDS nặng vì sẽ làm trễ các ngắt khác $\Rightarrow$ trong ISR chỉ nhận dữ liệu thô, đẩy toàn bộ kiểm tra quyền và xử lý sang `Dcm_MainFunction()`.<br>• **Tiết kiệm RAM & tách lớp:** Không thể cấp phát động hay tạo bản sao trung gian ở `PduR` $\Rightarrow$ `CanTp` mượn thẳng `Buffer1` của `DCM` (Zero-Copy) và chỉ mở khóa buffer khi ngắt TX báo `DslTxConfirmation()`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Nhận gói trong ngắt (`Can_RxIsr` $\rightarrow$ `Buffer1`):** `CanTp` xin con trỏ `*pduInfoPtr` trỏ thẳng vào `Buffer1[512]` (Zero-Copy), chép payload, bật `dsdDslDataIndication = TRUE` rồi thoát ngắt ngay.<br>• **Chặng 2 — Xử lý & chia khung ở nền (`Dcm_MainFunction` $\rightarrow$ `CanTp_MainFunction`):** Trong `TASK(SchM_BswService)`, `DSD` kiểm tra Session/Security (đọc bảng `const` trên Flash), `DSP` ghi phản hồi vào `Buffer2[512]`, còn `CanTp_MainFunction()` tự cắt khung và chèn padding `0x55` gửi xuống `CanIf`/`Can_Write()`.<br>• **Chặng 3 — Giải phóng buffer (`Can_TxIsr` $\rightarrow$ `DslTxConfirmation`):** Suốt lúc phát, `Buffer1`/`Buffer2` bị khóa `BUFFER_BUSY`; chỉ khi ngắt TX báo về `DslTxConfirmation()`, buffer mới về `BUFFER_AVAILABLE` và bật lại $S_3$ timer. |
| **3. Lợi ích đạt được** | • **Ngắt CAN luôn nhẹ & nhanh:** Mọi tác vụ kiểm tra quyền và đóng gói phản hồi UDS đều chạy ở nền OS Task.<br>• **Không tốn RAM trung gian:** Cơ chế Zero-Copy qua macro `PduR` giúp `CanTp` ghi thẳng vào buffer của `DCM` mà không cần thêm bộ đệm ở `PduR`. |

### NÂNG CAO
Quản trị tài nguyên đệm trong DCM rất khắt khe. Khi Tester gọi `0x19 0x02` (Read DTCs by Status Mask), buffer TX (Transmission Buffer) có thể không đủ chứa hàng trăm DTC. Việc phân trang (Pagination) thông qua cơ chế của ISO 15765-2 (gửi các Consecutive Frames liên tục) phải được xử lý ở tầng DSP kết hợp với DSD. Mỗi khi một block dữ liệu được gửi thành công, `Dcm_TpTxConfirmation` được kích hoạt, cho phép DCM điền block tiếp theo vào buffer, bảo đảm an toàn bộ nhớ RAM hẹp hòi của MCU.

> 📄 **Bản Đồ Liên Kết Cấu Hình ARXML & Mã Nguồn Sinh Ra Cho 3 Phân Hệ DCM (DSL, DSD, DSP & DID):**
> 
> Trong file cấu hình chuẩn sau tiền xử lý [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L444-L717`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L444-L717), toàn bộ các container XML được phân định nhiệm vụ rõ rệt để Generator sinh ra mã nguồn BSW cấu hình tương ứng trong [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c):
> 
> ```
> ┌───────────────────────────┬───────────────────────────────────────────┬───────────────────────────────────────────┐
> │ Phân Hệ Kiến Trúc DCM     │ Thẻ Container Trong autosar_tree.arxml    │ Cấu Trúc Mã Nguồn Sinh Ra Trong Dcm_Lcfg.c│
> ├───────────────────────────┼───────────────────────────────────────────┼───────────────────────────────────────────┤
> │ 1. DSL (Session Layer)    │ <BufferList>, <SessionList>, <ProtocolList│ Mảng static Buffer1/2[512], DcmDslBuffer, │
> │                           │ (Quản lý đệm RAM, P2/P2* timer, PDU PduR) │ DspSessionList, DslProtocolRowList        │
> ├───────────────────────────┼───────────────────────────────────────────┼───────────────────────────────────────────┤
> │ 2. DSD (Service Dispatch) │ <ServiceTableList> -> <ServiceList>       │ Bảng DsdServiceTable[], ma trận kiểm tra  │
> │                           │ (Phân quyền SID theo Session & Security)  │ SecurityList/SessionList cho từng SID     │
> ├───────────────────────────┼───────────────────────────────────────────┼───────────────────────────────────────────┤
> │ 3. DSP (Service Process)  │ <SecurityList> (Cấu hình Seed/Key size &  │ Mảng DspSecurityList[] liên kết con trỏ   │
> │                           │ callback Diag_GetSeed / Diag_CompareKey)  │ hàm Diag_GetSeedEXTDS / Diag_CompareKey   │
> ├───────────────────────────┼───────────────────────────────────────────┼───────────────────────────────────────────┤
> │ 4. DID (Data Identifier)  │ <DIDList Max="TBD"/> (Để trống trong repo)│ Mảng DspDidList[] để trống (.Arc_EOL=TRUE)│
> │                           │ -> Tra cứu qua hàm động lookupDid()       │ (Dự án thương mại sẽ bổ sung thẻ <DID>)   │
> └───────────────────────────┴───────────────────────────────────────────┴───────────────────────────────────────────┘
> ```
> 
> 💡 **Giải Mã Thuật Ngữ Viết Tắt Cốt Lõi Trong Cấu Hình ARXML:**
> * **`DS` (Default Session / Level 0):** Phiên chẩn đoán mặc định (mã UDS sub-function `0x01` theo ISO 14229-1) và cấp độ bảo mật mặc định Level 0 (không khóa). Đây là trạng thái hoạt động tiêu chuẩn khi xe vừa bật khóa điện, chỉ cho phép đọc thông số và đọc mã lỗi cơ bản.
> * **`PRGS` (Programming Session / Level 6):** Phiên lập trình / nạp Flash (mã UDS sub-function `0x02`) và cấp độ bảo mật nạp Bootloader. Được kích hoạt khi cần cập nhật phần mềm (FOTA/Bootloader) để thực thi xóa sector Flash và nạp file nhị phân mới.
> * **`EXTDS` (Extended Diagnostic Session / Level 1):** Phiên chẩn đoán mở rộng (mã UDS sub-function `0x03`) và cấp độ bảo mật Level 1. Đây là điều kiện tiên quyết để thực hiện mở khóa bảo mật SecurityAccess `0x27`, điều khiển cơ cấu chấp hành (IO Control `0x2F`), ghi thông số nhạy cảm (`0x2E`) và kiểm tra Routine (`0x31`).
> * **`P2P` (Peer-to-Peer / Physical Addressing):** Kênh truyền địa chỉ vật lý 1-1. Tester gửi bản tin chẩn đoán đích danh tới duy nhất 1 hộp ECU (ví dụ CAN ID `0x731`) và ECU phản hồi bằng CAN ID riêng (`0x739`).
> * **`P2A` (Peer-to-All / Functional Addressing):** Kênh truyền địa chỉ chức năng 1-nhiều (Broadcast). Tester phát một lệnh chung tới toàn bộ các ECU trên xe cùng lúc (ví dụ CAN ID chuẩn OBD-II `0x7DF`), mọi ECU đều lắng nghe và xử lý đồng thời.
> * **`J1939` (SAE J1939 Standard):** Tiêu chuẩn mạng giao tiếp chẩn đoán chuyên dụng cho xe thương mại hạng nặng, xe tải, xe buýt và máy công trình (sử dụng CAN 29-bit Extended Identifier và gói tin PGN - Parameter Group Number thay vì CAN 11-bit ID trên xe con).
> 
> ---
> 
> 🔍 **Tra Cứu Vị Trí Mã Nguồn & Lý Do Thiết Kế 3 Cấu Trúc Then Chốt Trong `Dcm_Lcfg.c`:**
> 1. [`DcmDslBufferList[DCM_DSL_BUFFER_LIST_LENGTH]`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L367-L422):
>    - *Vị trí trong mã nguồn:* [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L367-L422`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L367-L422).
>    - *Nhiệm vụ & Lý do thiết kế:* Quản trị tập trung toàn bộ mảng đệm RAM vật lý tĩnh (`Buffer1` đến `Buffer8`, mỗi buffer 512 bytes) kèm cờ trạng thái `.externalBufferRuntimeData` (`rxBufferParams_BufferX`). Khi CanTp gọi `PduR_CanTpProvideRxBuffer()`, DSL tra cứu danh sách này để cấp phát bộ đệm nhận/phát theo cơ chế Zero-Copy và khóa trạng thái `BUFFER_BUSY`, bảo vệ chống tràn bộ nhớ và chống ghi đè dữ liệu RAM của MCU.
> 2. [`DspSessionList[]`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L105-L127):
>    - *Vị trí trong mã nguồn:* [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L105-L127`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L105-L127).
>    - *Nhiệm vụ & Lý do thiết kế:* Bảng cấu hình giới hạn thời gian phản hồi chẩn đoán ISO 14229 cho từng Session (`DS`: 1, `PRGS`: 2, `EXTDS`: 3), gồm thời gian timeout chuẩn `.DspSessionP2ServerMax` (`5000` ms) và timeout mở rộng `.DspSessionP2StarServerMax` (`500` ms). Cung cấp tham số cho máy trạng thái DSL quản lý bộ định thời $P_2$ / $P_2^*$, tự động nạp lại timer khi Tester chuyển phiên (SID `0x10`), đồng thời làm căn cứ để DSD thẩm tra quyền thực thi dịch vụ.
> 3. [`DcmDslProtocolRxList[]`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L447-L475):
>    - *Vị trí trong mã nguồn:* [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L447-L475`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L447-L475).
>    - *Nhiệm vụ & Lý do thiết kế:* Bảng định tuyến đầu vào (Rx PDU table) của tầng DSL. Ánh xạ trực tiếp mã PduId nhận từ PduR (`PDUR_ID_RxDiagP2P`, `PDUR_ID_RxDiagP2A`, `PDUR_ID_J1939TP_RX`) với kiểu địa chỉ (`PHYSICAL` 1-1 hay `FUNCTIONAL` Broadcast) và đối tượng kết nối `DslMainConnectionList`. Giúp DSL phân biệt chính xác gói tin UDS đến từ kênh vật lý riêng (`P2P`), kênh quảng bá toàn xe (`P2A`), hay từ mạng xe tải (`J1939`) để gán đúng vùng đệm RAM và bảng dịch vụ `ServiceTable` tương ứng.
> 
> ---
> 
> #### 1. Phân Hệ DSL (Diagnostic Session Layer): Cấp Phát Đệm RAM, Bộ Định Thời P2 & Kênh Truyền
> * Thẻ `<BufferList>` và `<SessionList>` trong ARXML quyết định kích thước bộ nhớ RAM tĩnh và thời gian timeout của máy chủ chẩn đoán.
> * Thẻ `<ProtocolList>` liên kết giao thức `UDS_ON_CAN` với PDU nhận/phát từ PduR (`RxDiagP2P` và `TxDiagP2P`).
> 
> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L449-L531`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L449-L531)
> ```xml
>     <BufferList Max="TBD">
>       <SHORT-NAME>BufferList</SHORT-NAME>
>       <Buffer Comment="*" Name="Buffer1" Size="512">
>         <SHORT-NAME>Buffer1</SHORT-NAME>
>       </Buffer>
>       <Buffer Comment="*" Name="Buffer2" Size="512">
>         <SHORT-NAME>Buffer2</SHORT-NAME>
>       </Buffer>
>     </BufferList>
>     <SessionList Max="TBD">
>       <SHORT-NAME>SessionList</SHORT-NAME>
>       <Session Comment="*" Identifier="1" Name="DS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
>         <SHORT-NAME>DS</SHORT-NAME>
>       </Session>
>       <Session Comment="*" Identifier="2" Name="PRGS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
>         <SHORT-NAME>PRGS</SHORT-NAME>
>       </Session>
>       <Session Comment="*" Identifier="3" Name="EXTDS" P2ServerMaxTimeMs="5000" P2StartServerMaxTimeMs="500">
>         <SHORT-NAME>EXTDS</SHORT-NAME>
>       </Session>
>     </SessionList>
>     <ProtocolList Max="TBD">
>       <SHORT-NAME>ProtocolList</SHORT-NAME>
>       <Protocol Comment="*" Name="P2P" ProtocolID="UDS_ON_CAN" RxBufferRef="Buffer1" ServiceTableRef="ServiceTableP2P" TimingLimitRef="Timing1" TransmissionType="TYPE_1" TxBufferRef="Buffer2">
>         <SHORT-NAME>P2P</SHORT-NAME>
>         <ConnectionList Max="TBD">
>           <SHORT-NAME>ConnectionList</SHORT-NAME>
>           <Connection Comment="*" Name="Connection1">
>             <SHORT-NAME>Connection1</SHORT-NAME>
>             <RxChannelList Max="TBD">
>               <SHORT-NAME>RxChannelList</SHORT-NAME>
>               <RxChannel AddressingType="PHYSICAL" Comment="*" Name="RxChannel1" PduRef="RxDiagP2P">
>                 <SHORT-NAME>RxChannel1</SHORT-NAME>
>               </RxChannel>
>             </RxChannelList>
>             <TxChannel Comment="*" Name="TxChannel2" PduRef="TxDiagP2P">
>               <SHORT-NAME>TxChannel2</SHORT-NAME>
>             </TxChannel>
>           </Connection>
>         </ConnectionList>
>       </Protocol>
>     </ProtocolList>
> ```
> 
> ⚡ **Mã nguồn C được sinh ra tương ứng:** [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L105-L127 & L337-L483`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L337-L483)
> ```c
> /* Cấp phát tĩnh mảng RAM vật lý cho Buffer1 (Rx) và Buffer2 (Tx) */
> static uint8 Buffer1[512];
> static uint8 Buffer2[512];
> 
> static const Dcm_DslBufferType DcmDslBufferList[DCM_DSL_BUFFER_LIST_LENGTH] = {
> 	{
> 		.DslBufferSize = 512,
> 		.pduInfo = { .SduDataPtr = Buffer1, .SduLength = 512 },
> 		.externalBufferRuntimeData = &rxBufferParams_Buffer1
> 	},
> 	{
> 		.DslBufferSize = 512,
> 		.pduInfo = { .SduDataPtr = Buffer2, .SduLength = 512 },
> 		.externalBufferRuntimeData = &rxBufferParams_Buffer2
> 	}
> };
> 
> /* Bảng tham số định thời P2/P2* theo từng Session cho máy trạng thái DSL */
> static const Dcm_DspSessionRowType DspSessionList[] = {
> 	{ .DspSessionLevel = 1, .DspSessionP2ServerMax = 5000, .DspSessionP2StarServerMax = 500, .Arc_EOL = FALSE }, // DS
> 	{ .DspSessionLevel = 2, .DspSessionP2ServerMax = 5000, .DspSessionP2StarServerMax = 500, .Arc_EOL = FALSE }, // PRGS
> 	{ .DspSessionLevel = 3, .DspSessionP2ServerMax = 5000, .DspSessionP2StarServerMax = 500, .Arc_EOL = FALSE }, // EXTDS
> 	{ 0,0,0, .Arc_EOL = TRUE }
> };
> 
> /* Ánh xạ PDU ID nhận/phát từ PduR sang DSL Protocol */
> static const Dcm_DslProtocolRxType DcmDslProtocolRxList[] = {
> 	{ .DslProtocolAddrType = DCM_PROTOCOL_PHYSICAL_ADDR_TYPE, .DcmDslProtocolRxPduId = PDUR_ID_RxDiagP2P, .Arc_EOL = FALSE }
> };
> static const Dcm_DslProtocolTxType DcmDslProtocolTxList[] = {
> 	{ .DcmDslProtocolTxPduId = PDUR_ID_TxDiagP2P, .DcmDslProtocolDcmTxPduId = DCM_ID_TxDiagP2P, .Arc_EOL = FALSE }
> };
> ```
> 
> ---
> 
> #### 2. Phân Hệ DSD (Diagnostic Service Dispatcher): Bảng Dịch Vụ & Ma Trận Phân Quyền
> * Thẻ `<ServiceTableList>` định nghĩa bảng dịch vụ `ServiceTableP2P`.
> * Mỗi thẻ `<Service>` thiết lập chính xác quyền thực thi của từng SID: Dịch vụ đó chỉ được phép chạy khi ECU đang ở trong danh sách `<SessionList>` và `<SecurityList>` được chỉ định. Nếu Tester gọi sai Session $\rightarrow$ DSD lập tức trả về NRC `0x7E` / `0x12`; nếu chưa mở khóa Security $\rightarrow$ DSD trả về NRC `0x33` (`securityAccessDenied`).
> 
> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L575-L685`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L575-L685)
> ```xml
>     <ServiceTableList Max="TBD">
>       <SHORT-NAME>ServiceTableList</SHORT-NAME>
>       <ServiceTable Comment="*" Name="ServiceTableP2P">
>         <SHORT-NAME>ServiceTableP2P</SHORT-NAME>
>         <ServiceList Max="TBD">
>           <SHORT-NAME>ServiceList</SHORT-NAME>
>           <Service Comment="*" Name="DIAGNOSTIC_SESSION_CONTROL" SubFunctionSupported="True">
>             <SHORT-NAME>DIAGNOSTIC_SESSION_CONTROL</SHORT-NAME>
>             <SecurityList Max="TBD">
>               <SHORT-NAME>SecurityList</SHORT-NAME>
>               <Security Comment="*" Name="DS">
>                 <SHORT-NAME>DS</SHORT-NAME>
>               </Security>
>               <Security Comment="*" Name="PRGS">
>                 <SHORT-NAME>PRGS</SHORT-NAME>
>               </Security>
>               <Security Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Security>
>             </SecurityList>
>             <SessionList Max="TBD">
>               <SHORT-NAME>SessionList</SHORT-NAME>
>               <Session Comment="*" Name="DS">
>                 <SHORT-NAME>DS</SHORT-NAME>
>               </Session>
>               <Session Comment="*" Name="PRGS">
>                 <SHORT-NAME>PRGS</SHORT-NAME>
>               </Session>
>               <Session Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Session>
>             </SessionList>
>           </Service>
>           <Service Comment="*" Name="SECURITY_ACCESS" SubFunctionSupported="True">
>             <SHORT-NAME>SECURITY_ACCESS</SHORT-NAME>
>             <SecurityList Max="TBD">
>               <SHORT-NAME>SecurityList</SHORT-NAME>
>               <Security Comment="*" Name="DS">
>                 <SHORT-NAME>DS</SHORT-NAME>
>               </Security>
>               <Security Comment="*" Name="PRGS">
>                 <SHORT-NAME>PRGS</SHORT-NAME>
>               </Security>
>               <Security Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Security>
>             </SecurityList>
>             <SessionList Max="TBD">
>               <SHORT-NAME>SessionList</SHORT-NAME>
>               <Session Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Session>
>             </SessionList>
>           </Service>
>           <Service Comment="*" Name="READ_DATA_BY_IDENTIFIER" SubFunctionSupported="False">
>             <SHORT-NAME>READ_DATA_BY_IDENTIFIER</SHORT-NAME>
>             <SecurityList Max="TBD">
>               <SHORT-NAME>SecurityList</SHORT-NAME>
>               <Security Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Security>
>               <Security Comment="*" Name="PRGS">
>                 <SHORT-NAME>PRGS</SHORT-NAME>
>               </Security>
>             </SecurityList>
>             <SessionList Max="TBD">
>               <SHORT-NAME>SessionList</SHORT-NAME>
>               <Session Comment="*" Name="EXTDS">
>                 <SHORT-NAME>EXTDS</SHORT-NAME>
>               </Session>
>               <Session Comment="*" Name="PRGS">
>                 <SHORT-NAME>PRGS</SHORT-NAME>
>               </Session>
>             </SessionList>
>           </Service>
> ```
> 
> ⚡ **Mã nguồn C được sinh ra tương ứng:** [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L229-L270`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L229-L270)
> ```c
> /* Ma trận thẩm tra quyền hạn Session & Security của DSD khi tiếp nhận SID */
> static const Dcm_DsdServiceType ServiceTableP2P_serviceList[] = {
> 	{ 
> 		.DsdSidTabServiceId = SID_DIAGNOSTIC_SESSION_CONTROL, // 0x10
> 		.DsdSidTabSubfuncAvail = TRUE,
> 		.DsdSidTabSecurityLevelRef = SecurityList_DS_EXTDS_PRGS,
> 		.DsdSidTabSessionLevelRef = SessionList_DS_EXTDS_PRGS,
> 		.Arc_EOL = FALSE
> 	},
> 	{ 
> 		.DsdSidTabServiceId = SID_SECURITY_ACCESS,            // 0x27
> 		.DsdSidTabSubfuncAvail = TRUE,
> 		.DsdSidTabSecurityLevelRef = SecurityList_DS_EXTDS_PRGS,
> 		.DsdSidTabSessionLevelRef = SessionList_EXTDS,        // Chỉ cho phép chạy trong Extended Session
> 		.Arc_EOL = FALSE
> 	},
> 	{ 
> 		.DsdSidTabServiceId = SID_READ_DATA_BY_IDENTIFIER,    // 0x22
> 		.DsdSidTabSubfuncAvail = FALSE,
> 		.DsdSidTabSecurityLevelRef = SecurityList_EXTDS_PRGS, // Phải mở khóa bảo mật EXTDS hoặc PRGS
> 		.DsdSidTabSessionLevelRef = SessionList_EXTDS_PRGS,
> 		.Arc_EOL = FALSE
> 	},
> 	...
> };
> ```
> 
> ---
> 
> #### 3. Phân Hệ DSP (Diagnostic Service Processing) & Quản Lý Bảo Mật (SecurityAccess 0x27)
> * Thẻ `<SecurityList>` trong ARXML định nghĩa các mức bảo mật, kích thước Seed/Key (4 bytes) và khai báo tên các hàm Callback để DSP gọi ra phần mềm ứng dụng khi xử lý dịch vụ 0x27: `Diag_GetSeedEXTDS` và `Diag_CompareKeyEXTDS`.
> 
> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L482-L493`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L482-L493)
> ```xml
>     <SecurityList Max="TBD">
>       <SHORT-NAME>SecurityList</SHORT-NAME>
>       <Security Comment="*" CompareKeyCallback="NULL" GetSeedCallback="NULL" Identifier="6" KeySize="4" Name="PRGS" SeedSize="4">
>         <SHORT-NAME>PRGS</SHORT-NAME>
>       </Security>
>       <Security Comment="*" CompareKeyCallback="Diag_CompareKeyEXTDS" GetSeedCallback="Diag_GetSeedEXTDS" Identifier="1" KeySize="4" Name="EXTDS" SeedSize="4">
>         <SHORT-NAME>EXTDS</SHORT-NAME>
>       </Security>
>       <Security Comment="Level 0, is the default for each session when enterred" CompareKeyCallback="NULL" GetSeedCallback="NULL" Identifier="0" KeySize="4" Name="DS" SeedSize="4">
>         <SHORT-NAME>DS</SHORT-NAME>
>       </Security>
>     </SecurityList>
> ```
> 
> ⚡ **Mã nguồn C được sinh ra tương ứng:** [`as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c: L56-L98`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L56-L98)
> ```c
> /* Khai báo các hàm Callback Seed/Key mà SWC / Bootloader phải hiện thực hóa */
> extern Std_ReturnType Diag_GetSeedEXTDS (uint8 *securityAccessDataRecord, uint8 *seed, Dcm_NegativeResponseCodeType *errorCode);
> extern Std_ReturnType Diag_CompareKeyEXTDS (uint8 *key);
> 
> static const Dcm_DspSecurityRowType DspSecurityList[] = {
> 	{ // EXTDS
> 		.DspSecurityLevel = 1,
> 		.DspSecuritySeedSize = 4,
> 		.DspSecurityKeySize = 4,
> 		.GetSeed = Diag_GetSeedEXTDS,       // DSP gọi hàm này khi nhận 0x27 0x01
> 		.CompareKey = Diag_CompareKeyEXTDS, // DSP gọi hàm này khi nhận 0x27 0x02
> 		.Arc_EOL = FALSE
> 	},
> 	{ // DS
> 		.DspSecurityLevel = 0,
> 		.GetSeed = NULL,
> 		.CompareKey = NULL,
> 		.Arc_EOL = FALSE
> 	},
> 	...
> };
> ```
> 
> ---
> 
> #### 4. Thực Tế Cấu Hình DID (Data Identifier: 0x22 / 0x2E) Trong Codebase
> * **Hiện trạng trong file ARXML:** Trong tệp [`autosar_tree.arxml: L494-L502`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L494-L502), các container dành cho DID đang để trống:
> ```xml
>     <DIDControlRecordList Max="TBD">
>       <SHORT-NAME>DIDControlRecordList</SHORT-NAME>
>     </DIDControlRecordList>
>     <DIDInfoList Max="TBD">
>       <SHORT-NAME>DIDInfoList</SHORT-NAME>
>     </DIDInfoList>
>     <DIDList Max="TBD">
>       <SHORT-NAME>DIDList</SHORT-NAME>
>     </DIDList>
> ```
> * **Mã nguồn C tương ứng trong [`Dcm_Lcfg.c: L181-L185`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_Lcfg.c#L181-L185):**
> ```c
> extern const Dcm_DspDidType DspDidList[];
> const Dcm_DspDidType DspDidList[] = { 
> 	{ 		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,/*.Arc_EOL =*/  TRUE
> 	}
> };
> ```
> * 💡 **Bản chất kỹ nghệ thực tế:**
>   - Do container `<DIDList>` trong ARXML để trống, phần tử đầu tiên của mảng `DspDidList[]` đã được gán cờ kết thúc `Arc_EOL` bằng `TRUE`.
>   - Khi Tester gửi yêu cầu đọc DID 0x22, hàm tra cứu [`lookupDid()`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c#L1289-L1304) trong `Dcm_Dsp.c` quét qua mảng `DspDidList`, ngay lập tức gặp cờ `Arc_EOL` nên trả về `FALSE` (báo lỗi NRC `0x31` - `requestOutOfRange` vì DID chưa được cấu hình tĩnh).
>   - Trong một dự án thương mại hoàn chỉnh, khi kỹ sư cấu hình các DID như `0xF190` (VIN) hay `0x0100` (Battery Voltage) trong ARXML, thẻ con `<DID>` sẽ chứa kích thước byte và hàm đọc/ghi `DspDidReadDataLengthFnc`. Khi đó Generator sẽ điền các thông số này vào mảng `DspDidList[]` để tầng DSP tự động định tuyến đọc trực tiếp từ bộ nhớ hoặc từ SWC!

---

## 4. Ngăn Xếp Bộ Nhớ Phi Bốc Hơi (Memory Stack: NvM, MemIf, Fee, Fls)

> 🔧 **Source code đối chiếu tại repo:**  
> - [`as/com/as.infrastructure/memory/NvM/NvM.c`](../../as/com/as.infrastructure/memory/NvM/NvM.c)  
> - [`as/com/as.infrastructure/memory/MemIf/MemIf.c`](../../as/com/as.infrastructure/memory/MemIf/MemIf.c)  
> - [`as/com/as.infrastructure/memory/Fee/Fee.c`](../../as/com/as.infrastructure/memory/Fee/Fee.c)  
> - [`as/com/as.infrastructure/memory/Ea/Ea.c`](../../as/com/as.infrastructure/memory/Ea/Ea.c)  
> - [`as/com/as.infrastructure/include/Fls.h`](../../as/com/as.infrastructure/include/Fls.h)  
> - [`as/com/as.infrastructure/arch/posix/mcal/Eep.c`](../../as/com/as.infrastructure/arch/posix/mcal/Eep.c)


### 4.1 Kiến Trúc 4 Tầng Của Memory Stack

```text
┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐
│              VỊ TRÍ CỦA MEMORY STACK TRONG KIẾN TRÚC PHÂN TẦNG CHUẨN MỰC AUTOSAR CLASSIC PLATFORM                       │
├─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                                         │
│ ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════ │
│  1. APPLICATION LAYER (ASW)                                                                                             │
│     ┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────┐     │
│     │ Application SWCs (Seat Control, Airbag SWC, Dashboard, Engine Management, ...)                              │     │
│     └──────────────────────────────────────────────────────┬──────────────────────────────────────────────────────┘     │
│                                                            │ Rte_Call_<Port>_WriteBlock / ReadBlock                     │
│ ═══════════════════════════════════════════════════════════╪═══════════════════════════════════════════════════════════ │
│  2. RUNTIME ENVIRONMENT (RTE LAYER)                        │                                                            │
│     ┌──────────────────────────────────────────────────────┴──────────────────────────────────────────────────────┐     │
│     │ RTE (Vận chuyển lời gọi API Client/Server từ SWC sang BSW Service Port)                                     │     │
│     └──────────────────────────────────────────────────────┬──────────────────────────────────────────────────────┘     │
│                                                            │ NvM_WriteBlock / NvM_ReadBlock                             │
│ ═══════════════════════════════════════════════════════════╪═══════════════════════════════════════════════════════════ │
│  3. BASIC SOFTWARE (BSW)                                   │                                                            │
│                                                            │                                                            │
│  [SERVICES LAYER]                                          │ (Gọi trực tiếp C-API nội bộ BSW)                           │
│     ┌────────────────────────────────────────────────┐     │ ┌────────────────────────────────────────────────────┐     │
│     │ DEM (Diagnostic Event Manager)                 ├─────┴─► 1. Module NvM (Non-Volatile Memory Manager)        │     │
│     │ • Chụp Freeze Frame, gom Odometer qua BSW      │       │    • Quản lý NVRAM Blocks (Native/Redundant/Dataset)│     │
│     └────────────────────────────────────────────────┘       │    • Quản lý Async Queue, RAM Mirror, CRC16/CRC32   │     │
│                                                              └─────────────────────────┬──────────────────────────┘     │
│                                                                                        │ MemIf_Read / Write / Erase     │
│  [ECU ABSTRACTION LAYER]                                                               ▼                                │
│     ┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────┐     │
│     │ 2. Module MemIf (Memory Abstraction Interface)                                                              │     │
│     │    • Trừu tượng hóa hoàn toàn phần cứng lưu trữ đối với tầng trên NvM (Hardware-Independent Router)          │     │
│     │    • Dùng DeviceIndex định tuyến cuộc gọi sang nhánh Flash (Fee) hoặc EEPROM (Ea)                           │     │
│     └──────────────────────────────────────┬──────────────────────────────────────────┬───────────────────────────┘     │
│                                            │ Fee_Read / Fee_Write                     │ Ea_Read / Ea_Write              │
│                                            ▼                                          ▼                                 │
│     ┌────────────────────────────────────────────────────────┐     ┌──────────────────────────────────────────────┐     │
│     │ 3. Module Fee (Flash EEPROM Emulation)                 │     │ Module Ea (EEPROM Abstraction)               │     │
│     │    • Giả lập đọc/ghi theo byte trên chip Flash         │     │ • Giao tiếp với chip EEPROM vật lý           │     │
│     │    • Quản lý Virtual Sectors, Wear Leveling, Swapping  │     │ • Ghi/xóa trực tiếp từng Byte dữ liệu        │     │
│     └──────────────────────────────────────┬─────────────────┘     └──────────────────┬───────────────────────────┘     │
│                                            │ Fls_Read / Write / Erase                 │ Eep_Read / Eep_Write            │
│  [MICROCONTROLLER ABSTRACTION LAYER (MCAL)]▼                                          ▼                                 │
│     ┌────────────────────────────────────────────────────────┐     ┌──────────────────────────────────────────────┐     │
│     │ 4. Module MCAL Fls (Flash Driver)                      │     │ Module MCAL Eep (EEPROM Driver)              │     │
│     │    • Điều khiển thanh ghi MCU, xóa Sector, nạp Page    │     │ • Điều khiển bus vật lý SPI / I2C / On-chip  │     │
│     └──────────────────────────────────────┬─────────────────┘     └──────────────────┬───────────────────────────┘     │
│                                            │                                          │                                 │
│ ═══════════════════════════════════════════╪══════════════════════════════════════════╪════════════════════════════════ │
│  4. PHYSICAL HARDWARE LAYER (SILICON)      ▼                                          ▼                                 │
│     ┌────────────────────────────────────────────────────────┐     ┌──────────────────────────────────────────────┐     │
│     │ CHIP BỘ NHỚ FLASH VẬT LÝ (On-Chip / External NOR Flash)│     │ CHIP BỘ NHỚ EEPROM VẬT LÝ (External SPI/I2C) │     │
│     └────────────────────────────────────────────────────────┘     └──────────────────────────────────────────────┘     │
└─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

### 4.2 3 Loại Khối Bộ Nhớ NVRAM Block Types (Native, Redundant, Dataset)

| Loại Khối NVRAM | Cấu Trúc Vật Lý Lưu Trữ | Độ An Toàn & Khả Năng Khôi Phục | Ứng Dụng Thực Tế |
|---|---|---|---|
| **Native Block** | 1 bản sao duy nhất trong Flash + 1 mã kiểm tra CRC. | Trung bình: Nếu CRC lỗi $\rightarrow$ Dữ liệu bị hỏng vĩnh viễn, phải nạp lại ROM Default. | Lưu thông số cấu hình thông thường (Cài đặt âm lượng, Độ sáng màn hình, Vị trí ghế lái). |
| **Redundant Block** | **2 bản sao lưu độc lập (Copy 1 & Copy 2)** + 2 mã CRC riêng biệt. | **Cực cao**: Nếu Copy 1 bị hỏng hoặc mất nguồn giữa lúc đang ghi, NvM tự động khôi phục dữ liệu từ Copy 2. | **Dữ liệu an toàn sống còn**: Odometer (Số km xe đã chạy), Mã lỗi chẩn đoán DTC, Dữ liệu túi khí, Khóa bảo mật. |
| **Dataset Block** | Mảng gồm **N phần tử dữ liệu con** được đánh chỉ số từ `0` đến `N-1`. | Linh hoạt: Cho phép ứng dụng chọn lựa phần tử cần đọc/ghi qua hàm `NvM_SetDataIndex()`. | Bảng dữ liệu hiệu chỉnh động cơ theo nhiều chế độ lái (Eco, Sport, Comfort). |

> 📄 **Trích dẫn nguyên văn cấu hình ARXML (Ctrl+F để tra cứu):** [`as/build/nt/stm32f107vc/ascore/config/autosar.arxml: L379-L409`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml#L379-L409)
```xml
<Fee>
<General Comment="*" DevelopmentErrorDetection="ON" NvmJobEndNotification="NULL" NvmJobErrorNotification="NULL" PollingMode="ON" VersionInfoApi="OFF" VirtualPageSize="8" />
<BlockList Max="TBD">
<Block ArraySize="2" BlockSize="16" Comment="*" ImmediateData="False" IsArray="False" Name="Time" NumberOfWriteCycles="0xFFFFFFFF" />
<Block ArraySize="2" BlockSize="264" Comment="*" ImmediateData="False" IsArray="False" Name="Config" NumberOfWriteCycles="0xFFFFFFFF" />
<Block ArraySize="2" BlockSize="36" Comment="*" ImmediateData="False" IsArray="False" Name="Finger_Print" NumberOfWriteCycles="0xFFFFFFFF" />
<Block ArraySize="2" BlockSize="68" Comment="*" ImmediateData="False" IsArray="False" Name="DemHealing" NumberOfWriteCycles="0xFFFFFFFF" />
<Block ArraySize="2" BlockSize="104" Comment="*" ImmediateData="False" IsArray="False" Name="DemEvent" NumberOfWriteCycles="0xFFFFFFFF" />
<Block ArraySize="5" BlockSize="28" Comment="ArraySize must be the size value of DemFreezeFrame" ImmediateData="False" IsArray="True" Name="Dem_DemFreezeFrame" NumberOfWriteCycles="0xFFFFFFFF" />
</BlockList>
</Fee>
```
```xml
<NvM>
<General Comment="*" ConfigClass="CLASS_2" DevelopmentErrorDetection="ON" ImmediateJobQueueSize="8" MultiBlockCallback="NULL" PollingMode="OFF" RamBlockStatusApi="OFF" StandardJobQueueSize="8" VersionInfoApi="OFF" />
<BlockList Max="TBD">
<Block ArraySize="2" BlockCRCType="Crc16" BlockManagementType="NATIVE" BlockNumRef0="Time" BlockNumRef1="TBD" BlockUseCrc="True" Comment="*" InitBlockCallback="NULL" IsArray="False" Name="Time" NvramDeviceId="Fee" SelectBlockForReadall="True">
<DataList Max="TBD">
<Data ArraySize="2" Comment="*" DefaultValue="2015" IsArray="False" Name="Year" Type="uint16" />
<Data ArraySize="2" Comment="*" DefaultValue="12" IsArray="False" Name="Month" Type="uint8" />
<Data ArraySize="2" Comment="*" DefaultValue="3" IsArray="False" Name="Day" Type="uint8" />
<Data ArraySize="2" Comment="*" DefaultValue="21" IsArray="False" Name="Hour" Type="uint8" />
<Data ArraySize="2" Comment="*" DefaultValue="49" IsArray="False" Name="Minute" Type="uint8" />
<Data ArraySize="2" Comment="*" DefaultValue="7" IsArray="False" Name="Second" Type="uint8" />
</DataList>
</Block>
```

> ⚡ **Mã nguồn C được sinh ra (Generated C Code):** [`Fee_Cfg.c: L18-L29`](../../as/build/nt/stm32f107vc/ascore/config/Fee_Cfg.c#L18-L29) & [`NvM_Cfg.c: L122-L138`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.c#L122-L138)
```c
static const Fee_BlockConfigType BlockConfigList[] = {
	{    /* Time */
		.DeviceIndex = FEE_INDEX,
		.BlockNumber = FEE_BLOCK_NUM_Time,
		#ifdef USE_NVM
		.BlockSize  =  NVM_FEE_BLOCK_SIZE_Time,
		#else
		.BlockSize  =  16,
		#endif
		.ImmediateData = FALSE,
		.NumberOfWriteCycles = 0xFFFFFFFF
	},
```
```c
const NvM_BlockDescriptorType BlockDescriptorList[] = {

    {
        .BlockManagementType = NVM_BLOCK_NATIVE,
        .SelectBlockForReadall = True,
        .SingleBlockCallback = NULL,
        .NvBlockLength        = sizeof(NvM_Block_Time_DataGroupType),
        .BlockUseCrc  = TRUE,
        .BlockCRCType =NVM_CRC16,
        .RamBlockDataAddress = (uint8*)&NvM_Block_Time_DataGroup_RAM,
        .CalcRamBlockCrc = FALSE, // TODO
        .NvBlockNum = FEE_BLOCK_NUM_Time,
        .NvramDeviceId = FEE_INDEX,
        .NvBlockBaseNumber = FEE_BLOCK_NUM_Time,
        .InitBlockCallback = NULL,
        .RomBlockDataAdress = (uint8*)&NvM_Block_Time_DataGroup_ROM,
    },
```

### NÂNG CAO
### 4.3 Chu Trình Đọc/Ghi Bất Đồng Bộ (`NvM_ReadAll`, `NvM_WriteAll`, `NvM_WriteBlock`)

Quá trình ghi Flash mất rất nhiều thời gian (vài mili-giây đến vài giây tùy kích thước block). Do đó, NvM hoạt động theo cơ chế **Bất Đồng Bộ (Asynchronous Non-Blocking)**:

1. **Giai đoạn Khởi động xe (`NvM_ReadAll`):**
   * Hàm `EcuM` gọi `NvM_ReadAll()` lúc hệ thống boot.
   * NvM tự động nạp toàn bộ các block dữ liệu từ Flash vào các vùng nhớ RAM tương ứng (*RAM Mirror Buffers*) và kiểm tra mã CRC. Nếu sai, nạp Default ROM.
2. **Giai đoạn Hoạt động bình thường Lúc Xe Chạy:**
   * Ứng dụng chỉ việc đọc/ghi trực tiếp trên RAM Mirror Buffer $\rightarrow$ Tốc độ tức thì (0 ns).
   * Khi muốn lưu vĩnh viễn xuống Flash, ứng dụng gọi `NvM_WriteBlock(BlockId, NULL)` $\rightarrow$ Lệnh được đẩy vào hàng đợi *NvM Queue*. Hàm nền `NvM_MainFunction()` chạy định kỳ để âm thầm thực thi tác vụ từ hàng đợi, nhường CPU cho các task khác chạy song song.
3. **Giai đoạn Tắt máy (`NvM_WriteAll`):**
   * Khi tài xế tắt chìa khóa xe (Key-Off), `EcuM` gọi `NvM_WriteAll()`.
   * NvM quét toàn bộ các RAM Mirror có cờ đánh dấu đã thay đổi (*Block Changed*) và ghi đồng loạt xuống Flash trước khi ngắt nguồn ECU hoàn toàn (đòi hỏi Mạch duy trì nguồn - Power Hold Circuit).

```mermaid
sequenceDiagram
    autonumber
    actor SWC as Application SWC
    participant NVM as Module NvM
    participant QUEUE as NvM Job Queue
    participant MAIN as NvM_MainFunction
    participant FEE as Module Fee
    participant FLS as Module Fls

    SWC->>NVM: NvM_WriteBlock(BlockId)
    NVM->>QUEUE: Đẩy Job vào Queue
    NVM-->>SWC: Trả về E_OK (Đã nhận yêu cầu)
    Note over SWC,NVM: Trả về ngay lập tức (Non-blocking)
    
    loop Chu kỳ (VD: 10ms)
        MAIN->>QUEUE: Lấy Job ra xử lý
        MAIN->>FEE: Fee_Write()
        FEE->>FLS: Fls_Write() (Giao tiếp phần cứng)
    end
    
    Note over MAIN,FLS: Quá trình vật lý tốn phần cứng có thể mất hàng chục ms
    FLS-->>FEE: Callback(Job End)
    FEE-->>MAIN: Fee Job Done
    MAIN-->>SWC: Gọi Callback NvM_JobFinished()
```

---

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: GHI BỘ NHỚ BẤT ĐỒNG BỘ (SWC -> NVM -> MEMIF -> FEE -> FLS -> FLASH)        │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / ISR (CALL #)          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI TRẠNG THÁI                            │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TaskApp (App SWC Context)    │ Rte_NvmWriteBlock(Config) -> NvM_WriteBlock(3, RAM)               │
│   [Giai đoạn 1 — Enqueue]    │   └─► Đẩy vào nvmQueue; BlockState = CALC_CRC_WRITE -> trả E_OK ✔ │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ SchM_BswService (Call #1)    │ SCHM_MAINFUNCTION_NVM(): CirqBuffPop() -> DriveBlock()            │
│   [Giai đoạn 2 — CRC16]      │   └─► Crc_CalculateCRC16() -> BlockState = BLOCK_STATE_MEMIF_REQ  │
│                              │                                                                   │
│ SchM_BswService (Call #2)    │ runMemory() [cùng 1 nhịp 10ms]: NVM -> MemIf -> Fee_Write (cờ)    │
│   [Giai đoạn 3a — Khởi phát] │   └─► FEE (WriteAdminData -> Fls_Write) -> FLS ghi Chunk #1 (8B)  │
│                              │                                                                   │
│ SchM_BswService (Call #3..K) │ runMemory() [10ms/lần]: NVM polling -> FEE (3 pha) -> FLS 8B      │
│   [Giai đoạn 3b — Chunking]  │   └─► WriteAdminData -> WriteData -> WriteAdminId (SRAM .ramtext) │
│                              │                                                                   │
│ SchM_BswService (#N..#N+2)   │ #N: FLS xong mảnh cuối -> #N+1: FEE WriteAdminIdWait -> FinishJob │
│   [GĐ 4 — Chốt Job 3 nhịp]   │ #N+2: NVM thấy MEMIF_JOB_OK -> NVM_REQ_OK -> Callback -> NVM_IDLE │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

> [!NOTE]
> **📌 Đối Chiếu Kiến Trúc Thực Chiến: Vì Sao AUTOSAR Phải Cắt Thành `Call #1 -> #2 -> #3..N -> #N+1` So Với RTOS & Linux?**
> - **Gốc lập lịch (RTOS vs Linux):** **AUTOSAR Classic OS (`OSEK`) thực chất là một RTOS siết chặt**, cùng họ **Real-Time xác định** với **FreeRTOS / Zephyr** (lập lịch theo mức ưu tiên cứng `Fixed-Priority` + tick thời gian rõ ràng như chu kỳ 10ms) — khác với **Linux (GPOS)** thiên về hướng sự kiện/công bằng (`CFS`). Vì cùng thuộc họ RTOS, tư duy **cắt nhỏ thao tác ghi Flash chậm thành từng chunk theo từng mốc thời gian (timeline)** để không chiếm dụng CPU quá lâu (bảo vệ deadline các task phanh, động cơ, CAN) là kế thừa trực tiếp từ thiết kế hệ thống thời gian thực.
> - **Điểm rẽ nhánh giữa AUTOSAR Classic (`SchM_BswService`) và RTOS (FreeRTOS):**
>   - **Trên RTOS truyền thống (FreeRTOS):** Mỗi Task có **Stack riêng tồn tại suốt vòng đời**, nên lập trình viên có thể viết vòng `for` ghi tuần tự một mạch, ghi xong 1 chunk thì gọi `vTaskDelay` / `xSemaphoreTake` để **ngủ ngay giữa hàm** nhường CPU; lúc tỉnh dậy Stack vẫn giữ nguyên vị trí dòng code và biến đếm.
>   - **Trên AUTOSAR Classic:** Toàn bộ ~25 module BSW (`NvM`, `Fee`, `Fls`, `Can`, `Com`, `Dcm`, `Dem`...) chạy nối tiếp trong **cùng một Basic Task `SchM_BswService`** (`SchM.c:L491-L555`), chạy một lượt tới `OsTerminateTask(SchM_BswService);` (`SchM.c:L552`) là thoát sạch ngữ cảnh ngăn xếp, **cấm ngủ giữa chừng** (nếu dừng chờ Flash thì cả `CAN`, `Dcm`, `WdgM` đều bị treo theo). Do đó BSW buộc phải biến vòng `for` thành **máy trạng thái (`switch (State)`)** tự lưu tiến độ vào biến toàn cục (`Fls_Global`, `AdminFls.State`) qua từng nhịp 10ms.
> - **So với Linux (DMA + IRQ + Page Cache):** Trong Linux, **CPU không bao giờ đứng chờ đọc/ghi bộ nhớ ngoài** — lệnh `write` thường chỉ chép dữ liệu vào **Page Cache (RAM)** rồi trả về ngay; ngay cả khi ép ghi vật lý (`fsync` / `O_DIRECT`), driver chỉ cấu hình cho **DMA** tự truyền dữ liệu và đưa riêng Thread đó vào trạng thái ngủ (`SLEEP` qua `wait_event`), hoàn toàn không tốn chu kỳ CPU cho tới khi DMA bắn ngắt IRQ báo xong. Ngược lại trên **STM32F107VC**, Flash nội bộ không dùng DMA cho FPEC và CPU lại chạy lệnh ngay trên chính bank Flash đó, nên CPU buộc phải nhảy lên SRAM tự ghi tay từng 16-bit (`while ((FLASH->SR & FLASH_SR_BSY) != 0) { }`) — vì vậy mới phải băm nhỏ xuống **8 bytes / 10ms** để không khóa CPU.

Dưới đây là chuỗi gọi hàm *Function-Call-Function* hoàn chỉnh hai chiều (Chiều gọi hàm `──► Gọi:` và Chiều hoàn tất trả về `◄── Trả về (Return):`) khi Application SWC yêu cầu ghi dữ liệu khối bộ nhớ (ví dụ: khối cấu hình `NvM_Block_Config_DataGroup` hoặc thông tin thời gian `Time`) xuống Flash bất đồng bộ qua `NvM_WriteBlock`, được đối chiếu chi tiết theo từng Target Build:

> 📁 **File tham chiếu trong luồng:** [`NvM_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.h) | [`NvM.c`](../../as/com/as.infrastructure/memory/NvM/NvM.c) | [`SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c) | [`MemIf.c`](../../as/com/as.infrastructure/memory/MemIf/MemIf.c) | [`Fee_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Fee_Cfg.h) | [`Fee.c`](../../as/com/as.infrastructure/memory/Fee/Fee.c) | [`Fls.c`](../../as/com/as.infrastructure/arch/posix/mcal/Fls.c) | [`SchM_Fls.h`](../../as/com/as.infrastructure/system/SchM/SchM_Fls.h) | [`Fls_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Fls_Cfg.c) | [`linker-app.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds) | [`stm32f107vc.map`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map)

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  💾 CHUỖI GỌI HÀM GHI BỘ NHỚ BẤT ĐỒNG BỘ: TỪ APPLICATION SWC ĐẾN CHIP FLASH VẬT LÝ            │
│  [TARGET A: BOARD="lm3s6965evb" (QEMU Emulation) | TARGET B: BOARD="stm32f107vc" (Silicon Flash)]│
└────────────────────────────────────────────────────────────────────────────────────────────────┘

==================================================================================================
  GIAI ĐOẠN 1: TIẾP NHẬN YÊU CẦU BẤT ĐỒNG BỘ & NẠP HÀNG ĐỢI (Asynchronous Enqueueing - Non-Blocking)
==================================================================================================

─── [CONTEXT: TaskApp (App SWC) | Đẩy vào nvmQueue & trả E_OK ngay, không chờ Flash] ─────────────

1. [TẦNG 6: TẦNG ỨNG DỤNG SWC & MÔI TRƯỜNG THỰC THI RTE (Rte_NvM.h & NvM_Cfg.h)]
   • Trong Application SWC hoặc BSW module, khi có nhu cầu lưu dữ liệu cấu hình xuống bộ nhớ vĩnh cửu:
     - SWC gọi API RTE sinh tự động trong NvM_Cfg.h:L149:
       ```c
       #define Rte_NvmWriteBlock(GroupName) NvM_WriteBlock(NVM_BLOCK_ID_##GroupName,(uint8*)&NvM_Block_##GroupName##_DataGroup_RAM)
       ```
     - Với khối Config (`NVM_BLOCK_ID_Config` bằng `3`), macro ánh xạ tới lệnh gọi hàm trực tiếp:
       `(void)Rte_NvmWriteBlock(Config);`
       ──► Gọi: `NvM_WriteBlock(NVM_BLOCK_ID_Config, (uint8*)&NvM_Block_Config_DataGroup_RAM);`
         │
         ▼
2. [TẦNG 5: TẦNG QUẢN LÝ BỘ NHỚ PHI BỐC HƠI NVM (NvM.c, NvM_Cfg.h & NvM_Cfg.c)]
   a) NvM_WriteBlock(blockId, NvM_SrcPtr) (NvM.c:L1747-L1794):
      - Nhiệm vụ: Tiếp nhận yêu cầu ghi khối từ SWC/RTE (`blockId` bằng `3`).
      - Xác thực hợp lệ: Kiểm tra `blockId <= NVM_NUM_OF_NVRAM_BLOCKS` (NvM.c:L1759).
      - Kiểm tra tương tranh: kiểm tra `admPtr->ErrorStatus` khác `NVM_REQ_PENDING` qua `DET_VALIDATE_RV` để tránh ghi đè tác vụ đang dở.
      - Đóng gói cấu trúc hàng đợi `qEntry`:
        * `qEntry.blockId` gán bằng `blockId` (`3`)
        * `qEntry.op` gán bằng `NVM_WRITE_BLOCK`
        * `qEntry.dataPtr` trỏ tới `(uint8_t*)NvM_SrcPtr` (mảng RAM `NvM_Block_Config_DataGroup_RAM`)
        * `qEntry.serviceId = NVM_WRITE_BLOCK_ID;`
      - Đẩy tác vụ vào hàng đợi xoay vòng: `rv = CirqBuffPush(&nvmQueue,&qEntry);` (NvM.c:L1776).
      - Đánh dấu trạng thái đang chờ: `admPtr->ErrorStatus = NVM_REQ_PENDING;`.
      - Cập nhật trạng thái máy trạng thái khối `admPtr->BlockState`: nếu `bPtr->BlockUseCrc` bật thì chuyển sang `BLOCK_STATE_CALC_CRC_WRITE`, ngược lại sang `BLOCK_STATE_MEMIF_REQ`.
      ◄── Trả về (Return): return E_OK; (Std_ReturnType)

   b) Hành vi của Application SWC sau Return:
      - Nhận giá trị `E_OK` ngay lập tức (trong vòng vài micro-giây), SWC giải phóng Call Stack và tiếp tục thực thi các thuật toán điều khiển khác mà hoàn toàn không bị chặn (Non-blocking Asynchronous Execution).
      - Quá trình ghi Flash vật lý tốn hàng chục mili-giây được bàn giao cho OS Task chạy nền trong Giai đoạn 2!

==================================================================================================
  GIAI ĐOẠN 2: CHU KỲ OS TASK QUÉT HÀNG ĐỢI & ĐIỀU PHỐI MEMIF (Cyclic Task Execution & DriveBlock)
==================================================================================================

─── [CONTEXT: TASK(SchM_BswService) — Call #1 (t = 10ms) | runMemory(): NVM -> FEE -> FLS] ───────

3. [NHỊP `Call #1` (`t = 10ms`) — `runMemory()` (`SchM.c:L389-L396`)]
   - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390` -> `NvM_MainFunction()` tại `NvM.c:L1887-L1963`):**
     - Kiểm tra máy trạng thái toàn cục rảnh: `if( nvmState == NVM_IDLE )` (`NvM.c:L1897`) -> Thỏa mãn (`nvmState` đang bằng `NVM_IDLE`).
     - Rút tác vụ khỏi hàng đợi FIFO:
       ──► Gọi: `rv = CirqBuffPop( &nvmQueue, &qEntry );` (`NvM.c:L1899`)
     - Trích xuất thông số: đặt `nvmState = qEntry.op;` (`NVM_WRITE_BLOCK`), `nvmBlock = &bList[qEntry.blockId-1];` (`L1903`), `admBlock = &AdminBlock[qEntry.blockId-1];` (`L1904`), `admBlock->ErrorStatus = NVM_REQ_PENDING;` (`L1906`).
     - Rẽ nhánh `switch (nvmState)` vào `case NVM_WRITE_BLOCK:` (`NvM.c:L1960`):
       ──► Gọi: `DriveBlock(nvmBlock,admBlock, qEntry.dataPtr, true /*write*/, false , false );` (`NvM.c:L1961` -> `NvM.c:L696-L1043`)
           - Khớp `case BLOCK_STATE_CALC_CRC_WRITE:` (`NvM.c:L1007-L1043`):
           ──► Gọi: `crc16 = Crc_CalculateCRC16(ramData,bPtr->NvBlockLength,0xffff);` (`NvM.c:L1024`)
           - Lưu `admPtr->RamCrc.crc16 = crc16;` (`L1028`), chuyển `admPtr->BlockState = BLOCK_STATE_MEMIF_REQ;` (`L1040`).
           ◄── Trả về (Return): `return;` (`void` — thoát `DriveBlock` -> thoát `NvM_MainFunction()` về `runMemory()`).
     - *(Ở Call #1, NvM chỉ mới tính xong CRC16, CHƯA gọi `MemIf_Write`.)*
   - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392` -> `Fee_MainFunction()` tại `Fee.c:L1640`):** `AdminFls.State` đang ở `FEE_IDLE`, chưa có `PENDING_WRITE_JOB` -> thoát ngay.
   - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394` -> `Fls_MainFunction()`):** `Fls_Global.status` đang ở `MEMIF_IDLE` -> thoát ngay, kết thúc `Call #1`.

==================================================================================================
  GIAI ĐOẠN 3: KHỞI PHÁT & GHI NỀN SONG SONG TRONG `runMemory()` (`Call #2` -> `Call #3..#K`)
==================================================================================================

*(Lưu ý nhịp thời gian thực: bên trong `runMemory()` tại `SchM.c:L389-L396`, **cùng 1 nhịp `TASK(SchM_BswService)` luôn gọi nối tiếp cả 3 hàm `SCHM_MAINFUNCTION_NVM()` -> `SCHM_MAINFUNCTION_FEE()` -> `SCHM_MAINFUNCTION_FLS()`** trước khi thoát Task.)*

─── [CONTEXT: TASK(SchM_BswService) — Call #2 (t = 20ms) | runMemory(): NVM -> FEE -> FLS Chunk #1] ───

4. [NHỊP `Call #2` (`t = 20ms`) — Khởi phát `NvM -> Fee_Write` -> `Fee -> Fls_Write` -> `Fls` ghi Chunk #1]
   - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390` -> `NvM_MainFunction()` tại `NvM.c:L1887-L1963`):**
     - `if( nvmState == NVM_IDLE )` -> SAI (đang bằng `NVM_WRITE_BLOCK`), nhảy thẳng vào `case NVM_WRITE_BLOCK:`:
     ──► Gọi: `DriveBlock(nvmBlock,admBlock, qEntry.dataPtr, true /*write*/, false , false );` (`NvM.c:L1961`)
         - Khớp `case BLOCK_STATE_MEMIF_REQ:` (`NvM.c:L710-L765`): chép RAM mirror `memcpy( Nvm_WorkBuffer, ramData, bPtr->NvBlockLength );` (`L724`), nạp CRC `writeCrcToBuffer(Nvm_WorkBuffer, bPtr, admPtr );` (`L726`), đặt `SetMemifJobBusy();` (`L733-L735`), khóa ngắt `Irq_Save(state);`:
         ──► Gọi: `MemIf_Write(bPtr->NvramDeviceId, BLOCK_BASE_AND_SET_TO_BLOCKNR(bPtr->NvBlockBaseNumber, admPtr->DataIndex), Nvm_WorkBuffer);` (`NvM.c:L739` -> `MemIf.c:L53-L72`)
             - Với `DeviceIndex` bằng `FEE_INDEX` (`0xFE`, `Fee_Cfg.h:L27`), chuyển thẳng con trỏ `Nvm_WorkBuffer` (Zero-Copy) *(nếu `EA_INDEX` thì gọi `Ea_Write`)*:
             ──► Gọi: `Fee_Write(BlockNumber, DataBufferPtr);` (`MemIf.c:L58` -> `Fee.c:L1518-L1544`)
                 - Xác thực `ModuleStatus` bằng `MEMIF_IDLE`, tra `blockIndex = GetBlockIdxFromBlockNumber(blockNumber);` (`L1530`), đặt `SET_FEE_STATUS(MEMIF_BUSY);`, `SET_FEE_JOBRESULT(MEMIF_JOB_PENDING);`, lưu `CurrentJob.Write.BlockIdx = blockIndex;` và `CurrentJob.Write.DataPtr = dataBufferPtr;` (`L1538-L1539`), bật `AdminFls.pendingJob |= PENDING_WRITE_JOB;` (`L1541`).
                 ◄── Trả về (Return): `E_OK` về `MemIf_Write` -> về `DriveBlock` (`NvM.c:L739`).
         - `DriveBlock` mở ngắt `Irq_Restore(state);`, chuyển `admPtr->BlockState = BLOCK_STATE_MEMIF_PROCESS;` (`NvM.c:L843`).
     ◄── Trả về (Return): `void` (`DriveBlock` -> `NvM_MainFunction()` -> về `runMemory()` tại `SchM.c:L390`).

   - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392` -> `Fee_MainFunction()` tại `Fee.c:L1640-L1772`):**
     - Chạy nối tiếp ngay sau khi `NvM_MainFunction()` thoát ra trong cùng `runMemory()`.
     - `switch (AdminFls.State)` khớp `case FEE_IDLE:`, gọi `Idle()` (`Fee.c:L1319-L1361`) thấy cờ `PENDING_WRITE_JOB` -> kiểm tra chỗ trống Virtual Sector (nếu đầy Bank thì kích hoạt Garbage Collection đảo Virtual Sector), đặt `AdminFls.State = FEE_WRITE;`:
     ──► Gọi: `WriteStartJob()` (`Fee.c:L914-L927`) -> đóng gói Admin Header vào `RWBuffer`, đặt `AdminFls.State = FEE_WRITE_ADMIN_DATA;` (`L925`):
         ──► Gọi: `WriteAdminData()` (`Fee.c:L890-L907`)
             - Khóa ngắt `Irq_Save(state);`, kiểm tra `if(Fls_GetStatus() == MEMIF_IDLE)` (`L893`), gọi `SetFlsJobBusy();` (`L894`):
             ──► Gọi: `FLS_WRITE(AdminFls.Write.NewBlockAdminAddress, RWBuffer.BlockCtrl.DataPage.Byte, BLOCK_CTRL_DATA_PAGE_SIZE);` (`Fee.c:L899` -> ánh xạ tới MCAL `Fls_Write`)
                 - **`Fls_Write` CHƯA ghi phần cứng Flash** — chỉ kiểm tra căn chỉnh `TargetAddress % FLASH_PAGE_SIZE == 0` (8 bytes), đặt `Fls_Global.jobResultType` bằng `MEMIF_JOB_PENDING`, `Fls_Global.status` bằng `MEMIF_BUSY`, `Fls_Global.jobType` bằng `FLS_JOB_WRITE`:
                   * **Target A (`posix/mcal/Fls.c:L512-L577`):** Nạp `Fls_Global.flashWriteInfo` (`source`, `dest`, `left`, `chunkSize` tại `L543-L550`).
                   * **Target B (`stm32f1/mcal/Fls.c:L281-L304`):** Nạp `Fls_Global.flashPhysicalAddr`, `Fls_Global.writeSourcePtr`, `Fls_Global.remainingBytes`, `Fls_Global.chunkSize` (`L294-L299`).
                 ◄── Trả về (Return): `return E_OK;` về `WriteAdminData` (`Fee.c:L899`).
             - Caller nhận `ret == E_OK`: thực thi `AdminFls.State++;` (`Fee.c:L901`). *(Lưu ý `Ctrl + Shift + F`: `Fee.c` không có lệnh gán tường minh `FEE_WRITE_ADMIN_DATA_WAIT` — do `WriteStartJob()` tại `L925` đã đặt `AdminFls.State = FEE_WRITE_ADMIN_DATA;`, lệnh `AdminFls.State++;` tại `L901` tự động nhảy sang phần tử enum kế tiếp `FEE_WRITE_ADMIN_DATA_WAIT` trong `CurrentJobStateType` tại `Fee.c:L302-L303`.)*
     ◄── Trả về (Return): `void` (`WriteAdminData` -> `WriteStartJob` -> `Idle` -> `Fee_MainFunction()` -> về `runMemory()` tại `SchM.c:L392`).

   - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394` -> `Fls_MainFunction()` tại `posix/mcal/Fls.c:L601` | `stm32f1/mcal/Fls.c:L419`):**
     - Chạy cuối cùng trong cùng `runMemory()` tại `t = 20ms`: thấy `Fls_Global.status` bằng `MEMIF_BUSY` và `Fls_Global.jobType` bằng `FLS_JOB_WRITE` -> **thực sự mở khóa FPEC / file ảnh Flash và ghi Chunk #1 (tối đa 8 bytes)** xuống Flash, khóa lại rồi kết thúc `Call #2`.

─── [CONTEXT: TASK(SchM_BswService) — Call #3..#K (10ms/lần) | runMemory(): NVM -> FEE -> FLS 8B] ───

5. [NHỊP `Call #3..#K` (10ms/lần) — Chuỗi lặp: `NvM` hỏi nhanh, `Fee` chuyển 3 pha & `Fls` ghi Chunk 8B]
   - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390` -> `NvM_MainFunction()` tại `NvM.c:L1887-L1963`):**
     - `DriveBlock` (`NvM.c:L1961`) vào `case BLOCK_STATE_MEMIF_PROCESS:` (`NvM.c:L847`):
     ──► Gọi: `jobResult = MemIf_GetJobResult(bPtr->NvramDeviceId);` (`NvM.c:L850` -> `Fee_GetJobResult`)
     - Do tầng dưới đang bận ghi Flash, hàm trả về `MEMIF_JOB_PENDING` (`if( MEMIF_JOB_PENDING == jobResult )` tại `NvM.c:L852`).
     - `DriveBlock` thoát ngay sau vài lệnh kiểm tra RAM để nhường lượt trong cùng nhịp 10ms cho `Fee` và `Fls`.
     ◄── Trả về (Return): `void` về `runMemory()` (`SchM.c:L390`).

   - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392` -> `Fee_MainFunction()` tại `Fee.c:L1640-L1772`):**
     - Mỗi khi `Fls` hoàn tất 1 chặng nhỏ (`Fls_GetJobResult()` trả `MEMIF_JOB_OK`), `Fee_MainFunction()` tự động đẩy tiếp đủ 3 pha ghi vật lý của 1 block trước khi báo xong cho `NvM`:
       1. **Pha 1 (`WriteAdminData`):** Ghi Admin Header (`Fee.c:L899`) -> chờ xong ở `FEE_WRITE_ADMIN_DATA_WAIT`.
       2. **Pha 2 (`WriteData` tại `Fee.c:L929-L942`):** Kiểm tra `Fls_GetStatus() == MEMIF_IDLE`, gọi `FLS_WRITE(AdminFls.Write.NewBlockDataAddress, CurrentJob.Write.DataPtr, PAGE_ALIGN(Fee_Config.BlockConfig[CurrentJob.Write.BlockIdx].BlockSize));` (`Fee.c:L934` -> `Fls_Write`), rồi đặt `AdminFls.State = FEE_WRITE_DATA_WAIT;` (`Fee.c:L936`).
       3. **Pha 3 (`WriteAdminId` tại `Fee.c:L944-L957`):** Khi `WriteDataWait()` (`Fee.c:L959-L974`) thấy `WriteData` xong, đặt `AdminFls.State = FEE_WRITE_ADMIN_ID;` (`Fee.c:L968`) và gọi `WriteAdminId()` (`Fee.c:L969` -> `FLS_WRITE` tại `L949`), rồi tăng ngầm `AdminFls.State++;` (`Fee.c:L951`) sang `FEE_WRITE_ADMIN_ID_WAIT` (`Fee.c:L306-L307`).
     ◄── Trả về (Return): `void` về `runMemory()` (`SchM.c:L392`).

   - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394` -> `SCHM_MAINFUNCTION_FLS();` tại `SchM_Fls.h:L21`):**
     ──► Gọi: `Fls_MainFunction()` (Target A: `posix/mcal/Fls.c:L601` | Target B: `stm32f1/mcal/Fls.c:L419`)

      - Kiểm tra tiền điều kiện & Rẽ nhánh máy trạng thái Fls:
        * Xác thực trạng thái module: POSIX kiểm tra `VALIDATE_NO_RV(Fls_Global.status != MEMIF_UNINIT,FLS_MAIN_FUNCTION_ID, FLS_E_UNINIT );` (posix/mcal/Fls.c:L632) và `if ( Fls_Global.jobResultType == MEMIF_JOB_PENDING)` (`L635`); STM32F1 kiểm tra `if (Fls_Global.status != MEMIF_BUSY)` (stm32f1/mcal/Fls.c:L421).
        * Rẽ nhánh theo loại tác vụ: `switch (Fls_Global.jobType)` nhảy vào `case FLS_JOB_WRITE:` (posix/mcal/Fls.c:L764 | stm32f1/mcal/Fls.c:L497).

      - Cơ chế phân mảnh không khóa (Non-blocking Chunking Mechanism):
        * MCAL `Fls` chỉ ghi từng mảnh (Chunk) tối đa `8` bytes mỗi nhịp 10ms để tránh treo CPU / lỡ deadline các ngắt khẩn cấp (CAN, Motor, Timer):
          - POSIX: `int32_t chunkSize = MIN(Fls_Global.flashWriteInfo.chunkSize, Fls_Global.flashWriteInfo.left);` (`posix/mcal/Fls.c:L785`)
          - STM32F1: `uint32_t currentChunk = Fls_Global.chunkSize;` giới hạn bởi `Fls_Global.remainingBytes` (`stm32f1/mcal/Fls.c:L499-L503`, mặc định `chunkSize` bằng `8` bytes).

      - Quá trình ghi vật lý phân nhánh theo Target Build *(chi tiết 4 tuyến phòng thủ silicon STM32F1, `.ramtext` trên SRAM và giải mã thanh ghi FPEC xem ngay bên dưới Flow)*:
   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU (lm3s6965evb)     │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Gọi MCAL ảo: arch/posix/mcal/Fls.c: L807   │ • Gọi MCAL thật: arch/stm32f1/mcal/Fls.c:    │
   │ • Mở tệp nhị phân ảo đóng vai trò ROM Flash: │   [Tuyến 2: Hardware Lock Window - L508]     │
   │   fp = vfs_fopen("flash.img", "rb+");        │   1. Mở khóa FPEC (FLASH_Unlock):            │
   │ • Định vị tới offset địa chỉ đích:           │      FLASH->KEYR = FLASH_KEY1 (0x45670123);  │
   │   vfs_fseek(fp, flashWriteInfo.pDest, ...);  │      FLASH->KEYR = FLASH_KEY2 (0xCDEF89AB);  │
   │ • Ghi 8-byte dữ liệu nhị phân từ buffer RAM: │   [Tuyến 1: RAM Execution (.ramtext) - L178] │
   │   vfs_fwrite(buffer, chunkSize, 1, fp);      │   2. Nạp half-word 16-bit trong SRAM:        │
   │ • Đóng tệp bảo toàn dữ liệu:                 │      Fls_LL_ProgramHalfWord_RAM(addr, data)  │
   │   vfs_fclose(fp);                            │      • Bật bit lập trình: FLASH->CR |= PG    │
   │                                              │      • Ghi data: *(__IO uint16*)dest = src   │
   │                                              │      • Chờ cờ FLASH_SR_BSY trong SRAM        │
   │                                              │   [Tuyến 2: Hardware Lock Window - L533]     │
   │                                              │   3. Khóa lại ngay lập tức: FLASH_Lock()     │
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘

      - Cập nhật tiến độ sau khi hoàn thành từng chunk:
        * POSIX (`posix/mcal/Fls.c:L818-L820`): `Fls_Global.flashWriteInfo.source += chunkSize;`, `Fls_Global.flashWriteInfo.dest   += chunkSize;`, `Fls_Global.flashWriteInfo.left   -= chunkSize;`.
        * STM32F1 (`stm32f1/mcal/Fls.c:L537-L539`): `Fls_Global.flashPhysicalAddr += bytesWritten;`, `Fls_Global.writeSourcePtr    += bytesWritten;`, `Fls_Global.remainingBytes    -= bytesWritten;`.

      - Điều phối chu trình & Chốt kết quả (Completion & Loop Termination):
        * **Nếu còn byte chưa ghi (`left > 0` / `remainingBytes > 0`):**
          `Fls_MainFunction()` kết thúc chu kỳ quét hiện tại, thoát về `runMemory()` và giải phóng CPU cho các Task khác. Ở chu kỳ Task kế tiếp (10ms sau), `Fls_MainFunction()` sẽ tiếp tục nạp chunk tiếp theo.
        * **Nếu đã nạp xong toàn bộ (`left == 0` / `remainingBytes == 0`):**
          - POSIX (`posix/mcal/Fls.c:L793-L796`): `Fls_Global.jobResultType = MEMIF_JOB_OK;`, `Fls_Global.status = MEMIF_IDLE;`, `Fls_Global.jobType = FLS_JOB_NONE;`, rồi gọi `FEE_JOB_END_NOTIFICATION();`.
          - STM32F1 (`stm32f1/mcal/Fls.c:L544-L550`): `Fls_Global.status        = MEMIF_IDLE;`, `Fls_Global.jobResultType = MEMIF_JOB_OK;`, `Fls_Global.jobType       = FLS_JOB_NONE;`, rồi gọi `Fls_Global.config->FlsJobEndNotification();`.
          Bàn giao kết quả thành công sang **Giai đoạn 4**!
      ◄── Trả về (Return): `return;` (`void` — thoát khỏi `Fls_MainFunction()` về `runMemory()` tại `SchM.c:L394`).
      ◄── Trả về (Return): `return;` (`void` — thoát khỏi `runMemory()` về `TASK(SchM_BswService)`).
         │
         ▼
6. [TẦNG 0: MẢNG VÙNG NHỚ VẬT LÝ EMBEDDED FLASH (NOR FLASH ARRAY)]
   • Trên Silicon Thật: Các tế bào nhớ Floating-gate MOSFET tích lũy điện tích âm trên oxide gate qua hiện tượng Tunneling,
     chuyển đổi trạng thái logic từ bit 1 (Erased state 0xFF) thành bit 0 (Programmed state).
   • Trên QEMU: Các byte nhị phân được ghi bền vững vào tệp nhị phân ảo `flash.img` trên ổ cứng máy chủ.

==================================================================================================
  GIAI ĐOẠN 4: VÒNG LẶP PHẢN HỒI KẾT THÚC 3 NHỊP TỪ DƯỚI LÊN (`Fls` -> `Fee` -> `NvM` -> `SWC`)
==================================================================================================

*(Vì `runMemory()` tại `SchM.c:L389-L396` gọi từ trên xuống `SCHM_MAINFUNCTION_NVM()` -> `SCHM_MAINFUNCTION_FEE()` -> `SCHM_MAINFUNCTION_FLS()`, nên thông báo hoàn tất ở cuối pha 3 `WriteAdminId` phải đi ngược từ dưới lên qua **3 nhịp 10ms liên tiếp**:)*

─── [CONTEXT: TASK(SchM_BswService) — Call #N | runMemory(): NVM -> FEE -> FLS (Chốt Fls)] ───────

7. [CHUỖI CHỐT JOB 3 NHỊP (`Call #N` -> `Call #N+1` -> `Call #N+2`)]
   a) **Nhịp `Call #N` (`runMemory()` tại `SchM.c:L389-L396`):**
      - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`):** Vẫn thấy `Fee` trả `MEMIF_JOB_PENDING` -> thoát sớm.
      - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`):** Vẫn thấy `Fls` đang ghi mảnh cuối -> thoát sớm.
      - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`):** `Fls_MainFunction()` ghi xong mảnh cuối của pha 3 `WriteAdminId`, đặt `Fls_Global.jobResultType` bằng `MEMIF_JOB_OK`, `Fls_Global.status` bằng `MEMIF_IDLE`, `Fls_Global.jobType` bằng `FLS_JOB_NONE` (`posix/mcal/Fls.c:L793-L795` | `stm32f1/mcal/Fls.c:L544-L546`).
        - Nếu dùng chế độ Notification (`FEE_POLLING_MODE == STD_OFF`), `Fls` gọi callback:
        ──► Gọi: `FEE_JOB_END_NOTIFICATION();` (`posix/mcal/Fls.c:L796`) / `Fls_Global.config->FlsJobEndNotification();` (`stm32f1/mcal/Fls.c:L550`) -> `Fee_JobEndNotification()` (`Fee.c:L1783-L1786`) giương cờ `FlsJobReady = TRUE;`. *(Nếu cấu hình `PollingMode="ON"` như `autosar.arxml:L380`, `Fee_MainFunction()` tự thăm dò `Fls_GetJobResult()` trực tiếp mà không qua `Fee_JobEndNotification()`.)*
        ◄── Trả về (Return): `void` về `runMemory()`.

─── [CONTEXT: TASK(SchM_BswService) — Call #N+1 (+10ms) | runMemory(): NVM -> FEE -> FLS (Chốt Fee)] ───

   b) **Nhịp `Call #N+1` (`runMemory()` tại `SchM.c:L389-L396`):**
      - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`):** Vẫn thấy `Fee` chưa chốt (`MEMIF_JOB_PENDING`) -> thoát sớm.
      - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`):** `Fee_MainFunction()` (`Fee.c:L1640`) vào nhánh `case FEE_WRITE_ADMIN_ID_WAIT:` (`Fee.c:L1702-L1704`):
        ──► Gọi: `WriteAdminIdWait();` (`Fee.c:L1703` -> định nghĩa tại `Fee.c:L1016-L1041`)
            - Cập nhật bảng ánh xạ địa chỉ block mới (`AdminFls.BlockDescrTbl[CurrentJob.Write.BlockIdx].BlockDataAddress = AdminFls.Write.NewBlockDataAddress;` tại `Fee.c:L1025`), xóa cờ `PENDING_WRITE_JOB` (`L1027`):
            ──► Gọi: `FinishJob(MEMIF_JOB_OK);` (`Fee.c:L1028` -> định nghĩa tại `Fee.c:L538-L553`), đưa `AdminFls.State = FEE_IDLE;` (`L541`), `SET_FEE_STATUS(MEMIF_IDLE);` (`L542`), `SET_FEE_JOBRESULT(jobResult);` (`L543`).
            ──► Gọi: `Fee_Config.General.NvmJobEndCallbackNotificationCallback();` (`Fee.c:L546` -> ánh xạ tới `NvM_JobEndNotification` tại `NvM.c:L2073-L2081`)
                - Với `NVM_POLLING_MODE == STD_OFF` (`autosar.arxml:L398`), `NvM_JobEndNotification` cập nhật:
                  `MemIfJobAdmin.JobFinished = TRUE;` (`L2077`) | `MemIfJobAdmin.JobStatus = E_OK;` (`L2078`) | `MemIfJobAdmin.JobResult = MemIf_GetJobResult(nvmBlock->NvramDeviceId);` (`L2079`).
                ◄── Trả về (Return): `return;` (`void` — thoát về `FinishJob` trong `Fee.c`).
            ◄── Trả về (Return): `void` (`FinishJob` -> `WriteAdminIdWait` -> `Fee_MainFunction()` -> `runMemory()`).
      - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`):** `Fls_Global.status` đang ở `MEMIF_IDLE` -> thoát ngay.

─── [CONTEXT: TASK(SchM_BswService) — Call #N+2 (+20ms) | runMemory(): NVM -> FEE -> FLS (Chốt NvM)] ───

   c) **Nhịp `Call #N+2` (`runMemory()` tại `SchM.c:L389-L396`):**
      - **1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`):** `NvM_MainFunction()` (`NvM.c:L1887-L1963`) vào `case NVM_WRITE_BLOCK:` -> gọi `DriveBlock(nvmBlock,admBlock, qEntry.dataPtr, true /*write*/, false , false );` (`NvM.c:L1961`):
        * Kiểm tra: `switch (admPtr->BlockState)` vào `case BLOCK_STATE_MEMIF_PROCESS:` (`NvM.c:L847`).
        ──► Gọi: `jobResult = MemIf_GetJobResult(bPtr->NvramDeviceId);` (`NvM.c:L850`) -> nhận `MEMIF_JOB_OK` (`} else if( MEMIF_JOB_OK == jobResult )` tại `NvM.c:L854`)!
        * Xử lý hoàn tất ghi: `admPtr->BlockState = BLOCK_STATE_MEMIF_REQ;` (`L857`), `admPtr->ErrorStatus = NVM_REQ_OK;` (`L858`), `blockDone = 1;` (`L859`).
        * Thoát switch, chạm `if( blockDone  )` (`NvM.c:L1150-L1188`): xóa `admPtr->BlockChanged = FALSE;` (`L1155`), bật `admPtr->BlockValid = TRUE;` (`L1156`), gọi `bPtr->SingleBlockCallback(serviceId, admPtr->ErrorStatus);` (`L1162`), và đưa `nvmState = NVM_IDLE;` (`L1185`) | `nvmSubState = 0;` (`L1186`).
        ◄── Trả về (Return): `return;` (`void` — `DriveBlock` thoát về `NvM_MainFunction()` -> `runMemory()`).
      - **2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`):** `AdminFls.State` đang ở `FEE_IDLE` -> thoát ngay.
      - **3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`):** `Fls_Global.status` đang ở `MEMIF_IDLE` -> thoát ngay.
      - Toàn bộ chu trình ghi bộ nhớ Flash bất đồng bộ hai chiều hoàn tất an toàn 100%, bảo vệ dữ liệu chống mất mát khi ECU ngắt nguồn đột ngột!
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Ghi Bất Đồng Bộ `NvM_WriteBlock` Xuống Flash

> **🎯 Một câu chốt bản chất:** Vì Flash Single-Bank trên STM32 bị khóa đọc lệnh lúc đang nạp và phải xóa cả Sector lớn trước khi ghi, ngăn xếp bộ nhớ **xếp hàng yêu cầu vào `NvM`, ghi nối tiếp chống mòn qua `Fee`, cắt nhỏ thành từng chunk `8 bytes` bởi `Fls` chạy trên SRAM (`.ramtext`)**, và chỉ báo hoàn tất khi chuỗi `JobEndNotification` gọi ngược lên `NvM`.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Giới hạn vật lý Flash (chủ đạo):** NOR Flash Single-Bank khóa mạch đọc lệnh khi đang xóa/nạp (gây RWW Stall nếu chạy từ Flash) và mỗi Sector chịu giới hạn số lần xóa $\Rightarrow$ phải đặt hàm nạp Flash ở `.ramtext` trên SRAM và dùng `Fee` ghi nối tiếp chống mòn.<br>• **Ràng buộc thời gian thực:** Ghi 1 block vài trăm byte một lần sẽ chặn các Task điều khiển $\Rightarrow$ xếp hàng ở `NvM`, cắt nhỏ thành chunk `8 bytes` mỗi chu kỳ `Fls_MainFunction()` và chốt hoàn tất qua `JobEndNotification`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Xếp hàng & chống mòn (`NvM_WriteBlock` $\rightarrow$ `Fee`):** `NvM` đưa job vào `nvmQueue` và trả `E_OK` ngay; `Fee` ghi nối tiếp bản mới kèm Admin Block giữa 2 Virtual Sectors để tránh xóa Sector liên tục (Wear Leveling).<br>• **Chặng 2 — Cắt nhỏ trên SRAM (`Fls_MainFunction`):** `Fls` chia nhỏ dữ liệu thành từng chunk `8 bytes` mỗi chu kỳ Task; các hàm nạp `Fls_LL_ErasePage_RAM` / `Fls_LL_ProgramHalfWord_RAM` đặt ở `.ramtext` trên SRAM ([`linker-app.lds: L50`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L50)) để không treo bus lệnh.<br>• **Chặng 3 — Chốt hoàn tất (`JobEndNotification`):** Chỉ khi chuỗi `FlsJobEndNotification` $\rightarrow$ `Fee_JobEndNotification` $\rightarrow$ `NvM_JobEndNotification` chạy xong, `NvM_MainFunction()` mới hạ `BlockChanged = FALSE` và báo `SingleBlockCallback()`. |
| **3. Lợi ích đạt được** | • **Không treo CPU & đa nhiệm mượt:** Firmware vẫn chạy ngắt CAN và Task điều khiển bình thường trong lúc Flash nạp dần ở nền.<br>• **Tăng tuổi thọ bộ nhớ:** Cơ chế ghi nối tiếp của `Fee` giúp dàn đều số lần xóa trên toàn bộ vùng Flash thay vì làm hỏng cục bộ 1 Sector. |

#### 🛡️ Phân Tích Chuyên Sâu Target B: 4 Tuyến Phòng Thủ Silicon (`stm32f107vc`) & `.ramtext` Trên SRAM

Vi điều khiển vật lý STM32F107VC (ARM Cortex-M3 Connectivity Line) đòi hỏi kiến trúc điều khiển Flash phần cứng khắt khe do giới hạn vật lý bán dẫn và tiêu chuẩn an toàn ISO 26262 ASIL-D ([`arch/stm32f1/mcal/Fls.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c)):

1. **Nguyên Nhân Vật Lý & Nguy Cơ An Toàn Chức Năng (ISO 26262 ASIL-D):**
   - **Xung đột phần cứng RWW (Read-While-Write Stall Deadlock):** On-chip NOR Flash của STM32F107VC là kiến trúc **Single-Bank Flash** (1 khối 256KB dùng chung Charge Pump và Sense Amplifier). Khi đang xóa trang (20–100ms) hoặc ghi dữ liệu (~50µs mỗi half-word), mạch đọc của toàn bộ khối Flash bị vô hiệu hóa. Nếu CPU tiếp tục nạp lệnh từ ROM Flash qua bus AHB ICode, CPU sẽ bị đóng băng (Deadlock), làm đình trệ ngắt CAN (`Can_1_RxIsr` / `Can_1_TxIsr`), Motor PWM, SysTick và kích nổ Watchdog.
   - **Lỗi nhảy sai địa chỉ thực thi (Runaway Code / Wild PC Pointer):** Nếu mã máy xóa/ghi Flash nằm công khai trong ROM tĩnh, khi gặp nhiễu ESD/EMC hoặc tràn Stack khiến con trỏ lệnh PC nhảy sai, CPU có thể tự xóa trắng firmware/calibration, gây brick ECU.

2. **Bốn (04) Tuyến Phòng Thủ Kỹ Nghệ Trong `stm32f1/mcal/Fls.c`:**
   - **Tuyến 1 — Thực thi hoàn toàn từ RAM (`.ramtext` trên SRAM):** Toàn bộ mã máy thao tác trực tiếp thanh ghi FPEC (`Fls_LL_ErasePage_RAM` và `Fls_LL_ProgramHalfWord_RAM`) được cô lập khỏi `.text` ROM bằng macro `#define FLS_RAM_FUNCTION __attribute__((section(".ramtext"), noinline))` (`stm32f1/mcal/Fls.c:L74`). Trong [`linker-app.lds:L45-L53`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L45-L53), `.ramtext` được lưu ở Flash (LMA) và copy lên SRAM (VMA) khi khởi động (`reset_handler`):
     ```ld
     .data : AT (__etext)
     {
         . = ALIGN(4);
         __data_start__ = .;
         *(.data*)
         KEEP(*(.ramtext*))
         KEEP(*(.ramfunc*))
         __data_end__ = .;
     } > RAM
     ```
     Bằng chứng liên kết trong [`stm32f107vc.map:L4725-L4730`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map#L4725-L4730):
     ```text
      *(.ramtext*)
      .ramtext       0x20000264       0x98 build\nt\stm32f107vc\ascore\com\as.infrastructure\arch\stm32f1\mcal\Fls.o
                     0x20000264                Fls_LL_ErasePage_RAM
                     0x200002b4                Fls_LL_ProgramHalfWord_RAM
     ```
   - **Tuyến 2 — Cửa sổ mở khóa FPEC siêu hẹp (`FLASH_Unlock()` / `FLASH_Lock()`):** Trong 99.9999% thời gian, FPEC bị khóa cứng bằng `FLASH_Lock();` (`stm32f1/mcal/Fls.c:L250`). Khi bit `LOCK` bật, phần cứng chặn mọi ghi vào `PG`, `PER`, `STRT`. Trong `Fls_MainFunction()`, driver chỉ mở khóa bằng `FLASH_Unlock();` (`L508`), nạp xong 1 chunk 8 bytes trên SRAM rồi khóa cứng lại ngay bằng `FLASH_Lock();` (`L533`).
   - **Tuyến 3 — Kiểm tra biên địa chỉ (`Fls_IsAddressValid` tại `stm32f1/mcal/Fls.c:L220-L227`):** Mọi yêu cầu `Fls_Write` (`L281`) / `Fls_Erase` (`L257`) vượt ra ngoài phân vùng dữ liệu Fee (8KB cuối Flash: `0x0803E000`–`0x0803FFFF`) đều bị chặn, trả `E_NOT_OK` và báo lỗi DET `FLS_E_PARAM_ADDRESS`.
   - **Tuyến 4 — Máy trạng thái phân mảnh không khóa (`chunkSize` bằng `8` bytes):** Mỗi nhịp 10ms chỉ ghi 1 chunk (4 half-word 16-bit, ~200µs) rồi thoát ra nhường CPU cho các Task khác.

3. **Mã Nguồn Nguyên Văn `Fls_LL_ProgramHalfWord_RAM` (`stm32f1/mcal/Fls.c:L178-L205`) & Thanh Ghi FPEC:**
   ```c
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
   ```
   - `while ((FLASH->SR & FLASH_SR_BSY) != 0) { }` (`L183`, `L192`): Polling bit `BSY` trong `FLASH->SR` hoàn toàn trên bus SRAM, không chạm bus Flash.
   - `FLASH->CR |= FLASH_CR_PG;` (`L186`) và `*(__IO uint16_t*)Address = Data;` (`L189`): Kích hoạt mạch nạp điện áp cao (~12V) chuyển bit `1` thành `0` trong ô nhớ Floating-Gate (~50µs), sau đó xóa cờ lỗi nếu có (`L195-L199`) và tắt bit `PG` qua `FLASH->CR &= ~FLASH_CR_PG;` (`L202`).

4. **Ví Dụ Tiến Trình Ghi 32 Bytes Qua 4 Nhịp 10ms (`chunkSize` bằng `8` bytes):**
   - Nhịp 1 (`t = 10ms`): ghi Chunk 1 (Bytes `0..7`), `Fls_Global.remainingBytes` còn `24`.
   - Nhịp 2 (`t = 20ms`): ghi Chunk 2 (Bytes `8..15`), `Fls_Global.remainingBytes` còn `16`.
   - Nhịp 3 (`t = 30ms`): ghi Chunk 3 (Bytes `16..23`), `Fls_Global.remainingBytes` còn `8`.
   - Nhịp 4 (`t = 40ms`): ghi Chunk 4 (Bytes `24..31`), `Fls_Global.remainingBytes` về `0` $\rightarrow$ đặt `MEMIF_IDLE` / `MEMIF_JOB_OK` và gọi `Fee_JobEndNotification()`.

### 4.4 Cơ Chế Giả Lập Flash EEPROM (Fee: Virtual Sectors, Wear Leveling, Garbage Collection)

Bộ nhớ Flash có 2 nhược điểm vật lý cố hữu:
1. **Phải xóa toàn bộ Sector** lớn (ví dụ: 4KB - 64KB) trước khi ghi.
2. **Tuổi thọ xóa/ghi có giới hạn** (khoảng 10.000 đến 100.000 lần Erase Cycles); việc xóa/ghi lặp lại vào một sector cố định sẽ gây suy giảm tuổi thọ (wear-out) cục bộ.

Module **`Fee`** giải quyết vấn đề này bằng lớp trừu tượng giả lập EEPROM trên Flash — là một lớp phần mềm thông minh bọc bên trên Flash Driver (`Fls`) để tạo cảm giác cho các tầng trên (`NvM`, `DEM`, `SWC`) như đang làm việc với EEPROM thật *(phần cứng vẫn là Flash phải xóa cả Sector, nhưng `Fee` tự xoay xở ghi nối tiếp + trỏ địa chỉ mới nhất để tầng trên đọc/ghi từng block thoải mái)*:
* **Virtual Sectors:** Chia Flash thành ít nhất 2 Sector ảo (*Sector 1* và *Sector 2*).
* **Chunk Allocation:** Khi ứng dụng cập nhật một biến Odometer (12 byte), Fee không xóa Flash. Nó ghi nối tiếp block 12 byte này vào vùng trống (*Appended Chunks*) ngay dưới block cũ, đồng thời đánh dấu block cũ là không còn hiệu lực (Invalidated).
* **Garbage Collection (Thu gom rác):** Khi Sector 1 gần đầy, Fee tự động kích hoạt tiến trình sao chép các bản dữ liệu *mới nhất và hợp lệ* từ Sector 1 sang Sector 2. Sau khi sao chép xong an toàn, nó mới xóa trắng hoàn toàn Sector 1 để tái sử dụng.
* Cơ chế này luân phiên sử dụng toàn bộ dung lượng Flash, dàn đều số lần Erase lên khắp bề mặt vật lý, thuật ngữ này gọi là **Wear Leveling**. Tuổi thọ bộ nhớ có thể tăng từ 10.000 lên hàng trăm ngàn vòng đời.

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│     CƠ CHẾ GIẢ LẬP EEPROM TRÊN FLASH: QUẢN LÝ VIRTUAL SECTOR & THU GOM RÁC (GARBAGE COLLECTION)   │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   TRƯỚC KHI THU GOM RÁC (GARBAGE COLLECTION):                                                    │
│                                                                                                  │
│   VIRTUAL SECTOR 1 [TRẠNG THÁI: ACTIVE - ĐÃ ĐẦY 100%]                                            │
│   ┌────────────────┬────────────────┬────────────────┬───────────────────────────┐               │
│   │ Chunk 1 (Cũ)   │ Chunk 2 (Cũ)   │ Chunk 1 (Mới)  │ Dữ liệu khác...           │               │
│   │ ODO = 10,000km │ ODO = 10,005km │ ODO = 10,020km │ (Configs, DTCs...)        │               │
│   │ [RÁC / INVALID]│ [RÁC / INVALID]│ [HỢP LỆ/VALID] │ [HỢP LỆ/VALID]            │               │
│   └────────────────┴────────────────┴───────┬────────┴─────────────┬─────────────┘               │
│                                             │                      │                             │
│   VIRTUAL SECTOR 2 [TRẠNG THÁI: ERASED]     │                      │                             │
│   ┌─────────────────────────────────────────┼──────────────────────┼─────────────┐               │
│   │ VÙNG BỘ NHỚ TRỐNG (0xFF...FF)           │                      │             │               │
│   └─────────────────────────────────────────┼──────────────────────┼─────────────┘               │
│                                             │                      │                             │
│ ────────────────────────────────────────────┼──────────────────────┼──────────────────────────── │
│   TIẾN TRÌNH THU GOM RÁC & HOÁN ĐỔI (GARBAGE COLLECTION & SWAPPING):                             │
│   1. Fee duyệt qua Virtual Sector 1, lọc bỏ toàn bộ các Chunk đã bị vô hiệu hóa (Rác).           │
│   2. Chỉ sao chép các Chunk hợp lệ mới nhất (Valid Chunks) sang Virtual Sector 2.                │
│                                             │                      │                             │
│                                             ▼                      ▼                             │
│   VIRTUAL SECTOR 2 [CHUYỂN THÀNH: ACTIVE]                                                        │
│   ┌────────────────────────────────┬───────────────────────────────┬─────────────┐               │
│   │ Chunk 1 (Mới): ODO = 10,020km  │ Dữ liệu khác... (Hợp lệ)      │ Vùng Trống  │               │
│   │ [HỢP LỆ / VALID]               │ [HỢP LỆ / VALID]              │ (Sẵn sàng)  │               │
│   └────────────────────────────────┴───────────────────────────────┴─────────────┘               │
│                                                                                                  │
│   3. Virtual Sector 1 được Fls_Erase() xóa trắng toàn bộ -> Chuyển về trạng thái ERASED.         │
│   VIRTUAL SECTOR 1 [CHUYỂN THÀNH: ERASED (0xFF...FF)] -> Sẵn sàng cho chu kỳ gom rác tiếp theo. │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

## 5. Module DEM (Diagnostic Event Manager) & Cấu Trúc Quản Lý Mã Lỗi DTC

> 🔧 **Source code đối chiếu tại repo:**  
> - Core Engine: [`as/com/as.infrastructure/diagnostic/Dem/Dem.c`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c)  
> - BSW Interface: [`as/com/as.infrastructure/include/Dem.h`](../../as/com/as.infrastructure/include/Dem.h) & [`Dem_Types.h`](../../as/com/as.infrastructure/include/Dem_Types.h)  
> - Generated Configuration: [`as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c), [`Dem_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h), [`Dem_IntErrId.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_IntErrId.h), [`Dem_IntEvtId.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_IntEvtId.h)  
> - Cấu hình ARXML: [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L1069-L1163`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L1069-L1163)

---

### 5.1 Tổng Quan Kiến Trúc 5 Phân Hệ Cốt Lõi Của Module DEM

Trong kiến trúc AUTOSAR Classic, **DEM (Diagnostic Event Manager)** là phân hệ lõi quản lý sự kiện chẩn đoán trên xe (On-Board Diagnostics Core). DEM chịu trách nhiệm tiếp nhận toàn bộ các báo cáo lỗi từ các khối phần mềm ứng dụng (Application SWC) và các module BSW, thực hiện thuật toán lọc rung (Debouncing), đánh giá vòng đời lỗi (Qualification), thu thập dữ liệu ngữ cảnh (Freeze Frame / Extended Data), đồng bộ dữ liệu vào bộ nhớ Flash qua ngăn xếp **NvM (Non-Volatile Memory)** và cung cấp giao diện chuẩn hóa cho **DCM (Diagnostic Communication Manager)** phục vụ các dịch vụ UDS ISO 14229 (đặc biệt là SID 0x19 Read DTC Information và SID 0x14 Clear Diagnostic Information).

```
┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐
│                                          KIẾN TRÚC TỔNG THỂ PHÂN HỆ NỘI BỘ DEM                                          │
│                                                                                                                         │
│  ┌───────────────────────────────┐                             ┌─────────────────────────────────────────────────────┐  │
│  │   Application SWC / BSW       │                             │        Diagnostic Tester (Thiết Bị Chẩn Đoán)       │  │
│  │  (Airbag, BMS, PduR, Fls...)  │                             └──────────────────────────┬──────────────────────────┘  │
│  └──────────────┬────────────────┘                                                        │ ISO 14229 UDS Request       │
│                 │ Rte_Call / Dem_SetEventStatus()                                         ▼ (CAN 0x731)                 │
│                 ▼                                              ┌─────────────────────────────────────────────────────┐  │
│  ┌──────────────────────────────────────────────────────────┐  │ DCM (Diagnostic Communication Manager)              │  │
│  │ 1. Event Pre-Debouncing (Lọc Rung Lỗi)                   │  │  • SID 0x19: DspUdsReadDtcInformation()             │  │
│  │    • Counter-based (-128 .. +127, StepUp / StepDown)     │  │  • SID 0x14: DspUdsClearDiagnosticInformation()     │  │
│  │    • Time-based (Lỗi tồn tại liên tục t ms)              │  └──────────┬──────────────────────────▲───────────────┘  │
│  └──────────────┬───────────────────────────────────────────┘             │                          │                  │
│                 │ Trạng thái lọc đạt ngưỡng (FDC = 127)                   │ Dem_SetDTCFilter()       │ Positive/Negative│
│                 ▼                                                         │ Dem_GetNextFilteredDTC() │ Response         │
│  ┌──────────────────────────────────────────────────────────┐             │ Dem_ClearDTC()           │ (CAN 0x739)      │
│  │ 2. Event Evaluation & DTC Status Byte Management         │◄────────────┘                          │                  │
│  │    • Quản lý 8-bit DTC Status Byte (ISO 14229-1)         │────────────────────────────────────────┘                  │
│  │    • Chuyển cờ: testFailed, pendingDTC, confirmedDTC...  │                                                           │
│  └──────────────┬───────────────────────────────────────────┘                                                           │
│                 │                                                                                                       │
│         ┌───────┴────────────────────────────────┐                                                                      │
│         ▼                                        ▼                                                                      │
│  ┌─────────────────────────────────┐   ┌─────────────────────────────────────────────────────────────────────────────┐  │
│  │ 3. Snapshot & Extended Data     │   │ 4. Event Memory Engine (Quản Trị Bộ Nhớ Lỗi)                                │  │
│  │    • Freeze Frame (DID/PID)     │   │    • eventStatusBuffer[12] (Primary Event Status RAM)                       │  │
│  │    • Extended Data (Odometer...)│──►│    • priMemFreezeFrameBuffer[5] (Freeze Frame RAM Slots)                    │  │
│  │    • Callback lấy dữ liệu SWC   │   │    • priMemAgingBuffer[1] (Aging / Healing Records)                         │  │
│  └─────────────────────────────────┘   └─────────────────────────────────────┬───────────────────────────────────────┘  │
│                                                                              │                                          │
│                                                                              │ Chu kỳ Dem_MainFunction() / FFIsModified │
│                                                                              ▼                                          │
│  ┌───────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐  │
│  │ 5. Persistent Storage Integration (Giao Tiếp NvM Xuống Flash Vật Lý)                                              │  │
│  │    • writeNvmMirror() -> NvM_WriteBlock(FreezeFrameBlockId[i], FreezeFrameMirrorBuffer[i])                        │  │
│  │    • NvM Manager -> MemIf -> Fee/Ea -> Fls/Eep Driver -> CHIP FLASH / EEPROM VẬT LÝ                              │  │
│  └───────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘
```

> 💡 **Bản chất kiến trúc: DEM là điểm hội tụ của 2 Luồng Thực Thi Độc Lập (2 Execution Flows):**
> 
> Nhìn vào sơ đồ trên, kiến trúc chẩn đoán trong ECU thực chất gồm 2 luồng nghiệp vụ tách biệt hoàn toàn nhưng hội tụ tại **Module DEM**:
> 
> 1. **Flow 1: On-Board Event Logging (Ghi nhận lỗi nội tại khi xe đang chạy trên đường):**
>    - **Nguồn phát động:** Từ cảm biến / Application SWC (ví dụ: Túi khí Airbag, Pin BMS, Phanh ABS) hoặc các module BSW (như CanNm, Fls) khi phát hiện sự cố bất thường.
>    - **Đích đến:** Đi qua RTE $\rightarrow$ DEM (chạy Debounce lọc rung $\rightarrow$ Cập nhật cờ máy trạng thái DTC $\rightarrow$ Chụp ảnh Freeze Frame DID & Odometer) $\rightarrow$ Ngăn xếp NvM $\rightarrow$ Lưu trữ vĩnh viễn vào **Flash on-chip** (để tắt máy không bị mất vết).
>    - **Phạm vi chi tiết:** Ứng với **GIAI ĐOẠN 1, GIAI ĐOẠN 2 và GIAI ĐOẠN 3** trong chu trình thực thi tại [Mục 5.5](#55-chu-trình-thực-thi-function-call-function-chi-tiết-trong-codebase).
> 
> 2. **Flow 2: Off-Board Diagnostic Interrogation (Truy vấn / Xóa lỗi từ thiết bị Tester bên ngoài):**
>    - **Nguồn phát động:** Từ thiết bị chẩn đoán ngoại vi (Diagnostic Tester kết nối qua cổng OBD-II) gửi bản tin CAN mang dịch vụ UDS ISO 14229.
>    - **Đích đến:** Khung tin CAN đi qua CanIf $\rightarrow$ CanTp $\rightarrow$ PduR $\rightarrow$ DCM (DSL tiếp nhận $\rightarrow$ DSD thẩm tra quyền $\rightarrow$ DSP xử lý nghiệp vụ). **Tầng DSP** gọi trực tiếp tập API của DEM ([`Dem_SetDTCFilter`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2889), [`Dem_GetNextFilteredDTC`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L3006), [`Dem_ClearDTC`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L3053)) để trích xuất danh sách DTC/Freeze Frame từ RAM/NvM hoặc xóa lịch sử lỗi, rồi đóng gói phản hồi UDS Positive Response (`0x59` / `0x54`) gửi về Tester.
>    - **Phạm vi chi tiết:** Ứng với **GIAI ĐOẠN 4** trong chu trình thực thi tại [Mục 5.5](#55-chu-trình-thực-thi-function-call-function-chi-tiết-trong-codebase).
>
> **Phân định ranh giới trách nhiệm giữa DEM và DCM (DSP):**
> - **DEM:** Quản lý vòng đời sự kiện lỗi (Debounce, Status Byte, Snapshot/Extended Data) và đồng bộ lưu trữ không bay hơi (Flash qua NvM).
> - **DCM (tầng DSP):** Tiếp nhận và phân giải UDS Service từ giao diện chẩn đoán bên ngoài; khi xử lý `0x19` (ReadDTC) hoặc `0x14` (ClearDTC), DSP truy vấn trực tiếp DEM qua API chuẩn để lấy hoặc xóa dữ liệu DTC trước khi trả phản hồi ra bus CAN.

1. **Khối 1: Event Pre-Debouncing (Lọc Rung Trạng Thái Lỗi):**
   - Đảm nhiệm lọc các dao động nhiễu vật lý (chập chờn dây tín hiệu, sụt áp tạm thời).
   - Duy trì biến đếm `faultDetectionCounter` (-128 đến +127). Chỉ khi vượt ngưỡng `DEBOUNCE_FDC_TEST_FAILED (127)`, lỗi mới được coi là đủ tiêu chuẩn để chuyển trạng thái sang Qualification.
2. **Khối 2: Event Evaluation & DTC Status Byte Management (Quản Lý Máy Trạng Thái Byte Lỗi):**
   - Vận hành máy trạng thái 8-bit theo ISO 14229-1 (gồm 8 cờ bit: `testFailed`, `pendingDTC`, `confirmedDTC`, v.v.).
   - Xử lý các chu kỳ vận hành của xe: `OperationCycle` (Ignition ON/OFF) và chu kỳ phục hồi `HealingCycle`.
3. **Khối 3: Freeze Frame & Extended Data Acquisition (Thu Thập Ảnh Nhanh & Dữ Liệu Mở Rộng):**
   - Ngay khi cờ lỗi chuyển sang xác nhận (`confirmedDTC` bằng `1`), DEM tự động kích hoạt cơ chế thu thập dữ liệu:
     * Chụp **Freeze Frame Snapshot**: Quét danh sách DID/PID cấu hình trong `AirbagFreezeFrameClass`, gọi callback SWC đọc các giá trị cảm biến thời gian thực (điện áp bình, vận tốc, nhiệt độ).
     * Thu thập **Extended Data**: Gọi callback cấu hình `Dem_CallbackGetExtDataRecord_ExtendedDataRecordClass_Odometer()` đọc số km hành trình (Odometer 4 bytes).
4. **Khối 4: Event Memory Engine (Quản Trị Bộ Nhớ Lỗi Trên RAM):**
   - Quản trị mảng trạng thái tĩnh định cỡ sẵn: `eventStatusBuffer[]`, `priMemFreezeFrameBuffer[]`, `priMemAgingBuffer[]`.
   - Cơ chế thay thế theo mức ưu tiên (Displacement Algorithm) khi bộ nhớ đầy (`lookupFreezeFrameForDisplacement`).
5. **Khối 5: Persistent Storage Integration & Diagnostic Communication (Giao Tiếp NvM & DCM):**
   - Tự động phát hiện cờ sửa đổi `FFIsModified = TRUE` để gọi `writeNvmMirror()` $\rightarrow$ nạp vào hàng đợi `NvM_WriteBlock()` ghi xuống Flash vật lý.
   - Cung cấp toàn bộ hệ thống API phục vụ DCM: `Dem_SetDTCFilter()`, `Dem_GetNumberOfFilteredDtc()`, `Dem_GetNextFilteredDTC()`, `Dem_ClearDTC()`.

---

### 5.2 Cấu Trúc Mã Lỗi DTC 3-Byte & Máy Trạng Thái Byte Trạng Thái 8-Bit (DTC Status Byte)

Một mã lỗi **DTC (Diagnostic Trouble Code)** trong AUTOSAR gồm đúng **3 bytes (24 bits)**, định dạng phổ biến nhất theo ISO 15031-6:

```
+-----------------------------------+-----------------------------------+-----------------------------------+
|     Byte 1 (High Byte): Category  |     Byte 2 (Middle Byte): Subsys  |     Byte 3 (Low Byte): Fault Type |
+-----------------------------------+-----------------------------------+-----------------------------------+
```

* **Byte 1 & 2:** Xác định phân hệ bị lỗi:
  * **`Pxxxx` (Powertrain):** Động cơ, Hộp số, Pin BMS.
  * **`Cxxxx` (Chassis):** Khung gầm, Phanh ABS, Trợ lực lái EPS.
  * **`Bxxxx` (Body):** Thân xe, Cửa, Đèn, Túi khí (ví dụ: `0x180001` - Airbag).
  * **`Uxxxx` (Network):** Lỗi giao tiếp mạng bus CAN/LIN/Ethernet/FlexRay.
* **Byte 3 (FTB - Fault Type Byte):** Loại lỗi cụ thể:
  * `0x11`: Ngắn mạch lên nguồn dương (*Short to Battery*).
  * `0x12`: Ngắn mạch xuống mass (*Short to Ground*).
  * `0x13`: Hở mạch (*Open Circuit*).
  * `0x29`: Tín hiệu không hợp lệ (*Signal Invalid*).

Mỗi mã lỗi trong ECU luôn đi kèm một **Byte Trạng Thái (Status Byte 8-bit)** phản ánh toàn diện vòng đời của lỗi (định nghĩa macro bitmask tại [`Dem_Types.h: L270-L277`](../../as/com/as.infrastructure/include/Dem_Types.h#L270-L277)):

| Bit | Macro Trong Code (`Dem_Types.h`) & Tên ISO | Giá Trị `1` | Giá Trị `0` | Điều Kiện Chuyển Đổi Trạng Thái |
|:---:|---|---|---|---|
| **Bit 0** | `DEM_TEST_FAILED` (`testFailed`) | Lỗi đang xuất hiện ở chu kỳ kiểm tra gần nhất. | Lần kiểm tra gần nhất không có lỗi. | Đặt lên `1` khi thuật toán debounce báo `DEM_EVENT_STATUS_FAILED`. Về `0` khi báo `DEM_EVENT_STATUS_PASSED`. |
| **Bit 1** | `DEM_TEST_FAILED_THIS_OPERATION_CYCLE` (`testFailedThisOperationCycle`) | Đã từng xuất hiện lỗi ít nhất 1 lần trong chu kỳ nổ máy hiện tại. | Chưa từng bị lỗi trong chu kỳ nổ máy này. | Đặt lên `1` cùng lúc với Bit 0 lần đầu tiên trong chu kỳ. Chỉ được reset về `0` khi bắt đầu chu kỳ nổ máy mới (`DEM_CYCLE_STATE_START`). |
| **Bit 2** | `DEM_PENDING_DTC` (`pendingDTC`) | Lỗi xuất hiện tạm thời nhưng chưa đủ lâu để xác nhận (chờ Debounce). | Không có lỗi chờ xác nhận. | Đặt lên `1` khi Bit 0 lên `1` trong chu kỳ hiện tại. Được giải phóng khi hoàn tất chu kỳ nổ máy mà không tái xuất hiện lỗi. |
| **Bit 3** | `DEM_CONFIRMED_DTC` (`confirmedDTC`) | **Lỗi đã được xác nhận chính thức** (ghi đè vào Flash/EEPROM). | Lỗi chưa được xác nhận hoặc đã bị xóa. | Đặt lên `1` khi số chu kỳ lỗi vượt ngưỡng xác nhận (`ConfirmationCycleCounterThreshold`). Kích hoạt ghi Freeze Frame xuống NvM! |
| **Bit 4** | `DEM_TEST_NOT_COMPLETED_SINCE_LAST_CLEAR` (`testNotCompletedSinceLastClear`) | Kể từ lần xóa lỗi gần nhất, thuật toán kiểm tra lỗi chưa hoàn tất chạy. | Thuật toán kiểm tra đã chạy xong ít nhất 1 lần. | Đặt lên `1` ngay sau khi Tester gửi lệnh UDS SID 0x14 (Clear DTC). Về `0` ngay khi monitor function chạy xong 1 chu kỳ kiểm tra. |
| **Bit 5** | `DEM_TEST_FAILED_SINCE_LAST_CLEAR` (`testFailedSinceLastClear`) | Kể từ lần xóa lỗi gần nhất, đã có ít nhất 1 lần phát hiện lỗi. | Chưa từng phát hiện lỗi từ khi xóa. | Đặt lên `1` khi Bit 0 nhảy lên `1` kể từ sau lệnh UDS 0x14. Chỉ bị xóa về `0` bằng lệnh Clear DTC. |
| **Bit 6** | `DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE` (`testNotCompletedThisOperationCycle`) | Trong chu kỳ nổ máy này, thuật toán kiểm tra lỗi chưa hoàn tất chạy. | Thuật toán đã hoàn tất kiểm tra trong chu kỳ này. | Tự động đặt lên `1` mỗi khi bắt đầu một Operation Cycle mới. Về `0` khi monitor chạy xong bài test. |
| **Bit 7** | `DEM_WARNING_INDICATOR_REQUESTED` (`warningIndicatorRequested`) | Yêu cầu bật đèn cảnh báo lỗi trên đồng hồ taplo (**đèn Check Engine / MIL ON**). | Không yêu cầu bật đèn cảnh báo. | Đặt lên `1` khi lỗi đạt tiêu chí an toàn nghiêm trọng, kích hoạt đèn cảnh báo (MIL / Airbag Warning Lamp) trên bảng đồng hồ. |

#### 5.2.1 Cơ Chế Chu Kỳ Vận Hành (Operation Cycle) & Vòng Đời Tự Phục Hồi (Fault Healing)

Trong tiêu chuẩn AUTOSAR DEM, sự kiện chẩn đoán (Diagnostic Event) không hoạt động độc lập mà chịu sự kiểm soát nghiêm ngặt của **Chu Kỳ Vận Hành (Operation Cycle)** và **Chu Kỳ Phục Hồi (Healing Cycle)**:

1. **Rào Chắn Kiểm Soát Chu Kỳ (Operation Cycle Gatekeeper):**
   - Mọi sự kiện đều được gán với một chu kỳ xác định qua tham số cấu hình `.OperationCycleRef` bằng `DEM_IGNITION` ([`Dem_Cfg.c: L80`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L80)).
   - **Vị trí kiểm tra mã nguồn** ([`Dem.c: L1959-L1986`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L1959-L1986)):
     ```c
			if (operationCycleStateList[eventParam->EventClass->OperationCycleRef] == DEM_CYCLE_STATE_START) {
				if ((!((disableDtcStorage.storageDisabled) && (checkDtcGroup(disableDtcStorage.dtcGroup, eventParam)) && (checkDtcKind(disableDtcStorage.dtcKind, eventParam)))))  {
					lookupEventStatusRec(eventParam->EventID, &eventStatusBeforeUpdate);
					bFirstFail = (NULL == eventStatusBeforeUpdate) || !(eventStatusBeforeUpdate->eventStatusExtended & DEM_TEST_FAILED_SINCE_LAST_CLEAR);
					updateEventStatusRec(eventParam, eventStatus, TRUE, &eventStatusLocal);
					if (eventStatusLocal.errorStatusChanged) {
						storeEventEvtMem(eventParam, &eventStatusLocal); /** @req DEM184 */
						if (eventStatusLocal.eventStatusExtended & DEM_TEST_FAILED) {
							storeExtendedData(eventParam, bFirstFail);
						}

						if ((eventStatusTemp == DEM_EVENT_STATUS_PREFAILED)
								|| (eventStatusLocal.eventStatusExtended & DEM_TEST_FAILED)){
							getFreezeFrameData(eventParam, &freezeFrameLocal,eventStatus,&eventStatusLocal);
							if (freezeFrameLocal.eventId != DEM_EVENT_ID_NULL) {
								storeFreezeFrameDataEvtMem(eventParam, &freezeFrameLocal); /** @req DEM190 */
							}
						}
						else{
							// do nothing
						}
					}
				}
			}
			else {
				// Operation cycle not started
				returnCode = E_NOT_OK;
			}
     ```
   - **Hậu quả nếu vi phạm:** Nếu chu kỳ chưa ở trạng thái `DEM_CYCLE_STATE_START`, hàm lập tức trả về `E_NOT_OK` và âm thầm vứt bỏ sự kiện (Silently Dropped). Toàn bộ chu trình Pre-debounce, chuyển cờ DTC Status Byte, gom Freeze Frame và ghi Flash NvM bị đình chỉ 100%.

2. **Tác Động Trực Tiếp Của Operation Cycle Lên Máy Trạng Thái DTC Status Byte:**
   Khi phân hệ quản lý chế độ (BswM/EcuM trên xe thật, hoặc harness test) gọi [`Dem_SetOperationCycleState(operationCycleId, cycleState)`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2772):
   - **Pha Bắt Đầu Chu Kỳ (`DEM_CYCLE_STATE_START`):**
     Hàm [`setOperationCycleState()`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2317-L2326) quét mảng `eventStatusBuffer[]`:
     * **Reset Bit 1:** xóa bit `DEM_TEST_FAILED_THIS_OPERATION_CYCLE` trong `eventStatusExtended` bằng phép `&=` với `~DEM_TEST_FAILED_THIS_OPERATION_CYCLE` (Xóa cờ lỗi của chu kỳ cũ để chuẩn bị ghi nhận chu kỳ mới).
     * **Đặt Bit 6:** dựng bit `DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE` trong `eventStatusExtended` bằng phép `|=` với `DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE` (Đánh dấu thuật toán kiểm tra lỗi chưa hoàn tất trong chu kỳ này).
   - **Pha Kết Thúc Chu Kỳ (`DEM_CYCLE_STATE_END`):**
     Hàm [`setOperationCycleState()`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2328-L2339) quét mảng:
     * Nếu sự kiện không bị lỗi (`!DEM_TEST_FAILED_THIS_OPERATION_CYCLE`) và bài kiểm tra đã hoàn tất (`!DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE`):
       ──► Tự động **xóa Bit 2:** xóa bit `DEM_PENDING_DTC` trong `eventStatusExtended` bằng phép `&=` với `~DEM_PENDING_DTC` ([`@req DEM379.PendingClear`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2334)) và gọi `storeEventEvtMem()` đồng bộ vào RAM.

3. **Cơ Chế Tự Phục Hồi Lỗi (Fault Healing) & Xóa Đèn Cảnh Báo:**
   - Cấu hình trong [`Dem_Cfg.c: L80-L84`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L80-L84):
     `.HealingAllowed` (`FALSE`/`TRUE`), `.HealingCycleRef` (`DEM_IGNITION`), `.HealingCycleCounter` (`8`).
   - Khi SWC phát hiện trạng thái vật lý trở lại bình thường và báo `DEM_EVENT_STATUS_PASSED`:
     * Bit 0 `testFailed` lập tức bị kéo về `0`.
     * Biến đếm lọc rung Debounce giảm ngược về `-128` (`DEBOUNCE_FDC_TEST_PASSED`).
     * Tuy nhiên, các cờ `confirmedDTC` (Bit 3) và `warningIndicatorRequested` (Bit 7 - Đèn taplo) **chưa bị xóa ngay**.
     * Hàm [`handleAging()`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2214-L2286) theo dõi số chu kỳ nổ máy liên tiếp không xuất hiện lỗi:
       Khi `agingCounter >= HealingCycleCounter` (đạt đủ 8 chu kỳ nổ máy không lỗi):
       ──► Xóa cờ Bit 7: xóa bit `DEM_WARNING_INDICATOR_REQUESTED` trong `eventStatusExtended` bằng phép `&=` với `~DEM_WARNING_INDICATOR_REQUESTED` (Tắt đèn cảnh báo taplo!).
       ──► Xóa cờ Bit 3: xóa bit `DEM_CONFIRMED_DTC` trong `eventStatusExtended` bằng phép `&=` với `~DEM_CONFIRMED_DTC`.
       ──► Đặt `AgingIsModified = TRUE;` kích hoạt `Dem_MainFunction()` ghi đè dữ liệu mới vào Flash NvM để hoàn tất chu trình tự lành lỗi.

4. **Phân Định Trách Nhiệm Kiến Trúc:**
   - **Xe thương mại (Production ECU):** `Dem_SetOperationCycleState()` do module `BswM` (BSW Mode Manager) hoặc `EcuM` (ECU State Manager) kích hoạt dựa trên chân ngắt điện thế Ignition KL15 (Terminal 15). SWC tuyệt đối không được gọi API này.
   - **Môi trường Test / Nghiên cứu (`ascore`):** Do không có ổ khóa điện KL15 vật lý, tác vụ kiểm thử `Dem_Test()` trong `nvm_test.c` chủ động gọi hàm này để kích hoạt máy trạng thái chu kỳ của DEM.

---

### 5.3 Thuật Toán Lọc Rung Lỗi Debounce (Counter-Based vs Time-Based)

Để tránh báo lỗi giả do nhiễu điện từ đột biến, DEM cung cấp 2 thuật toán lọc, được định nghĩa trong cấu hình BSW:

1. **Counter-Based Debouncing (Bộ đếm bước):**
   - Duy trì một biến đếm có dấu `faultDetectionCounter` (-128 đến +127).
   - Khi phát hiện lỗi $\rightarrow$ Tăng biến đếm thêm `+CountInStepSize` (ví dụ: +2).
   - Khi không có lỗi $\rightarrow$ Giảm biến đếm `-CountOutStepSize` (ví dụ: -1).
   - Hỗ trợ cơ chế nhảy vọt (`JumpUp`, `JumpDown`) khi trạng thái đảo chiều.
   - Khi biến đếm chạm ngưỡng **`DEBOUNCE_FDC_TEST_FAILED` (+127)** $\rightarrow$ DEM chính thức xác nhận lỗi (`confirmedDTC` bằng `1`).
2. **Time-Based Debouncing (Bộ đếm thời gian):**
   - Lỗi phải tồn tại liên tục trong một khoảng thời gian cố định (ví dụ: liên tục 500 ms) mới xác nhận lỗi.

> 📁 **Mã nguồn BSW DEM thực tế trong codebase:** [`as/com/as.infrastructure/diagnostic/Dem/Dem.c: L494-L557`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L494-L557)  
> Hàm [`preDebounceCounterBased()`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L494) sử dụng cấu trúc `Dem_PreDebounceCounterBasedType` (`CountInStepSize`, `CountOutStepSize`, `JumpUp`, `JumpDown`) và 2 mốc chặn chuẩn công nghiệp:  
> `#define DEBOUNCE_FDC_TEST_FAILED 127` & `#define DEBOUNCE_FDC_TEST_PASSED -128`.

```c
static Dem_EventStatusType preDebounceCounterBased(Dem_EventStatusType reportedStatus, EventStatusRecType* statusRecord) {
	Dem_EventStatusType returnCode;
	const Dem_PreDebounceCounterBasedType* pdVars = statusRecord->eventParamRef->EventClass->PreDebounceAlgorithmClass->PreDebounceAlgorithm.PreDebounceCounterBased;

	switch (reportedStatus) {
	case DEM_EVENT_STATUS_PREFAILED:
		if (statusRecord->faultDetectionCounter < DEBOUNCE_FDC_TEST_FAILED) {
			if ((pdVars->JumpUp) && (statusRecord->faultDetectionCounter < 0)) {
				statusRecord->faultDetectionCounter = 0;
			} else {
				if (((sint16)statusRecord->faultDetectionCounter + (sint8)pdVars->CountInStepSize) < DEBOUNCE_FDC_TEST_FAILED) {
					statusRecord->faultDetectionCounter += (sint8)pdVars->CountInStepSize;
				} else {
					statusRecord->faultDetectionCounter = DEBOUNCE_FDC_TEST_FAILED;
				}
			}
		}
		break;

	case DEM_EVENT_STATUS_PREPASSED:
		if (statusRecord->faultDetectionCounter > DEBOUNCE_FDC_TEST_PASSED) {
			if ((pdVars->JumpDown) && (statusRecord->faultDetectionCounter > 0)) {
				statusRecord->faultDetectionCounter = 0;
			} else {
				if (((sint16)statusRecord->faultDetectionCounter - (sint8)pdVars->CountOutStepSize) > DEBOUNCE_FDC_TEST_PASSED) {
					statusRecord->faultDetectionCounter -= (sint8)pdVars->CountOutStepSize;
				} else {
					statusRecord->faultDetectionCounter = DEBOUNCE_FDC_TEST_PASSED;
				}
			}
		}
		break;

	case DEM_EVENT_STATUS_FAILED:
		statusRecord->faultDetectionCounter = DEBOUNCE_FDC_TEST_FAILED; /** @req DEM091.CounterFailed */
		break;

	case DEM_EVENT_STATUS_PASSED:
		statusRecord->faultDetectionCounter = DEBOUNCE_FDC_TEST_PASSED; /** @req DEM091.CounterPassed */
		break;

	default:
		DET_REPORTERROR(MODULE_ID_DEM, 0, DEM_PREDEBOUNCE_COUNTER_BASED_ID, DEM_E_PARAM_DATA);
		break;

	}

	switch (statusRecord->faultDetectionCounter) {
	case DEBOUNCE_FDC_TEST_FAILED:
		returnCode = DEM_EVENT_STATUS_FAILED;
		break;

	case DEBOUNCE_FDC_TEST_PASSED:
		returnCode = DEM_EVENT_STATUS_PASSED;
		break;

	default:
		returnCode = reportedStatus;
		break;
	}

	statusRecord->maxFaultDetectionCounter = MAX(statusRecord->maxFaultDetectionCounter, statusRecord->faultDetectionCounter);
	return returnCode;
}
```

---

### 5.4 Khung Dữ Liệu Đóng Băng (Freeze Frame Snapshot) & Extended Data Records

1. **Freeze Frame (Snapshot Data):**
   - Ngay tại thời điểm mã lỗi được xác nhận (`confirmedDTC` bằng `1`), DEM lập tức chụp lại toàn bộ bức ảnh tham số vận hành của xe tại đúng thời điểm xảy ra sự cố (Tốc độ xe, Điện áp ắc quy, Nhiệt độ nước làm mát, Vị trí bàn đạp ga) và lưu vĩnh viễn vào Flash qua ngăn xếp NvM.
   - Trong codebase, cấu hình Freeze Frame được khai báo qua thẻ `<FreezeFrameClass>` gắn với `<FFIdClass>` (chứa DID/PID tương ứng). Khi ghi nhận lỗi, hàm [`getFreezeFrameData()`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L1010) gọi callback đọc dữ liệu từ Application SWC và nạp vào mảng RAM `priMemFreezeFrameBuffer[]`.
2. **Extended Data Records:**
   - Lưu trữ các bản ghi thống kê bổ trợ như: Số lần lỗi lặp lại (*Fault Occurrence Counter*), Số chu kỳ nổ máy kể từ lần lỗi cuối, hoặc chỉ số đồng hồ công-tơ-mét (*Odometer Record*).
   - Trong cấu hình dự án, thẻ `<ExtendedDataRecordClass>` khai báo `ExtendedDataRecordClass_Odometer` với kích thước 4 bytes và cơ chế cập nhật `VOLATILE`. Callback `Dem_CallbackGetExtDataRecord_ExtendedDataRecordClass_Odometer()` được gọi để lấy dữ liệu km trực tiếp từ SWC.

---

### 5.5 Chu Trình Thực Thi Function-Call-Function Chi Tiết Trong Codebase

> [!NOTE] **Căn Cứ Kỹ Thuật Lựa Chọn Ca Kiểm Thử & Ranh Giới Kiến Trúc:**
> - **Vì sao chọn `AIRBAG_FAILED` (qua `Dem_Test`)?** Trong cấu hình [`Dem_Cfg.c: L127-L252`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L127-L252), toàn bộ 11 sự kiện BSW nội bộ khác (như `FLS_E_ERASE_FAILED`, `NVM_E_INTEGRITY_FAILED`) đều để trống mã DTC (`.DTCClassRef` bằng `NULL`) và không có Freeze Frame (`.FreezeFrameClassRef` bằng `NULL`). `DEM_EVENT_ID_AIRBAG_FAILED` là **sự kiện duy nhất** có đủ mã DTC UDS (`0x180001`), chụp Snapshot DID `0xFFFF`, gom Odometer và ghi bền vững xuống Flash NvM.
> - **Ranh giới BSW chuẩn mực vs Bản test:** Toàn bộ **BSW DEM Core (Tầng 1 đến Tầng 5 & UDS DCM) là mã nguồn sản xuất thật 100%**. Yếu tố "test/mock" chỉ nằm ở bộ phát sự kiện mẫu ([`nvm_test.c: L212`](../../as/com/as.application/common/test/nvm_test.c#L212)) và các hàm stub dữ liệu xe ([`diag_app.c: L105-L134`](../../as/release/ascore/app/diag_app.c#L105-L134)) do hệ thống chạy mô phỏng trên kit thí nghiệm thay vì xe thương mại thật.

#### 5.5.0 Chu Trình Khởi Tạo & Biến Đổi Vùng Nhớ RAM Của DEM (Memory-Centric Initialization Flow)

Để giải quyết triệt để câu hỏi *"Dữ liệu trong `eventStatusBuffer[]` từ đâu ra mà `Dem_GetEventStatus()` có thể đọc được ngay tại Tầng 0?"*, toàn bộ chu trình khởi động của DEM tập trung xoay quanh **4 vùng nhớ RAM cốt lõi** (sắp xếp theo đúng dòng chảy dữ liệu từ Flash lên Runtime `1 -> 2/3 -> 4`):
1. `NvM_Block_DemFreezeFrame_DataGroup_RAM[]` / `FreezeFrameMirrorBuffer[]` ([`Dem_Cfg.c: L262-L269`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L262-L269)) & `NvM_Block_DemEvent_DataGroup_RAM` / `EventMirrorBuffer` ([`Dem_Cfg.h: L59`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h#L59), [`NvM_Cfg.c: L113`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.c#L113)): Vùng RAM Mirror trung gian giữa NvM và bộ nhớ Flash phi bốc hơi.
2. `priMemFreezeFrameBuffer[]` ([`Dem.c: L213`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L213)): Vùng đệm RAM nội bộ lưu snapshot Freeze Frame (các giá trị cảm biến DID/PID), liên kết với `priMemEventBuffer[]` qua khóa `eventId`.
3. `priMemEventBuffer[]` ([`Dem.c: L212`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L212)): Vùng đệm sơ cấp lưu trữ bản ghi sự kiện lỗi đã ghi nhận (`eventId`, `occurrence`, `eventStatusExtended`, `confirmationCounter`).
4. `eventStatusBuffer[]` ([`Dem.c: L199`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L199)): Máy trạng thái 8-bit DTC Status Byte và các bộ đếm lỗi của từng sự kiện phục vụ Runtime.

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: KHỞI TẠO & PHỤC HỒI 4 VÙNG NHỚ RAM DEM (PRE-OS -> STARTUP -> RUNTIME)      │
├──────────────────────────────┬───────────────────────────────────────────────────────────────────┤
│ TASK / CONTEXT (CALL #)      │ FLOW TỔNG QUAN & BIẾN ĐỔI 4 VÙNG NHỚ RAM DEM                      │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ Pre-OS (main -> EcuM_Init)   │ EcuM_AL_DriverInitOne() -> Dem_PreInit() (Dem.c:L2379)            │
│   [Pha 1 — Startup I]        │   ├─► Khóa operationCycleStateList[] = DEM_CYCLE_STATE_END        │
│                              │   └─► eventStatusBuffer[] = 0x50; demState = DEM_PREINITIALIZED   │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ SchM_Startup (Post-OS Init)  │ EcuM_AL_DriverInitTwo() -> NvM_ReadAll() (gài cờ NVM_READ_ALL)    │
│   [Pha 2a — Call #1]         │   └─► SchM_RunMemory() Call #1: ReadAllInit() quét BlockDescriptor│
│                              │                                                                   │
│ SchM_Startup (Polling Loop)  │ EcuM.c:L307-L323 lặp Schedule() + SchM_RunMemory() [Call #2..#N]: │
│   [Pha 2a — Call #2..#N]     │   └─► ReadAllMain -> MemIf_Read -> Fee_Read -> Fls_Read()         │
│                              │       kéo Flash lên Vùng 1 (FreezeFrameMirrorBuffer / EventMirror)│
│                              │                                                                   │
│ SchM_Startup (Sau ReadAll)   │ EcuM_AL_DriverInitThree() -> Dem_Init() (Dem.c:L2459)             │
│   [Pha 2b — Startup II]      │   ├─► copyNvmMirror() đổ Vùng 1 -> Vùng 2 & 3 (priMem*Buffer[])   │
│                              │   └─► mergeEventStatusRec() hòa nhập Vùng 4 -> DEM_INITIALIZED    │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TaskApp (1000ms Runtime)     │ Dem_Test() -> Dem_SetOperationCycleState(DEM_IGNITION, START)     │
│   [Pha 3 — Mở chu kỳ]        │   └─► setOperationCycleState() bật START, xóa Bit 1, dựng Bit 6 ✔ │
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi gọi hàm *Function-Call-Function* tinh gọn, tập trung theo dõi sự biến đổi trạng thái của các vùng nhớ RAM này từ lúc cấp nguồn vi điều khiển đến khi mở khóa chu kỳ nổ máy:

> 📁 **File tham chiếu trong luồng:** [`Dem.c`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c) | [`NvM.c`](../../as/com/as.infrastructure/memory/NvM/NvM.c) | [`NvM_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/NvM_Cfg.c) | [`MemIf.c`](../../as/com/as.infrastructure/memory/MemIf/MemIf.c) | [`Fee.c`](../../as/com/as.infrastructure/memory/Fee/Fee.c) | [`Fls.c`](../../as/com/as.infrastructure/arch/posix/mcal/Fls.c) | [`Dem_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c) | [`Dem_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h) | [`nvm_test.c`](../../as/com/as.application/common/test/nvm_test.c)

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  🌐 CHU TRÌNH BIẾN ĐỔI BỘ ĐỆM RAM DEM: TỪ KHỞI TẠO, PHỤC HỒI FLASH ĐẾN MỞ CHU KỲ VẬN HÀNH      │
│  [Trọng tâm: eventStatusBuffer[] | priMemFreezeFrameBuffer[] | NvM RAM Mirror]                 │
└────────────────────────────────────────────────────────────────────────────────────────────────┘

==================================================================================================
  PHA 1: CẤP PHÁT & THIẾT LẬP MẶC ĐỊNH BỘ ĐỆM RAM (Pre-OS - Dem_PreInit)
==================================================================================================

─── [CONTEXT: Pre-OS (main -> EcuM_Init -> EcuM_AL_DriverInitOne) | Khởi tạo RAM & khóa Cycle] ─

1. [CẤP PHÁT KHE CẮM & GÁN TRẠNG THÁI KHỞI THỦY]
   - Trong giai đoạn khởi động tiền hệ điều hành (`EcuM_AL_DriverInitOne`), hệ thống gọi:
   ──► Gọi: Dem_PreInit(); (Dem.c:L2379)
   - Tác động lên các vùng nhớ:
     * operationCycleStateList[i] = DEM_CYCLE_STATE_END; (Dem.c:L2393)
       ──► Thiết lập điều kiện bảo vệ ban đầu: Toàn bộ chu kỳ vận hành ở trạng thái kết thúc (END), DEM sẽ từ chối mọi sự kiện báo lỗi phát ra trước khi chu kỳ được kích hoạt (returnCode = E_NOT_OK).
     * eventStatusBuffer[DEM_MAX_NUMBER_EVENT] (Dem.c:L2397-L2406):
       - Ánh xạ sự kiện: eventId = DEM_EVENT_ID_AIRBAG_FAILED (2) (từ EventParameterList trong Dem_Cfg.c: L127).
       - Xóa trắng bộ đếm: faultDetectionCounter = 0; occurrence = 0; confirmationCounter = 0;
       - Thiết lập 8-bit DTC Status Byte mặc định:
         eventStatusExtended = DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE | DEM_TEST_NOT_COMPLETED_SINCE_LAST_CLEAR;
         👉 Giá trị khởi thủy là 0x50 (0b01010000 theo ISO 14229-1: Bit 4 = 1, Bit 6 = 1).
     * preInitFreezeFrameBuffer[] (Dem.c:L2428-L2436): Xóa trắng các trường về 0.
     * Cập nhật máy trạng thái DEM: demState = DEM_PREINITIALIZED; (Dem.c:L2451).
   ◄── Trả về (Return): void.

==================================================================================================
  PHA 2: NẠP DỮ LIỆU TỪ FLASH & KHÔI PHỤC LỊCH SỬ LỖI LÊN RAM (Memory Stack & Dem_Init)
==================================================================================================

─── [CONTEXT: TASK(SchM_Startup) — EcuM_StartupTwo Polling Loop (Call #1..#N) | NvM_ReadAll] ─────

2. [BƯỚC 1: KÍCH HOẠT VÀ NẠP FLASH LÊN RAM MIRROR NVM QUA NVM_READALL & READALLINIT]
   - Sau khi RTOS khởi động, tác vụ khởi tạo BSW gọi:
   ──► Gọi: NvM_ReadAll(); (NvM.c:L1392)
   - **Bản chất 3 nhịp (3 giai đoạn) bất đồng bộ của chu trình ReadAll:**
     * **Nhịp 1 (Kích hoạt yêu cầu):**
       `NvM_ReadAll()` chỉ gài cờ yêu cầu `AdminMultiReq.state = NVM_READ_ALL` và `AdminMultiBlock.ErrorStatus = NVM_REQ_PENDING` rồi trả về `void` ngay lập tức (không đọc trực tiếp Flash).
     * **Nhịp 2 (Khởi tạo danh sách đọc - ReadAllInit):**
       ──► Gọi: NvM_MainFunction() (NvM.c:L1887)
           - Nhiệm vụ: Kiểm tra máy trạng thái đang ở `NVM_READ_ALL`, kích hoạt hàm khởi tạo đọc.
           ──► Gọi: ReadAllInit() (NvM.c:L605)
               - Nhiệm vụ: Duyệt toàn bộ bảng `BlockDescriptorList[]`.
               - Lọc các khối có `.SelectBlockForReadall = True` (NvM_Cfg.c:L204-L315, trong đó có `DemHealing`, `DemEvent`, 5 khối `DemFreezeFrame` cùng các khối hệ thống khác).
               - Gán `AdminBlockTable->BlockState = BLOCK_STATE_MEMIF_REQ;` (NvM.c:L634) và `ErrorStatus = NVM_REQ_PENDING;` (NvM.c:L633).
           ◄── Trả về (Return): `TRUE` (`needsProcessing`) về `NvM_MainFunction()` để chuyển sang Nhịp 3.
     * **Nhịp 3 (Thực thi đọc Flash nền - ReadAllMain):**
       Trong các chu kỳ tiếp theo của `NvM_MainFunction()`, tiến trình đọc bất đồng bộ được thực hiện qua chuỗi gọi hàm:
       ──► Gọi: ReadAllMain(); (NvM.c:L1195)
           - Nhiệm vụ: Quét tuần tự các khối có trạng thái `BLOCK_STATE_MEMIF_REQ`.
           ──► Gọi: `DriveBlock(&NvM_Config.BlockDescriptor[AdminMultiReq.currBlockIndex], &AdminBlock[AdminMultiReq.currBlockIndex], NULL, false, true, false);` (NvM.c:L1212-L1216 -> NvM.c:L696)
               - Nhiệm vụ: Điều phối trạng thái đọc khối và nạp lệnh xuống tầng trừu tượng bộ nhớ.
               ──► Gọi: `MemIf_Read(bPtr->NvramDeviceId, BLOCK_BASE_AND_SET_TO_BLOCKNR(bPtr->NvBlockBaseNumber, setNumber), 0, Nvm_WorkBuffer, length)` (trả về `rv`, NvM.c:L796-L800 -> MemIf.c:L32)
                   ──► Gọi: `Fee_Read(BlockNumber, BlockOffset, DataBufferPtr, Length);` (MemIf.c:L37 -> Fee.c:L1480-L1511)
                       - Nhiệm vụ: Kiểm tra tham số, lưu `CurrentJob.Read`, bật cờ `AdminFls.pendingJob |= PENDING_READ_JOB` (Fee.c:L1508) rồi trả về `E_OK` ngay.
                   ──► Chu kỳ nền: `Fee_MainFunction()` $\rightarrow$ `Reading()` (Fee.c:L861)
                       - Nhiệm vụ: Gọi macro `FLS_READ(...)` (Fee.c:L132) ánh xạ tới `Fls_Read()`.
                       ──► Gọi: Fls_Read(); (Fls.c:L308) *(STM32F1: `L308` | POSIX/QEMU: Fls.c:L859)*
                       - Nhiệm vụ: Tuần tự kéo dữ liệu từ Flash vào các vùng RAM Mirror trung gian:
                         * `NvM_Block_DemFreezeFrame_DataGroup_RAM[]` (trỏ bởi `FreezeFrameMirrorBuffer[]` trong Dem_Cfg.c:L262-L269).
                         * `NvM_Block_DemEvent_DataGroup_RAM` (trỏ bởi `EventMirrorBuffer` trong Dem_Cfg.h:L59).
   ◄── Trả về (Return): void (NvM xử lý đọc bất đồng bộ trong nền cho đến khi hoàn tất `AdminMultiBlock.ErrorStatus = NVM_REQ_OK`).
       │
       ▼
─── [CONTEXT: TASK(SchM_Startup) — EcuM_AL_DriverInitThree (sau ReadAll xong) | Dem_Init()] ─────
3. [BƯỚC 2: SAO CHÉP VÀO RAM NỘI BỘ DEM & HÒA NHẬP TRẠNG THÁI TẠI DEM_INIT]
   - Sau khi NvM nạp xong toàn bộ Flash lên RAM Mirror, hệ thống gọi:
   ──► Gọi: Dem_Init(); (Dem.c:L2459)
   - Tác động lên các vùng nhớ:
     * Khôi phục Freeze Frame RAM nội bộ (Cơ chế Đệm Đôi):
       ──► Gọi: `copyNvmMirror(FreezeFrameBlockId[i], (uint8 *)&priMemFreezeFrameBuffer[i], (const uint8 *)FreezeFrameMirrorBuffer[i], sizeof(FreezeFrameRecType));` (Dem.c:L2478)
       👉 Dữ liệu snapshot từ RAM Mirror của NvM được sao chép sang priMemFreezeFrameBuffer[] nội bộ của DEM.
     * Khôi phục Event Memory RAM nội bộ từ NvM RAM Mirror:
       ──► Gọi: copyNvmMirror(EventBlockId, (uint8*)priMemEventBuffer, (const uint8*)EventMirrorBuffer, sizeof(priMemEventBuffer)); (Dem.c:L2488)
       👉 Dữ liệu hồ sơ lỗi (`eventId`, `occurrence`, `eventStatusExtended`, `confirmationCounter`) từ `EventMirrorBuffer` được sao chép sang `priMemEventBuffer[]`.
     * Hòa nhập cờ trạng thái lỗi lịch sử vào eventStatusBuffer[]:
       ──► Gọi: `mergeEventStatusRec(&priMemEventBuffer[i]);` (Dem.c:L684 / L2532)
       - eventStatusRecPtr->occurrence += eventRec->occurrence; (Khôi phục số lần lỗi xuất hiện trong quá khứ).
       - eventStatusRecPtr->eventStatusExtended |= (eventRec->eventStatusExtended & (DEM_PENDING_DTC | DEM_CONFIRMED_DTC | DEM_WARNING_INDICATOR_REQUESTED));
         👉 Khôi phục cờ Bit 2 (Pending), Bit 3 (Confirmed), Bit 7 (Đèn cảnh báo taplo) và `confirmationCounter` đã ghi nhận trong Flash từ trước!
     * Cập nhật máy trạng thái DEM: demState = DEM_INITIALIZED; (Dem.c:L2593).
   ◄── Trả về (Return): void.

==================================================================================================
  PHA 3: MỞ KHÓA CHU KỲ NỔ MÁY & CHUẨN HÓA CỜ RAM (Operation Cycle START)
==================================================================================================

─── [CONTEXT: TaskApp (1000ms Test) / BswM (Production) | Mở cổng DEM_IGNITION = START] ──────────

4. [KÍCH HOẠT CHU KỲ VẬN HÀNH IGNITION & THIẾT LẬP LẠI CỜ TRẠNG THÁI CHU KỲ MỚI]
   - Bối cảnh & Chủ thể kích hoạt:
     * Trên xe thương mại: Module quản lý chế độ ECU (`BswM` hoặc `EcuM`) phát hiện tín hiệu khóa điện KL15 (Ignition ON 12V).
     * Trong môi trường thử nghiệm: Hàm Dem_Test(); (nvm_test.c:L207) đóng vai tài xế bật khóa điện ảo.
   ──► Gọi: `Dem_SetOperationCycleState(DEM_IGNITION,DEM_CYCLE_STATE_START);` (nvm_test.c:L207 -> định nghĩa tại Dem.c:L2772)
       - Chức năng: Là API chuẩn của BSW DEM tiếp nhận yêu cầu thay đổi trạng thái chu kỳ vận hành.
       - Kiểm tra điều kiện tiên quyết: Xác thực module DEM đã hoàn tất khởi tạo (`demState == DEM_INITIALIZED` tại Dem.c:L2776), nếu chưa khởi tạo sẽ báo lỗi `DEM_E_UNINIT` và trả về `E_NOT_OK`.
       - Điều phối thực thi: Chuyển tiếp thực hiện 2 hàm nội bộ bên dưới:
       ──► Gọi: `setOperationCycleState(operationCycleId, cycleState);` (tương đương `DEM_IGNITION, DEM_CYCLE_STATE_START`) (Dem.c:L2778 -> định nghĩa tại Dem.c:L2309)
           - Chức năng: Trực tiếp thay đổi biến trạng thái chu kỳ và thiết lập lại các cờ kiểm tra của chu kỳ mới trên RAM.
           * Cập nhật trạng thái chu kỳ vận hành:
             `operationCycleStateList[operationCycleId] = cycleState;` (tương đương đặt phần tử `DEM_IGNITION` bằng `DEM_CYCLE_STATE_START`) (Dem.c:L2318)
             👉 Thiết lập điều kiện tiên quyết bắt buộc tại Dem.c:L1959: Cho phép hàm `handleEvent()` tiếp nhận và xử lý các sự kiện báo lỗi từ Application SWC (nếu chu kỳ chưa ở trạng thái `START`, hàm `handleEvent()` sẽ từ chối tiếp nhận và trả về mã lỗi `E_NOT_OK`).
           * Quét toàn bộ `eventStatusBuffer[]` của các sự kiện gắn với chu kỳ `DEM_IGNITION`:
             - `eventStatusBuffer[i].eventStatusExtended &= (Dem_EventStatusExtendedType)~DEM_TEST_FAILED_THIS_OPERATION_CYCLE;` (Dem.c:L2322)
               👉 Xóa Bit 1: Xác nhận bắt đầu chu kỳ nổ máy mới, chưa có bài kiểm tra nào bị trượt (Fail) trong chu kỳ này.
             - `eventStatusBuffer[i].eventStatusExtended |= DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE;` (Dem.c:L2323)
               👉 Dựng Bit 6: Đánh dấu bài kiểm tra của các Diagnostic Monitor chưa hoàn thành trong chu kỳ mới này.
       ──► Gọi: `(void)handleAging(operationCycleId, cycleState);` (tương đương `DEM_IGNITION, DEM_CYCLE_STATE_START`) (Dem.c:L2779 -> định nghĩa tại Dem.c:L2214)
           - Chức năng: Với tham số `DEM_CYCLE_STATE_START`, hàm rơi vào `case DEM_CYCLE_STATE_START: break;` (Dem.c:L2224-L2225) và thoát ngay không xử lý gì (bộ đếm Aging/Healing chỉ chạy khi kết thúc chu kỳ `DEM_CYCLE_STATE_END`).
   ◄── Trả về (Return): E_OK (Chu kỳ vận hành IGNITION chính thức hoạt động, mở quyền cho các Diagnostic Monitor báo cáo lỗi).

==================================================================================================
  KẾT QUẢ TỔNG HỢP: TRẠNG THÁI VÙNG NHỚ TRƯỚC KHI BẮT ĐẦU TẦNG 0
==================================================================================================

┌───────────────────────────────────────┬───────────────────────────┬────────────────────────────────────────────┐
│ VÙNG NHỚ / BIẾN CỐT LÕI               │ TRẠNG THÁI TRƯỚC TẦNG 0   │ Ý NGHĨA KỸ THUẬT CHO TẦNG 0 TIẾP THEO      │
├───────────────────────────────────────┼───────────────────────────┼────────────────────────────────────────────┤
│ demState                              │ DEM_INITIALIZED           │ Cho phép Dem_GetEventStatus & Dem_Report...│
│ operationCycleStateList[DEM_IGNITION] │ DEM_CYCLE_STATE_START     │ Mở cổng cho handleEvent() tiếp nhận lỗi    │
│ eventStatusBuffer[AIRBAG].Bit 1       │ 0 (Test Not Failed Cycle) │ Thỏa mãn if (DEM_FAILED_THIS_CYCLE != stat)│
│ priMemFreezeFrameBuffer[]             │ Sẵn sàng / Đã nạp Flash   │ Chuẩn bị chụp thêm dữ liệu mới nếu có lỗi  │
└───────────────────────────────────────┴───────────────────────────┴────────────────────────────────────────────┘
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Biến Đổi Bộ Đệm RAM DEM (Flash $\rightarrow$ Fee $\rightarrow$ NvM $\rightarrow$ DEM)

> **🎯 Một câu chốt bản chất:** Vì dữ liệu lỗi cũ nằm rải rác trên Flash (do cơ chế chống mòn Wear Leveling) và không thể đọc ghi trực tiếp ở tốc độ Task, khi khởi động ECU phải **kéo dữ liệu qua 3 tầng (`Fls` $\rightarrow$ `Fee` $\rightarrow$ `NvM`) lên vùng RAM Mirror**, kiểm tra `CRC16` an toàn rồi mới bàn giao vào các mảng làm việc của `DEM` (`Dem_Init()`).

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Tính chất vật lý Flash & Wear Leveling (chủ đạo):** `Fee` ghi nối tiếp nên địa chỉ vật lý thay đổi liên tục, Flash quá chậm so với RAM và cần kiểm tra `CRC16` $\Rightarrow$ phải tách tầng quét tìm (`Fee`/`Fls`) và kéo sẵn lên `RAM Mirror` (`NvM`) trước khi dùng.<br>• **Tách dịch vụ dùng chung vs Nghiệp vụ riêng:** `NvM_ReadAll()` là hạ tầng đọc Flash chung cho nhiều module (`Time`, `FingerPrint`, `Config`, `DEM`...), không được phép dính cấu trúc nội bộ của riêng `DEM` $\Rightarrow$ không thể gộp Chặng 2 (`NvM`) vào Chặng 3 (`Dem_Init`). |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Tìm vị trí & đọc thô (`Fee` + `Fls`):** Lúc Startup, `Fee_MainFunction()` chạy `StartupReadBlockAdmin()` ([`Fee.c: L702-L816`](../../as/com/as.infrastructure/memory/Fee/Fee.c#L702-L816)) tìm `BlockDataAddress` mới nhất; sau đó `Fee_Read()` kích `Fls_Read()` đọc từng chunk 8 bytes.<br>• **Chặng 2 — Kiểm tra `CRC16` lên RAM Mirror (`NvM_ReadAll`):** `NvM` nạp dữ liệu vào `.RamBlockDataAddress` và kiểm tra `CRC16` (nếu hỏng thì thay bằng giá trị mặc định `RomBlockDataAdress` trên Flash `.rodata`).<br>• **Chặng 3 — Bàn giao sang `DEM` (`Dem_Init`):** Chỉ sau khi `NvM_ReadAll()` báo xong tại [`EcuM.c: L307-L323`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L307-L323), `Dem_Init()` mới gọi `copyNvmMirror()` và `mergeEventStatusRec()` đổ dữ liệu vào `priMemFreezeFrameBuffer[]`, `priMemAgingBuffer[]`, `priMemEventBuffer[]` và `eventStatusBuffer[]`. |
| **3. Lợi ích đạt được** | • **Khôi phục đúng lịch sử lỗi sau mất nguồn:** Luôn tìm được bản ghi mới nhất và tự fallback về ROM mặc định nếu Flash bị lỗi.<br>• **Tách rời tốc độ đọc/ghi:** Trong suốt lúc xe chạy, `DEM` thao tác với `Status Byte`, `Freeze Frame` và `Aging` ở tốc độ RAM thay vì chạm Flash. |

> 📖 **Chỉ Dẫn Đọc Bổ Trợ (Prerequisite Citations):**
> - **Cơ chế ghi bền vững xuống Flash vật lý (GIAI ĐOẠN 3):** Xem lại **[Mục 4: Ngăn Xếp Bộ Nhớ Phi Bốc Hơi (Memory Stack: NvM, MemIf, Fee, Fls)](#4-ngăn-xếp-bộ-nhớ-phi-bốc-hơi-memory-stack-nvm-memif-fee-fls)** để đối chiếu cách NvM nạp job vào hàng đợi và Fee hoán đổi Virtual Sectors.
> - **Giao thức Tester truy vấn/xóa mã lỗi qua CAN (GIAI ĐOẠN 4 & 5):** Xem **[Mục 2.4 (Dịch Vụ UDS 0x19 & 0x14)](#24-dịch-vụ-0x19--0x14-read--clear-dtc-information)** và **[Mục 3 (Kiến Trúc Module DCM: DSL, DSD, DSP)](#3-module-dcm-diagnostic-communication-manager-dsl-dsd-dsp)**.

---

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│   TỔNG QUAN ZOOM-OUT: LUỒNG BÁO LỖI AIRBAG_FAILED (SWC -> DEM -> FLASH -> UDS 0x19 / 0x14)       │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TASK / ISR (CALL #)          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI TRẠNG THÁI                            │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ TaskApp (1000ms Test)        │ Dem_Test() -> Dem_ReportErrorStatus(AIRBAG_FAILED, FAILED)        │
│   [Giai đoạn 1 & 2]          │   ├─► handleEvent() -> preDebounceCounterBased()                  │
│                              │   ├─► updateEventStatusRec() (Bit 0/1/2/5; Bit 3 sau 8 chu kỳ)    │
│                              │   ├─► Lưu RAM: priMemEventBuffer[] & priMemFreezeFrameBuffer[]    │
│                              │   └─► Gọi ngay storeFreezeFrameDataPerMem() (Dem.c:L1793):        │
│                              │        • Fast-Path (NvM rảnh): gọi NvM_WriteBlock() NGAY!         │
│                              │        • Busy-Path (NvM bận) : đặt FFIsModified = TRUE            │
│                              │ ► Nhả CPU ngay (Runtime & UDS 0x19 đọc được từ RAM tức thì)       │
│                              │                                                                   │
│ SchM_BswService (Call #1)    │ Busy-Path: Dem_MainFunction() xếp hàng bù qua NvM_WriteBlock()    │
│   [GĐ3 — t = 10ms]           │   *(Fast-Path: đã xếp ở TaskApp -> nhảy thẳng Call #2 tại Call #1)│
│ SchM_BswService (Call #2)    │ runMemory() [cùng 1 nhịp 10ms]:                                   │
│   [GĐ3 — t = 20ms]           │   NvM_Main -> Fee_Write (cờ) -> Fee_Main -> Fls_Write -> Chunk #1 │
│ SchM_BswService (Call #3..#K)│ Fls_MainFunction() ghi tiếp từng chunk 8B (10ms/lần) &            │
│   [GĐ3 — Chunking 8B]        │ 3 pha Fee: WriteAdminData() -> WriteData() -> WriteAdminId()      │
│ SchM_BswService (Call #N..+2)│ #N: Fls xong mảnh cuối -> #N+1: Fee WriteAdminIdWait->FinishJob() │
│   [GĐ3 — Chốt Job 3 nhịp]    │ #N+2: NvM_Main -> DriveBlock() -> ErrorStatus về NVM_REQ_OK ✔     │
├──────────────────────────────┼───────────────────────────────────────────────────────────────────┤
│ CAN RX ISR (Async Event)     │ Tester gửi 0x19 02 FF (Đọc) hoặc 0x14 FF FF FF (Xóa) -> Dcm RxBuf │
│ SchM_BswService (Call tiếp)  │   • 0x19: Dcm_Main -> DspUdsReadDtcInformation() -> đọc RAM (0x59)│
│   [Giai đoạn 4 — UDS]        │   • 0x14: Dcm_Main -> Dem_ClearDTC() (xóa RAM + đồng bộ NvM, 0x54)│
└──────────────────────────────┴───────────────────────────────────────────────────────────────────┘
```

> 📁 **File tham chiếu trong luồng:** [`nvm_test.c`](../../as/com/as.application/common/test/nvm_test.c) | [`tester.c`](../../as/com/as.application/common/test/tester.c) | [`Dem.c`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c) | [`Dem_IntEvtId.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_IntEvtId.h) | [`Dem_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h) | [`Dem_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c) | [`diag_app.c`](../../as/release/ascore/app/diag_app.c) | [`SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c) | [`NvM.c`](../../as/com/as.infrastructure/memory/NvM/NvM.c) | [`MemIf.c`](../../as/com/as.infrastructure/memory/MemIf/MemIf.c) | [`Fee.c`](../../as/com/as.infrastructure/memory/Fee/Fee.c) | [`CanIf_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/CanIf_Cfg.c) | [`Dcm.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm.c) | [`Dcm_Dsd.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsd.c) | [`Dcm_Dsp.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsp.c) | [`Dcm_Dsl.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsl.c) | [`Dcm_Internal.h`](../../as/com/as.infrastructure/diagnostic/Dcm/inc/Dcm_Internal.h)

Dưới đây là chuỗi gọi hàm *Function-Call-Function* hoàn chỉnh khi sự kiện báo lỗi túi khí `AIRBAG_FAILED` được phát từ Application SWC qua RTE vào DEM, lưu trữ snapshot Freeze Frame vào NvM Flash và được thiết bị chẩn đoán Diagnostic Tester truy vấn đọc/xóa qua DCM (UDS SID 0x19 và 0x14), được đối chiếu chi tiết theo từng Target Build:

```
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  🌐 CHUỖI GỌI HÀM QUẢN LÝ SỰ KIỆN CHẨN ĐOÁN DEM: TỪ BÁO LỖI SWC ĐẾN LƯU FLASH VÀ ĐỌC QUA UDS  │
│  [TARGET A: BOARD="lm3s6965evb" (QEMU SLCAN) | TARGET B: BOARD="stm32f107vc" (Silicon bxCAN)] │
└────────────────────────────────────────────────────────────────────────────────────────────────┘

==================================================================================================
  GIAI ĐOẠN 1: TIẾP NHẬN BÁO LỖI TỪ SWC VÀ THUẬT TOÁN LỌC RUNG (Pre-Debouncing & Qualification)
==================================================================================================

─── [CONTEXT: TaskApp (1000ms) | Chạy đồng bộ ~vài chục µs -> nhả CPU, không chờ Flash] ─────────

1. [TẦNG 0: ĐIỂM KHỞI PHÁT THỜI GIAN THỰC & ĐIỀU KIỆN TIÊN QUYẾT BẮT BUỘC]
   a) Kích hoạt chu kỳ Task định kỳ:
      - Hệ điều hành RTOS kích hoạt tác vụ kiểm thử định kỳ 1000ms:
      ──► Gọi: tester_nvm_1000ms_runnable(); (nvm_test.c:L266) (từ bộ điều phối tác vụ tester.c:L61).
      ──► Gọi: Dem_Test(); (nvm_test.c:L203-L218)

   b) Ba điều kiện tiên quyết & logic kích hoạt bên trong Dem_Test() (nvm_test.c:L203-L218):
      • Bước 1: Đọc trạng thái lỗi hiện tại (Tránh spam lệnh vào BSW):
        ──► Gọi: `Dem_GetEventStatus(DEM_EVENT_ID_AIRBAG_FAILED,&status);` (nvm_test.c:L206 -> định nghĩa tại Dem.c:L2684)
        - Nhiệm vụ: Đọc 8-bit DTC Status Byte hiện tại từ RAM `eventStatusBuffer[]` (đã được khởi tạo tại Giai đoạn 0A và nạp phục hồi từ Flash qua Giai đoạn 0B ở Mục 5.5.0) để kiểm tra máy trạng thái của Monitor trước khi ra quyết định tác động.

      • Bước 2: Kích hoạt chu kỳ vận hành Ignition:
        ──► Gọi: `Dem_SetOperationCycleState(DEM_IGNITION,DEM_CYCLE_STATE_START);` (nvm_test.c:L207 -> định nghĩa tại Dem.c:L2772)
        - Nhiệm vụ tại đây: Gọi `setOperationCycleState()` đặt phần tử `DEM_IGNITION` của `operationCycleStateList` bằng `DEM_CYCLE_STATE_START` (đồng thời xóa Bit 1 & dựng Bit 6 trên `eventStatusBuffer[]`) để **mở cổng** cho `handleEvent()` ở Bước 3 bên dưới.
        - **Lưu ý thứ tự trong `nvm_test.c`:** `Dem_GetEventStatus()` ở Bước 1 (`L206`) đọc `status` **trước** khi `L207` xóa Bit 1, nên ở Bước 3 biến cục bộ `status` vẫn giữ trạng thái của chu kỳ trước.
        - **Đối chiếu xe thương mại:** Trên xe thật, hàm này do `BswM` (BSW Mode Manager) hoặc `EcuM` gọi khi tài xế bật chìa khóa điện ON (chân KL15 có điện 12V), không đặt trong vòng lặp 1000ms như test harness `Dem_Test()`.

      • Bước 3: Kiểm tra điều kiện chu kỳ & Thuật toán vòng đời lỗi (Fault Lifecycle Engine):
        `if(DEM_TEST_FAILED_THIS_OPERATION_CYCLE != status)` (nvm_test.c:L210)
        - **Chuẩn ISO 14229-1 Bit 1:** `testFailedThisOperationCycle` xác nhận lỗi đã từng xảy ra ít nhất 1 lần trong chu kỳ nổ máy này.
        - **Kịch bản kiểm thử 2 pha:**
          * Pha 1 (Lần chạy đầu khi chưa có Bit 1): Nhánh `if` thực thi, phát lệnh báo lỗi:
            ──► Gọi: `Dem_ReportErrorStatus(DEM_EVENT_ID_AIRBAG_FAILED,DEM_EVENT_STATUS_FAILED);` (nvm_test.c:L212 -> định nghĩa tại Dem.c:L2836)
          * Pha 2 (Lần chạy tiếp theo khi Bit 1 đã dựng): Nhánh `else` thực thi, phát lệnh:
            `Dem_ReportErrorStatus(DEM_EVENT_ID_AIRBAG_FAILED,DEM_EVENT_STATUS_PASSED);` (nvm_test.c:L216)
            (Mô phỏng chu trình **Tự lành lỗi / Fault Healing**: Kéo biến đếm Debounce ngược về -128, hạ cờ Bit 0 `testFailed` về `0`, nhưng vẫn bảo lưu cờ Bit 1 và Bit 3 `confirmedDTC` trong Flash NvM!).
          │
          ▼
2. [TẦNG 1: GIAO DIỆN CHUẨN DEM BSW & KIỂM TRA TRẠNG THÁI KHỞI TẠO]
   a) Nhánh được `Dem_Test()` gọi — `Dem_ReportErrorStatus(eventId, eventStatus)` (Dem.c:L2836-L2859):
      - Nhiệm vụ: Kiểm tra `switch (demState)` (Dem.c:L2839). Khi đã ở `case DEM_INITIALIZED:` (Dem.c:L2847):
      - Tham số: `eventId` bằng `DEM_EVENT_ID_AIRBAG_FAILED` (Dem_IntEvtId.h:L25), `eventStatus` bằng `DEM_EVENT_STATUS_FAILED`.
      ──► Gọi: `(void)handleEvent(eventId, eventStatus);` (Dem.c:L2848) *(kiểu trả về của `Dem_ReportErrorStatus` là `void`)*.
      *(Ghi chú — nếu SWC gọi API chuẩn `Dem_SetEventStatus(eventId, eventStatus)` tại Dem.c:L2640-L2655: hàm kiểm tra `if (demState == DEM_INITIALIZED)` (Dem.c:L2644) rồi gọi `returnCode = handleEvent(eventId, eventStatus);` (Dem.c:L2646) và trả về `Std_ReturnType`.)*
         │
         ▼
3. [TẦNG 2: THẨM ĐỊNH THAM SỐ VÀ KÍCH HOẠT THUẬT TOÁN DEBOUNCE]
   a) handleEvent(eventId, eventStatus) (Dem.c:L1946-L1999):
      - Nhiệm vụ: Tra cứu cấu hình sự kiện qua `lookupEventIdParameter(eventId, &eventParam);` (Dem.c:L421).
      - Kiểm tra chu kỳ nổ máy tại rào chắn: `if (operationCycleStateList[eventParam->EventClass->OperationCycleRef] == DEM_CYCLE_STATE_START)` (Dem.c:L1959).
        *(Nếu chu kỳ chưa ở `START`, hàm gán `returnCode = E_NOT_OK;` tại Dem.c:L1985 và bỏ qua sự kiện; giá trị `E_NOT_OK` chỉ được trả về caller nếu đi qua `Dem_SetEventStatus()`, còn `Dem_ReportErrorStatus()` bỏ qua giá trị trả về này.)*
      - Kiểm tra cờ chặn ghi nhận lỗi `disableDtcStorage.storageDisabled` (Dem.c:L1960).
      ──► Gọi: `updateEventStatusRec(eventParam, eventStatus, TRUE, &eventStatusLocal);` (Dem.c:L1963)

   b) updateEventStatusRec(...) (Dem.c:L581-L665):
      - Nhiệm vụ: Kích hoạt thuật toán lọc rung lỗi (Debouncing) và xác nhận lỗi trước khi chuyển trạng thái:
      - Kiểm tra cấu hình bộ lọc rung:
        `if (eventParam->EventClass->PreDebounceAlgorithmClass != NULL)` (Dem.c:L612)
        *(Trường hợp cấu hình thuật toán `DEM_PRE_DEBOUNCE_COUNTER_BASED` tại Dem.c:L618)*:
        ──► Gọi: `eventStatus = preDebounceCounterBased(eventStatus, eventStatusRecPtr);` (Dem.c:L619)
        - Biểu thức gán mốc chặn khi nhận `reportedStatus` bằng `DEM_EVENT_STATUS_FAILED`:
          `statusRecord->faultDetectionCounter = DEBOUNCE_FDC_TEST_FAILED;` (Dem.c:L528) (mốc chặn lỗi tối đa = 127).
          *(Ghi chú: Nếu nhận `DEM_EVENT_STATUS_PREFAILED`, biểu thức tích lũy từng bước là `statusRecord->faultDetectionCounter += (sint8)pdVars->CountInStepSize;` tại Dem.c:L505)*.
        - Biểu thức gán mã trả về: `returnCode = DEM_EVENT_STATUS_FAILED;` (Dem.c:L543) (giá trị enum = 0x01).
        ◄── Trả về (Return): `return returnCode;` (Dem.c:L556) (xác nhận lỗi đã vượt ngưỡng lọc rung).
      - Đánh giá điều kiện lỗi lần đầu trong chu kỳ vận hành:
        `if( !(eventStatusRecPtr->eventStatusExtended & DEM_TEST_FAILED_THIS_OPERATION_CYCLE) )` (Dem.c:L635)
        ──► Gọi: `handleFaultConfirmation(eventParam, eventStatusRecPtr);` (Dem.c:L637)
        - Tăng bộ đếm xác nhận: `eventStatusRecPtr->confirmationCounter++;` (Dem.c:L569).
        - Kiểm tra ngưỡng xác nhận: `if( faultConfirmationCriteriaFulfilled(eventParam, eventStatusRecPtr) )` (Dem.c:L571):
          Biểu thức so sánh: `eventStatusRecPtr->confirmationCounter >= eventParam->EventClass->ConfirmationCycleCounterThreshold` (Dem.c:L560) (với cấu hình `.ConfirmationCycleCounterThreshold=8` tại Dem_Cfg.c:L96).
          *(Ở lần lỗi đầu tiên `confirmationCounter` = 1 < 8 nên Bit 3 chưa bật; chỉ khi tích lũy đủ **8 chu kỳ** `confirmationCounter >= 8` mới thực thi `eventStatusRecPtr->eventStatusExtended |= DEM_CONFIRMED_DTC;` tại Dem.c:L572 để bật Bit 3 ConfirmedDTC.)*
        ◄── Trả về (Return): `void`.

==================================================================================================
  GIAI ĐOẠN 2: CHUYỂN TRẠNG THÁI DTC STATUS BYTE, THU THẬP EXTENDED DATA & FREEZE FRAME SNAPSHOT
==================================================================================================

─── [CONTEXT: TaskApp (tiếp cùng lần gọi đồng bộ) | Ghi RAM & thử đẩy NvM ngay (Fast-Path)] ─────

4. [TẦNG 3: CẬP NHẬT MÁY TRẠNG THÁI DTC STATUS BYTE VÀ LƯU VÀO PRIMARY RAM]
   a) Hoàn tất logic trong updateEventStatusRec() (Dem.c:L631-L665):
      - Cập nhật 8-bit DTC Status Byte theo quy chuẩn ISO 14229-1:
        * Biểu thức bật các cờ lỗi: `eventStatusRecPtr->eventStatusExtended |= (DEM_TEST_FAILED | DEM_TEST_FAILED_THIS_OPERATION_CYCLE | DEM_TEST_FAILED_SINCE_LAST_CLEAR | DEM_PENDING_DTC);` (Dem.c:L641)
          - `DEM_TEST_FAILED` (Đặt Bit 0 = 1, giá trị macro 0x01: Lỗi đang hiện hữu).
          - `DEM_TEST_FAILED_THIS_OPERATION_CYCLE` (Đặt Bit 1 = 1, giá trị macro 0x02: Lỗi xảy ra trong chu kỳ này).
          - `DEM_PENDING_DTC` (Đặt Bit 2 = 1, giá trị macro 0x04: Lỗi đang chờ xác nhận).
          - `DEM_TEST_FAILED_SINCE_LAST_CLEAR` (Đặt Bit 5 = 1, giá trị macro 0x20: Đã từng lỗi kể từ lần xóa DTC gần nhất).
        * Biểu thức giải trừ các cờ chưa hoàn tất: `eventStatusRecPtr->eventStatusExtended &= (Dem_EventStatusExtendedType)~(DEM_TEST_NOT_COMPLETED_SINCE_LAST_CLEAR | DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE);` (Dem.c:L642)
          - `DEM_TEST_NOT_COMPLETED_SINCE_LAST_CLEAR` (Xóa Bit 4 = 0: Bài test đã hoàn tất từ lần xóa gần nhất).
          - `DEM_TEST_NOT_COMPLETED_THIS_OPERATION_CYCLE` (Xóa Bit 6 = 0: Bài test đã hoàn tất trong chu kỳ này).
        * Biểu thức kiểm tra và bật cờ cảnh báo taplo: `if ((eventParam->DTCClassRef != NULL) && (eventParam->DTCClassRef->DTCKind == DEM_DTC_KIND_EMISSION_REL_DTCS))` (Dem.c:L643)
          `eventStatusRecPtr->eventStatusExtended |= DEM_WARNING_INDICATOR_REQUESTED;` (Dem.c:L644) (Đặt Bit 7 = 1, giá trị macro 0x80).
      - Đánh dấu trạng thái thay đổi: `eventStatusRecPtr->errorStatusChanged = TRUE;` (Dem.c:L634).
      - Sao chép bản ghi ra vùng đệm cục bộ: `memcpy(eventStatusRec, eventStatusRecPtr, sizeof(EventStatusRecType));` (Dem.c:L664).
      ◄── Trả về (Return): `void` (Hoàn tất hàm `updateEventStatusRec`, trao quyền xử lý lại cho `handleEvent` tại Dem.c:L1963).

   b) handleEvent() (Dem.c:L1964):
      - Nhận diện `errorStatusChanged` bằng `TRUE`, tiến hành lưu vết:
      ──► Gọi: `storeEventEvtMem(eventParam, &eventStatusLocal);` (Dem.c:L1365)
      - `storeEventEvtMem` phân phối đích `DEM_DTC_ORIGIN_PRIMARY_MEMORY`:
      ──► Gọi: `storeEventPriMem(eventParam, eventStatus);` (Dem.c:L1290-L1334)
      - Ghi đè trạng thái mới vào mảng RAM `priMemEventBuffer[]` (Dem.c:L212) và cập nhật checksum.
         │
         ▼
5. [TẦNG 4: THU THẬP EXTENDED DATA (ODOMETER) VÀ FREEZE FRAME SNAPSHOT]
   a) Thu thập Extended Data Records:
      - Nhận diện `if (eventStatusLocal.eventStatusExtended & DEM_TEST_FAILED)` (Dem.c:L1966):
      ──► Gọi: `storeExtendedData(eventParam, bFirstFail);` (Dem.c:L1967 -> định nghĩa tại Dem.c:L1194-L1283)
      - Kiểm tra quy tắc cập nhật: `if( DEM_UPDATE_RECORD_VOLATILE != extendedDataRecord->UpdateRule )` (Dem.c:L1246).
        *(Lưu ý cấu hình repo `as` tại Dem_Cfg.c:L60: `ExtendedDataRecordClass_Odometer` đang đặt `.UpdateRule=DEM_UPDATE_RECORD_VOLATILE`, nên `storeExtendedData()` bỏ qua không gọi callback để ghi vào `priMemExtDataBuffer[]` (Dem.c:L215). Nếu đổi sang `DEM_UPDATE_RECORD_YES`/`NO`, DEM sẽ gọi `Dem_CallbackGetExtDataRecord_ExtendedDataRecordClass_Odometer(&extData->data[storeIndex])` (diag_app.c:L125) để lấy 4 bytes Odometer.)*
      ◄── Trả về (Return): `void` (Dem.c:L1194).

   b) Thu thập Freeze Frame Snapshot:
      - Kiểm tra điều kiện: `((eventStatusTemp == DEM_EVENT_STATUS_PREFAILED)` hoặc `(eventStatusLocal.eventStatusExtended & DEM_TEST_FAILED))` (Dem.c:L1970-L1971):
      ──► Gọi: `getFreezeFrameData(eventParam, &freezeFrameLocal,eventStatus,&eventStatusLocal);` (Dem.c:L1972 -> định nghĩa tại Dem.c:L1010-L1093)
      - `getFreezeFrameData()` gọi `getDidData(&FreezeFrameLocal->FFIdClassRef, &freezeFrame, &storeIndex);` (Dem.c:L1054 -> Dem.c:L3796), tra cứu DID `0xFFFF` (`AirbagFFIdClass`):
      ──► Gọi: `Dem_DidReadFnc_AirbagFFIdClass(&(*freezeFrame)->data[storeIndex]);` (Dem.c:L3834 -> diag_app.c:L115).
        *(Lưu ý thực tế repo `as`: các stub trong diag_app.c:L105-L118 hiện chỉ `return E_OK;` chưa gán `*Nrc` và `*DidLength` nên nếu chưa điền giá trị thực, `storeIndex` bằng 0 và `freezeFrame->eventId = DEM_EVENT_ID_NULL` tại Dem.c:L1089; trên cấu hình đầy đủ, `getFreezeFrameData()` gán `freezeFrame->eventId = eventParam->EventID;` và `freezeFrame->recordNumber = FreezeFrameLocal->FFRecordNumber;` (= 1) tại Dem.c:L1069-L1072.)*
      - Khi `if (freezeFrameLocal.eventId != DEM_EVENT_ID_NULL)` (Dem.c:L1973):
      ──► Gọi: `storeFreezeFrameDataEvtMem(eventParam, &freezeFrameLocal);` (Dem.c:L1974 -> Dem.c:L1778-L1805)
      ──► Gọi: `storeFreezeFrameDataPriMem(eventParam, freezeFrame);` (Dem.c:L1790 -> Dem.c:L1689-L1727)
        * Chép vào mảng RAM `priMemFreezeFrameBuffer[]` (Dem.c:L213).
      ──► Gọi ngay tiếp: `storeFreezeFrameDataPerMem();` (Dem.c:L1793 -> Dem.c:L1733-L1752)
        * So sánh `memcmp(&priMemFreezeFrameBuffer[i], FreezeFrameMirrorBuffer[i], sizeof(FreezeFrameRecType))` và gọi `writeNvmMirror(...)` -> `NvM_WriteBlock(...)`:
          - Nếu `NvM` rảnh (`requestResult != NVM_REQ_PENDING`), nạp ngay vào `nvmQueue` và đặt `FFIsModified = FALSE;` (Dem.c:L1742).
          - Nếu `NvM` đang bận (`writeNvmMirror` trả `E_NOT_OK`), đặt **`FFIsModified = TRUE;`** (Dem.c:L1746) để `Dem_MainFunction()` ghi bù ở chu kỳ nền sau.
      ◄── Trả về (Return): `returnCode` (`E_OK`) về `handleEvent()` -> `Dem_ReportErrorStatus()` trả `void` về `Dem_Test()` (hoặc `E_OK` nếu gọi từ `Dem_SetEventStatus()`).

==================================================================================================
  GIAI ĐOẠN 3: ĐỒNG BỘ BỘ NHỚ PHI BỐC HƠI QUA NVM LƯU VĨNH VIỄN XUỐNG FLASH VẬT LÝ
==================================================================================================

─── [CONTEXT: TASK(SchM_BswService) — Call #1 (t = 10ms) | Busy-Path: Dem_MainFunction() xếp hàng] ───

   *(Lưu ý vì sao Fast-Path và Busy-Path lệch nhau 1 chu kỳ 10ms: trong `TASK(SchM_BswService)`, `runMemory()` tại `SchM.c:L507` luôn chạy TRƯỚC `SCHM_MAINFUNCTION_DEM()` tại `SchM.c:L527`. Ở Call #1, lúc `runMemory()` chạy thì `nvmQueue` chưa có job mới; đến cuối Call #1 `Dem_MainFunction()` mới gọi bù `NvM_WriteBlock()`, nên phải sang Call #2 (+10ms) `runMemory()` mới rút được job này ra. Với **Fast-Path**, `TaskApp` đã đẩy job vào `nvmQueue` từ Bước 5.b nên bỏ qua nhịp này và chạy thẳng nội dung Call #2 ngay ở Call #1.)*

6. [TẦNG 5: CHU KỲ TASK SCHEDULER & GIAO TIẾP NVM PERSISTENT STORAGE]
   a) Nếu ở Tầng 4 `NvM` đang bận khiến `FFIsModified` bằng `TRUE`, ở chu kỳ Task định kỳ BSW `TASK(SchM_BswService)` (SchM.c:L491-L555, gọi `SCHM_MAINFUNCTION_DEM();` tại L527) tiếp theo:
      ──► Gọi: `Dem_MainFunction()` (Dem.c:L2615-L2629)
      - Kiểm tra cờ sửa đổi: `if (FFIsModified)` (`FFIsModified` bằng `TRUE` tại Dem.c:L2617).
      ──► Gọi: `storeFreezeFrameDataPerMem();` (Dem.c:L2618 -> Dem.c:L1733-L1752)

   b) storeFreezeFrameDataPerMem() (Dem.c:L1733-L1752):
      - Quét mảng: `for(uint16 i = 0; i < DEM_MAX_NUMBER_FF_DATA_PRI_MEM; i++)` (Dem.c:L1739).
      - Phát hiện khác biệt RAM đệm với Mirror:
        `if(memcmp(&priMemFreezeFrameBuffer[i], FreezeFrameMirrorBuffer[i], sizeof(FreezeFrameRecType)))` (Dem.c:L1740)
      ──► Gọi: `writeNvmMirror(FreezeFrameBlockId[i], (uint8 *)FreezeFrameMirrorBuffer[i], (const uint8 *)&priMemFreezeFrameBuffer[i], sizeof(FreezeFrameRecType))` (Dem.c:L1741)

   c) writeNvmMirror(BlockId, dstPtr, srcPtr, len) (Dem.c:L1602-L1621):
      - Tra cứu trạng thái khối NvM: `NvM_GetErrorStatus(BlockId, &requestResult);` (Dem.c:L1609).
      - Nếu khối rảnh (`if(requestResult != NVM_REQ_PENDING )` tại Dem.c:L1610):
        `memcpy(dstPtr, srcPtr, len);` (Sao chép snapshot vào `NvM_Block_DemFreezeFrame_DataGroup_RAM[i]`).
      ──► Gọi: `(void)NvM_WriteBlock(BlockId, (const uint8*)dstPtr);` (Dem.c:L1612 -> NvM.c:L1747)
      - Khối `FreezeFrameBlockId[i]` được nạp vào hàng đợi nội bộ `nvmQueue` và đặt `NVM_REQ_PENDING`.
      ◄── Trả về (Return): `E_OK` về `storeFreezeFrameDataPerMem()`, hàm này đặt `FFIsModified = FALSE;` (Dem.c:L1742).

─── [CONTEXT: TASK(SchM_BswService) — Call #2 (t = 20ms) | runMemory(): NvM -> Fee -> Fls Chunk #1] ───

   d) Bên trong `runMemory()` (`SchM.c:L389-L396`) — 3 hàm **ngang hàng** chạy nối tiếp trong **cùng 1 nhịp 10ms** (KHÔNG phải `NvM` gọi `Fee_MainFunction()`):

      1. `SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390` -> `NvM_MainFunction()` tại `NvM.c:L1887`):
         - NvM State Machine rút yêu cầu ghi từ hàng đợi `nvmQueue`.
         ──► Gọi: `MemIf_Write(bPtr->NvramDeviceId, BLOCK_BASE_AND_SET_TO_BLOCKNR(bPtr->NvBlockBaseNumber, admPtr->DataIndex), Nvm_WorkBuffer);` (`NvM.c:L739` -> `MemIf.c:L53`)
         ──► Gọi: `Fee_Write(BlockNumber , DataBufferPtr);` (`MemIf.c:L58` -> `Fee.c:L1518`)
         - `Fee_Write()` **CHƯA ghi Flash** — chỉ đặt `SET_FEE_STATUS(MEMIF_BUSY);`, gán `AdminFls.pendingJob |= PENDING_WRITE_JOB;` (`Fee.c:L1541`).
         ◄── Trả về (Return): `E_OK` ngay cho `NvM_MainFunction()` thoát ra (đợi kết quả bất đồng bộ).

      2. `SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392` -> `Fee_MainFunction()` tại `Fee.c:L1639`):
         - Được `runMemory()` gọi nối tiếp ngay sau khi `NvM_MainFunction()` thoát ra (KHÔNG phải do `NvM` gọi).
         - `switch (AdminFls.State)` (`Fee.c:L1643`) khớp `case FEE_IDLE:` (`Fee.c:L1647`):
         ──► Gọi: `Idle()` (`Fee.c:L1319-L1361`)
             - Kiểm tra cờ `AdminFls.pendingJob & PENDING_WRITE_JOB` (`Fee.c:L1324`) và tính khoảng trống còn lại trong Bank:
               `remainingBytesInBank = AdminFls.Write.NewBlockAdminAddress - AdminFls.Write.NewBlockDataAddress;` (`Fee.c:L1331`).
             - Nếu còn đủ chỗ (`Fee.c:L1358-L1360`), chuyển `AdminFls.State = FEE_WRITE;` *(nếu đầy Bank thì tự chuyển sang Bank kế `AdminFls.Write.BankIdx = nextBank` tại `L1351` hoặc kích xóa/Garbage Collect)*.
             ──► Gọi: `WriteStartJob()` (`Fee.c:L914-L927`)
                 - Đóng gói siêu dữ liệu Admin Header vào RAM `RWBuffer.BlockCtrl.DataPage.Data`:
                   * `BlockDataAddress = AdminFls.Write.NewBlockDataAddress;` (`Fee.c:L920`)
                   * `BlockDataLength = Fee_Config.BlockConfig[CurrentJob.Write.BlockIdx].BlockSize;` (`Fee.c:L922`)
                   * `InvBlockDataLength = ~RWBuffer.BlockCtrl.DataPage.Data.BlockDataLength;` (`Fee.c:L923`, kiểm toàn vẹn bù 1)
                 - Chuyển `AdminFls.State = FEE_WRITE_ADMIN_DATA;` (`Fee.c:L925`).
                 ──► Gọi: `WriteAdminData()` (`Fee.c:L890-L907`)
                     - Khóa ngắt `Irq_Save(state)`, kiểm tra `if(Fls_GetStatus() == MEMIF_IDLE)` (`Fee.c:L893`), gọi `SetFlsJobBusy();` (`Fee.c:L894`).
                     ──► Gọi: `FLS_WRITE(AdminFls.Write.NewBlockAdminAddress, RWBuffer.BlockCtrl.DataPage.Byte, BLOCK_CTRL_DATA_PAGE_SIZE);` (`Fee.c:L899` -> macro gọi MCAL `Fls_Write()`)
                         - **`Fls_Write()` CHƯA ghi phần cứng Flash** — chỉ nhận yêu cầu bất đồng bộ:
                           * **Target B (`stm32f1/mcal/Fls.c:L281-L302`):** Chuyển đổi địa chỉ vật lý qua `Fls_ToPhysicalAddress(TargetAddress)` (`L283`), kiểm tra chẵn 2-byte (`physAddr % 2 == 0`, `Length % 2 == 0`), rồi lưu vào `Fls_Global`: gán `Fls_Global.status` bằng `MEMIF_BUSY`, `Fls_Global.jobResultType` bằng `MEMIF_JOB_PENDING`, `Fls_Global.jobType` bằng `FLS_JOB_WRITE`, nạp `Fls_Global.flashPhysicalAddr`, `Fls_Global.writeSourcePtr`, và gán `Fls_Global.remainingBytes` bằng `Length` (`L294-L299`).
                           * **Target A (`posix/mcal/Fls.c:L512-L578`):** Gán `Fls_Global.jobResultType` bằng `MEMIF_JOB_PENDING`, `Fls_Global.status` bằng `MEMIF_BUSY`, `Fls_Global.jobType` bằng `FLS_JOB_WRITE`, và nạp `Fls_Global.flashWriteInfo` (`source`, `dest`, `left`, `chunkSize` tại `L543-L551`).
                         ◄── Trả về (Return): `E_OK` về `WriteAdminData()`.
                     - Caller nhận `ret == E_OK`: thực thi `AdminFls.State++;` (`Fee.c:L901`) rồi gọi `Irq_Restore(state)`. *(Lưu ý `Ctrl + Shift + F`: `Fee.c` **không** có lệnh gán tường minh hằng `FEE_WRITE_ADMIN_DATA_WAIT` — do `WriteStartJob()` tại `Fee.c:L925` đã đặt `AdminFls.State = FEE_WRITE_ADMIN_DATA;`, phép tăng enum `AdminFls.State++;` tại `Fee.c:L901` tự động nhảy sang phần tử kế tiếp là `FEE_WRITE_ADMIN_DATA_WAIT` trong `CurrentJobStateType` tại `Fee.c:L302-L303`.)*
                     ◄── Trả về (Return): `void` (`WriteAdminData` -> `WriteStartJob` -> `Idle` -> `Fee_MainFunction` kết thúc về `runMemory()`).

      3. `SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394` -> `Fls_MainFunction()`):
         - Được `runMemory()` gọi nối tiếp ngay sau khi `Fee_MainFunction()` thoát ra (vẫn trong **cùng nhịp 10ms**).
         - Phát hiện `Fls_Global.status` bằng `MEMIF_BUSY` và `Fls_Global.jobType` bằng `FLS_JOB_WRITE` (`stm32f1/mcal/Fls.c:L421, L426, L497`): lúc này MCAL mới **THỰC SỰ ghi mảnh đầu tiên (Chunk #1)**:
           * **Target B — Silicon STM32F107VC (`stm32f1/mcal/Fls.c:L419, L497-L553`):**
             - Tính kích thước mảnh ghi: `currentChunk = Fls_Global.chunkSize` (giới hạn `<= remainingBytes`, mặc định `8` bytes = 4 half-word 16-bit tại `L499-L503`).
             ──► Gọi: `FLASH_Unlock();` (`L508`) — mở khóa FPEC bằng 2 khóa `0x45670123` / `0xCDEF89AB` vào `FLASH->KEYR`.
             - Vòng lặp `while (bytesWritten < currentChunk)` (`L514-L528`): ghép 2 byte thành `dataHalfWord` (16-bit):
             ──► Gọi hàm chạy trong SRAM: `Fls_LL_ProgramHalfWord_RAM(Fls_Global.flashPhysicalAddr + bytesWritten, dataHalfWord);` (`L522` -> `L178-L205`)
                 - Chờ `while ((FLASH->SR & FLASH_SR_BSY) != 0)` (`L183`), bật `FLASH->CR |= FLASH_CR_PG;` (`L186`), nạp `*(__IO uint16_t*)Address = Data;` (`L189`), chờ bit `FLASH_SR_BSY` về `0` ngay trên SRAM (`L192`, tránh RWW Stall khi CPU fetch lệnh từ ROM), rồi tắt `FLASH->CR &= ~FLASH_CR_PG;` (`L202`).
                 ◄── Trả về (Return): `FLASH_COMPLETE` (tăng `bytesWritten += 2;`).
             ──► Gọi: `FLASH_Lock();` (`L533`) — khóa lại FPEC ngay lập tức sau khi xong 1 chunk 8 bytes.
             - Cập nhật tiến độ cho chu kỳ kế tiếp (`L537-L539`): tăng `Fls_Global.flashPhysicalAddr` và `Fls_Global.writeSourcePtr` thêm `bytesWritten`, trừ `Fls_Global.remainingBytes` đi `bytesWritten`.
             - Kiểm tra hoàn tất (`L542-L552`): nếu ngay Chunk #1 đã khiến `if (Fls_Global.remainingBytes == 0)` thì gán `Fls_Global.status` bằng `MEMIF_IDLE`, `Fls_Global.jobResultType` bằng `MEMIF_JOB_OK`, `Fls_Global.jobType` bằng `FLS_JOB_NONE` (và gọi `FlsJobEndNotification()` nếu cấu hình); nếu vẫn còn byte dư thì giữ `MEMIF_BUSY` để chu kỳ 10ms sau ghi tiếp.
           * **Target A — Mô phỏng POSIX (`posix/mcal/Fls.c:L601, L764-L835`):**
             - Mở tệp ảnh Flash giả lập `vfs_fopen(FLASH_IMG,"rb+")` (`L807`), định vị `vfs_fseek(fp,Fls_Global.flashWriteInfo.pDest,SEEK_SET)` (`L813`), ghi `chunkSize` byte bằng `vfs_fwrite(buffer,chunkSize,1,fp)` (`L815`), đóng tệp và trừ `Fls_Global.flashWriteInfo.left` đi `chunkSize` (`L820`).
         ◄── Trả về (Return): `void` về `runMemory()` -> kết thúc phần Memory của nhịp 10ms, nhả CPU sớm cho các tác vụ BSW/SWC khác.

─── [CONTEXT: TASK(SchM_BswService) — Call #3..#K (10ms/lần) | Fls Chunking 8B & 3 pha của Fee] ───

   e) Vòng lặp Chunking & chuyển pha của `Fee` (mỗi chu kỳ 10ms của `runMemory()`):
      - `Fls_MainFunction()` mở khóa FPEC, ghi tiếp từng chunk 8 bytes và khóa FPEC lại rồi trả CPU cho RTOS.
      - Mỗi khi `Fls` hoàn tất 1 chặng nhỏ, `Fee_MainFunction()` tự động tiến tiếp đủ 3 bước ghi vật lý của 1 block:
        `WriteAdminData()` (`Fee.c:L899`, ghi header; tăng ngầm `AdminFls.State++;` tại `L901` sang `FEE_WRITE_ADMIN_DATA_WAIT`) -> `WriteData()` (`Fee.c:L934`, ghi dữ liệu Freeze Frame; đặt `AdminFls.State = FEE_WRITE_DATA_WAIT;` tại `L936`) -> `WriteDataWait()` (`Fee.c:L968`, đặt `AdminFls.State = FEE_WRITE_ADMIN_ID;`) gọi `WriteAdminId()` (`Fee.c:L949`, chốt commit block; tăng ngầm `AdminFls.State++;` tại `L951` sang `FEE_WRITE_ADMIN_ID_WAIT`).

   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU / POSIX           │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Nhận lệnh bất đồng bộ (chưa ghi):          │ • Nhận lệnh bất đồng bộ (chưa ghi):          │
   │   - `Fls_Write()` (`posix/mcal/Fls.c:L512`)  │   - `Fls_Write()` (`stm32f1/mcal/Fls.c:L281`)│
   │     đặt `MEMIF_BUSY`, trả `E_OK` ngay.       │     lưu `Fls_Global`, đặt `BUSY`, trả `E_OK`.│
   │ • Thực thi nền mỗi 10ms trong `runMemory()`: │ • Thực thi nền mỗi 10ms trong `runMemory()`: │
   │   - `Fls_MainFunction()` (`L601`) ghi dữ liệu│   - `Fls_MainFunction()` (`L419`) mở khóa    │
   │     vào vùng RAM/file giả lập Flash.         │     `FLASH_Unlock()`, gọi hàm SRAM           │
   │ • Chốt job khi `remainingBytes == 0`:        │     `Fls_LL_ProgramHalfWord_RAM()` (`L178`)  │
   │   `Fls_Global.jobResultType = MEMIF_JOB_OK`  │     ghi đúng 1 chunk 8B rồi `FLASH_Lock()`.  │
   │                                              │ • Chốt job khi `remainingBytes == 0`:        │
   │                                              │   `Fls_Global.jobResultType = MEMIF_JOB_OK`  │
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘

─── [CONTEXT: TASK(SchM_BswService) — Call #N | runMemory(): NVM -> FEE -> FLS (Chốt Fls)] ───────

   f) Chuỗi chốt Job 3 nhịp từ `Fls` -> `Fee` -> `NvM`:

      1. **Nhịp `Call #N` (`runMemory()` tại `SchM.c:L389-L396`):**
         - `1. SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`) & `2. SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`): vẫn thấy tầng dưới đang bận nên thoát sớm.
         - `3. SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`): `Fls_MainFunction()` ghi xong mảnh cuối của `WriteAdminId`:
           * Khi `if (Fls_Global.remainingBytes == 0)` (`stm32f1/mcal/Fls.c:L542`; trên POSIX là `if (Fls_Global.flashWriteInfo.left == 0)` tại `posix/mcal/Fls.c:L791`): chuyển `Fls_Global.status` về `MEMIF_IDLE`, gán `Fls_Global.jobResultType` bằng `MEMIF_JOB_OK`, `Fls_Global.jobType` về `FLS_JOB_NONE` (`stm32f1/mcal/Fls.c:L544-L546`).
           * Nếu bật Notification mode: gọi `Fls_Global.config->FlsJobEndNotification();` (`stm32f1/mcal/Fls.c:L550`) -> `Fee_JobEndNotification()` (`Fee.c:L1783`) đặt `FlsJobReady = TRUE;`.
         ◄── Trả về (Return): `void` về `runMemory()` (`Fee` và `NvM` sẽ đọc kết quả ở nhịp sau).

─── [CONTEXT: TASK(SchM_BswService) — Call #N+1 (+10ms) | runMemory(): NVM -> FEE -> FLS (Chốt Fee)] ───

      2. **Nhịp `Call #N+1` (`runMemory()` tại `SchM.c:L389-L396`):**
         - `1. SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`): chạy trước vẫn thấy `Fee` chưa chốt (`MEMIF_JOB_PENDING`) nên thoát sớm.
         - `2. SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`): `Fee_MainFunction()` (`Fee.c:L1639`) vào nhánh `case FEE_WRITE_ADMIN_ID_WAIT:` (`Fee.c:L1702-L1704`):
           *(Lưu ý `Ctrl + Shift + F`: `Fee.c` **không** có lệnh gán tường minh hằng `FEE_WRITE_ADMIN_ID_WAIT` — trạng thái này được chuyển ngầm 2 bước: `WriteDataWait()` tại `Fee.c:L968` gán `AdminFls.State = FEE_WRITE_ADMIN_ID;` rồi gọi `WriteAdminId()`, sau đó khi `FLS_WRITE(...)` trả `E_OK`, câu lệnh `AdminFls.State++;` tại `Fee.c:L951` tăng chỉ số enum lên phần tử liền sau là `FEE_WRITE_ADMIN_ID_WAIT` trong `CurrentJobStateType` tại `Fee.c:L306-L307`.)*
         ──► Gọi: `WriteAdminIdWait();` (`Fee.c:L1703` -> định nghĩa tại `Fee.c:L1016-L1041`)
             - `if (CheckFlsJobFinished())` (`Fee.c:L1018`) trả `TRUE` -> `writeResult = Fls_GetJobResult();` (`Fee.c:L1019`) nhận `MEMIF_JOB_OK`.
             - Cập nhật bảng ánh xạ địa chỉ block mới: `AdminFls.BlockDescrTbl[CurrentJob.Write.BlockIdx].BlockDataAddress = AdminFls.Write.NewBlockDataAddress;` (`Fee.c:L1025`).
             - Xóa cờ chờ ghi: `AdminFls.pendingJob &= ~PENDING_WRITE_JOB;` (`Fee.c:L1027`).
             ──► Gọi: `FinishJob(MEMIF_JOB_OK);` (`Fee.c:L1028` -> định nghĩa tại `Fee.c:L538-L553`)
                 - Đưa `Fee` về rảnh: `AdminFls.State = FEE_IDLE;` (`Fee.c:L541`), `SET_FEE_STATUS(MEMIF_IDLE);` (`L542`), `SET_FEE_JOBRESULT(jobResult);` (`L543` -> từ thời điểm này `Fee_GetJobResult()` mới trả `MEMIF_JOB_OK`).
                 - Nếu có callback (`Fee.c:L545`):
                 ──► Gọi: `Fee_Config.General.NvmJobEndCallbackNotificationCallback();` (`Fee.c:L546` -> ánh xạ tới `NvM_JobEndNotification` tại `NvM.c:L2073-L2081`)
                     - Cập nhật cờ `MemIfJobAdmin.JobFinished = TRUE;`, `MemIfJobAdmin.JobStatus = E_OK;`, `MemIfJobAdmin.JobResult = MemIf_GetJobResult(nvmBlock->NvramDeviceId);` (`NvM.c:L2077-L2079`). *(Lưu ý: hàm callback này chỉ dựng cờ, CHƯA đổi `admPtr->ErrorStatus` sang `NVM_REQ_OK`.)*
                 ◄── Trả về (Return): `void` về `FinishJob` -> về `WriteAdminIdWait`.
             - Dịch chuyển 2 con trỏ đầu ghi `AdminFls.Write.NewBlockDataAddress` và `AdminFls.Write.NewBlockAdminAddress` (`Fee.c:L1037-L1039`) cho lần ghi tiếp theo.
         ◄── Trả về (Return): `void` về `Fee_MainFunction()` -> về `runMemory()`.
         - `3. SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`): đang ở `MEMIF_IDLE` -> thoát ngay.

─── [CONTEXT: TASK(SchM_BswService) — Call #N+2 (+20ms) | runMemory(): NVM -> FEE -> FLS (Chốt NvM)] ───

      3. **Nhịp `Call #N+2` (`runMemory()` tại `SchM.c:L389-L396`):**
         - `1. SCHM_MAINFUNCTION_NVM()` (`SchM.c:L390`): `NvM_MainFunction()` (`NvM.c:L1887-L1963`) vào `case NVM_WRITE_BLOCK:` (`NvM.c:L1960`):
         ──► Gọi: `DriveBlock(nvmBlock,admBlock, qEntry.dataPtr, true /*write*/, false , false );` (`NvM.c:L1961`)
             - Vào nhánh `case BLOCK_STATE_MEMIF_PROCESS:` (`NvM.c:L847`):
             ──► Gọi: `MemIf_GetJobResult(bPtr->NvramDeviceId)` (`NvM.c:L850` -> `Fee_GetJobResult`), nhận `MEMIF_JOB_OK`.
             - Khớp `} else if( MEMIF_JOB_OK == jobResult )` (`NvM.c:L854`) -> chốt trạng thái block (`NvM.c:L857-L859`):
               `admPtr->BlockState = BLOCK_STATE_MEMIF_REQ;` | `admPtr->ErrorStatus = NVM_REQ_OK;` ✔ | `blockDone = 1;`
             - Khối `if( blockDone  )` (`NvM.c:L1150-L1188`): xóa `admPtr->BlockChanged = FALSE;` (`L1155`), bật `admPtr->BlockValid = TRUE;` (`L1156`), gọi `bPtr->SingleBlockCallback(serviceId, admPtr->ErrorStatus);` nếu có (`L1162`), và đưa NvM về rảnh: `nvmState = NVM_IDLE;` (`L1185`), `nvmSubState = 0;` (`L1186`).
         ◄── Trả về (Return): `void` về `NvM_MainFunction()` -> hoàn tất toàn bộ chu trình lưu Freeze Frame xuống Flash *(chi tiết toàn bộ 4 giai đoạn Memory Stack xem thêm tại Mục 4.3)*.
         - `2. SCHM_MAINFUNCTION_FEE()` (`SchM.c:L392`) & `3. SCHM_MAINFUNCTION_FLS()` (`SchM.c:L394`): đều đang rảnh -> thoát ngay.

==================================================================================================
  GIAI ĐOẠN 4: TRUY VẤN ĐỌC & XÓA MÃ LỖI TỪ DCM QUA GIAO THỨC UDS 0x19 VÀ 0x14
==================================================================================================

─── [CONTEXT: CAN RX ISR (Async) | Tiếp nhận UDS 0x19 vào bộ đệm Dcm_Dsl (CAN ID 0x731)] ─────────

7. [TRUY VẤN ĐỌC MÃ LỖI UDS SID 0x19 (ReadDTCInformation - SubFunction 0x02 reportDTCByStatusMask)]
   a) Thiết bị chẩn đoán Diagnostic Tester phát khung CAN ID `0x731` (`CanIf_Cfg.c:L304`) mang payload:
      `[0x03, 0x19, 0x02, 0xFF]` (Single Frame 3 byte: SID `0x19`, Sub-function `0x02`, StatusMask `0xFF`).
      - Chuỗi ngắt `CanIf -> CanTp -> PduR -> Dcm_Dsl` nạp dữ liệu vào `externalRxBuffer` và dựng cờ `dsdDslDataIndication` bằng `TRUE` qua `DsdDslDataIndication` (`Dcm_Dsd.c:L391`), rồi giải phóng ngăn xếp ISR về RTOS *(chi tiết từng hàm tầng CAN/CanTp/Dsl xem tại Mục 3 — Flow 1)*.

─── [CONTEXT: TASK(SchM_BswService) — Call kế tiếp | Dcm_MainFunction(): DsdMain -> Dsp -> DslMain] ───

   b) Điều phối dịch vụ trong `Dcm_MainFunction()` (`SchM.c:L526` -> `Dcm.c:L97-L104`):
      - `Dcm_MainFunction()` gọi nối tiếp 3 hàm ngang hàng trong **cùng 1 nhịp 10ms**: `DsdMain();` (`Dcm.c:L101`) -> `DspMain();` (`L102`) -> `DslMain();` (`L103`).
      ──► Gọi: `DsdMain();` (`Dcm.c:L101` -> `Dcm_Dsd.c:L291-L297`)
          - Thấy `if (dsdDslDataIndication)` (`L293`), hạ `dsdDslDataIndication = FALSE;` (`L294`):
          ──► Gọi: `DsdHandleRequest();` (`Dcm_Dsd.c:L295` -> `Dcm_Dsd.c:L300-L360`)
              - Đọc `currentSid = msgData.pduRxData->SduDataPtr[0];` (`L305`, nhận giá trị `0x19`), kiểm tra bảng dịch vụ `lookupSid`, Session và Security (`L310-L331`).
              ──► Gọi: `selectServiceFunction(currentSid);` (`Dcm_Dsd.c:L332` -> `Dcm_Dsd.c:L89-L257`)
                  - Khớp nhánh `case SID_READ_DTC_INFORMATION:` (`Dcm_Dsd.c:L113-L115`).
                    *(Lưu ý `Ctrl + Shift + F`: `Dcm_Dsd.c` không viết trực tiếp hằng hex `0x19` mà dùng macro `SID_READ_DTC_INFORMATION` định nghĩa bằng `0x19` tại `Dcm_Internal.h:L62`.)*
                  ──► Gọi: `DspUdsReadDtcInformation(msgData.pduRxData, msgData.pduTxData);` (`Dcm_Dsd.c:L114` -> `Dcm_Dsp.c:L1172-L1255`)
                      - Kiểm tra độ dài `pduRxData->SduLength == sduLength[subFunctionNumber]` (cả hai đều bằng `3`, `Dcm_Dsp.c:L1184`), khớp `case 0x02:` (`L1194`):
                      ──► Gọi: `responseCode = udsReadDtcInfoSub_0x02_0x0A_0x0F_0x13_0x15(pduRxData, pduTxData);` (`Dcm_Dsp.c:L1199` -> `Dcm_Dsp.c:L789-L877`)

   c) Thiết lập bộ lọc & đọc Availability Mask trong `udsReadDtcInfoSub_0x02_0x0A_0x0F_0x13_0x15` (`Dcm_Dsp.c:L809-L856`):
      - Khớp `case 0x02:` (`Dcm_Dsp.c:L811`):
      ──► Gọi: `setDtcFilterResult = Dem_SetDTCFilter(pduRxData->SduDataPtr[2], DEM_DTC_KIND_ALL_DTCS, DEM_DTC_ORIGIN_PRIMARY_MEMORY, DEM_FILTER_WITH_SEVERITY_NO, VALUE_IS_NOT_USED, DEM_FILTER_FOR_FDC_NO);` (`Dcm_Dsp.c:L812` -> `Dem.c:L2889-L2930`)
          - Nhiệm vụ: Kiểm tra tham số hợp lệ, lưu `dtcFilter.dtcStatusMask = dtcStatusMask & dtcStatusAvailabilityMask;` (`Dem.c:L2917`, bằng `0xFF`) và `dtcFilter.faultIndex = DEM_MAX_NUMBER_EVENT;` (`Dem.c:L2923`, bằng `12` theo `Dem_Cfg.h:L27`).
          ◄── Trả về (Return): `return returnCode;` (`Dem.c:L2929` — giá trị `DEM_FILTER_ACCEPTED`, khởi tạo tại `L2896`).
      - Caller kiểm tra `if (setDtcFilterResult == DEM_FILTER_ACCEPTED)` (`Dcm_Dsp.c:L836`):
      ──► Gọi: `result = Dem_GetDTCStatusAvailabilityMask(&dtcStatusMask);` (`Dcm_Dsp.c:L848` -> `Dem.c:L2868-L2882`)
          - Gán `*dtcStatusMask` bằng `DEM_DTC_STATUS_AVAILABILITY_MASK` (`0xFF`, `Dem.c:L2870-L2879`).
          ◄── Trả về (Return): `return E_OK;` (`Dem.c:L2881`).
      - DSP điền 2 byte tiêu đề sau SID: `txData->reportType = pduRxData->SduDataPtr[1];` (`0x02`, `Dcm_Dsp.c:L854`) và `txData->dtcStatusAvailabilityMask = dtcStatusMask;` (`0xFF`, `Dcm_Dsp.c:L855`).

   d) Vòng lặp trích xuất danh sách DTC từ RAM `eventStatusBuffer[]` (`Dcm_Dsp.c:L857-L876`):
      ──► Gọi: `getNextFilteredDtcResult = Dem_GetNextFilteredDTC(&dtc, &dtcStatus);` (`Dcm_Dsp.c:L858, L863` -> `Dem.c:L3006-L3036`)
          - Quét lùi mảng RAM `eventStatusBuffer[]` (`Dem.c:L199`, `L3013-L3024`, không chạm Flash):
            *(Vì sao đọc RAM mà vẫn có lỗi lịch sử dưới Flash: mã số DTC tĩnh `0x180001` nằm cố định trong Flash `.rodata` tại `Dem_Cfg.c:L66-L71` được trỏ qua `eventParamRef->DTCClassRef->DTC`; còn trạng thái lỗi lịch sử dưới Flash đã được kéo lên RAM `eventStatusBuffer[]` từ lúc Startup qua `NvM_ReadAll()` -> `Dem_Init()` [`copyNvmMirror` + `mergeEventStatusRec` tại `Dem.c:L2488, L2532`, xem Mục 5.5.0], nên trong lúc xe chạy RAM luôn là bản mới nhất chứa cả lỗi cũ lẫn lỗi mới.)*
            Khi khớp `AIRBAG_FAILED` (`.DTC=0x180001,` tại `Dem_Cfg.c:L68`), gán `*dtc` bằng `0x180001` (`Dem.c:L3018`) và `*dtcStatus` bằng `eventStatusExtended` (`Dem.c:L3019` — bằng `0x2F` nếu đã đủ 8 chu kỳ bật Bit 3 `ConfirmedDTC`, hoặc `0x27` ở chu kỳ đầu tiên).
          ◄── Trả về (Return): `return returnCode;` (`Dem.c:L3035` — lần khớp trả `DEM_FILTERED_OK`, khởi tạo tại `L3008`; khi hết bảng đặt `returnCode = DEM_FILTERED_NO_MATCHING_DTC;` tại `L3028` rồi trả tại `L3035`).
      - Bên trong vòng lặp `while (getNextFilteredDtcResult == DEM_FILTERED_OK)` (`Dcm_Dsp.c:L859-L864`):
        ──► Gọi: `udsReportDtc(dtc, (uint8*)&txData->dtcAndStatusRecord[nrOfDtcs]);` (`Dcm_Dsp.c:L860` -> `Dcm_Dsp.c:L695-L703`) — tách 3 byte `0x18`, `0x00`, `0x01` theo chuẩn UDS `DEM_ISO14229_1`.
        ◄── Trả về (Return): `void`.
        - Gán `txData->dtcAndStatusRecord[nrOfDtcs].statusOfDtc = dtcStatus;` (`0x2F`, `Dcm_Dsp.c:L861`), tăng `nrOfDtcs++;` (`L862`).
      - Kết thúc vòng lặp, DSP tính tổng chiều dài khung phản hồi:
        `pduTxData->SduLength = (PduLengthType)(3 + (nrOfDtcs * sizeof(dtcAndStatusRecordType)));` (`7` byte, `Dcm_Dsp.c:L870`).
      ◄── Trả về (Return): `return responseCode;` (`DCM_E_POSITIVE_RESPONSE`, `Dcm_Dsp.c:L876` về `DspUdsReadDtcInformation` tại `L1199`).

   e) DSD ghép byte Positive Response SID `0x59` & DSL phát gói phản hồi ra CAN (`Dcm_Dsp.c:L1254` -> `Dcm_Dsd.c:L364` -> `Dcm_Dsl.c:L358, L593`):
      - `DspUdsReadDtcInformation` kết thúc `switch`, chuyển quyền đóng gói cuối về tầng **DSD** *(chính DSD mới ghi byte `0x59`, không phải DSP)*:
      ──► Gọi: `DsdDspProcessingDone(responseCode);` (`Dcm_Dsp.c:L1254` -> `Dcm_Dsd.c:L364-L381`)
          - Khớp `if (responseCode == DCM_E_POSITIVE_RESPONSE)` (`L366`), ghép SID hồi đáp:
            `msgData.pduTxData->SduDataPtr[0] = currentSid | SID_RESPONSE_BIT;` (`Dcm_Dsd.c:L369`, với `SID_RESPONSE_BIT` bằng `0x40` tại `Dcm_Internal.h:L92` -> `0x19 | 0x40` thành `0x59`). Bộ đệm Tx lúc này đủ 7 byte `[0x59, 0x02, 0xFF, 0x18, 0x00, 0x01, 0x2F]`.
          ──► Gọi: `DslDsdProcessingDone(msgData.rxPduId, DSD_TX_RESPONSE_READY);` (`Dcm_Dsd.c:L370` -> `Dcm_Dsl.c:L358-L384`)
              - Đặt cờ kích phát: `runtime->externalTxBufferStatus = DSD_PENDING_RESPONSE_SIGNALED;` (`Dcm_Dsl.c:L372`).
              ◄── Trả về (Return): `void` (`DslDsdProcessingDone` -> `DsdDspProcessingDone` -> `DspUdsReadDtcInformation` -> `selectServiceFunction` -> `DsdHandleRequest` -> `DsdMain` unwind về `Dcm_MainFunction()`).
      - **Ngay tiếp theo trong cùng nhịp `Dcm_MainFunction()`**, `DslMain();` (`Dcm.c:L103` -> `Dcm_Dsl.c:L527`) chạy vào `case DSD_PENDING_RESPONSE_SIGNALED:` (`Dcm_Dsl.c:L593`):
        - Chuyển `runtime->externalTxBufferStatus = DCM_TRANSMIT_SIGNALED;` (`Dcm_Dsl.c:L609`):
        ──► Gọi: `transmitResult = PduR_DcmTransmit(txPduId, &runtime->diagnosticResponseFromDsd);` (`Dcm_Dsl.c:L610`) -> đẩy xuống `CanTp -> CanIf -> CAN Tx` (CAN ID `0x732`, `CanIf_Cfg.c:L130`) và khép kín vòng `TxConfirmation` -> `DslTxConfirmation` giải phóng bộ đệm *(chi tiết tầng Tx & Confirmation xem tại Mục 3 — Flow 1)*.
        ◄── Trả về (Return): `E_OK` về `DslMain()` -> thoát `Dcm_MainFunction()`.

─── [CONTEXT: CAN RX ISR (Async) | Tiếp nhận UDS 0x14 vào bộ đệm Dcm_Dsl (CAN ID 0x731)] ─────────

8. [TRUY VẤN XÓA MÃ LỖI UDS SID 0x14 (ClearDiagnosticInformation)]
   a) Thiết bị chẩn đoán Diagnostic Tester phát khung CAN ID `0x731` (`CanIf_Cfg.c:L304`) mang payload:
      `[0x04, 0x14, 0xFF, 0xFF, 0xFF]` (Single Frame 4 byte: SID `0x14`, GroupOfDTC `0xFFFFFF` — xóa toàn bộ nhóm DTC).
      - Ngắt Rx nạp dữ liệu vào `externalRxBuffer` và bật cờ `dsdDslDataIndication` bằng `TRUE` qua `DsdDslDataIndication` (`Dcm_Dsd.c:L391`), rồi unwind ISR về RTOS.

─── [CONTEXT: TASK(SchM_BswService) — Call kế tiếp | Dcm_MainFunction(): DsdMain -> Dsp -> DslMain] ───

   b) Điều phối dịch vụ trong `Dcm_MainFunction()` (`SchM.c:L526` -> `Dcm.c:L97-L104`):
      - `DsdMain()` (`Dcm.c:L101`) -> `DsdHandleRequest()` (`Dcm_Dsd.c:L300`) -> `selectServiceFunction(currentSid);` (`Dcm_Dsd.c:L332` -> `L89`):
        - Khớp nhánh `case SID_CLEAR_DIAGNOSTIC_INFORMATION:` (`Dcm_Dsd.c:L107-L109`).
          *(Lưu ý `Ctrl + Shift + F`: `Dcm_Dsd.c` không viết trực tiếp hằng hex `0x14` mà dùng macro `SID_CLEAR_DIAGNOSTIC_INFORMATION` định nghĩa bằng `0x14` tại `Dcm_Internal.h:L61`.)*
      ──► Gọi: `DspUdsClearDiagnosticInformation(msgData.pduRxData, msgData.pduTxData);` (`Dcm_Dsd.c:L108` -> `Dcm_Dsp.c:L662-L690`)
          - Kiểm tra `if (pduRxData->SduLength == 4)` (`Dcm_Dsp.c:L668`), giải mã 3 byte DTC:
            `dtc = BYTES_TO_DTC(pduRxData->SduDataPtr[1], pduRxData->SduDataPtr[2], pduRxData->SduDataPtr[3]);` (`Dcm_Dsp.c:L669` -> giá trị `0xFFFFFF`, tương ứng `DEM_DTC_GROUP_ALL_DTCS`).
          ──► Gọi: `result = Dem_ClearDTC(dtc, DEM_DTC_KIND_ALL_DTCS, DEM_DTC_ORIGIN_PRIMARY_MEMORY);` (`Dcm_Dsp.c:L671` -> `Dem.c:L3053-L3117`)

   c) `Dem_ClearDTC` (`Dem.c:L3053-L3117`) dọn sạch RAM và kích hoạt đồng bộ xóa Flash bất đồng bộ:
      - Quét toàn bộ mảng `eventStatusBuffer[]` (`for (i = 0; i < DEM_MAX_NUMBER_EVENT; i++)`, `Dem.c:L3061`), khớp `case DEM_DTC_ORIGIN_PRIMARY_MEMORY:` (`L3078`):
        * Gọi callback thông báo SWC qua con trỏ hàm: `eventParam->CallbackInitMForEFnc(DEM_INIT_MONITOR_CLEAR);` (`Dem.c:L3081` -> `diag_app.c:L130`).
          *(Lưu ý `Ctrl + Shift + F`: không có lời gọi trực tiếp `Dem_CallbackInitMForEFnc_AIRBAG_FAILED` trong `Dem.c` — con trỏ hàm này được gắn tĩnh trong cấu hình `.CallbackInitMForEFnc=Dem_CallbackInitMForEFnc_AIRBAG_FAILED,` tại `Dem_Cfg.c:L245`.)*
        * Xóa RAM sự kiện & dựng cờ đồng bộ: `deleteEventPriMem(eventParam);` (`Dem.c:L3082` -> `Dem.c:L1339-L1358`; gán `EventIsModified = TRUE;` tại `Dem.c:L1353`).
        * Xóa Freeze Frame RAM: `deleteFreezeFrameDataPriMem(eventParam);` (`Dem.c:L3083` -> `Dem.c:L1756-L1771`).
        * Xóa Extended Data RAM: `deleteExtendedDataPriMem(eventParam);` (`Dem.c:L3084` -> `Dem.c:L1430-L1448`).
        * Reset 8-bit Status Byte về trạng thái ban đầu (`0x50`): `resetEventStatusRec(eventParam);` (`Dem.c:L3085` -> `Dem.c:L724-L744`).
        * Đẩy yêu cầu ghi đè xóa Freeze Frame sang `NvM`: `storeFreezeFrameDataPerMem();` (`Dem.c:L3086` -> `Dem.c:L1733-L1752`).
      ◄── Trả về (Return): `return returnCode;` (`Dem.c:L3116` — giá trị `DEM_CLEAR_OK`, khởi tạo tại `L3055`, về `DspUdsClearDiagnosticInformation` tại `Dcm_Dsp.c:L671`).

   d) Đóng gói Positive Response `0x54`, phát ra CAN & đồng bộ xóa Flash ở nền (`Dcm_Dsp.c:L673-L680` -> `Dcm_Dsd.c:L364` -> `Dcm_Dsl.c:L593`):
      - `DspUdsClearDiagnosticInformation` khớp `case DEM_CLEAR_OK:` (`Dcm_Dsp.c:L675`), đặt `pduTxData->SduLength = 1;` (`Dcm_Dsp.c:L677`):
      ──► Gọi: `DsdDspProcessingDone(DCM_E_POSITIVE_RESPONSE);` (`Dcm_Dsp.c:L678` -> `Dcm_Dsd.c:L364-L381`)
          - **DSD** gán byte hồi đáp: `msgData.pduTxData->SduDataPtr[0] = currentSid | SID_RESPONSE_BIT;` (`Dcm_Dsd.c:L369` -> `0x14 | 0x40` thành `0x54`), rồi gọi `DslDsdProcessingDone(msgData.rxPduId, DSD_TX_RESPONSE_READY);` (`Dcm_Dsd.c:L370` -> `Dcm_Dsl.c:L358`, đặt `runtime->externalTxBufferStatus = DSD_PENDING_RESPONSE_SIGNALED;` tại `L372`).
          ◄── Trả về (Return): `void` (unwind `DslDsdProcessingDone` -> `DsdDspProcessingDone` -> `DspUdsClearDiagnosticInformation` -> `selectServiceFunction` -> `DsdHandleRequest` -> `DsdMain` về `Dcm_MainFunction()`).
      - **Ngay trong cùng nhịp `Dcm_MainFunction()`**, `DslMain();` (`Dcm.c:L103`) phát khung phản hồi `[0x01, 0x54]` qua `PduR_DcmTransmit(txPduId, &runtime->diagnosticResponseFromDsd);` (`Dcm_Dsl.c:L610`) ra CAN ID `0x732` và hoàn tất `TxConfirmation` giải phóng bộ đệm.
      - **Lưu ý tính bất đồng bộ của Flash:** Tại thời điểm Tester nhận `[0x01, 0x54]`, toàn bộ bảng RAM (`eventStatusBuffer[]`, `priMem*Buffer[]`) đã sạch ngay lập tức; còn thao tác ghi đè xóa `priMemEventBuffer[]` (qua cờ `EventIsModified` trong `Dem_MainFunction()` tại `Dem.c:L2625-L2627`) và `FreezeFrame` xuống Flash vật lý tiếp tục chạy nền qua `runMemory()` (`NvM -> Fee -> Fls`) theo đúng cơ chế của Giai đoạn 3 ở các nhịp 10ms kế tiếp!
```

#### 💡 Tổng Hợp Bản Chất Chu Trình Báo Lỗi `AIRBAG_FAILED` (SWC $\rightarrow$ DEM $\rightarrow$ Flash $\rightarrow$ UDS)

> **🎯 Một câu chốt bản chất:** Để SWC an toàn (như túi khí) báo lỗi tức thì mà không bị kẹt chờ thao tác ghi Flash chậm, `DEM` **tách việc lọc nhiễu và cập nhật cờ lỗi trên RAM (`Dem_ReportErrorStatus`) khỏi việc đồng bộ xuống Flash ở nền (`Dem_MainFunction`)**, đồng thời cho phép Tester đọc ngay từ RAM (`0x19`) hoặc xóa đồng bộ cả RAM lẫn Flash (`0x14`).

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Chênh lệch tốc độ Task an toàn vs ghi Flash (chủ đạo):** Ghi Flash mất hàng chục mili-giây; Task túi khí không thể đứng chờ $\Rightarrow$ `Dem_ReportErrorStatus()` chỉ lọc nhiễu và ghi RAM rồi trả về ngay, để `Dem_MainFunction()` đẩy xuống Flash ở nền.<br>• **Chống báo giả & bảo toàn lỗi nguy hiểm:** Cần loại bỏ nhiễu điện trước khi chốt `DEM_CONFIRMED_DTC` và giữ vĩnh viễn lỗi an toàn $\Rightarrow$ chạy `preDebounceCounterBased()` và tắt tự xóa bằng `.HealingAllowed` đặt `FALSE`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Báo lỗi & lọc trên RAM (`Dem_ReportErrorStatus`):** `handleEvent()` kiểm tra chu kỳ `DEM_IGNITION` đã mở, chạy `preDebounceCounterBased()`, cập nhật `eventStatusBuffer[]` / `priMemFreezeFrameBuffer[]`, bật cờ `FFIsModified` / `EventIsModified` rồi trả về ngay.<br>• **Chặng 2 — Ghi nền xuống Flash (`Dem_MainFunction` $\rightarrow$ `Fee`):** Ở chu kỳ nền, `DEM` đối chiếu `memcmp()` và gọi `writeNvmMirror()` đẩy thay đổi sang RAM Mirror để `NvM`/`Fee`/`Fls` ghi dần xuống Flash.<br>• **Chặng 3 — Phục vụ UDS (`0x19` & `0x14`):** Tester đọc `0x19 0x02` lấy trực tiếp từ `eventStatusBuffer[]` trên RAM; còn xóa `0x14` gọi `Dem_ClearDTC()` để xóa sạch cả RAM lẫn block lưu trên Flash. |
| **3. Lợi ích đạt được** | • **Không chặn luồng an toàn & giảm mòn Flash:** SWC trả về ngay ở tốc độ RAM, và Flash chỉ bị ghi khi dữ liệu thực sự thay đổi.<br>• **Phân tách rõ lỗi tức thì vs lỗi lịch sử:** Phân biệt rạch ròi cờ đang lỗi (`DEM_TEST_FAILED`) với cờ đã xác nhận lưu lâu dài (`DEM_CONFIRMED_DTC`). |

---

### 5.6 Bản Đồ Liên Kết Cấu Hình ARXML & Mã Nguồn Sinh Ra Cho Phân Hệ DEM (1:1 Mapping)

Trong file cấu hình chuẩn sau tiền xử lý [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L1069-L1163`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L1069-L1163), toàn bộ các container XML của DEM được định nghĩa chặt chẽ để bộ sinh mã (Code Generator) chuyển đổi 1:1 sang cấu hình tĩnh trong [`Dem_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h) và [`Dem_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c).

#### 1. Trích Dẫn Cấu Hình ARXML Nguyên Văn (Verbatim Copy 100% - Khả Kiểm Bằng Ctrl+F):

> 📄 **Trích dẫn từ file ARXML chuẩn trên đĩa:** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml: L1069-L1163`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L1069-L1163)

```xml
    <SHORT-NAME>Dem</SHORT-NAME>
    <General Comment="DEM_MAX_NUMBER_FF_DATA_PRI_MEM must be the size value of DemFreezeFrame" DEM_CLEAR_ALL_EVENTS="OFF" DEM_DTC_STATUS_AVAILABILITY_MASK="0xFF" DEM_MAX_NUMBER_FF_DATA_PRI_MEM="5" DEM_OBD_SUPPORT="OFF" DEM_PTO_SUPPORT="OFF" DEM_TYPE_OF_DTC_SUPPORTED="0x01" DEM_USE_NVM="ON" DevelopmentErrorDetection="ON" NvMFreezeFrameBlock="DemFreezeFrame" NvMHealingBlock="DemHealing" VersionInfoApi="ON">
      <SHORT-NAME>General</SHORT-NAME>
    </General>
    <ExtendedDataRecordClassList Max="TBD">
      <SHORT-NAME>ExtendedDataRecordClassList</SHORT-NAME>
      <ExtendedDataRecordClass CallbackGetExtDataRecord="USED" Comment="*" DataSize="4" InternalDataElement="NO_ELEMENT" Name="ExtendedDataRecordClass_Odometer" RecordNumber="1" UpdateRule="VOLATILE">
        <SHORT-NAME>ExtendedDataRecordClass_Odometer</SHORT-NAME>
      </ExtendedDataRecordClass>
    </ExtendedDataRecordClassList>
    <DTCClassList Max="TBD">
      <SHORT-NAME>DTCClassList</SHORT-NAME>
      <DTCClass Comment="*" DTC="0x180001" DTCFunctionalUnit="0" DTCKind="ALL_DTCS" Name="DTCAirbag">
        <SHORT-NAME>DTCAirbag</SHORT-NAME>
      </DTCClass>
    </DTCClassList>
    <FFIdClassList Max="TBD">
      <SHORT-NAME>FFIdClassList</SHORT-NAME>
      <FFIdClass Comment="*" DidConditionCheckReadFnc="USED" DidIdentifier="0xFFFF" DidReadDataLengthFnc="USED" DidReadFnc="USED" Name="AirbagFFIdClass" PidIndentifier="1" PidOrDidSize="1" PidReadFnc="USED">
        <SHORT-NAME>AirbagFFIdClass</SHORT-NAME>
      </FFIdClass>
    </FFIdClassList>
    <FreezeFrameClassList Max="TBD">
      <SHORT-NAME>FreezeFrameClassList</SHORT-NAME>
      <FreezeFrameClass Comment="*" FFKind="NON_OBD" FFRecordNumber="1" FFStorageCondition="FAILED" Name="AirbagFreezeFrameClass">
        <SHORT-NAME>AirbagFreezeFrameClass</SHORT-NAME>
        <FFIdClassRefList Max="TBD">
          <SHORT-NAME>FFIdClassRefList</SHORT-NAME>
          <FFIdClassRef Comment="*" Name="AirbagFFIdClass">
            <SHORT-NAME>AirbagFFIdClass</SHORT-NAME>
          </FFIdClassRef>
        </FFIdClassRefList>
      </FreezeFrameClass>
    </FreezeFrameClassList>
    <EventClassList Max="TBD">
      <SHORT-NAME>EventClassList</SHORT-NAME>
      <EventClass Comment="*" ConfirmationCycleCounterThreshold="8" ConsiderPtoStatus="False" EventPriority="1" FFPrestorageSupported="False" HealingAllowed="False" HealingCycleCounter="8" HealingCycleRef="IGNITION" Name="BSWEventClass" OperationCycleRef="IGNITION">
        <SHORT-NAME>BSWEventClass</SHORT-NAME>
      </EventClass>
      <EventClass Comment="*" ConfirmationCycleCounterThreshold="8" ConsiderPtoStatus="False" EventPriority="1" FFPrestorageSupported="False" HealingAllowed="False" HealingCycleCounter="8" HealingCycleRef="IGNITION" Name="SWCEventClass" OperationCycleRef="IGNITION">
        <SHORT-NAME>SWCEventClass</SHORT-NAME>
      </EventClass>
    </EventClassList>
    <EventParameterList Max="TBD">
      <SHORT-NAME>EventParameterList</SHORT-NAME>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="EEP_E_WRITE_FAILED">
        <SHORT-NAME>EEP_E_WRITE_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="EEP_E_READ_FAILED">
        <SHORT-NAME>EEP_E_READ_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="FLS_E_ERASE_FAILED">
        <SHORT-NAME>FLS_E_ERASE_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="FLS_E_WRITE_FAILED">
        <SHORT-NAME>FLS_E_WRITE_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="FLS_E_READ_FAILED">
        <SHORT-NAME>FLS_E_READ_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="CANNM_E_NETWORK_TIMEOUT">
        <SHORT-NAME>CANNM_E_NETWORK_TIMEOUT</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="PDUR_E_PDU_INSTANCE_LOST">
        <SHORT-NAME>PDUR_E_PDU_INSTANCE_LOST</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="NVM_E_INTEGRITY_FAILED">
        <SHORT-NAME>NVM_E_INTEGRITY_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="NVM_E_REQ_FAILED">
        <SHORT-NAME>NVM_E_REQ_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="ECUM_E_ALL_RUN_REQUESTS_KILLED">
        <SHORT-NAME>ECUM_E_ALL_RUN_REQUESTS_KILLED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="NULL" Comment="*" DTCClassRef="NULL" EventClassRef="BSWEventClass" EventKind="BSW" Name="ECUM_E_RAM_CHECK_FAILED">
        <SHORT-NAME>ECUM_E_RAM_CHECK_FAILED</SHORT-NAME>
      </EventParameter>
      <EventParameter CallbackInitMForEFnc="USED" Comment="*" DTCClassRef="DTCAirbag" EventClassRef="SWCEventClass" EventKind="SWC" Name="AIRBAG_FAILED">
        <SHORT-NAME>AIRBAG_FAILED</SHORT-NAME>
        <FreezeFrameClassRefList Max="TBD">
          <SHORT-NAME>FreezeFrameClassRefList</SHORT-NAME>
          <FreezeFrameClassRef Comment="*" Name="AirbagFreezeFrameClass">
            <SHORT-NAME>AirbagFreezeFrameClass</SHORT-NAME>
          </FreezeFrameClassRef>
        </FreezeFrameClassRefList>
        <ExtendedDataClassRefList>
          <SHORT-NAME>ExtendedDataClassRefList</SHORT-NAME>
          <ExtendedDataClassRef Comment="*" Name="ExtendedDataRecordClass_Odometer">
            <SHORT-NAME>ExtendedDataRecordClass_Odometer</SHORT-NAME>
          </ExtendedDataClassRef>
        </ExtendedDataClassRefList>
      </EventParameter>
    </EventParameterList>
```

---

#### 2. Đối Chiếu Mã C Sinh Ra Tương Ứng (Generated C Code - Khả Kiểm Bằng Ctrl+F):

##### a) Định Nghĩa Macro & Kích Thước Bộ Nhớ Tại [`Dem_Cfg.h: L18-L59`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.h#L18-L59):

```c
#define DEM_VERSION_INFO_API        STD_ON
#define DEM_DEV_ERROR_DETECT        STD_ON
#define DEM_USE_NVM                 STD_ON
#define DEM_OBD_SUPPORT             STD_OFF
#define DEM_PTO_SUPPORT             STD_OFF
#define DEM_CLEAR_ALL_EVENTS        STD_OFF

#define DEM_TYPE_OF_DTC_SUPPORTED          0x01
#define DEM_DTC_STATUS_AVAILABILITY_MASK   0xFF
#define DEM_MAX_NUMBER_EVENT               12
#define DEM_MAX_NUMBER_FF_DATA_PRI_MEM     5
#define DEM_FF_DID_LENGTH                    TBD    // Length of DID & PID of FreezeFrames in Bytes.
#define DEM_MAX_NUMBER_EVENT_ENTRY_MIR        0    // Max nr of events stored in mirror memory.
#define DEM_MAX_NUMBER_EVENT_ENTRY_PER        0    // Max nr of events stored in permanent memory.
#define DEM_MAX_NUMBER_EVENT_ENTRY_PRI        DEM_MAX_NUMBER_EVENT    // Max nr of events stored in primary memory.
#define DEM_MAX_NUMBER_EVENT_ENTRY_SEC        0    // Max nr of events stored in secondary memory.
#define DEM_MAX_NUMBER_PRESTORED_FF            0    // Max nr of prestored FreezeFrames. 0=Not supported.

#define DEM_MAX_NR_OF_EVENT_DESTINATION             1    // 0..4 according to Autosar
#define DEM_MAX_SIZE_FF_DATA                     10    // Max number of bytes in one freeze frame
#define DEM_MAX_SIZE_EXT_DATA                     10    // Max number of bytes in one extended data record

#define DEM_MAX_NUMBER_EVENT_PRE_INIT             20    // Max number of events status to keep before init
#define DEM_MAX_NUMBER_FF_DATA_PRE_INIT             20    // Max number of freeze frames to store before init
#define DEM_MAX_NUMBER_EXT_DATA_PRE_INIT         20    // Max number of extended data to store before init

#define DEM_MAX_NUMBER_EVENT_PRI_MEM            (DEM_MAX_NUMBER_EVENT_ENTRY_PRI)    // Max number of events status to store in primary memory
#define DEM_MAX_NUMBER_EXT_DATA_PRI_MEM            5                                    // Max number of extended data to store in primary memory

#define DEM_MAX_NUMBER_AGING_PRI_MEM 1
#define DEM_DID_IDENTIFIER_SIZE_OF_BYTES 1
#define DEM_FREEZEFRAME_DEFAULT_VALUE 1

#define HealingMirrorBuffer ((void*)&NvM_Block_DemHealing_DataGroup_RAM)
```

##### b) Ánh Xạ Cấu Trúc Dữ Liệu Tĩnh & Liên Kết NvM Tại [`Dem_Cfg.c: L41-L281`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c#L41-L281):

```c
/* 1. Mảng định nghĩa tham số DID/PID Freeze Frame */
static const Dem_PidOrDidType Dem_PidOrDid[]=
{
	{ /* AirbagFFIdClass */
		.DidConditionCheckReadFnc=Dem_DidConditionCheckReadFnc_AirbagFFIdClass,
		.DidIdentifier=0xFFFF,
		.DidReadDataLengthFnc=Dem_DidReadDataLengthFnc_AirbagFFIdClass,
		.DidReadFnc=Dem_DidReadFnc_AirbagFFIdClass,
		.PidIndentifier=1,
		.PidOrDidSize=1,
		.PidOrDidUsePort=FALSE,
		.PidReadFnc=Dem_PidReadFnc_AirbagFFIdClass,
	},
};

/* 2. Mảng Extended Data Record (Odometer 4 Bytes) */
static const Dem_ExtendedDataRecordClassType Dem_ExtendedDataRecord[]=
{
	{ /* ExtendedDataRecordClass_Odometer */
		.RecordNumber=1,
		.DataSize=4,
		.UpdateRule=DEM_UPDATE_RECORD_VOLATILE,
		.CallbackGetExtDataRecord=Dem_CallbackGetExtDataRecord_ExtendedDataRecordClass_Odometer,
		.InternalDataElement=DEM_NO_ELEMENT,
	},
};

/* 3. Khai báo mã lỗi DTC 3-byte chuẩn cho Airbag */
static const Dem_DTCClassType DTCClassRef_DTCAirbag=
{
	.DTC=0x180001,
	.DTCFunctionalUnit=0,
	.DTCKind=DEM_DTC_KIND_ALL_DTCS,
};

/* 4. Khai báo lớp sự kiện (Confirmation & Healing Cycles) */
static const Dem_EventClassType EventClass_SWCEventClass = 
{
	.ConsiderPtoStatus=FALSE,
	.EventDestination={ DEM_DTC_ORIGIN_PRIMARY_MEMORY },
	.EventPriority=1,
	.FFPrestorageSupported=FALSE,
	.HealingAllowed=FALSE,
	.OperationCycleRef=DEM_IGNITION,
	.HealingCycleRef=DEM_IGNITION,
	.HealingCycleCounter=8,
	.ConfirmationCycleCounterThreshold=8,
};

/* 5. Cấu hình Freeze Frame Class kết nối DID */
static const Dem_PidOrDidType *AirbagFreezeFrameClass_FFIdClassRef[] = 
{
	&Dem_PidOrDid[INDEX_OF_FFIDCLASS_AirbagFFIdClass],
	NULL
};

static const Dem_FreezeFrameClassType Dem_FreezeFrameClass[]=
{
	{ /* AirbagFreezeFrameClass */
		.FFKind=DEM_FREEZE_FRAME_NON_OBD,
		.FFRecordNumber=1,
		.FFStorageCondition=DEM_FF_STORAGE_FAILED,
		.FFIdClassRef=AirbagFreezeFrameClass_FFIdClassRef,
	},
};

/* 6. Danh mục tổng hợp toàn bộ Event của hệ thống (BSW & SWC) */
static const Dem_EventParameterType EventParameterList[] = 
{
	{ .EventID=EEP_E_WRITE_FAILED,            .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=EEP_E_READ_FAILED,             .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=FLS_E_ERASE_FAILED,            .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=FLS_E_WRITE_FAILED,            .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=FLS_E_READ_FAILED,             .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=CANNM_E_NETWORK_TIMEOUT,       .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=PDUR_E_PDU_INSTANCE_LOST,      .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=NVM_E_INTEGRITY_FAILED,        .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=NVM_E_REQ_FAILED,              .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=ECUM_E_ALL_RUN_REQUESTS_KILLED,.EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{ .EventID=ECUM_E_RAM_CHECK_FAILED,       .EventKind=DEM_EVENT_KIND_BSW, .EventClass=&EventClass_BSWEventClass, .Arc_EOL=FALSE },
	{
		.EventID=DEM_EVENT_ID_AIRBAG_FAILED,
		.EventKind=DEM_EVENT_KIND_SWC,
		.EventClass=&EventClass_SWCEventClass,
		.FreezeFrameClassRef=AIRBAG_FAILED_FreezeFrameClassRef,
		.ExtendedDataClassRef=AIRBAG_FAILED_ExtendedDataClassRef,
		.CallbackInitMForEFnc=Dem_CallbackInitMForEFnc_AIRBAG_FAILED,
		.DTCClassRef=&DTCClassRef_DTCAirbag,
		.Arc_EOL=FALSE,
	},
	{ .Arc_EOL=TRUE }
};

/* 7. Mảng đệm RAM Mirror và danh sách Block ID kết nối trực tiếp NvM */
#ifdef USE_NVM
FreezeFrameRecType * const FreezeFrameMirrorBuffer[DEM_MAX_NUMBER_FF_DATA_PRI_MEM] = 
{
	(FreezeFrameRecType*)&NvM_Block_DemFreezeFrame_DataGroup_RAM[0],
	(FreezeFrameRecType*)&NvM_Block_DemFreezeFrame_DataGroup_RAM[1],
	(FreezeFrameRecType*)&NvM_Block_DemFreezeFrame_DataGroup_RAM[2],
	(FreezeFrameRecType*)&NvM_Block_DemFreezeFrame_DataGroup_RAM[3],
	(FreezeFrameRecType*)&NvM_Block_DemFreezeFrame_DataGroup_RAM[4],
};

const NvM_BlockIdType FreezeFrameBlockId[DEM_MAX_NUMBER_FF_DATA_PRI_MEM] = 
{
	NVM_BLOCK_ID_DemFreezeFrame_0,
	NVM_BLOCK_ID_DemFreezeFrame_1,
	NVM_BLOCK_ID_DemFreezeFrame_2,
	NVM_BLOCK_ID_DemFreezeFrame_3,
	NVM_BLOCK_ID_DemFreezeFrame_4,
};

const NvM_BlockIdType HealingBlockId = NVM_BLOCK_ID_DemHealing;
#endif
```

##### c) Bảng Phân Tích Kỹ Nghệ 1:1 Giữa ARXML và Generated C Code:

| Khối Cấu Hình ARXML | Đối Chiếu C Symbol / Generated Structure | Phân Tích Bản Chất Kỹ Nghệ & Lý Do Thiết Kế |
|---|---|---|
| `<General DEM_MAX_NUMBER_FF_DATA_PRI_MEM="5" DEM_USE_NVM="ON">` | `#define DEM_MAX_NUMBER_FF_DATA_PRI_MEM 5`<br>`FreezeFrameBlockId[5]` | Thiết lập kích thước giới hạn Primary Memory chỉ chứa tối đa 5 bản ghi Freeze Frame. Kích hoạt cờ `DEM_USE_NVM` bằng `STD_ON` cho phép hàm `writeNvmMirror()` gọi trực tiếp `NvM_WriteBlock()` đẩy dữ liệu xuống Flash vật lý. |
| `<ExtendedDataRecordClass Name="ExtendedDataRecordClass_Odometer" DataSize="4">` | `Dem_ExtendedDataRecord[]`<br>`.DataSize` (`4`)<br>`.CallbackGetExtDataRecord` | Cấu hình bản ghi dữ liệu mở rộng lưu số km xe chạy (4 bytes). Generator tự động sinh hàm extern callback `Dem_CallbackGetExtDataRecord_ExtendedDataRecordClass_Odometer` để DEM gọi trực tiếp vào Application SWC lúc lỗi kích hoạt. |
| `<DTCClass Name="DTCAirbag" DTC="0x180001">` | `DTCClassRef_DTCAirbag`<br>`.DTC` (`0x180001`) | Khởi tạo mã lỗi DTC 3-byte `0x180001` (thuộc nhóm Body `B0001` theo phân loại SAE/ISO). Khi Tester truy vấn UDS SID 0x19 0x02, hàm `Dem_GetNextFilteredDTC()` trích xuất trường `.DTC` này để trả về cho DCM. |
| `<FreezeFrameClass FFStorageCondition="FAILED">` | `Dem_FreezeFrameClass[]`<br>`.FFStorageCondition` (`DEM_FF_STORAGE_FAILED`) | Điều kiện kích hoạt chụp Snapshot: Chỉ chụp và lưu trữ ảnh nhanh tham số xe khi trạng thái sự kiện chuyển thành `FAILED`. Tránh chụp nhầm khi lỗi mới chỉ chập chờn chưa qua lọc rung. |
| `<EventClass ConfirmationCycleCounterThreshold="8">` | `EventClass_SWCEventClass`<br>`.ConfirmationCycleCounterThreshold` (`8`) | Số chu kỳ kiểm tra nổ máy liên tiếp xuất hiện lỗi phải đạt đủ 8 chu kỳ thì bit 3 `confirmedDTC` mới chính thức nhảy lên `1` (cơ chế chống báo lỗi ảo trên xe thương mại). |
| `<EventParameter Name="AIRBAG_FAILED">` | `EventParameterList[11]` (`DEM_EVENT_ID_AIRBAG_FAILED`) | Phần tử then chốt kết nối toàn diện: Event ID, DTC 3-byte, Freeze Frame DID, Extended Data và Callback khởi tạo `Dem_CallbackInitMForEFnc_AIRBAG_FAILED`. Đóng vai trò là thẻ tra cứu duy nhất của DEM Runtime! |
| `<General NvMFreezeFrameBlock="DemFreezeFrame">` | `FreezeFrameMirrorBuffer[5]`<br>`FreezeFrameBlockId[5]` | Ánh xạ trực tiếp 5 khe đệm RAM của DEM với 5 mảng RAM Mirror của module NvM (`NvM_Block_DemFreezeFrame_DataGroup_RAM[0..4]`). Nhờ vậy việc ghi Flash diễn ra phi khóa (Zero-Copy) và đồng bộ trơn tru qua OSEK Task. |

---

## 6. Kiến Trúc Bootloader Ô Tô (`asboot`), Ứng Dụng Chính (`ascore`) & Vùng Lưu Trữ Firmware Dự Phòng (FOTA / Anti-Brick)

### 6.0 Bản Chất Kỹ Nghệ: Nạp Bàn Thí Nghiệm (JTAG/SWD/QEMU) vs Nạp Xe Thật (UDS Bootloader) & Bản Chất Việc Sửa Linker Script

> 💡 **Câu hỏi kỹ nghệ bản chất:**  
> *"Nạp qua cáp JTAG/SWD trên bàn thí nghiệm là gì? Tại sao khi chạy trên máy ảo QEMU ta lại tạm thời loại bỏ `asboot` và nạp thẳng `ascore`? Và tại sao khi làm như thế ta bắt buộc phải sửa file Linker Script (`linker.lds`)?"*

#### 1. "Nạp Qua Cáp JTAG/SWD Trên Bàn Thí Nghiệm" Nghĩa Là Gì?
* **Trên bàn thí nghiệm (Lab Bench / R&D Desk):** Kỹ sư cầm trên tay bo mạch phát triển (Development Board) hoặc một ECU mẫu đã được mở nắp vỏ. Trên mạch có các chân hàn kim loại nhỏ gọi là header nạp (`SWDIO`, `SWCLK`, `NRST`, `GND` hoặc JTAG `TMS`, `TCK`, `TDI`, `TDO`). Kỹ sư cắm một mạch nạp phần cứng vật lý (như ST-Link, J-Link, Lauterbach Trace32, PE Micro) trực tiếp vào các chân này và nối cáp USB vào máy tính.
  - **Đặc quyền của JTAG/SWD:** Mạch nạp có quyền lực tối thượng can thiệp thẳng vào phần cứng của chip vi điều khiển: Nó cưỡng bức CPU dừng chạy (Halt Core), điều khiển bus bộ nhớ ghi xóa Flash trực tiếp, và nạp từng byte file nhị phân vào Flash chỉ trong 1-2 giây.
* **Trên máy ảo QEMU:** Khi bạn chạy lệnh `qemu-system-arm -M lm3s6965evb -kernel stm32f107vc.exe`, QEMU đóng vai trò **chính là một cỗ máy nạp JTAG/SWD ảo siêu tốc**! QEMU đọc thẳng file nhị phân ELF từ ổ cứng máy tính và nạp thô dữ liệu trực tiếp vào bộ nhớ RAM/Flash mô phỏng, rồi đặt con trỏ lệnh Program Counter (PC) của CPU ảo vào hàm khởi động. **Hoàn toàn không cần đường truyền mạng CAN và không cần giao thức nạp chẩn đoán nào!**

#### 2. Tại Sao Trên Xe Thật (Production Vehicle) Lại TUYỆT ĐỐI KHÔNG THỂ Dùng JTAG/SWD?
* **ECU trên xe thật đã được đóng gói kín trong hộp nhôm đúc nguyên khối chống nước và bụi bẩn theo tiêu chuẩn IP67 / IP69K**, lắp đặt sâu trong khoang máy, dưới ghế lái, hoặc bên trong khối pack pin cao áp của xe điện.
* **Hoàn toàn không có chân cắm JTAG/SWD nào thò ra ngoài vỏ hộp!** Nếu muốn cắm JTAG, người thợ sửa xe hoặc kỹ sư sẽ phải tháo dỡ linh kiện xe, dùng tuốc-nơ-vít cạy keo silicon chống nước, tháo nắp hộp nhôm làm rách gioăng cao su bảo vệ (gây mất bảo hành của hãng và nguy cơ chập cháy do nước lọt vào).
* **Giao tiếp vật lý duy nhất giữa hộp ECU với thế giới bên ngoài là Giắc Cắm Bó Dây Điện Của Xe (Wiring Harness Connector)**. Giắc này chỉ dẫn ra 2 dây cấp nguồn (12V / GND) và các cặp dây mạng truyền thông trong xe: **CAN High / CAN Low**, LIN, hoặc Automotive Ethernet nối về cổng chẩn đoán OBD-II dưới vô lăng.
* **HỆ QUẢ:** Khi xe xuất xưởng chạy ngoài đường hoặc đưa vào xưởng dịch vụ bảo hành (Gara), **cách duy nhất để nạp lại phần mềm là gửi các gói tin dữ liệu nhị phân qua cổng chẩn đoán OBD-II (mạng CAN/Ethernet) vào một chương trình nạp có sẵn trong chip: đó chính là Bootloader (`asboot`)!**

```
+---------------------------------------------------------------------------------------------------+
|               SO SÁNH 2 PHƯƠNG THỨC NẠP FIRMWARE TRONG VÒNG ĐỜI KỸ NGHỆ Ô TÔ                      |
+---------------------------------------------------------------------------------------------------+

[PHƯƠNG THỨC 1: BÀN THÍ NGHIỆM / MÁY ẢO QEMU (DEVELOPMENT MODE)]
   Máy tính Dev ──(Cáp USB ST-Link / J-Link / QEMU Kernel)──► Bơm thẳng mã máy vào Flash CPU
   • Ưu điểm: Nhanh như chớp (1-2 giây), debug từng dòng lệnh C qua GDB, không cần giao thức.
   • Nhược điểm: Chỉ dùng được khi mạch mở nắp trên bàn lab; xe đã lắp ráp hoàn chỉnh KHÔNG THỂ dùng!

[PHƯƠNG THỨC 2: XE THẬT NGOÀI GARA / DÂY CHUYỀN LẮP RÁP (PRODUCTION MODE)]
   Máy chẩn đoán (Tester) ──(Cổng OBD-II / Cáp CAN Bus)──► [asboot] ──(Ghi Flash nội bộ)──► [ascore]
   • Ưu điểm: Nạp qua giắc điện ngoài xe mà không cần mở vỏ hộp ECU; Hỗ trợ nâng cấp từ xa qua 4G (FOTA).
   • Nhược điểm: Phải tuân theo chu trình đóng gói UDS ($10 02, $27, $34, $36, $37), tốn 1-3 phút.
+---------------------------------------------------------------------------------------------------+
```

#### 3. Bản Chất Cốt Lõi: Tại Sao Tạm Bỏ `asboot` Để Nạp `ascore` Vào QEMU/Board Lại Phải Sửa File Linker Script (`linker.lds`)?
Đây là câu hỏi chạm đến bản chất sâu sắc nhất về **kiến trúc phần cứng vi điều khiển ARM Cortex-M**:

##### ⚙️ Cơ Chế Phần Cứng CPU Khi Bật Nguồn (Power-On Reset):
Lõi CPU ARM Cortex-M được đúc sẵn trong silicon một hành vi vật lý bất biến: Khi có xung nguồn điện, phần cứng **luôn luôn đọc 8 bytes đầu tiên tại địa chỉ mặc định `0x00000000`** (hoặc địa chỉ Flash vật lý ánh xạ tương đương `0x08000000` trên dòng chip STM32):
* `0x00000000`: Nạp vào thanh ghi con trỏ ngăn xếp `MSP` (Main Stack Pointer).
* `0x00000004`: Nạp vào thanh ghi con trỏ lệnh `PC` (Program Counter) để nhảy đến lệnh C đầu tiên.

##### 🚗 Trường Hợp 1: Chế Độ Xe Thật (Production Mode — Chạy Kèm Bootloader `asboot`):
* `asboot` được biên dịch bằng [`linker-boot.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-boot.lds) với cấu hình: `FLASH.ORIGIN` đặt tại `0x08000000`. Khi cấp nguồn, CPU đọc địa chỉ `0x08000000` và chạy thẳng vào hàm `reset_handler` của Bootloader.
* `ascore` được biên dịch bằng [`linker-app.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds) với cấu hình: `FLASH.ORIGIN` đặt tại `0x08010000` (được đẩy lùi 64KB để nhường đất cho `asboot`). Toàn bộ bảng Vector Table và mã lệnh của `ascore` bắt đầu từ `0x08010000`.
* Khi cấp nguồn, CPU **không thể tự chạy `ascore` ngay**, mà `asboot` sẽ chạy trước, kiểm tra an toàn CRC, sau đó `asboot` mới thực thi lệnh ghi thanh ghi `SCB->VTOR` bằng `0x08010000` và nhảy vào `ascore`.

##### 🧪 Trường Hợp 2: Chế Độ Thí Nghiệm / QEMU Debug Nhanh (Loại Bỏ `asboot`, Chỉ Nạp `ascore` — Standalone Mode):
* Trong quá trình học tập hoặc phát triển tính năng mới (ví dụ viết logic điều khiển xe, kiểm thử ma trận truyền thông CAN), bạn muốn sửa code và kiểm tra kết quả ngay trong 2 giây. Bạn không muốn mỗi lần chạy thử lại phải giả lập toàn bộ tiến trình nạp chẩn đoán UDS phiền phức của Bootloader.
* Vì vậy, bạn quyết định **chỉ biên dịch và nạp duy nhất file `ascore`** vào máy ảo QEMU hoặc nạp trực tiếp qua ST-Link.
* 💥 **CHUYỆN GÌ XẢY RA NẾU BẠN KHÔNG SỬA FILE LINKER SCRIPT?**
  - Nếu bạn vẫn để `ascore` biên dịch với `ORIGIN` tại `0x08010000` (hoặc `0x00010000` trên QEMU): Toàn bộ code `ascore` nằm tít ở địa chỉ `0x08010000`.
  - Trong khi đó, tại gốc bộ nhớ `0x08000000` (nơi CPU phần cứng sẽ đọc đầu tiên), do không có `asboot` được nạp vào, vùng nhớ này **HOÀN TOÀN TRỐNG RỖNG** (chứa toàn số `0xFFFFFFFF` hoặc `0x00000000`).
  - Khi bật máy ảo QEMU, CPU đọc tại `0x00000000`, nạp vào PC giá trị `0xFFFFFFFF` ➔ **Hệ thống bị treo cứng và sập ngay lập tức (HardFault Crash) trước khi kịp chạy bất kỳ dòng code nào!**
* ✅ **VÌ SAO PHẢI SỬA FILE `linker.lds`?**
  - Để giải quyết vấn đề trên, bạn sửa file [`linker-app.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds) (hoặc [`linker.lds`](../../as/com/as.application/board.lm3s6965evb/script/linker.lds) trên QEMU): Đổi `ORIGIN` từ `0x08010000` (hoặc `0x00010000`) lùi về gốc `0x08000000` (hoặc `0x00000000` trên QEMU).
  - Khi liên kết (Link), bảng Vector Table của `ascore` được đặt **ngay tại vị trí xuất phát đầu tiên của phần cứng CPU**!
  - Khi QEMU bật lên, CPU đọc ngay tại gốc `0x00000000` thấy đúng Entry [0] (`knl_system_stack_top`) và Entry [1] (`reset_handler`) của `ascore`.
  - `ascore` lập tức tự khởi động, gọi [`EcuM_Init()`](../../as/release/ascore/app/main.c#L68) tự cấu hình ngoại vi từ con số 0, bật hệ điều hành `askar` và chạy mượt mà mà **hoàn toàn không cần đến sự hiện diện của Bootloader!**

---

Trong sản xuất phần mềm ECU ô tô thực tế theo chuẩn AUTOSAR, bộ nhớ Flash của vi điều khiển được phân vùng thành 3 thực thể có vai trò, kiến trúc và vòng đời hoàn toàn khác biệt:

```
+===================================================================================================+
|               CẤU TRÚC PHÂN BỔ BỘ NHỚ FLASH THỰC TẾ TRONG DỰ ÁN AS (STM32F107VC)                  |
+===================================================================================================+

Địa chỉ Flash
0x08040000 +-------------------------------------------------------------------------------------+  <-- HẾT FLASH VẬT LÝ (256 KB)
           | 3. VÙNG LƯU TRỮ DỰ PHÒNG (BACKUP / INACTIVE BANK / OTA STAGING SLOT)                |
           | • Không chứa mã lệnh thực thi trực tiếp khi xe chạy bình thường                    |
           | • Lưu bản sao Firmware an toàn (Golden Image) hoặc gói cập nhật FOTA mới tải về     |
           | • Dung lượng: 64 KB – 128 KB                                                        |
0x08010000 +-------------------------------------------------------------------------------------+
           | 2. APPLICATION CORE FIRMWARE (`ascore`)                                             |  (Biên dịch bởi `linker-app.lds`)
           | • Bảng Vector Table của App (VTOR trỏ tại 0x08010000)                               |
           | • Hệ điều hành AUTOSAR OS (`askar` ECC2, 6 Tasks đa nhiệm tiền định)                 |
           | • Toàn bộ ngăn xếp BSW: ComStack (Can, CanIf, PduR, Com), Diag (Dcm, Dem), NvM/Fee   |
           | • Tầng trừu tượng RTE và các Software Component (SWC) điều khiển xe                 |
           | • Dung lượng: 128 KB – 192 KB                                                       |
0x08000000 +-------------------------------------------------------------------------------------+  <-- ĐỊA CHỈ NHẢY (APP_START_ADDR)
           | 1. BOOTLOADER FIRMWARE (`asboot`)                                                   |  (Biên dịch bởi `linker-boot.lds`)
           | • Bảng Vector Table mặc định của MCU (Nạp tại 0x08000000)                           |
           | • Primary Bootloader (`pbl_core.c`) & Flash Bootloader Engine (`bl_core.c`)          |
           | • UDS Flash Reprogramming Kernel ($10 02, $27, $34, $36, $37, $31)                  |
           | • Driver Flash vật lý độc lập (Polling mode, không dùng OS)                        |
           | • Dung lượng: 32 KB – 64 KB                                                         |
0x08000000 +-------------------------------------------------------------------------------------+  <-- GỐC FLASH VẬT LÝ
```

---

### 6.1 So Sánh Bản Chất Kỹ Nghệ: `asboot` vs `ascore` vs `Vùng Lưu Trữ Dự Phòng`

| Tiêu Chí Kỹ Nghệ | Bootloader Firmware (`asboot`) | Application Firmware (`ascore`) | Vùng Lưu Trữ Dự Phòng (Backup Slot) |
|---|---|---|---|
| **Định Nghĩa** | Khối chương trình khởi động tối giản, độc lập, nạp cố định tại gốc bộ nhớ Flash. | Phần mềm điều khiển nghiệp vụ chính thức của ECU ô tô (Operational SW). | Phân vùng Flash tĩnh dùng để chứa bản sao dữ liệu hoặc firmware thứ 2. |
| **Vị Trí Flash** | Gốc Flash (`0x08000000` trên STM32 / `0x00000000` trên QEMU LM3S). | Vùng giữa Flash (`0x08010000` trên STM32 / `0x00010000` trên LM3S). | Vùng cuối Flash (`0x08040000`+) hoặc chip External SPI Flash. |
| **Hệ Điều Hành** | **KHÔNG DÙNG OS** (Chạy vòng lặp tuần tự Polling đơn luồng). | **CÓ OS** (AUTOSAR OS `askar` chuẩn ECC2, đa nhiệm tiền định). | **KHÔNG** (Chỉ là vùng dữ liệu nhị phân thô, không thực thi). |
| **Tầng MCAL & BSW** | Chỉ gồm Driver tối thiểu: CAN Polling + Flash Programming. | Ngăn xếp BSW hoàn chỉnh 6 tầng: CAN, LIN, ETH, NvM, Fee, Dem, Dcm, RTE. | Không có. |
| **Thời Điểm Kích Hoạt** | 5ms đến 20ms đầu sau Power-On Reset hoặc khi nhận lệnh UDS `$10 02`. | Suốt toàn bộ vòng đời vận hành bình thường của xe (Drive Cycle). | Không bao giờ được CPU trực tiếp nhảy vào thực thi lệnh. |
| **Mục Đích Xây Dựng** | Cứu hộ ECU khi App hỏng; Tiếp nhận nạp Flash UDS; Xác thực an toàn (Secure Boot). | Thực thi logic điều khiển xe (BMS đo pin, VCU điều khiển mô tơ, BCM mở cửa). | Phòng chống lỗi không thể khởi động (Anti-brick) khi FOTA gián đoạn; Hỗ trợ Rollback. |

---

### 6.2 Giải Phẫu Cấu Trúc Module Của `asboot` Trong Dự Án `as`

Toàn bộ mã nguồn của Bootloader nằm tại thư mục [`as/com/as.infrastructure/boot/common/`](../../as/com/as.infrastructure/boot/common/):

```
as/com/as.infrastructure/boot/common/
├── bootloader.h    <-- Định nghĩa macro log, cấp bảo mật BL_SECURITY_LEVEL_PRGS (0x02)
├── pbl_core.c      <-- Primary Bootloader: Kiểm tra cờ nạp, gọi Flash erase/write qua XCP
├── bl_core.c       <-- Flash Bootloader Engine: Quản lý danh sách blMemoryList[], UDS CheckMemory, Jump App
├── bl_sessec.c     <-- Session & Security: Xử lý Programming Session ($10 02) và thuật toán Seed/Key ($27)
├── main.c          <-- Hàm main() của Bootloader: Khởi tạo CAN, cấu hình Timer 1000ms chờ nạp
└── miniblt.h       <-- Định nghĩa cấu trúc khung gói nạp mini bootloader
```

#### 1. Module Quản Lý Bộ Nhớ Flash: `bl_core.c` ([`bl_core.c: L73-L79`](../../as/com/as.infrastructure/boot/common/bl_core.c#L73-L79))
Bootloader quản lý các phân vùng Flash thông qua mảng cấu trúc tĩnh `blMemoryList[]`. Khi máy chẩn đoán gửi yêu cầu xóa hoặc ghi Flash, hàm `Dcm_CheckMemory()` sẽ đối chiếu địa chỉ để đảm bảo Tester không ghi đè vào chính vùng Bootloader:

```c
static BL_MemoryInfoType blMemoryList[] = {
	/* STM32F017VC  */ { 0x00010000, 0x00040000, 0xFF, 0x04|0x02|0x01 },
	/* VERSATILEPB  */ { 0x00040000, 0x08000000, 0xFF, 0x04|0x02|0x01 },
	/* MPC56XX      */ { 0x00020000, 0x00180000, 0xFF, 0x04|0x02|0x01 },
	/* MC9S12XEP100 */ { 0x00004000, 0x00FBC000, 0xFF, 0x04|0x02|0x01 },
	/* FLASH DRIVER */ { 0x00000000, 0x00001000, 0xFD, 0x04|0x02|0x01 },
};
```

> [!NOTE]
> **Tại sao `asboot` nạp 1 lần cố định và không được tự nạp đè lên chính mình?**
> - Nhìn vào `blMemoryList[]` trên STM32 (`0x00010000` trở đi): vùng `0x00000000`–`0x0000FFFF` của `asboot` bị khóa không cho phép UDS xóa/ghi. Nếu Bootloader tự xóa chính mình mà mất điện giữa chừng, ECU sẽ mất hẳn chương trình khởi động tối thiểu (brick vĩnh viễn, buộc phải tháo hộp nạp lại bằng JTAG/SWD).
> - **Ngoại lệ hiếm ngoài thực tế:** Khi hãng xe bắt buộc phải vá lỗi cho Bootloader, họ không để Bootloader tự ghi đè mà nạp một ứng dụng trung gian (**FBL Updater**) vào vùng `ascore`/RAM để ứng dụng đó cập nhật lại vùng Bootloader rồi tự xóa mình đi.

#### 2. Module Bảo Mật Seed & Key: `bl_sessec.c` ([`bl_sessec.c: L29-L65`](../../as/com/as.infrastructure/boot/common/bl_sessec.c#L29-L65))
Để ngăn ngừa việc nạp phần mềm trái phép vào xe, `asboot` yêu cầu mở khóa bảo mật trước khi cho phép xóa Flash:
- Khi nhận `$27 01`, `BL_GetProgramSessionSeed()` sinh ra một số ngẫu nhiên 4-byte từ nhịp `GetOsTick()`.
- Máy chẩn đoán tính toán Key dựa trên thuật toán bí mật và gửi lại qua `$27 02`.
- `BL_CompareProgramSessionKey()` so khớp `u32KeyExpected = bl_prgs_seed ^ 0x94586792`. Nếu khớp, cờ bảo mật được mở và dừng bộ đếm `BL_StopAppTimer()` để không tự nhảy vào App!

---

### 6.3 Chu Trình Nạp Flash Chuẩn UDS ISO 14229 & BSW Integration

Một chu kỳ nạp lại phần mềm (Flash Reprogramming) cho ECU ô tô từ máy chẩn đoán (Tester) diễn ra qua chuỗi 8 bước nghiêm ngặt:

```
+===================================================================================================+
|               CHU KỲ NẠP FLASH UDS HOÀN CHỈNH TỪ TESTER ĐẾN ASBOOT QUA MẠNG CAN                   |
+===================================================================================================+

    MÁY CHẨN ĐOÁN (TESTER)                                 HỘP ĐIỀU KHIỂN ECU (ASBOOT)
             │                                                          │
   [1] Gửi:  │── 0x10 02 (DiagnosticSessionControl: ProgrammingSession) ──►│ Chuyển sang phiên nạp
       Nhận: │◄── 0x50 02 (Positive Response) ──────────────────────────│ Khóa các Task thông thường
             │                                                          │
   [2] Gửi:  │── 0x27 01 (SecurityAccess: Request Seed) ───────────────►│ Sinh số ngẫu nhiên `Seed`
       Nhận: │◄── 0x67 01 [Seed 4 bytes] ───────────────────────────────│ Lưu `bl_prgs_seed` vào RAM
             │                                                          │
   [3] Gửi:  │── 0x27 02 [Key 4 bytes = Seed ^ 0x94586792] ────────────►│ So sánh khóa `u32KeyExpected`
       Nhận: │◄── 0x67 02 (Security Unlocked OK) ───────────────────────│ Dừng Timer nhảy App
             │                                                          │
   [4] Gửi:  │── 0x31 01 FF 00 [StartAddr, Length] (Erase Flash Routine) ─►│ Gọi `eraseFlash()` trong bl_core
       Nhận: │◄── 0x71 01 FF 00 (Flash Erased Successfully) ────────────│ Xóa sạch phân vùng ascore
             │                                                          │
   [5] Gửi:  │── 0x34 [Format, Addr: 0x08010000, Size: 128KB] ─────────►│ `RequestDownload`: Kiểm tra
       Nhận: │◄── 0x74 [MaxNumberOfBlockLength: 4096 bytes] ────────────│ Cấp phát bộ đệm nhận dữ liệu
             │                                                          │
   [6] Gửi:  │── 0x36 01 [4096 bytes dữ liệu nhị phân] ─────────────────►│ `TransferData`: Ghi vào Flash
       Nhận: │◄── 0x76 01 (Block 1 Write OK) ───────────────────────────│ Gọi `FLASH_DRIVER_WRITE()`
             │   (Lặp lại bước 6 cho đến khi truyền hết file Hex)      │
             │                                                          │
   [7] Gửi:  │── 0x37 (RequestTransferExit) ────────────────────────────►│ `RequestTransferExit`
       Nhận: │◄── 0x77 (Transfer Closed OK) ────────────────────────────│ Đóng phiên truyền dữ liệu
             │                                                          │
   [8] Gửi:  │── 0x31 01 02 02 [CRC32 Checksum mong đợi] ───────────────►│ `CheckMemory`: Tính CRC Flash
       Nhận: │◄── 0x71 01 02 02 (Integrity Verification PASSED) ────────│ Khớp CRC32 -> Cho phép Boot
             │                                                          │
   [9] Gửi:  │── 0x11 01 (ECUReset: Hard Reset) ────────────────────────►│ CPU Reset vật lý
             │                                                          ▼
                                                                Nhảy vào `ascore` mới!
+===================================================================================================+
```

---

### 6.4 Vùng Lưu Trữ Firmware Dự Phòng & 2 Kiến Trúc Chống Brick ECU

#### ❓ Tại sao trong ngành ô tô bắt buộc phải có Vùng Lưu Trữ Dự Phòng?
Khi nâng cấp phần mềm từ xa qua sóng di động (**FOTA — Firmware Over-The-Air**), xe có thể đang chạy vào hầm mất sóng 4G, hoặc ắc quy 12V bị sụt nguồn giữa chừng đúng lúc đang xóa Flash (bước 4). Nếu hệ thống chỉ có 1 vùng nhớ duy nhất chứa `ascore`, hành động xóa Flash dở dang sẽ làm ECU **bị hỏng hoàn toàn (Bricked ECU)**, xe không thể khởi động lại để chạy về gara.

Tiêu chuẩn an toàn chức năng **ISO 26262** và quy định an ninh mạng **UN ECE R156** bắt buộc các ECU trung tâm (Gateway, VCU, ADAS) phải triển khai một trong hai kiến trúc sau:

#### 🌟 Kiến Trúc 1: A/B Dual-Bank Swapping (Phần Cứng Hỗ Trợ Độc Lập)
*Áp dụng trên các dòng vi điều khiển ô tô cao cấp: Infineon AURIX TC3xx, STM32H7, NXP S32K3, Renesas RH850.*
- Bộ nhớ Flash vật lý được chia đôi thành 2 Bank phần cứng hoàn toàn độc lập: **Bank A** và **Bank B**.
- **Cơ chế hoạt động:**
  1. Xe đang vận hành bình thường trên đường bằng Firmware tại **Bank A**.
  2. Module FOTA tải bản Firmware mới qua mạng 4G và ghi trực tiếp vào **Bank B** (Background Download). Quá trình này hoàn toàn không làm gián đoạn việc lái xe của tài xế!
  3. Sau khi tải xong, ECU tính toán chữ ký số RSA/SHA256 trên Bank B.
  4. Khi tài xế dừng xe, về số P và tắt khóa điện, Bootloader chỉ cần ghi bit `SWAP_BANK` bằng `1` trong thanh ghi điều khiển Flash của MCU (`FLASH_OPTCR`).
  5. Phần cứng MCU tự động đảo địa chỉ: Bank B lập tức biến thành gốc `0x08000000`, Bank A trở thành vùng dự phòng. **Thời gian chuyển giao chỉ mất 0.1 giây (Zero Downtime)!**
  6. **Cơ chế Rollback:** Nếu Bank B khởi động bị lỗi làm Watchdog Reset 3 lần liên tiếp, Bootloader tự động xóa bit `SWAP_BANK` để đảo ngược lại Bank A an toàn.

#### 🌟 Kiến Trúc 2: Single-Bank Staging Slot + Golden Image Recovery
*Áp dụng trên các dòng vi điều khiển chỉ có 1 Bank Flash vật lý (như STM32F107VC trong dự án `as`).*
- Bộ nhớ Flash chia thành 3 phân vùng: `asboot` (`0x08000000`), `ascore` (`0x08010000`), và **Vùng Dự Phòng Staging Slot** (`0x08040000`).
- **Cơ chế hoạt động:**
  1. Dữ liệu nạp mới được ghi toàn bộ vào **Staging Slot**.
  2. Bootloader kiểm tra toàn vẹn CRC32 của Staging Slot. Nếu sai lệch do rớt mạng, hủy bỏ ngay lập tức — phân vùng `ascore` hiện tại vẫn nguyên vẹn 100%.
  3. Nếu CRC32 hợp lệ, `asboot` mới bắt đầu sao chép dữ liệu từ Staging Slot đè sang phân vùng `ascore`.
  4. Nếu trong quá trình chép đè bị mất nguồn điện, `asboot` phát hiện cờ `UpdateInProgress` bằng `TRUE` khi có điện trở lại và **tự động phục hồi lại từ bản sao an toàn (Golden Image)** được lưu trong chip nhớ ngoài SPI Flash / eMMC.

---

### 6.5 Cơ Chế Bàn Giao Quyền Thực Thi & Tái Định Vị Vector Table

Trong file [`bl_core.c: L402-L416`](../../as/com/as.infrastructure/boot/common/bl_core.c#L402-L416), hàm `BL_TestJumpToApplicatin()` kích hoạt hàm liên kết `application_main()` để chuyển quyền sang `ascore`. Để quá trình chuyển giao này diễn ra an toàn tuyệt đối mà không bị crash hệ thống, chuỗi thao tác phần cứng sau bắt buộc phải được thực thi:

```
[BƯỚC 1: ĐÓNG BĂNG NGOẠI VI]
Vô hiệu hóa toàn bộ ngắt trong NVIC (nạp `0xFFFFFFFF` vào `NVIC->ICER[i]`).
Xóa sạch toàn bộ cờ ngắt đang chờ (nạp `0xFFFFFFFF` vào `NVIC->ICPR[i]`).
Dừng hoàn toàn bộ đếm nhịp SysTick (gán `SysTick->CTRL` bằng `0`).
     │
     ▼
[BƯỚC 2: TÁI ĐỊNH VỊ VECTOR TABLE SANG ASCORE]
Ghi địa chỉ bắt đầu của `ascore` vào thanh ghi `SCB->VTOR` (`0x08010000` trên STM32 hoặc `0x00010000` trên QEMU).
     │
     ▼
[BƯỚC 3: THIẾT LẬP LẠI ĐỈNH NGĂN XẾP MAIN STACK POINTER (MSP)]
Đọc 4 bytes đầu tiên tại Entry [0] của ascore và gán vào thanh ghi SP:
`__set_MSP(*((uint32_t*)0x08010000));`
     │
     ▼
[BƯỚC 4: NHẢY VÀO RESET_HANDLER CỦA ASCORE]
Đọc con trỏ hàm tại Entry [1] của ascore (địa chỉ hàm `reset_handler` trong startup.S) vào biến con trỏ hàm `app_entry` (`(pFunction)(*((uint32_t*)0x08010004))`):
Thực thi lệnh rào cản pipeline và nhảy:
`__DSB(); __ISB();`
`app_entry();`  ➔ `ascore` bắt đầu chạy chu trình EcuM_Init() từ con số 0!
```

---

### 6.6 Giải Mã Vòng Lặp for(;;) Trong StartOS() Của `asboot`, Vòng Đời Task OSEK Và Mô Hình Polling vs Preemptive RTOS

Trong quá trình đào sâu mã nguồn Bootloader `asboot` của dự án `Study_AUTOSAR`, một phát hiện kiến trúc rất thú vị xuất hiện tại tệp [`as/com/as.infrastructure/boot/common/main.c`](../../as/com/as.infrastructure/boot/common/main.c): hàm `StartOS()` lại chứa một vòng lặp vĩnh cửu `for(;;)` tuần hoàn gọi hàng loạt hàm `Can_MainFunction_Read/Write`, `CanTp_MainFunction`, `Dcm_MainFunction`.

Hiện tượng này thoạt nhìn có vẻ mâu thuẫn với nguyên lý điều phối đa nhiệm tiền chiếm (Preemptive Multitasking) của hệ điều hành thời gian thực OSEK/VDX chuẩn AUTOSAR OS trong `ascore`. Mục này sẽ bóc tách toàn diện bản chất kỹ thuật, giải tỏa các hiểu lầm về việc cấp phát bộ nhớ Task, và làm sáng tỏ sự tương phản giữa hai kiến trúc thực thi trong hệ thống.

```
                    HỆ THỐNG PHÂN NHÁNH THỰC THI TRONG DỰ ÁN
                                       │
        ┌──────────────────────────────┴──────────────────────────────┐
        ▼                                                             ▼
[BẢN BUILD BOOTLOADER: asboot]                                [BẢN BUILD APPLICATION: ascore]
(as/com/as.infrastructure/boot/common/main.c)               (as/com/as.infrastructure/system/kernel/askar)
        │                                                             │
        ▼                                                             ▼
#ifdef USE_ANYOS                                            OSEK RTOS Chuẩn (BCC1 / ECC1)
Mock OS / Bare-metal Super-Loop                             Preemptive Scheduling Engine
        │                                                             │
        ▼                                                             ▼
for(;;) polling liên tục                                    StartOS() khởi tạo & nhảy vào Task
Can_MainFunction_Read/Write                                 Cpu chạy trong Task (SchM_BswService)
CanTp_MainFunction, Dcm_MainFunction                        Được đánh thức bởi Hardware Timer (Alarm 10ms)
        │                                                             │
        ▼                                                             ▼
Phục vụ: Nạp Flash UDS / XCP                                Phục vụ: Ứng dụng điều khiển ComStack đầy đủ
(Không dùng COM, không dùng RTE)                            (Can -> CanIf -> PduR -> COM -> RTE -> SWC)
```

#### 1. Dẫn chứng mã nguồn Bootloader (`asboot`)
Xem xét trực tiếp hàm `StartOS()` tại [`as/com/as.infrastructure/boot/common/main.c: L171-L205`](../../as/com/as.infrastructure/boot/common/main.c#L171-L205):

```c
#ifdef USE_ANYOS
void StartOS( AppModeType mode )
{
	static TickType preTick = 1;
	(void) mode;
	StartupHook();
	OsTickCounter = 1;
	StartOsTick();
	for(;;)
	{
		Irq_Enable();
		BL_HwMonitor();
		#ifdef USE_CAN
		Can_MainFunction_Read();
		Can_MainFunction_Write();
		#endif
		#ifdef USE_SHELL
		SHELL_Mainloop();
		#endif

		if(preTick != OsTickCounter)
		{
			#ifdef USE_CANTP
			CanTp_MainFunction();
			#endif
			#ifdef USE_DCM
			Dcm_MainFunction();
			#endif
			#ifdef USE_XCP
			Xcp_MainFunction();
			#endif
			BL_MainFunction();
			preTick = OsTickCounter;
		}
	}
}
#endif
```

#### 2. Vì sao có sự tồn tại của vòng lặp `for(;;)` này trong Bootloader?
Sự tồn tại của vòng lặp này hoàn toàn **bình thường và là một giải pháp thiết kế kinh điển** trong phần mềm nhúng ô tô vì 2 lý do cốt lõi:

1. **Tuân thủ giao diện khởi tạo AUTOSAR EcuM (ECU State Manager):**
   - Theo chuẩn kiến trúc AUTOSAR, chuỗi khởi động của ECU luôn đi qua hàm [`EcuM_Init()`](../../as/com/as.infrastructure/boot/common/main.c#L216-L253). Sau khi khởi tạo đồng hồ, ngoại vi, CAN Driver và các module BSW, bước cuối cùng của `EcuM_Init()` bắt buộc phải bàn giao quyền điều khiển cho hệ điều hành bằng lời gọi:
     ```c
     StartOS(OSDEFAULTAPPMODE); /* Dòng 251 main.c */
     ```
   - Để module `EcuM` có thể tái sử dụng nguyên vẹn mà không cần sửa đổi mã nguồn, Bootloader phải cung cấp một hàm mang đúng tên `StartOS(AppModeType mode)`.

2. **Bản chất Bare-metal Mock OS / Super-Loop của Bootloader:**
   - Bootloader là chương trình nằm ở vùng Flash độc lập (thường là Sector 0). Mục tiêu tối thượng của Bootloader là:
     * **Kích thước cực nhỏ (Ultra-low Footprint):** Chiếm dung lượng FLASH tối thiểu (thường < 16KB - 32KB) và RAM cực ít để nhường tài nguyên cho Application.
     * **Tính tất định và đơn giản:** Bootloader chỉ làm đúng một nhiệm vụ là tiếp nhận gói tin chẩn đoán UDS (hoặc XCP) qua CAN, ghi dữ liệu vào Flash và nhảy sang Application. Nó không cần các tính năng đa nhiệm phức tạp, không cần quản lý tài nguyên (Resource Mutex), không cần chuyển ngữ cảnh (Context Switching).
   - Nếu Bootloader kéo theo toàn bộ nhân OSEK RTOS (bảng TCB, Task Stacks riêng biệt, Scheduler logic), kích thước nhị phân sẽ phình to gấp nhiều lần và làm tăng nguy cơ lỗi.
   - Do đó, macro `#ifdef USE_ANYOS` được kích hoạt để biến `StartOS()` thành một **Super-Loop Polling Architecture** (Vòng lặp siêu tuần hoàn bare-metal).

#### 3. Đối Chiếu Chuyên Sâu: `StartOS()` Bootloader (`asboot`) vs `StartOS()` OSEK RTOS Chuẩn (`ascore`)

Để hiểu rõ sự khác biệt bản chất, hãy đối chiếu hàm `StartOS()` của Bootloader ở trên với hàm `StartOS()` thực sự của hệ điều hành OSEK RTOS trong dự án tại [`as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c: L183-L209`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L183-L209):

```c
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

	OSStartupHook();
#ifdef USE_SMP
	Os_PortSpinLock();
#endif
	Sched_GetReady();
	Os_PortStartFirstDispatch();
	while(1);
}
```

##### Bảng so sánh cơ chế hoạt động:

| Đặc tính kỹ thuật | `StartOS()` trong Bootloader (`boot/common/main.c`) | `StartOS()` trong OSEK RTOS Chuẩn (`askar/kernel/kernel.c`) |
| :--- | :--- | :--- |
| **Kiểu kiến trúc** | **Bare-metal Super-Loop Polling** (Vòng lặp quét cờ). | **Preemptive Multi-Tasking RTOS** (Hệ điều hành đa nhiệm tiền chiếm). |
| **Hành vi hàm** | Chạy vào vòng lặp `for(;;)` vô tận ngay trong stack của hàm `main()`. | Khởi tạo cấu trúc dữ liệu Kernel rồi gọi `Os_PortStartFirstDispatch()`. |
| **Điểm trả về (Return)** | **Không bao giờ thoát** vòng lặp `for(;;)`. | **Không bao giờ quay lại** `main()`. CPU nạp ngữ cảnh (Registers/PC) của Task ưu tiên cao nhất và nhảy thẳng vào Task đó. |
| **Chuyển ngữ cảnh (Context Switch)** | **Không có**. Tất cả các hàm chạy tuần tự trên cùng một Stack duy nhất (Main Stack Pointer - MSP). | **Có**. CPU lưu trữ và khôi phục các thanh ghi (R0-R12, LR, PC, xPSR) giữa các Task Stack riêng rẽ. |
| **Chiếm dụng tài nguyên** | Cực thấp (Flash ~ vài KB, RAM ~ vài trăm bytes). | Cần phân bổ RAM Stack cho từng Extended Task và bảng quản lý TCB của RTOS. |

> [!NOTE]
> Vòng lặp `while(1);` ở dòng 208 của [`kernel.c`](../../as/com/as.infrastructure/system/kernel/askar/kernel/kernel.c#L208) là một vòng lặp phòng vệ (Defensive Trap). Trong điều kiện bình thường, `Os_PortStartFirstDispatch()` đã thay đổi Program Counter (PC) của CPU để nhảy vào mã của Task đầu tiên, nên dòng `while(1);` này không bao giờ được chạm tới.

#### 4. Giải Mã Vòng Đời Task OSEK & Vấn Đề Cấp Phát Bộ Nhớ (RAM vs FLASH)

Một thắc mắc kinh điển của kỹ sư nhúng khi tiếp cận AUTOSAR: *"Các Task trong AUTOSAR sau khi chạy có bị xóa đi (delete) để giải phóng vùng nhớ cho Task khác không?"*

Cần phân định rạch ròi giữa hai phân vùng nhớ vật lý **FLASH** và **RAM** theo chuẩn OSEK/VDX OS:

```
                            BẢN ĐỒ BỘ NHỚ CỦA TASK TRONG AUTOSAR
┌─────────────────────────────────────────────────────────────────────────────────────────────┐
│ 1. BỘ NHỚ FLASH (MÃ NGUỒN CỐ ĐỊNH - KHÔNG BAO GIỜ BỊ XÓA)                                   │
│ ┌─────────────────────────────┐ ┌─────────────────────────────┐ ┌─────────────────────────┐ │
│ │ TASK(Task_10ms) Code (.text)│ │ TASK(Task_100ms) Code(.text)│ │ TASK(SchM_BswService)   │ │
│ └─────────────────────────────┘ └─────────────────────────────┘ └─────────────────────────┘ │
└─────────────────────────────────────────────────────────────────────────────────────────────┘
                                               │
                                               ▼
┌─────────────────────────────────────────────────────────────────────────────────────────────┐
│ 2. BỘ NHỚ RAM (CALL STACK & BIẾN CỤC BỘ)                                                    │
│                                                                                             │
│ [MÔ HÌNH BASIC TASK (BCC1) - SINGLE-STACK SHARING]                                          │
│ ┌─────────────────────────────────────────────────────────────────────────────────────────┐ │
│ │                    VÙNG RAM STACK CHUNG DUY NHẤT (SHARED STACK)                         │ │
│ │ Task A chạy -> chiếm Stack -> TerminateTask() -> GIẢI PHÓNG RAM -> Task B tái sử dụng   │ │
│ └─────────────────────────────────────────────────────────────────────────────────────────┘ │
│                                                                                             │
│ [MÔ HÌNH EXTENDED TASK (ECC1) - DEDICATED STACK]                                            │
│ ┌──────────────────────────────────────────┐ ┌────────────────────────────────────────────┐ │
│ │ RAM Stack Riêng Của Task X (Dedicated)   │ │ RAM Stack Riêng Của Task Y (Dedicated)     │ │
│ │ Khi WaitEvent() -> Stack giữ nguyên!     │ │ Không thể chia sẻ với Task khác.           │ │
│ └──────────────────────────────────────────┘ └────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────────────────────────────────────┘
```

* **Bộ nhớ FLASH (Code Segment / `.text`):**
  - Mã nhị phân của tất cả các Task (ví dụ `TASK(SchM_BswService) { ... }`) được ghi cố định vào Flash trong quá trình nạp chương trình (Flashing).
  - Task **KHÔNG BAO GIỜ** bị xóa khỏi Flash khi kết thúc. Chúng luôn nằm sẵn ở đó chờ bộ lập lịch kích hoạt.

* **Bộ nhớ RAM (Stack & Execution Context):**
  - **Basic Task (Chuẩn OSEK BCC1 / BCC2):** Chỉ có 3 trạng thái (`SUSPENDED`, `READY`, `RUNNING`), không có trạng thái `WAITING`. Khi xong việc bắt buộc gọi `TerminateTask()`. Chuẩn OSEK BCC1 cho phép tất cả Basic Task chia sẻ chung 1 vùng nhớ RAM Stack duy nhất: khi Task A xong thì giải phóng stack để Task B vào tái sử dụng.
  - **Extended Task (Chuẩn OSEK ECC1 / ECC2):** Có thêm trạng thái `WAITING` (chờ sự kiện qua `WaitEvent()`). Khi chờ, biến cục bộ và thanh ghi CPU phải được bảo toàn nguyên vẹn, do đó mỗi Extended Task bắt buộc phải có riêng một vùng RAM Stack độc lập (Dedicated Stack) không thể chia sẻ.

#### 5. Chức Năng Từng Hàm Polling Trong Vòng Lặp `StartOS()` Của Bootloader

Trong vòng lặp `for(;;)` của Bootloader, các hàm được chia làm 2 nhóm tốc độ thực thi:

```c
for(;;)
{
    Irq_Enable();
    BL_HwMonitor();             /* [Nhóm 1]: Quét liên tục tốc độ cao (Back-to-back Polling) */
    Can_MainFunction_Read();
    Can_MainFunction_Write();
    SHELL_Mainloop();

    if(preTick != OsTickCounter) /* [Nhóm 2]: Quét định kỳ 1ms (Pseudo-Tick Scheduling) */
    {
        CanTp_MainFunction();
        Dcm_MainFunction();
        Xcp_MainFunction();
        BL_MainFunction();
        preTick = OsTickCounter;
    }
}
```

* **Nhóm 1: Quét liên tục tốc độ tối đa (Continuous Polling):**
  1. [`BL_HwMonitor()`](../../as/com/as.infrastructure/boot/common/main.c#L154-L159): Làm tươi Watchdog Timer phần cứng, kiểm tra chân phần cứng Boot-Pin để xác định người dùng có ép vào chế độ nạp hay không.
  2. [`Can_MainFunction_Read()`](../../as/com/as.infrastructure/boot/common/main.c#L183): Quét liên tục cờ nhận của Mailbox CAN phần cứng (bit `FMP` trong thanh ghi `CAN_RF0R`), ngay khi có gói tin mới lập tức chuyển lên [`CanIf_RxIndication()`](../../as/com/as.infrastructure/boot/common/main.c#L88-L105).
  3. [`Can_MainFunction_Write()`](../../as/com/as.infrastructure/boot/common/main.c#L184): Kiểm tra cờ truyền phần cứng (bit `RQCP` trong thanh ghi `CAN_TSR`) để gọi `CanIf_TxConfirmation()` giải phóng buffer truyền.

* **Nhóm 2: Điều phối định kỳ 1ms bằng cờ Tick (`preTick != OsTickCounter`):**
  4. [`CanTp_MainFunction()`](../../as/com/as.infrastructure/boot/common/main.c#L193): Quản lý các bộ đếm thời gian truyền nhận đa khung ISO 15765-2 ($N\_Ar, N\_As, N\_Bs, N\_Cr$), đảm bảo phát Flow Control (FC) đúng hạn và kiểm tra timeout giữa các Consecutive Frame (CF).
  5. [`Dcm_MainFunction()`](../../as/com/as.infrastructure/boot/common/main.c#L196): Quản lý máy trạng thái chẩn đoán UDS (ISO 14229) và các bộ đếm thời gian dịch vụ ($P2Server, P2^*Server, S3Server$). Duy trì phiên nạp `$10 02` (ProgrammingSession) và kiểm soát mở khóa bảo mật `$27` (SecurityAccess Seed & Key).
  6. [`Xcp_MainFunction()`](../../as/com/as.infrastructure/boot/common/main.c#L199): Quản lý giao thức ASAM XCP on CAN phục vụ đo kiểm hoặc nạp nhanh bộ nhớ.
  7. [`BL_MainFunction()`](../../as/com/as.infrastructure/boot/common/main.c#L201): Tiếp nhận payload từ DCM qua dịch vụ `$34` (RequestDownload) và `$36` (TransferData), ra lệnh cho Flash Driver xóa các Sector đích, ghi nhị phân mới vào Flash, và tính toán CRC checksum (dịch vụ `$31` RoutineControl).

#### 6. Tổng Kết: Sự Tương Phản Giữa Hai Luồng Xử Lý Trong Hệ Thống

| Tiêu chí kỹ thuật | Luồng 1: Ứng dụng điều khiển thời gian thực (`ascore`) | Luồng 2: Nạp Flash Bootloader / Chẩn đoán UDS (`asboot`) |
| :--- | :--- | :--- |
| **Chuỗi module tham gia** | `CAN Driver` $\rightarrow$ `CanIf` $\rightarrow$ `PduR` $\rightarrow$ `COM` $\rightarrow$ `RTE` $\rightarrow$ `SWC`. | `CAN Driver` $\rightarrow$ `CanIf` $\rightarrow$ `CanTp` $\rightarrow$ `PduR` $\rightarrow$ `Dcm` $\rightarrow$ `Bootloader (BL)`. |
| **Sự hiện diện của COM & RTE** | **BẮT BUỘC**. COM giải mã Signal từ I-PDU, RTE điều phối truyền nhận tới SWC. | **HOÀN TOÀN KHÔNG CÓ**. Tầng DCM trao đổi trực tiếp với Bootloader qua Service Handlers. |
| **Môi trường thực thi (Environment)** | **OSEK RTOS Preemptive Kernel**. Các hàm `Com_MainFunctionRx`, `Can_MainFunction_...` nằm trong Task tuần hoàn [`TASK(SchM_BswService)`](../../as/com/as.infrastructure/system/SchM/SchM.c#L491-L521) kích hoạt bởi Alarm 10ms. | **Bare-metal Super-Loop Polling**. Các hàm `Can_MainFunction_...`, `CanTp_...`, `Dcm_...` nằm trong vòng lặp `for(;;)` của `StartOS(USE_ANYOS)`. |
| **Mục đích sử dụng trên xe** | Vận hành xe bình thường (điều khiển động cơ, phanh ABS, hiển thị đồng hồ tốc độ). | Sửa chữa tại gara (Diagnostic Tester) hoặc cập nhật phần mềm ECU tại nhà máy sản xuất (End-of-Line Flashing / OTA). |

---

## 7. Thực Chiến & Hands-On Exercise

🛠️ **Hands-On Exercise: Dùng CANoe/PCAN gửi UDS frame đọc DTC và parse response**
**Yêu cầu:** Kết nối máy tính (cài đặt phần mềm CANoe hoặc PCAN-Explorer) với mạng CAN của xe qua cổng OBD-II.
**Bước 1:** Gửi UDS Request đọc mã lỗi:
`Tx: 03 19 02 08 00 00 00 00`
*(Giải thích: `03` là PCI độ dài gói Single Frame, `19 02` là Service ReadDTCByStatusMask, `08` là Mask lọc theo bit 3 - Confirmed DTC).*
**Bước 2:** ECU xử lý và trả về UDS Response. Nhận khung phản hồi:
`Rx: 07 59 02 09 0A 7E 2F 00`
**Bước 3:** Parse Response:
*   `07`: Độ dài nội dung 7 byte.
*   `59 02`: Positive Response của dịch vụ 19 02 (19 + 40 = 59).
*   `09`: DTC Status Availability Mask của ECU (báo cho Tester biết ECU có thể cung cấp các trạng thái nào).
*   `0A 7E`: Chính là mã lỗi `P0A7E` được lưu dưới dạng Hex.
*   `2F`: Status Byte của lỗi này (0x2F tức là 0010 1111 dạng nhị phân, bit 0,1,2,3 và 5 đều bật $\rightarrow$ TestFailed + Confirmed + Pending + TestFailedSinceLastClear).

🎯 **Real-world Scenario:**
Xe điện (EV) đang đi trên cao tốc, tài xế thấy báo lỗi hệ thống pin (BMS) nhấp nháy trên đồng hồ trung tâm. Thợ sửa xe đưa xe vào gara, dùng máy chẩn đoán cắm vào cổng OBD-II, gửi lệnh `19 04` (Read DTC Snapshot) để đọc Freeze Frame của mã lỗi P0A7E. Khi phân tích Freeze Frame trên màn hình máy scan, thợ thấy `Max Cell Temp` là 65 độ C tại thời điểm lỗi phát sinh, trong khi `Vehicle Speed` đang là 120km/h. Thợ sửa chữa tiếp tục kích hoạt Routine Control `0x31` bật bơm nước bằng tay, kết quả thấy bơm quay lờ đờ, dòng điện tiêu thụ thấp. Kết luận: Hệ thống làm mát pin bị nghẽn (do mô tơ bơm nước làm mát yếu đi sau thời gian sử dụng), dẫn đến nhiệt độ cell pin không kịp thoát khi xả dòng lớn chạy cao tốc. Thợ quyết định thay cụm bơm nước.

---

## 8. Các Cạm Bẫy Phổ Biến (Common Pitfalls)

1. ⚠️ **NRC 0x78 Loop:** ECU trả về NRC 0x78 (Response Pending) liên tục mà không có điểm dừng khi thao tác NvM bị kẹt hoặc phần cứng Fls bị lỗi không thể hoàn thành lệnh, làm Tester bị treo vô hạn, ảnh hưởng đến quy trình sản xuất End-Of-Line. ✅ *Khắc phục: Phải cấu hình thông số DcmDspMaxNumOf0x78 trong DCM để giới hạn số vòng lặp tối đa, quá giới hạn thì abort và trả về NRC `0x22` hoặc `0x10`.*
2. 💀 **Seed=0 Vulnerability:** Thuật toán sinh random trong chip (TRNG - True Random Number Generator) bị lỗi khởi tạo, lúc nào cũng sinh ra `Seed` bằng `0x00000000`. Hacker bắt được gói, dễ dàng tìm được khóa bí mật (SecretKey) nếu thuật toán là hàm toán học đơn giản. ✅ *Khắc phục: Luôn kiểm tra Seed sinh ra, nếu bằng 0 phải sinh lại. Hơn nữa, tích hợp các chuẩn mã hóa HSM (Hardware Security Module) hoặc AES-128 để mã hóa Seed-Key.*
3. ❌ **NvM Blocking:** Gọi trực tiếp hàm ghi Flash (`Fls_Write`) bên trong một hàm ngắt (Interrupt ISR) hoặc MainFunction đồng bộ của ứng dụng. Điều này chiếm trọn CPU, gây treo Task, OS Watchdog reset ECU. ✅ *Khắc phục: Bắt buộc gọi `NvM_WriteBlock` (Async) để ghi ngầm nền, và cung cấp callback `Rte_Call_NvM_JobFinished()`.*
4. ⚠️ **Redundant block bị corruption cả 2 bản:** Mất nguồn điện đúng lúc hệ thống đang ghi song song hoặc ghi đè cả hai block dự phòng cùng một lúc. ✅ *Khắc phục: Kiến trúc module MemIf và Fee phải xử lý ghi tuần tự (Sequential). Ghi xong Copy 1 hoàn chỉnh, cập nhật Management byte (trạng thái hợp lệ), xác nhận thành công, rồi mới bắt đầu ghi Copy 2. Vậy nếu mất điện lúc ghi Copy 1, ta còn Copy 2 nguyên vẹn, và ngược lại.*
5. ❌ **Bỏ qua Negative Response khi Routine Control:** Tester gửi lệnh kích hoạt hàm xả gió phanh ABS (`0x31 0x01 0x02 0x03`), Tester (máy chẩn đoán của thợ) nhận về khung NRC `0x7F 0x31 0x22` (Conditions Not Correct, do ECU từ chối vì xe đang chạy ở tốc độ cao). Tester lại hiển thị cho thợ là "Bắt đầu xả gió thành công" vì lập trình viên quên bắt lỗi. Gây hiểu nhầm vô cùng nguy hiểm.

---

## 9. Bằng Chứng Mã Nguồn & Định Nghĩa Giao Tiếp

### 9.1 Cấu Trúc Khối Dữ Liệu NvM: `NvM.h`
> 📁 **Mã nguồn định nghĩa API:** [`as/com/as.infrastructure/include/NvM.h`](../../as/com/as.infrastructure/include/NvM.h)  
> 🔧 **Hiện thực hóa BSW:** [`as/com/as.infrastructure/memory/NvM/NvM.c#L1887`](../../as/com/as.infrastructure/memory/NvM/NvM.c#L1887) (`NvM_MainFunction`)

```c
/* Khởi tạo toàn bộ ngăn xếp NvM */
void NvM_Init(void);

/* Đọc đồng loạt toàn bộ dữ liệu từ Flash lên RAM lúc khởi động (Gọi từ EcuM) */
void NvM_ReadAll(void);

/* Ghi đồng loạt toàn bộ dữ liệu từ RAM xuống Flash lúc tắt nguồn (Gọi từ EcuM) */
void NvM_WriteAll(void);

/* Yêu cầu ghi 1 block bất đồng bộ (Gọi từ App SWC) */
Std_ReturnType NvM_WriteBlock(NvM_BlockIdType BlockId, const uint8 *NvM_SrcPtr);

/* Yêu cầu đọc 1 block bất đồng bộ */
Std_ReturnType NvM_ReadBlock(NvM_BlockIdType BlockId, uint8 *NvM_DstPtr);

/* Lấy trạng thái kết quả của yêu cầu bất đồng bộ (Đang PENDING, OK, hay FAILED) */
Std_ReturnType NvM_GetErrorStatus(NvM_BlockIdType BlockId, NvM_RequestResultType *RequestResultPtr);
```

🔧 **Code Example: NvM_WriteBlock với callback khi ghi xong**
```c
// File: Bms_NvM_Callback.c
// Hàm này được cấu hình gọi khi NvM xử lý xong Job trong hàng đợi cho một Block cụ thể (Ví dụ block cấu hình dòng xả)
Std_ReturnType NvM_JobFinished_BMS_Config(uint8 ServiceId, NvM_RequestResultType JobResult) {
    if (JobResult == NVM_REQ_OK) {
        // Ghi thành công vào bộ nhớ phi bốc hơi, gửi notification cho State Machine của BMS
        Bms_UpdateStatus_NvmWrite(BMS_NVM_SUCCESS);
    } else {
        // Lỗi ghi bộ nhớ (ví dụ do Flash bị mòn, vượt quá tuổi thọ, hoặc lỗi phần cứng)
        Bms_UpdateStatus_NvmWrite(BMS_NVM_FAILED);
        // Báo lỗi hệ thống bộ nhớ lên DEM, để kỹ thuật viên biết ECU đã hư phần cứng lưu trữ
        (void) Dem_SetEventStatus(DEM_EVENT_EEPROM_ERROR, DEM_EVENT_STATUS_FAILED);
    }
    return E_OK; // Return OK cho BSW caller
}
```

### 9.2 Báo Cáo Lỗi Từ Ứng Dụng Lên DEM: `Dem.h`
> 📁 **Mã nguồn định nghĩa API:** [`as/com/as.infrastructure/include/Dem.h`](../../as/com/as.infrastructure/include/Dem.h)  
> 🔧 **Hiện thực hóa BSW:** [`as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2640`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2640) (`Dem_SetEventStatus`) & [`Dem.c#L3053`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L3053) (`Dem_ClearDTC`)

```c
/* Hàm API cốt lõi để SWC hoặc BSW báo cáo trạng thái lỗi cho DEM */
Std_ReturnType Dem_SetEventStatus(
    Dem_EventIdType     EventId,       /* Mã định danh sự kiện lỗi (Được gen từ cấu hình) */
    Dem_EventStatusType EventStatus    /* Trạng thái: DEM_EVENT_STATUS_PASSED hoặc DEM_EVENT_STATUS_FAILED */
);

/* Hàm xóa mã lỗi chẩn đoán (Được gọi từ DCM khi nhận UDS 0x14) */
Std_ReturnType Dem_ClearDTC(
    uint32              DTC,           /* Mã DTC 3-byte hoặc 0xFFFFFF (Clear All) */
    Dem_DTCKindType     DTCKind,       /* Nhóm lỗi: DEM_DTC_KIND_ALL_DTCS */
    Dem_DTCOriginType   DTCOrigin      /* Vùng nhớ lưu: DEM_DTC_ORIGIN_PRIMARY_MEMORY */
);
```

🔧 **Code Example: Implement Dem_SetEventStatus trong BMS SWC cho lỗi quá nhiệt**
```c
// File: Bms_App.c
// Task giám sát nhiệt độ định kỳ mỗi 50ms
void BMS_MonitorTemperature(void) {
    // Lấy nhiệt độ cao nhất từ tất cả các cell pin (qua BSW ADC hoặc Sensor)
    float CurrentMaxTemp = Adc_GetMaxCellTemperature();
    
    // Nếu nhiệt độ lớn hơn 60 độ, báo lỗi FAILED
    if (CurrentMaxTemp >= 60.0f) {
        (void) Dem_SetEventStatus(DEM_DTC_BMS_OVERTEMP_P0A7E, DEM_EVENT_STATUS_FAILED);
        
        // Có thể bổ sung cơ chế Derating (giảm công suất xe để bảo vệ) tại đây
        Bms_ActivatePowerDerating(DERATING_LEVEL_SEVERE);
    } 
    // Nếu nhiệt độ giảm xuống mức an toàn, báo PASSED
    else if (CurrentMaxTemp <= 50.0f) {
        // Hiện tượng Hysteresis (trễ) giữa 50 - 60 giúp lọc rung chập chờn
        (void) Dem_SetEventStatus(DEM_DTC_BMS_OVERTEMP_P0A7E, DEM_EVENT_STATUS_PASSED);
        Bms_DeactivatePowerDerating();
    }
}
```

---

### 9.3 Cấu Trúc Khối Nạp Flash Của Bootloader: `bl_core.c` & `bl_sessec.c`
> 📁 **Mã nguồn Bootloader:** [`as/com/as.infrastructure/boot/common/bl_core.c: L73-L79`](../../as/com/as.infrastructure/boot/common/bl_core.c#L73-L79) & [`bl_core.c: L402-L416`](../../as/com/as.infrastructure/boot/common/bl_core.c#L402-L416)

```c
static BL_MemoryInfoType blMemoryList[] = {
	/* STM32F017VC  */ { 0x00010000, 0x00040000, 0xFF, 0x04|0x02|0x01 },
	/* VERSATILEPB  */ { 0x00040000, 0x08000000, 0xFF, 0x04|0x02|0x01 },
	/* MPC56XX      */ { 0x00020000, 0x00180000, 0xFF, 0x04|0x02|0x01 },
	/* MC9S12XEP100 */ { 0x00004000, 0x00FBC000, 0xFF, 0x04|0x02|0x01 },
	/* FLASH DRIVER */ { 0x00000000, 0x00001000, 0xFD, 0x04|0x02|0x01 },
};
```
```c
Std_ReturnType BL_TestJumpToApplicatin(uint8 *inBuffer, uint8 *outBuffer, Dcm_NegativeResponseCodeType *errorCode)
{

	imask_t imask;

	Irq_Save(imask);

	application_main();

	Irq_Restore(imask);
	/* impossible return, failed */
	*errorCode = DCM_E_REQUEST_OUT_OF_RANGE;

	return E_NOT_OK;
}
```

---

### 9.4 Cấu Hình Tổng Thể ComStack, Diagnostic & Memory Trong ARXML Sạch
> 📁 **Tệp cấu hình ARXML sau tiền xử lý (Dùng cho ARXML Tree View):** [`as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml)  
> ⚠️ **Lưu ý kỹ nghệ:** File template nguồn [`as/com/as.application/common/autosar.arxml`](../../as/com/as.application/common/autosar.arxml) chứa các chỉ thị C-preprocessor `#ifdef`, do đó parser XML chuẩn sẽ báo lỗi. Khi kiểm tra cấu trúc cây AUTOSAR BSW, kỹ sư **bắt buộc mở file sạch sau tiền xử lý** tại thư mục build.

| Module BSW | Vị Trí Dòng Trong `autosar_tree.arxml` | Đối Tượng Cấu Hình Nổi Bật |
|:---:|:---:|---|
| **DCM** | [`autosar_tree.arxml: L444-L670`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L444-L670) | `BufferList` (512B), `SessionList` (DS, PRGS, EXTDS), `SecurityList` (L0, L1 Seed/Key, L6 Bootloader), `ProtocolList` (UDS_ON_CAN) |
| **DEM** | [`autosar_tree.arxml: L1068-L1163`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L1068-L1163) | `DTCClassList` (DTCAirbag 0x180001), `ExtendedDataRecordClassList` (Odometer 4B), `FreezeFrameClassList`, `EventParameterList` |
| **NvM** | [`autosar_tree.arxml: L831-L974`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L831-L974) | `BlockList` (`Time`, `Config`, `DemFreezeFrame`, `DemHealing`), CRC16, NVRAM Device Reference (`Fee`) |
| **FEE** | [`autosar_tree.arxml: L792-L815`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L792-L815) | `VirtualPageSize` (8 Bytes), Quản lý kích thước Block Flash ảo |
| **FLS** | [`autosar_tree.arxml: L780-L791`](../../as/build/nt/stm32f107vc/ascore/config/autosar_tree.arxml#L780-L791) | Phân vùng Sector `NVM` vật lý trên vi điều khiển |

---

## 10. Đúc Kết Kỹ Nghệ & Bảng Tra Cứu APIs

```
[BẢNG TỔNG KẾT VAI TRÒ DIAGNOSTIC & MEMORY STACK TRONG AUTOSAR CLASSIC]

1. DCM (Diagnostic Communication Manager):
   - Xử lý phiên làm việc (Session Control 0x10) và xác thực bảo mật Seed/Key (Security Access 0x27).
   - Tiếp nhận và định tuyến các dịch vụ UDS 0x11, 0x14, 0x19, 0x22, 0x2E, 0x31.
   - Quản lý P2, P2* timeout, phát sinh NRC 0x78 khi hệ thống bận rộn.

2. DEM (Diagnostic Event Manager):
   - Quản lý tập trung toàn bộ mã lỗi DTC 3-byte và Status Byte 8-bit từ tất cả SWC.
   - Cung cấp thuật toán lọc rung lỗi (Debounce Counter/Timer) giảm thiểu false-positive.
   - Chụp dữ liệu đóng băng Freeze Frame Data Record và Extended Data Record tại tích tắc lỗi xảy ra.
   - Quyết định việc bật đèn cảnh báo MIL (Check Engine).

3. NVM (Non-Volatile Memory Manager):
   - Đọc/Ghi dữ liệu bất đồng bộ xuống phần cứng lưu trữ vật lý.
   - Hỗ trợ Native, Redundant (2 bản sao an toàn chống mất nguồn), Dataset blocks.
   - Tự động hóa tiến trình NvM_ReadAll lúc Startup và NvM_WriteAll lúc Shutdown xe.
   - Đảm bảo tính toàn vẹn qua cấu hình CRC16/CRC32.

4. FEE (Flash EEPROM Emulation):
   - Giả lập hành vi EEPROM (ghi nhỏ lẻ byte) trên nền tảng bộ nhớ Flash (buộc xóa sector).
   - Phân tán mức độ hao mòn số lần ghi (Wear Leveling) bảo vệ chip.
   - Tự động thu gom vùng nhớ rác (Garbage Collection) trong nền.
```

---

## 11. Bộ Câu Hỏi Phỏng Vấn (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)

> 💡 **Bối cảnh buổi phỏng vấn:** Các câu hỏi dưới đây được đặt theo đúng văn phong thực tế của Senior BSW tại Việt Nam khi phỏng vấn kỹ sư đã làm Bare-metal / FreeRTOS / Linux nhảy ngang sang AUTOSAR — ít hỏi thuộc lòng từ khóa học thuật, tập trung vào **lý do kiến trúc, khác biệt với RTOS/Linux, và xử lý sự cố phần cứng trên xe**.

**Q1 (So sánh RTOS/Linux vs AUTOSAR BSW):** *"Em từng làm FreeRTOS/Linux rồi — bình thường ghi Flash thì tạo một thread riêng hoặc cho task ngủ (`sleep`/semaphore) chờ ghi xong là được. Sao trong AUTOSAR lại phải viết `switch-case` cắt nhỏ ghi từng mảnh 8 byte mỗi nhịp 10ms mà không cho nó ngủ chờ luôn cho gọn?"*
> *Gợi ý trả lời ghi điểm:* Trên FreeRTOS hay Linux, mỗi thread có **stack riêng sống suốt vòng đời**, nên hàm ghi có thể ngủ giữa chừng (`vTaskDelay`, `xSemaphoreTake`, `wait_event`) rồi OS tự khôi phục đúng dòng code đó. Còn trong AUTOSAR Classic, các module hạ tầng (`NvM`, `Fee`, `Fls`, `Can`, `Com`, `Dcm`...) thường chạy nối tiếp trong **cùng một Basic Task định kỳ (như 10ms)** chạy một mạch tới hết hàm rồi thoát sạch stack. Nếu cho `Fls` ngủ chờ Flash 50ms ở giữa, toàn bộ truyền nhận CAN và giám sát an toàn phía sau sẽ bị treo theo; còn nếu tách 25 thread riêng chỉ để ngủ chờ thì sẽ ngốn sạch RAM quý giá của MCU ô tô. Vì vậy BSW buộc phải dùng **máy trạng thái + cắt chunk nhỏ theo từng tick 10ms**.

**Q2 (Phần cứng Flash nội & Linker Script):** *"Nếu MCU chỉ có 1 bank Flash nội vừa chạy code chương trình vừa dùng để lưu mã lỗi/cấu hình, lúc xóa hoặc ghi Flash có nguy cơ gì làm xe mất kết nối CAN hoặc reset Watchdog? Em xử lý thế nào ở tầng driver và Linker?"*
> *Gợi ý trả lời ghi điểm:* Đây là xung đột **đọc-trong-khi-ghi (RWW Stall)**. Trên Flash Single-Bank, khi mạch bơm cao áp đang xóa hoặc nạp cell nhớ, toàn bộ mạch đọc của Flash bị khóa — nếu CPU vẫn lấy lệnh từ Flash thì bus lệnh bị đóng băng, làm đứng toàn bộ ngắt CAN, timer và Watchdog. Cách xử lý gồm 3 lớp: (1) dùng macro đặt hàm thao tác thanh ghi Flash (như hàm nạp/xóa mức thấp) vào section riêng (`.ramcode` / `.ramtext`) trong **Linker Script** để startup copy từ Flash lên **RAM** chạy hoàn toàn trên bus SRAM; (2) chỉ mở khóa bộ điều khiển Flash ngay trước khi ghi 1 chunk rồi khóa cứng lại ngay (`FLASH_Lock()`); (3) cắt nhỏ theo chunk 8 bytes mỗi nhịp 10ms để giữ thời gian chiếm CPU ở mức vài trăm micro-giây.

**Q3 (Giả lập EEPROM trên Flash — `Fee`):** *"Chip trên mạch không có EEPROM rời, phải dùng Flash nội để lưu số km hay thông số thay đổi liên tục. Nếu cứ sửa vài byte lại xóa cả sector Flash thì nhanh hỏng chip lắm — tầng phần mềm giải quyết bài toán này bằng mẹo gì?"*
> *Gợi ý trả lời ghi điểm:* Tầng **`Fee` (Flash EEPROM Emulation)** tạo ra một lớp vỏ phần mềm đánh lừa tầng trên (`NvM`) như đang dùng EEPROM. Thay vì xóa sector cũ mỗi lần cập nhật, `Fee` **ghi nối tiếp bản mới vào vùng trống kế tiếp** trên Flash (gồm phần thông tin quản trị + dữ liệu + cờ chốt xác nhận hợp lệ) rồi cập nhật bảng trỏ địa chỉ mới nhất trên RAM. Chỉ khi một vùng nhớ ảo (Virtual Sector) đầy 100%, `Fee` mới chép những bản **mới nhất còn hợp lệ** sang Virtual Sector thứ hai rồi mới xóa trắng cả sector cũ một lần duy nhất — giúp dàn đều số lần xóa khắp vùng Flash (**Wear Leveling**).

**Q4 (Lưu lúc tắt máy & chống mất dữ liệu khi cúp điện):** *"Đang chạy thì dữ liệu lưu tạm trên RAM cho nhanh, vậy lúc tài xế tắt chìa khóa thì ECU lưu xuống Flash bằng cách nào? Nếu người ta rút cọc bình ắc quy đúng lúc đang ghi dở thì dữ liệu cũ có bị hỏng theo không?"*
> *Gợi ý trả lời ghi điểm:* Khi tắt chìa khóa (Key-Off), mạch phần cứng giữ nguồn (**Power Hold**) vẫn nuôi MCU thêm vài trăm mili-giây để quản lý nguồn (`EcuM`) gọi `NvM_WriteAll` ghi đồng loạt các block có đánh dấu thay đổi xuống Flash rồi mới ngắt điện. Để chống hỏng dữ liệu nếu cúp điện giữa chừng khi đang ghi dở: `Fee` **không ghi đè lên bản cũ** mà ghi sang chỗ trống mới theo 3 bước, chỉ khi ghi xong dữ liệu mới đóng dấu xác nhận ở bước cuối cùng; nếu mất điện giữa chừng thì bản mới thiếu dấu xác nhận sẽ bị bỏ qua khi bật máy lại, ECU tự khôi phục về bản cũ hợp lệ (hoặc dùng **Redundant Block** lưu 2 bản + kiểm tra **CRC16** / fallback về **ROM mặc định**).

**Q5 (Lọc nhiễu & đọc lỗi thực tế — `DEM`):** *"Xe đi qua ổ gà làm giắc cảm biến chập chờn vài mili-giây, chẳng lẽ cứ chớm lỗi là lưu ngay xuống Flash? Và khi thợ cắm máy chẩn đoán vào đọc lỗi, ECU đọc thẳng từ Flash hay đọc từ RAM — tại sao?"*
> *Gợi ý trả lời ghi điểm:* Không lưu ngay vì vừa báo lỗi giả vừa mòn Flash. Tầng quản lý lỗi (`DEM`) chạy bộ lọc rung (**Debouncing**, thường là đếm tăng/giảm bước): lỗi phải xuất hiện đủ ngưỡng mới bật cờ lỗi hiện hành và chụp dữ liệu cảm biến lúc đó (**Freeze Frame**), thậm chí phải lặp lại qua nhiều chu kỳ bật chìa khóa mới chốt thành lỗi chính thức (`ConfirmedDTC`). Khi máy chẩn đoán hỏi đọc lỗi (`UDS 0x19`), ECU **đọc trực tiếp từ bảng RAM** (tốc độ micro-giây) chứ không chọc xuống Flash — vì toàn bộ lỗi lịch sử dưới Flash đã được kéo sẵn lên RAM lúc vừa bật máy (`NvM_ReadAll()` $\rightarrow$ `Dem_Init()`), nên RAM luôn là bản đầy đủ nhất gồm cả lỗi cũ lẫn lỗi mới vừa phát sinh chưa kịp ghi xong xuống Flash.

**Q6 (Giao tiếp chẩn đoán khi Flash ghi chậm — `DCM`):** *"Máy chẩn đoán gửi lệnh qua CAN yêu cầu ECU ghi dữ liệu xuống Flash mất 200ms mới xong, trong khi chuẩn giao tiếp quy định ECU phải trả lời trong 50ms. Em xử lý sao để bên kia không báo timeout mà cũng không bị treo chờ vô tận?"*
> *Gợi ý trả lời ghi điểm:* Khi tầng xử lý nhận thấy thao tác mất nhiều thời gian hơn khung P2 (50ms), `DCM` chủ động phát mã phản hồi chờ **`NRC 0x78` (*ResponsePending*)** ra CAN để báo máy chẩn đoán *"đã nhận lệnh, đang xử lý, hãy mở rộng thời gian chờ sang P2*"*. Để tránh kẹt vòng lặp `0x78` vô tận nếu phần cứng Flash bị treo, hệ thống cấu hình giới hạn số lần phát `0x78` tối đa; quá ngưỡng này thì tự hủy lệnh và trả mã lỗi từ chối để giải phóng đường truyền chẩn đoán.

**Q7 (Bootloader trên xe — tại sao viết đơn giản & cấm tự ghi đè):** *"Tại sao phần Flash Bootloader (FBL) nạp firmware qua CAN lại thường chạy vòng lặp polling đơn luồng chứ không nhét OS vào? Và tại sao Bootloader lại cấm không cho nạp đè lên chính vùng nhớ của nó?"*
> *Gợi ý trả lời ghi điểm:* Bootloader là lớp cứu hộ an toàn cuối cùng khi phần mềm chính bị lỗi: chạy polling đơn luồng giúp kích thước nhỏ gọn (vừa 32–64KB đầu Flash), khởi động cực nhanh để kịp phản hồi CAN ngay trong 20–50ms sau khi cấp nguồn, và loại bỏ rủi ro deadlock/tràn stack của OS. Bootloader khóa vùng nhớ của chính nó không cho UDS xóa/ghi vì nếu mất điện giữa lúc đang tự xóa chính mình, MCU sẽ mất luôn chương trình khởi động tối thiểu và **biến thành cục gạch** (chỉ cứu được bằng cách tháo hộp cắm mạch nạp JTAG/SWD).

**Q8 (Cập nhật phần mềm FOTA chống "cục gạch"):** *"Nếu đang cập nhật firmware cho ECU mà xe sụt bình hoặc đứt kết nối giữa chừng, làm thế nào lần bật máy sau ECU vẫn chạy được bình thường?"*
> *Gợi ý trả lời ghi điểm:* Không xóa trắng bản đang chạy để ghi đè trực tiếp, mà dùng **vùng dự phòng (Dual-Bank A/B hoặc Staging Slot)**. Bản mới được tải và ghi âm thầm vào **Bank B** trong lúc xe vẫn chạy bằng **Bank A**; sau khi kiểm tra toàn vẹn (CRC / chữ ký số) ổn thỏa mới đổi cờ/thanh ghi tráo Bank khi đỗ xe tắt máy. Nếu firmware mới ở Bank B bị lỗi làm Watchdog reset liên tục vượt ngưỡng số lần thử khởi động, Bootloader tự động **rollback** quay về Bank A để xe vẫn vận hành an toàn.

**Q9 (Bảo mật chẩn đoán `UDS 0x27` Security Access):** *"Làm nhúng bình thường ai cắm cáp UART/CAN vào cũng đọc/ghi được. Trên xe thật, làm sao ngăn người lạ dùng máy chẩn đoán xóa lỗi hoặc nạp lại firmware trái phép?"*
> *Gợi ý trả lời ghi điểm:* UDS dùng cơ chế bắt tay **Seed & Key (`0x27`)**: máy chẩn đoán phải chuyển sang phiên mở rộng (`0x10 0x03`) hoặc phiên lập trình (`0x10 0x02`), rồi gửi yêu cầu xin *Seed* (chuỗi số ngẫu nhiên do ECU sinh ra). Máy chẩn đoán tính *Key* từ Seed bằng thuật toán mật mã bí mật rồi gửi trả lại ECU xác thực; nếu gửi sai key quá số lần cấu hình (ví dụ 3 lần), `DCM` khóa tính năng mở khóa trong một khoảng thời gian trễ (*Security Delay Timer*) để chống dò mật khẩu vét cạn.

**Q10 (Duy trì phiên chẩn đoán `UDS 0x3E` TesterPresent):** *"Khi kỹ sư mở phiên chẩn đoán mở rộng để test xe rồi bận tay nhìn màn hình 10 giây không bấm lệnh gì, sao ECU lại tự đá về phiên mặc định?"*
> *Gợi ý trả lời ghi điểm:* Để đảm bảo an toàn, các phiên đặc biệt (như phiên điều khiển I/O trực tiếp hoặc phiên lập trình) có bộ đếm hết giờ (**`S3_Server`**, thường là 5 giây). Nếu quá 5 giây không nhận được gói tin chẩn đoán nào, `DCM` tự động đưa ECU về `DefaultSession` và nhả lại quyền điều khiển bình thường cho xe. Muốn giữ phiên luôn mở, máy chẩn đoán phải định kỳ gửi lệnh nhẹ **`0x3E` (*TesterPresent*)** (thường kèm bit *SuppressPosMsg* để đỡ tốn băng thông phản hồi).

**Q11 (Truyền gói tin dài qua CAN — `CanTp`):** *"Khung CAN thường chỉ chứa tối đa 8 byte, vậy khi đọc mã lỗi hoặc nạp firmware hàng chục KB qua UDS thì tầng `CanTp` chia gói và kiểm soát tốc độ nhận kiểu gì?"*
> *Gợi ý trả lời ghi điểm:* Nếu gói UDS vừa khít 7 byte dữ liệu trở xuống thì đi bằng **Single Frame (SF)**. Nếu dài hơn, `CanTp` cắt ra: gửi **First Frame (FF)** báo tổng độ dài, rồi dừng lại chờ bên nhận gửi khung điều khiển **Flow Control (FC)**. Khung FC quy định 2 thông số rất quan trọng là **Block Size (`BS`)** (được bắn liên tiếp bao nhiêu khung **Consecutive Frame (CF)** rồi phải chờ FC tiếp) và **`STmin`** (khoảng nghỉ tối thiểu giữa 2 khung CF) để bên nhận chậm không bị tràn bộ đệm.

**Q12 (Tự xóa mã lỗi cũ — Aging & Healing trong `DEM`):** *"Nếu một lỗi nhỏ từng xảy ra do giắc hơi lỏng rồi người dùng cắm chặt lại và chạy xe bình thường suốt nhiều tuần, mã lỗi đó có nằm mãi trong bộ nhớ không?"*
> *Gợi ý trả lời ghi điểm:* Không nằm vĩnh viễn. Trong `DEM` có cơ chế **Healing** (tắt đèn báo lỗi MIL sau số chu kỳ lái xe liên tiếp kiểm tra đạt chuẩn mà không tái lỗi) và **Aging** (xóa hẳn mã lỗi khỏi bộ nhớ lịch sử sau một số chu kỳ bật/tắt khóa xe — ví dụ 40 chu kỳ lái xe sạch hoàn toàn không phát sinh lại lỗi đó). Nhờ vậy bộ nhớ DTC không bị đầy rác bởi các lỗi thoáng qua từ nhiều năm trước.

**Q13 (Khởi động `NvM_ReadAll` & Khôi phục khi Flash lỗi CRC):** *"Lúc vừa bật chìa khóa, ECU kéo toàn bộ dữ liệu từ Flash lên RAM bằng `NvM_ReadAll`. Nếu đúng lúc đó một block bị sai CRC (do lỗi bit hoặc chưa từng ghi lần nào trên xe mới xuất xưởng), ECU có bị treo hoặc dùng dữ liệu rác không?"*
> *Gợi ý trả lời ghi điểm:* Không dùng dữ liệu rác. Nếu cấu hình có tính năng kiểm tra CRC và thất bại ở bản chính: (1) nếu là **Redundant Block**, `NvM` tự động thử đọc sang bản dự phòng thứ hai; (2) nếu cả hai đều hỏng hoặc là chip trắng lần đầu xuất xưởng, `NvM` tự động nạp giá trị mặc định an toàn từ vùng **ROM Default Block** (hoặc gọi callback khởi tạo mặc định của ứng dụng) lên RAM Mirror rồi báo trạng thái cho tầng trên xử lý an toàn.

**Q14 (Chi phí ẩn của `Fee` — Garbage Collection):** *"Dùng `Fee` ghi xoay vòng giúp tăng tuổi thọ Flash, nhưng lúc thực hiện gom rác (Sector Switch / Garbage Collection) phải xóa cả sector vật lý mất hàng chục mili-giây. Điều gì xảy ra nếu đúng lúc xe đang chạy mà `Fee` bận gom rác thì `NvM` có một yêu cầu ghi mới?"*
> *Gợi ý trả lời ghi điểm:* Nếu thuật toán gom rác thiết kế chạy ngầm chia nhỏ từng bước, yêu cầu ghi mới từ `NvM` vẫn phải xếp hàng đợi trong `nvmQueue` với trạng thái `MEMIF_BUSY` cho tới khi `Fee` chép xong các block hợp lệ sang sector mới và xóa xong sector cũ. Do đó khi thiết kế thực tế, kỹ sư tích hợp phải tính dư kích thước Virtual Sector để hạn chế tối đa việc kích hoạt Sector Switch lúc xe đang vận hành cao tải, hoặc ưu tiên đẩy thao tác dọn rác về pha tắt máy (`Shutdown`).

