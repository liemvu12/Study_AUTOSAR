# Task Fix 12: Nâng Cấp ARXML Code Generator (`GenRte.py` + `GenIoHwAb.py`) Theo Chuẩn AUTOSAR Thương Mại

> **Bản vá đầy đủ (đã gộp thêm 4 file generated mẫu để tiện so sánh):** [`fix.diff`](./fix.diff) | **So sánh trực tiếp bằng Beyond Compare:** [`src_before/`](./src_before/) $\leftrightarrow$ [`src_after/`](./src_after/) | **Mẫu mã sinh ra:** [`generated_sample/`](./generated_sample/) | **Đối chiếu thẳng với bản viết tay cũ (`task_fix/11`):** [`generated_vs_handwritten.diff`](./generated_vs_handwritten.diff)

---

## 1. Ý Đồ Tổng Thể: Vì Sao Phải Làm `task_fix/12` Sau `task_fix/11`?

Ở **`task_fix/11`**, ta đã tách `Dio_WriteChannel` ra khỏi `Rte_SwcTelltale.c` và đặt vào `IoHwAb_Telltale.h/.c`. Tuy nhiên, bước đó **mới giải quyết được tầng code C** — còn **hợp đồng giao tiếp (`enum IoHwAb_TelltaleIdType`, `IoHwAb_SetTelltale`, bảng `TelltaleChannel[]`) vẫn phải viết tay (hard-code)**.

Trong một dự án AUTOSAR Classic thương mại (Vector DaVinci / EB tresos / ETAS ISOLAR):
- Kỹ sư **không** ngồi sửa tay `.h` để thống nhất enum/hàm giữa SWC và BSW.
- Mọi hợp đồng giao tiếp (Sender-Receiver, Client-Server), dây nối giữa các SWC (`Connector`), ánh xạ `Runnable -> Task`, và bảng ánh xạ kênh phần cứng (`IoHwAb`) đều phải nằm trong **ARXML (Single Source of Truth)**.
- **Code Generator** đọc ARXML, **kiểm tra lỗi thiết kế ngay lúc generate** (chưa cần compile), rồi tự sinh ra các file `*_Cfg.h/.c` và `Rte.c`.

> **🎯 Ý đồ của `task_fix/12`:** Biến luồng `Telltale` trong dự án học tập `as` chạy trọn vẹn đúng quy trình công nghiệp **ARXML $\rightarrow$ Validator $\rightarrow$ Generator $\rightarrow$ Generated C $\rightarrow$ Compile & Test**, để bạn mở Beyond Compare nhìn thấy tận mắt *từng dòng cấu hình XML biến thành code C như thế nào*.

```text
[autosar.arxml — Nguồn Chân Lý Duy Nhất]
  • <Rte>: DataTypeList, ConstantList, ClientServerInterfaceList, SwcList,
           ConnectorList (AssemblyConnector + DelegationConnector), TaskMappingList
  • <IoHwAb>: DigitalOutputList (Name, EnumName, DioChannelRef, ActiveLevel, DefaultLevel)
                          │
                          ▼  (ArGen.py — chạy khi sinh mã / scons -h)
          ┌───────────────┴───────────────────────────────────────┐
          ▼                                                       ▼
  [GenRte.py — Nâng cấp]                              [GenIoHwAb.py — Mới]
  • Kiểm tra Unconnected Port / lệch kiểu / chiều     • Kiểm tra thiếu DioChannelRef / trùng Enum
  • Sinh Rte_Cfg.h & Rte.c:                           • Sinh IoHwAb_Cfg.h & IoHwAb_Cfg.c:
    - Buffer tĩnh từ <ConstantList>                     - enum IoHwAb_TelltaleIdType
    - Rte_Write_* / Rte_Read_* (kiểm tra biên/NULL)     - IoHwAb_TelltaleChannel[] & DefaultLevel[]
    - Rte_Call_* định tuyến xuống IoHwAb_SetTelltale    - IoHwAb_Init() & IoHwAb_SetTelltale
    - Rte_Step_Rte_Runnable(tickMs) gọi Runnable
```

---

## 2. Giải Thích Chi Tiết Từng Thay Đổi & Ý Đồ Thiết Kế

