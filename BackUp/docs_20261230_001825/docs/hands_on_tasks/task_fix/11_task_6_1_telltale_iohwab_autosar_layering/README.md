# Task Fix 11: Chuẩn Hóa Phân Tầng `Telltale` Theo AUTOSAR Classic (`SWC -> RTE -> IoHwAb -> MCAL Dio`)

> **Mục tiêu:** Loại bỏ hành vi gọi tắt từ `Rte_SwcTelltale.c` xuống MCAL `Dio_WriteChannel`, tách riêng tầng **ECU Abstraction (`IoHwAb`)** theo đúng chuẩn AUTOSAR Classic và [`rule.md`](../rule.md).  
> **Bản vá diff đầy đủ:** [`fix.diff`](./fix.diff) (`src_before/` $\rightarrow$ `src_after/`)

---

## 1. Bối Cảnh & Lỗ Hổng Kiến Trúc Trước Khi Sửa

Trước bản vá, [`Rte_SwcTelltale.c`](./src_before/Rte_SwcTelltale.c) chứa trực tiếp:
- `#include "Dio.h"` (phụ thuộc trực tiếp vào header MCAL).
- Mảng ánh xạ kênh phần cứng `TellatleChannel[eTelltaleMax]` (`DIO_CHL_TelltaleTPMS` .. `DIO_CHL_TelltaleAirbag`).
- Lời gọi trực tiếp `Dio_WriteChannel(TellatleChannel[i],TellatleLevel[TelltaleStatus[i]]);` bên trong `Swc_TelltaleManager()`.

```text
[TRƯỚC KHI SỬA — Đi tắt trong dự án as]
  Telltale_run() [Swc_Telltale.c]
        │  Rte_Write_Telltale_*
        ▼
  Swc_TelltaleManager() [Rte_SwcTelltale.c]  ──(#include "Dio.h"!)──►  Dio_WriteChannel [MCAL Dio.c]

[SAU KHI SỬA — Chuẩn AUTOSAR Classic]
  Telltale_run() [Swc_Telltale.c]            (Application SWC — 100% sạch khỏi MCAL)
        │  Rte_Write_Telltale_*
        ▼
  Swc_TelltaleManager() [Rte_SwcTelltale.c]  (Logic PWM 5ms — chỉ #include "IoHwAb_Telltale.h")
        │  IoHwAb_SetTelltale(id, level)
        ▼
  IoHwAb_SetTelltale [IoHwAb_Telltale.c]     (ECU Abstraction — duy nhất nơi biết DIO_CHL_* & Dio.h)
        │  Dio_WriteChannel(TelltaleChannel[telltaleId], (Dio_LevelType)level);
        ▼
  Dio_WriteChannel [MCAL Dio.c]              (MCAL — Read-Modify-Write lên GPIOx->ODR / Dio_Reg.Level[])
```

---

## 2. Danh Sách Tệp Đã Thay Đổi

| Tệp | Hành Động | Tầng Kiến Trúc (`rule.md`) | Vai Trò Sau Bản Vá |
| :--- | :---: | :--- | :--- |
| [`as/com/as.infrastructure/include/IoHwAb_Telltale.h`](../../../../as/com/as.infrastructure/include/IoHwAb_Telltale.h) | Tạo mới | ECU Abstraction API | Khai báo `IoHwAb_TelltaleIdType` và prototype `IoHwAb_SetTelltale`. |
| [`as/com/as.application/common/iohwab/IoHwAb_Telltale.c`](../../../../as/com/as.application/common/iohwab/IoHwAb_Telltale.c) | Tạo mới | ECU Abstraction (IoHwAb) | Giữ mảng tĩnh `TelltaleChannel[eTelltaleMax]`, kiểm tra biên (`telltaleId < eTelltaleMax` và `level` là `IOHWAB_LOW`/`IOHWAB_HIGH`), gọi duy nhất xuống `Dio_WriteChannel`. |
| [`as/com/as.application/swc/telltale/Rte_SwcTelltale.c`](../../../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c) | Sửa đổi | RTE / SWC Adapter | Bỏ `#include "Dio.h"`, bỏ `eTelltale*` trùng lặp, bỏ `TellatleChannel[]`, đổi `Dio_LevelType` sang `IoHwAb_LevelType` (`IOHWAB_LOW`/`IOHWAB_HIGH`), gọi `IoHwAb_SetTelltale`. |
| [`as/com/as.application/common/SConscript`](../../../../as/com/as.application/common/SConscript) | Sửa đổi | Build System | Thêm `if('RTE_SWC_TELLTALE' in MODULES): objs += Glob('iohwab/*.c')`. |

