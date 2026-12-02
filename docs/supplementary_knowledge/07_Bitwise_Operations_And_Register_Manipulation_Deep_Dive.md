# CHUYÊN ĐỀ BỔ TRỢ 07: Bitwise Operations & Hardware Register Manipulation Deep Dive
## Masterclass Lập Trình Nhúng & AUTOSAR MCAL: Phân Biệt Sửa Thanh Ghi (`|=`, `&= ~`) vs Đọc Tách Trường Bit (`&`, `>>`) Qua Mã Nguồn STM32F1 bxCAN & BSW

> 📚 **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> 🎯 **Định vị:** Dành cho Embedded Software Engineer, MCAL/BSW Developer & Người mới đọc code Driver vi điều khiển  
> 🔧 **Source Code đối chiếu:** [`stm32f10x_can.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L671-L712), [`stm32f10x_can.h`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/inc/stm32f10x_can.h#L412-L425), [`stm32f10x.h`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L6268-L6279), [`Can.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L308-L325), [`Fee.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L331-L343), [`Fls.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L178-L205)

---

## 1. Bản Chất Cốt Lõi: Cùng Một Toán Tử `&`, `|`, Nhưng Hai Mục Đích Hoàn Toàn Khác Nhau

Khi mới tiếp xúc với lập trình thanh ghi nhúng, người học thường nhớ quy tắc đơn giản:
* `|` dùng để **nâng bit lên `1`**.
* `&` dùng để **đưa bit về `0`**.
* `~` dùng để **đảo bit**.

Quy tắc này đúng khi bạn đang **GHI / SỬA ĐỔI** một thanh ghi hoặc biến cờ (`REG |= ...`, `REG &= ~...`). Tuy nhiên, trong driver thực tế, bạn sẽ liên tục gặp những biểu thức như:
```c
RxMessage->StdId = (uint32_t)0x000007FF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 21);
```
Ở đây, toán tử `&` **KHÔNG dùng để xóa bit trong thanh ghi về `0`**, mà dùng để **ĐỌC & TÁCH BIT (Bit Masking & Unpacking)**.

### 1.1 Bảng So Sánh 4 Mẫu Câu Bitwise Kinh Điển Trong Lập Trình Nhúng

| # | Mục đích | Cú pháp chuẩn | Ý nghĩa bit `1` và `0` trong `MASK` | Có làm thay đổi thanh ghi `REG` không? |
| :--- | :--- | :--- | :--- | :--- |
| **1** | **Nâng cờ lên `1`** *(Set Bit)* | `REG \|= MASK;` | Bit `1` = bật vị trí đó lên `1`; Bit `0` = giữ nguyên giá trị cũ của `REG`. | **CÓ** *(Đọc `REG` $\rightarrow$ OR $\rightarrow$ Ghi ngược vào `REG`)* |
| **2** | **Hạ cờ về `0`** *(Clear Bit)* | `REG &= ~MASK;` | `~MASK` biến bit cần xóa thành `0`, mọi bit khác thành `1` $\rightarrow$ xóa đúng vị trí cần xóa về `0`, giữ nguyên các bit khác. | **CÓ** *(Đọc `REG` $\rightarrow$ AND $\rightarrow$ Ghi ngược vào `REG`)* |
| **3** | **Kiểm tra cờ** *(Test Bit)* | `if ((REG & MASK) != 0)` | Bit `1` = vị trí muốn soi; Bit `0` = bỏ qua các bit khác để không ảnh hưởng phép so sánh. | **KHÔNG** *(Chỉ đọc ra kiểm tra điều kiện)* |
| **4** | **Tách trường dữ liệu** *(Extract Field)* | `var = MASK & (REG >> N);` | `>> N` trượt cụm bit cần đọc xuống sát bit `0`. Trong `MASK`, bit `1` = **"cửa sổ cho giá trị thật đi qua"**, bit `0` = **"che/lược bỏ các bit của trường khác"**. | **KHÔNG** *(Chỉ đọc `REG` ra biến `var` trên RAM)* |