### 2.1. [`building.py: L1308-L1309`](../../../../as/com/as.tool/config.infrastructure.system/building.py#L1308-L1309) — Bỏ qua `autosar_tree.arxml`
* **Đã làm:** Thêm 2 dòng `if(os.path.basename(str(obj))=='autosar_tree.arxml'): continue` trước vòng kiểm tra đuôi `.arxml`.
* **Ý đồ:** Trước đó, trong `as/com/as.application/common/` có cả `autosar.arxml` (file cấu hình gốc) lẫn `autosar_tree.arxml` (bản sạch phục vụ học tập/mở Tree View), khiến `scons` văng lỗi `too much arxml specified!`. Bỏ qua `autosar_tree.arxml` giúp giữ nguyên file tham khảo mà vẫn mở khóa được build flow.

### 2.2. [`autosar.arxml: L739-L814`](../../../../as/com/as.application/common/autosar.arxml#L739-L814) — Đưa toàn bộ hợp đồng & cấu hình về 1 nguồn duy nhất
* **Đã làm:** Mở rộng thẻ `<Rte>` và thêm mới thẻ `<IoHwAb>`:
  * `<ClientServerInterfaceList>`: khai báo interface dịch vụ `IoHwAb_Telltale_I` và operation `SetTelltale(telltaleId, level)` trỏ tới `ServerFunction="IoHwAb_SetTelltale"`. *(Ý đồ: thay thế việc "hai team tự bàn miệng rồi sửa chung `.h`".)*
  * `<Swc Name="Telltale">`: bổ sung đủ **10 port `Provide`** (`TPMS`, `LowOil`, `PosLamp`, `TurnLeft`, `TurnRight`, `AutoCruise`, `HighBeam`, `SeatbeltDriver`, `SeatbeltPassenger`, `Airbag`) thay vì chỉ 3 port như bản gốc `as`.
  * `<Swc Name="TelltaleManager">`: khai báo rõ 10 port `Require` nhận trạng thái đèn + 1 port `ClientServer` tên `IoHwAbTelltale`. *(Ý đồ: biến `TelltaleManager` thành 1 SWC thực thụ có hợp đồng giao tiếp rõ ràng.)*
  * `<ConnectorList>`: **10 `AssemblyConnector`** nối Sender-Receiver từ `Telltale` sang `TelltaleManager`, và **1 `DelegationConnector`** nối Client-Server từ `TelltaleManager.IoHwAbTelltale` xuống `IoHwAb_SetTelltale`. *(Ý đồ: mô phỏng đúng bước kéo dây nối Port trong DaVinci Developer.)*
  * `<TaskMappingList>`: ánh xạ `Telltale_run` (`20ms`) và `Swc_TelltaleManager` (`5ms`) vào cùng task `Rte_Runnable`. *(Ý đồ: mô phỏng bước Runnable-to-Task mapping để không phải viết tay bộ đếm chu kỳ trong `rte_basic.c`.)*
  * `<IoHwAb><DigitalOutputList>`: khai báo danh sách 10 đèn kèm `EnumName`, `DioChannelRef`, `ActiveLevel`, `DefaultLevel`. *(Ý đồ: khi đổi sơ đồ mạch hoặc đổi tên đèn chỉ sửa ở đây, tuyệt đối không đụng file `.c`.)*

### 2.3. [`GenIoHwAb.py`](../../../../as/com/as.tool/config.infrastructure.system/argen/GenIoHwAb.py) & [`ArGen.py: L40-L53`](../../../../as/com/as.tool/config.infrastructure.system/argen/ArGen.py#L40-L53) — Tách generator riêng cho tầng ECU Abstraction
* **Đã làm:** Viết mới `GenIoHwAb.py` và đăng ký `'IoHwAb': GenIoHwAb` vào từ điển `__gen_engine` của `ArGen.py`.
* **Ý đồ:**
  * **Kiểm tra lỗi trước khi sinh mã (`_validate_outputs`):** chặn ngay nếu thiếu `Name`/`EnumName`/`DioChannelRef`, sai `ActiveLevel`/`DefaultLevel`, hoặc trùng tên/trùng enum.
  * **Sinh `IoHwAb_Cfg.h`:** gắn banner `!AUTOGENERATED FILE - DO NOT EDIT!`, sinh `enum IoHwAb_TelltaleIdType` và prototype `IoHwAb_Init()` / `IoHwAb_SetTelltale`.
  * **Sinh `IoHwAb_Cfg.c`:** sinh 2 bảng tĩnh `static const` (`IoHwAb_TelltaleChannel[]`, `IoHwAb_TelltaleDefaultLevel[]`), hàm `IoHwAb_Init()` đưa cả 10 đèn về mức an toàn mặc định lúc khởi động, và hàm `IoHwAb_SetTelltale` có kiểm tra biên (`telltaleId < eTelltaleMax` và `level` phải là `IOHWAB_LOW`/`IOHWAB_HIGH`) trước khi gọi `Dio_WriteChannel`.