---

## 3. Bằng Chứng Build & Kiểm Thử (Verification)

1. **Kiểm tra phụ thuộc tĩnh (`swc/telltale/*.c`):**
   - Tìm `Dio.h|Dio_WriteChannel|Dio_ChannelType|Dio_LevelType|DIO_CHL_`: **`0`** kết quả (đã tách sạch 100%).
2. **Host Unit Test (`gcc -Wall -Wextra -Werror`):**
   - Biên dịch mã nguồn thật `Rte_SwcTelltale.c` + `IoHwAb_Telltale.c` + `board.posix/common/Dio_Cfg.h`: **0 warning, 0 error**.
   - Kết quả chạy:
     - `[PASS]` Từ chối `eTelltaleMax` và `level` bằng `2u`, trả về `E_NOT_OK`, `0` lần gọi `Dio_WriteChannel`.
     - `[PASS]` `IoHwAb_SetTelltale(eTelltaleAirbag, IOHWAB_HIGH)` trả `E_OK`, ghi `DIO_CHL_TelltaleAirbag (9)` bằng `STD_HIGH`.
     - `[PASS]` Luồng đầu-cuối `Rte_Write_Telltale_*` $\rightarrow$ `Swc_TelltaleManager()` $\rightarrow$ `IoHwAb_SetTelltale` $\rightarrow$ `Dio_WriteChannel` qua ticks `1..34` (`OnOff_On`, `OnOff_Off`, `OnOff_3Hz`) hoạt động đúng.
3. **ARM Cortex-M3 Cross-Compile (`arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Wall -Wextra -Werror -c`):**
   - `Rte_SwcTelltale.o`: exit code **`0`**
   - `IoHwAb_Telltale.o`: exit code **`0`**
4. **Lưu ý môi trường `scons` toàn cục (lỗi tồn tại sẵn, không thuộc phạm vi bản vá này):**
   - `BOARD="posix"`: thiếu thư viện `gtk+-3.0` (`pkg-config`) trên Windows host.
   - `BOARD="stm32f107vc"`: `building.py` báo `too much arxml specified!` do file `as/com/as.application/common/autosar_tree.arxml` nằm cạnh `autosar.arxml`.

---

## 4. Báo Cáo Review (`autosar-review`)

- [x] **Quy tắc 1 (Generated Code Protection):** Không sửa bất kỳ file nào trong `as/build/.../config/`.
- [x] **Quy tắc 2 (Source of Truth):** Không thay đổi ID kênh hay chu kỳ OS; giữ nguyên ánh xạ `DIO_CHL_Telltale*` từ `Dio_Cfg.h`.
- [x] **Quy tắc 3 (5 Vùng Mã Nguồn):** Tách `IoHwAb` ra `as/com/as.application/common/iohwab/`, header API tại `as/com/as.infrastructure/include/IoHwAb_Telltale.h`, không nhét logic ứng dụng vào BSW lõi.
- [x] **Quy tắc 5 (Task Design):** Không tạo thêm OS Task mới.
- [x] **Quy tắc 6 (MISRA-C & Safety):** 100% mảng `static const`, không `malloc`, không đệ quy, có kiểm tra biên `telltaleId` và `level` trước khi gọi MCAL.
- **VERDICT:** **`APPROVED`** (**Confidence:** `HIGH`)