> 💡 **Tư duy trực quan cho Phép Tách Bit (`MASK & REG`):**  
> Hãy tưởng tượng thanh ghi 32-bit là một dãy 32 bóng đèn đang sáng/tắt lẫn lộn nhiều thông tin khác nhau. `MASK` là một **tấm bìa đục lỗ**:
> * Chỗ nào trên `MASK` là bit **`1`** $\rightarrow$ **lỗ thủng**, ánh sáng (giá trị `0` hoặc `1` thật sự của thanh ghi) đi qua nguyên vẹn.
> * Chỗ nào trên `MASK` là bit **`0`** $\rightarrow$ **bị che kín**, kết quả trả về biến `var` chắc chắn là `0`, không làm nhiễu giá trị đang đọc.

---

## 2. Giải Phẫu Thực Chiến: Hàm `CAN_Receive()` Trên STM32F107VC

Trong dự án `Study_AUTOSAR`, khi một khung CAN từ bus đi vào chip STM32F107VC, ngắt nhận phần cứng [`Can_RxIsr()`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L308-L325) tại MCAL gọi thẳng vào hàm thư viện [`CAN_Receive()`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L671-L712):

```c
void CAN_Receive(CAN_TypeDef* CANx, uint8_t FIFONumber, CanRxMsg* RxMessage)
{
  /* Check the parameters */
  assert_param(IS_CAN_ALL_PERIPH(CANx));
  assert_param(IS_CAN_FIFO(FIFONumber));
  /* Get the Id */
  RxMessage->IDE = (uint8_t)0x04 & CANx->sFIFOMailBox[FIFONumber].RIR;
  if (RxMessage->IDE == CAN_Id_Standard)
  {
    RxMessage->StdId = (uint32_t)0x000007FF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 21);
  }
  else
  {
    RxMessage->ExtId = (uint32_t)0x1FFFFFFF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 3);
  }
  
  RxMessage->RTR = (uint8_t)0x02 & CANx->sFIFOMailBox[FIFONumber].RIR;
  /* Get the DLC */
  RxMessage->DLC = (uint8_t)0x0F & CANx->sFIFOMailBox[FIFONumber].RDTR;
  /* Get the FMI */
  RxMessage->FMI = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDTR >> 8);
  /* Get the data field */
  RxMessage->Data[0] = (uint8_t)0xFF & CANx->sFIFOMailBox[FIFONumber].RDLR;
  RxMessage->Data[1] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 8);
  RxMessage->Data[2] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 16);
  RxMessage->Data[3] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 24);
  RxMessage->Data[4] = (uint8_t)0xFF & CANx->sFIFOMailBox[FIFONumber].RDHR;
  RxMessage->Data[5] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 8);
  RxMessage->Data[6] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 16);
  RxMessage->Data[7] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 24);
  /* Release the FIFO */
  /* Release FIFO0 */
  if (FIFONumber == CAN_FIFO0)
  {
    CANx->RF0R |= CAN_RF0R_RFOM0;
  }
  /* Release FIFO1 */
  else /* FIFONumber == CAN_FIFO1 */
  {
    CANx->RF1R |= CAN_RF1R_RFOM1;
  }
}
```

Tại sao ST phải viết các phép `&` và `>>` như vậy? Bởi vì phần cứng bxCAN của STM32F1 đóng gói toàn bộ một bản tin CAN vào **4 thanh ghi 32-bit** (`RIR`, `RDTR`, `RDLR`, `RDHR`). Hàm `CAN_Receive()` có nhiệm vụ **"giải nén"** 4 thanh ghi này ra từng trường riêng lẻ trong struct `CanRxMsg`, rồi ra lệnh giải phóng ngăn FIFO.

---

### 2.1 Nhóm 1: Giải Nén Thanh Ghi Định Danh `RIR` (32-bit)

Bản đồ bit của thanh ghi `RIR` (Receive FIFO Mailbox Identifier Register) được định nghĩa tại [`stm32f10x.h: L6390-L6394`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L6390-L6394):

```text
Bit:   31 ............... 21 | 20 ......... 3 |  2  |  1  | 0
      [     STID (11 bit)    | EXID (18 bit)  | IDE | RTR | - ]
      |<--------------- ExtId (29 bit) ------------>|
```