### 2.4. [`GenRte.py`](../../../../as/com/as.tool/config.infrastructure.system/argen/GenRte.py) — Nâng cấp thành mini commercial RTE Generator
* **Đã làm:** Bổ sung hàm `_collect_and_validate_rte_model` và `_generate_rte_c_and_h`, vẫn giữ nguyên nhánh gọi `python-autosar` cũ khi môi trường có cài thư viện.
* **Ý đồ từng phần:**
  * **Validator giống tool thương mại:** tự bắt lỗi `Unconnected Port`, sai hướng connector (`Provide -> Provide`), lệch kiểu dữ liệu (`DataTypeRef`), thiếu `Constant`/`Interface`/`Operation` trước khi ghi file C.
  * **Hàm `_attr(node, key, default)`:** đọc thuộc tính tùy chọn `Kind` an toàn để không làm hỏng các `<Port>` cũ trong `autosar.arxml`.
  * **Buffer tĩnh (`static`) trong `Rte.c`:** tuân thủ **MISRA-C:2012 Rule 21.3** (cấm cấp phát động `malloc`), mỗi connector S/R có 1 biến buffer khởi tạo sẵn bằng giá trị `<ConstantList>` (`C_TELLTALE_OFF_IV`).
  * **Kiểm tra biên & `NULL`:** `Rte_Write_*` chặn giá trị enum vượt ngưỡng (`data < (OnOff_T)5u`); `Rte_Read_*` chặn con trỏ `NULL` (và phải thêm `#include <stddef.h>` vì `arm-none-eabi-gcc` bare-metal báo thiếu `NULL`).
  * **Định tuyến Client-Server (`Rte_Call_*`):** sinh hàm `Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale` bọc lời gọi `IoHwAb_SetTelltale` đúng như `DelegationConnector` trong ARXML — phía SWC không cần biết hàm thật ở dưới tên là gì.
  * **Dispatcher `Rte_Step_Rte_Runnable(uint16 tickMs)`:** gom các Runnable theo đúng `TaskMappingList` để mô phỏng cách RTE thương mại điều phối chu kỳ `20ms` / `5ms`.

### 2.5. [`Rte_SwcTelltale.c`](../../../../as/com/as.application/swc/telltale/Rte_SwcTelltale.c) — Chuyển SWC sang dùng 100% API sinh tự động
* **Đã làm:**
  * Gỡ `#include "Rte_Telltale.h"` (vì trùng macro `OnOff_*` với `Rte_Cfg.h` mới, bị `-Wall -Wextra -Werror` bắt).
  * Chỉ còn `#include "Os.h"` và `#include "Rte_Cfg.h"`.
  * Dùng mảng con trỏ hàm tĩnh `TelltaleReadPort[eTelltaleMax]` gọi các `Rte_Read_TelltaleManager_*` đã sinh.
  * Đẩy trạng thái đèn xuống bằng **`Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale`** — **0** `#include "Dio.h"`, **0** `DIO_CHL_*`, **0** lời gọi trực tiếp `IoHwAb_SetTelltale`.
* **Ý đồ:** Chứng minh tầng SWC hoàn toàn sạch khỏi chi tiết phần cứng lẫn file viết tay trung gian.

### 2.6. [`common/SConscript`](../../../../as/com/as.application/common/SConscript) & gỡ file viết tay của `task_fix/11`
* **Đã làm:** Gỡ glob `iohwab/*.c` và xóa `as/com/as.infrastructure/include/IoHwAb_Telltale.h`, `as/com/as.application/common/iohwab/IoHwAb_Telltale.c`.
* **Ý đồ:** Tránh tồn tại song song 2 bản `IoHwAb_SetTelltale` (1 bản viết tay, 1 bản sinh tự động) gây lỗi `multiple definition` khi link. Thư mục tài liệu `docs/hands_on_tasks/task_fix/11_.../` vẫn giữ nguyên làm mốc lịch sử đối chiếu.

---

## 3. Cách Đọc Nhanh Bằng Beyond Compare (`src_before/` $\leftrightarrow$ `src_after/`)

