# 09. ASPICE & V-Model Process Masterclass
## Masterclass Kỹ Nghệ: Quy Trình Phát Triển Phần Mềm Ô Tô ASPICE PAM v3.1 / v4.0, Mô Hình Chữ V (V-Model), Ma Trận Truy Xuất Nguồn Gốc (Traceability) & Sản Phẩm Giao Nộp Của Kỹ Sư BSW

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Developer đến Quality / Technical Project Lead)  
> **Tiêu chuẩn tham chiếu:** Automotive SPICE (ASPICE) PAM v3.1 / v4.0, VDA Scope, HIS Scope, ISO/IEC 330xx  
> **Bằng chứng quy trình & kỹ nghệ trong kho `as`:** [`rule.md`](../../docs/hands_on_tasks/task_fix/rule.md), [`task_fix/`](../../docs/hands_on_tasks/task_fix/09_task_4_1_stm32f107_pure_autosar_mcal_fls_ram_execution/README.md), [`CanTp.c`](../../as/com/as.infrastructure/communication/CanTp/CanTp.c#L29-L41), [`building.py`](../../as/com/as.tool/config.infrastructure.system/building.py#L1326-L1344), [`as.one.py/pyas/`](../../as/com/as.tool/as.one.py/pyas)  
> **Vị trí tài liệu:** [`docs/theory/09_ASPICE_VModel_Process.md`](../../docs/theory/09_ASPICE_VModel_Process.md)  

---

## Mục Lục
1. [Vòng Đời Phát Triển Phần Mềm Ô Tô (Automotive Software Development Lifecycle)](#1-automotive-software-development-lifecycle)
2. [Tổng Quan Về Tiêu Chuẩn ASPICE (Automotive SPICE Overview)](#2-aspice-overview)
3. [Yêu Cầu Truy Xuất Nguồn Gốc Hai Chiều (Bidirectional Traceability)](#3-traceability--yêu-cầu-quan-trọng-nhất)
4. [Quy Trình Chuẩn Từ Yêu Cầu Khách Hàng Đến Bản Phát Hành (Customer Req ──► Release)](#4-typical-workflow-customer-req--release)
5. [Các Cấp Độ Kiểm Thử Trong Dự Án AUTOSAR (Testing Levels)](#5-testing-levels-trong-autosar-project)
6. [Hệ Sinh Thái Công Cụ Kỹ Nghệ Ô Tô (Tools Ecosystem)](#6-tools-ecosystem)
7. [Kỹ Sư BSW Trong Bối Cảnh Đánh Giá ASPICE (BSW Engineer in ASPICE Context)](#7-bsw-engineer-trong-aspice-context)
   - [7.1 Ma Trận Sản Phẩm Bàn Giao Cốt Tử Của Kỹ Sư BSW Khi Đi Audit (SWE.2, SWE.3, SWE.5)](#71-ma-trận-sản-phẩm-bàn-giao-cốt-tử-của-kỹ-sư-bsw-khi-đi-audit-swe2-swe3-swe5)
8. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về ASPICE & Quy Trình (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang)](#8-bộ-câu-hỏi-phỏng-vấn-thực-chiến-về-aspice--quy-trình-góc-nhìn-senior-vn-hỏi-dân-nhúng--rtos--linux-chuyển-sang)

---

## 1. Automotive Software Development Lifecycle

### Tại sao cần Process (ISO 9001 không đủ cho safety-critical)?
Trong ngành công nghiệp ô tô, phần mềm không chỉ điều khiển các tính năng giải trí mà còn chịu trách nhiệm cho các hệ thống an toàn sinh tử (safety-critical systems) như phanh (ABS/ESC), túi khí, hệ thống lái, và quản lý pin (BMS).
ISO 9001 là tiêu chuẩn quản lý chất lượng chung, tập trung vào sự hài lòng của khách hàng và quy trình cải tiến liên tục, nhưng nó không cung cấp các hướng dẫn cụ thể về kỹ thuật phần mềm, quản lý yêu cầu (requirements management), traceability, hay các cấp độ kiểm thử chuyên sâu.
Vì vậy, ngành ô tô yêu cầu các tiêu chuẩn khắt khe hơn như **ASPICE** (Quy trình phát triển phần mềm) và **ISO 26262** (An toàn chức năng - Functional Safety) để đảm bảo chất lượng, độ tin cậy và khả năng truy xuất nguồn gốc từ lúc bắt đầu cho đến khi kết thúc dự án.

### V-Model: Mỗi cấp development có cấp test tương ứng
V-Model (Mô hình chữ V) là cốt lõi của quy trình phát triển phần mềm ô tô. Nó thể hiện mối quan hệ đối xứng giữa các giai đoạn phát triển (bên trái) và các giai đoạn kiểm thử tương ứng (bên phải). Nguyên tắc cơ bản:
- Hệ thống được phân rã từ trên xuống dưới (Top-Down) trong pha phát triển.
- Hệ thống được tích hợp và kiểm thử từ dưới lên trên (Bottom-Up) trong pha xác thực.
- Mỗi mức thiết kế/yêu cầu bên nhánh trái phải có một mức kiểm thử tương ứng bên nhánh phải để xác minh (verify).

### Timeline điển hình: Từ RfQ đến SOP (Start of Production)
Một dự án ô tô điển hình kéo dài từ 2 đến 3 năm, bao gồm các giai đoạn:
1. **Concept Phase & Quotation (RfQ) (6 months):** Khách hàng (OEM) gửi Request for Quotation (Yêu cầu báo giá). Tier-1 phân tích tính khả thi, đưa ra system concept sơ bộ và báo giá.
2. **System Design (6 months):** Thu thập yêu cầu hệ thống, phân tích và thiết kế System Architecture (phân bổ chức năng cho Hardware, Software, Mechanical).
3. **SW Development (12 months):** Thu thập yêu cầu phần mềm, thiết kế kiến trúc phần mềm, thiết kế chi tiết và lập trình (Coding). Tích hợp các module phần mềm.
4. **Validation & Verification (6 months):** Thực hiện System Integration Test, System Test trên phần cứng thực tế, thực hiện xe thực tế (Vehicle level test).
5. **Production Ramp-up (3 months):** Tối ưu hóa quy trình sản xuất, fix các lỗi nhỏ (bug fixes) và chuẩn bị SOP.

---

## 2. ASPICE Overview

### ASPICE (Automotive SPICE) là gì?
ASPICE (Automotive Software Process Improvement and Capability dEtermination) là một tiêu chuẩn quốc tế cung cấp một framework để đánh giá và cải tiến năng lực quy trình phát triển phần mềm và hệ thống trong ngành ô tô. Nó dựa trên ISO/IEC 15504 và hiện tại là ISO/IEC 33020.

### Level 0 → Level 5: Ý nghĩa từng level
Năng lực quy trình được đánh giá qua 6 cấp độ (Capability Levels - CL):
- **Level 0 (Incomplete):** Quy trình không được thực hiện hoặc không đạt được mục tiêu của nó. (Hỗn loạn).
- **Level 1 (Performed):** Quy trình được thực hiện và đạt được mục đích, nhưng không có kế hoạch, quản lý rủi ro hay theo dõi bài bản. Làm ra được sản phẩm nhưng khó lặp lại.
- **Level 2 (Managed):** Quy trình được thực hiện, có kế hoạch, được giám sát và điều chỉnh. Sản phẩm của quy trình (Work products) được quản lý, kiểm soát version và review đầy đủ. **Đây là mức tối thiểu hầu hết OEM yêu cầu Tier-1 đạt được.**
- **Level 3 (Established):** Quy trình được tiêu chuẩn hóa áp dụng cho toàn bộ tổ chức (Organization-wide standard process) và được tinh chỉnh cho từng dự án (Tailoring).
- **Level 4 (Predictable):** Quy trình được đo lường thống kê và kiểm soát định lượng. (Biết chính xác mất bao nhiêu giờ cho 1 function).
- **Level 5 (Innovating):** Quy trình được cải tiến liên tục dựa trên phân tích nguyên nhân gốc rễ và tối ưu hóa sáng tạo.

### Các Process Areas phổ biến (HIS Scope/VDA Scope)
- **SYS.1 - SYS.5 (System Engineering):** Từ thu thập yêu cầu hệ thống (System Requirements) đến kiểm thử hệ thống (System Testing).
- **SWE.1 (Software Requirements Analysis):** Phân tích, phân loại, đánh giá rủi ro yêu cầu phần mềm.
- **SWE.2 (Software Architectural Design):** Thiết kế kiến trúc phần mềm (các components, interfaces, dynamic behaviors).
- **SWE.3 (Software Detailed Design & Unit Construction):** Thiết kế chi tiết cho từng component (Flowchart, State machine) và viết code.
- **SWE.4 (Software Unit Verification):** Kiểm thử mức đơn vị (Unit Test), Static analysis (MISRA).
- **SWE.5 (Software Integration and Integration Test):** Tích hợp các unit lại và test sự giao tiếp giữa chúng.
- **SWE.6 (Software Qualification Test):** Test phần mềm hoàn chỉnh theo SWE.1 (Software Requirements).
- **MAN.3 (Project Management):** Quản lý dự án, lập kế hoạch, theo dõi tiến độ, quản lý rủi ro.
- **SUP.8 (Configuration Management):** Quản lý phiên bản, source code, tài liệu (Git, SVN).
- **SUP.9 (Problem Resolution Management):** Quản lý lỗi (Issue/Bug tracking), quy trình xử lý lỗi (Jira).

---

## 3. Traceability — Yêu Cầu Quan Trọng Nhất

Traceability (Khả năng truy xuất nguồn gốc) là xương sống của ASPICE. Nó chứng minh rằng: "Mọi yêu cầu đều được thực hiện, mọi yêu cầu đều được test, và không có code nào thừa (không có yêu cầu)".
Traceability phải là **Bidirectional** (Hai chiều: Forward và Backward).

### Traceability matrix: Requirement → Design → Code → Test Case
- **Forward:** Yêu cầu khách hàng -> Yêu cầu hệ thống -> Yêu cầu phần mềm -> Kiến trúc -> Code -> Test. Để đảm bảo tính đầy đủ (Completeness).
- **Backward:** Test -> Code -> Kiến trúc -> Yêu cầu phần mềm -> Yêu cầu khách hàng. Để đảm bảo không có chức năng ngoài lề (No unintended functions) và đánh giá tác động khi thay đổi (Impact Analysis).

### Ví dụ thực tế:
**Ví dụ 1 — Chuẩn công nghiệp (SWE.1 $\leftrightarrow$ SWE.6 cho BMS):**
1. **System Requirement (SYS-REQ-001):** "BMS shall report SoC (State of Charge) every 100ms via CAN."
2. **Software Requirement (SWE-REQ-005):** "BMS_Runnable shall execute every 100ms and call SoC calculation module." *(Link tới SYS-REQ-001)*
3. **Software Architecture (SWAD-010):** Interface tính SoC qua RTE và COM được định nghĩa *(Link tới SWE-REQ-005)*
4. **Code:** Runnable ứng dụng đọc/tính SoC và gọi `Com_SendSignal(...)` *(tham khảo demo chu kỳ 20ms tại [`app.c: L573-L603`](../../as/release/ascore/app/app.c#L573-L603))*.
5. **Unit Test (SWE.4):** `TC_SoC_001` test hàm tính SoC đúng công thức *(Link tới SWAD/SWDD)*.
6. **Software Qualification Test (SWE.6):** `TC_BMS_001` chạy trên target/HIL, đo chu kỳ khung CAN trên bus *(Link tới SWE-REQ-005)*.

**Ví dụ 2 — Truy xuất nguồn gốc ngay trong kho mã nguồn `as` (`@req` tags & `task_fix/`):**
* **Truy vết ngược tới đặc tả AUTOSAR (`@req` trong BSW C):** Các module ArcCore trong `as` gắn thẻ `@req` ngay đầu file và cạnh từng dòng logic để công cụ trích xuất ma trận SWE.3 $\leftrightarrow$ SWS, ví dụ tại [`CanTp.c: L29-L41`](../../as/com/as.infrastructure/communication/CanTp/CanTp.c#L29-L41):
  ```c
  /** @req CANTP001 */
  /** @req CANTP019 */
  /** @req CANTP020 */
  /** @req CANTP156.Partially */
  ```
  và trong [`SD.c: L17-L28`](../../as/com/as.infrastructure/communication/SD/SD.c#L17-L28): `/** @req 4.2.2/SWS_SD_00001 Sd_Lcfg.c and Sd_PBcfg.c is generated */`, hay [`EcuM.c: L248`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L248): `StartOS(appMode); /** @req EcuM2141 */`.
* **Truy vết thay đổi kiến trúc trong dự án (`SUP.8` / `SUP.9` / `SWE.3`):** Gói vá [`09_task_4_1_stm32f107_pure_autosar_mcal_fls_ram_execution/`](../../docs/hands_on_tasks/task_fix/09_task_4_1_stm32f107_pure_autosar_mcal_fls_ram_execution/README.md) lưu đầy đủ chuỗi bằng chứng: Yêu cầu chuẩn mực [`rule.md`](../../docs/hands_on_tasks/task_fix/rule.md) $\rightarrow$ Snapshot `src_before/` vs `src_after/` + `fix.diff` $\rightarrow$ bằng chứng liên kết nhị phân trong [`stm32f107vc.map: L4725-L4730`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map#L4725-L4730).

### Tools sử dụng:
- **Polarion ALM, IBM DOORS, codeBeamer:** Phổ biến nhất trong Automotive, tự động link và tạo Traceability Matrix, cảnh báo khi có Broken Link.
- **Excel:** Chỉ dành cho project cực nhỏ hoặc Proof of Concept, do làm thủ công rất dễ sai sót.

---

## 4. Typical Workflow: Customer Req → Release

Quy trình phát triển tuân thủ V-Model và ASPICE diễn ra tuần tự và lặp lại (Iterative):

```text
1. Customer RfQ / Customer Requirements
   ↓ (Analyze, Negotiate)
2. System Requirement Specification (SRS) - [SYS.2]
   ↓ (System Design)
3. System Architecture Design - [SYS.3] (Phân bổ cho HW/SW)
   ↓ (Extract SW parts)
4. Software Requirement Specification (SwRS) - [SWE.1]
   ↓ (SW Design)
5. Software Architecture Design (SwAD) - [SWE.2]
   ↓ (Detailing)
6. Software Detailed Design (SwDD) - [SWE.3]
   ↓ (Coding)
7. Source Code Implementation
   ↓ (Unit Testing)
8. Unit Test (UT) - [SWE.4] (Test từng file C/function)
   ↓ (Integrate)
9. Software Integration Test (SIT) - [SWE.5] (Test BSW, RTE, SWC)
   ↓ (Test against SwRS)
10. Software Qualification Test (SQT) - [SWE.6]
   ↓ (Flash to Hardware)
11. System Test - [SYS.4/5] (Test full ECU)
   ↓
12. Review & Release (Quality Assurance, Baseline creation)
```

---

## 5. Testing Levels trong AUTOSAR Project

### Unit Test (SWE.4)
- **Mục tiêu:** Đảm bảo từng hàm (function) trong module C chạy đúng.
- **Phương pháp:** Module được test hoàn toàn cách ly (isolation). Mọi hàm gọi ra ngoài (dependencies), biến toàn cục, register đều phải được Mock hoặc Stub.
- **Tools:** Google Test (GTest) + CppUMock cho C/C++, Unity, LDRA, VectorCAST, TESSY.
- **Coverage requirement:** Dựa vào ISO 26262 ASIL (Automotive Safety Integrity Level).
  - ASIL A/B: Statement Coverage (100%), Branch Coverage (100%).
  - ASIL C/D: Bắt buộc MC/DC Coverage (Modified Condition/Decision Coverage).
- **Ví dụ test case cho BMS SoC calculation:** Test hàm `CalcSoC(voltage, current, temp)`. Input voltage=3.7V, current=10A, temp=25C. Kiểm tra output trả về SoC = 85%.

### Integration Test (SWE.5)
- **Mục tiêu:** Kiểm tra sự tương tác giữa các module (interfaces).
- **Ví dụ AUTOSAR BSW integration test:** Tích hợp bộ nhớ: NvM (Non-volatile Memory Manager) + Fee (Flash EEPROM Emulation) + Fls (Flash Driver). Viết test case yêu cầu NvM ghi data, kiểm tra xem Fls có thực sự ghi xuống Flash mô phỏng hoặc phần cứng thật không.
- **Môi trường:** Có thể test trên PC (SIL - Software In the Loop) hoặc trên Test Bench (Target). Hardware-in-the-Loop (HiL) setup thường được dùng ở mức này hoặc mức System.

### System Test (SWE.6 và SYS.5)
- **Mục tiêu:** Test toàn bộ ECU với phần cứng thật và các tín hiệu giả lập (stimuli) giống xe thật. Test dựa trên System Requirements.
- **Test environment:** Dùng Vector CANoe (kết hợp VN1630/1640) để giả lập mạng CAN/LIN/FlexRay, phát các bản tin từ các ECU khác. Dùng Lauterbach Trace32 để debug trực tiếp trên chip (On-target debug), đo tải CPU, thời gian thực thi (Execution time profiling).

---

## 6. Tools Ecosystem

| Tool | Purpose | Phase (Giai đoạn) |
|------|---------|--------------------|
| **Polarion ALM** | Quản lý Requirements, Traceability, Test cases | All phases |
| **IBM DOORS** | Quản lý Requirements (Legacy, vẫn rất phổ biến) | All phases |
| **JIRA** | Bug tracking, Task tracking, Agile/Scrum board | Development, Testing |
| **Jenkins / GitLab CI**| CI/CD pipeline, Tự động build, chạy test, sinh report | Build & Test |
| **Git / Bitbucket** | Version control, Branching, Code review (Pull Request) | Development |
| **DaVinci Developer/Configurator**| Cấu hình kiến trúc và các module AUTOSAR | SW Architecture & Design |
| **Lauterbach Trace32**| Debug trực tiếp trên Vi điều khiển (JTAG), đo hiệu năng | Testing, Debugging |
| **Vector CANoe** | Gửi/Nhận bản tin CAN/LIN, giả lập các ECU khác (Restbus) | Integration/System Test |
| **LDRA / VectorCAST** | Chạy Unit Test và đo đạt Code Coverage (MC/DC) | Unit Testing (SWE.4) |
| **QAC / Polyspace** | Static Code Analysis, quét lỗi MISRA C | Unit Testing (SWE.4) |

---

## 7. BSW Engineer trong ASPICE Context

Một Kỹ sư Basic Software (BSW Engineer) trong quy trình ASPICE không chỉ viết mã trực tiếp mà phải tuân thủ truy xuất nguồn gốc hai chiều theo từng pha:
### Responsibilities tại từng phase:
1. **SWE.1/SWE.2:** Đọc và hiểu Software Requirements và Architecture. Tham gia Review với System/Architect.
2. **SWE.3:** Cấu hình các module BSW trong AUTOSAR Tool (DaVinci). Viết tài liệu **Software Unit Detailed Design (SWDD)** mô tả behavior của module mình phụ trách (ví dụ cấu hình CAN, OS).
3. **Coding:** Generate code từ Tool, viết code cho phần Complex Device Driver (CDD) hoặc tích hợp. Chạy MISRA Check.
4. **SWE.4:** Tự viết và chạy Unit Test cho các hàm mình viết (CDD) hoặc chạy test tự động sinh ra cho BSW. Tạo **Unit Test Report**.
5. **Review:** Đóng vai trò là Reviewer cho code/design của đồng nghiệp.

### Deliverables (Sản phẩm giao nộp) phải produce:
- C code và Header files (rõ ràng).
- Cấu hình ARXML files (AUTOSAR).
- Static Analysis Report (MISRA) - giải trình nếu có warning (Deviation record).
- Software Unit Detailed Design (SWDD).
- Unit Test Specification & Unit Test Report.
- Review records (Biên bản review).

### 7.1 Ma Trận Sản Phẩm Bàn Giao Cốt Tử Của Kỹ Sư BSW Khi Đi Audit (SWE.2, SWE.3, SWE.5)

Khi đối diện với chuyên gia đánh giá độc lập (ASPICE Lead Assessor), kỹ sư BSW bắt buộc phải xuất trình đủ 3 bộ hồ sơ kỹ thuật then chốt:

| Nhóm Quy Trình ASPICE | Trọng Trách Kỹ Sư BSW | Bộ Hồ Sơ / Sản Phẩm Giao Nộp (Audit Evidence Deliverable) |
| :--- | :--- | :--- |
| **SWE.2 — Software Architectural Design** | Thiết kế phân bổ tài nguyên tĩnh và luồng thực thi động của BSW. | • **Static Architecture:** Sơ đồ khối các module BSW, phân vùng bộ nhớ Flash/RAM (`MemMap.h`, Linker Script).<br>• **Dynamic Architecture:** Bảng phân bổ OS Task, chu kỳ Alarm, cơ chế IPCP Resource, sơ đồ gọi hàm ComStack/DiagStack.<br>• **Resource Consumption Report:** Báo cáo đo lường tải CPU (CPU Load $< 70\%$) và giới hạn RAM/ROM Stack. |
| **SWE.3 — Software Detailed Design & Unit Construction** | Hiện thực hóa mã nguồn tuân thủ tiêu chuẩn code an toàn ô tô. | • **MISRA-C:2012 Compliance Report:** 0 lỗi vi phạm quy tắc bắt buộc (Mandatory Rules); lập biên bản giải trình (*Deviation Record*) có chữ ký Safety Manager cho các rule ngoại lệ.<br>• **Code Complexity Metric:** Độ phức tạp Cyclomatic Complexity ($CCN \le 10$) cho toàn bộ các hàm viết tay (Hand-coded CDD / Callouts).<br>• **Data Dictionary:** Bảng tra cứu toàn bộ kiểu dữ liệu và biến toàn cục/IRV. |
| **SWE.5 — Software Integration & Integration Test** | Tích hợp các module BSW thành firmware hoàn chỉnh và kiểm thử liên tầng. | • **Integration Test Specification:** Kịch bản kiểm thử tương tác giữa các tầng (RTE $\leftrightarrow$ Com $\leftrightarrow$ CanIf $\leftrightarrow$ Can).<br>• **Bidirectional Traceability Matrix:** Bảng ma trận ánh xạ 2 chiều từ Software Architecture Interfaces (SWE.2) sang Test Cases (SWE.5).<br>• **HIL / vHIL Test Execution Log:** Nhật ký chạy kiểm thử tự động trên card mạng CANoe/vTESTstudio xác nhận không có tin nhắn lỗi hoặc timeout. |

### 7.2 Đối Chiếu Công Cụ & Bằng Chứng Quy Trình Thực Tế Trong Kho `as` (`SUP.8`, `SWE.3`, `SWE.5`)

Dù `as` là dự án mã nguồn mở nghiên cứu (chưa có Polarion/DOORS hay báo cáo VectorCAST/QAC thương mại), hệ thống vẫn hiện thực hóa các cơ chế cốt lõi tương đương trong quy trình kỹ nghệ:
1. **Kiểm soát cấu hình sinh mã xác định (`SUP.8` — Configuration Management):** Tại [`building.py: L1326-L1344`](../../as/com/as.tool/config.infrastructure.system/building.py#L1326-L1344), công cụ tính mã băm `SHA256(glob.glob('%s/*xml'%(cfgdir)))` lưu vào `config.done` để bảo đảm sinh mã C từ ARXML luôn có tính tái lập (*Reproducible Build*).
2. **Kiểm thử tích hợp/hệ thống bằng Python Test Harness (`SWE.5` / `SWE.6`):** Thư mục [`as/com/as.tool/as.one.py/pyas/`](../../as/com/as.tool/as.one.py/pyas) cung cấp bộ thư viện Python (`can.py`, `cantp.py`, `dcm.py`, `doip.py`, `flashloader.py`, `xcp.py`, `lin.py`) đóng vai trò tương đương Restbus/Diagnostic Tester để kiểm thử luồng `CanTp` $\rightarrow$ `Dcm` $\rightarrow$ `Fbl` trên QEMU hoặc phần cứng thật.
3. **Quy chuẩn Review kiến trúc & phân vùng sửa mã (`SUP.1` / `SWE.3`):** Tài liệu [`docs/hands_on_tasks/task_fix/rule.md`](../../docs/hands_on_tasks/task_fix/rule.md) quy định rõ ranh giới vùng được phép sửa đổi, cấm sửa tay vào Generated Code, và lưu vết từng bản vá trong `task_fix/` (`src_before`, `src_after`, `fix.diff`).

---

## 8. Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về ASPICE & Quy Trình (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang)

> **Bối cảnh buổi phỏng vấn:** Dân làm nhúng/Linux thường quen kiểu "nhận task trên Jira -> code -> tạo Pull Request -> merge -> chạy test là xong", nên lúc mới vào dự án ô tô hay bị sốc vì giấy tờ, link yêu cầu và review. Anh Senior sẽ hỏi để xem bạn có hiểu **tại sao phải làm vậy** và **cách làm việc đúng bài khi đi audit ASPICE** hay không.

---

### Vòng 1: Làm Quen Với Tư Duy V-Model & Truy Xuất Nguồn Gốc

**Câu 1 (Senior hỏi):** *"Làm dự án ngoài dùng Agile/Scrum chạy sprint cho nhanh, sao vào làm phần mềm ô tô khách hàng (OEM) cứ bắt theo V-Model với ASPICE nhiều thủ tục thế?"*
* **Gợi ý trả lời ghi điểm:**
  * Agile tối ưu cho việc ra tính năng nhanh và thay đổi liên tục, nhưng điểm yếu là dễ thiếu tài liệu thiết kế chi tiết và bằng chứng kiểm thử ở giai đoạn đầu.
  * Phần mềm ô tô liên quan trực tiếp tới tính mạng và bảo hành hàng triệu xe nhiều năm. Mô hình chữ V và ASPICE ép mọi dòng code đều phải bám sát yêu cầu ban đầu (*Requirement*), có thiết kế trước khi code và có tầng kiểm thử đối xứng tương ứng (Unit Test đối xứng thiết kế chi tiết, Integration Test đối xứng kiến trúc). Thực tế hiện nay nhiều dự án vẫn chạy sprint kiểu Agile nhưng phải giữ đủ đầu ra tài liệu và truy xuất nguồn gốc theo chuẩn ASPICE.

**Câu 2 (Senior hỏi):** *"Trong dự án hay nghe nói 'Traceability hai chiều' (truy xuất nguồn gốc), thực tế hằng ngày một kỹ sư viết code hay cấu hình BSW sẽ làm gì cho cái chữ đó?"*
* **Gợi ý trả lời ghi điểm:**
  * Hiểu đơn giản là **không viết code thừa và không bỏ sót yêu cầu**: mỗi khối yêu cầu (*Requirement*) trên DOORS/Polarion/Jira đều phải link xuống đúng mục trong tài liệu thiết kế, hàm C/cấu hình ARXML tương ứng, và test case kiểm chứng nó.
  * Khi viết code xong, trong commit Git hoặc trên công cụ quản lý phải gắn đúng mã ID yêu cầu; khi review/audit, người đánh giá bấm từ yêu cầu đi xuôi xuống tới kết quả test PASSED là thấy đủ, hoặc bấm ngược từ một dòng code lên phải biết nó làm cho yêu cầu nào của khách hàng.

**Câu 3 (Senior hỏi):** *"Công ty bảo đang làm theo ASPICE Level 2 (khác gì Level 1), vậy khi sếp giao việc cho em dưới góc độ Level 2 thì đầu vào – đầu ra của em khác gì hồi làm tự do?"*
* **Gợi ý trả lời ghi điểm:**
  * Level 1 chỉ cần "làm ra được sản phẩm chạy được" (*Performed*).
  * Lên Level 2 (*Managed*), ngoài việc code chạy đúng, toàn bộ quá trình phải có kế hoạch, ước lượng thời gian, quản lý phiên bản chặt chẽ (Git/SVN cho cả code lẫn tài liệu — SUP.8) và **phải có biên bản review** (*Review Record*) xác nhận trước khi chốt bản. Nghĩa là code chạy ngon nhưng không có design, không có review log thì vẫn trượt Level 2.

---

### Vòng 2: Kiểm Thử, Review Code & Xử Lý Thay Đổi Thực Tế

**Câu 4 (Senior hỏi):** *"Trong nhánh phải chữ V hay phân biệt Unit Test (SWE.4) và Integration Test (SWE.5). Em phân biệt giúp anh hai bước này khác nhau chỗ nào, và khi test Unit Test thì `Stub` khác `Mock` ra sao?"*
* **Gợi ý trả lời ghi điểm:**
  * **Unit Test (SWE.4):** Kiểm tra riêng lẻ một hàm hoặc một module nhỏ bằng cách cô lập hoàn toàn các module xung quanh, nhằm bắt lỗi logic bên trong từng nhánh `if/else`, biên mảng.
  * **Integration Test (SWE.5):** Ghép nhiều module lại (ví dụ RTE + COM + PduR hoặc giữa các file BSW) để kiểm tra giao tiếp, thứ tự gọi hàm, định dạng dữ liệu và timing giữa chúng có khớp thiết kế kiến trúc không.
  * Khi làm Unit Test, **`Stub`** là hàm giả chỉ trả về một giá trị cố định để code chạy qua được; còn **`Mock`** thông minh hơn, ngoài việc trả giá trị còn ghi nhận để kiểm tra xem hàm dưới có được gọi đúng số lần và đúng tham số kỳ vọng hay không.

**Câu 5 (Senior hỏi):** *"Đang làm giữa dự án thì khách hàng đổi yêu cầu (Change Request), ví dụ đổi chu kỳ gửi một gói tin CAN từ 20ms xuống 10ms. Theo quy trình ASPICE em sẽ làm thế nào, có vào sửa thẳng code rồi push luôn không?"*
* **Gợi ý trả lời ghi điểm:**
  * Tuyệt đối không sửa thẳng vào code trước. Phải đi qua bước quản lý thay đổi: thực hiện *phân tích tác động* (Impact Analysis) dựa vào bảng truy xuất nguồn gốc xem thay đổi chu kỳ 10ms này ảnh hưởng tới phần mềm nào (tải CPU của Task, timeout bên nhận, thiết kế chi tiết, kịch bản test).
  * Sau khi được duyệt tác động mới cập nhật tuần tự từ yêu cầu -> thiết kế/ARXML -> code/cấu hình -> chạy lại các test case bị ảnh hưởng rồi mới đóng phiếu.

**Câu 6 (Senior hỏi):** *"Hồi làm Linux/embedded em đẩy code lên Git có CI tự build là thấy ổn. Lên dự án ô tô, làm sao kết hợp CI/CD để hỗ trợ mấy ông làm quy trình ASPICE đỡ cực?"*
* **Gợi ý trả lời ghi điểm:**
  * CI/CD là trợ thủ đắc lực để đáp ứng ASPICE một cách tự động: mỗi khi dev tạo Pull Request, pipeline tự động biên dịch lại toàn bộ, chạy kiểm tra tĩnh MISRA-C, chạy Unit Test và tự xuất ra các báo cáo *Code Coverage*, *Build Artifact* lưu kèm mã commit. Nhờ vậy bằng chứng kiểm thử và quản lý cấu hình (SUP.8) luôn đồng nhất theo thời gian thực, tránh cảnh sát ngày audit mới đi gom file báo cáo bằng tay.

---

### Vòng 3: Đối Mặt Với Assessor (Người Đánh Giá Audit)

**Câu 7 (Senior hỏi):** *"Giả sử ngày mai có chuyên gia đánh giá (Assessor) ngồi ngay cạnh hỏi: 'Làm sao tôi tin là cậu đã làm Unit Test cho module này đàng hoàng chứ không chỉ báo cáo miệng?', em mở những thứ gì cho họ xem?"*
* **Gợi ý trả lời ghi điểm:**
  * Mở đúng bộ bằng chứng khép kín:
    1. Tài liệu thiết kế chi tiết (SwDD) và bản đặc tả test (Unit Test Specification) có gắn link ID nối tới nhau.
    2. Mã nguồn test script thật (được quản lý version trên Git cùng nhánh với code sản phẩm).
    3. Báo cáo kết quả chạy test (`PASSED`) kèm báo cáo độ phủ code (Code Coverage đạt chỉ tiêu Statement/Branch/MC/DC tùy mức ASIL).
    4. Biên bản review (Review Checklist/Record) chứng minh có người thứ hai kiểm tra lại bộ test đó chứ không phải tự viết tự chấm.

**Câu 8 (Senior hỏi):** *"Nếu lỡ thấy code có một đoạn vi phạm rule MISRA-C mà sửa theo rule thì lại chậm hoặc không truy cập được phần cứng, em xử lý thế nào để vừa chạy được vừa không bị đánh trượt quy trình?"*
* **Gợi ý trả lời ghi điểm:**
  * Không tự ý tắt cảnh báo compiler rồi im lặng cho qua. Ta lập một **Deviation Record** (hồ sơ ngoại lệ) gắn tại đúng dòng/module đó, ghi rõ: vi phạm rule nào, tại sao bắt buộc phải giữ (ví dụ tối ưu ngắt hoặc ép kiểu địa chỉ thanh ghi phần cứng), rủi ro tiềm ẩn là gì và đã có biện pháp kiểm soát bù đắp nào (review kép, test biên). Hồ sơ này phải được Technical Lead / Safety Manager ký duyệt.

---

### Vòng 4: Góc Nhìn Mở Rộng — Phân Tách Yêu Cầu, Kiến Trúc & Các Mức Kiểm Thử Chữ V

**Câu 9 (Senior hỏi):** *"Trong quy trình chữ V hay nhắc cặp từ **Verification** và **Validation**. Nếu giải thích ngắn gọn cho đồng nghiệp mới vào nghề bằng một ví dụ trên xe ô tô, em phân biệt hai chữ này thế nào?"*
* **Gợi ý trả lời ghi điểm:**
  * **Verification (Xác minh — *"Did we build the product right?"*):** Kiểm tra xem mình có làm đúng theo thiết kế và yêu cầu viết trên giấy hay không (ví dụ: yêu cầu ghi *phát CAN mỗi 10ms* -> test thấy đúng 10ms là đạt Verification).
  * **Validation (Xác thực — *"Did we build the right product?"*):** Kiểm tra trên xe thật xem sản phẩm có giải quyết đúng nhu cầu thực tế của người lái và môi trường hay không (ví dụ: đúng 10ms nhưng chạy thực tế trên đường xóc xe vẫn bị giật thì vẫn trượt Validation).

**Câu 10 (Senior hỏi):** *"Ở dự án ô tô hay chia ra **System Requirement** và **Software Requirement**. Một kỹ sư phần mềm như em cần đọc kỹ điểm khác biệt nào để không làm sai phạm vi?"*
* **Gợi ý trả lời ghi điểm:**
  * **System Requirement** mô tả hành vi chung của cả hệ thống gồm phần cứng, cơ khí và phần mềm (ví dụ: *"Khi tài xế đạp phanh, xe phải dừng trong 3 giây"*).
  * **Software Requirement** là phần đã được chắt lọc riêng cho vi điều khiển và code (ví dụ: *"Khi chân ADC báo mức > 2.5V, phần mềm phải xuất xung PWM 50% ra chân van trong vòng 10ms"*). Kỹ sư phần mềm chỉ thiết kế, viết code và kiểm chứng dựa trên Software Requirement đã phân bổ rõ ràng.

**Câu 11 (Senior hỏi):** *"Trong ASPICE, anh thấy hay tách **SWE.2 (Software Architecture Design)** và **SWE.3 (Software Detailed Design)**. Làm dự án thường em viết một file README thiết kế là xong, sao ở đây phải tách làm 2 cấp?"*
* **Gợi ý trả lời ghi điểm:**
  * **SWE.2 (Kiến trúc tổng thể):** Nhìn ở tầm vĩ mô — hệ thống chia thành những SWC/BSW nào, giao tiếp qua cổng/interface nào, phân bổ vào Task/Core nào và ngân sách RAM/CPU ra sao.
  * **SWE.3 (Thiết kế chi tiết):** Đi sâu vào bên trong từng module/hàm C cụ thể — cấu trúc dữ liệu, máy trạng thái (`switch-case`), lưu đồ thuật toán từng hàm. Tách như vậy giúp tách biệt trách nhiệm giữa System/BSW Architect và từng lập trình viên phát triển module.

**Câu 12 (Senior hỏi):** *"Khi nghe đánh giá viên nói dự án này đạt **Base Practice** nhưng lại trượt **Generic Practice** của ASPICE, em hiểu cụ thể đội mình đang làm tốt cái gì và thiếu cái gì?"*
* **Gợi ý trả lời ghi điểm:**
  * **Base Practice** là công việc chuyên môn đặc thù của từng bước (ví dụ SWE.3 viết thiết kế chi tiết và code; SWE.4 chạy Unit Test). Đạt Base Practice nghĩa là anh em kỹ thuật có làm đúng chuyên môn.
  * **Generic Practice** là kỷ luật quản lý áp dụng cho mọi bước (lập kế hoạch, phân công người chịu trách nhiệm, quản lý phiên bản, kiểm tra chất lượng review). Trượt Generic Practice nghĩa là làm kỹ thuật thì có làm, nhưng thiếu kế hoạch, không lưu vết phiên bản hoặc làm xong không có ai review độc lập.

**Câu 13 (Senior hỏi):** *"Ở nhánh phải chữ V có 3 môi trường test hay gọi là **MiL**, **SiL** và **HiL**. Dưới góc nhìn kỹ sư nhúng, khi nào em chạy **SiL** trên PC và khi nào bắt buộc phải lên bàn **HiL**?"*
* **Gợi ý trả lời ghi điểm:**
  * **MiL (Model-in-the-Loop):** Chạy mô hình thuật toán (như Simulink) để kiểm chứng logic toán học thuần túy.
  * **SiL (Software-in-the-Loop):** Biên dịch code C thật chạy trên PC ảo hóa — cực nhanh để test hàng nghìn ca logic BSW/SWC trên CI mỗi đêm mà không cần mạch thật.
  * **HiL (Hardware-in-the-Loop):** Nạp firmware lên **ECU phần cứng thật**, nối vào tủ giả lập cảm biến/tải/CAN thật — bắt buộc phải chạy để kiểm tra ngắt phần cứng, độ trễ thời gian thực, sụt áp nguồn và phản ứng khi đứt dây vật lý.

**Câu 14 (Senior hỏi):** *"Nhiều bạn mới vào hay hỏi: 'Code em viết chạy pass hết rồi, em tự tick vào Review Checklist luôn cho nhanh được không?'. Tại sao quy trình ASPICE lại cấm tuyệt đối việc tự review bài của mình?"*
* **Gợi ý trả lời ghi điểm:**
  * Người viết code luôn có **thiên kiến xác nhận (confirmation bias)**: nếu hiểu sai yêu cầu ngay từ đầu thì cả code lẫn bộ test tự viết đều sai giống hệt nhau, tự kiểm tra sẽ không bao giờ nhìn ra.
  * ASPICE bắt buộc **Independent Peer Review** (có kỹ sư khác đọc chéo theo Checklist thống nhất) để lôi ra sớm các lỗi hiểu nhầm yêu cầu, lỗi biên mảng, race condition hoặc vi phạm thiết kế trước khi đưa lên xe thật tốn kém gấp nhiều lần.
