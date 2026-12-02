# 10. CAN DBC Format & Python Tools Masterclass
## Masterclass Kỹ Nghệ: Định Dạng File DBC (Vector CANdb++), Giải Mã Endianness (Intel vs Motorola), Lập Trình Python cantools/python-can & Ma Trận Bản Tin CAN Dự Án `as`

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Newbie đến Senior Automotive Network Engineer)  
> **Tiêu chuẩn tham chiếu:** Vector DBC Specification, AUTOSAR System Template (SystemExtract / Communication Matrix)  
> **Mã nguồn đối chiếu thực tế:** Kho mã nguồn [Study_AUTOSAR-main/as/](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as)  
> **Vị trí tài liệu:** [`docs/theory/10_CAN_DBC_Format_And_Tools.md`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/docs/theory/10_CAN_DBC_Format_And_Tools.md)  

---

## Mục Lục
1. [DBC Là Gì Và Tại Sao Cần?](#1-dbc-là-gì-và-tại-sao-cần)
2. [Cấu Trúc File DBC — Giải Thích Từng Section Chi Tiết](#2-dbc-file-structure--giải-thích-từng-section)
3. [Mã Hóa & Giải Mã Tín Hiệu: Signal Encoding/Decoding (Intel vs Motorola)](#3-signal-encodingdecoding-intel-vs-motorola)
4. [Các Thuộc Tính Mở Rộng Của DBC (DBC Keywords)](#4-other-dbc-keywords-thuộc-tính-nâng-cao)
5. [Lập Trình Python cantools — Parse & Encode/Decode DBC](#5-python-cantools--parse-dbc-mạnh-mẽ-nhất)
6. [Thư Viện python-can — Gửi Nhận Frame Trên Bus Thực / Bus Ảo](#6-python-can--sendreceive-trên-bus-thựcảo)
7. [So Sánh Toàn Diện: DBC vs ARXML](#7-dbc-vs-arxml)
   - [7.1 Quy Trình Tự Động Hóa Chuyển Đổi DBC Sang AUTOSAR ARXML (DBC to SystemExtract Workflow)](#71-quy-trình-tự-động-hóa-chuyển-đổi-dbc-sang-autosar-arxml-dbc-to-systemextract-workflow)
8. [Tạo Mock DBC File Cho Hệ Thống BMS — VCU](#8-tạo-mock-dbc-file-cho-bms-vcu-system)
9. [Bộ 15 Câu Hỏi Phỏng Vấn Thực Chiến Về CAN & DBC](#9-interview-qa--15-câu-hỏi-về-can--dbc)
10. [Phân Tích Ma Trận Gói Tin CAN Trong Dự Án Mã Nguồn Gốc as (Case Study Thực Tế)](#10-phân-tích-ma-trận-gói-tin-can-trong-dự-án-mã-nguồn-gốc-as-case-study-thực-tế)

---

## 1. DBC là gì và tại sao cần?

### Định nghĩa
DBC (viết tắt của **D**ata**B**ase cho **C**AN) là một định dạng file tiêu chuẩn công nghiệp được tạo ra bởi Vector Informatik (được biết đến như Vector CANdb++). File DBC lưu trữ tất cả các thông tin định nghĩa về mạng CAN của một hệ thống, bao gồm các Nodes (ECUs), Messages (khung truyền), và Signals (các tín hiệu vật lý bên trong Data payload).

### Tại sao cần DBC?
- **Thay thế Excel/Spreadsheet:** Trước đây kỹ sư thường dùng Excel để định nghĩa: byte 0 bit 1 là tín hiệu nhiệt độ... Rất dễ sai sót và khó tự động hóa.
- **Machine-readable:** File DBC là text thuần túy có cấu trúc chặt chẽ, các công cụ phần mềm (CANoe, CANalyzer) hoặc code (C code generator) có thể đọc (parse) trực tiếp để tự động sinh ra code encode/decode hoặc hiển thị lên đồ thị (graph) ở dạng vật lý.
- **Communication Interface Specification:** Trong Automotive, OEM thiết kế kiến trúc truyền thông mạng CAN toàn xe và bàn giao file DBC cho các Tier-1 làm đặc tả giao diện truyền thông (Communication Specification). ECU chỉ được phép phát và nhận đúng các frame/signal định nghĩa trong DBC.

---

## 2. DBC File Structure — Giải thích từng Section

DBC có cấu trúc theo dạng phân lớp (hierarchy) và sử dụng các từ khóa (keywords) để định nghĩa.
Một file DBC cơ bản có các phần chính sau:

```dbc
VERSION ""

NS_ :
    NS_DESC_
    CM_
    BA_DEF_
    BA_
    VAL_
    CAT_DEF_
    CAT_
    FILTER
    BA_DEF_DEF_
    EV_DATA_
    ENVVAR_DATA_
    SGTYPE_
    SGTYPE_VAL_
    BA_DEF_SGTYPE_
    BA_SGTYPE_
    SIG_TYPE_REF_
    VAL_TABLE_
    SIG_GROUP_
    SIG_VALTYPE_
    SIGTYPE_VALTYPE_
    BO_TX_BU_
    BA_DEF_REL_
    BA_REL_
    BA_DEF_DEF_REL_
    BU_SG_REL_
    BU_EV_REL_
    BU_BO_REL_
    SG_MUL_VAL_

BS_:

BU_: BMS VCU BCM

BO_ 384 BMS_Status: 8 BMS
 SG_ SoC : 0|8@1+ (0.5,0) [0|100] "%" VCU,BCM
 SG_ PackVoltage : 8|16@1+ (0.1,0) [0|5000] "V" VCU
 SG_ PackCurrent : 24|16@1- (0.1,0) [-3000|3000] "A" VCU
 SG_ FaultFlags : 40|8@1+ (1,0) [0|255] "" VCU,BCM
```

### Giải thích từng Field chi tiết
- `VERSION ""`: Phiên bản của file DBC (thường rỗng).
- `NS_`: Namespace declarations, định nghĩa các keywords hợp lệ phía sau.
- `BS_`: Bit timing (Tốc độ baudrate). Thường bị bỏ qua hoặc để trống vì thực tế baudrate cấu hình ở HW/Stack.
- `BU_` (Nodes): Danh sách các ECUs tham gia vào mạng. VD: `BMS VCU BCM`.
- `BO_` (Message Definition):
  - `BO_ 384 BMS_Status: 8 BMS`
  - `384` = CAN ID hệ cơ số 10 (Decimal). 384 đổi sang Hex là `0x180`.
  - `BMS_Status` = Tên của bản tin.
  - `8` = DLC (Data Length Code) - Chiều dài payload là 8 Bytes.
  - `BMS` = Transmitter (Node gửi bản tin này).
- `SG_` (Signal Definition):
  - Định dạng chung: `SG_ Name : startBit|length@byteOrder(factor,offset) [min|max] "unit" Receivers`
  - VD: `SG_ SoC : 0|8@1+ (0.5,0) [0|100] "%" VCU,BCM`
  - `SoC`: Tên tín hiệu (State of Charge).
  - `0|8`: `0` là Start bit (Bit bắt đầu), `8` là chiều dài (Length = 8 bits).
  - `@1+`:
    - Số đầu tiên: Byte Order. `1` = Intel (Little Endian), `0` = Motorola (Big Endian).
    - Dấu: `+` = Unsigned (Không dấu), `-` = Signed (Có dấu - Two's complement).
  - `(0.5,0)`: Resolution/Factor = `0.5`, Offset = `0`.
  - `[0|100]`: Giá trị vật lý tối thiểu (Min) = 0, Tối đa (Max) = 100.
  - `"%"`: Đơn vị (Unit).
  - `VCU,BCM`: Danh sách các Node nhận (Receivers) tín hiệu này.

---

## 3. Signal Encoding/Decoding (Intel vs Motorola)

Đây là phần lõi của kỹ thuật CAN giao tiếp. Trên đường truyền CAN, dữ liệu chỉ là các Byte Hex (Raw Value). Ta phải biến đổi Raw Value thành Physical Value (giá trị thực tế có ý nghĩa như V, A, km/h).

### Công thức:
**`Physical_Value = (Raw_Value * Factor) + Offset`**

- **Ví dụ Decoding (Nhận):** 
  - Tín hiệu SoC (Factor=0.5, Offset=0). Byte trên mạng CAN nhận được là `0xC8` (Dec: 200).
  - Physical SoC = 200 * 0.5 + 0 = 100 (%).
- **Ví dụ Encoding (Gửi):** 
  - Muốn gửi PackVoltage = 400.5V. (Factor=0.1, Offset=0).
  - `Raw_Value = (Physical_Value - Offset) / Factor` = (400.5 - 0) / 0.1 = 4005 (Dec) = `0x0FA5` (Hex).

### Byte Order (Intel vs Motorola) & Hiện Thực Bitwise Trong AUTOSAR COM
- **Intel (Little Endian - `@1`):** Start bit được đếm từ LSB (Least Significant Bit) của tín hiệu. Dữ liệu mọc từ bit thấp lên bit cao theo thứ tự byte xuôi.
- **Motorola (Big Endian - `@0`):** Start bit được định nghĩa là MSB (Most Significant Bit) của tín hiệu. Dữ liệu chạy ngược từ bit cao xuống thấp, vắt ngang qua các byte theo chiều ngược.

> [!NOTE]
> **`[CODEBASE REALITY trong repo as]` — Công thức Bitmask Intel vs Motorola thật trong AUTOSAR COM (`Com_misc.c`):**
> Để thấy rõ vì sao tài liệu DBC nhấn mạnh sự khác biệt giữa `@1` và `@0`, dưới đây là mã nguồn thật của hàm đọc/ghi signal từ `IPduBuffer` 8 byte trong [`Com_misc.c: L46-L72`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/Com/Com_misc.c#L46-L72) và [`Com_misc.c: L151-L210`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/Com/Com_misc.c#L151-L210):
> - Nếu `endian == COM_BIG_ENDIAN` (Motorola): COM phải quy đổi `bitPosition` sang chỉ số LSB bằng phép XOR `((bitPosition ^ 0x7) + bitSize - 1) ^ 7` rồi ghép 4 byte theo chiều xuôi Big Endian.
> - Nếu `endian == COM_LITTLE_ENDIAN` (Intel): `lsbIndex = bitPosition`, ghép 4 byte từ `pduDataPtr[3]` ngược về `pduDataPtr[0]`.

```c
		if(endian == COM_BIG_ENDIAN) {
			uint32 lsbIndex = ((bitPosition ^ 0x7) + bitSize - 1) ^ 7; // calculate lsb bit index. This could be moved to generator
			const uint8 *pduDataPtr = comIPduDataPtr + lsbIndex / 8 - 3; // calculate big endian ptr to data
			uint8 bitShift = lsbIndex % 8;
			pduData = 0;
			for(uint32 i = 0; i < 4; i++) {
				pduData = (pduData << 8) | pduDataPtr[i];
			}
			pduData >>= bitShift;
			if(32 - bitShift < bitSize) {
				pduData |= pduDataPtr[-1] << (32 - bitShift);
			}
		} else if (endian == COM_LITTLE_ENDIAN) {
			uint32 lsbIndex = bitPosition;
			const uint8 *pduDataPtr = comIPduDataPtr + (bitPosition/8);
			uint8 bitShift = lsbIndex % 8;
			pduData = 0;
			for(sint32 i = 3; i >= 0; i--) {
				pduData = (pduData << 8) | pduDataPtr[i];
			}
			pduData >>= bitShift;
			if(32 - bitShift < bitSize) {
				pduData |= pduDataPtr[4] << (32 - bitShift);
			}
		} else {
			asAssert(0);
		}
```

### Signed Value (Số âm)
Nếu tín hiệu định nghĩa là có dấu `@1-` (ví dụ Dòng điện xả/sạc `PackCurrent`), Raw Value sử dụng biểu diễn bù hai (Two's complement).
VD: Length = 16 bits. Dải Raw: 0 đến 65535.
- Từ 0 đến 32767: Số dương.
- Từ 32768 đến 65535: Số âm (Thực tế là từ -32768 đến -1).

---

## 4. Other DBC Keywords (Thuộc tính nâng cao)

Ngoài định nghĩa Msg/Signal, DBC cho phép gắn metadata:

```dbc
CM_ SG_ 384 SoC "State of Charge of Battery Pack in percent"; -- Comment cho Signal SoC trong msg 384

BA_DEF_ SG_ "SystemSignalLongSymbol" STRING; -- Định nghĩa một thuộc tính (Attribute) dạng String
BA_ "BusType" "CAN"; -- Set thuộc tính toàn cục mạng là "CAN"
BA_ "GenMsgCycleTime" BO_ 384 100; -- Set thuộc tính Cycle Time cho Msg 384 là 100ms

VAL_ 384 FaultFlags 0 "No_Fault" 1 "Over_Voltage" 2 "Over_Temp" 3 "Under_Voltage"; -- Định nghĩa Enumeration cho Signal. Lúc hiển thị CANoe sẽ hiện chữ thay vì số.
```

---

## 5. Python `cantools` — Parse DBC mạnh mẽ nhất

Thư viện `cantools` là công cụ chuẩn mực trong Python để thao tác với file DBC: đọc, hiển thị, mã hóa và giải mã dữ liệu mạng.

```python
import cantools

# 1. Load DBC file
db = cantools.database.load_file('BMS_System.dbc')

# 2. List all messages
for msg in db.messages:
    print(f'Message: {msg.name}, ID: 0x{msg.frame_id:03X}, DLC: {msg.length}')
    for sig in msg.signals:
        endian = 'Intel' if sig.byte_order == 'little_endian' else 'Motorola'
        sign = 'Signed' if sig.is_signed else 'Unsigned'
        print(f'  Signal: {sig.name}, Start: {sig.start}, Length: {sig.length}, {endian}, {sign}')

# 3. Decode received frame (Nhận data từ CAN bus và giải mã)
msg = db.get_message_by_name('BMS_Status') # Tương ứng ID 0x180
# Giả sử Payload CAN nhận được:
raw_data = bytes([0xC8, 0xA5, 0x0F, 0x9C, 0xFF, 0x01, 0x00, 0x00])
decoded = msg.decode(raw_data)
print("Decoded Data:", decoded)  
# Output: {'SoC': 100.0, 'PackVoltage': 400.5, 'PackCurrent': -10.0, 'FaultFlags': 'Over_Voltage'}

# 4. Encode frame to send (Đóng gói Physical value thành Raw bytes để gửi)
data_to_send = {
    'SoC': 80.0,
    'PackVoltage': 350.0,
    'PackCurrent': 50.0,
    'FaultFlags': 0  # No_Fault
}
frame_bytes = msg.encode(data_to_send)
print("Encoded Bytes:", frame_bytes.hex())
```

---

## 6. `python-can` — Send/Receive trên Bus thực/ảo

Trong khi `cantools` dùng để dịch data, `python-can` dùng để tương tác trực tiếp với Driver phần cứng (Vector, PCAN, SocketCAN trên Linux).

```python
import can
import cantools

db = cantools.database.load_file('BMS_System.dbc')

# Kết nối vào Virtual CAN trên Linux (vcan0) hoặc phần cứng thực
# bustype='vector' cho card Vector, 'pcan' cho Peak, 'socketcan' cho Linux.
bus = can.interface.Bus(channel='vcan0', bustype='socketcan')

# --- RECEIVE LOOP ---
print("Waiting for messages...")
try:
    for msg in bus:
        print(f'Received ID: 0x{msg.arbitration_id:03X}, Data: {msg.data.hex()}')
        
        # Chỉ decode nếu ID có trong DBC
        try:
            decoded = db.decode_message(msg.arbitration_id, msg.data)
            print(f"  Decoded: {decoded}")
        except KeyError:
            print("  Unknown message ID")
            
except KeyboardInterrupt:
    print("Stopped.")

# --- SEND MESSAGE ---
bms_msg = db.get_message_by_name('BMS_Status')
data = bms_msg.encode({'SoC': 50, 'PackVoltage': 380.0, 'PackCurrent': 10.0, 'FaultFlags': 0})

can_msg = can.Message(
    arbitration_id=bms_msg.frame_id, 
    data=data, 
    is_extended_id=False # CAN 2.0A (11-bit ID)
)
bus.send(can_msg)
print(f"Message sent on {bus.channel_info}")
```

---

## 7. DBC vs ARXML

Trong Automotive hiện đại, chuẩn AUTOSAR sử dụng định dạng ARXML thay cho DBC.

| Tiêu chí | DBC (Vector CANdb) | ARXML (AUTOSAR XML) |
|----------|-------------------|---------------------|
| **Định dạng** | Text base thuần túy, cấu trúc keyword-based | XML Schema chặt chẽ, lồng nhau rất sâu |
| **Độ phổ biến** | Rất phổ biến, mọi tool nhỏ đều đọc được | Tiêu chuẩn bắt buộc cho dự án AUTOSAR |
| **Phạm vi** | Chỉ chứa thông tin mạng CAN/LIN | Chứa MỌI THỨ: CAN, LIN, Ethernet, Software Components, RTE, Topology |
| **Dung lượng** | Rất nhỏ (vài chục KB) | Rất lớn (hàng chục đến hàng trăm MB) |
| **Công cụ chỉnh sửa**| CANdb++, Notepad++ | Phải dùng DaVinci Configurator / EB Tresos |
| **Độ phức tạp** | Đơn giản, dễ đọc bằng mắt người | Cực kỳ phức tạp, không thể đọc bằng mắt thường |

**Workflow convert:** 
Trong nhiều dự án, OEM vẫn gửi DBC cho Tier-1 do dễ thảo luận. Tier-1 sẽ dùng tool (như Vector CANoe hoặc DaVinci) import DBC vào, tool sẽ tự động convert sang định nghĩa ARXML trong dự án.

### 7.1 Quy Trình Tự Động Hóa Chuyển Đổi DBC Sang AUTOSAR ARXML (DBC to SystemExtract Workflow)

Trong chuỗi cung ứng kỹ nghệ ô tô tiêu chuẩn, quy trình bàn giao và chuyển đổi dữ liệu mạng CAN diễn ra qua 4 bước khép kín:

```
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│             QUY TRÌNH CHUYỂN ĐỔI: TỪ FILE DBC CỦA OEM ĐẾN MÃ NGUỒN C SINH TỰ ĐỘNG CỦA BSW        │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   [ 1. OEM OEM NETWORK DESIGN ]                                                                  │
│   Hãng xe thiết kế ma trận truyền thông toàn xe bằng Vector CANdb++ -> Xuất file OEM_CAN.dbc     │
│                 │                                                                                │
│                 ▼                                                                                │
│   [ 2. TIER-1 IMPORT & SYSTEM EXTRACTION ]                                                       │
│   Nhà cung cấp ECU (Bosch, LG, Mobis) nạp OEM_CAN.dbc vào Vector DaVinci Developer / EB tresos.  │
│   Công cụ phân giải các Node, Frame, Signal thành cây phần tử AUTOSAR:                           │
│   • DBC Message (BO_)  ──► I-SIGNAL-I-PDU & CAN-FRAME-TRIGGERING                                 │
│   • DBC Signal (SG_)   ──► I-SIGNAL & SYSTEM-SIGNAL                                              │
│   • DBC Node (BU_)     ──► ECU-INSTANCE                                                          │
│                 │                                                                                │
│                 ▼                                                                                │
│   [ 3. SYSTEM EXTRACT ARXML EXPORT ]                                                             │
│   Xuất file SystemExtract.arxml (hoặc Communication_Matrix.arxml) đại diện cho riêng ECU này.    │
│                 │                                                                                │
│                 ▼                                                                                │
│   [ 4. BSW CODE GENERATION ]                                                                     │
│   Trình sinh mã BSW ComStack Generator nạp SystemExtract.arxml để tự động sinh mã C:             │
│   • CanIf_Cfg.c / CanIf_Cfg.h   (Bảng tra cứu CanIf_RxPduConfigData, HOH, Hardware Mailbox)      │
│   • PduR_PbCfg.c / PduR_PbCfg.h (Bảng định tuyến RoutingPath từ CanIf sang Com)                 │
│   • Com_PbCfg.c / Com_PbCfg.h   (Bảng bóc tách bit ComSignal, UpdateBit, IPduBuffer)             │
│                                                                                                  │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

> 🛠️ **Công Cụ DBC Có Sẵn Ngay Trong Repo `as` (`[CODEBASE REALITY]` vs Toolchain Tham Khảo `cantools`):**
> Ngoài thư viện phổ biến `cantools` trong hệ sinh thái Python, chính codebase `as` đã tích hợp sẵn bộ công cụ import/export DBC trực tiếp từ ARXML:
> 1. **CLI DBC Parser ([`ascc.py`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/py.can.database.access/ascc/ascc.py#L1-L27)):** Phân tích cú pháp file `.dbc` thành cấu trúc Python dict (`boList` $\rightarrow$ `sgList`).
> 2. **Studio Plugin Import DBC ([`ImportDBC.py: L181-L196`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/config.infrastructure.system/plugin/ImportDBC.py#L181-L196)):** Tự động nạp `.dbc` và cập nhật đồng loạt 4 module ARXML: `modifyEcuCbyCANDBC()` $\rightarrow$ `modifyCanIfbyCANDBC()` $\rightarrow$ `modifyPduRbyCANDBC()` $\rightarrow$ `modifyCombyCANDBC()`. Lưu ý giới hạn hiện tại ở dòng 145: plugin này mặc định ép `Endianess = 'BIG_ENDIAN'` khi sinh thẻ `<Signal>`.
> 3. **Studio Plugin Export DBC ([`ExportDBC.py: L71-L97`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/config.infrastructure.system/plugin/ExportDBC.py#L71-L97)):** Duyệt `<CanIf>` + `<Com>` từ file cấu hình sạch (như [`config/autosar.arxml: L144-L175`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L144-L175)) để xuất ngược ra file `.dbc` chuẩn `BO_ ...` / `SG_ ...`.
>
> *Trích dẫn nguyên văn logic sinh ARXML từ DBC trong [`ImportDBC.py: L145-L162`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/config.infrastructure.system/plugin/ImportDBC.py#L145-L162):*
>
> ```python
>         print('WARNING: This plugin only support BIG_ENDIAN(Motorola) Format signals')
>         for msg in dbc['boList']:
>             msg = msg['bo']
>             ipdu = ET.Element('IPdu')
>             ipdu.attrib['Name'] = msg['name']
>             ipdu.attrib['PduRef'] = msg['name']
>             if(msg['node'] == self.CAN_SELF_DBC_NODE):
>                 ipdu.attrib['Direction'] = 'SEND'
>             else:
>                 ipdu.attrib['Direction'] = 'RECEIVE'
>             slist = ET.Element('SignalList')
>             for sg in msg['sgList']:
>                 sg = sg['sg']
>                 sig = ET.Element('Signal')
>                 sig.attrib['Name'] = sg['name']
>                 sig.attrib['Endianess'] = 'BIG_ENDIAN'
>                 sig.attrib['StartBit'] = str(sg['start'])
>                 sig.attrib['Size'] = str(sg['size'])
> ```
>
> *Và ví dụ dùng thư viện ngoài `cantools` (đoạn mã minh họa bổ sung khi viết script CI/CD độc lập):*
> ```python
> import cantools
>
> # Nạp file DBC
> db = cantools.database.load_file('BMS_System.dbc')
>
> # Tự động duyệt qua toàn bộ Messages và Signals để xuất sang định dạng AUTOSAR mapping
> for message in db.messages:
>     print(f"I-PDU: {message.name} (CAN ID: {hex(message.frame_id)}, Length: {message.length}B)")
>     for signal in message.signals:
>         endian = "MOTOROLA" if signal.is_float or signal.byte_order == 'big_endian' else "INTEL"
>         print(f"  └── Signal: {signal.name:<20} StartBit: {signal.start:<3} Length: {signal.length:<2} Order: {endian}")
> ```

---

## 8. Tạo mock DBC file cho BMS-VCU system

Dưới đây là nội dung mẫu lưu vào file `BMS_System.dbc` cho một hệ thống 2 node: BMS (Battery) và VCU (Vehicle Control Unit).

```dbc
VERSION ""

NS_ :
    BA_
    BA_DEF_
    VAL_

BS_:

BU_: BMS VCU

BO_ 256 VCU_Command: 8 VCU
 SG_ Target_Power : 0|16@1+ (1,0) [0|100000] "W" BMS
 SG_ WakeUp_Sleep_Cmd : 16|2@1+ (1,0) [0|3] "" BMS

BO_ 512 BMS_State1: 8 BMS
 SG_ SoC : 0|8@1+ (0.5,0) [0|100] "%" VCU
 SG_ SoH : 8|8@1+ (0.5,0) [0|100] "%" VCU
 SG_ Pack_Voltage : 16|16@1+ (0.1,0) [0|800] "V" VCU
 SG_ Pack_Current : 32|16@1- (0.1,0) [-1000|1000] "A" VCU
 SG_ Max_Temp : 48|8@1+ (1,-40) [-40|150] "C" VCU

BO_ 513 BMS_State2: 8 BMS
 SG_ Contactor_State : 0|2@1+ (1,0) [0|3] "" VCU
 SG_ Charge_Limit : 8|16@1+ (1,0) [0|500] "kW" VCU
 SG_ Discharge_Limit : 24|16@1+ (1,0) [0|500] "kW" VCU
 SG_ BMS_Fault_Code : 40|8@1+ (1,0) [0|255] "" VCU

CM_ BO_ 256 "Command from VCU to BMS";
CM_ SG_ 512 Max_Temp "Maximum temperature across all battery cells";

BA_DEF_ BO_ "GenMsgCycleTime" INT 0 65535;
BA_ "GenMsgCycleTime" BO_ 512 100;
BA_ "GenMsgCycleTime" BO_ 513 100;
BA_ "GenMsgCycleTime" BO_ 256 50;

VAL_ 256 WakeUp_Sleep_Cmd 0 "No_Cmd" 1 "Wake_Up" 2 "Sleep_Request" 3 "Reserved";
VAL_ 513 Contactor_State 0 "Open" 1 "Precharge" 2 "Closed" 3 "Error";
```

---

## 9. Interview Q&A — 15 câu hỏi về CAN & DBC

1. **Câu 1: Mục đích chính của file DBC là gì?**
   *Đáp:* Lưu trữ định nghĩa giao thức CAN (Nodes, Msg, Signals, Scaling factor) để các thiết bị và phần mềm có thể tự động hiểu cách encode/decode raw bytes thành giá trị vật lý.
2. **Câu 2: Offset và Factor trong DBC dùng để làm gì?**
   *Đáp:* Dùng để quy đổi dữ liệu: `Physical = Raw * Factor + Offset`. Nó giúp truyền các giá trị thập phân (như 12.5V) bằng số nguyên (Raw=125, Factor=0.1) trên mạng CAN để tiết kiệm băng thông.
3. **Câu 3: Giải thích Byte Order: Intel và Motorola?**
   *Đáp:* Intel (Little Endian): Byte thấp gửi trước, bit ghép từ thấp lên cao. Motorola (Big Endian): Byte cao gửi trước, hướng ghép bit ngược lại. Rất quan trọng khi cấu hình signal vắt qua nhiều byte.
4. **Câu 4: Ký hiệu `@1+` và `@0-` trong cấu trúc SG_ nghĩa là gì?**
   *Đáp:* `@1+`: Intel, Unsigned. `@0-`: Motorola, Signed (Có dấu).
5. **Câu 5: Nếu độ phân giải (Factor) là 0.1, giá trị Min là 0, Max là 25, ta cần bao nhiêu bit để truyền tín hiệu này?**
   *Đáp:* Max physical = 25 -> Max raw = (25-0)/0.1 = 250. Số 250 nhỏ hơn 255 (2^8 - 1), nên cần 8 bits (1 byte).
6. **Câu 6: Sự khác nhau giữa thư viện `python-can` và `cantools`?**
   *Đáp:* `python-can` xử lý ở tầng Data Link Layer (gửi/nhận raw CAN frame với hardware/virtual bus). `cantools` xử lý ở tầng Application (Parse DBC, encode/decode payload bytes thành Dictionary các giá trị vật lý).
7. **Câu 7: DBC có chứa định nghĩa cấu trúc dữ liệu của chẩn đoán (UDS/OBD) không?**
   *Đáp:* Thường là không. UDS/OBD sử dụng giao thức gửi nhận payload linh hoạt, nhiều frames (Transport Protocol). DBC chỉ định nghĩa 2 Msg ID cho Diagnostic (VD: ID `0x7E0` Tx, `0x7E8` Rx) với data là mảng 8 bytes thô (Payload), còn chi tiết bên trong do file định nghĩa chẩn đoán (ODX/CDD) quản lý.
8. **Câu 8: Một Msg CAN chuẩn 2.0A chứa tối đa bao nhiêu signals?**
   *Đáp:* DLC tối đa là 8 bytes = 64 bits. Số lượng signal phụ thuộc vào chiều dài của từng signal, nhưng tổng chiều dài không được vượt quá 64 bits. VD: Chứa được 64 signals 1-bit, hoặc 4 signals 16-bits.
9. **Câu 9: `VAL_` trong DBC có chức năng gì?**
   *Đáp:* Khai báo Enumeration (Bảng giá trị ánh xạ). Giúp biến các con số khô khan thành string có nghĩa (VD: 0=Off, 1=On) trên các phần mềm như CANoe.
10. **Câu 10: Node (BU_) trong mạng CAN được hiểu thế nào trong file DBC?**
    *Đáp:* Node đại diện cho một ECU vật lý. Mỗi bản tin (Msg) sẽ do 1 Node phát (Transmitter) và tín hiệu (Signal) trong đó sẽ có 1 hoặc nhiều Node nhận (Receivers).
11. **Câu 11: Làm sao để định nghĩa tín hiệu nhiệt độ từ -40 đến 150 độ C với độ phân giải 1 độ C?**
    *Đáp:* Offset = -40, Factor = 1. Raw_value = Physical - Offset = Physical - (-40) = Physical + 40. Dải Raw sẽ chạy từ 0 đến 190. Ta cần 8 bits. Định nghĩa: `SG_ Temp: 0|8@1+ (1,-40) [-40|150] "C"`.
12. **Câu 12: Mạng CAN FD có dùng file DBC được không?**
    *Đáp:* Có. DBC hỗ trợ DLC lớn hơn (lên tới 64 bytes) cho CAN FD, mặc dù định dạng ARXML hiện nay được ưu tiên hơn cho mạng hiện đại.
13. **Câu 13: Khi một node nhận được bản tin không có định nghĩa trong DBC, nó sẽ xử lý thế nào?**
    *Đáp:* Phần mềm BSW/CAN driver của node sẽ filter ở hardware hoặc ở mức Basic Software, bản tin đó sẽ bị loại bỏ (Dropped) mà không đi lên tầng Application (RTE).
14. **Câu 14: ARXML và DBC, định dạng nào bảo mật hơn?**
    *Đáp:* Cả hai đều là plain text, không có mã hóa bản thân định dạng. Bảo mật (SecOC, mã hóa payload) nằm ở tầng phần mềm thực thi, không nằm ở bản thân file DBC/ARXML. Tuy nhiên ARXML chứa full architecture nên nếu lộ sẽ rủi ro lộ IP cao hơn.
15. **Câu 15: Bạn có gặp lỗi khi Decode file DBC bằng Python không và nguyên nhân thường là gì?**
    *Đáp:* Có. Thường là do Key Error (Msg ID nhận được không có trong database), hoặc lỗi do tín hiệu Multiplexing (tín hiệu lồng nhau - MUX), hoặc do file DBC chưa cập nhật đúng phiên bản với firmware đang chạy trên ECU.


---

## 10. Phân Tích Ma Trận Gói Tin CAN Trong Dự Án Mã Nguồn Gốc `as` (Case Study Thực Tế)

Trong dự án mã nguồn AUTOSAR mở `as` (target `BOARD="lm3s6965evb"`, `RELEASE="ascore"`), toàn bộ mạng truyền thông CAN được định nghĩa trong file cấu hình sinh tự động [`CanIf_Cfg.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L123-L315), [`Com_PbCfg.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/Com_PbCfg.c#L333-L415) và file ARXML sạch sau tiền xử lý [`config/autosar.arxml`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L144-L175) (lưu ý file gốc [`common/autosar.arxml`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.application/common/autosar.arxml#L352-L387) là C-preprocessor template chứa `#ifdef`).

Dưới đây là ma trận phân tích các gói tin CAN có mặt trong target `lm3s6965evb/ascore` và lý do kỹ thuật vì sao có gói tự động phát ra bus, có gói lại ở trạng thái chờ kích hoạt:

---

### 10.1 Bảng Ma Trận Tổng Hợp Toàn Bộ Gói Tin CAN Trong Target `lm3s6965evb/ascore`

| Tên Gói Tin (PDU Name) | CAN ID (Hex) | CAN ID (Dec) | DLC | Chiều | Module Sở Hữu | Trạng Thái Trên Bus | Cơ Chế Kích Hoạt (Trigger Condition) |
| :--- | :--- | :--- | :---: | :---: | :--- | :--- | :--- |
| **`TxMsgTime`** | `0x101` | `257` | 8 | **TX** | COM / PduR | 🟢 **Tự động phát gốc** | Chu kỳ định thời `PERIODIC` (factor 100) của BSW COM |
| **`TxMsgBmsStatus`** | `0x200` | `512` | 8 | **TX** | COM / PduR | 🟢 **Tự động phát (SWC BMS)** | `Swc_Bms_Tx_Step()` (`Task_Bms_Tx_20ms`) gọi `Com_SendSignal()` + `PERIODIC` (factor 20) |
| **`OSEK_NM_TX`** | `0x401` | `1025` | 8 | **TX** | OSEK NM | 🟢 **Tự động phát gốc** | Chu kỳ duy trì vòng logic OSEK Ring (Node ID 1) |
| **`LS_NM_TX`** | `0x502` | `1282` | 8 | **TX** | AUTOSAR CanNm | 🟢 **Tự động phát gốc** | Chu kỳ quản trị mạng AUTOSAR Network Management |
| **`RxMsgAbsInfo`** | `0x102` | `258` | 8 | **RX** | COM / PduR | 🟡 **Chờ nhận từ bus** | Chiều nhận: Táp-lô lắng nghe tốc độ xe & LED từ bên ngoài |
| **`XCP_RX`** | `0x554` | `1364` | 1 | **RX** | XCP on CAN | 🟡 **Chờ nhận từ bus** | Chờ lệnh hiệu chỉnh CTO từ Master (CANape/INCA) |
| **`XCP_TX`** | `0x555` | `1365` | 8 | **TX** | XCP on CAN | 🔴 **Chưa phát** | Master-Slave: Chỉ phát khi nhận lệnh `CONNECT` (0x554) |
| **`RxDiagP2P`** | `0x731` | `1841` | 8 | **RX** | CanTp / DCM | 🟡 **Chờ nhận từ bus** | Nhận yêu cầu chẩn đoán Physical 1:1 từ Tester |
| **`TxDiagP2P`** | `0x732` | `1842` | 8 | **TX** | CanTp / DCM | 🔴 **Chưa phát** | Request-Response: Chỉ phát khi có UDS Request (0x731) |
| **`RxDiagP2A`** | `0x743` | `1859` | 8 | **RX** | CanTp / DCM | 🟡 **Chờ nhận từ bus** | Nhận yêu cầu chẩn đoán Functional Broadcast |
| **`TxDiagP2A`** | `0x744` | `1860` | 8 | **TX** | CanTp / DCM | 🔴 **Chưa phát** | Request-Response: Chỉ phát khi có Functional Request (0x743) |

---

### 10.2 Phân Tích Chuyên Sâu Từng Nhóm Gói Tin & Đối Chiếu ARXML $\rightarrow$ Generated C

#### 🅰️ Nhóm 1: Gói Tin Ứng Dụng Tầng COM (`TxMsgTime`, `TxMsgBmsStatus`, `RxMsgAbsInfo`)
1. **`TxMsgTime` (CAN ID `0x101` — TX) & `TxMsgBmsStatus` (CAN ID `0x200` — TX):**
   * **Trong ARXML sạch ([`lm3s6965evb/ascore/config/autosar.arxml: L145-L165`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L145-L165)):**
     * `MsgTime` mang Group Signal `SystemTime` (`year`, `month`, `day`, `hour`, `minute`, `second`, `BIG_ENDIAN`), `TxMode="PERIODIC"`, `TimePeriodFactor="100"`.
     * `BmsStatus` mang 3 signal `LITTLE_ENDIAN` (`BatterySoc` 8-bit tại bit 0, `BatteryVoltage` 16-bit tại bit 8, `BatteryCurrent` 16-bit tại bit 24), `TimePeriodFactor="20"`.
   * **Cơ chế kích hoạt ([`SchM.c: L441`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/system/SchM/SchM.c#L441)):** Khi hệ thống khởi động, `SchM.c` gọi `Com_IpduGroupStart(COM_DEFAULT_IPDU_GROUP,True);` kích hoạt `PduGroup1`.

   *Trích dẫn nguyên văn ARXML sạch ([`config/autosar.arxml: L159-L165`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L159-L165)):*

```xml
<IPdu Callout="NULL" Comment="*" DefaultValueForUnusedArea="0x5A" Direction="SEND" Name="BmsStatus" NumberOfRepetions="0" PduGroupRef="PduGroup1" PduRef="TxMsgBmsStatus" PduSize="8" RepetionsPeriodFactor="10" RxSignalProcessing="DEFERRED" TimeOffsetFactor="0" TimePeriodFactor="20" TxMinimumDelayFactor="1" TxMode="PERIODIC">
<SignalList Max="TBD">
<Signal Comment="*" Endianess="LITTLE_ENDIAN" FirstTimeoutFactor="100" InitialValue="85" Name="BatterySoc" ReceivedNotification="NULL" Size="8" StartBit="0" TimeoutAction="NONE" TimeoutFactor="100" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint8" UpdateBitPosition="TBD" UpdateBitUsed="False" />
<Signal Comment="*" Endianess="LITTLE_ENDIAN" FirstTimeoutFactor="100" InitialValue="3985" Name="BatteryVoltage" ReceivedNotification="NULL" Size="16" StartBit="8" TimeoutAction="NONE" TimeoutFactor="100" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint16" UpdateBitPosition="TBD" UpdateBitUsed="False" />
<Signal Comment="*" Endianess="LITTLE_ENDIAN" FirstTimeoutFactor="100" InitialValue="1500" Name="BatteryCurrent" ReceivedNotification="NULL" Size="16" StartBit="24" TimeoutAction="NONE" TimeoutFactor="100" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint16" UpdateBitPosition="TBD" UpdateBitUsed="False" />
</SignalList>
</IPdu>
```

   *Mã C được sinh tự động tương ứng trong [`CanIf_Cfg.c: L182-L194`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L182-L194) và [`Com_PbCfg.c: L333-L358`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/Com_PbCfg.c#L333-L358):*

```c
    {
        /*.CanIfTxPduId =*/ PDUR_ID2_TxMsgBmsStatus,
        /*.CanIfCanTxPduIdCanId =*/ 0x200, 
        /*.CanIfCanTxPduIdDlc =*/ 8,
        /*.CanIfCanTxPduType =*/ CANIF_PDU_TYPE_STATIC,
    #if ( CANIF_READTXPDU_NOTIFY_STATUS_API == STD_ON )
        /*.CanIfReadTxPduNotifyStatus =*/ TRUE,
    #endif
        /*.CanIfTxPduIdCanIdType =*/ CANIF_CAN_ID_TYPE_11,
        /*.CanIfUserTxConfirmation =*/ PduR_CanIfTxConfirmation,
        /*.CanIfCanTxPduHthRef =*/ &CanIfHthConfigData_CANIF_CHL_LS[0],
        /*.PduIdRef =*/ NULL
    },
```

```c
    {
        #if defined(USE_SHELL)
        .name = "BatteryVoltage",
        #endif
        .ComBitPosition = 8,
        .ComBitSize = 16,
        .ComErrorNotification = NULL,
        .ComFirstTimeoutFactor = 0,
        .ComHandleId = COM_SID_BatteryVoltage,
        .ComNotification = NULL,
        .ComRxDataTimeoutAction = COM_TIMEOUT_DATA_ACTION_NONE,
        .ComSignalEndianess = COM_LITTLE_ENDIAN,
        .ComSignalInitValue = &BatteryVoltage_InitValue,
        .ComSignalType = COM_SIGNAL_TYPE_UINT16,
        .ComTimeoutFactor = 0,
        .ComTimeoutNotification = NULL,
        .ComTransferProperty = COM_PENDING,
        .ComUpdateBitPosition = 0xDB,
        .ComSignalArcUseUpdateBit = FALSE,
        .Com_Arc_IsSignalGroup = FALSE,
        .ComGroupSignal = NULL,
        .Com_Arc_ShadowBuffer = NULL,
        .Com_Arc_ShadowBuffer_Mask = NULL,
        .ComIPduHandleId = COM_ID_TxMsgBmsStatus,
        .Com_Arc_EOL = FALSE
    },
```

2. **`RxMsgAbsInfo` (CAN ID `0x102` — RX):**
   * **Nội dung ([`config/autosar.arxml: L166-L174`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L166-L174)):** `VehicleSpeed` (16-bit), `TachoSpeed` (16-bit), `Led1Sts` (2-bit), `Led2Sts` (2-bit), `Led3Sts` (2-bit), tất cả đều cấu hình `BIG_ENDIAN` (Motorola).
   * **Lý do không tự phát:** Đây là **PDU Chiều Nhận (Rx PDU)**. Bản demo `ascore` đóng vai trò là **ECU Đồng Hồ Táp-Lô (Cluster ECU)** chờ nhận tín hiệu tốc độ từ bên ngoài qua `CanIfRxPduConfigData[]` ([`CanIf_Cfg.c: L268-L285`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L268-L285)).

---

#### 🅱️ Nhóm 2: Quản Trị Mạng Xe Tự Động (`0x401` & `0x502` — TX NATIVE)
1. **`OSEK_NM_TX` (CAN ID `0x401` — TX):**
   * **Nội dung:** Token quản trị mạng dạng vòng Ring của tiêu chuẩn OSEK NM (Node ID = 1).
   * **Lý do tự động phát trong mã nguồn gốc:** Khi [`SchM.c: L455`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/system/SchM/SchM.c#L455) gọi `StartNM(i)`, nhân OSEK NM thông qua [`OsekNm_Cfg.c: L71`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.application/common/config/OsekNm_Cfg.c#L71) gọi `CanIf_Transmit(CANIF_ID_OSEK_NM_TX,&pdu);` để phát gói `0x401`.
2. **`LS_NM_TX` (CAN ID `0x502` — TX):**
   * **Nội dung:** Gói tin quản trị mạng theo tiêu chuẩn AUTOSAR CAN NM.
   * **Lý do tự động phát trong mã nguồn gốc:** Khi [`SchM.c: L448`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/system/SchM/SchM.c#L448) gọi `Nm_NetworkRequest(i)`, module `CanNm` trong [`CanNm.c: L524`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/CanNm/CanNm.c#L524) gọi `CanIf_Transmit(ChannelConf->CanIfPduId, &pdu);` phát chu kỳ `0x502`.

---

#### 🅲 Nhóm 3: Gói Tin Chẩn Đoán UDS / Diagnostic Stack (`0x731 / 0x732` & `0x743 / 0x744`)
1. **`TxDiagP2P` (CAN ID `0x732` — TX):** Khung phản hồi chẩn đoán Physical 1:1 từ CanTp/DCM (`CanIfTxPduConfigData[0]` tại [`CanIf_Cfg.c: L126-L138`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L126-L138)). Chỉ phát khi nhận Request `0x731`.
2. **`TxDiagP2A` (CAN ID `0x744` — TX):** Khung phản hồi Functional Broadcast. Chỉ gửi khi có Functional Request `0x743`.

---

#### 🅳 Nhóm 4: Gói Tin Hiệu Chỉnh Thông Số XCP on CAN (`0x554 / 0x555`)
1. **`XCP_TX` (CAN ID `0x555` — TX):** Khung dữ liệu phản hồi XCP Response / DAQ DTO (`CanIfTxPduConfigData[6]` tại [`CanIf_Cfg.c: L210-L222`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L210-L222)). Chỉ truyền khi Master gửi lệnh qua `XCP_RX` (`0x554`, DLC=1 theo [`CanIf_Cfg.c: L309`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/build/nt/lm3s6965evb/ascore/config/CanIf_Cfg.c#L309)).

---

### 10.3 File DBC Mẫu Cho Mạng CAN Dự Án `as` (`as_core_network.dbc`)

```dbc
VERSION ""

NS_ :
    BA_
    BA_DEF_
    VAL_

BS_:

BU_: AS Other

BO_ 0 CAN_Sync_Frame: 8 AS
 SG_ SyncByte0 : 0|8@1+ (1,0) [0|255] "" Other

BO_ 257 TxMsgTime: 8 AS
 SG_ SystemTime_year : 7|16@0+ (1,0) [2000|2099] "Year" Other
 SG_ SystemTime_month : 23|8@0+ (1,0) [1|12] "Month" Other
 SG_ SystemTime_day : 31|8@0+ (1,0) [1|31] "Day" Other
 SG_ SystemTime_hour : 39|8@0+ (1,0) [0|23] "Hour" Other
 SG_ SystemTime_minute : 47|8@0+ (1,0) [0|59] "Min" Other
 SG_ SystemTime_second : 55|8@0+ (1,0) [0|59] "Sec" Other

BO_ 258 RxMsgAbsInfo: 8 Other
 SG_ VehicleSpeed : 7|16@0+ (0.1,0) [0|300] "km/h" AS
 SG_ TachoSpeed : 23|16@0+ (1,0) [0|8000] "rpm" AS
 SG_ Led1Sts : 39|2@0+ (1,0) [0|3] "" AS
 SG_ Led2Sts : 37|2@0+ (1,0) [0|3] "" AS
 SG_ Led3Sts : 35|2@0+ (1,0) [0|3] "" AS

BO_ 1025 OSEK_NM_TX: 8 AS
 SG_ OsekNodeId : 0|8@1+ (1,0) [0|255] "" Other
 SG_ OsekOpCode : 8|8@1+ (1,0) [0|255] "" Other

BO_ 1282 LS_NM_TX: 8 AS
 SG_ NmControlBitVector : 0|8@1+ (1,0) [0|255] "" Other
 SG_ NmSourceNodeId : 8|8@1+ (1,0) [0|255] "" Other

BO_ 1365 XCP_TX: 8 AS
 SG_ XcpResponsePayload : 0|64@1+ (1,0) [0|0] "" Other

BO_ 1842 TxDiagP2P: 8 AS
 SG_ UdsResponsePayload : 0|64@1+ (1,0) [0|0] "" Other

BA_DEF_ BO_ "GenMsgCycleTime" INT 0 65535;
BA_ "GenMsgCycleTime" BO_ 257 100;
BA_ "GenMsgCycleTime" BO_ 1025 100;
BA_ "GenMsgCycleTime" BO_ 1282 100;
```