1. **Tách bit `IDE` (Identifier Extension — bit số 2):**
   ```c
   RxMessage->IDE = (uint8_t)0x04 & CANx->sFIFOMailBox[FIFONumber].RIR;
   ```
   * `0x04` = `0b0000_0100` (chỉ bit `2` bằng `1`).
   * Phép `&` che hết 31 bit còn lại (để ID hay RTR không lọt vào), chỉ giữ nguyên giá trị bit `2`.
   * Kết quả chỉ có thể là `0x00` hoặc `0x04`.
   * **Lưu ý tinh tế:** Hàm cố tình **không** dịch phải `>> 2` thành `0` hoặc `1`, vì trong [`stm32f10x_can.h: L412-L413`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/inc/stm32f10x_can.h#L412-L413), macro được định nghĩa theo đúng trọng số tại bit `2`:
     ```c
     #define CAN_Id_Standard             ((uint32_t)0x00000000)  /*!< Standard Id */
     #define CAN_Id_Extended             ((uint32_t)0x00000004)  /*!< Extended Id */
     ```

2. **Tách `StdId` (11-bit Standard ID — nằm ở bit `31..21`):**
   ```c
   RxMessage->StdId = (uint32_t)0x000007FF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 21);
   ```
   * **Bước 1 (`RIR >> 21`):** Trượt toàn bộ 11 bit của `STID` từ vị trí `21..31` tụt xuống vị trí thấp nhất `0..10`.
   * **Bước 2 (`0x000007FF & ...`):** `0x7FF` = `0b0111_1111_1111` (11 bit `1` liên tiếp). Phép `&` giữ đúng 11 bit `0..10`, cắt bỏ mọi bit dư phía trên $\rightarrow$ ra giá trị số nguyên chuẩn của CAN ID (`0x000` đến `0x7FF`).

3. **Tách `ExtId` (29-bit Extended ID — nằm ở bit `31..3`):**
   ```c
   RxMessage->ExtId = (uint32_t)0x1FFFFFFF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 3);
   ```
   * **Bước 1 (`RIR >> 3`):** Trượt bỏ 3 bit thấp (`bit 0, RTR, IDE`), kéo 29 bit `ExtId` xuống vị trí `0..28`.
   * **Bước 2 (`0x1FFFFFFF & ...`):** `0x1FFFFFFF` = 29 bit `1` liên tiếp $\rightarrow$ lấy trọn vẹn 29 bit Extended ID.

4. **Tách bit `RTR` (Remote Transmission Request — bit số 1):**
   ```c
   RxMessage->RTR = (uint8_t)0x02 & CANx->sFIFOMailBox[FIFONumber].RIR;
   ```
   * `0x02` = `0b0010` (bit `1`). Giữ nguyên bit `1` để so sánh trực tiếp với `CAN_RTR_Data` (`0x00`) hoặc `CAN_RTR_Remote` (`0x02`) tại [`stm32f10x_can.h: L424-L425`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/inc/stm32f10x_can.h#L424-L425).

> 🔍 **Câu hỏi nâng cao: Tại sao `RIR >> 3` (hoặc `RIR >> 21`) với `uint32_t` đã tự điền `0` vào các bit cao rồi mà vẫn phải viết thêm `& 0x1FFFFFFF` (hoặc `& 0x000007FF`)?**  
> Về mặt toán học trên kiểu `uint32_t`, `(RIR >> 3)` đúng là đã cho kết quả giống hệt `0x1FFFFFFF & (RIR >> 3)`. Tuy nhiên, trong driver nhúng chuẩn công nghiệp vẫn viết thêm phép `&` vì **4 lý do kỹ thuật**:
> 1. **Chống lỗi dịch số học (Arithmetic Right Shift):** Nếu biến nguồn vô tình là số có dấu (`int32_t`) và bit 31 bằng `1`, phép `>> 3` sẽ nhồi toàn số `1` vào 3 bit cao (`0xE0000000`). Phép `& 0x1FFFFFFF` là lớp khiên bảo vệ bắt buộc ép 3 bit cao về `0`.
> 2. **Thống nhất 1 công thức chung (`MASK & (REG >> POS)`):** Với các trường nằm ở *giữa* thanh ghi (như `FMI` ở bit `8..15` của `RDTR` hay `Data[1]` ở bit `8..15` của `RDLR`), phía trên còn nhiều bit dữ liệu khác nên **bắt buộc** phải `& 0xFF` mới cắt sạch được. ST giữ nguyên một khuôn mẫu cho mọi trường.
> 3. **Tự tài liệu hóa (Self-Documenting):** Người đọc nhìn `0x1FFFFFFF` biết ngay `ExtId` rộng **29 bit**, nhìn `0x000007FF` biết ngay `StdId` rộng **11 bit** mà không cần tra lại datasheet.
> 4. **Không tốn thêm hiệu năng:** Khi biên dịch với tối ưu (`-O2`), trình biên dịch GCC nhận biết `uint32_t >> 3` đã sạch 3 bit cao và tự động lược bỏ lệnh `AND` thừa trong Assembly.

---

### 2.2 Nhóm 2: Giải Nén Thanh Ghi Độ Dài & Bộ Lọc `RDTR` (32-bit)

Bản đồ bit của `RDTR` theo [`stm32f10x.h: L6397-L6399`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L6397-L6399):

```text
Bit:   31 .......... 16 | 15 ...... 8 | 7 ... 4 | 3 ... 0
      [   TIME (16b)    |  FMI (8b)   |    -    | DLC (4b) ]
```

* `RxMessage->DLC = (uint8_t)0x0F & CANx->sFIFOMailBox[FIFONumber].RDTR;` ([`L689`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L689))  
  `0x0F` (`0b1111`) giữ lại đúng 4 bit thấp `0..3` biểu diễn số byte dữ liệu (`0..8`), che bỏ 28 bit cao phía trên.
* `RxMessage->FMI = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDTR >> 8);` ([`L691`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L691))  
  `FMI` (Filter Match Index) nằm ở byte thứ hai (bit `8..15`). Dịch phải `>> 8` đưa về bit `0..7`, rồi `& 0xFF` (`0b1111_1111`) cắt lấy đúng 1 byte (8 bit).

---

### 2.3 Nhóm 3: "Cắt Lát" 8 Byte Dữ Liệu Từ `RDLR` & `RDHR`

Theo [`stm32f10x.h: L6401-L6411`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L6401-L6411), 8 byte payload CAN được nhồi 4 byte vào `RDLR` (Low) và 4 byte vào `RDHR` (High):

```text
RDLR: [ Data[3] (31..24) | Data[2] (23..16) | Data[1] (15..8) | Data[0] (7..0) ]
RDHR: [ Data[7] (31..24) | Data[6] (23..16) | Data[5] (15..8) | Data[4] (7..0) ]
```

Các dòng [`L693-L700`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L693-L700) chỉ làm một việc lặp đi lặp lại: **dịch byte muốn lấy về vị trí `0..7` (`>> 0/8/16/24`), rồi `& 0xFF` để cắt đúng lát 8-bit đó** gán vào `RxMessage->Data[0..7]`.

---

### 2.4 Nhóm 4: Nâng Cờ Lên `1` Để Giải Phóng Hardware FIFO

```c
if (FIFONumber == CAN_FIFO0)
{
  CANx->RF0R |= CAN_RF0R_RFOM0;
}
else /* FIFONumber == CAN_FIFO1 */
{
  CANx->RF1R |= CAN_RF1R_RFOM1;
}
```

* Theo [`stm32f10x.h: L6272, L6278`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L6272-L6278):
  `CAN_RF0R_RFOM0` và `CAN_RF1R_RFOM1` đều có giá trị `((uint8_t)0x20)` = `1 << 5` (bit số `5`).
* **Đây mới là phép nâng cờ lên `1`:** Sau khi CPU đã chép xong toàn bộ thông tin bản tin CAN ra `RxMessage` trong RAM, phần mềm ghi bit `RFOM0`/`RFOM1` lên `1` để ra lệnh cho phần cứng bxCAN giải phóng ngăn đầu hàng đợi FIFO, nhường chỗ cho bản tin kế tiếp. *(Phần cứng sẽ tự động hạ bit này về `0` khi giải phóng hoàn tất).*

---

## 3. Khi Nào Dịch Phải (`>>`), Khi Nào Dịch Trái (`<<`)? — Quy Trình Đọc vs Ghi Trường Nhiều Bit

> 💡 **Quy tắc nhớ nhanh:**
> * **Đọc từ thanh ghi ra biến (Unpack):** **Dịch phải (`>>`)** để kéo cụm bit từ trên cao tụt về sát bit `0`.
> * **Ghi từ biến vào thanh ghi (Pack):** **Dịch trái (`<<`)** để đẩy giá trị từ vị trí thấp lên đúng ô bit trên cao.

### 3.1 Khi nào dùng DỊCH PHẢI (`>>`)?
Dùng khi cụm bit cần đọc đang nằm ở vị trí cao trên thanh ghi (ví dụ bit `21..31` hoặc `8..15`). Bạn cần kéo nó tụt xuống bắt đầu từ bit `0` rồi `& MASK`:
* Ví dụ trong [`CAN_Receive()`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L680): `RxMessage->StdId = 0x000007FF & (RIR >> 21);`  
  *(Nếu không `>> 21`, giá trị `StdId = 1` đang đứng ở bit `21` sẽ bị đọc nhầm thành $2^{21} = 2.097.152$).*

### 3.2 Khi nào dùng DỊCH TRÁI (`<<`) & Quy Trình 3 Bước Khi GHI Vào Thanh Ghi
Dùng `<<` trong 3 tình huống chính:
1. **Đóng gói / Ghi trường nhiều bit vào thanh ghi (`CAN_Transmit`):** Đẩy giá trị lên đúng ô quy định trên thanh ghi.
2. **Ghép các byte nhỏ thành biến lớn (`Fls.c`):** Tại [`Fls.c: L516-L517`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L516-L517), ghép 2 byte `uint8_t` thành 1 half-word `uint16_t`:
   ```c
   uint16_t dataHalfWord = (uint16_t)(Fls_Global.writeSourcePtr[bytesWritten]) |
                           ((uint16_t)(Fls_Global.writeSourcePtr[bytesWritten + 1]) << 8);
   ```
3. **Tạo mặt nạ cờ tại vị trí `N` (`1 << N`):** Ví dụ `PENDING_WRITE_JOB = 1 << 1` ([`Fee.c: L334`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L334)).

#### ⚠️ Lưu ý sống còn khi GHI một trường nhiều bit vào thanh ghi đang có dữ liệu cũ
Khác với bật 1 cờ đơn lẻ (`REG |= (1 << POS)`), khi ghi một giá trị nhiều bit (như `StdId` 11-bit hay `DLC` 4-bit) vào thanh ghi đang chứa các cấu hình khác, **bắt buộc phải làm đủ 3 bước (Dọn chỗ $\rightarrow$ Dịch trái $\rightarrow$ Đổ vào)**:

```c
REG &= ~(FIELD_MASK << POS);   // Bước 1: Dọn sạch các bit cũ ở ô đó về 0 (giữ nguyên các ô khác)
REG |=  (val << POS);          // Bước 2 & 3: Dịch trái val lên đúng ô POS rồi nạp vào bằng |=
```
*(Lý do: phép `|=` chỉ nâng bit `0` lên `1`, không thể hạ bit `1` cũ xuống `0`; nếu không dọn chỗ trước bằng `&=`, dữ liệu cũ và mới sẽ trộn lẫn vào nhau).*

**Bằng chứng đối xứng trong [`CAN_Transmit()`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L545-L573):**
```c
/* Set up the Id */
CANx->sTxMailBox[transmit_mailbox].TIR &= TMIDxR_TXRQ;              // Bước 1: Dọn sạch bit 1..31 về 0
...
CANx->sTxMailBox[transmit_mailbox].TIR |= ((TxMessage->StdId << 21) | // Bước 2 & 3: Dịch trái lên bit 21..31 rồi |=
                                            TxMessage->RTR);
...
/* Set up the DLC */
CANx->sTxMailBox[transmit_mailbox].TDTR &= (uint32_t)0xFFFFFFF0;    // Bước 1: Dọn sạch 4 bit thấp 0..3
CANx->sTxMailBox[transmit_mailbox].TDTR |= TxMessage->DLC;          // Bước 2 & 3: Đổ DLC vào 4 bit 0..3
```
*(Riêng khi ghi đè mới hoàn toàn cả thanh ghi 32-bit mà không cần giữ bit cũ nào, như `TDLR`/`TDHR` ở [`stm32f10x_can.c: L566-L573`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L566-L573), dùng thẳng phép gán `=` kết hợp `<<` và `|`).*

---

## 4. Liên Hệ Mở Rộng Trong AUTOSAR BSW (`Fee.c` & `Fls.c`)

Kiến thức 4 mẫu câu bitwise ở Mục 1 xuất hiện xuyên suốt trong các tầng BSW của dự án:

1. **Dùng bit-flag quản lý nhiều trạng thái song song trong 1 biến `uint8` (`Fee.c`):**
   Tại [`Fee.c: L331-L339`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L331-L339), mỗi loại tác vụ chiếm 1 vị trí bit riêng trong biến `AdminFls.pendingJob`:
   ```c
   enum {
   	NO_JOB = 0,
   	PENDING_READ_JOB = 1 << 0,
   	PENDING_WRITE_JOB = 1 << 1,
   	PENDING_ERASE_JOB = 1 << 2,
   	PENDING_FORCED_GARBAGE_COLLECT_JOB = 1 << 3,
   	PENDING_GARBAGE_COLLECT_JOB = 1 << 4,
   };
   ```
   * **Nâng cờ yêu cầu ghi:** `AdminFls.pendingJob |= PENDING_WRITE_JOB;` ([`Fee.c: L1541`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L1541)) $\rightarrow$ bật bit `1` lên `1`, không làm mất các cờ `PENDING_READ_JOB` hay `PENDING_ERASE_JOB` đang có sẵn.
   * **Kiểm tra cờ:** `if(AdminFls.pendingJob & PENDING_WRITE_JOB)` ([`Fee.c: L1324`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L1324)).
   * **Xóa cờ khi xong việc:** `AdminFls.pendingJob &= ~PENDING_WRITE_JOB;` ([`Fee.c: L1027`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/memory/Fee/Fee.c#L1027)) $\rightarrow$ hạ đúng bit `1` về `0`.

2. **Điều khiển thanh ghi Flash Controller FPEC (`Fls.c`):**
   Trong [`Fls_LL_ProgramHalfWord_RAM()`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L178-L205):
   * **Bật chế độ ghi (`Set`):** `FLASH->CR |= FLASH_CR_PG;` ([`Fls.c: L186`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L186)).
   * **Chờ phần cứng bận (`Test`):** `while ((FLASH->SR & FLASH_SR_BSY) != 0) { }` ([`Fls.c: L192`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L192)).
   * **Tắt chế độ ghi (`Clear`):** `FLASH->CR &= ~FLASH_CR_PG;` ([`Fls.c: L202`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L202)).

---

## 5. Quy Tắc Đọc Nhanh Trong 3 Giây (Cheat Sheet)

Khi đọc bất kỳ dòng code thao tác bit nào trong driver vi điều khiển, chỉ cần nhìn vào **vế trái dấu `=` và toán tử**:
1. Thấy **`REG |= MASK;`** $\rightarrow$ **Đang bật / nâng cờ lên `1`** vào thanh ghi.
2. Thấy **`REG &= ~MASK;`** $\rightarrow$ **Đang tắt / hạ cờ về `0`** trên thanh ghi.
3. Thấy **`if (REG & MASK)`** $\rightarrow$ **Đang soi xem cờ có đang bằng `1` không** (không sửa thanh ghi).
4. Thấy **`bien = MASK & (REG >> POS);`** $\rightarrow$ **Đang đọc & tách trường dữ liệu** từ thanh ghi ra biến RAM (dịch phải `>>`).
5. Thấy **`REG &= ~(MASK << POS); REG |= (val << POS);`** $\rightarrow$ **Đang ghi trường nhiều bit** vào thanh ghi (dọn ô cũ $\rightarrow$ dịch trái `<<` $\rightarrow$ đổ vào).
