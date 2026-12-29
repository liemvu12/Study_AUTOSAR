# 07. ISO 26262 Functional Safety Awareness
## Masterclass Kỹ Nghệ An Toàn Chức Năng Ô Tô (ISO 26262:2018 Edition 2), Phân Tích HARA, Cấp Độ ASIL & Cơ Chế Phòng Vệ AUTOSAR Safety BSW

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Newbie đến Senior Safety Engineer)  
> **Tiêu chuẩn tham chiếu:** ISO 26262:2018 Parts 1–12 (Edition 2), AUTOSAR Classic Safety SWS (WdgM, E2E, OS Scalability Class SC3/SC4)  
> **Mã nguồn đối chiếu thực tế:** [`Fls.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c), [`linker-app.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds), [`Crc_16.c`](../../as/com/as.infrastructure/system/Crc/Crc_16.c), [`NvM.c`](../../as/com/as.infrastructure/memory/NvM/NvM.c), [`CanSM.c`](../../as/com/as.infrastructure/communication/CanSM/CanSM.c), [`EcuM.c`](../../as/com/as.infrastructure/system/EcuM/EcuM.c)  
> **Vị trí tài liệu:** [`docs/theory/07_ISO26262_Functional_Safety_Awareness.md`](../../docs/theory/07_ISO26262_Functional_Safety_Awareness.md)  

---

