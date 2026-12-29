# CHUYÊN ĐỀ 11: LIN Protocol & AUTOSAR LIN Communication Stack
## Masterclass Kỹ Nghệ: Giao Thức LIN (Local Interconnect Network), LDF Database & Ngăn Xếp BSW LinStack (Lin, LinIf, LinSM, LinTp)

> 📚 **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> 🎯 **Định vị:** Dành cho BSW Integration Engineer & Body/Chassis ECU Developer  
> 🔧 **Source Code đối chiếu:** Kho mã nguồn [`as/com/as.infrastructure/communication/Lin/`](../../as/com/as.infrastructure/communication/Lin/)  
> 📑 **Tài liệu tham chiếu:** AUTOSAR SWS LIN Driver, LIN Interface, LIN State Manager, LIN Transport Protocol (ISO 17987)  
> 📍 **Vị trí tài liệu:** [`docs/theory/11_LIN_Protocol_And_LinStack_Deep_Dive.md`](../../docs/theory/11_LIN_Protocol_And_LinStack_Deep_Dive.md)  

---

## Mục Lục
1. [Tổng Quan Về Giao Thức LIN (Local Interconnect Network)](#1-tổng-quan-về-giao-thức-lin-local-interconnect-network)
   - [1.1 So Sánh Bản Chất Kỹ Thuật: CAN vs LIN vs Ethernet](#11-so-sánh-bản-chất-kỹ-thuật-can-vs-lin-vs-ethernet)
   - [1.2 Cấu Trúc Khung Truyền LIN (LIN Frame Structure)](#12-cấu-trúc-khung-truyền-lin-lin-frame-structure)
   - [1.3 Cơ Chế Bảng Lập Lịch & Chuyển Đổi Schedule Table](#13-cơ-chế-bảng-lập-lịch-lin-schedule-table)
2. [Ngăn Xếp AUTOSAR LIN Communication Stack (LinStack)](#2-ngăn-xếp-autosar-lin-communication-stack-linstack)
   - [2.1 Sơ Đồ Phân Tầng Chi Tiết (Layered Architecture)](#21-sơ-đồ-phân-tầng-chi-tiết-layered-architecture)
   - [2.2 Chi Tiết Các Module BSW LIN Trong Dự Án as (Lin, LinIf, LinSM, LinTp)](#22-chi-tiết-các-module-bsw-lin-trong-dự-án-as)
   - [2.3 Cơ Chế Chẩn Đoán LIN Diagnostic (LinTp & ISO 17987-2)](#23-cơ-chế-chẩn-đoán-lin-diagnostic-lintp--iso-17987-2)
3. [Ví Dụ C Code Thực Tế: Điều Khiển Gạt Mưa Qua LIN Bus](#3-ví-dụ-c-code-thực-tế-điều-khiển-gạt-mưa-qua-lin-bus)
4. [File LDF (LIN Description File) Là Gì?](#4-file-ldf-lin-description-file-là-gì)
5. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về Giao Thức LIN (Góc Nhìn Senior VN Hỏi Dân Nhúng / UART Chuyển Sang)](#5-bộ-câu-hỏi-phỏng-vấn-thực-chiến-về-giao-thức-lin-góc-nhìn-senior-vn-hỏi-dân-nhúng--uart-chuyển-sang)

---

## 1. Tổng Quan Về Giao Thức LIN (Local Interconnect Network)

### 1.1 So Sánh Bản Chất Kỹ Thuật: CAN vs LIN vs Ethernet

| Tiêu Chí So Sánh | CAN 2.0 / CAN FD | LIN (Local Interconnect Network) | Automotive Ethernet (100BASE-T1) |
| :--- | :--- | :--- | :--- |
| **Số dây vật lý** | 2 dây xoắn vi sai ($CAN_H / CAN_L$) | **1 dây đơn (Single Wire 12V)** + Mass chung | 1 cặp dây xoắn vi sai (Unshielded Twisted Pair) |
| **Tốc độ tối đa** | 1 Mbps (CAN) / 5-8 Mbps (CAN FD) | **19.2 kbps - 20 kbps** | **100 Mbps - 1 Gbps** |
| **Kiến trúc mạng** | Multi-Master (Tranh chấp Bus Arbit.) | **Single Master / Multiple Slaves (Tối đa 16 nodes)** | Điểm - Điểm (Point-to-Point qua Switch) |
| **Chi phí phần cứng** | Trung bình (cần CAN Transceiver + Controller) | **Rất rẻ** (dùng UART chuẩn + Transceiver đơn giản) | Cao (Cần PHY BroadR-Reach + Switch) |
| **Xung nhịp Clock** | Bắt buộc thạch anh (Crystal) sai số thấp | Slave không cần thạch anh (dùng RC Osc + Synch Field) | Bắt buộc Clock tần số rất cao |
| **Ứng dụng tiêu biểu** | Động cơ (VCU), Phanh (ABS/ESP), Pin (BMS) | **Gạt nước, Khóa cửa, Đèn trần, Gương chiếu hậu** | Camera ADAS, Radar, Infotainment, Gateway |

---

### 1.2 Cấu Trúc Khung Truyền LIN (LIN Frame Structure)

Một khung truyền LIN bao gồm 2 phần riêng biệt: **Header (Do Master phát)** và **Response (Do Master hoặc Slave phát)**:

```
┌──────────────────────── LIN FRAME (Tối đa 8 bytes Data) ────────────────────────┐
│                                                                                │
│  ┌──────────────────────── HEADER (Master phát) ────────────────────────┐      │
│  │ Break Field (≥13 bits Dominant) │ Sync Field (0x55) │ Protected ID (PID) │      │
│  └─────────────────────────────────┴───────────────────┴────────────────────┘      │
│                                                                                │
│  ┌────────────────── RESPONSE (Master hoặc 1 Slave phát) ────────────────┐      │
│  │ Data Byte 0 │ Data Byte 1 │ ... │ Data Byte N (1-8 bytes) │ Checksum Byte │      │
│  └─────────────┴─────────────┴─────┴─────────────────────────┴───────────────┘      │
└────────────────────────────────────────────────────────────────────────────────┘
```

1. **Break Field (Sync Break):** Tối thiểu 13 bit 0 (Dominant) liên tiếp + 1 bit 1 (Delimiter). Dùng để đánh thức toàn bộ các Slave trên đường truyền.
2. **Sync Field:** Luôn luôn là byte cố định **`0x55`** (`01010101b`). Các Slave dùng các cạnh xung lên/xuống của byte này để tự động đo và đồng bộ lại tốc độ Baudrate (Auto-baudrate detection) mà không cần thạch anh đắt tiền.
3. **Protected Identifier (PID):** 8 bits gồm:
   * **Frame ID (6 bits):** Giá trị từ `0x00` đến `0x3F` (64 IDs).
     * `0x00 - 0x3B`: Dùng cho Unconditional / Event-triggered frames.
     * `0x3C - 0x3D`: Master Request / Slave Response (Dùng cho Chẩn đoán LIN Diagnostic).
     * `0x3E - 0x3F`: Reserved.
   * **Parity Bits ($P_0, P_1$):** 2 bits kiểm tra chẵn lẻ bảo vệ ID.
     * $P_0 = ID_0 \oplus ID_1 \oplus ID_2 \oplus ID_4$
     * $P_1 = \neg (ID_1 \oplus ID_3 \oplus ID_4 \oplus ID_5)$
4. **Data Field:** Từ 1 đến 8 bytes dữ liệu.
5. **Checksum Byte:**
   * **Classic Checksum (LIN 1.3):** Chỉ tính trên mảng Data Bytes (dùng cho Diag frames `0x3C/0x3D`).
   * **Enhanced Checksum (LIN 2.x):** Tính tổng bù 1 trên cả **PID + Data Bytes**.

---

### 1.3 Cơ Chế Bảng Lập Lịch & Chuyển Đổi Schedule Table (Schedule Table Switching)

Trong mạng LIN, **Slave hoàn toàn thụ động**, không bao giờ được tự ý phát dữ liệu nếu Master chưa gửi Header gọi tên.  
Master duy trì một bảng lịch trình thời gian cố định (**Schedule Table**):

```
Time ──► | 0ms                 | 20ms                | 40ms                | 60ms (Lặp lại)
         ├─────────────────────┼─────────────────────┼─────────────────────┤
Master   | Header (PID 0x20)   | Header (PID 0x21)   | Header (PID 0x30)   | ...
         ├─────────────────────┼─────────────────────┼─────────────────────┤
Bus Tx   | Door_ECU trả lời    | Window_ECU trả lời  | Master gửi Lệnh Gạt | ...
         | Data: [Lock/Unlock] | Data: [Window_Pos]  | Data: [Wiper_Speed] |
```

#### Quy Tắc Chuyển Bảng Lập Lịch (Schedule Table Switch Flow)
Trong thực tế xe hơi, Master cần chuyển đổi linh hoạt giữa các bảng:
- **`INIT_SCHEDULE_TABLE`**: Chạy 1 lần khi khởi động để cấu hình NAD hoặc đọc Serial Number của Slave.
- **`NORMAL_RUN_SCHEDULE_TABLE`**: Vòng lặp truyền thông tín hiệu điều khiển thường trực (Body/Door/Wiper).
- **`DIAG_REQUEST_SCHEDULE_TABLE`**: Kích hoạt khi có Tester cắm vào yêu cầu chẩn đoán UDS (dành riêng các khe truyền cho frame chẩn đoán `0x3C / 0x3D`).

**Trình tự chuyển đổi trong LinStack:**
1. SWC hoặc BswM gọi `LinSM_ScheduleRequest(Network, NewScheduleId)`.
2. LinSM kiểm tra kênh ở trạng thái `LINSM_RUN_SCHEDULE` và forward xuống `LinIf_ScheduleRequest(Network, NewScheduleId)`.
3. Trong [`as/com/as.infrastructure/communication/Lin/LinIf.c` (Dòng 139-140)](../../as/com/as.infrastructure/communication/Lin/LinIf.c#L139-L140): LinIf không cắt ngang slot hiện tại mà đánh dấu `newScheduleRequest[Channel] = TRUE;` và `newSchedule[Channel] = Schedule;`.
4. Khi khe thời gian hiện tại hết hạn (`slot_timer >= slot_delay`), `LinIf_MainFunction()` thực thi chuyển sang bảng mới tại vị trí entry 0 và gọi callback `LinSM_ScheduleRequest_Confirmation()` để báo cho state manager biết bảng mới đã chính thức hoạt động.

---

## 2. Ngăn Xếp AUTOSAR LIN Communication Stack (LinStack)

### 2.1 Sơ Đồ Phân Tầng Chi Tiết (Layered Architecture)

```mermaid
graph TD
    subgraph "Application & RTE Layer"
        SWC["Door / Wiper / Body SWC"]
        RTE["Runtime Environment (RTE)"]
    end

    subgraph "BSW Service Layer"
        COM["Module COM<br>(Signal Packing & Deadline)"]
        LinSM["Module LinSM<br>(Schedule Table & Mode Manager)"]
        LinTp["Module LinTp<br>(LIN Transport Protocol ISO 17987-2)"]
    end

    subgraph "ECU Abstraction Layer"
        PduR["Module PduR<br>(PDU Router)"]
        LinIf["Module LinIf<br>(LIN Interface & Master Scheduling Engine)"]
    end

    subgraph "MCAL Driver Layer"
        Lin["Module Lin (MCAL LIN Driver)<br>UART/USART Hardware Register Access"]
    end

    SWC <--> RTE
    RTE <--> COM
    RTE <--> LinSM
    COM <--> PduR
    LinSM <--> LinIf
    LinTp <--> PduR
    PduR <--> LinIf
    LinIf <--> LinTp
    LinIf <--> Lin
```

---

### 2.2 Chi Tiết Các Module BSW LIN Trong Dự Án `as` (`[CODEBASE REALITY]`)

#### 1. MCAL Driver: [`arch/posix/mcal/Lin.c`](../../as/com/as.infrastructure/arch/posix/mcal/Lin.c) *(Lưu ý: đường dẫn không nằm trong `communication/Lin/`)*
* **Thực tế trong `as`:** Repo hiện mới hiện thực MCAL `Lin.c` (Master) và [`LinS.c`](../../as/com/as.infrastructure/arch/posix/mcal/LinS.c) (Slave) cho target mô phỏng **POSIX** thông qua virtual device `asdev_open("/dev/lin/0")` / `asdev_write()` / `asdev_read()`. Target phần cứng thật `stm32f107vc` chưa có driver `arch/stm32f1/mcal/Lin.c`.
* **API Cốt Lõi ([`posix/mcal/Lin.c: L46-L73, L202-L297`](../../as/com/as.infrastructure/arch/posix/mcal/Lin.c#L202-L297)):**
  * `Lin_GetPid()` & `Lin_GetData()`: Tính 2 bit Parity $P_0/P_1$ của PID và tính Checksum Classic hoặc Enhanced (tổng bù 1: `~checksum`).
  * `Lin_SendFrame(Channel, PduInfoPtr)`: Đóng gói bản tin `LIN_TYPE_HEADER_AND_DATA` (`LIN_MASTER_RESPONSE`) hoặc `LIN_TYPE_HEADER` (`LIN_SLAVE_RESPONSE`) gửi qua `asdev_write()`.
  * `Lin_GetStatus(Channel, &Lin_SduPtr)`: Trả về trạng thái máy trạng thái nội bộ (`LIN_TX_OK`, `LIN_RX_OK`, `LIN_TX_BUSY`, `LIN_RX_NO_RESPONSE`, `LIN_CH_OPERATIONAL`).

#### 2. Interface Layer: [`LinIf.c`](../../as/com/as.infrastructure/communication/Lin/LinIf.c) & [`PduR_LinIf.c`](../../as/com/as.infrastructure/communication/PduR/PduR_LinIf.c)
* **Nhiệm vụ:** Điều phối luồng khung truyền theo bảng Schedule Table (`LinIfScheduleTableCfg[]`) dựa trên tick thời gian.
* **`[CODEBASE REALITY]` — Cơ chế TriggerTransmit thay cho `LinIf_Transmit()`:** Trong [`LinIf.c: L122-L129`](../../as/com/as.infrastructure/communication/Lin/LinIf.c#L122-L129), hàm `LinIf_Transmit()` chỉ là stub trả về `E_OK` (`// Sporadic frames not supported in this release`). Toàn bộ truyền/nhận thực tế diễn ra trong `LinIf_MainFunction()` ([`LinIf.c: L178-L340`](../../as/com/as.infrastructure/communication/Lin/LinIf.c#L178-L340)):
  1. Kiểm tra kết quả khung trước bằng `Lin_GetStatus()`: gọi `PduR_LinIfRxIndication()` (nếu `LIN_RX_OK`) hoặc `PduR_LinIfTxConfirmation()` (nếu `LIN_TX_OK`).
  2. Chuyển bảng lịch nếu có cờ `newScheduleRequest[chIndex] == TRUE` và gọi callback `LinSM_ScheduleRequest_Confirmation()`.
  3. Đối với khung TX (`LinIfTxPdu`), gọi `PduR_LinIfTriggerTransmit(ptrFrame->LinIfTxTargetPduId, &outgoingPdu)` để kéo payload từ COM/PduR, sau đó gọi `Lin_SendFrame()`.

#### 3. State Manager: [`LinSM.c`](../../as/com/as.infrastructure/communication/Lin/LinSM.c)
* **Nhiệm vụ:** Quản lý trạng thái nguồn (`LINSM_NO_COM` / `LINSM_RUN_SCHEDULE`) và chuyển đổi Schedule Table.
* **API Cốt Lõi:**
  * `LinSM_ScheduleRequest(channel, schedule)` ([`LinSM.c: L96`](../../as/com/as.infrastructure/communication/Lin/LinSM.c#L96)): Kiểm tra trạng thái `LINSM_RUN_SCHEDULE` trước khi gọi xuống `LinIf_ScheduleRequest()`.
  * `LinSM_RequestComMode(...)`: Yêu cầu đánh thức hoặc Go-to-Sleep thông qua `LinIf_WakeUp()` / `LinIf_GotoSleep()`.

#### 4. Transport Protocol: [`LinTp.c`](../../as/com/as.infrastructure/communication/Lin/LinTp.c)
* **Nhiệm vụ:** Phân mảnh/ghép khung (SF/FF/CF theo ISO 15765-2 / ISO 17987-2) phục vụ chẩn đoán UDS qua LIN (`LinTp_StartReception()`, `LinTp_RxIndication()`).
* **`[CODEBASE REALITY]` vs `[AUTOSAR STANDARD]`:** Trong `as`, `LinTp_RxIndication()` kiểm tra byte địa chỉ node `NA` tại `SduDataPtr[0]` và `N_PCI` tại `SduDataPtr[1]` ([`LinTp.c: L228-L266`](../../as/com/as.infrastructure/communication/Lin/LinTp.c#L228-L266)). Tuy nhiên kết nối `PduR_LinTpRxIndication()` lên `PduR` chuẩn AUTOSAR chưa được triển khai trong `PduR/` — hiện `LinTp_MainFunction()` mới nối với module gateway `LinTpGw_RxIndication()` khi bật `USE_LINTPGW` ([`LinTp.c: L277-L281`](../../as/com/as.infrastructure/communication/Lin/LinTp.c#L277-L281)).

---

### 2.3 Cơ Chế Chẩn Đoán LIN Diagnostic (LinTp & ISO 17987-2)

Trong mạng LIN, dịch vụ chẩn đoán (Diagnostic Services) và cấu hình node (Node Configuration) được chuẩn hóa theo **ISO 17987-2** và **LIN 2.1/2.2**:

#### 1. Cặp Frame Chẩn Đoán Chuyên Dụng
Mọi giao tiếp chẩn đoán đều sử dụng 2 Frame ID cố định (luôn dùng **Classic Checksum**):
* **Master Request Frame (`PID = 0x3C`):** Master gửi yêu cầu chẩn đoán hoặc lệnh phân bổ cấu hình đến Slave.
* **Slave Response Frame (`PID = 0x3D`):** Master phát Header `0x3D` để cấp quyền cho Slave truyền dữ liệu phản hồi chẩn đoán lên Bus.

#### 2. Cấu Trúc Địa Chỉ Node (NAD - Node Address for Diagnostic)
* Trường **NAD (1 byte)** định danh duy nhất Slave node trên cùng một đường dây LIN:
  * `0x00`: Go-to-sleep command.
  * `0x01 - 0x7D`: Địa chỉ Slave cụ thể (ví dụ: `0x01` = Cụm gạt mưa, `0x02` = Cụm gương chiếu hậu).
  * `0x7E`: Functional Request (Broadcast gửi toàn bộ Slaves).
  * `0x7F`: Broadcast ID.

#### 3. Phân Mảnh Gói Tin LinTp (Protocol Control Information - N_PCI)
Trong file nguồn [`as/com/as.infrastructure/communication/Lin/LinTp.c` (Dòng 26-32)](../../as/com/as.infrastructure/communication/Lin/LinTp.c#L26-L32), cơ chế N_PCI được triển khai:
* **Single Frame (SF):** PCI có tiền tố `0x00` (nibble cao của `Data[0]` khi che mặt nạ `& 0x30` bằng `0x00`), mang chiều dài gói tin từ 1 đến 6 bytes payload.
* **First Frame (FF):** PCI có tiền tố `0x10` (nibble cao của `Data[0]` khi che mặt nạ `& 0x30` bằng `0x10`), byte kế tiếp mang chiều dài tổng `((Data[0] & 0x0F) << 8) + Data[1]`, bắt đầu phiên nhận đa khung.
* **Consecutive Frame (CF):** PCI có tiền tố `0x20` (nibble cao của `Data[0]` khi che mặt nạ `& 0x30` bằng `0x20`), mang chỉ số tuần tự `SN` trích từ `(Data[0] & 0x0F)` (tăng từ 1 đến 15 rồi quay vòng về 0) để kiểm tra mất gói.

```mermaid
sequenceDiagram
    autonumber
    participant Tester as Diagnostic Tester
    participant Dcm as BSW Dcm
    participant PduR as BSW PduR
    participant LinTp as BSW LinTp
    participant LinIf as BSW LinIf
    participant Bus as LIN Physical Bus (Slave)

    Tester->>Dcm: UDS ReadDTC (0x19 0x02 0xFF)
    Dcm->>PduR: PduR_DcmTransmit()
    PduR->>LinTp: LinTp_Transmit()
    LinTp->>LinIf: LinIf_ScheduleRequest(DIAG_SCHEDULE_TABLE)
    Note over LinIf,Bus: LinIf chuyển sang khe phát Master Request (0x3C)
    LinIf->>Bus: Master Request PID 0x3C [NAD | SF(3) | 0x19 0x02 0xFF]
    Note over Bus: Slave xử lý và chuẩn bị gói Response
    LinIf->>Bus: Master phát Header Slave Response (PID 0x3D)
    Bus-->>LinIf: Slave phát Response Data [NAD | SF | 0x59 0x02 ...]
    LinIf->>LinTp: LinIf_RxIndication()
    LinTp->>PduR: PduR_LinTpRxIndication()
    PduR->>Dcm: Dcm_TpRxIndication()
    Dcm-->>Tester: Phản hồi UDS Positive Response (0x59)
```

---

## 3. Phân Tích Mã Nguồn & Luồng Thực Thi LinStack Thực Tế Trong Dự Án `as`

### 3.1 Cấu Hình Trong `autosar.arxml` Gốc & Mã C Tương Ứng (`LinIf_Cfg.c`, `Lin_Cfg.c`)

Trong [`as/com/as.application/common/autosar.arxml: L406-L417`](../../as/com/as.application/common/autosar.arxml#L406-L417) (định nghĩa tín hiệu LIN nằm trong khối `#ifdef USE_LINIF` — lưu ý đây chỉ là template tín hiệu thô `64-bit` của `as`, không phải signal `Wiper_Speed_Cmd`):

```xml
#ifdef USE_LINIF
<IPdu Callout="NULL" Comment="*" DefaultValueForUnusedArea="0x5A" Direction="SEND" Name="LIN_TX_MSG1" NumberOfRepetions="0" PduGroupRef="PduGroup1" PduRef="LIN_TX_MSG1" PduSize="8" RepetionsPeriodFactor="10" RxSignalProcessing="DEFERRED" TimeOffsetFactor="0" TimePeriodFactor="100" TxMinimumDelayFactor="1" TxMode="PERIODIC">
<SignalList Max="TBD">
<Signal Comment="*" Endianess="BIG_ENDIAN" FirstTimeoutFactor="500" InitialValue="0" Name="LIN_TX_MSG1_DATA" ReceivedNotification="NULL" Size="64" StartBit="7" TimeoutAction="REPLACE" TimeoutFactor="200" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint8_n" UpdateBitPosition="TBD" UpdateBitUsed="False" />
</SignalList>
</IPdu>
<IPdu Callout="NULL" Comment="*" DefaultValueForUnusedArea="0x5A" Direction="RECEIVE" Name="LIN_RX_MSG1" NumberOfRepetions="0" PduGroupRef="PduGroup1" PduRef="LIN_RX_MSG1" PduSize="8" RepetionsPeriodFactor="100" RxSignalProcessing="DEFERRED" TimeOffsetFactor="0" TimePeriodFactor="100" TxMinimumDelayFactor="1" TxMode="PERIODIC">
<SignalList Max="TBD">
<Signal Comment="*" Endianess="BIG_ENDIAN" FirstTimeoutFactor="500" InitialValue="0" Name="LIN_RX_MSG1_DATA" ReceivedNotification="NULL" Size="64" StartBit="7" TimeoutAction="NONE" TimeoutFactor="200" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint8_n" UpdateBitPosition="TBD" UpdateBitUsed="False" />
</SignalList>
</IPdu>
#endif
```

Cấu hình Frame LIN và Schedule Table tương ứng trong [`LinIf_Cfg.c: L28-L52`](../../as/com/as.application/common/config/LinIf_Cfg.c#L28-L52) và [`Lin_Cfg.c: L21-L23`](../../as/com/as.application/common/config/Lin_Cfg.c#L21-L23):

```c
const LinIf_FrameType LinIfFrameCfg[] = {
	{ UNCONDITIONAL, ENHANCED, LinIfTxPdu, 0x10, 8, PDUR_ID2_LIN_TX_MSG1 },
	{ UNCONDITIONAL, ENHANCED, LinIfRxPdu, 0x20, 8, PDUR_ID_LIN_RX_MSG1 },
	{ UNCONDITIONAL, ENHANCED, LinIfTxPdu, 0x3C, 8, PDUR_ID2_TxLinDiag },
	{ UNCONDITIONAL, ENHANCED, LinIfRxPdu, 0x3D, 8, PDUR_ID_RxLinDiag },
};

static const LinIf_EntryType LinIfEntryTableApp[] = {
	{ LINIF_ID_LIN_TX_MSG1, LINIF_CONVERT_MS_TO_MAIN_CYCLES(1000) },
	{ LINIF_ID_LIN_RX_MSG1, LINIF_CONVERT_MS_TO_MAIN_CYCLES(1000) },
};

static const LinIf_EntryType LinIfEntryTableDiagRequest[] = {
	{ LINIF_ID_TxLinDiag, LINIF_CONVERT_MS_TO_MAIN_CYCLES(20) },
};

static const LinIf_EntryType LinIfEntryTableDiagResponse[] = {
	{ LINIF_ID_RxLinDiag, LINIF_CONVERT_MS_TO_MAIN_CYCLES(20) },
};

const LinIf_ScheduleTableType LinIfScheduleTableCfg[] = {
	{ LinIfEntryTableApp, ARRAY_SIZE(LinIfEntryTableApp) },
	{ LinIfEntryTableDiagRequest, ARRAY_SIZE(LinIfEntryTableDiagRequest) },
	{ LinIfEntryTableDiagResponse, ARRAY_SIZE(LinIfEntryTableDiagResponse) },
};
```

> [!WARNING]
> **`[CODEBASE REALITY vs LIN 2.x STANDARD]`:** Trong [`LinIf_Cfg.c: L31-L32`](../../as/com/as.application/common/config/LinIf_Cfg.c#L31-L32), repo `as` đang cấu hình cả hai khung chẩn đoán `0x3C` / `0x3D` với checksum **`ENHANCED`** và baudrate demo **`115200`** trong [`Lin_Cfg.c: L22`](../../as/com/as.application/common/config/Lin_Cfg.c#L22). Theo tiêu chuẩn công nghiệp LIN 2.1/2.2 & ISO 17987-2, hai khung `0x3C / 0x3D` bắt buộc dùng **`CLASSIC`** Checksum và tốc độ bus tối đa $\le 20\text{ kbps}$ (thường là `19200` bps).

---

### 3.2 Trích Dẫn C Code & Chuỗi Gọi Hàm Function-Call-Function Toàn Trình Của `LinStack`

1. **Khởi động SWC LIN ([`LinApp.c: L29-L36`](../../as/com/as.application/swc/linapp/LinApp.c#L29-L36)):**

```c
void LinApp_Init(void)
{
#ifdef USE_LINSM
	LinSM_RequestComMode(0, COMM_FULL_COMMUNICATION);
	LinSM_WakeUp_Confirmation(0, TRUE);
#endif
	LinIf_ScheduleRequest(0, 0);
}
```

2. **Đóng gói & phát khung TX trong `LinIf_MainFunction()` ([`LinIf.c: L283-L326`](../../as/com/as.infrastructure/communication/Lin/LinIf.c#L283-L326)):**

```c
				Lin_PduType PduInfo;
				LinIf_EntryType *ptrEntry = (LinIf_EntryType *)&currentSchedule[chIndex]->LinIfEntry[currentIndex[chIndex]];
			    LinIf_FrameType *ptrFrame = (LinIf_FrameType *)&LinIfFrameCfg[ptrEntry->LinIfFrameRef];

				// Only UNCONDITIONAL frames is supported in first version
				if (ptrFrame->LinIfFrameType == UNCONDITIONAL){
					// SendHeader
					if(ptrFrame->LinIfChecksumType==ENHANCED){
						PduInfo.Cs = LIN_ENHANCED_CS;
					}else{
						PduInfo.Cs = LIN_CLASSIC_CS;
					}
					PduInfo.Pid = ptrFrame->LinIfPid;
					PduInfo.SduPtr = buf; // Data will be added in PduR_LinIfTriggerTransmit
					PduInfo.DI = ptrFrame->LinIfLength;
					if(ptrFrame->LinIfPduDirection == LinIfTxPdu){
						PduInfo.Drc = LIN_MASTER_RESPONSE;
					}else{
						PduInfo.Drc = LIN_SLAVE_RESPONSE;
					}


					// Maybe send response also
					if(ptrFrame->LinIfPduDirection == LinIfTxPdu){
						PduInfoType outgoingPdu;
						outgoingPdu.SduDataPtr = PduInfo.SduPtr;
						outgoingPdu.SduLength = PduInfo.DI;
						//TX
						ercd = PduR_LinIfTriggerTransmit(ptrFrame->LinIfTxTargetPduId, &outgoingPdu);
						if(E_OK == ercd) {
							ercd = Lin_SendFrame(LinIfChannelCfg[chIndex].LinIfChannelId,  &PduInfo);
							if(E_OK != ercd) {
								ASLOG(LINIFE, ("failed to send frame\n"));
							}
						} else {
							ASLOG(LINIFE, ("failed to get PDU data\n"));
						}

					}
					else {
						//RX
						Lin_SendFrame(LinIfChannelCfg[chIndex].LinIfChannelId,  &PduInfo);
					}
				}
```

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│     TỔNG QUAN ZOOM-OUT: LẬP LỊCH LINSTACK MASTER (LinApp -> LinSM -> LinIf -> PduR -> Lin)       │
├──────────────────────────────────┬───────────────────────────────────────────────────────────────┤
│ TASK / CONTEXT (CALL #)          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI DỮ LIỆU                           │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ Init / App Task (Call #1)        │ LinApp_Init() (LinApp.c: L29-L36)                             │
│   [GĐ1: Mở Kênh & Gài Lịch]      │   ├─► LinSM_RequestComMode(0, COMM_FULL_COMMUNICATION)        │
│                                  │   ├─► LinSM_WakeUp_Confirmation(0, TRUE) -> LINSM_RUN_SCHEDULE│
│                                  │   └─► LinIf_ScheduleRequest(0, 0) -> newScheduleRequest[0]=1  │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ SchM_BswService (10ms, Call #2)  │ SCHM_MAINFUNCTION_LINIF() (SchM.c: L511)->LinIf_MainFunction()│
│   [GĐ2: Chốt Frame Cũ & Đổi Bảng]│   ├─► Lin_GetStatus() -> PduR_LinIfRxIndication/TxConfirmation│
│                                  │   └─► LinSM_ScheduleRequest_Confirmation(0) (nạp bảng mới)    │
│   [GĐ3: TriggerTransmit & Phát]  │   ├─► PduR_LinIfTriggerTransmit() (kéo 8B từ Com_IPduBuffer)  │
│                                  │   └─► Lin_SendFrame() (PID+CS) -> asdev_write("/dev/lin/0") ✔ │
└──────────────────────────────────┴───────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi gọi hàm Function-Call-Function hoàn chỉnh khi một chu kỳ lập lịch LIN (`LIN_TX_MSG1` PID `0x10` & `LIN_RX_MSG1` PID `0x20`) được thực thi từ tầng Ứng dụng xuống MCAL LIN Driver, được đối chiếu chi tiết theo từng Target Build:

```
====================================================================================================
AUTOSAR LINSTACK MASTER SCHEDULER TWO-WAY EXECUTION CHAIN
Phạm vi: LinApp_Init -> LinSM -> LinIf_MainFunction -> PduR_LinIf -> MCAL (posix/mcal/Lin.c) -> Bus
Target A: BOARD="posix" (Virtual UART /dev/lin/0 qua asdev_write) | Target B: BOARD="stm32f107vc" (N/A)
====================================================================================================
```

**Giai đoạn 1: SWC kích hoạt Schedule Table 0 (`LinIfEntryTableApp`)**

```
─── [CONTEXT: Init / App Task — Call #1: LinApp_Init() (LinApp.c: L29-L36)] ───

LinApp_Init() [LinApp.c: L29-L36]
  │
  ▼
──► Gọi: LinSM_RequestComMode(0, COMM_FULL_COMMUNICATION)
    - Nhiệm vụ: Yêu cầu mở truyền thông đầy đủ cho kênh LIN 0.
◄── Trả về (Return): Std_ReturnType (E_OK).
  │
  ▼
──► Gọi: LinSM_WakeUp_Confirmation(0, TRUE)
    - Nhiệm vụ: Đưa kênh LINSM về trạng thái LINSM_RUN_SCHEDULE.
◄── Trả về (Return): void.
  │
  ▼
──► Gọi: LinIf_ScheduleRequest(0, 0) [LinIf.c: L132-L142]
    - Nhiệm vụ: Ghi cờ newScheduleRequest[0] = TRUE; newSchedule[0] = 0 (không cắt ngang slot hiện tại).
◄── Trả về (Return): E_OK.
```

**Giai đoạn 2: Xử lý xác nhận/nhận frame cũ & Chuyển bảng lập lịch trong `LinIf_MainFunction()`**

```
─── [CONTEXT: TASK(SchM_BswService) — Chu kỳ 10ms (SchM.c: L511), Call #2: LinIf_MainFunction() (L178-L279)] ───

LinIf_MainFunction() [LinIf.c: L178-L340]
  │ ▼ (Nếu currentDelayInTicks[0] == 0: kiểm tra kết quả của entry vừa kết thúc)
──► Gọi: Lin_GetStatus(LinIfChannelCfg[0].LinIfChannelId, &Lin_SduPtr) [posix/mcal/Lin.c: L269-L297]
    - Nhiệm vụ: Đọc state machine linState[0] (đã được Lin_SimulatorRunning() cập nhật khi nhận dữ liệu từ dev).
◄── Trả về (Return): LIN_TX_OK (nếu entry trước là Tx) hoặc LIN_RX_OK kèm con trỏ *Lin_SduPtr = linFrame[0].data (nếu Rx).

    [Caller xử lý phân nhánh — LinIf.c: L234-L264]:
    - Nếu là LinIfRxPdu & LIN_RX_OK ──► Gọi: PduR_LinIfRxIndication(ptrFrame->LinIfTxTargetPduId,&outgoingPdu) [PduR_LinIf.c: L23] -> Đẩy lên COM.
    - Nếu là LinIfTxPdu & LIN_TX_OK ──► Gọi: PduR_LinIfTxConfirmation(ptrFrame->LinIfTxTargetPduId) [PduR_LinIf.c: L27] -> Báo COM giải phóng trạng thái Tx.
  │ ▼ (Kiểm tra cờ newScheduleRequest[0] == TRUE — LinIf.c: L271-L279)
──► Gọi: LinSM_ScheduleRequest_Confirmation(0) [LinIf.c: L277]
    - Nhiệm vụ: Nạp currentSchedule[0] = (LinIf_ScheduleTableType *)&LinIfScheduleTableCfg[newSchedule[0]]; currentIndex[0] = 0; báo LinSM hoàn tất chuyển bảng.
◄── Trả về (Return): void.
```

**Giai đoạn 3: Kéo dữ liệu TX từ COM/PduR (`TriggerTransmit`) & Phát khung mới xuống Bus**

```
─── [CONTEXT: TASK(SchM_BswService) — Tiếp tục LinIf_MainFunction() (LinIf.c: L281-L340)] ───

LinIf_MainFunction() [LinIf.c: L281-L340]
  │ ▼ (Trường hợp entry hiện tại là LinIfTxPdu — VD: LIN_TX_MSG1, PID 0x10)
──► Gọi: PduR_LinIfTriggerTransmit(ptrFrame->LinIfTxTargetPduId, &outgoingPdu) [LinIf.c: L311 -> PduR_LinIf.c: L31-L33]
    - Tham số config: `LinIfFrameCfg[0].LinIfTxTargetPduId` là `PDUR_ID2_LIN_TX_MSG1` (`LinIf_Cfg.c: L29`); `outgoingPdu.SduDataPtr = PduInfo.SduPtr;` (`= buf`, `LinIf.c: L296, L308`).
    - Nhiệm vụ: Sao chép 8 byte mới nhất từ `Com_IPduBuffer` của `LIN_TX_MSG1` vào mảng stack `buf[8]` (`outgoingPdu.SduDataPtr`).
◄── Trả về (Return): E_OK nếu lấy dữ liệu thành công.
  │
  ▼
──► Gọi: Lin_SendFrame(LIN_CHANNEL_0, &PduInfo) [posix/mcal/Lin.c: L202-L249]
    - Nhiệm vụ: Kiểm tra PduInfoPtr->Drc == LIN_MASTER_RESPONSE, tính PID kèm bit parity P0/P1 qua Lin_GetPid() và tính checksum bù 1 qua Lin_GetData().
    - Đóng khung wire: [LIN_TYPE_HEADER_AND_DATA, pid, data[0..7], checksum] (tổng 11 bytes cho DLC=8).
    │
    ▼
──► Gọi: asdev_write(fd, data, len) [posix/mcal/Lin.c: L238]
    - Hành động: Ghi luồng byte qua socket/pipe giả lập `/dev/lin/0`; cập nhật `linState[Channel] = state` (`LIN_STATE_FULL_TRANSMITTING`).
◄── Trả về (Return): `len` (số byte đã ghi).

◄── Trả về (Return): `E_OK` (từ Lin_SendFrame).

    [Caller xử lý sau phát — LinIf.c: L329-L330]: Nạp bộ đếm delay khe thời gian kế tiếp `currentDelayInTicks[chIndex] = (temp>0) ? (temp - 1):0`.
[Unwind Call Stack] -> Gọi LinSM_TimerTick() & LinTp_MainFunction() (LinIf.c: L335-L338) rồi kết thúc chu kỳ LinIf_MainFunction().
```

| Tầng | Target A (`BOARD="posix"`) | Target B (`BOARD="stm32f107vc"`) |
| :--- | :--- | :--- |
| **MCAL LIN Driver** | [`arch/posix/mcal/Lin.c`](../../as/com/as.infrastructure/arch/posix/mcal/Lin.c#L202-L249) dùng virtual device `/dev/lin/0` (`asdev_write` / `asdev_read`) | **Chưa hiện thực (`NOT IMPLEMENTED`)** trong `arch/stm32f1/mcal/` (ngoại vi `USART_LINCmd()` của STM32 StdPeriph chưa được gắn vào AUTOSAR `Lin.c`) |
| **Gửi Break / Parity** | Tính bằng phần mềm trong `Lin_GetPid()` (`L46-L54`) & gắn marker byte `LIN_TYPE_HEADER` | Theo chuẩn AUTOSAR trên MCU thật: phần cứng USART phát 13-bit Break (`USART_SendBreak`) + ngắt DMA/UART TX/RX |

#### 💡 Tổng Hợp Bản Chất Chu Trình Lập Lịch `LinStack Master`

> **🎯 Một câu chốt bản chất:** Vì mạng LIN chạy theo lịch phân chia khe thời gian cứng (TDMA) do Master điều phối, `LinIf` **không phát ngay khi nhận lệnh mà tự đếm tick theo bảng lịch trên Flash**, đến đúng khe thời gian mới chủ động kéo dữ liệu mới nhất từ `COM` qua `PduR_LinIfTriggerTransmit()`, đẩy xuống `Lin_SendFrame()` và kiểm tra `Lin_GetStatus()` xong xuôi mới mở khe kế tiếp.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Giao thức LIN định thời tuyệt đối (chủ đạo):** Mọi frame chỉ được lên dây đúng khe thời gian trong `LinIfScheduleTableCfg[]` (Flash `.rodata`) $\Rightarrow$ `LinIf_ScheduleRequest()` chỉ đặt cờ chờ chứ không phát ngay như CAN, tránh đụng độ trên bus.<br>• **Dữ liệu phải mới nhất tại thời điểm phát:** Từ lúc xếp lịch đến lúc tới khe phát có độ trễ nhiều tick $\Rightarrow$ `LinIf_MainFunction()` phải chủ động kéo dữ liệu từ `COM` qua `PduR_LinIfTriggerTransmit()` ngay khi tới khe. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Xếp lịch an toàn (`LinIf_ScheduleRequest`):** Chỉ đặt cờ `newScheduleRequest[0]` bằng `TRUE` trên RAM chứ không cắt ngang slot đang chạy trên bus.<br>• **Chặng 2 — Kéo dữ liệu & phát đúng khe (`LinIf_MainFunction`):** Đếm `currentDelayInTicks[]`; khi tới khe phát, `LinIf` chủ động gọi `PduR_LinIfTriggerTransmit()` kéo 8 byte mới nhất từ `Com_IPduBuffer`, rồi `Lin_SendFrame()` tính parity P0/P1 + checksum gửi xuống `/dev/lin/0` (POSIX) hoặc UART.<br>• **Chặng 3 — Chốt khe cũ trước khi sang khe mới (`Lin_GetStatus`):** Kiểm tra `LIN_TX_OK` / `LIN_RX_OK`, báo ngược `PduR_LinIfTxConfirmation()` / `PduR_LinIfRxIndication()` lên `COM` hoàn tất rồi mới chuyển slot hoặc đổi bảng lịch. |
| **3. Lợi ích đạt được** | • **Bus LIN không bao giờ đụng độ:** Mọi frame đều phát đúng chu kỳ TDMA đã thiết kế trong LDF/ARXML.<br>• **Dữ liệu luôn tươi mới:** Cơ chế *Pull* (`TriggerTransmit`) đảm bảo payload gửi đi là giá trị mới nhất ngay tại tích tắc tới khe phát. |

---

## 4. File LDF (LIN Description File) Là Gì?

Tương tự như file **DBC trong mạng CAN**, mạng LIN sử dụng file **LDF (LIN Description File)** làm đặc tả giao diện truyền thông (Communication Specification) giữa OEM và Tier-1:

```ldf
LIN_description_file;
LIN_protocol_version = "2.2";
LIN_language_version = "2.2";
LIN_speed = 19.2 kbps;

Nodes {
  Master: BCM_Master, 5.0 ms, 0.1 ms;
  Slaves: Wiper_Motor_Slave, Rain_Sensor_Slave;
}

Signals {
  Wiper_Speed_Cmd: 8, 0, BCM_Master, Wiper_Motor_Slave;
  Wiper_Actual_Position: 8, 0, Wiper_Motor_Slave, BCM_Master;
  Wiper_Fault_Status: 8, 0, Wiper_Motor_Slave, BCM_Master;
}

Frames {
  Wiper_Control_Frame: 36, BCM_Master, 8 {
    Wiper_Speed_Cmd, 0;
  }
  Wiper_Status_Frame: 37, Wiper_Motor_Slave, 8 {
    Wiper_Actual_Position, 0;
    Wiper_Fault_Status, 8;
  }
}

Schedule_tables {
  Normal_Run_Table {
    Wiper_Control_Frame delay 10.0 ms;
    Wiper_Status_Frame delay 10.0 ms;
  }
}
```

---

## 5. Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về Giao Thức LIN (Góc Nhìn Senior VN Hỏi Dân Nhúng / UART Chuyển Sang)

> **Bối cảnh buổi phỏng vấn:** Bạn đã quen làm UART, RS-485 hay Modbus ở nhúng dân dụng. Khi sang mảng Body ECU (gạt mưa, kính cửa, đèn, gương, ghế điện), anh Senior sẽ hỏi xem bạn hiểu bản chất khác biệt của mạng **LIN** và ngăn xếp **LinStack** như thế nào.

---

### Vòng 1: Tại Sao Dùng LIN Thay Vì UART / RS-485 / CAN?

**Câu 1 (Senior hỏi):** *"Nhìn phần cứng thấy LIN chạy tốc độ thấp tối đa 20 kbps trên 1 dây giống UART nâng cấp. Sao trên xe không kéo luôn dây CAN hoặc RS-485 tới công tắc cửa kính, gạt mưa cho đồng bộ mà phải dùng LIN?"*
* **Gợi ý trả lời ghi điểm:**
  * Bài toán ở đây là **chi phí và dây dẫn**. Các nút phụ như công tắc kính, cảm biến mưa, động cơ ghế số lượng rất nhiều trên xe nhưng tốc độ phản hồi chỉ cần vài chục mili-giây.
  * Dùng CAN thì mỗi nút phải gắn bộ thu phát CAN đắt hơn và đi 2 dây xoắn; còn LIN chỉ cần 1 dây tín hiệu (kết hợp mass thân xe) và dùng phần cứng UART sẵn có trên những con MCU 8-bit/32-bit giá cực rẻ, giảm đáng kể chi phí và khối lượng bó dây toàn xe.

**Câu 2 (Senior hỏi):** *"Làm RS-485 nhiều thiết bị chung 1 bus hay bị đụng gói tin nếu 2 node nói cùng lúc, phải viết code xử lý xung đột khá mệt. Mạng LIN xử lý chuyện tranh chấp đường truyền bằng cách nào?"*
* **Gợi ý trả lời ghi điểm:**
  * LIN triệt tiêu hoàn toàn xung đột bằng mô hình **1 Master – nhiều Slave theo bảng lịch cố định (Schedule Table)**.
  * Chỉ duy nhất 1 Master được quyền chủ động phát phần **Header** (chứa ID bản tin) theo đúng lịch định thời (ví dụ mỗi 10ms phát ID công tắc cửa, 20ms phát ID gạt mưa). Tại mỗi khe thời gian, chỉ đúng 1 Slave khớp ID đó được phép trả lời phần **Response**, các Slave khác chỉ im lặng nghe. Nhờ vậy xác suất va chạm trên bus bằng 0%.

**Câu 3 (Senior hỏi):** *"Dân làm UART đều biết hai bên lệch tốc độ baud quá 2–3% là sai khung dữ liệu ngay, nên thường phải gắn thạch anh ngoài. Tại sao các Slave node LIN giá rẻ trên xe chỉ dùng mạch dao động nội RC (sai số lớn theo nhiệt độ) mà vẫn giao tiếp chuẩn với Master?"*
* **Gợi ý trả lời ghi điểm:**
  * Bí quyết nằm ở 2 trường đầu của mỗi Header do Master gửi: trường **Sync Break** (kéo mức thấp kéo dài để đánh thức và báo đầu khung) theo sau bởi **Sync Field (`0x55` — chuỗi bit `01010101` xen kẽ)**.
  * Mỗi lần nhận Header, Slave đo khoảng thời gian giữa 5 cạnh xuống liên tiếp của byte `0x55` để tự tính ra chu kỳ bit thực tế của Master tại thời điểm đó và tự cân chỉnh lại tốc độ UART của mình ngay trước khi đọc tiếp dữ liệu.

---

### Vòng 2: Ngăn Xếp BSW LIN (`LinIf`, `LinSM`, `LinTp`) & Độ Tin Cậy

**Câu 4 (Senior hỏi):** *"Trong bảng cấu hình LIN hay thấy nhắc tới **Classic Checksum** và **Enhanced Checksum**. Nếu cấu hình nhầm hai kiểu này giữa Master và Slave thì hiện tượng gì xảy ra?"*
* **Gợi ý trả lời ghi điểm:**
  * *Classic Checksum* (chuẩn cũ LIN 1.3) chỉ tính tổng kiểm tra trên các byte dữ liệu (Data). *Enhanced Checksum* (LIN 2.x) tính trên cả **PID (Protected ID) + Data**, giúp phát hiện thêm lỗi nếu chính mã ID bị nhiễu méo trên đường truyền.
  * Nếu Master dùng Enhanced mà Slave trả Classic (hoặc ngược lại), phần cứng/driver bên nhận kiểm tra checksum sẽ luôn báo lỗi sai khung và vứt bỏ gói tin dù dữ liệu bên trong đúng hoàn toàn. (Lưu ý riêng các khung chẩn đoán `0x3C` / `0x3D` luôn dùng Classic Checksum theo chuẩn).

**Câu 5 (Senior hỏi):** *"Tầng `LinIf` (LIN Interface) trong AUTOSAR khác `CanIf` nhiều không, khi mình làm nhúng UART quen kiểu có ngắt Rx là đọc byte ngay?"*
* **Gợi ý trả lời ghi điểm:**
  * Khác rất rõ ở vai trò **chủ động điều phối thời gian**. `CanIf` chủ yếu làm nhiệm vụ định tuyến gói tin bất kỳ lúc nào có gói tới hoặc ứng dụng muốn gửi.
  * Còn trên Master ECU, `LinIf` phải tự ôm luôn **Schedule Table Manager**: mỗi chu kỳ (ví dụ 5ms/10ms), hàm nền `LinIf_MainFunction` chạy theo bảng lịch trong cấu hình (sinh từ file LDF), quyết định tới giờ nào thì sai tầng dưới `Lin` gửi Header nào, kiểm tra xem Slave có trả lời kịp trong khe thời gian không rồi mới báo dữ liệu lên `PduR` -> `Com`.

**Câu 6 (Senior hỏi):** *"Khi muốn cập nhật cấu hình hoặc đọc lỗi chẩn đoán UDS cho một Slave node nằm sâu bên trong mạng LIN (ví dụ mô-tơ cửa sổ trời không nối thẳng ra cổng OBD CAN), hệ thống đi đường nào?"*
* **Gợi ý trả lời ghi điểm:**
  * ECU trung tâm (như BCM đóng vai trò LIN Master) sẽ làm cầu nối: nhận gói UDS từ cổng chẩn đoán CAN vào, định tuyến qua `PduR` xuống **`LinTp`** (LIN Transport Protocol).
  * `LinTp` cắt nhỏ gói UDS dài thành các khung chẩn đoán LIN chuẩn 8 byte với ID cố định (**`0x3C`** chiều Master gửi yêu cầu xuống Slave, **`0x3D`** chiều Master đọc phản hồi từ Slave) tương tự như `CanTp` làm trên mạng CAN.

---

### Vòng 4: Góc Nhìn Mở Rộng — Khung Truyền, Ngủ/Thức, LDF & Debug Đường Dây

**Câu 7 (Senior hỏi):** *"Mạng LIN chỉ hỗ trợ tối đa 64 ID (từ `0x00` đến `0x3F`, dùng 6 bit), nhưng trên đường truyền lại gửi cả byte 8-bit gọi là **PID (Protected ID)**. Hai bit dư ra dùng để làm gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Hai bit cao (`P0`, `P1`) là **2 bit kiểm tra chẵn lẻ (Parity Bits)** tính toán từ 6 bit ID bằng các phép XOR. Nhờ vậy nếu nhiễu đường dây làm lật 1 bit trong mã ID của Header, Slave nhận biết được ngay trước khi trả lời nhầm khung dữ liệu của node khác.

**Câu 8 (Senior hỏi):** *"Trên xe có nhiều công tắc ít khi bấm (như công tắc mở cốp hoặc gập gương). Nếu Master cứ hỏi tuần tự từng công tắc mỗi 10ms bằng khung Unconditional thì tốn băng thông vô ích — LIN tối ưu bằng loại khung nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Dùng **Event-Triggered Frame** (cho phép Master hỏi một lượt nhiều Slave cùng chia sẻ một khe thời gian — chỉ Slave nào vừa có thay đổi trạng thái mới trả lời; nếu lỡ 2 Slave cùng bấm một lúc gây đụng khung, Master phát hiện lỗi rồi chuyển sang bảng lịch giải quyết xung đột hỏi từng node). Ngoài ra còn có **Sporadic Frame** do Master phát khi bản thân Master có dữ liệu thay đổi cần gửi.

**Câu 9 (Senior hỏi):** *"Khi khóa xe đi ngủ, cả mạng LIN tắt hết. Nhỡ chủ xe cầm tay nắm cửa kéo mở cửa hoặc bấm nút nâng kính, làm sao một Slave node giá rẻ đánh thức được Master dậy trên đường truyền 1 dây?"*
* **Gợi ý trả lời ghi điểm:**
  * Khi muốn mạng ngủ, Master gửi lệnh Go-to-Sleep qua khung chẩn đoán `0x3C` (byte đầu `0x00`). Khi có sự kiện đánh thức từ người dùng, bất kỳ Slave nào cũng được phép kéo mức điện áp bus LIN xuống thấp trong một khoảng thời gian chuẩn (tạo **Wakeup Pulse** 250µs–5ms). Mạch thu phát của Master bắt được xung này sẽ đánh thức MCU Master dậy để phát lại Header bình thường.

**Câu 10 (Senior hỏi):** *"Tầng **`LinSM` (LIN State Manager)** làm nhiệm vụ gì, sao `ComM` không điều khiển thẳng xuống `LinIf`?"*
* **Gợi ý trả lời ghi điểm:**
  * Tương tự `CanSM` bên CAN, `LinSM` đứng ra quản lý trạng thái kênh LIN (`LIN_NO_COM` vs `LIN_FULL_COM`), nhận lệnh chuyển bảng lịch (Schedule Table Request) và phối hợp quy trình đưa mạng đi ngủ hoặc đánh thức giữa `ComM` / `BswM` ở trên với `LinIf` ở dưới.

**Câu 11 (Senior hỏi):** *"File mô tả mạng LIN gọi là **LDF (LIN Description File)**. So với file DBC bên CAN, file LDF chứa thêm thông tin đặc thù gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Ngoài danh sách Node, Frame và Signal như DBC, **LDF** bắt buộc phải định nghĩa thêm **bảng lập lịch thời gian (Schedule Tables)** với độ trễ từng slot tính bằng mili-giây, tốc độ baud chính xác, kiểu checksum và thông số thời gian ngủ/thức của từng Slave — vì mạng LIN hoạt động hoàn toàn theo lịch định thời cứng của Master.

**Câu 12 (Senior hỏi):** *"Cắm máy hiện sóng (Oscilloscope) hoặc Logic Analyzer đo bus LIN thấy Master vẫn phát Header đều đặn, nhưng một Slave không chịu trả lời Response. Em kiểm tra những điểm nào trước tiên?"*
* **Gợi ý trả lời ghi điểm:**
  * Kiểm tra theo thứ tự: (1) Nguồn cấp 12V cho Slave và chân kích hoạt (EN/SLP) của chip LIN Transceiver; (2) Độ dài xung Sync Break (`>= 13` bit thấp) và byte Sync `0x55` xem có bị méo cạnh do tụ lọc nhiễu quá lớn không; (3) Slave và Master có đang cấu hình lệch **PID** hoặc lệch loại **Checksum (Classic vs Enhanced)** hay không; và (4) Slave có đang kẹt ở trạng thái Sleep chưa nhận được Wakeup hợp lệ.