| Bên trái (`src_before/`) | Bên phải (`src_after/`) | Điều bạn cần nhìn |
| :--- | :--- | :--- |
| `autosar.arxml` | `autosar.arxml` | Thêm `<ClientServerInterfaceList>`, đủ 10 port, `<ConnectorList>`, `<TaskMappingList>`, `<IoHwAb>`. |
| `GenRte.py` | `GenRte.py` | Từ generator chỉ sinh header (`110` dòng) thành generator có validator + sinh `Rte_Cfg.h` & `Rte.c`. |
| *(không có)* | `GenIoHwAb.py` | Generator mới hoàn toàn cho tầng ECU Abstraction. |
| `IoHwAb_Telltale.h` *(viết tay `11`)* | `IoHwAb_Cfg.h` *(sinh tự động)* | Chuột phải $\rightarrow$ `Compare To`: thấy banner `!AUTOGENERATED!` và thêm `IoHwAb_Init()`. |
| `IoHwAb_Telltale.c` *(viết tay `11`)* | `IoHwAb_Cfg.c` *(sinh tự động)* | Chuột phải $\rightarrow$ `Compare To`: thêm `DefaultLevel[]` và `IoHwAb_Init()`, toàn bộ sinh từ ARXML. |
| `Rte_SwcTelltale.c` *(cũ)* | `Rte_SwcTelltale.c` *(mới)* | Bỏ hẳn macro stub `RTE_WRITE_PORT_FOR_TELLTALE` và `#include "Dio.h"`, chỉ còn gọi `Rte_Read_*` / `Rte_Call_*`. |
| *(không có)* | `Rte_Cfg.h`, `Rte.c` | Kết quả sinh ra trực tiếp từ `autosar.arxml`. |

---

## 4. Đối Chiếu 1-1: Thẻ ARXML $\rightarrow$ Mã C Sinh Tự Động