## Mục Lục
1. [Tại Sao Cần Functional Safety? (Với Ví Dụ Thực Tế)](#1-tại-sao-cần-functional-safety-với-ví-dụ-thực-tế)
2. [Tổng Quan Tiêu Chuẩn ISO 26262:2018 (Parts 1 — 12)](#2-iso-26262-overview)
3. [HARA — Phân Tích Mối Nguy & Đánh Giá Rủi Ro (Hazard Analysis & Risk Assessment)](#3-hara--hazard-analysis-and-risk-assessment)
4. [Cấp Độ An Toàn ASIL & Các Ví Dụ ECU Thực Tế](#4-asil-levels-với-real-ecu-examples)
   - [4.1 Cơ Chế Phân Tách Cấp Độ An Toàn (ASIL Decomposition Theo ISO 26262-9 Clause 5)](#41-cơ-chế-phân-tách-cấp-độ-an-toàn-asil-decomposition-theo-iso-26262-9-clause-5)
5. [Mục Tiêu An Toàn (Safety Goals) & Yêu Cầu An Toàn Chức Năng (FSR)](#5-safety-goals--functional-safety-requirements-fsr)
6. [Các Cơ Chế An Toàn (Safety Mechanisms) Trong AUTOSAR Classic](#6-safety-mechanisms-trong-autosar)
7. [Phát Triển Phần Mềm An Toàn Theo ISO 26262 Part 6](#7-software-development-theo-iso-26262-part-6)
8. [FMEA — Phân Tích Dạng Thất Bại & Tác Động (Failure Mode and Effects Analysis)](#8-fmea--failure-mode-and-effects-analysis)
9. [FTA — Phân Tích Cây Lỗi (Fault Tree Analysis)](#9-fta--fault-tree-analysis-top-down)
10. [Mô Hình Kiến Trúc An Toàn AUTOSAR (Safety Architecture Patterns)](#10-autosar-safety-architecture-pattern)
11. [Checklist Đánh Giá An Toàn Dành Cho Kỹ Sư BSW (Safety Review Checklist)](#11-typical-safety-review-checklist-cho-bsw-engineer)
12. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về An Toàn Chức Năng (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)](#12-bộ-câu-hỏi-phỏng-vấn-thực-chiến-về-an-toàn-chức-năng-góc-nhìn-senior-vn-hỏi-dân-nhúng--rtos--linux-chuyển-sang-autosar)
13. [Bài Tập Thực Hành Kỹ Nghệ (Hands-on Exercise)](#13-hands-on-exercise)

---

## 1. Tại Sao Cần Functional Safety? (với ví dụ thực tế)

Trong ngành công nghiệp ô tô (Automotive), software không chỉ điều khiển màn hình giải trí mà còn điều khiển hệ thống phanh (Brake), hệ thống lái (Steering) và hệ thống quản lý pin (Battery Management System - BMS). Một lỗi software ở các hệ thống consumer electronics (như điện thoại, laptop) thường chỉ gây khó chịu cho người dùng (có thể reboot lại), nhưng trong automotive, nó có thể trực tiếp đe dọa đến tính mạng con người.

**Các vụ tai nạn do lỗi software thực tế:**
- **Toyota Unintended Acceleration (2000s):** Đây là một case study kinh điển trong ngành công nghiệp ô tô. Lỗi tăng tốc ngoài ý muốn đã dẫn đến nhiều vụ tai nạn chết người. Quá trình điều tra (đặc biệt bởi NASA và nhóm chuyên gia phần mềm) chỉ ra rằng source code có hàng nghìn vi phạm MISRA-C, sử dụng global variables không kiểm soát, stack overflow và kiến trúc phần mềm không có cơ chế fail-safe đủ mạnh.
- **Lỗi hệ thống phanh ABS / Airbag không nổ:** Do các lỗi logic (race condition, timeout), hệ thống có thể bị treo (deadlock) ngay tại thời điểm tai nạn xảy ra.

**Chi phí recall vs chi phí phòng ngừa:**
- Khi một ECU bị lỗi safety trên xe đã bán ra thị trường, chi phí để recall (triệu hồi) hàng triệu xe có thể lên tới hàng tỷ USD, chưa kể đến thiệt hại khổng lồ về uy tín thương hiệu và các vụ kiện tụng (liability).
- Chi phí đầu tư vào Functional Safety (nhân sự, toolchain, third-party assessment) trong giai đoạn R&D chỉ là một phần rất nhỏ so với chi phí recall.

**Tại sao automotive software khác consumer electronics:**
- **Môi trường khắc nghiệt:** Nhiệt độ, rung lắc, nhiễu điện từ (EMI) cao có thể gây ra lỗi phần cứng ngẫu nhiên (random hardware failures như bit-flip trong RAM).
- **Real-time requirement:** Các hệ thống phanh/lái yêu cầu phản hồi trong thời gian mili-giây (hard real-time). Bỏ lỡ deadline (deadline violation) cũng bị coi là một lỗi hệ thống.

---

## 2. ISO 26262 Overview

ISO 26262 là tiêu chuẩn quốc tế về an toàn chức năng (Functional Safety) dành riêng cho hệ thống điện/điện tử (E/E) trên các phương tiện giao thông đường bộ (Road Vehicles).

**Standard này cover gì:**
Tiêu chuẩn này bao gồm toàn bộ vòng đời phát triển sản phẩm (safety lifecycle), từ lúc lên ý tưởng (concept), thiết kế (design), lập trình (implementation), kiểm thử (testing), sản xuất (production) cho đến khi xe ngừng hoạt động (decommissioning).

**Parts overview (ISO 26262 Edition 2 - 2018):**
- **Part 1:** Vocabulary (Định nghĩa thuật ngữ).
- **Part 2:** Management of functional safety (Quản lý an toàn chức năng, safety culture, quy trình tổ chức).
- **Part 3:** Concept phase (Giai đoạn lên ý tưởng, thực hiện HARA, định nghĩa Safety Goals).
- **Part 4:** Product development at the system level (Thiết kế kiến trúc hệ thống, phân bổ yêu cầu H/W và S/W).
- **Part 5:** Product development at the hardware level (Phát triển phần cứng, tính toán FMEDA).
- **Part 6:** Product development at the software level (Phát triển phần mềm, kiến trúc S/W, coding guidelines, testing).
- **Part 7:** Production, operation, service and decommissioning (Sản xuất và vận hành).
- **Part 8:** Supporting processes (Các quy trình hỗ trợ như Configuration Management, Tool Qualification).
- **Part 9:** Automotive Safety Integrity Level (ASIL)-oriented and safety-oriented analyses (Phân tích ASIL decomposition, dependent failures).
- **Part 10:** Guidelines on ISO 26262 (Hướng dẫn áp dụng).
- **Part 11:** Guidelines on application of ISO 26262 to semiconductors (Hướng dẫn cho semiconductor - chip/SoC).
- **Part 12:** Adaptation of ISO 26262 for motorcycles (Dành cho xe máy).

**Roadmap: từ concept phase đến production:**
1. Item Definition -> 2. HARA -> 3. Safety Goals -> 4. Functional Safety Concept (FSC) -> 5. Technical Safety Concept (TSC) -> 6. H/W & S/W Design & Implementation -> 7. Integration & Testing -> 8. Safety Validation -> 9. Production.

**Không cover:**
- **Cybersecurity:** ISO 26262 tập trung vào việc hệ thống không tự gây hại. Việc bảo vệ hệ thống khỏi các cuộc tấn công có chủ đích từ bên ngoài được cover bởi **ISO/SAE 21434**.
- **Machine Safety (Công nghiệp):** Được cover bởi **IEC 61508** (ISO 26262 chính là bản adaptation của IEC 61508 cho ô tô).
- **SOTIF (Safety of the Intended Functionality):** Các rủi ro do giới hạn hiệu năng của sensor (ví dụ camera bị lóa nắng) được cover bởi **ISO 21448**.

---

## 3. HARA — Hazard Analysis and Risk Assessment

HARA là bước phân tích cốt lõi trong Part 3 để xác định mức độ rủi ro (ASIL) và định nghĩa Safety Goals.

**Hazard là gì:**
Một nguồn gốc tiềm tàng gây ra tổn hại vật lý.
*Ví dụ:* "Unintended brake application" (Tự động phanh đột ngột ngoài ý muốn khi đang chạy trên cao tốc).

**Severity (Mức độ nghiêm trọng của tổn thương - S):**
- **S0:** Không có thương tích.
- **S1:** Thương tích nhẹ, trầy xước.
- **S2:** Thương tích nặng, có thể sống sót (gãy xương).
- **S3:** Thương tích đe dọa tính mạng (tử vong).

**Exposure (Tần suất xuất hiện tình huống lái xe - E):**
- **E0:** Cực kỳ hiếm gặp / Không đáng kể (Incredible situation, ví dụ: thiên thạch rơi trúng xe). Theo ISO 26262-3:2018 Clause 6.4.3, mọi tình huống chứa E0, S0 hoặc C0 đều tự động phân loại là **QM** và nằm ngoài phạm vi gán cấp ASIL.
- **E1:** Ít xảy ra (ví dụ: chạy trên đường băng tuyết ở một số quốc gia).
- **E2:** Thi thoảng xảy ra.
- **E3:** Khá thường xuyên (ví dụ: kẹt xe).
- **E4:** Gần như mọi lúc (ví dụ: lái xe trên đường nhựa thông thường).

**Controllability (Khả năng kiểm soát tình huống của tài xế hoặc người khác - C):**
- **C0:** Dễ dàng kiểm soát.
- **C1:** Khá dễ kiểm soát (ví dụ: xe mất trợ lực lái khi đang chạy chậm, tài xế vẫn bẻ lái được dù nặng).
- **C2:** Khó kiểm soát, phần lớn người lái bình thường có thể xoay xở nhưng một số thì không.
- **C3:** Không thể kiểm soát (ví dụ: xe đang chạy 120km/h mà phanh khóa cứng đột ngột).

**ASIL Formula:**
ASIL được nội suy từ ma trận của 3 yếu tố $(S, E, C)$: `ASIL` là hàm phụ thuộc vào `S`, `E`, `C`.
(Chỉ khi S>0, E>0, C>0 mới tính ASIL).

**Bảng ví dụ HARA cho BMS (Battery Management System):**
- **Hazard:** Chập mạch / Overcharge pin dẫn đến cháy nổ xe (Thermal Runaway).
- **Tình huống (Operational Situation):** Đang sạc nhanh (Fast Charging) ở trạm sạc có đông người.
- **Phân tích:**
  - Severity: **S3** (Cháy nổ pin đe dọa tính mạng nhiều người).
  - Exposure: **E4** (Sạc pin diễn ra rất thường xuyên).
  - Controllability: **C3** (Khi pin bốc cháy bùng phát, tài xế không thể kiểm soát để tránh tai nạn).
- **Kết quả:** `S3 + E4 + C3` -> **ASIL D** (Mức khắt khe nhất).

---

## 4. ASIL Levels với Real ECU Examples

ASIL (Automotive Safety Integrity Level) phân loại rủi ro từ QM (thấp nhất) đến ASIL D (cao nhất).

| ASIL | Mô tả | Ví dụ ECU/Function | Hardware requirement điển hình |
|------|-------|-------------------|---------------------|
| **QM** | Quality Management (Chỉ cần quy trình quản lý chất lượng thông thường, không yêu cầu safety ISO 26262 khắt khe). | Radio, Infotainment, AC control (Điều hòa). | Vi điều khiển thông thường, không cần Lockstep, không cần ECC RAM nghiêm ngặt. |
| **ASIL A** | Mức độ an toàn thấp nhất. | BCM (Body Control Module) - Door lock, Cửa sổ chỉnh điện. | Watchdog cơ bản, RAM parity. |
| **ASIL B** | Mức độ an toàn trung bình. | Camera lùi, Instrument Cluster (Hiển thị tốc độ), một phần của ABS/ESP. | HW Watchdog, Memory Protection Unit (MPU) cơ bản. |
| **ASIL C** | Mức độ an toàn cao. | EPS (Electric Power Steering) - Hệ thống trợ lực lái điện. | Có cơ chế dự phòng H/W, CPU có test chẩn đoán (BIST). |
| **ASIL D** | Mức độ an toàn khắt khe nhất (rủi ro tử vong cao nhất). | BMS Contactors (cắt điện cao áp), Brake-by-wire, Airbag. | Lockstep CPU (2 cores chạy đồng bộ), ECC RAM (Error-Correcting Code), Dual/Redundant Sensors, rèn luyện quy trình ngặt nghèo (MC/DC coverage). |

### 4.1 Cơ Chế Phân Tách Cấp Độ An Toàn (ASIL Decomposition Theo ISO 26262-9 Clause 5)

> 💡 **Vấn đề kỹ nghệ:**  
> Đạt chứng chỉ **ASIL D** cho toàn bộ hệ thống phần mềm và phần cứng cực kỳ đắt đỏ, phức tạp và đòi hỏi $100\%$ quy trình kiểm thử ngặt nghèo (MC/DC Coverage, Formal Verification, Diverse Redundancy).  
> **ASIL Decomposition** là kỹ thuật kiến trúc cho phép **phân tách 1 yêu cầu ASIL cao thành 2 yêu cầu độc lập có cấp ASIL thấp hơn**, giúp tối ưu hóa chi phí phát triển mà vẫn đảm bảo an toàn tuyệt đối.

#### 1. Các Quy Tắc Phân Tách Chuẩn Hóa (Decomposition Rules):
Theo ISO 26262-9:2018 Clause 5:
- $\mathbf{ASIL\ D} \longrightarrow \mathbf{ASIL\ B(D)} + \mathbf{ASIL\ B(D)}$ *(Mô hình phổ biến nhất trong ECU ô tô)*
- $\mathbf{ASIL\ D} \longrightarrow \mathbf{ASIL\ C(D)} + \mathbf{ASIL\ A(D)}$
- $\mathbf{ASIL\ D} \longrightarrow \mathbf{ASIL\ D(D)} + \mathbf{QM(D)}$
- $\mathbf{ASIL\ C} \longrightarrow \mathbf{ASIL\ B(C)} + \mathbf{ASIL\ A(C)}$ hoặc $\mathbf{ASIL\ C(C)} + \mathbf{QM(C)}$
- $\mathbf{ASIL\ B} \longrightarrow \mathbf{ASIL\ A(B)} + \mathbf{ASIL\ A(B)}$ hoặc $\mathbf{ASIL\ B(B)} + \mathbf{QM(B)}$

#### 2. Điều Kiện Tiên Quyết Sống Còn: Freedom From Interference (FFI) & Independence
Phân tách ASIL chỉ được công nhận hợp lệ nếu và chỉ nếu:
1. **Độc lập về chức năng & triển khai (Architectural Independence):** Hai phần tử phải độc lập, không dùng chung tài nguyên có thể gây lỗi chung (*Common Cause Failure - CCF*).
2. **Freedom From Interference (FFI):** Phần tử có cấp an toàn thấp hơn không được phép làm hỏng hoặc ảnh hưởng xấu đến phần tử an toàn cao hơn:
   - *Bảo vệ bộ nhớ:* Phân vùng MPU ngăn chặn ghi đè RAM/Flash.
   - *Bảo vệ thời gian:* Watchdog Manager (WdgM) và OS Timing Protection ngăn chặn chiếm dụng CPU.
   - *Bảo vệ giao tiếp:* Module E2E (End-to-End Protection) với CRC và Counter kiểm soát dữ liệu trên bus CAN/Ethernet.

```
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│                   MÔ HÌNH PHÂN TÁCH ASIL D TRÊN HỘP ĐIỀU KHIỂN BÀN ĐẠP GA (VCU)                  │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   YÊU CẦU GỐC: "Không được tăng ga ngoài ý muốn (Unintended Acceleration)" [ASIL D]             │
│                                           │                                                      │
│                                           ▼ (ASIL Decomposition)                                 │
│       ┌───────────────────────────────────┴───────────────────────────────────┐                  │
│       ▼                                                                       ▼                  │
│  [ NHÁNH 1: TÍNH TOÁN GA CHÍNH ]                        [ NHÁNH 2: GIÁM SÁT AN TOÀN ĐỘC LẬP ]   │
│  • Kênh cảm biến: ADC Channel 1                         • Kênh cảm biến: ADC Channel 2           │
│  • Xử lý góc mở bàn đạp ga                              • Giám sát tính hợp lý (Plausibility)   │
│  • Cấp an toàn gán: ASIL B(D)                           • Cấp an toàn gán: ASIL B(D)             │
│                                           │                                                      │
│                                           ▼ (So khớp dữ liệu)                                    │
│             Nếu sai lệch giữa 2 nhánh > 150mV -> NGẮT MÔ-MEN XOẮN VỀ 0!                          │
│                                                                                                  │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

## 5. Safety Goals & Functional Safety Requirements (FSR)

**Top-level Safety Goal (SG):**
Từ phân tích HARA, chúng ta định nghĩa các Safety Goals. Đây là mục tiêu cao nhất.
- *Ví dụ SG:* "Unintended battery discharge/overcharge không được xảy ra" (ASIL D).

**Phân tách theo cấp độ (Requirement Decomposition):**
1. **FSR (Functional Safety Requirements):** Ở mức hệ thống, giải thích CÁCH (What) để đạt SG.
   - *Ví dụ:* "Hệ thống phải ngắt Contactor ngay lập tức nếu điện áp pin vượt quá mức V_max trong thời gian t_max".
2. **TSR (Technical Safety Requirements):** Hiện thực FSR ở mức kỹ thuật (How) cho System/Hardware/Software.
   - *Ví dụ:* "Microcontroller phải đo điện áp pin qua kênh ADC định kỳ mỗi 10ms. Nếu V_batt > 4.2V, GPIO nối với Contactor Driver phải được kéo xuống LOW trong vòng 50ms".
3. **HWSR (Hardware Safety Requirements):** Yêu cầu cho phần cứng.
   - *Ví dụ:* Mạch ADC phải có sai số < 1%. Hardware Watchdog phải reset chip nếu MCU treo.
4. **SSR (Software Safety Requirements):** Yêu cầu chi tiết cho source code.
   - *Ví dụ:* "Task `Tsk_BmsVoltMon` phải có priority cao nhất, thực hiện đọc ADC. Nếu ADC register trả về giá trị > 0x0F00 (4.2V), gọi hàm `IoHwAb_SetContactor(LOW)`. Đồng thời `Tsk_BmsVoltMon` phải được giám sát bởi WdgM (Alive monitoring)".

---

## 6. Safety Mechanisms trong AUTOSAR

Để đáp ứng các SSR, AUTOSAR cung cấp sẵn các Standardized Safety Mechanisms.

### 6.1 Watchdog (WdgM - Watchdog Manager)
Giám sát luồng thực thi của Software.
- **Alive supervision:** Task có đang chạy đúng chu kỳ không? (Quá chậm hay quá nhanh đều lỗi).
- **Deadline monitoring:** Task có kết thúc công việc trong khoảng thời gian (deadline) cho phép không?
- **Logical supervision:** Thứ tự thực thi code có đúng không? (Task A phải chạy xong điểm X mới đến điểm Y).
- **Code example:**
  ```c
  void Tsk_SafetyCritical(void) {
      WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_SE1, WdgMConf_WdgMCheckpoint_CP_START);
      // ... do critical processing ...
      WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_SE1, WdgMConf_WdgMCheckpoint_CP_END);
  }
  ```

### 6.2 ECC (Error Correction Code) RAM
Lỗi tia vũ trụ hoặc EMI có thể làm lật 1 bit trong RAM (bit-flip).
- **Single-bit error correction:** Hardware ECC sẽ tự động sửa lỗi nếu chỉ có 1 bit bị sai (Software không sập, nhưng có thể báo lỗi).
- **Double-bit error detection:** Nếu 2 bit bị lật, ECC không sửa được nhưng phát hiện được. MCU sẽ throw Exception.
- **OS Hook:** Trong AUTOSAR OS, khi có trap/exception do double-bit ECC, OS sẽ gọi `ProtectionHook()` hoặc NMI handler để thực hiện Safe State (ví dụ reset chip, ngắt điện).

### 6.3 Lockstep CPU
Đối với ASIL D (ví dụ TI TMS570, NXP S32K3), MCU có 2 CPU cores vật lý (Core chính và Core checker).
- Checker core chạy chậm hơn vài clock cycles.
- Cả 2 core chạy chung một tập lệnh (instruction) cùng lúc.
- Hardware comparator ở đầu ra sẽ so sánh kết quả của 2 cores. Nếu sai lệch -> Phát hiện lỗi phần cứng -> Reset/Safe State ngay lập tức.
- Với Lockstep, Software developer thường viết code như cho 1 core (transparent to software).

### 6.4 Memory Protection Unit (MPU)
Bảo vệ bộ nhớ không bị ghi đè trái phép.
- **Ngăn task A ghi đè stack task B:** Nếu một QM Task bị buffer overflow, nó có thể ghi đè sang biến của một ASIL D Task. MPU phần cứng sẽ chặn thao tác này và văng `Memory Protection Exception`.
- **AUTOSAR MemMap:** Code và variables được đặt trong các section riêng biệt (`#pragma SECTION`) và AUTOSAR OS cấu hình MPU rules khi context switch.

### 6.5 Dual-sensor Redundancy
Sử dụng dư thừa phần cứng (Redundancy) để detect sensor bị hỏng.
- **Ví dụ accelerator pedal (chân ga):** Luôn có 2 cảm biến (thường là 2 biến trở ngược chiều nhau, tổng V1 + V2 = 5V).
- **Plausibility check (Code ví dụ):**
  ```c
  uint16 v1_mv = Adc_Read(CH_PEDAL_MAIN);
  uint16 v2_mv = Adc_Read(CH_PEDAL_SUB);
  if (abs((v1_mv + v2_mv) - 5000) > TOLERANCE_MV) {
      // Plausibility error -> Chân ga lỗi -> Báo đèn, giảm tốc.
      Enter_Safe_State();
  }
  ```

### 6.6 CRC Check cho NvM Data
Khi lưu data xuống EEPROM/Flash, dữ liệu có thể bị corrupt.
- **Tại sao cần CRC:** Để đảm bảo data đọc lên là nguyên vẹn (Integrity). Ví dụ: Odometer (số km), Calibration data.
- **AUTOSAR NvM CRC types:** NvM module hỗ trợ tự động tính CRC8, CRC16, CRC32 cho từng block dữ liệu (cấu hình qua tool). Nếu sai CRC khi boot, NvM sẽ load giá trị Default (ROM).

---

### 6.7 Thực Tế Các Cơ Chế An Toàn Chức Năng Trong Kho Mã Nguồn `as` (Codebase Forensics)

> [!NOTE]
> **Phân Định Chuẩn Mực ISO 26262 / AUTOSAR vs Codebase Dự Án `as`:**  
> Các cơ chế phần cứng cấp cao như **Lockstep CPU**, **ECC RAM**, **MPU Partitioning (`SC3/SC4`)**, **E2E Transformer** và module **`WdgM`** ở Mục 6.1–6.4 là **chuẩn công nghiệp trên MCU đạt ASIL-D** (như Infineon AURIX TC3xx, NXP S32K3), **chưa được hiện thực hóa** trên phần cứng STM32F107VC / codebase `as`. Tuy nhiên, ngay trong dự án `as` đã hiện thực hóa **4 nhóm cơ chế phòng vệ thực tế** có thể kiểm chứng trực tiếp từng dòng code:

#### 1. Chống Lỗi Nhảy Sai Vùng Nhớ (Runaway Code) & Khóa Phần Cứng Flash (`Fls.c` & `linker-app.lds`)
Tại [`as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c: L16-L77`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L16-L77) và [`linker-app.lds: L45-L53`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L45-L53), driver MCAL Flash áp dụng 4 lớp bảo vệ chống xóa nhầm ROM hệ điều hành:
* **Tuyến 1 — Cô lập khỏi ROM vào SRAM (`.ramtext`):**
  ```c
  #if defined(__GNUC__)
  #define FLS_RAM_FUNCTION __attribute__((section(".ramtext"), noinline))
  #else
  #define FLS_RAM_FUNCTION
  #endif
  ```
  (`Fls_LL_ErasePage_RAM` nằm tại `0x20000264`, `Fls_LL_ProgramHalfWord_RAM` nằm tại `0x200002b4` trên SRAM, tránh treo bus RWW khi xóa/ghi Flash).
* **Tuyến 2 — Hardware Lock Window:** Thanh ghi FPEC mặc định khóa cứng bằng `FLASH_Lock()` (`Fls.c: L250`), chỉ mở khóa bằng `FLASH_Unlock()` trong cửa sổ cực ngắn ngay trước khi nạp chunk và gọi `FLASH_Lock()` đóng ngay sau đó ([`Fls.c: L508-L533`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L508-L533)).
* **Tuyến 3 — Address Range Gatekeeper:** Hàm `Fls_IsAddressValid(physAddr, length)` ([`Fls.c: L220-L227`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L220-L227)) chặn mọi địa chỉ vượt dải hợp lệ.

#### 2. Bảo Toàn Dữ Liệu Thực Tế Bằng CRC16 / CRC32 (`Crc_16.c` & `NvM.c`)
* Hàm tính toán CRC16-CCITT thực tế tại [`as/com/as.infrastructure/system/Crc/Crc_16.c: L68-L78`](../../as/com/as.infrastructure/system/Crc/Crc_16.c#L68-L78):
  ```c
  uint16 Crc_CalculateCRC16(	const uint8* dataPtr,
  							uint32 len,
  							uint16 startVal ) {
  	int counter;
  	uint16 crc = startVal;

  	for( counter = 0; counter < len; counter++) {
  		crc = (crc<<8) ^ crc16tab[((crc>>8) ^ *(char *)dataPtr++)&0x00FF];
  	}
  	return crc;
  }
  ```
* Điểm gọi kiểm chứng tính toàn vẹn bên trong [`NvM.c: L1022-L1065`](../../as/com/as.infrastructure/memory/NvM/NvM.c#L1022-L1065):
  Khi đọc block từ Flash lên RAM (`BLOCK_STATE_CALC_CRC_READ`), `NvM` tính lại `Crc_CalculateCRC16(...)` hoặc `Crc_CalculateCRC32(...)` và so sánh CRC vừa tính với `admPtr->RamCrc.crc16` / `admPtr->RamCrc.crc32` (`L1065`). Nếu sai lệch, `NvM` từ chối dùng dữ liệu hỏng và khôi phục bằng giá trị ROM mặc định.

#### 3. Cơ Chế Fail-Safe Phục Hồi Bus-Off Mạng CAN (`CanSM.c`)
Tại [`CanSM.c: L346-L415`](../../as/com/as.infrastructure/communication/CanSM/CanSM.c#L346-L415), khi ngắt CAN báo lỗi `CanSM_ControllerBusOff()` (`L83-L97`), máy trạng thái thực hiện phục hồi 2 cấp độ (L1 thử nhanh $\rightarrow$ vượt `CanSMBorCounterL1ToL2` chuyển sang L2 giãn thời gian $\rightarrow$ nếu vẫn lỗi quá ngưỡng `CanSMBorCounterL2Err` tại `L391-L396`, báo lỗi chẩn đoán lên DEM: `Dem_ReportErrorStatus(CanSM_Config->Networks[NetworkHandle].CanSMBusOffDemEvent, DEM_EVENT_STATUS_FAILED);`).

#### 4. Bounded Loops & Chống Khóa Chết Khi Boot (`EcuM.c`)
Thay vì vòng lặp vô hạn chờ `readAllResult` bằng `NVM_REQ_PENDING` dễ làm ECU treo vĩnh viễn nếu chip Flash chết, [`EcuM.c: L307-L323`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L307-L323) bắt buộc gắn giới hạn timeout phần cứng `EcuMNvramReadAllTimeout`:
```c
	do {
		Schedule();
		SchM_RunMemory();
		/* Read the multiblock status */
		NvM_GetErrorStatus(0, &readAllResult);
		tickTimerElapsed = GetTimer(&nvmTimer);
#ifdef USE_DET
		if((0u == (tickTimerElapsed%OS_TICKS_PER_SECOND)) && (tickTimerElapsed2 != tickTimerElapsed))
		{
			tickTimerElapsed2=tickTimerElapsed;
			printf("loading NVM... %d s elapsed, will timeout when %d s elapsed!\n",
						tickTimerElapsed/OS_TICKS_PER_SECOND,
						EcuM_World.config->EcuMNvramReadAllTimeout/1000);
		}
#endif
		/* The timeout EcuMNvramReadAllTimeout is in ms */
	} while( (readAllResult == NVM_REQ_PENDING) && (tickTimerElapsed < MS2TICKS(EcuM_World.config->EcuMNvramReadAllTimeout)) );
```

---

## 7. Software Development theo ISO 26262 Part 6

**Design constraints:**
ISO 26262 cấm/hạn chế các kỹ thuật lập trình dễ gây lỗi khó đoán định:
- **No dynamic memory (malloc/free):** Gây memory leak và heap fragmentation. Mọi biến phải cấp phát tĩnh (static/global) hoặc trên stack với size hữu hạn.
- **No recursion:** Đệ quy dễ gây stack overflow.
- **Bounded loops:** Các vòng lặp `while/for` phải có giới hạn điều kiện thoát chắc chắn (timeout/max iteration) để tránh dead loop (infinite loop).

**MISRA-C 2012 compliance:**
- **Tại sao MISRA-C:** C language có rất nhiều "Undefined Behaviors" (UB). MISRA-C là tập hợp các quy tắc bắt buộc phải tuân theo để viết code an toàn (Ví dụ: không cast pointer bừa bãi, gán giá trị rõ ràng, không dùng Goto). Các dự án ASIL bắt buộc phải pass Static Code Analysis (vd: QAC, Polyspace) cho MISRA-C.

**Testing & MC/DC (Modified Condition/Decision Coverage):**
- **Statement & Branch Coverage:** Cho ASIL A/B.
- **MC/DC Coverage:** Bắt buộc mạnh mẽ (Highly Recommended) cho ASIL C/D. Đảm bảo mọi điều kiện (condition) trong lệnh `if (A && B)` đều đã được test khả năng làm thay đổi kết quả (decision) một cách độc lập.

**Code Review Requirements:**
Review không chỉ là nhìn bằng mắt, mà phải có checklist rõ ràng, reviewer phải có đủ năng lực (competence), và phải lưu lại bằng chứng (review report/record) để phục vụ cho các đợt Safety Audit.

---

## 8. FMEA — Failure Mode and Effects Analysis

FMEA là phương pháp phân tích rủi ro quy nạp (Bottom-up).
- **Concept đơn giản:** Nếu linh kiện/module X bị hỏng theo cách Y (Failure Mode), thì tác động đến toàn hệ thống là gì (Effect)?
- **Hardware FMEA (FMEDA):** Phân tích từng điện trở, tụ điện, IC (VD: Điện trở bị chập, bị hở mạch).
- **Software FMEA:** Phân tích từng function, biến số (VD: Hàm tính toán trả về giá trị sai, biến bị tràn (overflow), timeout).

**Ví dụ FMEA table cho BMS Current Sensor (Đơn giản hóa):**
| Item | Failure Mode | Local Effect | System Effect (Hazard) | Severity | Safety Mechanism |
|------|-------------|--------------|------------------------|----------|------------------|
| Current Sensor | Trả về 0A trong khi đang có dòng xả lớn (Stuck at 0). | Software không nhận diện được dòng xả thực tế. | Pin bị Overcurrent -> Overheating -> Cháy. | S3 | Redundant current estimation via Voltage drop; Plausibility check. |

---

## 9. FTA — Fault Tree Analysis (Top-down)

FTA là phương pháp phân tích diễn dịch (Top-down).
- **Concept:** Bắt đầu từ một sự cố cấp hệ thống (Top Event / Hazard), sau đó vẽ sơ đồ cây để tìm ra các nguyên nhân gốc rễ (Root causes) dẫn đến sự cố đó.
- **Logic Gates:** Sử dụng cổng AND (tất cả lỗi cùng xảy ra) và OR (chỉ cần 1 lỗi xảy ra).

**Ví dụ FTA cho "Unintended vehicle acceleration" (Top Event):**
- Top Event: Unintended acceleration
  - `OR GATE`:
    - Event 1: Kẹt cơ khí ở chân ga (Mechanical stuck).
    - Event 2: Lỗi MCU tính toán sai torque (Software bug).
      - `AND GATE` (ASIL Decomposition):
        - Nguyên nhân 2a: Main function tính sai torque.
        - Nguyên nhân 2b: Safety Monitor function không phát hiện được lỗi.
    - Event 3: Lỗi CAN bus bị inject message giả (Cybersecurity).

---

## 10. AUTOSAR Safety Architecture Pattern

**QM partition vs ASIL partition trong AUTOSAR OS:**
- Ứng dụng thường được chia thành các OS Applications (Partition).
- **QM Partition:** Chứa code không an toàn (Infotainment, logging). Nếu crash, hệ thống vẫn an toàn.
- **ASIL Partition:** Chứa code safety-critical. Được bảo vệ bởi MPU. Nếu partition này crash, xe phải vào Safe State.
- *Nguyên tắc:* QM không được phép gọi trực tiếp code ASIL (để tránh lây nhiễm rủi ro - Freedom from Interference - FFI).

**ASIL decomposition:**
Một kỹ thuật rất phổ biến để giảm chi phí phần cứng/phần mềm.
- `ASIL D -> ASIL B(D) + ASIL B(D)`.
- Thay vì phải làm 1 khối thuật toán siêu phức tạp ở chuẩn ASIL D, ta làm 2 khối song song và độc lập ở chuẩn ASIL B. Nếu cả 2 đều hỏng cùng lúc (rất khó) thì mới gây ra ASIL D.

**Trusted Functions vs Untrusted SWCs:**
- Khi SWC ở QM Partition (Untrusted) muốn tương tác với OS hoặc ASIL Partition (Trusted), nó không thể gọi API trực tiếp. Nó phải gọi qua một cơ chế ngắt phần mềm gọi là `Trusted Function Call` (TFC). OS sẽ check quyền trước khi thực thi.

---

## 11. Typical Safety Review Checklist cho BSW Engineer

Khi BSW Engineer submit code, Safety Reviewer (như tôi) sẽ soi các điểm sau:
1. **MISRA-C Warnings:** Có bất kỳ warning nào bị "justify" (bỏ qua) một cách vô lý không?
2. **Global Variables:** Biến global có được bảo vệ chống lại Data Consistency/Race condition (VD: dùng Spinlock, Disable Interrupt) khi nhiều task cùng truy cập không?
3. **Pointers:** Pointer có được check `NULL` trước khi dereference không?
4. **Timeouts:** Các vòng lặp `while` chờ thanh ghi phần cứng `HW_REG` khác `READY` có timeout counter không? (Chống infinite loop nếu HW chết).
5. **Memory Mapping:** Các biến của ASIL module đã được map đúng vào phân vùng RAM ASIL chưa?
6. **Init phase:** Các thanh ghi safety (Watchdog, MPU) đã được khởi tạo trước khi bật ngắt chưa?

**Common findings và cách fix:**
- *Finding:* Dùng `while(1)` hoặc chờ cờ phần cứng không có giới hạn. -> *Fix:* Thêm biến đếm (timeout counter), nếu hết đếm mà cờ chưa set thì báo DET/DEM error.
- *Finding:* Ép kiểu (cast) con trỏ không an toàn. -> *Fix:* Sử dụng union hoặc memcpy nếu cần thiết, tuân thủ MISRA.

---

## 12. Bộ Câu Hỏi Phỏng Vấn Thực Chiến Về An Toàn Chức Năng (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)

> **Bối cảnh buổi phỏng vấn:** Bạn xuất thân làm Embedded / RTOS / Linux. Khi sang dự án ô tô, bạn không cần học thuộc lòng hết bộ tiêu chuẩn ISO 26262 dày hàng nghìn trang, nhưng anh Senior cần kiểm tra xem bạn có hiểu **tư duy phòng vệ, tách vùng an toàn và kỷ luật code** để tránh gây tai nạn trên xe hay không.

---

### Vòng 1: Tư Duy An Toàn & Khác Biệt Với Nhúng Dân Dụng

**Câu 1 (Senior hỏi):** *"Làm thiết bị IoT hay Linux công nghiệp bị treo thì cùng lắm watchdog reset 1–2 giây rồi chạy tiếp. Sao sang ô tô người ta cứ nhắc mãi ISO 26262 với ASIL A/B/C/D, chẳng lẽ reset watchdog chưa đủ à?"*
* **Gợi ý trả lời ghi điểm:**
  * Thiết bị dân dụng treo thì người dùng tắt bật lại là xong; còn trên xe đang chạy cao tốc, một con chip điều khiển phanh hoặc trợ lực lái chỉ cần treo hoặc ra lệnh sai 100ms là đủ gây tai nạn chết người.
  * Vì vậy ô tô phân cấp mức độ rủi ro từ QM (không yêu cầu an toàn đặc biệt) đến ASIL A, B, C, D (mức cao nhất như phanh, lái, túi khí). Càng lên mức ASIL cao, hệ thống càng không được phép "tin" vào một biến hay một con chip đơn lẻ, mà phải có cơ chế tự phát hiện lỗi trong vài mili-giây để đưa xe về trạng thái an toàn (*Safe State*, ví dụ ngắt mô-tơ trợ lực hoặc giữ lực phanh cơ).

**Câu 2 (Senior hỏi):** *"Trong Linux em quen dùng MMU tách riêng từng tiến trình để app này crash không kéo sập app khác. Sang vi điều khiển AUTOSAR Classic không có MMU, làm sao ngăn một module giải trí hay log (QM) ghi bậy vào RAM của module điều khiển phanh (ASIL D)?"*
* **Gợi ý trả lời ghi điểm:**
  * Dù không có MMU ảo hóa địa chỉ, MCU ô tô có bộ bảo vệ phần cứng **MPU (Memory Protection Unit)**.
  * Hệ điều hành AUTOSAR cấu hình phân vùng độc lập (*OS-Application Partition*): các Task/ISR mức QM chỉ được cấp quyền đọc/ghi trong dải RAM của mình. Nếu con trỏ bên QM trỏ nhầm hoặc tràn mảng ghi sang vùng RAM của ASIL D, phần cứng MPU lập tức ngắt lỗi bộ nhớ (*Memory Protection Fault*) để OS chặn lại trước khi dữ liệu bị hỏng. Tư duy "cách ly không cho phần kém tin cậy phá phần an toàn" này gọi là *Freedom from Interference* (FFI).

**Câu 3 (Senior hỏi):** *"Dân làm RTOS hay bật một cái Watchdog cứng rồi trong task chính rảnh tay là đá (`kick`) nó một phát. Trong AUTOSAR sao lại đẻ ra module `WdgM` phức tạp, giám sát cả 'Alive' lẫn 'Deadline'?"*
* **Gợi ý trả lời ghi điểm:**
  * Đá watchdog kiểu truyền thống chỉ biết CPU còn chạy chứ không biết code có đang kẹt vòng lặp hay chạy lệch luồng không (ví dụ ngắt timer vẫn đều đặn đá watchdog trong khi task điều khiển chính đã chết đứng).
  * `WdgM` giải quyết bằng 3 tầng giám sát ngay trong phần mềm trước khi cho phép đá phần cứng:
    1. *Alive Supervision:* Đếm xem mỗi hàm/task có chạy đúng tần suất kỳ vọng không (tránh chạy quá nhanh hoặc đứng hình).
    2. *Deadline Supervision:* Đo thời gian từ điểm bắt đầu đến điểm kết thúc xem có bị trễ hạn không.
    3. *Logical Supervision:* Kiểm tra các bước trạng thái có đi đúng thứ tự thiết kế không (ví dụ không thể nhảy cóc qua bước kiểm tra an toàn). Chỉ khi cả 3 đạt thì `WdgM` mới cho phép gia hạn watchdog thật.

---

### Vòng 2: Kỷ Luật Viết Code C, Bảo Vệ Dữ Liệu & Kiểm Thử

**Câu 4 (Senior hỏi):** *"Làm nhúng C bình thường em hay ép kiểu con trỏ (`void*`), cấp phát động `malloc` hay dùng bit-shift cho gọn. Sang dự án ô tô bị rule MISRA-C báo đỏ lòm, em giải thích xem MISRA-C sinh ra để chặn cái gì, và nếu bắt buộc phải phạm rule (ví dụ viết driver thanh ghi) thì xử lý sao?"*
* **Gợi ý trả lời ghi điểm:**
  * Ngôn ngữ C có rất nhiều vùng *hành vi không xác định* (Undefined Behavior — ví dụ tràn số nguyên có dấu, dịch bit quá độ rộng, đọc con trỏ chưa khởi tạo) khiến các trình biên dịch khác nhau dịch ra kết quả khác nhau hoặc gây lỗi ngầm lúc chạy lâu. MISRA-C sinh ra để khóa những thói quen nguy hiểm đó lại.
  * Nếu bắt buộc phải vi phạm để làm việc với phần cứng (như ép địa chỉ số nguyên thành con trỏ thanh ghi trong MCAL), không được tự ý bỏ qua mà phải lập phiếu xin ngoại lệ (*Deviation Record*), giải thích rõ lý do kỹ thuật và chứng minh cách kiểm soát an toàn cho phần code đó.

**Câu 5 (Senior hỏi):** *"Làm dự án bình thường em test bao phủ dòng lệnh (Statement/Branch Coverage) đã thấy kỹ lắm rồi. Sao với các hàm an toàn mức ASIL D người ta lại bắt test tới **MC/DC Coverage**?"*
* **Gợi ý trả lời ghi điểm:**
  * Với một câu lệnh `if (A && B)` hoặc `if (A || B)`, Branch Coverage chỉ cần test đủ nhánh đúng và nhánh sai là đạt 100%, nên rất dễ bỏ sót trường hợp một điều kiện con bên trong bị lỗi kẹt cứng.
  * *MC/DC (Modified Condition/Decision Coverage)* bắt buộc thiết kế test case chứng minh từng điều kiện con (`A`, `B`) đều có khả năng tự mình làm thay đổi kết quả cuối cùng của cả biểu thức `if`, giúp lôi ra hết lỗi logic ẩn hoặc lỗi phần cứng khiến một tín hiệu đầu vào không còn tác dụng.

**Câu 6 (Senior hỏi):** *"Trên mạng CAN trong xe có rất nhiều nhiễu điện từ, làm sao để hai ECU nhận biết được gói tin truyền đi không chỉ bị lật bit (CRC), mà còn bị mất gói, lặp gói cũ (replay) hay bị trễ quá lâu?"*
* **Gợi ý trả lời ghi điểm:**
  * Chỉ dùng CRC phần cứng của khung CAN là chưa đủ vì nó chỉ kiểm tra toàn vẹn đường truyền vật lý, không phát hiện được lỗi kẹt dữ liệu ở phần mềm gửi hoặc nhận nhầm gói cũ lặp lại.
  * Vì vậy AUTOSAR dùng thư viện **E2E Protection** kẹp thêm vào payload dữ liệu ứng dụng: một bộ đếm tăng dần (*Counter*) để bắt lỗi mất gói hoặc lặp gói, một mã *CRC* tính trên toàn bộ dữ liệu + Data ID để bắt lỗi sai dữ liệu hoặc nhầm loại bản tin. Tầng nhận kiểm tra khớp hết mới đưa cho thuật toán điều khiển dùng.

---

### Vòng 3: Kiến Trúc Phần Cứng & Phản Ứng Khi Đụng Lỗi Thật

**Câu 7 (Senior hỏi):** *"Nghe nói chip ô tô hay có nhân **Lockstep** và **ECC RAM**. Với góc nhìn dân nhúng, em hiểu hai thứ đó giúp gì cho code mình chạy?"*
* **Gợi ý trả lời ghi điểm:**
  * Khi xe chạy ngoài trời, nhiễu điện từ mạnh hoặc tia bức xạ có thể làm lật bit trong RAM hoặc khiến nhân CPU tính sai một phép tính.
  * **Lockstep CPU** là cặp 2 nhân chạy song song cùng một luồng lệnh (lệch nhau vài nhịp clock); nếu kết quả đầu ra của hai nhân lệch nhau dù chỉ 1 bit, phần cứng lập tức báo lỗi ngay mà phần mềm không cần tự so sánh.
  * **ECC RAM** đính kèm các bit sửa lỗi vào mỗi ô nhớ: tự động sửa thầm lặng lỗi lật 1 bit và báo ngắt lỗi phần cứng nếu lật 2 bit, giúp biến điều khiển không bị sai số ngẫu nhiên.

**Câu 8 (Senior hỏi):** *"Nếu công ty giao cho em dùng một thư viện xử lý có sẵn (hoặc driver bên thứ 3 không làm theo quy trình an toàn) đưa vào hệ thống cần đạt ASIL B, em đề xuất phương án gì để sếp và khách hàng chấp nhận?"*
* **Gợi ý trả lời ghi điểm:**
  * Cách thực tế và ít tốn kém nhất là **cách ly nó vào phân vùng QM** (dùng MPU bảo vệ vùng nhớ và `WdgM` canh thời gian), sau đó đặt một lớp kiểm tra tính hợp lý (*Plausibility Check*) viết theo chuẩn ASIL B ở đầu ra để kiểm chứng kết quả trước khi dùng.
  * Nếu thư viện đó bắt buộc phải nằm trực tiếp trên luồng an toàn ASIL B thì không có đường tắt: phải thực hiện đánh giá bổ sung (*Software Qualification* hoặc quy trình *SEooC*) để chứng minh nó đủ tin cậy qua kiểm thử và rà soát mã nguồn.

---

### Vòng 4: Góc Nhìn Mở Rộng — Phân Tích Rủi Ro, Phân Rã ASIL & Chứng Minh An Toàn

**Câu 9 (Senior hỏi):** *"Khi đánh giá mức độ nguy hiểm HARA dựa trên 3 yếu tố Severity (mức độ nặng), Exposure (tần suất gặp) và Controllability (khả năng người lái kiểm soát). Tại sao cùng một lỗi mất trợ lực lái, khi đỗ xe lại khác với khi chạy 120 km/h?"*
* **Gợi ý trả lời ghi điểm:**
  * Khả năng kiểm soát của tài xế (**Controllability**) và mức độ va chạm (**Severity**) khác hẳn nhau. Ở tốc độ chậm khi đỗ xe, mất trợ lực chỉ làm vô lăng nặng hơn nhưng tài xế dễ dàng đạp phanh dừng lại ngay. Ở 120 km/h trên cao tốc, đánh lái lệch nhẹ hoặc mất kiểm soát đột ngột có thể gây lật xe hoặc đâm liên hoàn, đẩy mức ASIL lên rất cao.

**Câu 10 (Senior hỏi):** *"Nghe nói kỹ thuật **ASIL Decomposition** có thể tách một bài toán ASIL D thành hai nhánh `ASIL B + ASIL B` cho đỡ tốn công làm từng phần. Vậy tách như thế thì mức độ nguy hiểm của tai nạn có giảm xuống còn B không?"*
* **Gợi ý trả lời ghi điểm:**
  * **Không hề giảm mức nguy hiểm gốc** — tai nạn vẫn nghiêm trọng ở mức D. Ta chỉ phân bổ gánh nặng phát triển sang 2 thành phần **độc lập nhau hoàn toàn** (ví dụ 2 cảm biến khác loại, 2 thuật toán hoặc 2 kênh phần cứng riêng biệt).
  * Điều kiện sống còn để hợp lệ là phải chứng minh **không có lỗi chung nguồn gốc (Common Cause / Dependent Failure)** — ví dụ hai nhánh không được dùng chung 1 nguồn cấp hay 1 chân ADC mà lỗi một điểm làm chết cả hai cùng lúc.

**Câu 11 (Senior hỏi):** *"Trong dự án an toàn hay nghe nhắc hai phương pháp phân tích lỗi là **FMEA** và **FTA**. Dưới góc nhìn kỹ sư viết phần mềm, hai cái này nhìn lỗi theo hướng ngược nhau thế nào?"*
* **Gợi ý trả lời ghi điểm:**
  * **FMEA (Bottom-up — từ dưới lên):** Bắt đầu từ từng linh kiện hoặc từng hàm/module nhỏ (ví dụ: *"Nếu chân ADC này chập nguồn 5V hoặc biến đếm này bị tràn thì hệ thống bị sao?"*) để rà soát xem nó có gây nguy hiểm ở cấp xe không.
  * **FTA (Top-down — từ trên xuống):** Bắt đầu từ một tai nạn cụ thể ở cấp xe (ví dụ: *"Xe tự tăng tốc ngoài ý muốn"*), rồi vẽ cây logic `AND`/`OR` phân rã ngược xuống để tìm ra mọi tổ hợp nguyên nhân phần cứng/phần mềm có thể dẫn tới tai nạn đó.

**Câu 12 (Senior hỏi):** *"Ở dự án Linux/nhúng thường em tải GCC về cài là code chạy luôn. Tại sao làm ECU đạt ASIL D người ta lại phải tốn tiền mua bản compiler đã qua **Tool Qualification**?"*
* **Gợi ý trả lời ghi điểm:**
  * Nếu chính trình biên dịch sinh sai mã máy (ví dụ tối ưu hóa làm mất một câu lệnh kiểm tra an toàn `if`), thì dù code C viết chuẩn đến đâu sản phẩm vẫn có lỗi ngầm.
  * Theo ISO 26262 Part 8, với các công cụ có ảnh hưởng trực tiếp tới mã thực thi mà lỗi của nó khó bị phát hiện hết ở bước test, đội ngũ phát triển bắt buộc phải chứng minh độ tin cậy của công cụ (**Tool Qualification**) thông qua bộ kiểm thử chuyên dụng hoặc chạy quy trình kiểm chứng bổ sung.

**Câu 13 (Senior hỏi):** *"Làm sao để chứng minh với khách hàng là cơ chế bảo vệ bộ nhớ **MPU** hay **Watchdog** em cấu hình thực sự chạy đúng chứ không chỉ là 'có bật trên giấy'?"*
* **Gợi ý trả lời ghi điểm:**
  * Phải thực hiện **Fault Injection Testing (Kiểm thử tiêm lỗi)**: chủ động tạo ra một kịch bản lỗi giả lập lúc chạy (như ép một Task QM cố tình ghi đè vào địa chỉ RAM của Task ASIL D, hoặc cố tình cho một Task lặp chậm quá hạn deadline) và ghi log chứng minh hệ thống phát hiện đúng lỗi, kích hoạt Hook bảo vệ và đưa ECU về trạng thái an toàn đúng thời gian quy định.

**Câu 14 (Senior hỏi):** *"Với xe tự hành hay ADAS, một camera hoàn toàn không hỏng phần cứng, code chạy không bug, nhưng trời sương mù trắng xóa nên không nhận ra xe phía trước. Cái đó ISO 26262 có xử lý hết không?"*
* **Gợi ý trả lời ghi điểm:**
  * Không. ISO 26262 tập trung vào lỗi hỏng hóc phần cứng hoặc lỗi phần mềm (*malfunctioning behavior*). Tình huống hệ thống hoạt động đúng thiết kế nhưng vẫn gây nguy hiểm do giới hạn công nghệ cảm biến hoặc thuật toán AI thuộc phạm vi của chuẩn **SOTIF (ISO 21448 — Safety of the Intended Functionality)**, bổ sung trực tiếp cho ISO 26262 trên các dòng xe thông minh.

## 13. Hands-on Exercise

**Tình huống:** Bạn đang thiết kế hệ thống **BMS (Battery Management System)** cho xe điện.
**Chức năng:** Giám sát nhiệt độ Cell pin. Nếu nhiệt độ > 60°C, phải ngắt Relay (Contactor) trong vòng 100ms.

**Bước 1: Phân tích HARA (Giả định)**
- **Hazard:** Pin quá nhiệt dẫn đến bốc cháy toàn bộ xe.
- **S (Severity):** S3 (Gây tử vong).
- **E (Exposure):** E4 (Xe hoạt động hàng ngày, sạc/xả liên tục).
- **C (Controllability):** C3 (Không thể kiểm soát khi xe đã cháy).
- -> **ASIL Level:** ASIL D.

**Bước 2: Định nghĩa Safety Goal & FSR**
- **Safety Goal (SG):** BMS phải ngăn chặn Cell pin vượt quá 60°C do xả/sạc quá mức (ASIL D).
- **FSR_01:** BMS phải liên tục đo nhiệt độ của các Cell pin (ASIL D).
- **FSR_02:** Khi phát hiện T_cell > 60°C, BMS phải ngắt Contactor trong < 100ms (ASIL D).

**Bước 3: Xác định Safety Mechanisms cần implement (TSR/SSR)**
- **Hardware:**
  - Sử dụng ít nhất 2 cảm biến nhiệt độ (NTC) cho mỗi module pin (Redundancy).
  - Vi điều khiển (MCU) đạt chuẩn ASIL D (có Lockstep, ECC).
- **Software:**
  - **Plausibility Check:** So sánh giá trị của Sensor 1 và Sensor 2. Nếu sai lệch > 5°C, đánh cờ lỗi (Sensor Failure).
  - **WdgM:** Giám sát task đọc nhiệt độ (`Tsk_ReadTemp`). Nếu task này bị treo (không update được nhiệt độ mới), WdgM phải reset MCU.
  - **E2E Protection:** Nếu nhiệt độ được truyền qua CAN đến một ECU khác để xử lý, bản tin CAN phải có CRC và Rolling Counter (E2E Profile 1/2) để chống nhiễu trên đường truyền.
  - **Timeout Monitoring:** Vòng lặp đọc ADC phải có giới hạn (Timeout) tránh tình trạng `while(ADC_NOT_READY)` vĩnh viễn.

---
*(Tài liệu này là tài sản tham khảo nội bộ và dành cho việc đào tạo chuyên sâu)*

