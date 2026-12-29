# CHUYÊN ĐỀ 12: Automotive Ethernet, SOME/IP & DoIP Stack Masterclass
## Masterclass Kỹ Nghệ Tầng Sâu: Mạng Ethernet Ô Tô (100BASE-T1), Kiến Trúc Hướng Dịch Vụ SOME/IP & SD, Chẩn Đoán DoIP (ISO 13400), Ngăn Xếp BSW EthStack & Mô Phỏng vECU

> 📚 **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> 🎯 **Định vị:** Dành cho Senior BSW Integration Engineer, Gateway/ADAS/Infotainment ECU Developer  
> 🔧 **Source Code đối chiếu thực tế:**  
> • [`as/com/as.infrastructure/communication/Eth/Eth.c`](../../as/com/as.infrastructure/communication/Eth/Eth.c) (MCAL Driver)  
> • [`as/com/as.infrastructure/communication/EthIf/EthIf.c`](../../as/com/as.infrastructure/communication/EthIf/EthIf.c) (Ethernet Interface)  
> • [`as/com/as.infrastructure/communication/SoAd/SoAd.c`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c) (Socket Adaptor)  
> • [`as/com/as.infrastructure/communication/DoIP/DoIP.c`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c) (DoIP ISO 13400 Core)  
> • [`as/com/as.infrastructure/communication/SD/SD.c`](../../as/com/as.infrastructure/communication/SD/SD.c) (SOME/IP Service Discovery)  
> • [`as/com/as.virtual/source/vEcu.cpp`](../../as/com/as.virtual/source/vEcu.cpp) & [`xlLoadlib.cpp`](../../as/com/as.virtual/source/xlLoadlib.cpp) (vECU Type 3 Simulation & Vector XL Driver API)  
> 📑 **Tiêu chuẩn tham chiếu:** IEEE 802.3bw (100BASE-T1), ISO 13400-2 (DoIP), AUTOSAR SWS Ethernet/SoAd/SOME/IP/SD R4.2/R4.4  
> 📍 **Vị trí tài liệu:** [`docs/theory/12_Automotive_Ethernet_SOMEIP_DoIP_Deep_Dive.md`](../../docs/theory/12_Automotive_Ethernet_SOMEIP_DoIP_Deep_Dive.md)  

---