### A. Sender-Receiver Connector (`autosar.arxml` $\rightarrow$ `Rte.c`)
* **ARXML ([`autosar.arxml`](../../../../as/com/as.application/common/autosar.arxml#L793)):**
```xml
<AssemblyConnector Kind="SenderReceiver" Name="Conn_TelltaleAirbag" ProviderPort="TelltaleAirbagStatus" ProviderSwc="Telltale" RequirePort="TelltaleAirbagStatus" RequireSwc="TelltaleManager" />
```
* **Generated C ([`generated_sample/Rte.c`](./generated_sample/Rte.c#L19)):**
```c
static OnOff_T Rte_Buf_Telltale_TelltaleAirbagStatus = C_TELLTALE_OFF_IV; /* Conn_TelltaleAirbag */
```

### B. Client-Server Delegation Connector (`autosar.arxml` $\rightarrow$ `Rte.c`)
* **ARXML ([`autosar.arxml`](../../../../as/com/as.application/common/autosar.arxml#L794)):**
```xml
<DelegationConnector ClientPort="IoHwAbTelltale" ClientSwc="TelltaleManager" InterfaceRef="IoHwAb_Telltale_I" Kind="ClientServer" Name="Conn_IoHwAb_Telltale" Operation="SetTelltale" ServerFunction="IoHwAb_SetTelltale" />
```
* **Generated C ([`generated_sample/Rte.c`](./generated_sample/Rte.c#L242-L247)):**
```c
Std_ReturnType Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale(IoHwAb_TelltaleIdType telltaleId, IoHwAb_LevelType level)
{
	/* DelegationConnector: Conn_IoHwAb_Telltale */
	return IoHwAb_SetTelltale(telltaleId, level);
}
```

### C. Ánh Xạ Kênh Phần Cứng (`autosar.arxml` $\rightarrow$ `IoHwAb_Cfg.c`)
* **ARXML ([`autosar.arxml`](../../../../as/com/as.application/common/autosar.arxml#L812)):**
```xml
<DigitalOutput ActiveLevel="IOHWAB_HIGH" DefaultLevel="IOHWAB_LOW" DioChannelRef="DIO_CHL_TelltaleAirbag" EnumName="eTelltaleAirbag" Name="TelltaleAirbag" />
```
* **Generated C ([`generated_sample/IoHwAb_Cfg.c`](./generated_sample/IoHwAb_Cfg.c#L21)):**
```c
	DIO_CHL_TelltaleAirbag, /* eTelltaleAirbag */
```

### D. Ánh Xạ Runnable-to-Task (`autosar.arxml` $\rightarrow$ `Rte.c`)
* **ARXML ([`autosar.arxml`](../../../../as/com/as.application/common/autosar.arxml#L797-L798)):**
```xml
<TaskMapping Name="Map_Telltale_20ms" PeriodMs="20" Runnable="Telltale_run" Swc="Telltale" Task="Rte_Runnable" />
<TaskMapping Name="Map_TelltaleManager_5ms" PeriodMs="5" Runnable="Swc_TelltaleManager" Swc="TelltaleManager" Task="Rte_Runnable" />
```
* **Generated C ([`generated_sample/Rte.c`](./generated_sample/Rte.c#L252-L269)):**
```c
void Rte_Step_Rte_Runnable(uint16 tickMs)
{
	static uint16 elapsed_Telltale_run = 0u;
	static uint16 elapsed_Swc_TelltaleManager = 0u;

	elapsed_Telltale_run = (uint16)(elapsed_Telltale_run + tickMs);
	if(elapsed_Telltale_run >= 20u)
	{
		elapsed_Telltale_run = 0u;
		Telltale_run(); /* Map_Telltale_20ms: 20ms */
	}
	elapsed_Swc_TelltaleManager = (uint16)(elapsed_Swc_TelltaleManager + tickMs);
	if(elapsed_Swc_TelltaleManager >= 5u)
	{
		elapsed_Swc_TelltaleManager = 0u;
		Swc_TelltaleManager(); /* Map_TelltaleManager_5ms: 5ms */
	}
}
```

---

## 5. Bằng Chứng Kiểm Thử (Verification)

1. **Generator Output:**
   - `>>> Gen Rte DONE (SR=10, CS=1, TaskMaps=2) <<<`
   - `>>> Gen IoHwAb DONE (10 outputs) <<<`
   - Sinh ra: `Rte_Cfg.h`, `Rte.c`, `IoHwAb_Cfg.h`, `IoHwAb_Cfg.c`.
2. **Negative Validation Tests (`test_argen_negative.py`):** **4/4 PASS**
   - `ConnectorDirectionMismatch` (`Provide -> Provide`)
   - `UnconnectedPort` (`A.P2`)
   - `MissingDioChannelRef` (`L1`)
   - `DuplicateEnumName` (`eDup`)
3. **End-to-End Host Runtime Test (`gcc -Wall -Wextra -Werror`):** **3/3 PASS**
   - `IoHwAb_Init()` đưa cả `10` kênh về `DefaultLevel` (`STD_LOW`).
   - Kiểm tra biên `Rte_Call_` & `NULL` pointer `Rte_Read_` trả `E_NOT_OK`, `0` gọi `Dio_WriteChannel`.
   - `Rte_Step_Rte_Runnable(5u)` chạy `34` tick (`170ms`): `Telltale_run()` (`20ms`), `Swc_TelltaleManager()` (`5ms`) $\rightarrow$ `Rte_Call_` $\rightarrow$ `IoHwAb_SetTelltale` $\rightarrow$ `Dio_WriteChannel`.
4. **ARM Cortex-M3 Cross-Compile (`arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Wall -Wextra -Werror -c`):**
   - `Rte.o`: **`0`** | `IoHwAb_Cfg.o`: **`0`** | `Rte_SwcTelltale.o`: **`0`**.

---

## 6. Giới Hạn Hiện Tại So Với Toolchain Thương Mại (Để Không Hiểu Nhầm)

* **Chưa có kiểm tra `.xsd` schema chuẩn AUTOSAR 4.x:** `autosar.arxml` của `as` là XML rút gọn riêng của OpenSAR, không dùng schema `.xsd` hàng chục MB của Vector/EB.
* **Chưa có Exclusive Area / IOC đa nhân / E2E wrapper:** bản `Rte.c` sinh ra phục vụ học tập trên đơn nhân (single-core).
* **Chưa thay `rte_basic.c` cũ:** `Rte_Step_Rte_Runnable` mới kiểm thử độc lập để không làm ảnh hưởng `Gauge`/`LinApp` cũ đang dùng `rte_basic.c`.

---

## 7. Báo Cáo Review (`autosar-review`)

- [x] **Quy tắc 1 (Generated Code Protection):** Mọi file sinh ra (`Rte_Cfg.h`, `Rte.c`, `IoHwAb_Cfg.h`, `IoHwAb_Cfg.c`) đều có banner `!AUTOGENERATED FILE - DO NOT EDIT!`, **không** sửa tay.
- [x] **Quy tắc 2 (Source of Truth):** 100% enum, buffer S/R, connector C/S, kênh `DIO_CHL_*`, chu kỳ Task xuất phát từ `autosar.arxml`.
- [x] **Quy tắc 3 (5 Vùng Mã Nguồn):** Generator nằm đúng `as.tool/config.infrastructure.system/argen/`, SWC nằm `as.application/swc/`, không nhét logic app vào BSW lõi.
- [x] **Quy tắc 6 (MISRA-C & Safety):** 100% cấp phát tĩnh (`static`), không `malloc`, không đệ quy, kiểm tra biên & `NULL` trước khi truy xuất/gọi MCAL.
- **VERDICT:** **`APPROVED`** (**Confidence:** `HIGH`)
