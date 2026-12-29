# CHUYÊN ĐỀ BỔ TRỢ 08: Memory-Mapped I/O (MMIO) & Cơ Chế Bắt Tay Thanh Ghi Phần Cứng
## Nền Tảng Chung Cho Mọi Hệ Thống Embedded (Bare-Metal, FreeRTOS, Zephyr, Linux) & Cách AUTOSAR MCAL Đóng Gói Lên Trên

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Định vị:** Dành cho Embedded Software Engineer, MCAL/BSW Developer & Kỹ sư chuyển từ Linux/RTOS sang AUTOSAR  
> **Mã nguồn đối chiếu:** [`Port.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L98-L124), [`stm32f10x_can.c`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L173-L188), [`Mcu.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Mcu.c#L261-L307), [`Fls.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L178-L205)  
> **Vị trí tài liệu:** [`docs/supplementary_knowledge/08_MMIO_And_Hardware_Register_Handshake_Deep_Dive.md`](../../docs/supplementary_knowledge/08_MMIO_And_Hardware_Register_Handshake_Deep_Dive.md)

---

## Mục Lục

1. [Bản Chất Vật Lý: Memory-Mapped I/O (MMIO) *(Chung cho mọi Embedded)*](#1-bản-chất-vật-lý-memory-mapped-io-mmio-chung-cho-mọi-embedded)
2. [Hai Kiểu Phản Hồi Của Phần Cứng Khi CPU Ghi Thanh Ghi](#2-hai-kiểu-phản-hồi-của-phần-cứng-khi-cpu-ghi-thanh-ghi)
3. [Ba Ví Dụ Bắt Tay Thanh Ghi Thực Tế Trong Mã Nguồn `as`](#3-ba-ví-dụ-bắt-tay-thanh-ghi-thực-tế-trong-mã-nguồn-as)
4. [Phân Định Rõ: Phần Nào Chung Cho Mọi Embedded — Phần Nào Riêng Của AUTOSAR?](#4-phân-định-rõ-phần-nào-chung-cho-mọi-embedded--phần-nào-riêng-của-autosar)
5. [Địa Chỉ Thanh Ghi Cố Định, Không Gian 4GB & Cách Linker Xếp Biến/Hàm](#5-địa-chỉ-thanh-ghi-cố-định-không-gian-4gb--cách-linker-xếp-biếnhàm)
6. [Lưu Ý Sống Còn Khi Lập Trình MMIO (`volatile` & Timeout)](#6-lưu-ý-sống-còn-khi-lập-trình-mmio-volatile--timeout)

---

## 1. Bản Chất Vật Lý: Memory-Mapped I/O (MMIO) *(Chung cho mọi Embedded)*

Khi đọc code khởi tạo driver như `Port_Init` hay `Can_Init`, một câu hỏi rất tự nhiên xuất hiện:
> *"Khi hàm C ghi giá trị vào thanh ghi, làm sao phần cứng biết trạng thái của nó đang được yêu cầu cập nhật?"*

Câu trả lời nằm ở **mạch điện phần cứng bên trong con chip**, không hề có hệ điều hành hay “message request” nào ở giữa:

```text
  CPU thực thi lệnh ghi (STR) vào địa chỉ thanh ghi (VD: 0x40010800)
         │
         ▼ (Address Bus + Data Bus + tín hiệu Write Enable)
  ┌──────────────────────────┐
  │    Address Decoder       │  ──► Khớp dải 0x40010800 -> bật tín hiệu chọn GPIOA
  └────────────┬─────────────┘
               ▼
  ┌──────────────────────────┐
  │ Flip-Flop thanh ghi GPIO │  ──► Chốt giá trị mới ngay lập tức -> đổi hướng chân / mức áp
  └──────────────────────────┘
```

- **Thanh ghi ngoại vi KHÔNG phải ô nhớ RAM bình thường.** Trình giải mã địa chỉ (*Address Decoder*) nối từng địa chỉ trong vùng ngoại vi (`Peripheral Space`, ví dụ `0x40000000`–`0x5FFFFFFF` trên ARM Cortex-M) thẳng vào các **mạch chốt Flip-Flop** điều khiển trực tiếp khối chức năng (GPIO, CAN, PLL, Flash, Timer, ADC...).
- **Vì sao gọi là *Memory-Mapped*?** Vì CPU dùng **cùng một bộ lệnh đọc/ghi bộ nhớ (`LDR` / `STR`)** như đọc/ghi RAM, nhưng đích đến là phần cứng ngoại vi chứ không phải ô nhớ lưu dữ liệu.

> **Lưu ý tránh nhầm lẫn về `.text`, `.data` và `.rodata` khi khởi động MCU:**  
> - **`.text` (mã lệnh chương trình):** Trên MCU chạy Bare-Metal / RTOS / AUTOSAR Classic, CPU chạy trực tiếp trên Flash (*XIP — Execute-In-Place*), **không** copy `.text` lên RAM.  
> - **`.data` / `.bss`:** Được `reset_handler` copy từ Flash lên RAM (`.data`) và xóa trắng về `0` (`.bss`) trước khi vào `main()`.  
> - **`.rodata` (bảng cấu hình `const` như `PortConfigData`):** Nằm yên trong Flash; hàm `Port_Init` đọc thẳng từ Flash rồi ghi sang địa chỉ thanh ghi MMIO.

---

## 2. Hai Kiểu Phản Hồi Của Phần Cứng Khi CPU Ghi Thanh Ghi

Không phải khối phần cứng nào cũng đổi trạng thái xong ngay trong 1 nhịp clock. Tùy mức độ phức tạp, phần cứng có 2 cơ chế:

| Kiểu Phản Hồi | Bản Chất Phần Cứng | Ví Dụ Điển Hình | Cách Phần Mềm Xử Lý |
| :--- | :--- | :--- | :--- |
| **1. Chốt tức thì (*Instant Latch*)** | Mạch chốt Flip-Flop nối thẳng ra bộ MUX / cổng ra. Ghi bit là có tác dụng ngay trong vài chu kỳ clock. | `GPIOx->CRL`, `GPIOx->CRH`, `GPIOx->ODR` (`Port_Init`, `Dio_WriteChannel`) | Ghi thẳng 1 lần rồi đi tiếp, không cần chờ cờ xác nhận. |
| **2. Bắt tay Yêu cầu / Xác nhận (*Handshake*)** | Ngoại vi đang hoạt động liên tục (bus truyền thông, mạch tương tự PLL, bơm điện áp cao Flash) nên **không cho đổi nóng tức thì**. | `bxCAN` (`INRQ`/`INAK`), `PLL` (`PLLON`/`PLLRDY`), `Flash FPEC` (`PG`/`BSY`) | Ghi **bit yêu cầu** → vòng lặp `while` chờ phần cứng bật/tắt **bit xác nhận** (luôn kèm timeout khi có thể). |

---

## 3. Ba Ví Dụ Bắt Tay Thanh Ghi Thực Tế Trong Mã Nguồn `as`

### 3.1 Ví dụ 1 — Chốt tức thì: `Port_Init` *(Chuẩn AUTOSAR bọc trên MMIO)*
Tại [`as/com/as.infrastructure/arch/stm32f1/mcal/Port.c:L103-L115`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L103-L115), CPU ghi thẳng giá trị cấu hình từ bảng `const PortConfigData` (Flash) vào địa chỉ thanh ghi GPIO trong `GpioBaseAddr[]` và `GpioODRAddr[]`:

```c
  for (uint8_t i = 0; i < configType->padCnt; i++)
  {
	  /* Configure pin. */
	  gpioAddr = GpioBaseAddr[i];
	  //*((GpioPinCnfMode_Type *)gpioAddr) = configType->padConfig[i];
	  *(uint32 *)gpioAddr = *(uint32 *)&configType->padConfig[i];
	  *(1+(uint32 *)gpioAddr) = *(1+(uint32 *)&configType->padConfig[i]);

	  /* Set default output level. */
	  gpioAddr = GpioODRAddr[i];
	  *((GpioPinOutLevel_Type *)gpioAddr) = configType->outConfig[i];
  }
```
*Điều kiện tiên quyết:* Xung clock của các cổng GPIO phải được `Mcu_InitClock` bật trước đó — nếu không có clock thì mạch chốt Flip-Flop của ngoại vi sẽ phớt lờ lệnh ghi.

### 3.2 Ví dụ 2 — Bắt tay 2 chiều: `bxCAN` (`INRQ` ↔ `INAK`)
Bộ điều khiển CAN đang tham gia bus không thể bị sửa baudrate ngay giữa lúc đang nhận/phát một khung tin. Tại [`stm32f10x_can.c:L173-L188`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L173-L188), phần mềm phải **xin phép vào chế độ khởi tạo** rồi chờ phần cứng xác nhận:

```c
  CANx->MCR &= (~(uint32_t)CAN_MCR_SLEEP);

  /* Request initialisation */
  CANx->MCR |= CAN_MCR_INRQ ;

  /* Wait the acknowledge */
  while (((CANx->MSR & CAN_MSR_INAK) != CAN_MSR_INAK) && (wait_ack != INAK_TIMEOUT))
  {
    wait_ack++;
  }

  /* Check acknowledge */
  if ((CANx->MSR & CAN_MSR_INAK) != CAN_MSR_INAK)
  {
    InitStatus = CAN_InitStatus_Failed;
  }
```
Sau khi nạp xong baudrate và filter, phần mềm làm ngược lại tại [`stm32f10x_can.c:L259-L272`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c#L259-L272): xóa bit `CAN_MCR_INRQ` và chờ phần cứng hạ bit `CAN_MSR_INAK` về `0` mới chính thức Online:

```c
    /* Request leave initialisation */
    CANx->MCR &= ~(uint32_t)CAN_MCR_INRQ;

   /* Wait the acknowledge */
   wait_ack = 0;

   while (((CANx->MSR & CAN_MSR_INAK) == CAN_MSR_INAK) && (wait_ack != INAK_TIMEOUT))
   {
     wait_ack++;
   }

    /* ...and check acknowledged */
    if ((CANx->MSR & CAN_MSR_INAK) == CAN_MSR_INAK)
    {
      InitStatus = CAN_InitStatus_Failed;
    }
```

### 3.3 Ví dụ 3 — Bắt tay cờ bận: `Flash FPEC` (`PG` + `BSY`) & `PLL` (`PLLON` + `PLLRDY`)
Khi nạp Flash nội trong hàm chạy trên SRAM [`Fls.c:L178-L205`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L178-L205), phần cứng tự bật cờ `FLASH_SR_BSY` trong lúc mạch bơm cao áp ghi cell nhớ, và tự hạ về `0` khi xong:

```c
    /* Chờ giải phóng bit Busy */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }

    /* Bật bit PG (Programming) */
    FLASH->CR |= FLASH_CR_PG;

    /* Ghi 16-bit dữ liệu vào địa chỉ Flash vật lý */
    *(__IO uint16_t*)Address = Data;

    /* Vòng lặp chờ ghi hoàn tất (chạy hoàn toàn trong SRAM!) */
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { }
```
Tương tự, với mạch nhân tần số **PLL** (*Phase-Locked Loop*), `Mcu_InitClock` bật thạch anh ngoài và PLL, rồi `EcuM_AL_DriverInitOne` chờ `while (Mcu_GetPllStatus() != MCU_PLL_LOCKED)` (kiểm tra bit `PLLRDY` phần cứng) trước khi gọi `Mcu_DistributePllClock()` chuyển `SYSCLK` sang `72MHz`.

---

## 4. Phân Định Rõ: Phần Nào Chung Cho Mọi Embedded — Phần Nào Riêng Của AUTOSAR?

| Lớp Kiến Trúc | *(Chung cho mọi Embedded)*<br>Bare-Metal / FreeRTOS / Zephyr / Linux | *(Riêng của AUTOSAR Classic)* |
| :--- | :--- | :--- |
| **Cách CPU giao tiếp phần cứng** | **MMIO** (đọc/ghi địa chỉ thanh ghi, bắt tay cờ `INAK`, `PLLRDY`, `BSY`). | **Giống hệt** — vẫn dùng MMIO bên trong tầng MCAL. |
| **Đóng gói & đặt tên API** | Tự do theo hãng chip/OS (`HAL_GPIO_Init`, `gpio_pin_configure`, `ioremap` + `writel`...). | Chuẩn hóa cứng tên hàm & chữ ký (`Port_Init`, `Mcu_InitClock`, `Can_Init`, `Fls_Init`) để **giữ nguyên code tầng trên khi đổi hãng chip**. |
| **Thứ tự khởi tạo & cấu hình** | Tự gọi tay trong `main()` hoặc probe tự động qua Device Tree (Linux). | Gom về `EcuM` (`DriverInitZero/One/Two/Three`), tách cấu hình ra `*_PBcfg.c` sinh từ ARXML và chặn lỗi tham số/trạng thái qua `DET`. |

**Một câu chốt:** *Cơ chế MMIO và bắt tay thanh ghi là kiến thức gốc của cả ngành Embedded; AUTOSAR chỉ chuẩn hóa lớp vỏ quản lý bên trên (tên hàm, cấu hình tách rời, kiểm tra `DET`, thứ tự gọi qua `EcuM`).*

---

## 5. Địa Chỉ Thanh Ghi Cố Định, Không Gian 4GB & Cách Linker Xếp Biến/Hàm

### 5.1 Địa chỉ thanh ghi cố định trên silicon *(MCU vs Linux)*
- **Địa chỉ vật lý của thanh ghi luôn cố định vĩnh viễn** do hãng sản xuất chip (ST, Infineon, NXP, Renesas...) hàn cứng vào mạch *Address Decoder* và ghi trong *Reference Manual*.
  - **Trên MCU (Bare-Metal / RTOS / AUTOSAR Classic — không có MMU):** Driver ghi thẳng vào địa chỉ vật lý cố định qua macro `#define` con trỏ struct. Trong AUTOSAR, các con số `0x4001xxxx` này bị cô lập kín trong tầng MCAL nên `BSW`, `RTE`, `SWC` phía trên không bao giờ biết tới.
  - **Trên SoC chạy Linux (có MMU):** Địa chỉ vật lý vẫn cố định y hệt, nhưng driver khai báo trong Device Tree rồi gọi `ioremap` để ánh xạ sang **địa chỉ ảo** do kernel cấp phát.

### 5.2 Vì sao địa chỉ thanh ghi không lẫn với biến hay hàm?
Hãng thiết kế CPU (ARM Cortex-M) và hãng chip chia sẵn không gian địa chỉ 32-bit (4GB) thành các vùng tách biệt hoàn toàn:

```text
  0x00000000 ── 0x1FFFFFFF : VÙNG MÃ LỆNH (Flash)       -> Hàm (.text), hằng const (.rodata)
  0x20000000 ── 0x3FFFFFFF : VÙNG DỮ LIỆU (SRAM)        -> Biến (.data, .bss), Stack
  0x40000000 ── 0x5FFFFFFF : VÙNG NGOẠI VI (MMIO)       -> Thanh ghi GPIO, CAN, Timer, SPI...
  0xE0000000 ── 0xFFFFFFFF : VÙNG LÕI CPU (System)      -> NVIC, SysTick, SCB->VTOR, MPU...
```

- **Vì sao `.lds` chỉ khai báo `FLASH` và `RAM` còn thanh ghi chỉ là `#define`?**  
  - Biến và hàm **cần Linker tự cấp phát/xếp chỗ** nên phải khai báo vùng `FLASH` (`0x00000000`, `256K`) và `RAM` (`0x20000000`, `64K`) trong [`linker-app.lds#L8-L12`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L8-L12).
  - Thanh ghi ngoại vi và lõi CPU **đã có sẵn địa chỉ trên silicon** nên Linker không xếp chỗ cho chúng — trong mã nguồn C chúng chỉ là các macro `#define` ép kiểu số nguyên thành con trỏ struct.
- **Trường hợp duy nhất bị “chạm nhầm”:** Lỗi con trỏ hỏng (*wild pointer*) hoặc ép kiểu sai địa chỉ. Ngành ô tô chặn rủi ro này bằng **MISRA-C** (kiểm soát ép kiểu con trỏ) và **MPU** (cấm Task ứng dụng chạm vùng `0x40000000`–`0x5FFFFFFF`).

### 5.3 Bằng chứng nguyên văn `#define` trong dự án `as` (`stm32f107vc`)

**A. Vùng ngoại vi (`0x40000000`)** — [`stm32f10x.h#L1272-L1408`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h#L1272-L1408):
```c
#define FLASH_BASE            ((uint32_t)0x08000000) /*!< FLASH base address in the alias region */
#define SRAM_BASE             ((uint32_t)0x20000000) /*!< SRAM base address in the alias region */
#define PERIPH_BASE           ((uint32_t)0x40000000) /*!< Peripheral base address in the alias region */
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x10000)
#define CAN1_BASE             (APB1PERIPH_BASE + 0x6400)
#define GPIOA_BASE            (APB2PERIPH_BASE + 0x0800)
#define CAN1                ((CAN_TypeDef *) CAN1_BASE)
#define GPIOA               ((GPIO_TypeDef *) GPIOA_BASE)
```

**B. Vùng lõi CPU Cortex-M3 (`0xE000E000`)** — [`core_cm3.h#L1234-L1246`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/CMSIS/Include/core_cm3.h#L1234-L1246):
```c
#define SCS_BASE            (0xE000E000UL)                            /*!< System Control Space Base Address  */
#define SysTick_BASE        (SCS_BASE +  0x0010UL)                    /*!< SysTick Base Address               */
#define NVIC_BASE           (SCS_BASE +  0x0100UL)                    /*!< NVIC Base Address                  */
#define SCB_BASE            (SCS_BASE +  0x0D00UL)                    /*!< System Control Block Base Address  */
#define SCB                 ((SCB_Type       *)     SCB_BASE      )   /*!< SCB configuration struct           */
#define SysTick             ((SysTick_Type   *)     SysTick_BASE  )   /*!< SysTick configuration struct       */
#define NVIC                ((NVIC_Type      *)     NVIC_BASE     )   /*!< NVIC configuration struct          */
```

### 5.4 Cách Linker tính địa chỉ biến/hàm (`ORIGIN + offset`) & LMA vs VMA
Địa chỉ cuối cùng của mỗi biến hay hàm được Linker tính bằng **`Địa chỉ bắt đầu vùng nhớ (ORIGIN) + độ lệch cộng dồn (offset) + padding căn chỉnh (align)`**:
- **Hàm (`.text`) & hằng `const` (`.rodata`) → xếp vào `FLASH`** (`0x00000000` + offset). Ví dụ trên `stm32f107vc`: `.isr_vector` chiếm `0x00000000` (`0x400` bytes), nên `reset_handler` bắt đầu ngay sau tại `0x00000400`.
- **Biến (`.data`, `.bss`) & Stack → xếp vào `RAM`** (`0x20000000` + offset, đối chiếu [`stm32f107vc.map#L4635-L5123`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map#L4635-L5123)):
  - `__data_start__` tại `0x20000000` (offset `0x0`)
  - `Fls_LL_ErasePage_RAM` (`.ramtext`) tại `0x20000264` (offset `+0x264`)
  - `__bss_start__` (bằng `__data_end__`) tại `0x200002fc` (offset `+0x2fc`)
  - `__bss_end__` tại `0x20007f18`
  - `knl_system_stack_top` tại `0x20008320`
- **Riêng `.data` (và `.ramtext`) có 2 địa chỉ** vì dùng `.data : AT (__etext) { ... } > RAM`:
  1. **LMA (*Load Memory Address* — nơi cất giá trị gốc trong Flash khi mất điện):** `__etext` (`0x00012094`) + offset.
  2. **VMA (*Virtual Memory Address* — địa chỉ chạy thật trong RAM):** `0x20000000` + offset.  
  Khi bật nguồn, `reset_handler` copy dữ liệu từ **LMA** sang **VMA**; từ đó code C chỉ dùng địa chỉ **VMA** trên RAM.

---

## 6. Lưu Ý Sống Còn Khi Lập Trình MMIO (`volatile` & Timeout)

1. **Bắt buộc có `volatile` (hoặc `__IO`):** Nếu thiếu `volatile`, khi biên dịch ở mức tối ưu `-O2`/`-Os`, compiler thấy biến không đổi trong thân vòng lặp `while` nên sẽ chỉ đọc thanh ghi đúng 1 lần vào CPU register rồi **lặp vô tận** (hoặc xóa sạch lệnh ghi tưởng là dư thừa).
2. **Nên có bộ đếm `TIMEOUT` trong vòng lặp bắt tay:** Như ví dụ `INAK_TIMEOUT` ở `stm32f10x_can.c`, nếu phần cứng gặp lỗi (thiếu clock, hỏng transceiver, kẹt bus), vòng lặp không có timeout sẽ khóa cứng CPU cho đến khi Watchdog reset cả ECU.
3. **Đọc kỹ thứ tự bật/tắt bit trong Reference Manual:** Một số thanh ghi có quy tắc riêng như *Write-1-to-Clear* (ghi `1` để xóa cờ lỗi, ví dụ `FLASH->SR`), hoặc phải ghi chuỗi khóa mở (*Magic Keys* `FLASH_KEY1`/`FLASH_KEY2`) trước khi bit cấu hình có tác dụng.