## Mục Lục
1. [Tổng Quan Về Automotive Ethernet (Mạng Ethernet Trên Ô Tô Hiện Đại)](#1-tổng-quan-về-automotive-ethernet-mạng-ethernet-trên-ô-tô-hiện-đại)
   - [1.1 Khác Biệt Giữa Ethernet Tiêu Chuẩn (100BASE-TX) vs Automotive Ethernet (100BASE-T1)](#11-khác-biệt-giữa-ethernet-tiêu-chuẩn-100base-tx-vs-automotive-ethernet-100base-t1)
2. [Ngăn Xếp AUTOSAR Ethernet Communication Stack (EthStack)](#2-ngăn-xếp-autosar-ethernet-communication-stack-ethstack)
   - [2.1 Sơ Đồ Toàn Cảnh Phân Tầng BSW Ethernet](#21-sơ-đồ-toàn-cảnh-phân-tầng-bsw-ethernet)
   - [2.2 Giải Phẫu Từng Module Trong Kho Mã Nguồn as](#22-giải-phẫu-từng-module-trong-kho-mã-nguồn-as)
   - [2.3 Cấu Hình Định Tuyến SoAd & Quản Lý Socket Buffer (SoAd_IfTransmit vs SoAd_TpTransmit)](#23-cấu-hình-định-tuyến-soad--quản-lý-socket-buffer-soad_iftransmit-vs-soad_tptransmit)
3. [Chẩn Đoán Qua IP: DoIP (Diagnostic over IP - ISO 13400) Tầng Sâu](#3-chẩn-đoán-qua-ip-doip-diagnostic-over-ip---iso-13400-tầng-sâu)
   - [3.1 Cấu Trúc Khung Tin DoIP Header Chuẩn Quốc Tế](#31-cấu-trúc-khung-tin-doip-header-chuẩn-quốc-tế)
   - [3.2 Chuỗi Bắt Tay Thiết Lập Phiên Chẩn Đoán DoIP](#32-chuỗi-bắt-tay-thiết-lập-phiên-chẩn-đoán-doip)
   - [3.3 Ví Dụ C Code: Xử Lý DoIP Routing Activation](#33-ví-dụ-c-code-xử-lý-doip-routing-activation-trong-doipc)
4. [Kiến Trúc Hướng Dịch Vụ SOME/IP & Module Service Discovery (SD)](#4-kiến-trúc-hướng-dịch-vụ-someip--module-service-discovery-sd)
   - [4.1 So Sánh Signal-Based (CAN/LIN) vs Service-Oriented (SOME/IP)](#41-so-sánh-signal-based-canlin-vs-service-oriented-someip)
   - [4.2 Định Dạng Gói Tin SOME/IP Header Chuẩn](#42-định-dạng-gói-tin-someip-header-chuẩn)
   - [4.3 Quy Trình Bắt Tay Service Discovery (SD Offer & Subscribe)](#43-quy-trình-bắt-tay-service-discovery-sd-offer--subscribe)
5. [Mô Phỏng Virtual ECU (vECU Type 3) & Tích Hợp Vector XL Driver API](#5-mô-phỏng-virtual-ecu-vecu-type-3--tích-hợp-vector-xl-driver-api)
   - [5.1 Khái Niệm vECU Type 3 Trong Phát Triển SDV](#51-khái-niệm-vecu-type-3-trong-phát-triển-sdv)
   - [5.2 Kết Nối BSW Eth Với Phần Cứng Vector Thông Qua xlLoadlib.cpp](#52-kết-nối-bsw-eth-với-phần-cứng-vector-thông-qua-xlloadlibcpp)
6. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về Automotive Ethernet, SOME/IP & DoIP (Góc Nhìn Senior VN Hỏi Dân Linux / Socket Chuyển Sang)](#6-bộ-câu-hỏi-phỏng-vấn-thực-chiến-về-automotive-ethernet-someip--doip-góc-nhìn-senior-vn-hỏi-dân-linux--socket-chuyển-sang)

## 1. Tổng Quan Về Automotive Ethernet (Mạng Ethernet Trên Ô Tô Hiện Đại)

### 1.1 Khác Biệt Giữa Ethernet Tiêu Chuẩn (100BASE-TX) vs Automotive Ethernet (100BASE-T1)

Trong các hệ thống xe thông minh (SDV - Software-Defined Vehicle), mạng CAN-FD ($5\text{ Mbps}$) và FlexRay ($10\text{ Mbps}$) không còn đáp ứng đủ băng thông cho Camera ADAS độ phân giải cao, Radar hình ảnh, màn hình trung tâm HUD/IVI và cập nhật Firmware toàn xe OTA. Automotive Ethernet ra đời như một bước ngoặt:

| Tiêu Chí Kỹ Thuật | Standard Ethernet (100BASE-TX / Cáp Cat5e) | Automotive Ethernet (100BASE-T1 / IEEE 802.3bw) |
| :--- | :--- | :--- |
| **Môi trường vật lý** | 4 dây (2 cặp dây xoắn TX và RX độc lập) | **Chỉ 1 cặp dây xoắn duy nhất (Single Twisted Pair - 2 dây)** |
| **Chế độ truyền nhận** | Song công vật lý (Dual Simplex trên 2 cặp dây riêng) | **Song công toàn phần (Full-Duplex trên 1 cặp dây duy nhất)** |
| **Cơ chế tách tín hiệu** | Tách biệt theo đường truyền vật lý | Sử dụng mạch lai (Hybrid) & **Bộ lọc triệt tiếng vọng số (Digital Echo Cancellation)** trong chip PHY |
| **Mã hóa tín hiệu (Modulation)**| MLT-3 (Tần số tín hiệu đỉnh $125\text{ MHz}$) | **PAM-3 (Tần số cơ bản chỉ $66.7\text{ MHz}$)** $\implies$ Giảm thiểu phát xạ điện từ |
| **Chuẩn chống nhiễu EMC** | Đạt chuẩn dân dụng FCC/CE (Yếu) | **Đạt chuẩn ô tô khắt khe CISPR 25 Class 5** (Chịu xung cảm ứng từ bugi, mô-tơ điện) |
| **Khối lượng bó dây** | Nặng, cồng kềnh, chi phí bấm đầu RJ45 đắt | **Giảm 30% - 50% trọng lượng dây**, giắc khóa cơ khí chống rung (Rosenberger H-MTD) |
| **Khoảng cách truyền** | Lên tới 100 mét | **Tối đa 15 mét** (vừa đủ tối ưu cho toàn bộ chiều dài thân xe) |

> ⚠️ **LƯU Ý KỸ THUẬT (`[AUTOSAR STANDARD]` vs `[CODEBASE REALITY trong repo as]`):**  
> - **Theo chuẩn công nghiệp AUTOSAR:** Cổng Ethernet dùng chip PHY chuyên dụng (BCM89811, Marvell 88Q2112, NXP TJA1100), tầng MCAL `Eth` điều khiển vòng đệm DMA Descriptors trên MAC vật lý, `EthIf` xử lý VLAN Tag IEEE 802.1Q, `TcpIp` chạy stack mạng rồi nối lên `SoAd` / `DoIP` / `SD`.
> - **Thực tế trong repo `as`:** File [`Eth.c`](../../as/com/as.infrastructure/communication/Eth/Eth.c#L1-L37) và [`EthIf.c`](../../as/com/as.infrastructure/communication/EthIf/EthIf.c#L1-L45) mới chỉ dừng ở mức **khai báo prototype hàm (chưa có thân hàm triển khai)**. Ngăn xếp chạy thực tế (`DoIP`, `SoAd`, `SD`) giao tiếp trực tiếp xuống **POSIX/Windows BSD Socket (`Bsd.h`) hoặc LwIP** thông qua `SoAd_SendIpMessage()` / `SoAd_RecvIpMessage()` trong [`SoAd.c`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c).

---

## 2. Ngăn Xếp AUTOSAR Ethernet Communication Stack (EthStack)

### 2.1 Sơ Đồ Toàn Cảnh Phân Tầng BSW Ethernet

```mermaid
graph TD
    subgraph "Application & Service Layer"
        SWC_App["Application SWC / ADAS Service"]
        DCM["Module DCM (Diagnostic Communication Manager)<br>UDS ISO 14229"]
    end

    subgraph "Service-Oriented & Transport Layer"
        SOMEIP["SOME/IP Middleware<br>(Remote Procedure Call & Events)"]
        SD["Module SD (Service Discovery)<br>as/com/as.infrastructure/communication/SD/SD.c"]
        DoIP["Module DoIP (ISO 13400 Core)<br>as/com/as.infrastructure/communication/DoIP/DoIP.c"]
    end

    subgraph "Socket Adaptation Layer"
        SoAd["Module SoAd (Socket Adaptor)<br>as/com/as.infrastructure/communication/SoAd/SoAd.c<br>Cầu nối PDU ID <--> Socket IP:Port"]
    end

    subgraph "TCP/IP Stack (LwIP / BSD Core)"
        TcpIp["Module TcpIp<br>TCP / UDP / IPv4 / IPv6 / ARP / DHCP / Auto-IP"]
    end

    subgraph "Network Interface & MCAL"
        EthSM["Module EthSM (Ethernet State Manager)"]
        EthIf["Module EthIf (Ethernet Interface / VLAN 802.1Q)"]
        Eth["Module Eth (MCAL Driver)"]
        EthTrcv["Module EthTrcv (PHY Transceiver Driver)"]
    end

    SWC_App <--> SOMEIP
    SOMEIP <--> SD
    SOMEIP <--> SoAd
    SD <--> SoAd
    DCM <--> DoIP
    DoIP <--> SoAd
    SoAd <--> TcpIp
    EthSM <--> EthIf
    TcpIp <--> EthIf
    EthIf <--> Eth
    EthIf <--> EthTrcv
```

### 2.2 Giải Phẫu Từng Module Trong Kho Mã Nguồn `as`:

1. **`Eth.c` ([`as/com/as.infrastructure/communication/Eth/Eth.c`](../../as/com/as.infrastructure/communication/Eth/Eth.c#L21-L35)):**
   * **`[AUTOSAR STANDARD]`:** Quản lý vòng đệm DMA Descriptors TX/RX, nạp địa chỉ MAC (`Eth_SetPhysAddr`), cung cấp `Eth_ProvideTxBuffer()` & `Eth_Transmit()`.
   * **`[CODEBASE REALITY]`:** File này hiện gồm 37 dòng prototype API chưa có thân hàm; trên POSIX/LwIP bỏ qua trực tiếp xuống socket OS/LwIP.
2. **`EthIf.c` ([`as/com/as.infrastructure/communication/EthIf/EthIf.c`](../../as/com/as.infrastructure/communication/EthIf/EthIf.c#L26-L44)):**
   * **`[AUTOSAR STANDARD]`:** Trừu tượng hóa Controller/Transceiver, gán thẻ VLAN Tag IEEE 802.1Q (PCP 3-bit, VID 12-bit).
   * **`[CODEBASE REALITY]`:** File hiện gồm 45 dòng prototype API chưa có thân hàm.
3. **`SoAd.c` ([`as/com/as.infrastructure/communication/SoAd/SoAd.c`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c)):**
   * **Bản chất kỹ nghệ:** Thế giới AUTOSAR Classic giao tiếp bằng **PDU ID tĩnh (`PduIdType`)**, còn mạng IP giao tiếp bằng **Socket (`IP:Port`, TCP/UDP)**. `SoAd` đóng vai trò từ điển ánh xạ hai chiều qua `SoAd_PduRoute[]` (chiều phát) và `SoAd_SocketRoute[]` (chiều nhận), kèm cấu hình mẫu trong [`SoAd_Cfg.c`](../../as/com/as.application/common/config/SoAd_Cfg.c#L26-L100).
4. **`DoIP.c` ([`as/com/as.infrastructure/communication/DoIP/DoIP.c`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c)):**
   * Triển khai đầy đủ ISO 13400-2: Vehicle Identification (UDP), Routing Activation, Alive Check, Entity Status, Power Mode và Diagnostic Message (`0x8001` $\leftrightarrow$ `PduR`).
5. **`SD.c` ([`as/com/as.infrastructure/communication/SD/SD.c`](../../as/com/as.infrastructure/communication/SD/SD.c)):**
   * Quản lý máy trạng thái OfferService / FindService / SubscribeEventgroup qua socket Unicast (`30509`) và Multicast (`224.244.224.245:30490`).

---

### 2.3 Cấu Hình Định Tuyến SoAd & Quản Lý Socket Buffer (SoAd_IfTransmit vs SoAd_TpTransmit)

Trong ngăn xếp Ethernet AUTOSAR, module **SoAd (Socket Adaptor)** đóng vai trò trung tâm điều phối lưu lượng giữa tầng BSW chuẩn (PduR, DoIP, SD, UdpNm) và tầng TCP/IP Stack.

#### 1. Ánh Xạ Tuyến Đường PDU và Socket Connection (`SoAd_SoConIdType`)
Mỗi socket logic được định danh bởi một chỉ số kiểu `SoAd_SoConIdType` (ví dụ: `0` cho DoIP TCP Server, `1` cho SOME/IP UDP Event):
* **`SoAdPduRoute` (Tx Direction):** Ánh xạ từ `TxPduId` của tầng trên (PduR / DoIP) sang Socket đích (`DestinationSocketRef->SocketId`).
* **`SoAdSocketRoute` (Rx Direction):** Ánh xạ ngược lại: khi gói tin IP cập bến tại một `SoConId`, SoAd tra bảng để kích hoạt đúng callback của tầng trên (`PduR_SoAdRxIndication` hoặc `DoIp_RxIndication`).

#### 2. Phân Biệt Hai Luồng Truyền: `SoAd_IfTransmit` vs `SoAd_TpTransmit`

Trong mã nguồn thực tế tại [`as/com/as.infrastructure/communication/SoAd/SoAd.c`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c), hai cơ chế được phân định rạch ròi theo bản chất dữ liệu:

```mermaid
flowchart TD
    subgraph "Interface Mode (SoAd_IfTransmit)"
        IF_CALL["PduR / UdpNm gọi SoAd_IfTransmit()"] --> IF_CHECK{"Socket Ready?<br>(TCP_READY / UDP_READY)"}
        IF_CHECK -- YES --> IF_SEND["SoAd_SendIpMessage(socketNr, SduDataPtr, SduLength)<br>Direct Zero-Copy Send"]
        IF_SEND --> IF_CONF["Gọi PduR_SoAdIfTxConfirmation()<br>hoặc UdpNm_SoAdIfTxConfirmation()"]
        IF_CHECK -- NO --> IF_ERR["Return E_NOT_OK"]
    end

    subgraph "Transport Protocol Mode (SoAd_TpTransmit)"
        TP_CALL["PduR / DoIP gọi SoAdTp_Transmit()"] --> TP_BUF["Xin cấp phát buffer:<br>SoAd_BufferGet(len, &SduDataPtr)"]
        TP_BUF --> TP_COPY["PduR_SoAdTpCopyTxData()<br>Kéo dữ liệu payload từ PduR Buffer"]
        TP_COPY --> TP_SEND["SoAd_SendIpMessage(socketNr, SduDataPtr, len)"]
        TP_SEND --> TP_FREE["Giải phóng buffer:<br>SoAd_BufferFree(SduDataPtr)"]
        TP_FREE --> TP_CONF["PduR_SoAdTpTxConfirmation(NTFRSLT_OK)"]
    end
```

| Tiêu Chí So Sánh | `SoAd_IfTransmit` ([`SoAd.c: L729-L784`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c#L729-L784)) | `SoAdTp_Transmit` ([`SoAd.c: L788-L855`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c#L788-L855)) |
| :--- | :--- | :--- |
| **Bản chất truyền** | Không đệm (Direct / Unbuffered). Dữ liệu có sẵn trọn vẹn trong `SoAdSrcPduInfoPtr->SduDataPtr`. | Có hai nhánh theo `AutosarConnectorType`: nhánh `PDUR` dùng `SoAd_BufferGet()`, còn nhánh **`DOIP` (`SOAD_AUTOSAR_CONNECTOR_DOIP`)** rẽ sang `DoIp_HandleTpTransmit()`. |
| **Cơ chế sao chép** | Đẩy thẳng con trỏ bộ nhớ xuống `SoAd_SendIpMessage(socketNr, ...)` rồi báo `PduR_SoAdIfTxConfirmation()`. | Với `PDUR`: gọi `PduR_SoAdTpCopyTxData()`. Với `DOIP`: gọi `PduR_SoAdTpProvideTxBuffer()` rồi ghép thêm 12 byte DoIP header (`SoAdSrcPduInfoPtr->SduLength + 12`). |
| **Lưu ý code gốc (`[CODEBASE REALITY]`)** | Với `SOAD_UL_SD` (`L756-L757`), `SoAd_IfTransmit` không bắn TxConfirmation lên SD. | Trong nhánh `PDUR` ([`SoAd.c: L812-L822`](../../as/com/as.infrastructure/communication/SoAd/SoAd.c#L812-L822)), bản ArcCore gốc đặt nhầm `SoAd_SendIpMessage` trong khối `else` của `SoAd_BufferGet`; còn luồng `DOIP` trong [`DoIP.c: L1262-L1301`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L1262-L1301) xử lý đúng chuẩn (`if(SoAd_BufferGet(...))`). |
| **Module sử dụng** | Bản tin ngắn, UDP Multicast/Unicast của `SD`, `UdpNm`. | UDS qua DoIP (ISO 13400), nạp Flash ECU, các gói dữ liệu lớn trên TCP/UDP TP. |

---

## 3. Chẩn Đoán Qua IP: DoIP (Diagnostic over IP - ISO 13400) Tầng Sâu

### 3.1 Cấu Trúc Khung Tin DoIP Header Chuẩn Quốc Tế

Mọi thông điệp DoIP truyền qua mạng Ethernet đều bắt đầu bằng một **Header 8 bytes cố định**:

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
| Protocol Vers | Inv Proto Vers|         Payload Type          |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                         Payload Length                        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                          Payload Data                         |
|                             ...                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

Trích dẫn nguyên văn định nghĩa phiên bản, mặt nạ UDP/TCP và mã lỗi NACK trong [`DoIP.c: L40-L64`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L40-L64):

```c
#define DOIP_PROTOCOL_VERSION	2

#define AS_LOG_DOIP  0
#define AS_LOG_DOIPE 2

#define DOIP_PLT_UDP 0x00010000UL
#define DOIP_PLT_TCP 0x00000000UL

// Generic doip header negative acknowledge codes
#define DOIP_E_INCORRECT_PATTERN_FORMAT	0x00
#define DOIP_E_UNKNOWN_PAYLOAD_TYPE		0x01
#define DOIP_E_MESSAGE_TO_LARGE			0x02
#define DOIP_E_OUT_OF_MEMORY			0x03
#define DOIP_E_INVALID_PAYLOAD_LENGTH	0x04

// Diagnostic message negative acknowledge codes
// 0x00-0x01  Reserved by document
#define DOIP_E_DIAG_INVALID_SA			0x02	// Invalid Source Address
#define DOIP_E_DIAG_UNKNOWN_TA			0x03	// Unknown Target Address
#define DOIP_E_DIAG_MESSAGE_TO_LARGE	0x04	// Diagnostic Message too large
#define DOIP_E_DIAG_OUT_OF_MEMORY		0x05	// Out of memory
#define DOIP_E_DIAG_TARGET_UNREACHABLE	0x06	// Target unreachable
#define DOIP_E_DIAG_UNKNOWN_NETWORK		0x07	// Unknown network
#define DOIP_E_DIAG_TP_ERROR			0x08	// Transport protocol error
```

Và nhánh phân giải các mã Payload Type thực tế trong hàm `DoIp_HandleRxInternal()` ([`DoIP.c: L1147-L1195`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L1147-L1195)):

```c
						switch (payloadType) {
#if 1 /* Vehicle identification requests are not to be supported over TCP */
						case DOIP_PLT_UDP|0x0001:	// Vehicle Identification Request
							handleVehicleIdentificationReq(sockNr, payloadLength, rxBuffer, SOAD_ARC_DOIP_IDENTIFICATIONREQUEST_ALL);
							break;

						case DOIP_PLT_UDP|0x0002:	// Vehicle Identification Request with EID
							handleVehicleIdentificationReq(sockNr, payloadLength, rxBuffer, SOAD_ARC_DOIP_IDENTIFICATIONREQUEST_BY_EID);
							break;

						case DOIP_PLT_UDP|0x0003:	// Vehicle Identification Request with VIN
							handleVehicleIdentificationReq(sockNr, payloadLength, rxBuffer, SOAD_ARC_DOIP_IDENTIFICATIONREQUEST_BY_VIN);
							break;
#endif /* Vehicle identification requests are not to be supported over TCP */

						case DOIP_PLT_UDP|0x0004://Quick Fix to Vehicle announcement.
							break;

						case DOIP_PLT_UDP|0x005:
						case DOIP_PLT_TCP|0x005:		// Routing Activation request
							handleRoutingActivationReq(sockNr, payloadLength, rxBuffer);
							break;

						case DOIP_PLT_TCP|0x008:     // Alive check response
							handleAliveCheckResp(sockNr, payloadLength, rxBuffer);
							break;

						case DOIP_PLT_UDP|0x4001:    /* DoIP entity status request */
							handleEntityStatusReq(sockNr, payloadLength, rxBuffer);
							break;

						case DOIP_PLT_UDP|0x4003:    /* DoIP power mode check request */
							handlePowerModeCheckReq(sockNr, payloadLength, rxBuffer);
							break;

						case DOIP_PLT_TCP|0x4003:
							// @req SWS_DoIP_00090
							createAndSendNack(sockNr, DOIP_E_INVALID_PAYLOAD_LENGTH);
							break;

						case DOIP_PLT_UDP|0x8001:	/* Diagnostic messages is not to be supported over UDP */
						case DOIP_PLT_TCP|0x8001:	// Diagnostic message
							handleDiagnosticMessage(sockNr, payloadLength, rxBuffer);
							break;

						default:
							createAndSendNack(sockNr, DOIP_E_UNKNOWN_PAYLOAD_TYPE);
							break;
						}
```

> [!NOTE]
> **`[CODEBASE REALITY trong repo as]`:** Trong cấu hình demo [`SoAd_Cfg.c: L28-L85`](../../as/com/as.application/common/config/SoAd_Cfg.c#L28-L85), `SocketId = 0` dành cho DoIP được gắn `SocketLocalPort = 8989`, `SOAD_SOCKET_PROT_UDP` (kết nối với Tester SA `0xbeef`, Target TA `0xfeed`, Activation Number `0xda`) thay vì TCP/UDP Port chuẩn `13400` của ISO 13400-2, nhằm thuận tiện kiểm thử nhanh trên host bằng script `pyas/doip.py`. Tuy nhiên, hàm `DoIp_HandleRxInternal()` vẫn cho phép đi qua cả `DOIP_PLT_UDP|0x8001` và `DOIP_PLT_TCP|0x8001` (`DoIP.c: L1187-L1190`).

### 3.2 Chu Trình Bắt Tay Routing Activation & Chẩn Đoán UDS

Khi Diagnostic Tester cắm cáp Ethernet vào xe:

```mermaid
sequenceDiagram
    autonumber
    participant Tester as Diagnostic Tester (Máy tính chẩn đoán)
    participant DoIP as DoIP Gateway (as/communication/DoIP/DoIP.c)
    participant DCM as BSW DCM (Dcm.c)

    Note over Tester,DoIP: Giai đoạn 1: Khám phá xe (UDP Port 13400)
    Tester->>DoIP: UDP Broadcast: Vehicle Identification Request (0x0001)
    DoIP-->>Tester: UDP Unicast: Vehicle Announcement (0x0004)<br>[VIN: 17 bytes, Logical Address: 0x1000, EID: MAC]

    Note over Tester,DoIP: Giai đoạn 2: Thiết lập kết nối tin cậy (TCP Port 13400)
    Tester->>DoIP: TCP SYN -> SYN-ACK -> ACK (Kết nối thành công)
    Note over DoIP: Khởi tạo timer: Initial Inactivity Timer (2000ms)

    Note over Tester,DoIP: Giai đoạn 3: Bắt tay Kích hoạt định tuyến (Routing Activation)
    Tester->>DoIP: DoIP 0x0005: Routing Activation Request<br>[SA: 0x0E00 (Tester), Activation Type: 0x00 (Default)]
    Note over DoIP: Kiểm tra SA trong bảng hợp lệ & quyền truy cập
    DoIP-->>Tester: DoIP 0x0006: Routing Activation Response<br>[Tester SA: 0x0E00, Gateway LA: 0x1000, Response Code: 0x10 (Success)]

    Note over Tester,DCM: Giai đoạn 4: Truyền thông UDS qua IP (Diagnostic Message)
    Tester->>DoIP: DoIP 0x8001: Diagnostic Message<br>[SA: 0x0E00, TA: 0x1000, UDS Payload: 0x22 F1 90 (Read VIN)]
    DoIP->>DCM: PduR_SoAdTpProvideRxBuffer -> memcpy -> PduR_SoAdTpRxIndication(OK)
    DoIP-->>Tester: DoIP 0x8002: Diagnostic Message Positive ACK
    DCM-->>DoIP: PduR_DcmTransmit -> SoAdTp_Transmit -> DoIp_HandleTpTransmit
    DoIP-->>Tester: DoIP 0x8001: Diagnostic Response<br>[SA: 0x1000, TA: 0x0E00, Payload: 0x62 F1 90 VIN_Bytes]
```

### 3.3 Chi Tiết Xử Lý Mã NACK Trong `DoIP.c`

Trích dẫn từ [`DoIP.c: L49-L63`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L49-L63) và logic kiểm tra tại [`DoIP.c: L1134-L1207`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L1134-L1207):
Nếu Tester gửi sai format hoặc địa chỉ logic không tồn tại, Gateway lập tức phản hồi NACK:
* `DOIP_E_INCORRECT_PATTERN_FORMAT (0x00)`: Byte đảo `~rxBuffer[1]` không khớp với `rxBuffer[0]` (`L1134`, `L1205`).
* `DOIP_E_UNKNOWN_PAYLOAD_TYPE (0x01)`: Payload Type không nằm trong các nhánh `case` (`L1193`).
* `DOIP_E_MESSAGE_TO_LARGE (0x02)`: `(payloadLength + 8) > SOAD_RX_BUFFER_SIZE` (`L1143`, `L1202`).
* `DOIP_E_DIAG_INVALID_SA (0x02)`: Địa chỉ Source Address của Tester không khớp `connectionStatus[i].sa` (`L1111`).
* `DOIP_E_DIAG_UNKNOWN_TA (0x03)`: Target Address không tìm thấy trong `SoAd_DoIpTargetAddresses[]` (`L1108`).

### 3.4 Chuỗi Gọi Hàm Function-Call-Function Hai Chiều Toàn Trình: DoIP Rx/Tx + UDS (`SoAd` $\leftrightarrow$ `DoIP` $\leftrightarrow$ `PduR` $\leftrightarrow$ `Dcm`)

1. **Cấu hình Socket & Routing DoIP trong [`SoAd_Cfg.c: L26-L91`](../../as/com/as.application/common/config/SoAd_Cfg.c#L26-L91):**

```c
static const SoAd_SocketConnectionType SoAd_SocketConnection [SOAD_SOCKET_COUNT] =
{
	{	/* for DCM */
		.SocketId = 0,
		.SocketLocalIpAddress = NULL,
		.SocketLocalPort = 8989,
		.SocketProtocol = SOAD_SOCKET_PROT_UDP,
		.AutosarConnectorType = SOAD_AUTOSAR_CONNECTOR_DOIP,
	},
```

```c
static const DoIp_TargetAddressConfigType SoAd_DoIpTargetAddresses[DOIP_TARGET_COUNT]=
{
	{
		.addressValue=0xfeed,  /* this 16 bit ta */
		.txPdu=SOADTP_ID_SOAD_TX,
		.rxPdu=PDUR_ID_SOAD_RX
	},
};
```

2. **Chiều Nhận UDS Request trong `handleDiagnosticMessage()` ([`DoIP.c: L1082-L1099`](../../as/com/as.infrastructure/communication/DoIP/DoIP.c#L1082-L1099)):**

```c
		lookupResult = lookupSaTa(connectionIndex, sa, ta, &targetIndex);
		if (lookupResult == LOOKUP_SA_TA_OK) {
			// Send diagnostic message to PduR
			result = PduR_SoAdTpProvideRxBuffer(SoAd_Config.DoIpTargetAddresses[targetIndex].rxPdu,diagnosticMessageLength,&pduInfo);
			if (result == BUFREQ_OK) {

				pduInfo->SduLength = diagnosticMessageLength;
				associateTargetWithConnectionIndex(targetIndex, connectionIndex);

				/* Let pdur copy received data */
				memcpy(pduInfo->SduDataPtr, &rxBuffer[12], diagnosticMessageLength);

				/* Finished reception */
				(void)PduR_SoAdTpRxIndication(SoAd_Config.DoIpTargetAddresses[targetIndex].rxPdu, NTFRSLT_OK);

				// Send diagnostic message positive ack
				createAndSendDiagnosticAck(sockNr, sa, ta);
			}
```

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│     TỔNG QUAN ZOOM-OUT: UDS OVER DOIP (Socket <-> SoAd <-> DoIP <-> PduR <-> Dcm)                │
├──────────────────────────────────┬───────────────────────────────────────────────────────────────┤
│ TASK / CONTEXT (CALL #)          │ FLOW TỔNG QUAN & CHUYỂN ĐỔI DỮ LIỆU                           │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ SchM_BswService (10ms, Call #1)  │ SCHM_MAINFUNCTION_SOAD() (SchM.c: L539) -> SoAd_MainFunction()│
│   [GĐ1: DoIP Rx 0x8001 -> Dcm]   │   ├─► scanSockets() -> DoIp_HandleUdpRx / DoIp_HandleTcpRx()  │
│                                  │   ├─► handleDiagnosticMessage() -> PduR_SoAdTpProvideRxBuffer │
│                                  │   ├─► memcpy(&rxBuffer[12]) -> PduR_SoAdTpRxIndication()      │
│                                  │   └─► createAndSendDiagnosticAck(0x8002) -> SoAd_BufferFree() │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ SchM_BswService (10ms, Call #2)  │ SCHM_MAINFUNCTION_DCM() (SchM.c: L526) -> Dcm_MainFunction()  │
│   [GĐ2: Dcm Tx -> DoIP 0x8001]   │   ├─► PduR_DcmTransmit() -> SoAdTp_Transmit()                 │
│                                  │   ├─► DoIp_HandleTpTransmit() -> ghép 12B Header + ProvideTx  │
│                                  │   └─► SoAd_SendIpMessage() -> BufferFree -> TxConfirmation ✔  │
└──────────────────────────────────┴───────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi gọi hàm Function-Call-Function hoàn chỉnh khi một gói tin chẩn đoán UDS over DoIP được tiếp nhận từ Socket IP, xử lý qua PduR/Dcm và phát phản hồi ngược ra mạng, được đối chiếu chi tiết theo từng Target Build:

```
====================================================================================================
AUTOSAR ETHSTACK / DOIP DIAGNOSTIC TWO-WAY EXECUTION CHAIN
Phạm vi: Socket (LwIP / BSD) <-> SoAd_MainFunction <-> DoIP <-> PduR <-> Dcm
Target A: BOARD="posix" / Windows vECU (BSD Socket Bsd.h) | Target B: Embedded LwIP (SoAd_LWIP.c)
====================================================================================================
```

**Giai đoạn 1: Nhận khung DoIP `0x8001` từ Socket & Bàn giao UDS Payload lên PduR/Dcm**

```
─── [CONTEXT: TASK(SchM_BswService) — Chu kỳ 10ms (SchM.c: L539), Call #1: SoAd_MainFunction()] ───

SoAd_MainFunction() -> scanSockets() [SoAd.c: L577-L598]
  │ ▼ (Socket đang ở SOCKET_UDP_READY hoặc SOCKET_TCP_READY -> socketUdpRead / socketTcpRead)
──► Gọi: DoIp_HandleUdpRx(sockNr) / DoIp_HandleTcpRx(sockNr) [DoIP.c: L1217-L1225]
    │
    ▼
──► Gọi: DoIp_HandleRxInternal(sockNr, isUDP) [DoIP.c: L1122-L1215]
    - Nhiệm vụ: Xin buffer tạm SoAd_BufferGet(SOAD_RX_BUFFER_SIZE, &rxBuffer), peek 8 byte DoIP Header, kiểm tra Version (1 hoặc 2) & Inverse Version, giải mã PayloadType (0x8001).
    │
    ▼
──► Gọi: handleDiagnosticMessage(sockNr, payloadLength, rxBuffer) [DoIP.c: L1057-L1119]
    - Biến đổi RAM: Tách SA (rxBuffer[8..9]), TA (rxBuffer[10..11]), độ dài UDS = payloadLength - 4; tra cứu lookupSaTa().
    │
    ▼
──► Gọi: PduR_SoAdTpProvideRxBuffer(SoAd_Config.DoIpTargetAddresses[targetIndex].rxPdu,diagnosticMessageLength,&pduInfo) [DoIP.c: L1085 -> PduR_SoAd.c: L25-L27]
    - Nhiệm vụ: PduR gọi `PduR_ARC_ProvideRxBuffer` (`PduR_Logic.c: L366`) -> `PduR_ARC_RouteProvideRxBuffer` (`PduR_Routing.c: L196`) -> **`Dcm_ProvideRxBuffer(destination->DestPduId, TpSduLength, PduInfoPtr)`** cấp con trỏ Dcm Rx Buffer (lưu ý: `PduR_SoAdTpStartOfReception` tại `PduR_SoAd.c: L61-L63` chỉ là stub `return 0;`).
◄── Trả về (Return): BUFREQ_OK kèm *pduInfo trỏ tới vùng RAM nhận của Dcm.

    [Caller xử lý — DoIP.c: L1088-L1092]: Ghi `pduInfo->SduLength = diagnosticMessageLength;`, gọi `associateTargetWithConnectionIndex(targetIndex, connectionIndex);`,
    và `memcpy(pduInfo->SduDataPtr, &rxBuffer[12], diagnosticMessageLength);` để nạp UDS Request vào buffer Dcm.
    │
    ▼
──► Gọi: PduR_SoAdTpRxIndication(SoAd_Config.DoIpTargetAddresses[targetIndex].rxPdu, NTFRSLT_OK) [DoIP.c: L1095 -> PduR_SoAd.c: L29-L31]
    - Nhiệm vụ: PduR gọi `PduR_ARC_TpRxIndication` (`PduR_Logic.c: L228`) -> `PduR_ARC_RouteRxIndication` (`PduR_Routing.c: L118`) -> **`Dcm_RxIndication(destination->DestPduId, *PduInfo->SduDataPtr)`** báo Dcm xử lý dịch vụ UDS bên trong `Dcm_MainFunction()`.
◄── Trả về (Return): void.
    │
    ▼
──► Gọi: createAndSendDiagnosticAck(sockNr, sa, ta) [DoIP.c: L1098]
    - Nhiệm vụ: Đóng gói DoIP Header PayloadType 0x8002 (Positive ACK) gửi qua SoAd_SendIpMessage() trả Tester.
◄── Trả về (Return): void.

◄── Trả về (Return): void (từ handleDiagnosticMessage).
    │
    ▼
──► Gọi: SoAd_BufferFree(rxBuffer) [DoIP.c: L1210]

◄── Trả về (Return): void (từ DoIp_HandleRxInternal).

[Unwind Call Stack] -> Thu hồi rxBuffer tạm và quay lại vòng quét socket kế tiếp.
```

**Giai đoạn 2: Phản hồi UDS Response từ Dcm $\rightarrow$ PduR $\rightarrow$ SoAd $\rightarrow$ DoIP Tx**

```
─── [CONTEXT: TASK(SchM_BswService) — Chu kỳ 10ms (SchM.c: L526), Call #2: Dcm_MainFunction() Tx] ───

Dcm_MainFunction() -> PduR_DcmTransmit(TxPduId, &DcmTxPduInfo)
  │ ▼ (PduR định tuyến TxPduId = SOADTP_ID_SOAD_TX)
──► Gọi: SoAdTp_Transmit(SoAdSrcPduId, SoAdSrcPduInfoPtr) [SoAd.c: L788-L855]
    - Nhiệm vụ: Kiểm tra DestinationSocketRef->AutosarConnectorType == SOAD_AUTOSAR_CONNECTOR_DOIP [L839].
    │
    ▼
──► Gọi: DoIp_HandleTpTransmit(SoAdSrcPduId, SoAdSrcPduInfoPtr) [DoIP.c: L1228-L1315]
    - Nhiệm vụ: Tìm targetIndex khớp txPdu [L1241], cấp phát buffer SoAd_BufferGet(txPduInfo.SduLength, &txPduInfo.SduDataPtr) [L1262] (SduLength + 12).
    - Biến đổi RAM: Ghi 12 byte DoIP Header vào txPduInfo.SduDataPtr[0..11] (`[0x02, 0xFD, 0x80, 0x01, len(4B), sa(2B), ta(2B)]`).
    │
    ▼
──► Gọi: PduR_SoAdTpProvideTxBuffer(SoAd_Config.PduRoute[SoAdSrcPduId].SourcePduId, &txPayloadPduInfo, 0) [DoIP.c: L1288-L1289 -> PduR_SoAd.c: L33-L36]
    - Nhiệm vụ: `SourcePduId` mang giá trị `PDUR_ID_SOAD_TX` (`SoAd_Cfg.c: L90`); PduR gọi `PduR_Routing.c: L216` **`Dcm_ProvideTxBuffer(route->SrcPduId, PduInfoPtr, TpSduLength)`** để lấy con trỏ buffer chứa UDS Response từ Dcm.
◄── Trả về (Return): BUFREQ_OK kèm *txPayloadPduInfo.

    [Caller xử lý — DoIP.c: L1293]: `memcpy(&txPduInfo.SduDataPtr[12],txPayloadPduInfo->SduDataPtr,SoAdSrcPduInfoPtr->SduLength);`.
    │
    ▼
──► Gọi: SoAd_SendIpMessage(socketNr, txPduInfo.SduDataPtr, txPduInfo.SduLength) [DoIP.c: L1296]
    - Nhiệm vụ: Đẩy gói DoIP+UDS hoàn chỉnh xuống socket TCP/UDP.
◄── Trả về (Return): bytesSent (số byte truyền thành công).
    │
    ▼
──► Gọi: SoAd_BufferFree(txPduInfo.SduDataPtr) [DoIP.c: L1299]
    - Nhiệm vụ: Giải phóng txPduInfo.SduDataPtr sau khi đẩy xong xuống socket.
◄── Trả về (Return): void.
    │
    ▼
──► Gọi: PduR_SoAdTpTxConfirmation(SoAd_Config.PduRoute[SoAdSrcPduId].SourcePduId, NTFRSLT_OK) [DoIP.c: L1300 -> PduR_SoAd.c: L38-L41]
    - Vòng lặp xác nhận (Confirmation Loop): Khi `bytesSent == txPduInfo.SduLength` (`DoIP.c: L1298`), PduR gọi `Dcm_TxConfirmation(route->SrcPduId, result)` (`PduR_Routing.c: L151`) báo Dcm giải phóng Tx buffer.
◄── Trả về (Return): void.

◄── Trả về (Return): E_OK (hoặc E_NOT_OK nếu thiếu buffer / sai Target).

◄── Trả về (Return): Std_ReturnType (về PduR / Dcm).
```

| Tầng | Target A (`BOARD="posix"` / Win32 vECU) | Target B (MCU Embedded dùng LwIP / AUTOSAR Standard) |
| :--- | :--- | :--- |
| **Socket I/O (`SoAd_SendIpMessage` / `RecvIpMessage`)** | Gọi BSD Socket API của hệ điều hành host (`sendto`, `recvfrom`, `send`, `recv` qua `Bsd.h`) | Gọi API ngăn xếp nhẹ LwIP (`lwip_send`, `lwip_recv` trong `SoAd_LWIP.c`) hoặc AUTOSAR chuẩn `TcpIp` $\rightarrow$ `EthIf` $\rightarrow$ `Eth` |
| **Transport & Port cấu hình** | Mặc định trong [`SoAd_Cfg.c: L31-L32`](../../as/com/as.application/common/config/SoAd_Cfg.c#L31-L32) dùng UDP port `8989` cho Demo/CI | Trên ECU xe thật (ISO 13400-2): UDP Port `13400` cho Discovery & TCP Port `13400` cho Chẩn đoán + Flash |

#### 💡 Tổng Hợp Bản Chất Chu Trình Chẩn Đoán UDS Over DoIP (`Socket` $\leftrightarrow$ `SoAd` $\leftrightarrow$ `DoIP` $\leftrightarrow$ `Dcm`)

> **🎯 Một câu chốt bản chất:** Để giữ nguyên toàn bộ lõi xử lý chẩn đoán `Dcm` khi chuyển từ CAN sang Ethernet, bộ đôi **`SoAd` trừu tượng hóa socket TCP/UDP và `DoIP` bóc/ghép 12-byte DoIP Header** để chỉ bàn giao phần UDS Payload thuần qua `PduR` vào `Dcm`, kèm xác nhận 2 tầng (`0x8002` trên IP và `TxConfirmation` về `Dcm`).

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Tái sử dụng lõi `Dcm` đa phương tiện truyền (chủ đạo):** `Dcm` chỉ hiểu PduR/UDS thuần, không thể tự mở socket hay phân tích gói IP $\Rightarrow$ phải đặt `DoIP` ở giữa để bóc/ghép 12-byte Header và chỉ giao UDS Payload thuần qua `PduR` vào `Dcm`.<br>• **Độc lập ngăn xếp mạng:** Cần che giấu sự khác biệt giữa BSD Socket (PC/QEMU) và LwIP/`TcpIp` (MCU thật) $\Rightarrow$ tách tầng `SoAd` trừu tượng hóa socket bên dưới `DoIP`. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Nhận socket & bóc Header (`SoAd` $\rightarrow$ `DoIP`):** `SoAd` lấy `rxBuffer` qua `SoAd_BufferGet()`, nhận gói IP rồi đưa cho `DoIP` kiểm tra 12-byte Header (`0x02 0xFD 0x8001 ... SA/TA`) và bảng `targetConnectionMap[]`.<br>• **Chặng 2 — Bàn giao cho `Dcm` (`PduR_SoAdTpRxIndication`):** `DoIP` chép UDS Payload sạch vào `Buffer1` của `Dcm`, gửi ngay gói `0x8002` (DoIP Diagnostic ACK) báo Tester đã nhận gói IP hợp lệ, rồi gọi `SoAd_BufferFree()`.<br>• **Chặng 3 — Phát phản hồi & giải phóng (`Dcm` $\rightarrow$ `SoAd_SendIpMessage`):** `Dcm` trả lời UDS qua `Buffer2`, `DoIP` bọc lại 12-byte Header; chỉ sau khi `SoAd_SendIpMessage()` đẩy đủ `bytesSent` xuống socket, `DoIP` mới gọi `PduR_SoAdTpTxConfirmation()` để `Dcm` giải phóng Tx Buffer. |
| **3. Lợi ích đạt được** | • **Dùng chung 100% logic `Dcm`:** Các dịch vụ `0x10`, `0x22`, `0x19`, `0x14` chạy giống hệt nhau dù Tester cắm qua CAN (`CanTp`) hay Ethernet (`DoIP`).<br>• **Phân tách rõ lớp vận chuyển vs nghiệp vụ:** Tách bạch ACK tầng Transport (`0x8002`) khỏi Positive Response nghiệp vụ UDS (`0x50`/`0x59` trong gói `0x8001`). |

---

## 4. Kiến Trúc Hướng Dịch Vụ SOME/IP & Module Service Discovery (SD)

### 4.1 SOME/IP Header Chuẩn 16 Bytes

Khác với CAN/LIN là truyền thông dạng tín hiệu tĩnh (Signal-oriented), SOME/IP là giao thức hướng dịch vụ (**Service-Oriented Architecture - SOA**). Mọi bản tin SOME/IP đều bắt đầu bằng Header 16-byte:

```c
typedef struct {
    uint16  service_id;        /* ID của dịch vụ, ví dụ: 0x1234 (Camera Service) */
    uint16  method_or_event_id;/* ID của phương thức/sự kiện, ví dụ: 0x0001 (GetFrame) */
    uint32  length;            /* Chiều dài dữ liệu từ ClientID đến hết Payload */
    uint16  client_id;         /* ID của Client phát lệnh */
    uint16  session_id;        /* Mã phiên tuần tự để chống lặp gói (Replay attack) */
    uint8   protocol_version;  /* Mặc định: 0x01 */
    uint8   interface_version; /* Phiên bản giao diện IDL: 0x01 */
    uint8   message_type;      /* Kiểu bản tin (Request, Response, Notification) */
    uint8   return_code;       /* 0x00 = E_OK, 0x01 = E_NOT_OK, v.v. */
} SomeIp_HeaderType;
```

**Các kiểu bản tin (`message_type`):**
* `0x00 (REQUEST)`: Client gọi phương thức, yêu cầu Server trả lời.
* `0x01 (REQUEST_NO_RETURN)`: Fire-and-Forget, Client gửi lệnh và không cần chờ phản hồi.
* `0x02 (NOTIFICATION)`: Event được Server phát ra khi có sự kiện (Publish/Subscribe).
* `0x80 (RESPONSE)`: Server phản hồi kết quả cho bản tin REQUEST.
* `0x81 (ERROR)`: Server báo lỗi phương thức thất bại.

---

### 4.2 Cơ Chế Service Discovery (`SD.c`)

Trong một chiếc xe điện thông minh có 50–100 ECU kết nối mạng Ethernet, nếu cấu hình cứng (hard-code) địa chỉ IP của từng dịch vụ vào từng ECU thì việc nâng cấp phần mềm sẽ cực kỳ dễ vỡ.  
Module **`SD`** ([`as/com/as.infrastructure/communication/SD/SD.c`](../../as/com/as.infrastructure/communication/SD/SD.c)) giải quyết bài toán này bằng cơ chế động:

```mermaid
graph LR
    subgraph "Chu Trình Phát Hiện Dịch Vụ Động (Dynamic Discovery)"
        A["1. Client Khởi Động"] -->|Bắn UDP Multicast: FindService| B["Multicast 224.244.224.245:30490<br>(SoAd_Cfg.c: L46-L47)"]
        B --> C["2. Server Nhận Được Yêu Cầu"]
        C -->|Bắn UDP: OfferService<br>Option IPv4 Endpoint Port 30509| D["3. Client Lưu Vào Bảng Endpoint"]
        D -->|Bắn UDP Unicast/Multicast: SubscribeEventgroup| E["4. Nhận SubscribeEventgroupAck"]
    end
```

Trích dẫn nguyên văn logic tạo SD Entry trong [`SD_Entries.c: L34-L77`](../../as/com/as.infrastructure/communication/SD/SD_Entries.c#L34-L77) (theo chuẩn `@req SWS_SD_0296`, `@req SWS_SD_0297`) và cấu hình Multicast thực tế trong [`SoAd_Cfg.c: L36-L54`](../../as/com/as.application/common/config/SoAd_Cfg.c#L36-L54):

```c
	{	/* for SD UNICAST */
		.SocketId = 1,
		.SocketLocalIpAddress = NULL,
		.SocketLocalPort = 30509,
		.SocketProtocol = SOAD_SOCKET_PROT_UDP,
		.AutosarConnectorType = SOAD_AUTOSAR_CONNECTOR_PDUR,
		.PduProvideBufferEnable = FALSE,
	},
	{	/* for SD MULTICAST */
		.SocketId = 2,
		.SocketLocalIpAddress = "224.244.224.245",
		.SocketLocalPort = 30490,
		.SocketProtocol = SOAD_SOCKET_PROT_UDP,
		.AutosarConnectorType = SOAD_AUTOSAR_CONNECTOR_PDUR,
		.PduProvideBufferEnable = FALSE,

		.SocketRemoteIpAddress = "224.244.224.245",
		.SocketRemotePort = 30490,
	},
```

```c
    case SD_FIND_SERVICE:
        /** @req SWS_SD_0296 */
        /** @req SWS_SD_0240 */
        entry.Type = 0x00;
        /** @req SWS_SD_0504 */
        /** @req SWS_SD_0298 */
        /** @req SWS_SD_0506. Validation check guarantees not 0 value. */
        entry.TTL = client->ClientServiceCfg->TimerRef->TTL;
```

Một thông điệp SD Message bao gồm 2 mảng chính:
1. **Entries Array:** Chứa các yêu cầu/lời mời dịch vụ (`0x00` `FindService`, `0x01` `OfferService` / `StopOfferService` khi `TTL = 0`, `0x06` `SubscribeEventgroup`, `0x07` `SubscribeEventgroupAck`).
2. **Options Array:** Chứa thuộc tính kết nối mạng đính kèm (`Type 0x04` IPv4-Endpoint Option mang IPv4 4 byte + Protocol TCP/UDP + Port 2 byte).

---

## 5. Mô Phỏng Virtual ECU (vECU Type 3) & Tích Hợp Vector XL Driver API

Trong các dự án lớn tại VinFast, Bosch hay HCLTech (tham chiếu Link 3 JD), kỹ sư không phải lúc nào cũng có sẵn hộp ECU phần cứng trên bàn. Họ sử dụng giải pháp **vECU (Virtual ECU)** để chạy toàn bộ mã nguồn BSW và Application trên máy tính xách tay:

### 5.1 Giải Phẫu vECU Trong Mã Nguồn [`as/virtual`](../../as/com/as.virtual)

Trong thư mục [`as/com/as.virtual/source/`](../../as/com/as.virtual/source/):
1. **`vEcu.cpp` ([`as/com/as.virtual/source/vEcu.cpp`](../../as/com/as.virtual/source/vEcu.cpp)):**  
   * Đóng vai trò là Runtime Engine ảo hóa.
   * Khởi tạo luồng OS mô phỏng (POSIX threads / Windows threads), nạp file nhị phân AUTOSAR hoặc biên dịch BSW thành thư viện `.dll` / `.so`.
2. **`xlLoadlib.cpp` ([`as/com/as.virtual/source/xlLoadlib.cpp`](../../as/com/as.virtual/source/xlLoadlib.cpp)):**  
   * **Cực kỳ đắt giá cho phỏng vấn:** Tệp này liên kết động trực tiếp với **Vector XL Driver Library (`vxlapi.dll`)** của hãng Vector Informatik!
   * Trích dẫn nguyên văn từ [`xlLoadlib.cpp: L30, L35, L42, L68`](../../as/com/as.virtual/source/xlLoadlib.cpp#L30-L68):
     ```cpp
  XLGETAPPLCONFIG                xlGetApplConfig = NULL;
  XLOPENPORT                     xlOpenPort = NULL;
  XLRECEIVE                      xlReceive = NULL;                        
  XLCANTRANSMIT                  xlCanTransmit = NULL;
     ```
   * **Ý nghĩa thực chiến:** Cho phép mã nguồn BSW của `as` giao tiếp trực tiếp với card mạng thật của Vector (như Vector VN1610, VN1630, CANcaseXL, hoặc bus ảo **Vector CANoe Virtual CAN Bus**) mà không cần bất kỳ phần cứng trung gian nào!

---

## 6. Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về Automotive Ethernet, SOME/IP & DoIP (Góc Nhìn Senior VN Hỏi Dân Linux / Socket Chuyển Sang)

> **Bối cảnh buổi phỏng vấn:** Bạn đã quen lập trình mạng TCP/UDP socket trên Linux hoặc LwIP trên RTOS. Khi bước vào mảng Gateway / ADAS / Automotive Ethernet dùng AUTOSAR, anh Senior sẽ hỏi xoay quanh lý do tồn tại của các chuẩn vật lý trên xe, lớp chuyển đổi `SoAd`, giao thức **SOME/IP** và chẩn đoán **DoIP**.

---

### Vòng 1: Hạ Tầng Ethernet Ô Tô & Lớp Cầu Nối `SoAd`

**Câu 1 (Senior hỏi):** *"Dây mạng LAN văn phòng (100BASE-TX) cần 4 hoặc 8 sợi đồng, đầu RJ45 to đùng. Lên xe ô tô dùng **100BASE-T1** chỉ còn đúng 2 sợi xoắn mà vẫn chạy 100 Mbps song công (Full-Duplex) — vì sao trên xe phải đổi chuẩn vật lý như vậy?"*
* **Gợi ý trả lời ghi điểm:**
  * Trên xe, **trọng lượng bó dây, không gian đi dây và chống nhiễu điện từ (EMC)** là bài toán sống còn. Dùng 1 cặp dây xoắn duy nhất (Single Twisted Pair) không vỏ bọc cồng kềnh giúp giảm mạnh chi phí và khối lượng dây toàn xe.
  * Để truyền nhận hai chiều đồng thời trên cùng 2 sợi dây, bộ thu phát vật lý (PHY) ô tô dùng kỹ thuật triệt tiêu tiếng vọng (*Echo Cancellation*) và điều chế tín hiệu đa mức (*PAM3*), vừa giữ tốc độ 100 Mbps vừa giảm bức xạ nhiễu điện từ sang các cảm biến xung quanh.

**Câu 2 (Senior hỏi):** *"Làm Linux hay LwIP trên RTOS, anh mở socket TCP/UDP rồi `send`/`recv` thẳng theo `IP:Port` là xong. Sao trong AUTOSAR Classic lại đẻ thêm tầng **Socket Adaptor (`SoAd`)** nằm giữa `PduR` và `TcpIp` làm gì cho rườm rà?"*
* **Gợi ý trả lời ghi điểm:**
  * Toàn bộ các tầng trên của AUTOSAR Classic (`Com`, `Dcm`, `PduR`) đều được thiết kế theo tư duy **PDU ID tĩnh** (một con số cố định từ lúc biên dịch) chứ không biết khái niệm địa chỉ IP, Port hay Socket là gì.
  * `SoAd` chính là "phiên dịch viên" đứng giữa: nó giữ hai bảng ánh xạ cấu hình tĩnh (`SoAd_PduRoute` cho chiều phát và `SoAd_SocketRoute` cho chiều nhận) để đổi một `PduId` thành cặp `SocketId` (`IP:Port` TCP/UDP) tương ứng và ngược lại. Nhờ vậy tầng trên (`Dcm`, `PduR`) vẫn chạy y hệt như trên CAN mà không phải viết lại khi đổi sang Ethernet.

---

### Vòng 2: SOME/IP, DoIP & Đồng Bộ Thời Gian Trên Xe

**Câu 3 (Senior hỏi):** *"Làm backend hoặc Embedded Linux hay dùng gRPC, MQTT hoặc tự đóng struct gửi qua TCP/UDP. Tại sao trên mạng Ethernet ô tô người ta lại dùng **SOME/IP**?"*
* **Gợi ý trả lời ghi điểm:**
  * Struct C thuần khó mở rộng khi khác kiến trúc CPU/endian giữa nhiều ECU của các hãng khác nhau; còn HTTP/JSON hay gRPC lại quá nặng cho các vi điều khiển tài nguyên hạn chế.
  * **SOME/IP** vừa nhẹ (header 16 byte, đóng gói nhị phân), vừa có sẵn mô hình hướng dịch vụ (*Request/Response* và *Publish/Subscribe* qua UDP Multicast), lại đi kèm cơ chế tự tìm dịch vụ (**SOME/IP-SD**) giúp các ECU mới khởi động tự phát bản tin `OfferService` / `FindService` để kết nối mà không cần sửa code.

**Câu 4 (Senior hỏi):** *"Chẩn đoán UDS qua CAN (`CanTp`) chạy mấy chục năm nay vẫn ổn, sao sang xe đời mới phải chuyển sang **DoIP (Diagnostics over IP)** qua cổng Ethernet?"*
* **Gợi ý trả lời ghi điểm:**
  * Băng thông CAN truyền thống (~500 kbps) và khung 8 byte quá chậm khi nạp phần mềm (Flashing) cho các hộp ADAS hoặc buồng lái hiện đại nặng tới vài trăm MB – vài GB; nạp qua CAN có thể mất hàng tiếng đồng hồ.
  * **DoIP** giữ nguyên bộ lệnh nghiệp vụ UDS phía trên nhưng thay đường ống bên dưới bằng TCP/IP trên Ethernet 100 Mbps/1 Gbps, rút ngắn thời gian nạp firmware xuống còn vài phút. Ngoài ra DoIP còn hỗ trợ cập nhật từ xa (OTA) thuận tiện qua Gateway trung tâm.

**Câu 5 (Senior hỏi):** *"Trong quy trình bắt tay DoIP, sau khi máy chẩn đoán và ECU đã mở kết nối TCP 3 bước thành công rồi, tại sao máy chẩn đoán chưa gửi thẳng lệnh UDS được mà còn phải gửi thêm gói **Routing Activation (`0x0005`)**?"*
* **Gợi ý trả lời ghi điểm:**
  * TCP chỉ xác lập đường truyền mức mạng, chưa xác thực ai đang kết nối vào cổng chẩn đoán và có quyền đi sâu vào mạng nội bộ xe hay không.
  * Gói **Routing Activation (`0x0005`)** mang theo địa chỉ logic nguồn (*Source Address*) của máy chẩn đoán hợp lệ. Chỉ khi Gateway/ECU kiểm tra hợp lệ và trả về **`0x0006`** (*Routing Activation Response — Success*) thì cầu nối định tuyến tới tầng `Dcm` mới được mở thông.

---

### Vòng 3: Bẫy Thực Chiến Khi Tích Hợp Mạng Ethernet Ô Tô

**Câu 6 (Senior hỏi):** *"Trên xe ADAS có 4 camera và 1 radar cùng gửi dữ liệu về hộp xử lý trung tâm qua Ethernet. Nếu 4 camera chỉ gửi frame ảnh mà không đồng bộ đồng hồ, điều gì xảy ra và AUTOSAR giải quyết bằng cơ chế gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Khi xe chạy 100 km/h, chỉ cần đồng hồ giữa camera trước và radar lệch nhau 20–30ms thì vị trí vật cản ghép từ hai cảm biến sẽ bị lệch hàng mét, gây phanh nhầm hoặc nhận diện sai.
  * AUTOSAR Ethernet dùng chuẩn đồng bộ thời gian chính xác cao **gPTP (IEEE 802.1AS)** thông qua module **`EthTSyn`** (phối hợp với `StbM` — Synchronized Time-Base Manager) để giữ sai số đồng hồ giữa các ECU xuống mức dưới micro-giây.

**Câu 7 (Senior hỏi):** *"Ở Linux mình hay dùng `wireshark` hoặc `tcpdump` bắt gói tin debug socket. Nếu một ngày nhận task tích hợp `DoIP` / `SOME/IP` trên AUTOSAR mà kết nối bị rớt hoặc không nhận được gói tin, em debug theo thứ tự nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Kiểm tra từ dưới lên bằng Wireshark/tạp chí mạng kết hợp log BSW:
    1. **Lớp Link/IP:** Kiểm tra PHY đã lên link chưa, VLAN ID và địa chỉ IP/Subnet Mask có khớp cấu hình không.
    2. **Lớp Transport & `SoAd`:** Kiểm tra TCP handshake / UDP port có mở đúng, và bảng `SoAd_SocketRoute` / `SoAd_PduRoute` có map đúng `PduId` sang `SocketId` không.
    3. **Lớp Giao thức:** Với DoIP kiểm tra xem đã qua bước `Routing Activation` (`0x0005` -> `0x0006`) chưa; với SOME/IP kiểm tra gói `OfferService` / `SubscribeEventgroup` trên Multicast xem có bị firewall/switch chặn hay lệch `Service ID` / `Instance ID`.

---

### Vòng 4: Góc Nhìn Mở Rộng — VLAN, Giao Thức Truyền Tải & Vòng Đời Kết Nối

**Câu 8 (Senior hỏi):** *"Trên xe chỉ có một hạ tầng dây Ethernet chạy chung cho cả Camera ADAS, âm thanh giải trí và chẩn đoán DoIP. Làm sao để luồng giải trí hay gói tin rác không làm nghẽn hoặc đọc trộm được dữ liệu của Camera và Chẩn đoán?"*
* **Gợi ý trả lời ghi điểm:**
  * Dùng **VLAN (IEEE 802.1Q)** kết hợp **Automotive Ethernet Switch** có QoS (ưu tiên lưu lượng): các luồng dữ liệu được gắn thẻ VLAN ID riêng biệt để tách logic thành các mạng con cô lập (ví dụ VLAN chẩn đoán tách riêng khỏi VLAN cảm biến), và Switch ưu tiên đẩy gói điều khiển/thời gian thực đi trước gói giải trí.

**Câu 9 (Senior hỏi):** *"Trong SOME/IP, khi nào mình nên cấu hình chạy trên **UDP** và khi nào bắt buộc phải chọn **TCP**?"*
* **Gợi ý trả lời ghi điểm:**
  * **UDP** dùng cho các dữ liệu chu kỳ nhanh, dữ liệu cảm biến hoặc thông báo đa điểm (**Publish/Subscribe Multicast**) — vì nếu rớt 1 khung hình cũ thì ta thà bỏ qua để nhận ngay khung hình mới nhất còn hơn bị *nghẽn đầu hàng (head-of-line blocking)* do TCP đòi truyền lại.
  * **TCP** chỉ dùng khi payload lớn cần phân mảnh tin cậy tuyệt đối (ví dụ tải bản đồ, cấu hình lớn) hoặc dịch vụ bắt buộc không được mất gói.

**Câu 10 (Senior hỏi):** *"Khi hệ thống có nhiều ECU khác hãng chip nối chung Ethernet (ví dụ một ECU chạy ARM Little-Endian và một ECU chạy TriCore/PowerPC Big-Endian), SOME/IP giải quyết chuyện lệch thứ tự byte thế nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Header của SOME/IP luôn cố định theo chuẩn **Network Byte Order (Big-Endian)**. Còn phần Payload dữ liệu bên trong sẽ được bộ tuần tự hóa (**Transformer / Serializer**) đóng gói theo đúng thứ tự byte (Big hoặc Little-Endian) đã khai báo thống nhất trong file thiết kế ARXML/FIBEX của hệ thống, nên hai đầu luôn đọc khớp nhau.

**Câu 11 (Senior hỏi):** *"Trong `SoAd`, tại sao lại tách hai hàm phát là `SoAd_IfTransmit` và `SoAd_TpTransmit`?"*
* **Gợi ý trả lời ghi điểm:**
  * `SoAd_IfTransmit` phục vụ kiểu truyền **Interface (IF)** gửi gói đơn lẻ (như tín hiệu `COM` hoặc `SOME/IP` qua UDP) — đẩy thẳng một gói rồi xong.
  * `SoAd_TpTransmit` phục vụ kiểu **Transport Protocol (TP)** cho dữ liệu dài (như UDS qua **DoIP** trên TCP), cần cơ chế sao chép từng phần dữ liệu qua `CopyTxData` và xác nhận hoàn tất truyền tải cho `PduR`/`Dcm`.

**Câu 12 (Senior hỏi):** *"Khi thợ mới cắm giắc máy chẩn đoán vào cổng Ethernet của xe mà chưa hề biết địa chỉ IP của các ECU bên trong, bằng cách nào máy chẩn đoán tìm thấy đúng hộp cần khám?"*
* **Gợi ý trả lời ghi điểm:**
  * Máy chẩn đoán gửi bản tin **DoIP Vehicle Identification Request (`0x0001`)** dưới dạng UDP Broadcast ra mạng. Các hộp DoIP Gateway/ECU nhận được sẽ trả lời bằng gói **Vehicle Announcement / Identification Response (`0x0004`)** chứa mã khung xe (VIN), địa chỉ logic (`Logical Address`), và địa chỉ IP của mình để máy chẩn đoán mở kết nối TCP.

**Câu 13 (Senior hỏi):** *"Trong vòng đời của **SOME/IP-SD (Service Discovery)**, tại sao lúc mới khởi động không gửi luôn gói `OfferService` mỗi giây một lần cho đỡ tốn mạng, mà lại chia làm 3 pha (`Initial Wait` -> `Repetition` -> `Main Phase`)?"*
* **Gợi ý trả lời ghi điểm:**
  * Nếu vừa bật nguồn mà hàng chục ECU đồng loạt phát ngay cùng một mili-giây sẽ gây bão gói tin làm rớt gói; nên pha **`Initial Wait`** thêm một khoảng trễ ngẫu nhiên ngắn để giãn nhịp. Sau đó pha **`Repetition`** phát lặp lại nhanh (ví dụ nhân đôi chu kỳ từ 100ms, 200ms, 400ms...) để các ECU khác vừa khởi động kịp bắt tay ngay không bị mất kết nối; cuối cùng mới chuyển sang **`Main Phase`** phát chậm định kỳ để duy trì trạng thái ổn định.
