# Chuyên Đề 05: ARXML Meta-Model, Toolchain Engineering, ECU Integration & Mock Interview
## Masterclass Phân Tích Cấu Trúc ARXML, Quy Trình Toolchain Vector DaVinci/Tresos, Chu Trình Khởi Động EcuM/BswM và 15 Câu Hỏi Phỏng Vấn Thực Chiến

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Newbie to Expert)
> **Tiêu chuẩn tham chiếu:** AUTOSAR Toolchain SWS, AUTOSAR EcuM SWS, AUTOSAR BswM SWS, AUTOSAR WdgM SWS, ARXML Schema Release 4.x  
> **Mã nguồn đối chiếu thực tế:** Kho mã nguồn [Study_AUTOSAR-main/as/](../../as) (`com/as.infrastructure/system/EcuM/`, `com/as.tool/config.infrastructure.system/`)  
> **Vị trí tài liệu:** [`docs/theory/05_Toolchain_ARXML_And_ECU_Integration.md`](../../docs/theory/05_Toolchain_ARXML_And_ECU_Integration.md)

---

## Mục Lục

1. [Bản Chất Kỹ Thuật Của ARXML & Mô Hình AUTOSAR Meta-Model](#1-bản-chất-kỹ-thuật-của-arxml--mô-hình-autosar-meta-model)
2. [Phân Loại 4 Tệp ARXML Cốt Lõi Trong Dự Án Ô Tô](#2-phân-loại-4-tệp-arxml-cốt-lõi-trong-dự-án-ô-tô)
   - [2.1 Bảng Đối Chiếu Thực Chiến: ARXML Chuẩn Công Nghiệp (Vector/EB Multi-ECU) vs ARXML Dự Án Này (`parai/as`)](#21-bảng-đối-chiếu-thực-chiến-arxml-chuẩn-công-nghiệp-vectoreb-multi-ecu-vs-arxml-dự-án-này-paraias)
3. [Quy Trình Công Cụ Kỹ Nghệ Ô Tô (Industry Toolchain Workflow)](#3-quy-trình-công-cụ-kỹ-nghệ-ô-tô-industry-toolchain-workflow)
   - [3.1 Bản Chất Kỹ Nghệ: File ARXML Sinh Ra Những Gì? (BSW Static Core vs. Generated Code)](#31--bản-chất-kỹ-nghệ-file-arxml-sinh-ra-những-gì-bsw-static-core-vs-generated-code)
   - [3.2 Nghịch Lý Linker Script Trong Toolchain & ECU Integration (So Sánh AUTOSAR vs Bare-Metal vs Linux/Zephyr)](#32--nghịch-lý-linker-script-trong-toolchain--ecu-integration-so-sánh-toàn-diện-autosar-linker-vs-bare-metal-vs-linuxzephyr)
     - [3.2.5 Thực Tế Nghề Nghiệp: Kỹ Sư BSW Có Cần Đụng Vào Linker Script Không? Tôi Có Cần Học Không?](#325-thực-tế-nghề-nghiệp-kỹ-sư-bsw-có-cần-đụng-vào-linker-script-không-tôi-có-cần-học-không)
   - [3.3 Kiến Trúc Hợp Nhất Cấu Hình Đa Tệp (Multi-File XML Aggregation) & Cơ Chế Đóng Gói Module](#33--kiến-trúc-hợp-nhất-cấu-hình-đa-tệp-multi-file-xml-aggregation--cơ-chế-đóng-gói-module)
   - [3.4 Phương Pháp Luận Của Chief Engineer: Giải Mã "Khoảng Cách Nhận Thức" Từ ARXML Đến Code Thực Thi (The Cognitive Gap & 3-Step Tracing)](#34--phương-pháp-luận-của-chief-engineer-giải-mã-khoảng-cách-nhận-thức-từ-arxml-đến-code-thực-thi-the-cognitive-gap--3-step-tracing)
4. [Chu Trình Khởi Động & Vòng Đời Tích Hợp ECU (ECU Integration & Lifecycle)](#4-chu-trình-khởi-động--vòng-đời-tích-hợp-ecu-ecu-integration--lifecycle)
   - [4.1 Phân Định Khởi Tạo Ngoại Vi: Standalone Mode vs Bootloader Integration](#41-phân-định-khởi-tạo-ngoại-vi-standalone-mode-vs-bootloader-integration)
   - [4.2 Kiến Trúc BswM Chuẩn AUTOSAR & Pha Tắt Máy (`EcuM_Shutdown` / Sleep)](#42-kiến-trúc-bswm-chuẩn-autosar--pha-tắt-máy-ecum_shutdown--sleep)
5. [Cơ Chế & Kiến Trúc Khởi Tạo Driver Trong AUTOSAR (Từ Khuôn Mẫu Chung Đến Ví Dụ Thực Tế)](#5-cơ-chế--kiến-trúc-khởi-tạo-driver-trong-autosar-từ-khuôn-mẫu-chung-đến-ví-dụ-thực-tế)
   - [5.1 Câu Trả Lời Ngắn: Các Driver Có Một Cách Khởi Tạo Chung Không?](#51-câu-trả-lời-ngắn-các-driver-có-một-cách-khởi-tạo-chung-không)
   - [5.2 Khung 4 Bước & Cấu Trúc Dữ Liệu Khởi Tạo Chung](#52-khung-4-bước--cấu-trúc-dữ-liệu-khởi-tạo-chung)
   - [5.3 Phân Tích 4 Kiểu Khởi Tạo Thực Tế Trong Mã Nguồn `as`](#53-phân-tích-4-kiểu-khởi-tạo-thực-tế-trong-mã-nguồn-as)
   - [5.4 Bảng Tổng Hợp So Sánh & Lưu Ý Chuẩn AUTOSAR vs `as`](#54-bảng-tổng-hợp-so-sánh--lưu-ý-chuẩn-autosar-vs-as)
6. [Giám Sát An Toàn Chương Trình (Watchdog Manager - WdgM Masterclass)](#6-giám-sát-an-toàn-chương-trình-watchdog-manager---wdgm-masterclass)
7. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến: Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR](#7-bộ-câu-hỏi-phỏng-vấn-thực-chiến-góc-nhìn-senior-vn-hỏi-dân-nhúng--rtos--linux-chuyển-sang-autosar)

---

## 1. Bản Chất Kỹ Thuật Của ARXML & Mô Hình AUTOSAR Meta-Model


Trong kỹ nghệ phần mềm ô tô, **ARXML** không phải là file XML thông thường mà là sự cụ thể hóa tuần tự (*Serialization*) của mô hình dữ liệu trừu tượng **AUTOSAR Meta-Model**:

```text
┌─────────────────────────────────────────────────────────────────────────┐
│                    AUTOSAR META-MODEL (Khuôn Mẫu Chuẩn)                 │
└────────────────────────────────────┬────────────────────────────────────┘
                                     │ Định nghĩa thực thể & ràng buộc
                                     ▼
┌─────────────────────────────────────────────────────────────────────────┐
│                   THỰC THỂ THIẾT KẾ (SWC, Port, PDU, Signal)            │
└────────────────────────────────────┬────────────────────────────────────┘
                                     │ Instantiation (Hiện thực hóa)
                                     ▼
┌─────────────────────────────────────────────────────────────────────────┐
│                        FILE CẤU HÌNH (.arxml)                           │
└────────────────────────────────────┬────────────────────────────────────┘
                                     │ Trao đổi cấu hình
                                     ▼
┌─────────────────────────────────────────────────────────────────────────┐
│               TOOLCHAIN CẤU HÌNH & SINH MÃ (Vector / EB / ETAS)         │
└─────────────────────────────────────────────────────────────────────────┘
```
✅ **Best Practice**: Luôn validate file ARXML với AUTOSAR Schema (.xsd) tương ứng trước khi import vào project.

Dưới đây là một ví dụ 💡 **ARXML snippet thực tế** khai báo một **Software Component (SWC)** với một **Sender/Receiver Port (S/R Port)**:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<AUTOSAR xmlns="http://autosar.org/schema/r4.0" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:schemaLocation="http://autosar.org/schema/r4.0 AUTOSAR_4-2-2.xsd">
  <AR-PACKAGES>
    <AR-PACKAGE>
      <SHORT-NAME>MyApplication</SHORT-NAME>
      <ELEMENTS>
        <APPLICATION-SW-COMPONENT-TYPE>
          <SHORT-NAME>EngineController_SWC</SHORT-NAME> <!-- Tên của SWC -->
          <PORTS>
            <R-PORT-PROTOTYPE>
              <SHORT-NAME>RP_EngineSpeed</SHORT-NAME> <!-- Tên Port Nhận (Receiver Port) -->
              <REQUIRED-INTERFACE-TREF DEST="SENDER-RECEIVER-INTERFACE">/Interfaces/SRI_EngineSpeed</REQUIRED-INTERFACE-TREF>
            </R-PORT-PROTOTYPE>
          </PORTS>
          <INTERNAL-BEHAVIORS>
            <SWC-INTERNAL-BEHAVIOR>
              <SHORT-NAME>IB_EngineController</SHORT-NAME>
              <RUNNABLES>
                <RUNNABLE-ENTITY>
                  <SHORT-NAME>RE_CalculateInjection</SHORT-NAME>
                  <MINIMUM-START-INTERVAL>0.01</MINIMUM-START-INTERVAL> <!-- Chu kỳ 10ms -->
                  <SYMBOL>EngineController_CalculateInjection</SYMBOL> <!-- Tên hàm C được sinh ra -->
                </RUNNABLE-ENTITY>
              </RUNNABLES>
            </SWC-INTERNAL-BEHAVIOR>
          </INTERNAL-BEHAVIORS>
        </APPLICATION-SW-COMPONENT-TYPE>
      </ELEMENTS>
    </AR-PACKAGE>
  </AR-PACKAGES>
</AUTOSAR>
```
🔧 **Giải thích tag XML**: 
- `<APPLICATION-SW-COMPONENT-TYPE>`: Định nghĩa một SWC ứng dụng.
- `<R-PORT-PROTOTYPE>`: Định nghĩa Receiver Port.
- `<REQUIRED-INTERFACE-TREF>`: Trỏ tới Interface mô tả kiểu dữ liệu của Port.
- `<RUNNABLE-ENTITY>`: Định nghĩa hàm xử lý logic bên trong SWC.

💀 **Critical Bug**: Thiếu hoặc sai version schema ở thẻ `<AUTOSAR>` có thể dẫn đến toàn bộ hệ thống parsing ARXML bị lỗi sập (Crash) hoặc bỏ qua các thẻ quan trọng.

> [!NOTE]
> **Đối chiếu thực tế với codebase `as`:** Thay vì dùng thẻ chuẩn AUTOSAR R4.x `<APPLICATION-SW-COMPONENT-TYPE>` / `<R-PORT-PROTOTYPE>` như ví dụ trên, dự án `as` khai báo rút gọn SWC/RTE trong [`common/autosar.arxml#L739-L749`](../../as/com/as.application/common/autosar.arxml#L739-L749) (bản sạch sau tiền xử lý tại [`lm3s6965evb/.../config/autosar.arxml#L464-L473`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L464-L473)) để sinh ra [`Rte_Telltale.h`](../../as/build/nt/lm3s6965evb/ascore/config/Telltale/Rte_Telltale.h) và [`Rte_Type.h`](../../as/build/nt/lm3s6965evb/ascore/config/Telltale/Rte_Type.h), kết hợp [`rte_runnable.xml`](../../as/com/as.application/common/rte/rte_runnable.xml#L1-L24) và [`rte_basic.c#L40-L55`](../../as/com/as.application/common/rte/rte_basic.c#L40-L55).

---

## 2. Phân Loại 4 Tệp ARXML Cốt Lõi Trong Dự Án Ô Tô


Trong một dự án phát triển ECU thực tế, có 4 loại tệp ARXML chính được luân chuyển:
```text
  OEM (Hãng Xe: BMW / Toyota / VinFast)
   └─► 1. System.arxml (Mô tả toàn bộ hệ thống xe)
        │
        │ Trích xuất ECU Extract
        ▼
  2. EcuExtract.arxml ─────────┐
     (Tín hiệu & Frame riêng)  │
                               ├──► AUTOSAR Configurator (DaVinci / Tresos)
  Tier-1 Integrator            │      │
   └─► 3. SWCD.arxml ──────────┤      │ Code Generator
       (Ports & Runnables)     │      ▼
                               │    Mã Nguồn C Sinh Tự Động (Rte.c, Can_PBcfg.c)
  Silicon / BSW Vendor         │
   └─► 4. BSWMD.arxml ─────────┘
       (Tham số cấu hình BSW)
```
🎯 **Use Case**: Sử dụng `System.arxml` để quản lý giao tiếp giữa các ECU trên mạng CAN. Trong kho mã nguồn `as`, vai trò `EcuExtract` + `BSWMD` được gộp vào [`common/autosar.arxml`](../../as/com/as.application/common/autosar.arxml) (bản sạch tại [`stm32f107vc/.../config/autosar.arxml`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml)), còn phần cấu hình theo module/ứng dụng tách ra các file [`app.xml`](../../as/release/ascore/app/app.xml), [`canif.xml`](../../as/com/as.infrastructure/communication/CanIf/canif.xml), [`config.xml`](../../as/com/as.application/common/config/config.xml), [`infrastructure.xml`](../../as/com/as.application/common/infrastructure.xml) và [`rte_runnable.xml`](../../as/com/as.application/common/rte/rte_runnable.xml).

### NÂNG CAO
Quá trình map tín hiệu từ System.arxml xuống EcuExtract đòi hỏi sự chính xác tuyệt đối ở tầng COM và PDU Router.
⚠️ **Warning / Pitfall**: ARXML version mismatch! Nếu `System.arxml` của OEM dùng ARXML 4.3 mà Toolchain chỉ hỗ trợ tối đa 4.2.2, các thẻ `<GLOBAL-TIME-DOMAIN>` có thể bị bỏ qua, gây lỗi đồng bộ thời gian.
✅ **Best Practice**: Sử dụng các công cụ Migration (như AUTOSAR XML Migration Tool) để chuẩn hóa ARXML trước khi tích hợp.

### 2.1 Bảng Đối Chiếu Thực Chiến: ARXML Chuẩn Công Nghiệp (Vector/EB Multi-ECU) vs ARXML Dự Án Này (`parai/as`)

Khi quan sát tệp cấu hình [`as/com/as.application/common/autosar.arxml`](../../as/com/as.application/common/autosar.arxml), một câu hỏi kiến trúc kinh điển thường xuất hiện:
> *"Tại sao file này lại chứa nhiều chỉ thị tiền xử lý `#ifdef USE_SMP`, `#ifdef USE_LWIP`, `#else`, `#endif` của ngôn ngữ C để dùng chung một file cho nhiều cấu hình/target khác nhau? Liệu đây có phải là cách viết đúng chuẩn công nghiệp không, hay chuẩn thực tế mỗi ECU phải có tệp ARXML riêng biệt?"*

#### 1. Bản Chất Kỹ Nghệ: Phản Biện Dứt Khoát
- **Cú pháp phi chuẩn (Malformed XML):** Theo tiêu chuẩn quốc tế AUTOSAR (Release 4.x), tệp ARXML bắt buộc phải là XML thuần túy tuân thủ nghiêm ngặt lược đồ XML Schema (`AUTOSAR_4-x-x.xsd`). Việc chèn `#ifdef` khiến cú pháp XML bị phá vỡ. Mọi bộ công cụ chính quy như **Vector DaVinci Configurator Pro**, **Elektrobit tresos Studio** hay **ETAS ISOLAR** sẽ quăng ngoại lệ cú pháp (*Fatal XML Parsing Error*) ngay tại dòng `#ifdef` đầu tiên và từ chối xử lý.
- **Nguyên tắc phân định Multi-ECU độc lập:** Trên một phương tiện giao thông hiện đại (Passenger Car/Commercial Vehicle) có từ 50 đến hơn 100 hộp ECU (Engine ECM, Body Control BCM, ADAS Domain Controller, Radar, BMS,...). Mỗi ECU sở hữu vi điều khiển khác nhau, sơ đồ chân I/O khác nhau và ma trận truyền thông CAN khác nhau. **Không bao giờ có chuyện gộp chung nhiều ECU vào 1 tệp ARXML duy nhất rồi dùng `#ifdef` để bật tắt!**
- **Cơ chế quản lý biến thể chính quy (AUTOSAR Variation Points):** Chuẩn AUTOSAR hỗ trợ quản lý biến thể (ví dụ: dòng xe Sedan dùng 1 Radar vs SUV dùng 2 Radar) thông qua các thẻ XML hợp lệ như `<VARIATION-POINT>`, `<POST-BUILD-VARIANT-CONDITION>` và `<PREDEFINED-VARIANT>`. Kỹ sư tích chọn Variant trên giao diện đồ họa (GUI) của DaVinci/Tresos, bảo toàn tính toàn vẹn 100% của tệp XML.

#### 2. Giải Mã "Hack Kỹ Thuật" Của Dự Án Mã Nguồn Mở (`parai/as`)
Tác giả dự án `parai/as` đã sử dụng một lối tắt kỹ thuật (Pragmatic Engineering Shortcut) nhằm phục vụ mục đích nghiên cứu, học tập:
- Dự án hỗ trợ cùng lúc hơn 10 loại bo mạch vi điều khiển khác nhau. Nếu làm đúng chuẩn OEM, tác giả sẽ phải duy trì 10 thư mục riêng với hàng trăm tệp XML bị lặp lại 90% nội dung (Boilerplate code).
- **Giải pháp:** Coi file `autosar.arxml` như một **C-Header Template**. Trong quy trình build SCons ([`building.py`](../../as/com/as.tool/config.infrastructure.system/building.py#L1239-L1265)), hàm `PreProcess()` gọi trình tiền xử lý GNU C (bắt stdout rồi ghi ra file bằng `MKFile`):
  ```python
  cmd = '%s -E --include %s/asmconfig.h %s'%(cc, cfgdir, filC)
  ```
  Trình tiền xử lý `gcc -E` sẽ bóc sạch toàn bộ `#ifdef` và xuất ra tệp XML chuẩn hợp lệ tại [`as/build/nt/lm3s6965evb/ascore/config/autosar.arxml`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml). Sau đó, generator Python [`GenOS.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py) mới phân tích tệp sạch này để sinh code C.

#### 3. Bảng So Sánh Đối Chiếu Toàn Diện: Chuẩn Công Nghiệp vs Dự Án Nghiên Cứu

| Tiêu Chí So Sánh | Dự Án AUTOSAR Chuẩn Công Nghiệp (OEM / Tier-1) | Dự Án Mã Nguồn Mở `Study_AUTOSAR` (`parai/as`) |
| :--- | :--- | :--- |
| **Cú Pháp Tệp Nguồn** | **100% Well-formed XML**, tuân thủ nghiêm ngặt Schema W3C (`AUTOSAR_4-x-x.xsd`). | **Hybrid XML + C Preprocessor** (chứa `#ifdef`, `#else`, `#endif`). |
| **Cấu Trúc Tệp (File Granularity)** | **Module hóa phân tán:** Chia nhỏ theo từng ECU và từng module BSW (`Os_Ecuc.arxml`, `Can_Ecuc.arxml`, `Dem_Ecuc.arxml`...). | **Tập trung hóa:** 1 tệp template chính [`autosar.arxml`](../../as/com/as.application/common/autosar.arxml) (822 dòng) gộp OS nền, CAN, Chẩn đoán, Memory... (kèm các file `.xml` bổ trợ như [`app.xml`](../../as/release/ascore/app/app.xml), [`canif.xml`](../../as/com/as.infrastructure/communication/CanIf/canif.xml)). |
| **Phân Định Multi-ECU** | **Mỗi ECU một Workspace riêng biệt:** OEM trích xuất `EcuExtract.arxml` riêng cho từng ECU (BCM, Engine, ADAS). Không bao giờ gộp chung. | **Gộp chung 1 file template:** Cấu hình cho nhiều biến thể module nằm xen kẽ nhau qua `#ifdef` trong cùng một cây thẻ XML. |
| **Quản Lý Biến Thể (Variants)** | Dùng cơ chế chính quy **`<VARIATION-POINT>`**, `<POST-BUILD-VARIANT-CONDITION>`, điều khiển qua GUI của tool. | Dùng các cờ Macro C (`USE_SMP`, `USE_LWIP`, `USE_DCM`, `USE_COM`) để tiền xử lý biên dịch có điều kiện. |
| **Giai Đoạn Tiền Xử Lý (Pre-processing)** | Không có. Các công cụ DaVinci/Tresos đọc trực tiếp XML Schema bằng Java/C++ engine chuyên dụng. | Có. Sử dụng `arm-none-eabi-gcc -E` để strip sạch `#ifdef` trước khi đưa vào bộ parser Python. |
| **Toolchain Cấu Hình & Sinh Mã** | **Bộ công cụ thương mại bản quyền triệu đô:** Vector DaVinci Configurator Pro, EB tresos Studio, ETAS ISOLAR. | **Bộ công cụ Python tự xây dựng (In-house scripts):** SCons + [`GenOS.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py), [`GenCan.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenCan.py), [`GenCom.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenCom.py), [`GenDcm.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenDcm.py)... |
| **Ưu Điểm Cốt Lõi** | Chuẩn hóa toàn cầu, hỗ trợ an toàn chức năng ISO 26262, ASPICE, quản lý dự án hàng trăm kỹ sư đa quốc gia. | Cực kỳ tinh gọn, trực quan, chi phí 0 đồng, rất phù hợp cho kỹ sư nghiên cứu bản chất sâu bên dưới RTOS/MCAL. |
| **Nhược Điểm / Rào Cản** | Cấu hình cực kỳ đồ sộ, phức tạp, cồng kềnh, bản quyền đắt đỏ, đòi hỏi chứng chỉ và đào tạo bài bản. | Phi chuẩn so với công nghiệp, không thể import trực tiếp vào các phần mềm của hãng (Vector/Elektrobit). |

---

## 3. Quy Trình Công Cụ Kỹ Nghệ Ô Tô (Industry Toolchain Workflow)


**Quy Trình Công Cụ Vector DaVinci (Developer & Configurator Pro)**:

```text
[QUY TRÌNH PHÁT TRIỂN VECTOR DAVINCI]

  1. DaVinci Developer (Tạo SWCD.arxml)
            │
            ▼
  2. DaVinci Configurator Pro (Tích hợp EcuExtract + BSWMD + SWCD)
            │
            ▼
  3. DaVinci Code Generators (Sinh Rte.c, <Module>_PBcfg.c)
            │
            ▼
  4. Trình Biên Dịch C (Compiler & Linker) -> ECU_Firmware.hex
```
**Knowledge Mapping**: Linux module development → AUTOSAR ECU Integration workflow
- Linux Kernel Config (Kconfig, menuconfig) ⇔ DaVinci Configurator (Cấu hình BSW).
- Linux Device Tree (dts) ⇔ EcuExtract.arxml (Mô tả Hardware/Network cho 1 ECU).
- Linux Kernel Build (make bzImage) ⇔ Toolchain Build (Compiler + Linker sinh ra file hex).

### NÂNG CAO
**Step-by-step hướng dẫn config DaVinci**:
1. **Khởi tạo Project**: Tạo SIP (Software Integration Package). Import thư mục BSW và Base.
2. **Import EcuExtract**: Kéo thả `EcuExtract.arxml` vào Configurator:
   ```text
   [ EcuExtract.arxml ] ──► (DaVinci Configurator Input) ──► [ Phân giải BSW Modules: Can, CanIf, Com, Os, EcuM ]
   ```
3. **Task Mapping**: Map các Runnable Entities từ SWC vào các OS Tasks (ví dụ: `RE_Calculate` map vào `Task_10ms`).
4. **Validation**: Chạy Validation Engine. Sửa các lỗi màu đỏ ❌.
5. **Code Generation**: Nhấn nút Generate. Sinh ra thư mục `Appl/GenData`.

⚠️ **5 Common Pitfalls khi làm việc với toolchain**:
1. **ARXML version mismatch**: Lỗi không tương thích version (ví dụ 4.2.2 vs 4.3.0).
2. **Circular dependency**: Module A phụ thuộc module B, B phụ thuộc A trong file header sinh ra gây lỗi biên dịch.
3. **Unconnected port**: Cấu hình SWC có Port nhưng quên nối (Connect) trong Composition, dẫn tới RTE sinh lỗi `Unconnected_Port`.
4. **Wrong task mapping**: Map Runnable chạy 10ms vào OS Task chu kỳ 100ms gây sai lệch logic.
5. **Missing BSW Default Config**: Quên import file BSWMD.arxml của một module dẫn đến thiếu param mặc định.

🛠️ **Hands-On Exercise**: Khảo sát pipeline sinh mã trong `parai/as` project:
- Mở thư mục [`as/com/as.tool/config.infrastructure.system/`](../../as/com/as.tool/config.infrastructure.system).
- Xem [`argen/ArGen.py`](../../as/com/as.tool/config.infrastructure.system/argen/ArGen.py#L45-L71) và [`xcc.py`](../../as/com/as.tool/config.infrastructure.system/xcc.py#L26-L68) để thấy cơ chế điều phối các module generator (`GenOS`, `GenCan`, `GenCanIf`, `GenCom`, `GenDcm`, `GenNvM`...).
- Thực thi `scons -h` với `BOARD=stm32f107vc` hoặc `BOARD=lm3s6965evb`, `RELEASE=ascore` để sinh toàn bộ tệp cấu hình C vào `as/build/nt/<BOARD>/ascore/config/`.

---



---

### 3.1 🧩 Bản Chất Kỹ Nghệ: File ARXML Sinh Ra Những Gì? (BSW Static Core vs. Generated Code)

> ❓ **Câu hỏi kinh điển:** *File ARXML chỉ sinh ra RTE hay sinh ra cả BSW? BSW có dùng chung cho mọi ECU không?*

#### 1. Công Thức Lắp Ráp Phần Mềm 1 ECU Trong Thực Tế:
Để tạo ra file nhị phân (`.hex` / `.bin`) nạp vào bất kỳ ECU nào (BMS, VCU, BCM), hệ thống lắp ráp **4 khối mô-đun**:

$$\mathbf{ECU\_Binary} = \underbrace{\mathbf{BSW\_Static\_Core}}_{\text{Mã BSW dùng chung 100\%}} + \underbrace{\mathbf{MCAL\_Drivers}}_{\text{Trình điều khiển theo Chip}} + \underbrace{\mathbf{Generated\_Code}}_{\text{Sinh tự động từ ARXML (RTE + BSW Cfg)}} + \underbrace{\mathbf{SWC\_Runnables}}_{\text{Thuật toán ứng dụng riêng}}$$

```text
                              FILE CẤU HÌNH ECU (autosar.arxml)
                                              │
                                              ▼ (Toolchain Generator)
                      ┌───────────────────────┴───────────────────────┐
                      │                                               │
                      ▼                                               ▼
         1. SINH RA TẦNG RTE                            2. SINH RA CẤU HÌNH BSW
      (Glue Code giữa SWC & BSW)                       (Mã cấu hình riêng của ECU)
   ─────────────────────────────────              ───────────────────────────────────
   • Rte.c, Rte.h, Rte_Type.h                     • Com_PbCfg.c, Com_PbCfg.h (Bảng Signal/PDU)
   • Rte_Telltale.h, Rte_Bms.h                    • CanIf_Cfg.c, CanIf_Cfg.h (Bảng Filter CAN)
   • Nối Rte_Write ──► Com_SendSignal             • Os_Cfg.c, Os_Cfg.h       (Bảng Task/Alarm)
                                                  • Dcm_LCfg.c, Dem_Cfg.c    (Bảng UDS/DTC)
                                                  *(Lưu ý: EcuM_PBcfg.c trong `as` viết tay tĩnh)*
```

#### 2. Phân Định Rạch Ròi 2 Nửa Của Module BSW (Liên Kết Thực Tế Trong `as`):
Một module BSW (như COM hay CANIF) luôn bao gồm **2 nửa tách biệt**:
* **Nửa thứ nhất — Mã Logic Tĩnh ([`Com.c`](../../as/com/as.infrastructure/communication/Com/Com.c#L226), [`CanIf.c`](../../as/com/as.infrastructure/communication/CanIf/CanIf.c), [`PduR.c`](../../as/com/as.infrastructure/communication/PduR/PduR.c), [`EcuM.c`](../../as/com/as.infrastructure/system/EcuM/EcuM.c)) & MCAL Driver ([`stm32f1/mcal/Can.c`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L403) vs [`common/mcal/SCan.c`](../../as/com/as.infrastructure/arch/common/mcal/SCan.c#L50)):**  
  Chứa toàn bộ thuật toán máy trạng thái, xử lý bit, bộ định tuyến. **DÙNG CHUNG 100% cho mọi ECU**, không bao giờ sửa tay theo từng cấu hình gói tin.
* **Nửa thứ hai — Bảng Cấu Hình Tham Số ([`stm32f107vc/ascore/config/`](../../as/build/nt/stm32f107vc/ascore/config): [`Com_PbCfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Com_PbCfg.c), [`CanIf_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/CanIf_Cfg.c), [`Os_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Os_Cfg.c), [`Dcm_LCfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_LCfg.c), [`Dem_Cfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dem_Cfg.c)):**  
  Chứa các mảng hằng số cấu hình riêng của ECU đó (danh sách CAN ID, chu kỳ gửi ms, danh sách Task), **được sinh tự động từ ARXML** (riêng [`EcuM_PBcfg.c`](../../as/com/as.application/common/config/EcuM_PBcfg.c#L71-L156) trong `as` là file viết tay tĩnh).

#### 3. ⚠️ "Nguyên Tắc Vàng": CẤM SỬA TAY VÀO GENERATED CODE (Do Not Edit Generated Code)
* Tất cả các file sinh ra (`Rte.c`, `*_Cfg.c`) đều có comment cảnh báo:  
  `/* WARNING: THIS FILE IS AUTO-GENERATED. DO NOT EDIT MANUALLY! */`
* **Hậu quả:** Nếu sửa tay vào các file này, mỗi khi chạy lại Tool Generate hoặc chạy CI/CD pipeline, **toàn bộ mã sửa tay sẽ bị xóa sạch và ghi đè 100%!**

#### 4. 🛠️ 3 Vùng Kỹ Sư Được Phép Viết Code Trong Dự Án:
1. **Sửa cấu hình hệ thống:** Sửa trên file ARXML / Tool GUI (DaVinci/Tresos) $\rightarrow$ Bấm Generate Code.
2. **Viết thuật toán ứng dụng:** Viết trong thân hàm Runnable của SWC ([`app.c`](../../as/release/ascore/app/app.c), [`rte_basic.c#L40-L55`](../../as/com/as.application/common/rte/rte_basic.c#L40-L55)), đọc ghi qua cổng RTE (`Rte_Read`, `Rte_Write`).
3. **Viết mã điều khiển phần cứng đặc thù:** Viết trong các hàm BSW Callouts ([`EcuM_AL_DriverInitOne`](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L220-L302)) và OS Hooks (`StartupHook()`, `ErrorHook()`).

---

### 3.2 ⚡ Nghịch Lý Linker Script Trong Toolchain & ECU Integration: So Sánh Toàn Diện AUTOSAR Linker vs Bare-Metal vs Linux/Zephyr

> 🎯 **Trọng tâm ECU Integration:**  
> Trong quy trình tích hợp phần mềm ô tô (ECU Integration), **Linker Script (`.ld`, `.lds`, `.lsl`)** chính là bản thiết kế quy hoạch bộ nhớ vật lý tối thượng. Nó là điểm hội tụ cuối cùng của chuỗi Toolchain — nơi kết hợp mã BSW tĩnh, MCAL driver, mã cấu hình sinh tự động từ ARXML (`Rte.c`, `<Mod>_PBcfg.c`) và thuật toán ứng dụng SWC thành một file nhị phân hoàn chỉnh (`.hex` / `.elf` / `.s19`).

Một hiểu lầm rất phổ biến của nhiều kỹ sư nhúng khi mới bước vào ngành Automotive là:  
*"Vì AUTOSAR MCAL và BSW không dùng macro gom hàm đăng ký driver tự động vào linker section (như `.initcall` trong Linux hay Zephyr), nên nhiệm vụ của Linker Script trong AUTOSAR đơn giản và nhàn hơn rất nhiều."*

Thực tế hoàn toàn ngược lại 180 độ: **Đây là một "Nghịch lý Kỹ nghệ" (Engineering Paradox)!**  
Dù không dùng kỹ thuật gom hàm đăng ký động, nhưng **Linker Script trong AUTOSAR Classic lại là một trong những Linker Script phức tạp, đồ sộ và khắt khe bậc nhất thế giới hệ thống nhúng** (trong các dự án ECU thương mại của Bosch, Continental, Denso, một file linker script thường dài từ **2.000 đến hơn 10.000 dòng**).

---

#### 1. Vì Sao Kỹ Thuật Linker Section Trong Linux/Zephyr Trông "Nguy Hiểm" Nhưng Lại Rất "Nhàn"?

Trong Linux Kernel hay Zephyr RTOS, cơ chế driver self-registration hoạt động theo nguyên lý đặt biến con trỏ hàm vào một section chung:
```c
// Ví dụ trong Linux:
#define module_init(initfn)     static initcall_t __initcall_##initfn __attribute__((__section__(".initcall6.init"))) = initfn;
```
Đối với Linker của Linux hay Zephyr, nhiệm vụ này **vô cùng đơn giản**:  
Linker chỉ cần một khối lệnh gom tất cả các con trỏ hàm nằm rải rác trong các file object vào giữa 2 nhãn địa chỉ:
```lds
/* Linker script của Linux/Zephyr - Cực kỳ tinh gọn */
__initcall_start = .;
KEEP(*(.initcall*))
__initcall_end = .;
```
Linker **hoàn toàn không cần quan tâm** hàm đó thuộc về driver nào, kích thước bao nhiêu bytes, nằm ở lõi CPU số mấy, hay có vi phạm phân vùng an toàn MPU hay không. Khi khởi động, Kernel chỉ việc chạy một vòng lặp `for` duyệt từ `__initcall_start` đến `__initcall_end` và gọi từng con trỏ hàm theo thứ tự level.

---

#### 2. 4 Bài Toán Phần Cứng Bắt Buộc Của Kỹ Sư ECU Integration Với Linker Script Trong AUTOSAR

Trong hệ thống ô tô (Automotive ASIL-D), cơ chế gộp tất cả vào một vùng chung của Linux/Zephyr không đáp ứng được yêu cầu an toàn. Thay vào đó, kỹ sư ECU Integration phải cấu hình trực tiếp Linker Script để giải quyết 4 yêu cầu phần cứng:

```text
┌────────────────────────────────────────────────────────────────────────────────────────┐
│                   4 TRỌNG TRÁCH KỸ NGHỆ CỦA LINKER SCRIPT TRONG AUTOSAR                 │
├────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                        │
│ 1. ĐẶC TẢ ÁNH XẠ BỘ NHỚ AUTOSAR MemMap (Hàng trăm Sections riêng biệt)                │
│    • Mỗi hàm, mỗi biến đều bị bọc bởi cặp macro: CAN_START_SEC_CODE / STOP_SEC_CODE   │
│    • Phân lập rạch ròi: Code chạy Flash vs Code chạy RAM (.ramcode cho Fls Driver)    │
│    • Tách biến khởi tạo khi bật nguồn vs biến lưu vết tai nạn không bị xóa (.noinit)  │
│                                                                                        │
│ 2. PHÂN VÙNG BẢO VỆ BỘ NHỚ MPU & AN TOÀN ASIL (ISO 26262 Partitioning)                 │
│    • Cô lập ứng dụng ASIL-D (Phanh, Túi khí) khỏi ứng dụng QM (Điều hòa, Báo xăng)    │
│    • Mạch phần cứng MPU đòi hỏi địa chỉ và kích thước PHẢI LÀ LŨY THỪA CỦA 2         │
│      (Power of 2 Alignment: 32B, 64B, 128B, 1KB, 4KB, 16KB...). Lệch 1 byte -> Crash! │
│                                                                                        │
│ 3. PHÂN BỔ BỘ NHỚ ĐA LÕI PHẦN CỨNG (Multi-Core Silicon Allocation)                    │
│    • Chip ô tô hiện đại có 3-6 lõi (Infineon AURIX TC397, NXP S32G, Renesas RH850)    │
│    • Định tuyến code/data vào đúng bộ nhớ cục bộ siêu tốc của từng lõi (DSPR0, DSPR1)  │
│    • Bộ nhớ chia sẻ đa lõi (Inter-Core Shared Memory) phải cấu hình Non-cacheable     │
│                                                                                        │
│ 4. PHÂN ĐOẠN NẠP FIRMWARE: BOOTLOADER, CALIBRATION DATA & OTA A/B SWAP                 │
│    • Vùng Calibration Data (.calib): Ghim cố định địa chỉ tuyệt đối cho tool INCA     │
│    • Vùng Flash Driver nạp động (.flsdrv): Nạp tạm vào RAM để nạp UDS Bootloader      │
│                                                                                        │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

##### Trọng trách 1: Đặc tả Memory Mapping (`MemMap.h`)
Trong một dự án AUTOSAR thương mại (Vector DaVinci, EB Tresos), toàn bộ mã nguồn của hàng chục module BSW và hàng trăm SWC đều bị bọc kín bởi các macro MemMap:
```c
#define CAN_START_SEC_CODE
#include "Can_MemMap.h"
void Can_Init(const Can_ConfigType *Config) { ... }
#define CAN_STOP_SEC_CODE
#include "Can_MemMap.h"

#define CAN_START_SEC_VAR_NOINIT_8BIT
#include "Can_MemMap.h"
static uint8 _can_filter_index;
#define CAN_STOP_SEC_VAR_NOINIT_8BIT
#include "Can_MemMap.h"
```
Linker Script phải có các chỉ thị riêng cho từng phân vùng đó. File linker script của một ECU thực tế trên xe có thể **dài từ 2.000 đến hơn 10.000 dòng**, chi tiết đến từng biến 8-bit, 16-bit, 32-bit nhằm tối ưu hóa bộ nhớ đệm cache và bus alignment.

##### Trọng trách 2: Hiện tượng Read-While-Write (RWW) và Vùng Nhớ `.ramcode`
Khi Fls Driver thực hiện xóa hoặc ghi một Sector Flash, cấu trúc bán dẫn của Flash Bank đó bị khóa hoàn toàn. Nếu CPU cố tình đọc lệnh tiếp theo từ Flash, chip sẽ văng lỗi **Bus Fault / Data Abort**.  
👉 **Lưu ý phân biệt với Linux (tránh hiểu nhầm copy toàn bộ code ra RAM):** Trên AUTOSAR Classic, **~99% mã lệnh chương trình (`.text`) vẫn chạy trực tiếp trên Flash (XIP — Execute-In-Place)** vì RAM của MCU rất nhỏ. Kỹ sư ECU Integration chỉ cấu hình Linker Script (`AT>FLASH >RAM`) cho **duy nhất một nhúm hàm cực nhỏ trực tiếp xóa/ghi thanh ghi Flash** (ví dụ section `.ramtext` trong `as` chỉ chiếm `0x98` = 152 bytes tại [`stm32f107vc.map#L4725-L4726`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map#L4725-L4726)) được copy lên RAM khi khởi động, còn toàn bộ hệ thống vẫn chạy trên Flash (khác hoàn toàn với Linux phải nạp 100% kernel và app lên DRAM).

##### Trọng trách 3: Phân vùng MPU và Quy tắc "Lũy Thừa 2" (Power-of-2 Alignment)
Để đạt chứng chỉ ASIL-D theo tiêu chuẩn ISO 26262, các OS-Application có mức an toàn khác nhau phải được cách ly hoàn toàn bằng phần cứng MPU.  
Phần cứng MPU của vi điều khiển (ARM Cortex-M/R MPU, TriCore MPU) không cho phép đặt biên giới tùy tiện. Vùng nhớ được giám sát bắt buộc phải có kích thước và địa chỉ khởi đầu căn chỉnh theo $2^N$ (32 bytes, 64 bytes, 512 bytes, 4 KB, 16 KB...).  
Nếu kỹ sư cấu hình Linker Script thiếu chỉ thị `. = ALIGN(4096);`, chỉ cần compiler dịch code lệch 1 byte là phần cứng MPU sẽ từ chối thiết lập boundary $\rightarrow$ ECU sập ngay khi vừa boot!

##### Trọng trách 4: Vùng Calibration Hiệu Chuẩn Tham Số Xe (A2L / XCP)
Trong ngành ô tô, các thông số điều khiển (Bản đồ phun xăng, góc mở bướm ga, giới hạn dòng pin BMS) không được biên dịch lẫn vào code thông thường.  
Linker Script phải ghim toàn bộ biến hiệu chuẩn này vào một phân vùng Flash cố định tuyệt đối (`.calib` section). Nhờ đó, các kỹ sư cân chỉnh xe hơi ngoài hiện trường có thể dùng phần mềm **Vector CANape** hoặc **ETAS INCA** qua giao thức XCP/UDS để ghi đè tham số mới trực tiếp vào bộ nhớ mà không cần phải compile lại toàn bộ phần mềm ECU.

---

#### 3. Bảng So Sánh Toàn Diện Linker Script Giữa 3 Thế Giới Kiến Trúc

| Tiêu Chí So Sánh | Bare-Metal Thông Thường (Keil / IAR / STM32Cube) | General OS (Linux / Zephyr / FreeRTOS) | Automotive AUTOSAR Classic (ISO 26262 ASIL-D) |
| :--- | :--- | :--- | :--- |
| **Quy mô Linker Script** | Rất ngắn (30 – 80 dòng). | Trung bình (100 – 300 dòng). | **Cực kỳ đồ sộ (1.000 – 10.000+ dòng)**. |
| **Cơ chế nạp Driver** | Gọi trực tiếp trong `main()`. | **Dùng Macro tự đăng ký qua Linker Section** (`.initcall`). | **Khởi tạo tường minh qua `EcuM`**, cấm tự đăng ký động. |
| **Phân chia Section** | Cơ bản: `.text`, `.data`, `.bss`, `.rodata`. | Cơ bản + Driver sections + Initcall levels. | **Hàng trăm Sections chi tiết** theo chuẩn `MemMap.h` (`SEC_CODE`, `SEC_VAR_FAST`, `SEC_VAR_NOINIT`). |
| **Bảo vệ Bộ nhớ (Memory Protection)** | Không có (Flat memory model). | 2 cấp (User Space vs Kernel Space) hoặc MPU cơ bản. | **Đa phân vùng MPU khắt khe (OS-Applications)**, bắt buộc Power-of-2 Alignment cho ASIL-D. |
| **Hỗ trợ MCU Đa Lõi (Multi-Core)** | Hiếm khi hỗ trợ hoặc cấu hình thô sơ. | SMP Kernel tự quản lý bộ nhớ tập trung qua MMU. | **Phân bổ tĩnh chi li từng Byte** vào Local RAM của Core (DSPR0, DSPR1, Core-Specific Stacks, Spinlock Shared RAM). |
| **Xử lý RAM Code (RWW)** | Hiếm khi cấu hình trừ khi tự làm IAP Bootloader. | Không áp dụng (Kernel chạy hoàn toàn trên RAM). | **Bắt buộc cấu hình `.ramcode`** cho Flash Driver (`Fls`) để tránh nghẽn bus CPU khi xóa ghi Flash. |
| **Vùng Dữ liệu Hiệu chuẩn (Calibration)** | Không hỗ trợ. | Không có khái niệm này. | **Ghim địa chỉ tuyệt đối cố định** (`.calib`) phục vụ cân chỉnh xe qua CANape / INCA (A2L / XCP). |

---

#### 4. Minh Chứng Pháp Y Trong Mã Nguồn Thực Tế `Study_AUTOSAR` (`parai/as`)

Ngay trong dự án `Study_AUTOSAR`, hệ thống cung cấp tới **20 file Linker Script (`.lds`)** trên toàn bộ các board và biến thể, trong đó riêng target `stm32f107vc` ([`board.stm32f107vc/script/`](../../as/com/as.application/board.stm32f107vc/script)) có 3 kịch bản phân vùng tiêu biểu:

1. **Linker Script Chạy Ứng Dụng Bình Thường** — [board.stm32f107vc/script/linker-app.lds#L8-L70](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L8-L70) (và cho QEMU: [board.lm3s6965evb/script/linker.lds#L8-L55](../../as/com/as.application/board.lm3s6965evb/script/linker.lds#L8-L55)):
   * Phân bổ Flash từ `0x00000000`, RAM từ `0x20000000` (`L8-L12`).
   * Cấu hình cơ chế nạp biến khởi tạo và hàm chạy từ RAM: `.data : AT (__etext) { ... KEEP(*(.ramtext*)) KEEP(*(.ramfunc*)) ... } > RAM` (`L45-L53`) và ngăn xếp hệ thống `knl_system_stack_top = .;` (`L65-L70`).
2. **Linker Script Nạp Bootloader Ô Tô** — [board.stm32f107vc/script/linker-boot.lds#L8-L16](../../as/com/as.application/board.stm32f107vc/script/linker-boot.lds#L8-L16):
   * Tách đôi Flash: Dành `64KB` đầu tiên cho Bootloader (`FLASH`), và cô lập `192KB` tiếp theo từ địa chỉ `0x00010000` cho `APPCODE` (`L8-L13`).
   * Ghim sẵn địa chỉ nhảy sang ứng dụng: `application_main = 0x00010401;` (`L16`).
3. **Linker Script Nạp Động Flash Driver Vào RAM** — [board.stm32f107vc/script/linker-flsdrv.lds#L8-L11](../../as/com/as.application/board.stm32f107vc/script/linker-flsdrv.lds#L8-L11):
   * Điểm kỳ lạ nhưng cực kỳ tinh tế: Vùng `FLASH (rx)` lại có địa chỉ `ORIGIN = 0x20000000` (Chính là vùng SRAM)!
   * Đây là driver ghi xóa flash được công cụ UDS Bootloader nạp tạm thời vào RAM để thực thi, giải quyết triệt để vấn đề Read-While-Write restriction.

> [!NOTE]
> **Vì sao không thấy file `.lds` sau tiền xử lý `#ifdef` trong `as/build/nt/<BOARD>/`?**  
> Khác với `autosar.arxml` (chứa `#ifdef` nên phải chạy qua `gcc -E` thành `config/autosar.arxml`), các tệp `.lds` của `as` **không dùng `#ifdef` của C preprocessor** và được truyền trực tiếp vào linker qua cờ `-T` ([`board.stm32f107vc/SConscript#L62-L67`](../../as/com/as.application/board.stm32f107vc/SConscript#L62-L67), [`board.lm3s6965evb/SConscript#L13-L15`](../../as/com/as.application/board.lm3s6965evb/SConscript#L13-L15)).  
> - File `.lds` duy nhất được sinh thêm trong thư mục build nằm ở target `asboot` (để `INCLUDE` vào `linker-boot.lds` tại `L77`): [`stm32f107vc/asboot/.app_s19.c.lds`](../../as/build/nt/stm32f107vc/asboot/.app_s19.c.lds) và [`lm3s6965evb/asboot/.app_s19.c.lds`](../../as/build/nt/lm3s6965evb/asboot/.app_s19.c.lds).  
> - Để xem **bố cục bộ nhớ cuối cùng sau khi Linker giải xong toàn bộ section & địa chỉ thật**, hãy mở các file `.map` sinh ra trong build: [`stm32f107vc.map` (`ascore`)](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map), [`stm32f107vc.map` (`asboot`)](../../as/build/nt/stm32f107vc/asboot/stm32f107vc.map), [`stm32f107vc-flsdrv.map`](../../as/build/nt/stm32f107vc/asboot/stm32f107vc-flsdrv.map), và [`lm3s6965evb.map` (`ascore`)](../../as/build/nt/lm3s6965evb/ascore/lm3s6965evb.map).

---

#### 3.2.5 Thực Tế Nghề Nghiệp: Kỹ Sư BSW Có Cần Đụng Vào Linker Script Không? Tôi Có Cần Học Không?

Rất nhiều kỹ sư nhúng và sinh viên khi định hướng làm việc trong ngành phần mềm ô tô (Automotive Embedded) đều băn khoăn:  
> *"Linker Script trong AUTOSAR phức tạp và dài hàng nghìn dòng như vậy, liệu trong công việc thực tế (các job BSW, MCAL, Integration) kỹ sư có phải đụng vào không? Và một kỹ sư BSW có bắt buộc phải học Linker Script không?"*

Dưới đây là câu trả lời toàn diện, chân thực và bóc tách theo đúng các vị trí công việc thực tế tại các công ty ô tô (OEM như VinFast, Ford, BMW; Tier-1 như Bosch, Denso, Continental, LG Electronics, Hyundai Mobis; và Software Houses như Vector, Elektrobit, ETAS, FPT Automotive):

---

##### 1️⃣ Phân Định Theo Vị Trí Công Việc (Job Roles & Linker Script Involvement)

Trong một dự án AUTOSAR, mức độ làm việc với Linker Script được phân hóa rất rõ rệt theo 4 vai trò chính:

| Vị Trí Công Việc (Job Role) | Mô Tả Trách Nhiệm Chính | Mức Độ Đụng Vào Linker Script | Tình Huống Thực Tế Cần Can Thiệp |
| :--- | :--- | :---: | :--- |
| **1. BSW Integration Engineer / ECU Integrator / Platform Engineer** | Tích hợp toàn bộ MCAL + BSW + OS + RTE + Code SWC ứng dụng thành một file binary hoàn chỉnh (`.hex` / `.elf` / `.s19`). Thiết lập Toolchain, compiler flags và hệ thống build. | **BẮT BUỘC & LIÊN TỤC (100%)** *(Chủ sở hữu chính của Linker Script)* | • Quy hoạch Memory Map cho toàn ECU.<br>• Phân bổ RAM/Flash cho Multi-core (Core0, Core1, Core2).<br>• Cấu hình phân vùng MPU đạt chuẩn ISO 26262 ASIL-D (Power-of-2 Alignment).<br>• Phân vùng OTA Flash A/B Swap, Dual-Bank Bootloader.<br>• Ghim địa chỉ cố định `.calib` cho các kỹ sư chạy CANape/INCA.<br>• **Xử lý các sự cố tràn bộ nhớ (Flash/RAM Overflow)** khi thêm tính năng mới. |
| **2. BSW Developer (MCAL & BSW Module Dev)** | Phát triển, cấu hình và bảo trì các driver tầng thấp MCAL (Can, Spi, Adc, Fls) hoặc các stack BSW (ComStack, DiagStack, MemoryStack). | **THỈNH THOẢNG (20% – 30%)** *(Tùy module phụ trách)* | • **Nếu làm Flash Driver (`Fls` / FLS Loader):** Bắt buộc phải hiểu và cấu hình `.ramcode` để giải quyết hiện tượng Read-While-Write.<br>• **Nếu làm Driver Ethernet / CAN-FD DMA:** Phải cấu hình vùng nhớ Non-cacheable Buffer trong Linker Script để tránh DMA Cache Incoherency.<br>• **Nếu làm Bootloader (FBL):** Bắt buộc phải viết và chỉnh sửa Linker Script riêng cho Bootloader (`linker-boot.lds`).<br>• Còn nếu chỉ làm các stack thuần logic như `Com`, `PduR`, `Dcm` thì chỉ cần tuân thủ khai báo qua `MemMap.h`, hiếm khi phải sửa trực tiếp file `.lds`. |
| **3. Software / System Architect** | Thiết kế kiến trúc phần mềm, hoạch định tài nguyên phần cứng (Memory Budgeting, ASIL safety concept). | **GIÁN TIẾP (Review & Quy hoạch)** | Thiết kế tài liệu Memory Layout Spec (quy định Core nào được dùng bao nhiêu KB RAM, dải địa chỉ từ đâu đến đâu) để chuyển giao cho Integration Engineer cấu hình vào Linker Script. |
| **4. Application / SWC Developer** | Phát triển thuật toán điều khiển xe (Matlab Simulink hoặc C), kết nối cổng qua RTE. | **GẦN NHƯ KHÔNG (0% – 5%)** | Tầng RTE và BSW đã trừu tượng hóa 100% bộ nhớ. Kỹ sư Application chỉ cần code logic nghiệp vụ mà không cần quan tâm biến của mình nằm ở địa chỉ vật lý nào trong RAM. |

---

##### 2️⃣ Bạn Có Cần Học Linker Script Không? Và Cần Học Đến Mức Nào?

👉 **CÂU TRẢ LỜI:** **BẮT BUỘC PHẢI HỌC, NHƯNG HỌC ĐÚNG TRỌNG TÂM, ĐÚNG CẤP ĐỘ — KHÔNG CẦN PHẢI TỰ TAY VIẾT TỪ ĐẦU (FROM SCRATCH) 5.000 DÒNG!**

###### ❌ Những điều bạn KHÔNG CẦN phải lo lắng:
- Bạn **không bao giờ phải ngồi gõ trắng một file Linker Script 10.000 dòng từ con số 0**.
- Trong mọi dự án ô tô thương mại, nhà cung cấp vi điều khiển (NXP, Infineon, Renesas, ST) hoặc hãng làm Compiler (Tasking, Green Hills Multi, Wind River Diab, HighTec GCC) luôn bàn giao kèm một **File Linker Script Mẫu (BSP Template Linker Script)** đã định nghĩa sẵn toàn bộ thanh ghi phần cứng và các dải địa chỉ Flash/RAM vật lý của chip.

###### ✅ 3 Năng Lực Cốt Lõi Bạn BẮT BUỘC Phải Thành Thạo:

1. **Năng Lực 1: Đọc, Hiểu & Chỉnh Sửa (Read, Understand & Customize):**  
   Bạn phải đọc hiểu được cú pháp Linker Script để khi dự án yêu cầu:
   - *"Hãy tạo thêm một section mới để đưa mảng dữ liệu 4KB của driver Ethernet vào vùng SRAM không qua cache (Non-cacheable RAM)!"*
   - *"Hãy tăng kích thước System Stack của OS từ 2KB lên 4KB!"*
   - *"Hãy chuyển hàm xóa/ghi Flash (như [`Fls_LL_ProgramHalfWord_RAM`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L178) hoặc `Fls_Write`) từ Flash vào RAM để chạy!"* ([`.ramtext` trong `stm32f107vc.map#L4725-L4726`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map#L4725-L4726))  
   $\rightarrow$ Bạn phải biết mở file `.lds` ra và thêm đúng cú pháp `AT>FLASH >RAM` hoặc `ALIGN(4)`.

2. **Năng Lực 2: Kỹ Năng Debug "Cứu Hộ" Khi Build Thất Bại Hoặc Chip Sập (Crash Debugging):**  
   Đây là sự khác biệt giữa một kỹ sư tay mơ và một kỹ sư chuyên nghiệp:
   - **Khi Build báo lỗi tràn bộ nhớ:** `region 'RAM' overflowed by 2048 bytes`. Nếu không hiểu Linker Script và không biết cách đọc file ánh xạ bộ nhớ [`.map`](../../as/build/nt/lm3s6965evb/ascore/lm3s6965evb.map), bạn sẽ không thể biết được module nào, file C nào hay biến nào đang ngốn dung lượng RAM bất thường để tối ưu.
   - **Khi nạp chip bị lỗi phần cứng:** Chip vừa boot lên đã văng ngay vào **HardFault**, **BusFault** hoặc **MemManage Fault** (do MPU chặn). 90% trường hợp lỗi này xuất phát từ việc căn chỉnh địa chỉ sai (Alignment mismatch) hoặc con trỏ nhảy vào vùng nhớ chưa được Linker Script cấp quyền thực thi (`NOEXEC`).

3. **Năng Lực 3: Vượt Qua Vòng Phỏng Vấn Kỹ Thuật (Senior BSW / Automotive Interview):**  
   Tại các công ty ô tô hàng đầu (Bosch, VinFast, LG, Aptiv...), các Senior Technical Interviewer luôn dùng các câu hỏi về Linker Script để **phân loại ứng viên**:
   - Ứng viên bậc thấp (Junior) thường chỉ biết dùng giao diện đồ họa GUI của Vector DaVinci để gen code và không hiểu bên dưới file `.hex` được tạo ra thế nào.
   - Ứng viên xuất sắc (Solid Mid/Senior) sẽ giải thích vanh vách: VMA (*Virtual Memory Address*) vs LMA (*Load Memory Address*), cơ chế copy `.data` từ Flash sang RAM trong file Startup, và cách Linker Script phối hợp với `MemMap.h`.

---

##### 3️⃣ Cẩm Nang Trọng Tâm: Kỹ Sư BSW Cần Nắm Vững Những Khái Niệm Nào?

Để tự tin làm chủ Linker Script trong các dự án AUTOSAR, bạn chỉ cần nắm vững **6 khái niệm nền tảng** sau:

1. **Khai báo vùng nhớ vật lý (`MEMORY` command):**  
   Hiểu lệnh khai báo `ORIGIN` (địa chỉ bắt đầu) và `LENGTH` (dung lượng tối đa) của từng bank Flash, SRAM, Data Flash.
2. **4 Phân đoạn cơ bản của ngôn ngữ C trong nhúng:**  
   - `.text`: Mã máy thực thi (Flash).
   - `.rodata`: Hằng số tĩnh `const`, chuỗi ký tự (Flash).
   - `.data`: Biến toàn cục có giá trị khởi tạo khác 0 (LMA ở Flash, VMA ở RAM).
   - `.bss`: Biến toàn cục không khởi tạo hoặc khởi tạo bằng 0 (chỉ chiếm RAM, được Startup xóa về 0).
3. **Phân đoạn đặc thù trong AUTOSAR:**  
   - `.noinit`: Vùng RAM lưu cờ chẩn đoán xe, vết tai nạn hoặc lý do reset mà mã Startup **tuyệt đối không được xóa về 0**.
   - `.ramcode`: Mã máy được lưu ở Flash nhưng khi chạy được copy sang RAM để CPU thực thi (cho Flash Driver / Bootloader).
4. **Cơ chế nạp địa chỉ VMA vs LMA (`> REGION AT > REGION`):**  
   Hiểu rõ sự khác nhau giữa địa chỉ lưu trữ lúc nạp ROM (LMA - Load Memory Address) và địa chỉ CPU nhảy đến lúc chạy (VMA - Virtual/Run Memory Address).
5. **Căn chỉnh địa chỉ (`ALIGN(n)`) & Giữ Section (`KEEP(*(...))`):**  
   - `ALIGN(n)` để đảm bảo địa chỉ chia hết cho $n$ (đặc biệt là lũy thừa của 2 cho MPU).
   - `KEEP()` để ngăn Linker cờ trảm (`--gc-sections`) vô tình xóa mất Bảng Vector Ngắt hoặc các biến quan trọng không có hàm nào gọi trực tiếp.
6. **Kỹ năng đọc tệp Bản Đồ Bộ Nhớ (`.map` file):**  
   Biết cách dùng Text Editor mở file `.map` (được sinh ra sau khi gõ lệnh `scons`) để kiểm tra địa chỉ thực tế và kích thước chiếm dụng của từng Task, từng biến và từng hàm.

> 📖 **Khảo cứu chuyên sâu & Cẩm nang 3 năng lực thực chiến:**  
> Toàn bộ kiến thức lý thuyết gắn liền mã nguồn thực nghiệm (cú pháp `linker.lds`, đối chiếu hợp ngữ `startup.S`, phân tích tệp ánh xạ `lm3s6965evb.map`, kịch bản cứu hộ tràn RAM / sập HardFault, và Bộ 10 câu hỏi phỏng vấn Senior BSW) được hệ thống hóa toàn diện tại:  
> 👉 [**Chuyên Đề Bổ Trợ 03: Cẩm Nang Toàn Diện Về Linker Script & Ánh Xạ Bộ Nhớ Trong AUTOSAR**](../supplementary_knowledge/03_Linker_Script_And_Memory_Mapping_Masterclass.md).

---

### 3.3 🧩 Kiến Trúc Hợp Nhất Cấu Hình Đa Tệp (Multi-File XML Aggregation) & Cơ Chế Đóng Gói Module

#### 1. Hiện Tượng Thực Tế & Câu Hỏi Kỹ Nghệ Cốt Lõi
Khi thực hiện cấu hình hệ điều hành OSEK/AUTOSAR OS (ví dụ trong [Task 2.3](../hands_on_tasks/02_OS_MCAL_Tasks.md#task-23-basic-task-định-kỳ--khảo-sát-conformance-classes-bcc1-vs-bcc2-🟢-dễ--vừa--2h)), kỹ sư đối soát tệp [`as/build/nt/lm3s6965evb/ascore/config/autosar.arxml`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml) và nhận thấy:
- Trong danh sách `<TaskList>` ([`autosar.arxml#L13-L21`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L13-L21)), tệp này **chỉ có 2 task hệ thống**: `SchM_Startup` và `SchM_BswService` (còn 2 task bài tập thực hành là `Task_Periodic_50ms` và `Task_QueueTester` được khai báo trong [`app.xml#L34-L54`](../../as/build/nt/lm3s6965evb/ascore/config/app.xml#L34-L54)).
- Tuy nhiên, khi mở tệp mã nguồn sinh tự động [`as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h: L51-L68`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h#L51-L68), hệ thống có tới **17 Task** (`TASK_NUM` bằng `17` trên `lm3s6965evb`, và `18` trên `stm32f107vc`), bao gồm các Task ứng dụng (`TaskApp`...) và các Task nội bộ do các module BSW khác tự động hợp nhất (`TaskCanIf`, `TaskNmInd`, `TaskIdle`, ...):
  ```c
  #define TASK_ID_TaskApp                          0   /* priority = 5 */
  #define TASK_ID_Task_Periodic_50ms               1   /* priority = 2 */
  #define TASK_ID_Task_QueueTester                 2   /* priority = 5 */
  #define TASK_ID_Task_CanRxHandler                3   /* priority = 10 */
  #define TASK_ID_Task_Low                         4   /* priority = 1 */
  #define TASK_ID_Task_Mid                         5   /* priority = 2 */
  #define TASK_ID_Task_High                        6   /* priority = 3 */
  #define TASK_ID_Task_SchedTableDispatcher        7   /* priority = 9 */
  #define TASK_ID_Task_Can_10ms                    8   /* priority = 8 */
  #define TASK_ID_Task_Com_20ms                    9   /* priority = 6 */
  #define TASK_ID_Task_Diag_50ms                   10  /* priority = 4 */
  #define TASK_ID_Task_Bms_Tx_20ms                 11  /* priority = 7 */
  #define TASK_ID_TaskCanIf                        12  /* priority = 9 */
  #define TASK_ID_TaskNmInd                        13  /* priority = 7 */
  #define TASK_ID_TaskIdle                         14  /* priority = 0 */
  #define TASK_ID_SchM_Startup                     15  /* priority = 7 */
  #define TASK_ID_SchM_BswService                  16  /* priority = 8 */
  #define TASK_NUM                                 17
  ```

Hai câu hỏi kỹ nghệ lớn được đặt ra:
1. **Tại sao `autosar.arxml` chỉ có 2 task hệ thống mà `Os_Cfg.h` lại có tới 17 Task? Các task còn lại (`TaskApp`, `Task_Periodic_50ms`, `TaskCanIf`, `TaskNmInd`, `TaskIdle`...) chui từ đâu ra?**
2. **Tại sao ta lại chọn file `app.c` để viết thân hàm `TASK(Task_Periodic_50ms)`? Các Task khác trong hệ thống (`TaskIdle`, `SchM_Startup`, `TaskCanIf`...) đang được định nghĩa ở đâu, tại sao chúng lại nằm ở các vị trí đó, và đoạn mã nào trong hệ thống chứng minh khai báo gốc khác nhau dẫn đến định nghĩa ở các file khác nhau?**

---

#### 2. Bản Chất Kiến Trúc: Phân Mảnh Cấu Hình (Configuration Splitting) & Hợp Nhất Đa Tệp
Trong các dự án ECU ô tô thương mại (sử dụng Vector DaVinci Configurator hoặc Elektrobit EB tresos):
- Một ECU có hàng trăm module phần mềm (BSW Com, Diag, Mem, IO, OS, RTE) và hàng chục kỹ sư tham gia phát triển đồng thời.
- **Nếu toàn bộ hệ thống lưu trên một file ARXML duy nhất**, xung đột mã nguồn (Git Merge Conflict) sẽ xảy ra liên tục và làm tê liệt dự án.
- Do đó, chuẩn AUTOSAR áp dụng nguyên tắc **Splitable ARXML Packages (Phân mảnh cấu hình theo module)**:
  - Module CAN Interface tự quản lý file mô tả của nó (`CanIf_EcucValues.arxml`).
  - Module Network Management tự quản lý file của nó (`Nm_EcucValues.arxml`).
  - Tầng Application tự quản lý cấu hình Application (`App_Swc.arxml`).
- Khi nhấn Generate hoặc Build, Toolchain sẽ **quét và hợp nhất (Merge)** tất cả các mảnh cấu hình rời rạc này thành một cây mô hình dữ liệu tổng thể (Unified System Data Model) trước khi sinh ra mã nguồn C (`Os_Cfg.h`, `Os_Cfg.c`).

Dự án mã nguồn mở `as` (open-source AUTOSAR stack) hiện thực hóa chính xác triết lý công nghiệp này thông qua **Quy trình Hợp nhất Đa tệp (Multi-file XML Aggregation)**:

```text
┌──────────────────────────────────────────────────────────────────────────────────────────┐
│ 1. CÁC GÓI MODULE ĐỘC LẬP (Phân bố phi tập trung)                                        │
│  • as/release/ascore/app/                       -> app.xml (TaskApp...) + app.c          │
│  • as/com/as.infrastructure/communication/CanIf -> canif.xml (TaskCanIf) + CanIf.c       │
│  • as/com/as.application/common/config/         -> config.xml (TaskNmInd) + OsekNm_Cfg.c │
│  • as/com/as.application/common/ & kernel/      -> infrastructure.xml (TaskIdle) + Os.c  │
│  • as/com/as.application/common/                -> autosar.arxml (SchM_Startup, BswServ.)│
└────────────────────────────────────────────┬─────────────────────────────────────────────┘
                                             │
                                             ▼
┌──────────────────────────────────────────────────────────────────────────────────────────┐
│ 2. SCONS THU THẬP & TÁCH FILE (building.py)                                              │
│  • Duyệt SConscript từng package: *.xml/*.arxml vào 'xmls', *.c vào 'objs'               │
│  • MKSymlink() & PreProcess(): gom toàn bộ XML vào build/nt/<BOARD>/ascore/config/       │
└──────────────────────────┬─────────────────────────────────┬─────────────────────────────┘
                           │                                 │
                           ▼                                 │
┌───────────────────────────────────────────────────────┐    │
│ 3. QUÉT GỘP & SINH MÃ OS (ArGen Engine)               │    │
│  • util.py -> ScanXML(gendir, 'Os') + OsAppend()      │    │
│    gộp 17 Task không trùng lặp                        │    │
│  • GenOS.py -> sinh Os_Cfg.h & Os_Cfg.c               │    │
└──────────────────────────┬────────────────────────────┘    │
                           │                                 │
                           ▼                                 ▼
┌──────────────────────────────────────────────────────────────────────────────────────────┐
│ 4. BIÊN DỊCH & LIÊN KẾT (arm-none-eabi-gcc + ld)                                         │
│  • Dịch độc lập app.o, CanIf.o, OsekNm_Cfg.o, Os.o, SchM.o, Os_Cfg.o                     │
│  • Linker khớp entry TaskMain##TaskName trong Os_Cfg.o với symbol TASK(TaskName)         │
└──────────────────────────────────────────────────────────────────────────────────────────┘
```

---

#### 3. Bằng Chứng Mã Nguồn: Đoạn Mã Chứng Minh Khai Báo Gốc Khác Nhau Dẫn Đến Định Nghĩa Ở Các File Khác Nhau

Dưới đây là 4 mắt xích mã nguồn thực tế chứng minh quy trình liên kết chặt chẽ giữa **khai báo XML** và **định nghĩa C**:

##### 📌 Mắt xích 1: Tính Đóng Gói Theo Cặp (Coupling) Trong `SConscript` Từng Module
Trong kiến trúc phần mềm nhúng ô tô, mỗi module phải là một đơn vị độc lập (Self-contained & Plug-and-Play). Nếu bật tính năng nào trong file cấu hình board, module đó sẽ đóng góp cả **cấu hình XML** lẫn **mã thực thi C**:

- **Module CanIf** ([`as/com/as.infrastructure/communication/SConscript`](../../as/com/as.infrastructure/communication/SConscript#L28-L30)) thu thập `CanIf.c` (chứa `TASK(TaskCanIf)`) cùng `canif.xml` (chứa `<Task Name="TaskCanIf">`):
  ```python
  if('CANIF' in MODULES):
      objs += Glob('CanIf/*.c')
      objs += Glob('CanIf/*.xml')
  ```
- **Module OsekNm** ([`as/com/as.application/common/SConscript`](../../as/com/as.application/common/SConscript#L55-L57)) thu thập `config/OsekNm_Cfg.c` (chứa `TASK(TaskNmInd)`) cùng `config/config.xml` (chứa `<Task Name="TaskNmInd">`):
  ```python
  if('OSEKNM' in MODULES):
      objs += Glob('config/OsekNm*.c')
      objs += Glob('config/config.xml')
  ```
- **Module Tầng Ứng Dụng (Application Layer)** ([`as/release/ascore/app/SConscript`](../../as/release/ascore/app/SConscript#L12-L13)) thu thập `app.c` cùng `app.xml`:
  ```python
  objs +=  Glob('*.c')
  objs +=  Glob('*.xml')
  ```

> 🎯 **Chứng minh bản chất Plug-and-Play:**  
> Nếu một ECU không sử dụng giao tiếp CAN (bỏ cờ `CANIF` khỏi `MODULES`), hệ thống build sẽ đồng thời loại bỏ cả `canif.xml` và `CanIf.c`.  
> - Vì `canif.xml` bị loại bỏ $\rightarrow$ `Os_Cfg.h` sẽ không sinh ra `TASK_ID_TaskCanIf`.  
> - Vì `CanIf.c` bị loại bỏ $\rightarrow$ Linker không tốn ROM/RAM cho driver CAN, và không hề bị lỗi thiếu symbol!  
> **Nếu ai đó viết `TASK(TaskCanIf)` vào `app.c` thay vì `CanIf.c`, tính đóng gói này lập tức bị phá vỡ hoàn toàn.**

###### 💡 Cơ Chế Bật / Tắt Tính Năng (Feature Toggling): Biến `MODULES` Được Nạp Từ Đâu?
> [!NOTE]
> **Phân định rõ: Riêng dự án `parai/as` vs Chuẩn AUTOSAR công nghiệp:**  
> Mục **1** và **2** dưới đây (`SConscript`, biến `MODULES`, `GetConfig()`, `scons --menuconfig` / `Kconfig`) là **cơ chế build riêng của dự án `parai/as`** (tác giả mượn phong cách Linux Kernel để học/thử nghiệm nhanh trên nhiều board).  
> Trong **chuẩn AUTOSAR công nghiệp** (Vector DaVinci / EB tresos), bạn **không dùng `SConscript` hay `menuconfig`**, mà bật/tắt module và tính năng theo cơ chế ở **Mục 3** bên dưới (chọn gói SIP + macro `*_Cfg.h`).

Một câu hỏi thực tế rất hay: *"Trước giờ khi build chỉ chọn board (`$env:BOARD="lm3s6965evb"`), tại sao không phải cấu hình tính năng cho board? Có phải tác giả đã fix sẵn theo phần cứng không? Và làm thế nào để TẮT một tính năng mà board sẵn có?"*

**Câu trả lời:**
1. **Tại sao trước giờ build không cần cấu hình thêm?**  
   Đúng như dự đoán, tác giả đã cấu hình sẵn một **Danh mục tính năng mặc định (Default Module Profile)** đi kèm theo từng bo mạch phần cứng. Tại tệp cấu hình của board [`as/com/as.application/board.lm3s6965evb/SConscript`](../../as/com/as.application/board.lm3s6965evb/SConscript#L20-L31):
   ```python
   MODULES = ['ECUM','SCHM','MCU',
              'DET',
              'CAN','CANIF','PDUR','COM','COMM','CANTP','CANNM',
              'DCM','CANNM','CANSM','NM','OSEKNM','XCP',
              'CLIB_MISCLIB','CLIB_STDIO_PRINTF',
              'ASKAR','COMMONXML'
              ]
   asenv['MODULES'] = MODULES
   ```
   Do vi điều khiển LM3S6965 không có phần cứng USB hay thẻ nhớ SD, danh sách trên chỉ bật các tính năng mà vi điều khiển hỗ trợ (`CAN`, `COM`, `CANTP`, `DCM`, `ASKAR`...). Ngược lại, ở bo mạch [`board.stm32f107vc/SConscript: L10-L42`](../../as/com/as.application/board.stm32f107vc/SConscript#L10-L42), cho profile `ascore` tác giả bật thêm `'J1939TP'`, `'FLS'`, `'PORT'`, `'DIO'`, `'DEMO_LED_APP'`, `'SHELL'`; còn `'USB'` và `'USB_CAN'` chỉ được bật riêng trong nhánh `if(asenv['RELEASE']=='asboot'):` (`L34-L42`).

2. **Làm thế nào để TẮT một tính năng mà bo mạch sẵn có?**  
   Hệ thống cung cấp **2 phương pháp kỹ nghệ** để can thiệp:
   - **Phương pháp 1: Tắt trực tiếp trong `SConscript` của bo mạch (Trực quan & Nhanh nhất)**  
     Nếu dự án của bạn trên LM3S6965 không sử dụng Quản trị mạng OSEK (`OSEKNM`), bạn chỉ cần mở [`as/com/as.application/board.lm3s6965evb/SConscript`](../../as/com/as.application/board.lm3s6965evb/SConscript#L23) và xóa `'OSEKNM'` ra khỏi mảng `MODULES`.  
     Ngay lập tức:
     - [`communication/SConscript`](../../as/com/as.infrastructure/communication/SConscript#L42-L44) sẽ bỏ qua toàn bộ mã nguồn `OsekNm/*.c`.
     - [`common/SConscript`](../../as/com/as.application/common/SConscript#L55-L57) sẽ không nạp `config.xml` (chứa `<Task Name="TaskNmInd">`) và `OsekNm_Cfg.c`.
     - `OsGen` khi sinh mã sẽ không tìm thấy `TaskNmInd` $\rightarrow$ `Os_Cfg.h` tự động giảm đi 1 Task (từ 17 xuống 16 trên `lm3s6965evb`)!
   - **Phương pháp 2: Sử dụng Menuconfig / `.config` chuẩn Linux Kernel (`scons --menuconfig`)**  
     Dự án tích hợp đầy đủ hệ thống Kconfig ([`as/Kconfig`](../../as/Kconfig), [`as/com/as.infrastructure/communication/Kconfig`](../../as/com/as.infrastructure/communication/Kconfig)). Tại hàm `GetConfig()` trong [`as/com/as.tool/config.infrastructure.system/building.py`](../../as/com/as.tool/config.infrastructure.system/building.py#L328-L352):
     ```python
     def GetConfig(cfg,env):
         import re
         if(not os.path.exists(cfg)):
             # None to use default confiuration
             env['MODULES'] = None
             env['CONFIGS'] = None
             return
         env['MODULES'] = []
         env['CONFIGS'] = {}
         reOne = re.compile(r'([^\s]+)\s*=\s*([^\s]+)')
         fp = open(cfg)
         for el in fp.readlines():
             if(reOne.search(el)):
                 name,value = reOne.search(el).groups()
                 name = name.replace('CONFIG_','')
                 if(value=='y'):
                     env['MODULES'].append(name)
     ```
     Tại các board như `stm32f107vc`, `posix`, `virt`, đoạn mã sau được thực thi:
     ```python
     if(asenv['MODULES'] is None):
         asenv['MODULES'] = MODULES
     else:
         MODULES = asenv['MODULES']
     ```
     Nhờ đó, kỹ sư có thể gõ `scons --menuconfig` để bật/tắt từng checkbox module như trong nhân Linux.

3. **Đối chiếu thực tế tại các công ty lớn (Vector DaVinci / Elektrobit EB tresos):**  
   Tại các dự án OEM/Tier-1, việc bật/tắt module tương đương với:
   - **Module Package Selection (SIP):** Kỹ sư thêm/bớt module trong giao diện cấu hình ECU.
   - **Pre-compile Feature Macros (`*_Cfg.h`):** Bật/tắt các tính năng con qua macro (ví dụ `#define CANIF_PUBLIC_TX_BUFFERING STD_OFF`), các khối code kiểm tra điều kiện `CANIF_PUBLIC_TX_BUFFERING` bằng `STD_ON` sẽ bị tiền xử lý C loại bỏ hoàn toàn khỏi bộ nhớ Flash/RAM.

---

##### 📌 Mắt xích 2: Hệ Thống Build Tập Hợp File Về Thư Mục Cấu Hình (`building.py`)
Tại [`as/com/as.tool/config.infrastructure.system/building.py: L1307-L1344`](../../as/com/as.tool/config.infrastructure.system/building.py#L1307-L1344), SCons phân tách các tệp thu thập từ từng `SConscript`, kiểm tra băm `config.done` và gọi lần lượt `PreProcess`, `xcc.XCC`, và `argen.ArGen.ArGenMain`:
```python
    for obj in sobjs:
        if(str(obj)[-6:]=='.arxml'):
            if(arxml is None):
                arxml = obj
            else:
                raise Exception('too much arxml specified! [%s %s]'%(arxml,obj))
        elif(str(obj)[-4:]=='.xml'):
            xmls.append(obj)
        elif(str(obj)[-3:]=='.of'):
            ofs.append(obj)
        elif(str(obj)[-3:]=='.py'):
            swcs.append(obj)
        elif(str(obj)[-4:]=='.dts'):
            dts.append(obj)
        else:
            objs.append(obj)

    AppendPythonPath([cfgdir])
    os.environ['ARXML']=str(arxml)
    cfgdone = '%s/config.done'%(cfgdir)
    forceGen = GetOption('force')
    if(os.path.exists(cfgdone) and not forceGen):
        shaN = SHA256(glob.glob('%s/*xml'%(cfgdir)))
        shaO = open(cfgdone).read()
        if(shaN != shaO):
            forceGen = True
    if( ( (not os.path.exists(cfgdone)) and (not GetOption('clean')) ) 
            or forceGen ):
        MKDir(cfgdir)
        RMFile(cfgdone)
        xcc.XCC(cfgdir, env, True)
        if(arxml != None):
            arxmlR = PreProcess(cfgdir, str(arxml))
            for xml in xmls:
                MKSymlink(str(xml),'%s/%s'%(cfgdir,os.path.basename(str(xml))))
            xcc.XCC(cfgdir)
            argen.ArGen.ArGenMain(arxmlR,cfgdir)
        MKFile(cfgdone, SHA256(glob.glob('%s/*xml'%(cfgdir))))
```
Giải mã chuỗi 4 bước ngay trong đoạn mã trên:
1. `xcc.XCC(cfgdir, env, True)` ([`xcc.py: L26-L65`](../../as/com/as.tool/config.infrastructure.system/xcc.py#L26-L65)): Sinh file `asmconfig.h` chứa toàn bộ macro `#define USE_<MODULE> 1`.
2. `PreProcess(cfgdir, str(arxml))`: Gọi `gcc -E --include asmconfig.h` tiền xử lý file template `autosar.arxml.h` để sinh tệp XML sạch `config/autosar.arxml`.
3. `xcc.XCC(cfgdir)` ([`xcc.py: L66-L68`](../../as/com/as.tool/config.infrastructure.system/xcc.py#L66-L68)): Chạy `KsmGen(cfgdir)` và `OsGen(cfgdir)` quét tất cả `*.xml` + `*.arxml` trong `config/`.
4. `argen.ArGen.ArGenMain(arxmlR, cfgdir)` ([`ArGen.py: L45-L71`](../../as/com/as.tool/config.infrastructure.system/argen/ArGen.py#L45-L71)): Ánh xạ từng thẻ gốc trong `autosar.arxml` tới generator Python tương ứng ([`GenCan`](../../as/com/as.tool/config.infrastructure.system/argen/GenCan.py), [`GenCanIf`](../../as/com/as.tool/config.infrastructure.system/argen/GenCanIf.py), [`GenCanTp`](../../as/com/as.tool/config.infrastructure.system/argen/GenCanTp.py), [`GenPduR`](../../as/com/as.tool/config.infrastructure.system/argen/GenPduR.py), [`GenCom`](../../as/com/as.tool/config.infrastructure.system/argen/GenCom.py), [`GenDcm`](../../as/com/as.tool/config.infrastructure.system/argen/GenDcm.py), [`GenFls`](../../as/com/as.tool/config.infrastructure.system/argen/GenFls.py), [`GenFee`](../../as/com/as.tool/config.infrastructure.system/argen/GenFee.py), [`GenNvM`](../../as/com/as.tool/config.infrastructure.system/argen/GenNvM.py), [`GenDem`](../../as/com/as.tool/config.infrastructure.system/argen/GenDem.py), [`GenRte`](../../as/com/as.tool/config.infrastructure.system/argen/GenRte.py), [`GenXcp`](../../as/com/as.tool/config.infrastructure.system/argen/GenXcp.py), [`GenJ1939Tp`](../../as/com/as.tool/config.infrastructure.system/argen/GenJ1939Tp.py)).

---

##### 📌 Mắt xích 3: Bộ Sinh Mã Quét Toàn Bộ File XML (`ScanXML`)
Bộ sinh mã OS không chỉ đọc một file đơn lẻ. Tại [`as/com/as.tool/config.infrastructure.system/argen/util.py`](../../as/com/as.tool/config.infrastructure.system/argen/util.py#L46-L62), hàm `ScanXML` đọc toàn bộ các tệp `.xml` và `.arxml` trong thư mục `config/` và gọi `OsAppend` để khử trùng lặp và gộp danh sách Task:
```python
def ScanXML(gendir,tag):
    a_list = []
    for xml in glob.glob('%s/*.xml'%(gendir))+glob.glob('%s/*.arxml'%(gendir)):
        root = ET.parse(xml).getroot();
        if((root.tag=='AS') or (root.tag=='AUTOSAR')):
            for each in root:
                if(each.tag==tag):
                    for sub in each:
                        a_list.append(sub)
                elif((each.tag=='OS') and (tag=='Os')):
                    for sub in each:
                        if(sub.tag == 'General'):
                            OsAppend(a_list, sub)
                        else:
                            for ss in sub:
                                OsAppend(a_list, ss)
    return a_list
```
Chính vòng lặp `glob.glob('%s/*.xml'%(gendir))+glob.glob('%s/*.arxml'%(gendir))` này đã gộp các tệp cấu hình độc lập thành một danh sách `TASK_NUM` bằng `17` Task duy nhất trên `lm3s6965evb`.

---

##### 📌 Mắt xích 4: Liên Kết Symbol Của Trình Liên Kết (Linker Symbol Binding)
Sau khi quét xong danh sách Task, [`GenOS.py`](../../as/com/as.tool/config.infrastructure.system/argen/GenOS.py#L177-L179) sinh ra:
1. File header [`Os_Cfg.h: L51-L68`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.h#L51-L68) sinh ra các macro định danh `TASK_ID_*` và `TASK_NUM`.
2. File cấu hình [`Os_Cfg.c: L309-L334`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L309-L334) sinh ra bảng `TaskConstArray[TASK_NUM]` trỏ thẳng tới các symbol `TaskMain*` của từng Task:
   ```c
   const TaskConstType TaskConstArray[TASK_NUM] =
   {
   	{
   		/*.pStack =*/ TaskApp_Stack,
   		/*.stackSize =*/ sizeof(TaskApp_Stack),
   		/*.entry =*/ TaskMainTaskApp,
   		#ifdef EXTENDED_TASK
   		/*.pEventVar =*/ &TaskApp_EventVar,
   		#endif
   		/*.appModeMask =*/ (0),
   		#if (OS_STATUS == EXTENDED)
   		/*.CheckAccess =*/ TaskApp_CheckAccess,
   		#endif
   		/*.name =*/ "TaskApp",
   		/*.initPriority =*/ OS_PTHREAD_PRIORITY + 5,
   		/*.runPriority =*/ OS_PTHREAD_PRIORITY + 5,
   		#ifdef MULTIPLY_TASK_ACTIVATION
   		/*.maxActivation =*/ 1,
   		#endif
   	},
   	{
   		/*.pStack =*/ Task_Periodic_50ms_Stack,
   		/*.stackSize =*/ sizeof(Task_Periodic_50ms_Stack),
   		/*.entry =*/ TaskMainTask_Periodic_50ms,
   ```
   *Lưu ý:* Macro `TASK(X)` chuẩn OSEK mở rộng thành `void TaskMain##X(void)`.
3. **Cơ chế phân giải của Linker (`ld`):**  
   File `Os_Cfg.c` tạo mảng con trỏ hàm tham chiếu đến toàn bộ 17 symbol `TaskMain*` (`TASK_NUM` bằng `17`). Trình liên kết (Linker) sẽ tìm kiếm các symbol này trong tập hợp các file đối tượng (`.o`) đã biên dịch từ `objs`.  
   Nếu bất kỳ file `.c` nào thuộc module sở hữu không định nghĩa đúng thân hàm `TASK(X)`, Linker sẽ báo lỗi `undefined reference to TaskMainX`.

---

#### 4. Bảng Phân Bổ Các Task Tiêu Biểu Trong Hệ Thống

Dưới đây là bảng đối soát các Task tiêu biểu (trong tổng số 17 Task trên `lm3s6965evb`), chứng minh rõ ràng: **Tên Task $\rightarrow$ File XML khai báo $\rightarrow$ File C định nghĩa $\rightarrow$ Tầng kiến trúc $\rightarrow$ Lý do kỹ nghệ bắt buộc**:

| STT | Tên Task | Mức Ưu Tiên | File XML Khai Báo Gốc | File C Định Nghĩa Thân Hàm | Tầng Kiến Trúc AUTOSAR | Lý Do Bắt Buộc Viết Tại Vị Trí Đó |
| :---: | :--- | :---: | :--- | :--- | :--- | :--- |
| 1 | **`TaskApp`** | `5` | [`app.xml`](../../as/build/nt/lm3s6965evb/ascore/config/app.xml#L4) | [`as/release/ascore/app/app.c`](../../as/release/ascore/app/app.c#L180) | **Application Layer (Tầng Ứng Dụng)** | Task chính của ứng dụng mẫu. Quản lý trạng thái xe, xử lý đèn táp-lô (Telltale), chu kỳ logic giao tiếp người dùng. |
| 2 | **`TaskCanIf`** | `9` (Cao) | [`canif.xml`](../../as/build/nt/lm3s6965evb/ascore/config/canif.xml#L4) | [`as/com/as.infrastructure/communication/CanIf/CanIf.c`](../../as/com/as.infrastructure/communication/CanIf/CanIf.c#L1302) | **Communication Stack (CanIf)** | Task xử lý hàng đợi truyền nhận RX/TX FIFO bất đồng bộ của driver CAN Interface. Phải nằm trong `CanIf.c` để đảm bảo module CanIf có thể tái sử dụng độc lập trên mọi dự án. |
| 3 | **`TaskNmInd`** | `7` | [`config.xml`](../../as/build/nt/lm3s6965evb/ascore/config/config.xml#L4) | [`as/com/as.application/common/config/OsekNm_Cfg.c`](../../as/com/as.application/common/config/OsekNm_Cfg.c#L93) | **Network Management (OsekNm)** | Task xử lý các sự kiện mạng OSEK Direct Network Management (LimpHome, RingData). Phải nằm ở tệp cấu hình triển khai của tầng NM. |
| 4 | **`TaskIdle`** | `0` (Thấp nhất) | [`infrastructure.xml`](../../as/build/nt/lm3s6965evb/ascore/config/infrastructure.xml#L59) | [`as/com/as.infrastructure/system/kernel/Os.c`](../../as/com/as.infrastructure/system/kernel/Os.c#L100) | **OS Kernel Core** | Tác vụ chạy nền khi CPU rảnh rỗi (vòng lặp `while(1)` tiết kiệm năng lượng). Thuộc nhân hệ điều hành nên bắt buộc phải nằm trong mã nguồn Kernel `Os.c`. |
| 5 | **`SchM_Startup`** | `7` | [`autosar.arxml`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L14) | [`as/com/as.infrastructure/system/SchM/SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c#L410) | **BSW Scheduler (SchM)** | Tác vụ khởi tạo chuỗi dịch vụ BSW khi ECU khởi động (Post-OS Phase). Là hạt nhân của Schedule Manager nên phải nằm tại `SchM.c`. |
| 6 | **`SchM_BswService`**| `8` | [`autosar.arxml`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L19) | [`as/com/as.infrastructure/system/SchM/SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c#L491) | **BSW Scheduler (SchM)** | Tác vụ định kỳ gọi các hàm `Can_MainFunction_Write`, `Com_MainFunction`, `NvM_MainFunction`... Phục vụ điều phối BSW nên nằm tại `SchM.c`. |
| 7 | **`Task_Periodic_50ms`**| `2` | [`app.xml`](../../as/build/nt/lm3s6965evb/ascore/config/app.xml#L34) | 👉 [`as/release/ascore/app/app.c#L267`](../../as/release/ascore/app/app.c#L267) | **Application Layer (Tầng Ứng Dụng)** | **Task ứng dụng người dùng tạo mới!** Chạy định kỳ 50ms theo chu kỳ của `Alarm_Periodic_50ms`. |
| 8 | **`Task_QueueTester`** | `5` | [`app.xml`](../../as/build/nt/lm3s6965evb/ascore/config/app.xml#L43) | 👉 [`as/release/ascore/app/app.c#L276`](../../as/release/ascore/app/app.c#L276) | **Application Layer (Tầng Ứng Dụng)** | **Task ứng dụng người dùng tạo mới!** Tự khởi động (`OSDEFAULTAPPMODE`) để kiểm thử kích hoạt đa lần. |

---

#### 5. Kết Luận Kiến Trúc: Tại Sao Chọn `app.c` Cho Các Task Mới Của Kỹ Sư? *(Phạm vi thực hành trên `as`)*
> *(Lưu ý: `app.c` và `SchM.c` là cách tổ chức file của repo `as`; trong dự án AUTOSAR thương mại dùng Vector/EB, mỗi SWC có file `Swc_*.c` riêng và các lời gọi BSW định kỳ nằm trong `SchM_*.c` / `Rte.c` do toolchain sinh tự động.)*
1. **Phân định ranh giới trách nhiệm (Separation of Concerns):**  
   Hai tác vụ `Task_Periodic_50ms` và `Task_QueueTester` đại diện cho chức năng nghiệp vụ của ứng dụng điều khiển xe (SWC - Software Component), không phục vụ cho việc gửi nhận gói tin CAN (`CanIf`), không phục vụ quản trị mạng (`Nm`), cũng không phải tác vụ điều phối hệ thống (`SchM`).
2. **Tuân thủ Quy tắc 3 trong [`rule.md`](../../docs/hands_on_tasks/task_fix/rule.md):**  
   Mã nguồn bài tập và ứng dụng người dùng **tuyệt đối không được xâm phạm (pollute)** vào các thư mục lõi BSW/MCAL (`as/com/as.infrastructure/`). Nếu sửa trực tiếp vào `CanIf.c` hay `Os.c`:
   - Khi cập nhật phiên bản mới của BSW/Kernel, toàn bộ mã của bạn sẽ bị ghi đè (overwritten).
   - Khi chuyển đổi hệ điều hành (ví dụ từ `askar` sang `FreeRTOS` hoặc `Trampoline`), các file trong `kernel/` sẽ bị thay thế, dẫn đến mất mã nguồn ứng dụng.
3. **`app.c` là không gian hợp lệ duy nhất của Target `ascore`:**  
   Trong cấu hình bản phát hành `ascore` (`release/ascore/app/`), `app.c` là file C duy nhất được SCons thu thập đại diện cho tầng Ứng dụng. Do đó, việc định nghĩa `TASK(Task_Periodic_50ms)` và `TASK(Task_QueueTester)` tại [`as/release/ascore/app/app.c`](../../as/release/ascore/app/app.c) là hoàn toàn chuẩn mực về mặt kiến trúc phần mềm ô tô.

##### 💡 Phân Tích Chuyên Sâu: Tại Sao `SchM_BswService` Và `Task_Periodic_50ms` Cùng Nằm Trong `Os_Cfg.c` Nhưng Không Viết Chung Vào `SchM.c`?

Nhiều kỹ sư khi soi xét cấu hình sẽ đặt câu hỏi:  
> *"Tại sao `SchM_BswService` (trong `autosar.arxml`) và `Task_Periodic_50ms` (trong `app.xml`) sau khi gộp đều nằm chung bảng `TaskConstArray` của `Os_Cfg.c`, nhưng lại không viết chung thân hàm `TASK(...)` vào cùng một file `SchM.c`?"*

Dưới đây là 3 lý do kỹ nghệ cốt tử mà mọi kỹ sư tích hợp AUTOSAR bắt buộc phải khắc ghi:

1. **Phân biệt rạch ròi giữa "Khai báo tài nguyên" (ARXML) và "Trách nhiệm thực thi" (C Implementation):**  
   - File [`autosar.arxml`](../../as/com/as.application/common/autosar.arxml) là **Đặc tả cấu hình tài nguyên tổng thể cấp ECU (System-level Resource Specification)**. Nhiệm vụ của nó là cung cấp dữ liệu đầu vào cho Toolchain xác định số lượng Task ID, kích thước Stack cần cấp phát bộ nhớ tĩnh.  
   - Tuy nhiên, việc xuất hiện chung trong một file ARXML **hoàn toàn không có nghĩa là chúng thuộc về cùng một module C**. Khai báo tài nguyên hệ thống (Resource Declaration) và thực thi mã nguồn nghiệp vụ (C Implementation) là hai miền trách nhiệm hoàn toàn độc lập trong quy chuẩn AUTOSAR.

2. **Ranh giới bất khả xâm phạm giữa Tầng Hạ Tầng BSW và Tầng Ứng Dụng (Architecture Boundary):**  
   - [`as/com/as.infrastructure/system/SchM/SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c#L491) là thành phần cốt lõi của **BSW Scheduler (SchM)** thuộc Tầng Hạ Tầng (Infrastructure Layer). Nhiệm vụ sống còn duy nhất của `TASK(SchM_BswService)` là gọi tuần hoàn các hàm xử lý nội bộ của các stack mạng: `Can_MainFunction_Write()`, `Can_MainFunction_Read()`, `Com_MainFunction()`, `NvM_MainFunction()`...  
   - Trong khi đó, `Task_Periodic_50ms` là tác vụ nghiệp vụ người dùng (Application/SWC) dùng để tính toán thuật toán điều khiển xe, đọc cảm biến hoặc nhấp nháy đèn.  
   - Đưa logic ứng dụng vào `SchM.c` là hành vi **phá vỡ tính trừu tượng kiến trúc (Architecture Layering Pollution)**, điều tối kỵ trong chuẩn AUTOSAR và ISO 26262.

3. **Thảm họa đóng gói & khả năng tái sử dụng thư viện (Portability & Decoupling):**  
   - Thư mục `as/com/as.infrastructure/` được thiết kế như một **thư viện C dùng chung cho hàng chục dự án và hàng chục dòng vi điều khiển khác nhau** (`lm3s6965evb`, `stm32f107vc`, `mpc56xx`, `posix`...).  
   - Nếu bạn nhét `TASK(Task_Periodic_50ms)` vào `SchM.c`:  
     * Thư viện SchM lập tức bị trói chặt (tight coupling) với ứng dụng mẫu hiện tại.  
     * Khi một dự án khác (ví dụ một ECU khác không có bài tập 50ms) tái sử dụng file `SchM.c`, Linker sẽ lập tức quăng lỗi biên dịch: `undefined reference to TASK_ID_Task_Periodic_50ms`!  
     * Mỗi lần cập nhật framework hoặc chuyển chip, mã nguồn của bạn trong `SchM.c` sẽ bị đè bẹp hoặc gây conflict toàn bộ hệ thống Git.

👉 **Quy tắc vàng:** *Task của module nào $\rightarrow$ Viết trong file C của module đó. Task của nghiệp vụ người dùng $\rightarrow$ Bắt buộc viết tại file ứng dụng `app.c`!*

> 🧭 **Cẩm nang thiết kế tương lai:**  
> Để nắm vững bộ quy luật thiết kế chủ động: *4 tiêu chí phân chia Task (chu kỳ, kích hoạt, an toàn ASIL, ranh giới tầng kiến trúc)* và *Cây quyết định 3 bước định vị file XML/C cho bất kỳ tính năng nào trong tương lai*, hãy tham khảo chi tiết tại [**Mục 5 trong `docs/hands_on_tasks/task_fix/rule.md`**](../hands_on_tasks/task_fix/rule.md#5-🧭-bộ-quy-luật-thiết-kế-nguyên-tắc-chia-task-chia-file-xml-và-định-vị-file-c-trong-tương-lai).

---

### 3.4 👑 Phương Pháp Luận Của Chief Engineer: Giải Mã "Khoảng Cách Nhận Thức" Từ ARXML Đến Code Thực Thi (The Cognitive Gap & 3-Step Tracing)

> 💡 **Trăn trở kinh điển của kỹ sư nhúng ô tô:**  
> *"Tại sao khi đọc file ARXML tôi chỉ thấy các thẻ XML rời rạc, cảm nhận lờ mờ về mối liên hệ nhưng hoàn toàn không hình dung được hệ thống phần mềm thực sự chạy như thế nào? Tại sao chỉ vài chục dòng XML lại có thể sinh ra hàng ngàn dòng code C xử lý phức tạp? Nguồn tài liệu tham khảo chuẩn ở đâu và quy trình review sau sinh mã diễn ra ra sao?"*

---

#### 1. Bản Chất Kỹ Nghệ: Giải Mã "Khoảng Cách Nhận Thức" (The Cognitive Gap)

Sự bối rối của kỹ sư khi tiếp cận AUTOSAR xuất phát từ việc **nhầm lẫn giữa Mô Hình Dữ Liệu (Data Model) và Thuật Toán Thực Thi (Control Flow Logic)**:

```text
┌────────────────────────────────────────────────────────┐
│  ARXML = CƠ SỞ DỮ LIỆU THAM SỐ (DATABASE / PARAMETERS) │
│  • Chỉ chứa danh sách ID, kích thước đệm, chu kỳ ms    │
│  • TUYỆT ĐỐI KHÔNG chứa lệnh điều khiển, if/else, loop │
└───────────────────────────┬────────────────────────────┘
                            │
                            │ "Bơm" tham số tĩnh
                            ▼
┌────────────────────────────────────────────────────────┐
│  BSW CORE = CỖ MÁY THUẬT TOÁN (EXECUTABLE ALGORITHMS)  │
│  • Chứa toàn bộ State Machine, vòng lặp, bẫy lỗi       │
│  • Đã được đóng băng cố định trong file C mã nguồn tĩnh│
└────────────────────────────────────────────────────────┘
```

* **ARXML bản chất là cơ sở dữ liệu cấu hình tĩnh:**  
  Nó đóng vai trò tương tự một bảng tham số cấu hình (Configuration Schema / Data Model): chỉ chứa các giá trị khai báo tĩnh (`Buffer1` kích thước `512B`, `Session` là `EXTDS`, `CanId` bằng `0x731`), hoàn toàn không chứa luồng điều khiển hay câu lệnh thực thi.
* **Dòng chảy thực thi (Control Flow) nằm sẵn trong BSW Static Core:**  
  Mọi logic nghiệp vụ (máy trạng thái UDS ISO 14229, thuật toán đóng gói frame ISO 15765-2, cơ chế khóa ngắt `Irq_Save`, giải mã PDU) **đã được viết sẵn 100% trong mã nguồn tĩnh của BSW** ([`Dcm_Dsl.c`](../../as/com/as.infrastructure/diagnostic/Dcm/Dcm_Dsl.c), [`CanTp.c`](../../as/com/as.infrastructure/communication/CanTp/CanTp.c), [`Com.c`](../../as/com/as.infrastructure/communication/Com/Com.c)).
* **Cơ chế hoạt động của Code Generator (Template Engine):**  
  Generator không phải là AI tự nghĩ ra code. Generator bản chất là một công cụ thế mẫu (Template Engine như Jinja2 / Velocity / Python script). Nó đọc dữ liệu từ ARXML rồi điền vào các struct mảng C tĩnh (`Dcm_LCfg.c`, `Com_PbCfg.c`) để BSW Core duyệt qua con trỏ. Do đó, chỉ vài thẻ XML ngắn gọn có thể cấu hình cho cả một mạng lưới hàng chục hàm BSW liên kết với nhau!

---

#### 2. Nguồn Tài Liệu Tham Khảo Chuẩn Công Nghiệp Của AUTOSAR (The Official Industry Specifications)

Để biết một module cần cấu hình những tham số nào, kỹ sư ô tô quốc tế không bao giờ tự đoán mà bắt buộc phải tra cứu 3 bộ tài liệu chuẩn chính thức tại [autosar.org](https://www.autosar.org):

1. **Bộ Đặc Tả Phần Mềm Module (SWS - Software Specification):**
   * Mỗi module BSW có một cuốn tài liệu SWS riêng dày hàng trăm trang (ví dụ: `AUTOSAR_SWS_DiagnosticCommunicationManager.pdf`, `AUTOSAR_SWS_CANInterface.pdf`).
   * Tài liệu SWS định nghĩa tường minh:
     - Các yêu cầu bắt buộc: ký hiệu `[SWS_Dcm_00xxx]`.
     - Chữ ký hàm API (Parameters, Return Type, Reentrancy).
     - Máy trạng thái hoạt động (State Machine Diagram) và chuỗi gọi hàm tiêu chuẩn.
2. **Bộ Định Nghĩa Tham Số Cấu Hình (BSW Parameter Definition - BSWMDT / ECUC):**
   * Định nghĩa chính xác cấu trúc cây XML cho từng module: Module DCM bắt buộc phải có container `DcmDsl`, trong `DcmDsl` bắt buộc phải có `DcmDslBufferList`, mỗi buffer có tham số `DcmDslBufferSize` kiểu nguyên `uint32`.
3. **Thực Tế Ngành Ô Tô: Kỹ Sư Làm Việc Qua GUI Toolchain Thay Vì Gõ Tay ARXML:**
   * Kỹ sư tại các hãng xe (OEM) và nhà cung cấp cấp 1 (Tier 1) như Bosch, Denso, Continental, VinFast sử dụng phần mềm đồ họa chuyên dụng (**Vector DaVinci Configurator**, **EB tresos Studio**, **ETAS ISOLAR-B**, hoặc **easySAR Studio**).
   * Giao diện đồ họa hiển thị các bảng chọn trực quan. Công cụ tích hợp sẵn **Validation Engine** để tự động kiểm tra lỗi: Nếu kỹ sư cấu hình buffer nhận nhỏ hơn độ dài frame lớn nhất, hoặc cấu hình sai CAN ID, tool sẽ báo cờ đỏ ❌ và chặn không cho xuất code cho đến khi sửa đúng!

---

#### 3. Bộ Phương Pháp Luận 3 Bước Của Chief Engineer (Top-Down Tracing Methodology)

Để nhìn một file cấu hình ARXML mà nắm thấu 100% cách hệ thống phần mềm vận hành thời gian thực, kỹ sư kỳ cựu áp dụng quy tắc **3 Bước Không Thể Đảo Ngược**:

```text
[BƯỚC 1: TRA CỨU CƠ HỌC ARXML]     ──► Chỉ dùng Ctrl+F để tra cứu tham số (Không đọc từ đầu đến cuối)
              │
              ▼
[BƯỚC 2: KHẮC SÂU DATA PIPELINE]   ──► Nắm chắc bộ khung phân tầng luồng dữ liệu kiến trúc
              │
              ▼
[BƯỚC 3: ĐỌC GENERATED C CODE]     ──► Mở file _Lcfg.c / _PbCfg.c để thấy trực quan mảng struct & con trỏ
```

##### • Bước 1: Nguyên Tắc Tra Cứu Có Mục Tiêu (Lookup-Based Reading)
* File ARXML chứa hàng chục ngàn dòng XML lồng nhau nhiều tầng phục vụ trình sinh mã (Machine-readable), không tối ưu để đọc tuần tự từ trên xuống.
* Thay vì đọc toàn bộ tệp, chỉ cần tra cứu tham số mục tiêu (`Ctrl + F` theo PDU ID, Buffer size, Task name) trên tệp đã tiền xử lý [`config/autosar.arxml`](../../as/build/nt/stm32f107vc/ascore/config/autosar.arxml).

##### • Bước 2: Nắm Chắc Bộ Khung Luồng Dữ Liệu Kiến Trúc (Architectural Data Pipeline)
Trước khi nhìn vào bất kỳ file cấu hình nào, phải định vị bản tin đó đang nằm ở tầng nào trong chuỗi xương sống của AUTOSAR:
$$\mathbf{Hardware\ Register} \xrightarrow{Bit/Byte} \mathbf{MCAL} \xrightarrow{Frame} \mathbf{CanIf} \xrightarrow{PDU} \mathbf{CanTp} \xrightarrow{Buffer} \mathbf{PduR} \xrightarrow{Route} \mathbf{BSW\ Service\ (Com/Dcm)} \xrightarrow{Signal/SID} \mathbf{RTE} \xrightarrow{API} \mathbf{SWC}$$

##### • Bước 3: Đọc Mã Nguồn C Sinh Ra (`_Lcfg.c`, `_Cfg.c`) Thay Vì Đọc ARXML
* Code C được sinh ra trong thư mục `as/build/nt/<BOARD>/<RELEASE>/config/` hiển thị trực quan cấu trúc dữ liệu theo cú pháp C thân thuộc:
  - Mở [`Dcm_LCfg.c`](../../as/build/nt/stm32f107vc/ascore/config/Dcm_LCfg.c): Nhìn mảng [`DcmDslBufferList[]` (`#L367`)](../../as/build/nt/stm32f107vc/ascore/config/Dcm_LCfg.c#L367) và [`Buffer1` (`#L337`)](../../as/build/nt/stm32f107vc/ascore/config/Dcm_LCfg.c#L337) $\rightarrow$ Biết ngay dung lượng bộ đệm RAM tĩnh. Nhìn mảng [`ServiceTableP2P_serviceList[]` (`#L229`)](../../as/build/nt/stm32f107vc/ascore/config/Dcm_LCfg.c#L229) $\rightarrow$ Thấy rõ ma trận phân quyền SID theo từng Session và Security.
  - Mở [`PduR_Cfg.h`](../../as/build/nt/stm32f107vc/ascore/config/PduR_Cfg.h): Nhìn macro [`PDUR_ZERO_COST_OPERATION` (`#L67`)](../../as/build/nt/stm32f107vc/ascore/config/PduR_Cfg.h#L67) và [`PduR_CanTpRxIndication` (`#L112`)](../../as/build/nt/stm32f107vc/ascore/config/PduR_Cfg.h#L112) $\rightarrow$ Biết ngay PduR đang chạy ở chế độ định tuyến tĩnh Zero-Cost hay định tuyến bảng động.

##### • Đối Chiếu Trực Quan 1-1: Từ Thẻ XML Thật (`autosar.arxml`) Sang Generated C Code
Để hết cảm giác "đọc ARXML không hiểu gì", hãy xem 2 ví dụ nguyên văn từ bộ file sinh của target `lm3s6965evb`:

1. **Từ `<TaskList>` trong [`autosar.arxml#L13-L21`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L13-L21) $\rightarrow$ [`Os_Cfg.c#L581-L615`](../../as/build/nt/lm3s6965evb/ascore/config/Os_Cfg.c#L581-L615):**
   ```xml
   <TaskList Max="TBD">
   <Task Activation="1" Application="OsDefaultApp" Autostart="True" Comment="*" Cpu="0" Name="SchM_Startup" Priority="7" Schedule="FULL" StackSize="2048">
   <ApplicationModeList Max="TBD">
   <ApplicationMode Comment="*" Name="OSDEFAULTAPPMODE" />
   </ApplicationModeList>
   </Task>
   <Task Activation="1" Application="OsDefaultApp" Autostart="False" Comment="*" Cpu="0" Name="SchM_BswService" Priority="8" Schedule="FULL" StackSize="2048">
   </Task>
   </TaskList>
   ```
   $\longrightarrow$ Bộ sinh mã `GenOS.py` biến các thuộc tính `Name`, `Priority`, `Autostart` thành phần tử cấu trúc C trong `TaskConstArray` (`Os_Cfg.c`):
   ```c
   	{
   		/*.pStack =*/ SchM_Startup_Stack,
   		/*.stackSize =*/ sizeof(SchM_Startup_Stack),
   		/*.entry =*/ TaskMainSchM_Startup,
   		#ifdef EXTENDED_TASK
   		/*.pEventVar =*/ NULL,
   		#endif
   		/*.appModeMask =*/ (0 | (OSDEFAULTAPPMODE)),
   		#if (OS_STATUS == EXTENDED)
   		/*.CheckAccess =*/ SchM_Startup_CheckAccess,
   		#endif
   		/*.name =*/ "SchM_Startup",
   		/*.initPriority =*/ OS_PTHREAD_PRIORITY + 7,
   		/*.runPriority =*/ OS_PTHREAD_PRIORITY + 7,
   		#ifdef MULTIPLY_TASK_ACTIVATION
   		/*.maxActivation =*/ 1,
   		#endif
   	},
   ```

2. **Từ `<IPdu ... Name="BmsStatus">` trong [`autosar.arxml#L159-L165`](../../as/build/nt/lm3s6965evb/ascore/config/autosar.arxml#L159-L165) $\rightarrow$ [`Com_PbCfg.c#L306-L331`](../../as/build/nt/lm3s6965evb/ascore/config/Com_PbCfg.c#L306-L331):**
   ```xml
   <IPdu Callout="NULL" Comment="*" DefaultValueForUnusedArea="0x5A" Direction="SEND" Name="BmsStatus" NumberOfRepetions="0" PduGroupRef="PduGroup1" PduRef="TxMsgBmsStatus" PduSize="8" RepetionsPeriodFactor="10" RxSignalProcessing="DEFERRED" TimeOffsetFactor="0" TimePeriodFactor="20" TxMinimumDelayFactor="1" TxMode="PERIODIC">
   <SignalList Max="TBD">
   <Signal Comment="*" Endianess="LITTLE_ENDIAN" FirstTimeoutFactor="100" InitialValue="85" Name="BatterySoc" ReceivedNotification="NULL" Size="8" StartBit="0" TimeoutAction="NONE" TimeoutFactor="100" TimeoutNotification="NULL" TransferProperty="PENDING" Type="uint8" UpdateBitPosition="TBD" UpdateBitUsed="False" />
   ```
   $\longrightarrow$ Bộ sinh mã `GenCom.py` biến thẻ `<Signal ... Name="BatterySoc">` thành struct cấu hình C (`Com_PbCfg.c`):
   ```c
       {
           #if defined(USE_SHELL)
           .name = "BatterySoc",
           #endif
           .ComBitPosition = 0,
           .ComBitSize = 8,
           .ComErrorNotification = NULL,
           .ComFirstTimeoutFactor = 0,
           .ComHandleId = COM_SID_BatterySoc,
           .ComNotification = NULL,
           .ComRxDataTimeoutAction = COM_TIMEOUT_DATA_ACTION_NONE,
           .ComSignalEndianess = COM_LITTLE_ENDIAN,
           .ComSignalInitValue = &BatterySoc_InitValue,
           .ComSignalType = COM_SIGNAL_TYPE_UINT8,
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

---

#### 4. Quy Trình Thẩm Định Sau Sinh Mã (Post-Generation Code Review Checklist)

Tại các dự án ô tô đạt chuẩn an toàn ASIL-D (ISO 26262), việc sinh mã tự động **không đồng nghĩa với việc mã nguồn được phép đưa thẳng vào xe chạy**. Kỹ sư tích hợp (ECU Integrator) bắt buộc phải thực hiện Review mã sinh ra theo 4 chốt chặn kỹ thuật:

```text
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│                   BẢNG CHỐT CHẶN KIỂM ĐỊNH MÃ NGUỒN GENERATED CODE TRONG DỰ ÁN Ô TÔ          │
├────┬─────────────────────────────┬─────────────────────────────────────────────────────────────┤
│ STT│ Hạng Mục Kiểm Tra Thẩm Định │ Bản Chất Kỹ Nghệ & Tiêu Chí An Toàn Cần Xác Nhận             │
├────┼─────────────────────────────┼─────────────────────────────────────────────────────────────┤
│ 1  │ Buffer RAM Bounds & Overflow│ Kiểm tra kích thước các mảng RAM tĩnh (như Buffer1 512B)    │
│    │                             │ có đủ chứa kích thước bản tin UDS tối đa của dự án không,   │
│    │                             │ tránh tràn đệm làm hỏng các biến RAM liền kề.               │
├────┼─────────────────────────────┼─────────────────────────────────────────────────────────────┤
│ 2  │ Cờ Kết Thúc Mảng (Arc_EOL)  │ Mọi mảng cấu hình duyệt động (DspDidList, DspSecurityList,  │
│    │                             │ DspSessionList) BẮT BUỘC phải kết thúc bằng .Arc_EOL = TRUE.│
│    │                             │ Nếu thiếu cờ này, vòng lặp while sẽ duyệt tràn bộ nhớ ROM!  │
├────┼─────────────────────────────┼─────────────────────────────────────────────────────────────┤
│ 3  │ Tính Nhất Quán PduR Routing │ Kiểm tra PDU ID giữa bên phát (CanTpTxPduId) và bên nhận    │
│    │                             │ (DcmTxPduId) có khớp 100% không; cờ PDUR_ZERO_COST_OPERATION│
│    │                             │ có được bật/tắt đồng nhất giữa các tệp header không.        │
├────┼─────────────────────────────┼─────────────────────────────────────────────────────────────┤
│ 4  │ Xung Đột Tài Nguyên Phần    │ Đối chiếu vector ngắt ngoại vi NVIC và độ ưu tiên Task OS   │
│    │ Cứng & Khóa Ngắt An Toàn    │ giữa các driver MCAL, bảo đảm không bị deadlock hay priority│
│    │                             │ inversion giữa các chu kỳ ngắt truyền thông.               │
└────┴─────────────────────────────┴─────────────────────────────────────────────────────────────┘
```

Áp dụng trọn vẹn 4 chốt chặn này giúp kỹ sư biến các file cấu hình ARXML trừu tượng thành một hệ thống nhúng thời gian thực vững chắc, bảo đảm an toàn chức năng tuyệt đối trên xe hơi thực tế!
*(Lưu ý: Tên trường `.Arc_EOL` và macro `PDUR_ZERO_COST_OPERATION` ở bảng trên là quy ước riêng của stack ArcCore / `parai/as`; ở các stack thương mại như Vector/EB, kết thúc mảng thường kiểm tra bằng hằng số kích thước `*_SIZE` / `*_NUM_OF_*`.)*

---

## 4. Chu Trình Khởi Động & Vòng Đời Tích Hợp ECU (ECU Integration & Lifecycle)


**Chu Trình Khởi Động & Vòng Đời** *(khái quát chuẩn AUTOSAR — trong `as`, `BswM` chưa cài đặt và `StartOS` nằm trong `EcuM_Init`, xem chi tiết luồng code thật ngay phía dưới)*:
```text
  [Bật Nguồn] ──► [STARTUP_ONE] ──► (StartOS -> Task_Startup) ──► [STARTUP_TWO]
                                                                       │
                                              BswM -> ECU_STATE_RUN    ▼
  [Tắt / Reset] ◄── (EcuM_Shutdown) ◄── [SHUTDOWN_PHASE] ◄── (Key-Off) [RUN_MODE]
```

### NÂNG CAO
> [!IMPORTANT]
> **Phân Định Thực Tế Codebase `as` vs Chuẩn Công Nghiệp:**
> - Trong codebase `as` ([`EcuM.c: L248`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L248)), hàm `StartOS(appMode)` **được gọi ngay bên trong `EcuM_Init()`** (không phải gọi sau `EcuM_Init()` trong `main()`).
> - Quá trình khởi tạo driver theo từng pha được tách ra các Callout trong [`EcuM_Callout_Stubs.c`](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L203-L461) (`DriverInitZero`, `DriverInitOne`, `DriverInitTwo`, `DriverInitThree`) dùng cấu hình [`EcuMConfig`](../../as/com/as.application/common/config/EcuM_PBcfg.c#L71-L156).
> - Module `BswM` trong dự án ([`BswM.c: L1-L22`](../../as/com/as.infrastructure/system/BswM/BswM.c#L1-L22)) hiện là tệp khung trống; vai trò điều phối chuyển pha khởi động BSW/Com được giao trực tiếp cho `TASK(SchM_Startup)` ([`SchM.c: L410-L488`](../../as/com/as.infrastructure/system/SchM/SchM.c#L410-L488)).

**Trích dẫn nguyên văn mã nguồn khởi động thực tế (`main.c` & `EcuM.c`):**
Tại [`as/release/ascore/app/main.c: L65-L71`](../../as/release/ascore/app/main.c#L65-L71):
```c
int main(int argc,char* argv[])
{
	ASENVINIT(argc,argv);
	EcuM_Init();
	while(1);
	return 0;
}
```

Tại [`as/com/as.infrastructure/system/EcuM/EcuM.c: L175-L197`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L175-L197) và [`L247-L249`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L247-L249):
```c
void EcuM_Init(void) {
	Std_ReturnType status;
	AppModeType appMode;

	set_current_state(ECUM_STATE_STARTUP_ONE);

	// Initialize drivers that are needed to determine PostBuild configuration
	EcuM_AL_DriverInitZero();

	// Initialize the OS
	InitOS();

	// Setup interrupts
	Os_IsrInit();

	// Determine PostBuild configuration
	EcuM_World.config = EcuM_DeterminePbConfiguration();

	// TODO: Check consistency of PB configuration

	// Initialize drivers needed before the OS-starts
	EcuM_AL_DriverInitOne(EcuM_World.config);
```
```c
	KSM_INIT();
	StartOS(appMode); /** @req EcuM2141 */
}
```

#### Chu Trình Thực Thi Function-Call-Function Khởi Động ECU (Startup Call & Return Chain)

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│  TỔNG QUAN ZOOM-OUT: KHỞI ĐỘNG ECU TỪ BẬT NGUỒN (POWER-ON) -> reset_handler -> main -> APP_RUN   │
├──────────────────────────────────┬───────────────────────────────────────────────────────────────┤
│ CONTEXT / TASK                   │ FLOW TỔNG QUAN & CHUYỂN ĐỔI TRẠNG THÁI                        │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ HW Reset: __vector_table         │ Power-On -> CPU đọc 0x00000000 (MSP = knl_system_stack_top)   │
│   [startup.S: L47-L353]          │   ├─► Đọc 0x00000400 (reset_handler) & đặt SP                 │
│                                  │   ├─► Copy .data (+ .ramtext) từ Flash (__etext) lên RAM      │
│                                  │   └─► Xóa trắng .bss về 0 -> `bl main`                        │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ Pre-OS: main() -> EcuM_Init()    │ main() -> EcuM_Init() (ECUM_STATE_STARTUP_ONE)                │
│   [Startup I — EcuM.c: L175-249] │   ├─► EcuM_AL_DriverInitZero() (SHELL_Init, Det_Init/Start)   │
│                                  │   ├─► InitOS()/Os_IsrInit() [WEAK rỗng] -> DeterminePb()    │
│                                  │   ├─► EcuM_AL_DriverInitOne() (Mcu/Dem_PreInit/Port/Gpt/Wdg)  │
│                                  │   └─► KSM_INIT() -> StartOS(appMode) (không quay lại main())  │
├──────────────────────────────────┼───────────────────────────────────────────────────────────────┤
│ TASK(SchM_Startup) (Autostart)   │ SchM_StartupHook() -> EcuM_StartupTwo() (STARTUP_TWO)         │
│   [Startup II — SchM.c: L410-488]│   ├─► SchM_Init() -> EcuM_AL_DriverInitTwo() (Fls/NvM/Can/Com)│
│                                  │   ├─► Polling NvM_ReadAll(): Schedule() + SchM_RunMemory()    │
│                                  │   ├─► EcuM_AL_DriverInitThree() (Dem_Init, ComM_Init)         │
│                                  │   ├─► EcuM_enter_run_mode() -> ECUM_STATE_APP_RUN             │
│                                  │   └─► SetRelAlarm(Alarm_BswService) + CAN/COM Online -> Exit ✔│
└──────────────────────────────────┴───────────────────────────────────────────────────────────────┘
```

Dưới đây là chuỗi gọi hàm *Function-Call-Function* hoàn chỉnh hai chiều (Chiều gọi `──► Gọi:` và Chiều hoàn tất `◄── Trả về (Return):`) từ lúc vi điều khiển vừa được cấp nguồn (**Power-On Reset**) qua bảng vector ngắt, `reset_handler`, `main()` đến khi toàn bộ mạng CAN và Task định kỳ BSW đi vào vận hành (`ECUM_STATE_APP_RUN`), được đối chiếu chi tiết theo từng Target Build:

> 📁 **File tham chiếu trong luồng:** [`startup.S`](../../as/com/as.infrastructure/system/kernel/askar/portable/cortex-m/startup.S) | [`linker-app.lds`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds) | [`linker.lds`](../../as/com/as.application/board.lm3s6965evb/script/linker.lds) | [`stm32f107vc.map`](../../as/build/nt/stm32f107vc/ascore/stm32f107vc.map) | [`lm3s6965evb.map`](../../as/build/nt/lm3s6965evb/ascore/lm3s6965evb.map) | [`main.c`](../../as/release/ascore/app/main.c) | [`EcuM.c`](../../as/com/as.infrastructure/system/EcuM/EcuM.c) | [`EcuM_Callout_Stubs.c`](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c) | [`EcuM_PBcfg.c`](../../as/com/as.application/common/config/EcuM_PBcfg.c) | [`EcuM_Main.c`](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c) | [`SchM.c`](../../as/com/as.infrastructure/system/SchM/SchM.c)

```text
┌────────────────────────────────────────────────────────────────────────────────────────────────┐
│  🚀 CHUỖI GỌI HÀM KHỞI ĐỘNG ECU: TỪ POWER-ON RESET ĐẾN TRẠNG THÁI VẬN HÀNH APP_RUN            │
│  [TARGET A: BOARD="lm3s6965evb" (QEMU Cortex-M3) | TARGET B: BOARD="stm32f107vc" (Silicon M3)]│
└────────────────────────────────────────────────────────────────────────────────────────────────┘

==================================================================================================
  GIAI ĐOẠN 0: POWER-ON RESET — PHẦN CỨNG CORTEX-M3 & STARTUP ASSEMBLY (startup.S)
==================================================================================================

─── [CONTEXT: Hardware Reset -> __vector_table -> reset_handler (startup.S: L47-L353)] ───────────

0. [TẦNG PHẦN CỨNG & KHỞI ĐỘNG MỨC ASSEMBLY: startup.S]
   a) Phần cứng CPU ARM Cortex-M3 nhận tín hiệu Power-On Reset (0x00000000):
      - Nhiệm vụ: Khi vừa có điện ổn định (POR/PDR), lõi CPU tự động đọc 2 từ 32-bit đầu tiên tại
        section `.isr_vector` (`__vector_table`, startup.S:L47-L64, kích thước `0x400` bytes):
        * Word 0 (`0x00000000`): `.word     knl_system_stack_top` -> nạp vào thanh ghi `MSP`
          (Main Stack Pointer).
        * Word 1 (`0x00000004`): `.word     reset_handler` -> nạp vào thanh ghi `PC`
          (Program Counter, bật bit Thumb LSB).
        * Các vector OS cốt lõi gắn sẵn ngay trong Flash: `knl_start_dispatch` (SVCall, #11),
          `knl_dispatch_entry` (PendSV, #14), `knl_system_tick` (SysTick, #15), và
          `knl_isr_process` (IRQ ngoài #16–#255).
      *(Chế độ Dual-Binary Production: Bootloader chạy trước ở `0x00000000`, kiểm tra xong mới
      nhảy sang `application_main` ở `0x00010401`; chế độ Standalone bên dưới boot thẳng vào App.)*
      ──► Phần cứng nhảy vào: `reset_handler` (startup.S:L320-L353, đặt tại địa chỉ `0x00000400`).
         │
         ▼
   b) `reset_handler` (startup.S:L320-L353) — Dựng môi trường C tối thiểu (chỉ ~72 bytes mã máy):
      - Bước 1 (`L321`): `ldr  sp, =knl_system_stack_top` (khởi tạo lại con trỏ ngăn xếp `SP`).
      - Bước 2 (`L323-L337` — `LoopCopyDataInit` / `CopyDataInit`):
        * Đọc từ địa chỉ nguồn trên Flash (`ldr  r5, =__etext`) chép từng word 4-byte vào SRAM
          từ `r0` (`__data_start__`) đến `r3` (`__data_end__`).
        * Bao gồm toàn bộ biến toàn cục khởi tạo sẵn (`.data`) VÀ các hàm `.ramtext` (như
          `Fls_LL_ErasePage_RAM` trên `stm32f107vc`).
      - Bước 3 (`L338-L348` — `LoopFillZerobss` / `FillZerobss`):
        * Ghi số `0` từng word 4-byte vào toàn bộ vùng SRAM từ `__bss_start__` đến `__bss_end__`
          để mọi biến toàn cục/static chưa khởi tạo đều chắc chắn bằng `0`.
   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU (lm3s6965evb)     │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Địa chỉ thực trong `lm3s6965evb.map`:      │ • Địa chỉ thực trong `stm32f107vc.map`:      │
   │   - `reset_handler`:        `0x00000400`     │   - `reset_handler`:        `0x00000400`     │
   │   - `__etext` (nguồn Flash):`0x00018974`     │   - `__etext` (nguồn Flash):`0x00012094`     │
   │   - `.data` trên RAM:       `0x20000000`..   │   - `.data` trên RAM:       `0x20000000`..   │
   │                             `0x200001cc`     │     `0x200002fc` (gồm `.ramtext` `0x20000264`│
   │   - `.bss` trên RAM:        `0x200001cc`..   │     chứa `Fls_LL_ErasePage_RAM`, `0x98` B)   │
   │                             `0x20009ed4`     │   - `.bss` trên RAM:        `0x200002fc`..   │
   │   - `knl_system_stack_top`: `0x2000a2e0`     │                             `0x20007f18`     │
   │                                              │   - `knl_system_stack_top`: `0x20008320`     │
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘
      - Bước 4 (`L350`): Chuyển sang mã C (không bao giờ quay lại; sau `bl main` là bẫy `b .` ở `L351`):
      ──► Gọi: `bl  main` (startup.S:L350 -> main.c:L65-L71)
         │
         ▼

==================================================================================================
  GIAI ĐOẠN 1: STARTUP I — KHỞI TẠO PHẦN CỨNG LÕI & BẬT HỆ ĐIỀU HÀNH (Pre-OS Context)
==================================================================================================

─── [CONTEXT: Pre-OS Boot — main() -> EcuM_Init() (main.c: L65-L71, EcuM.c: L175-L249)] ───

1. [TẦNG 0 / C ENTRY POINT: main.c]
   a) main(int argc, char *argv[]) (main.c:L65-L71):
      - Nhiệm vụ: Khởi tạo biến môi trường mô phỏng `ASENVINIT(argc,argv);` rồi chuyển giao quyền điều khiển khởi động ECU.
      ──► Gọi: `EcuM_Init();` (EcuM.c:L175-L249)
         │
         ▼
2. [TẦNG BSW SYSTEM SERVICES: EcuM.c & EcuM_Callout_Stubs.c]
   a) EcuM_Init() (EcuM.c:L175-L249):
      *(Lưu ý: Vì sao `EcuM_Init` chạy TRƯỚC `Mcu_Init`? Lúc vừa Reset, chip MCU đã tự sống bằng
      xung nội mặc định nên CPU chạy được `reset_handler`, `main` và `EcuM_Init`. `EcuM_Init` chỉ
      đóng vai trò **bộ điều phối** — đặt trạng thái và lấy con trỏ cấu hình `EcuMConfig` trước,
      rồi mới gọi `Mcu_Init` bên trong `EcuM_AL_DriverInitOne` để chuyển sang thạch anh ngoài và
      khóa PLL lên tốc độ cao.)*
      - Đặt trạng thái hệ thống: `set_current_state(ECUM_STATE_STARTUP_ONE);` (EcuM.c:L179)
      ──► Gọi: `EcuM_AL_DriverInitZero();` (EcuM_Callout_Stubs.c:L203-L213)
          ──► Gọi: `SHELL_Init();` (nếu bật `USE_SHELL`, EcuM_Callout_Stubs.c:L207)
              - Vai trò: [Tiện ích debug `as`] Khởi tạo dòng lệnh UART/Console để gõ lệnh kiểm thử.
          ◄── Trả về (Return): `void`
          ──► Gọi: `Det_Init();` (EcuM_Callout_Stubs.c:L210)
              - Vai trò: [BSW Services — `DET`] Dựng bộ ghi lỗi phát triển để bắt các lỗi tham số/trạng thái từ mọi driver khởi tạo sau đó.
          ◄── Trả về (Return): `void`
          ──► Gọi: `Det_Start();` (EcuM_Callout_Stubs.c:L211)
              - Vai trò: [BSW Services — `DET`] Kích hoạt trạng thái sẵn sàng nhận báo lỗi của `DET`.
          ◄── Trả về (Return): `void`
        ◄── Trả về (Return): `void` (thoát `EcuM_AL_DriverInitZero` về `EcuM_Init`).
      ──► Gọi: `InitOS();` (EcuM.c:L185 -> định nghĩa tại EcuM.c:L121)
          - Nhiệm vụ: **Trên `stm32f107vc` và `lm3s6965evb`, đây là hàm `DECLARE_WEAK` rỗng**
            (`DECLARE_WEAK void InitOS(void){}` — kiểm chứng trong `.map`: cả 2 target đều link về
            `EcuM.o`, trên STM32 chỉ `0x2` bytes tức 1 lệnh trả về ngay). Điểm móc này chỉ dùng khi
            platform cần khởi tạo riêng trước `StartOS` (ví dụ `asrproc.c:L181` cho RPmsg/Linux).
            **Khởi tạo cấu trúc nhân OSEK `askar` thực sự diễn ra bên trong `StartOS(appMode)`.**
        ◄── Trả về (Return): return; (void)
      ──► Gọi: `Os_IsrInit();` (EcuM.c:L188 -> định nghĩa tại EcuM.c:L122)
          - Nhiệm vụ: **Cũng là hàm `DECLARE_WEAK` rỗng** trên cả `stm32f107vc` và `lm3s6965evb`
            (link về `EcuM.o`). Lý do: trên Cortex-M3, bảng vector ngắt phần cứng (`.isr_vector`)
            đã nằm cố định ở Flash `0x00000000` từ lúc nạp qua `startup.S`, không cần nạp lại ở đây.
        ◄── Trả về (Return): return; (void)
      ──► Gọi: `EcuM_World.config = EcuM_DeterminePbConfiguration();` (EcuM.c:L191 -> EcuM_Callout_Stubs.c:L190-L193)
          - Nhiệm vụ: Chọn bộ cấu hình Post-Build (`EcuMConfig`) để truyền xuống toàn bộ pha khởi tạo
            driver (`DriverInitOne`, `DriverInitTwo`, `DriverInitThree`).
        ◄── Trả về (Return): Trả con trỏ `&EcuMConfig` (EcuM_PBcfg.c:L71-L156).
      ──► Gọi: `EcuM_AL_DriverInitOne(EcuM_World.config);` (EcuM.c:L196 -> EcuM_Callout_Stubs.c:L220-L302)
         │
         ▼
3. [TẦNG MCAL HARDWARE INIT: DriverInitOne — PHÂN NHÁNH THEO TARGET BUILD]
   a) Bên trong `EcuM_AL_DriverInitOne(const EcuM_ConfigType *ConfigPtr)` (EcuM_Callout_Stubs.c:L220-L265):
      ──► Gọi: `Mcu_Init(ConfigPtr->McuConfig);` (L229)
          - Vai trò: [MCAL — `Mcu`] Lưu cấu hình clock/chip và bật cờ `initRun` (chưa đụng thanh ghi PLL).
      ◄── Trả về (Return): `void`
      ──► Gọi: `(void) Mcu_InitClock(ConfigPtr->McuConfig->McuDefaultClockSettings);` (L233)
          - Vai trò: [MCAL — `Mcu`] Bật thạch anh ngoài (HSE), cấu hình hệ số chia/PLL và cấp clock cho ngoại vi.
      ◄── Trả về (Return): `Std_ReturnType` (bị ép bỏ qua bằng `(void)`).
      ──► Polling: `while (Mcu_GetPllStatus() != MCU_PLL_LOCKED)` (L236)
          - Vai trò: [MCAL — `Mcu`] Chờ mạch khóa pha PLL ổn định trước khi chuyển CPU sang chạy tốc độ cao.
      ──► Gọi: `Mcu_DistributePllClock();` (L240)
          - Vai trò: [MCAL — `Mcu`] Chuyển xung hệ thống (SYSCLK) chính thức sang nguồn PLL đã khóa.
      ──► Gọi: `NO_DRIVER(Dem_PreInit());` (nếu bật `USE_DEM`, L245)
          - Vai trò: [BSW Services — `DEM`] Dọn bộ đệm RAM tạm để sẵn sàng bắt lỗi phát sinh sớm trước OS.
      ◄── Trả về (Return): `void`
      ──► Gọi: `Port_Init(ConfigPtr->PortConfig);` (nếu bật `USE_PORT`, L250)
          - Vai trò: [MCAL — `Port`] Cấu hình hướng In/Out, mức mặc định và chức năng thay thế (CAN/UART/GPIO) cho toàn bộ chân chip.
      ◄── Trả về (Return): `void`
      ──► Gọi: `Gpt_Init(ConfigPtr->GptConfig);` (nếu bật `USE_GPT`, L255)
          - Vai trò: [MCAL — `Gpt`] Khởi tạo bộ định thời phần cứng (General Purpose Timer) dùng cho đo thời gian/ngắt chu kỳ.
      ◄── Trả về (Return): `void`
      ──► Gọi: `Wdg_Init(ConfigPtr->WdgConfig);` (nếu bật `USE_WDG`, L260)
          - Vai trò: [MCAL — `Wdg`] Khởi tạo bộ giám sát Watchdog phần cứng (chống treo MCU).
      ◄── Trả về (Return): `void`
   ┌──────────────────────────────────────────────┬──────────────────────────────────────────────┐
   │ 💻 TARGET A: MÔ PHỎNG QEMU (lm3s6965evb)     │ 🔌 TARGET B: SILICON THẬT (stm32f107vc)      │
   ├──────────────────────────────────────────────┼──────────────────────────────────────────────┤
   │ • Mcu_InitClock cấu hình clock ảo/SysTick    │ • Khởi tạo bộ dao động thạch anh HSE 25MHz & │
   │   qua Stellaris driverlib trên QEMU.         │   khóa vòng pha PLL lên 72MHz (`STM32F107`). │
   │ • Port/Fls không bật trong `MODULES` mặc định│ • Port_Init cấu hình MUX chân CAN1/GPIO LED. │
   │   của `board.lm3s6965evb/SConscript: L20-L26`.│ • Watchdog phần cứng chưa bật nếu thiếu `WDG`.│
   └──────────────────────────────────────────────┴──────────────────────────────────────────────┘
      ◄── Trả về (Return): return; (void) (Thoát `DriverInitOne` về `EcuM_Init()`).

   b) Chốt cấu hình Pre-OS & Khởi động OSEK Kernel trong `EcuM_Init()` (EcuM.c:L199-L249):
      - Đọc `Mcu_GetResetReason()`, thiết lập `EcuM_SelectShutdownTarget` và `EcuM_SelectApplicationMode`, gọi `KSM_INIT()`.
      ──► Gọi: `StartOS(appMode);` (EcuM.c:L248)
        (Chi tiết bên trong `StartOS` → `Os_TaskInit` → `ActivateTask` → `PendSV` nhảy vào `TaskMainSchM_Startup`, xem Mục 2.2 tại `02_AUTOSAR_OS_And_MCAL_Deep_Dive.md`. Hàm này **không bao giờ quay lại** `main.c`).

==================================================================================================
  GIAI ĐOẠN 2: STARTUP II — KHỞI TẠO STACK BSW, NVRAM & KÍCH HOẠT MẠNG (Post-OS Task Context)
==================================================================================================

─── [CONTEXT: TASK(SchM_Startup) — Autostart Post-OS Context (SchM.c: L410-L488)] ───

4. [TẦNG BSW SCHEDULER: TASK(SchM_Startup)]
   a) OSEK OS tự động kích hoạt (Autostart) `TASK(SchM_Startup)` (SchM.c:L410-L488):
      - Gọi `SchM_StartupHook();` (SchM.c:L418).
      ──► Gọi: `EcuM_StartupTwo();` (SchM.c:L429 -> EcuM.c:L253-L333)
         │
         ▼
   b) Bên trong `EcuM_StartupTwo()` (EcuM.c:L264-L332):
      - Chuyển trạng thái: `set_current_state(ECUM_STATE_STARTUP_TWO);` (EcuM.c:L264).
      - Gọi `SchM_Init();` (EcuM.c:L271).
      ──► Gọi: `EcuM_AL_DriverInitTwo(EcuM_World.config);` (EcuM_Callout_Stubs.c:L315-L439)
          - Nhiệm vụ: Tuần tự khởi tạo Memory Stack & Com/Diag Stack:
          ──► Gọi: `NO_DRIVER(Fls_Init(ConfigPtr->FlashConfig));` (EcuM_Callout_Stubs.c:L333-L349)
              - Vai trò: [MCAL — `Fls`] Lưu cấu hình Flash, đặt `MEMIF_IDLE` và khóa cứng bộ điều khiển Flash (`FLASH_Lock`).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(Fee_Init());`
              - Vai trò: [ECU Abst — `Fee`] Khởi tạo tầng giả lập EEPROM trên Flash, đặt cờ `FEE_STARTUP_REQUESTED` để quét header nền.
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(NvM_Init());`
              - Vai trò: [BSW Services — `NvM`] Dọn hàng đợi `nvmQueue` và trạng thái các block NVRAM về sẵn sàng nhận lệnh.
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(NvM_ReadAll());`
              - Vai trò: [BSW Services — `NvM`] Xếp yêu cầu nạp toàn bộ cấu hình & lịch sử DTC từ Flash lên RAM Mirror.
          ◄── Trả về (Return): `void` (xếp job đọc Flash vào hàng đợi chạy nền).
          ──► Gọi: `Can_Init(ConfigPtr->CanConfig);` (EcuM_Callout_Stubs.c:L368-L382)
              - Vai trò: [MCAL — `Can`] Cài ngắt CAN, cấu hình baudrate/filter phần cứng và ánh xạ HTH (vẫn giữ controller ở `STOPPED`).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(CanIf_Init(ConfigPtr->CanIfConfig));`
              - Vai trò: [ECU Abst — `CanIf`] Nạp bảng định tuyến `CanIf_Config`, khởi tạo hàng đợi FIFO và đặt các kênh về `OFFLINE`.
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(CanTp_Init());`
              - Vai trò: [BSW ComStack — `CanTp`] Khởi tạo tầng vận chuyển phân mảnh gói tin dài ISO 15765-2 (SF/FF/FC/CF).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(CanSM_Init(ConfigPtr->CanSMConfig));`
              - Vai trò: [BSW Services — `CanSM`] Khởi tạo máy trạng thái quản lý kênh CAN và cơ chế phục hồi Bus-Off.
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(PduR_Init(ConfigPtr->PduRConfig));` (EcuM_Callout_Stubs.c:L395-L415)
              - Vai trò: [BSW Services — `PduR`] Nạp bảng định tuyến PDU trung tâm giữa `CanIf`/`CanTp` với `Com`/`Dcm`.
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(CanNm_Init(ConfigPtr->CanNmConfig));`
              - Vai trò: [BSW Services — `CanNm`] Khởi tạo quản lý mạng CAN trực tiếp (phối hợp ngủ/thức mạng giữa các ECU).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(Nm_Init(ConfigPtr->NmConfig));`
              - Vai trò: [BSW Services — `Nm`] Khởi tạo lớp giao diện chung trừu tượng hóa các loại quản lý mạng (CAN/LIN/Eth).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(Com_Init(ConfigPtr->ComConfig));`
              - Vai trò: [BSW Services — `Com`] Nạp bảng I-PDU/Signal, gán giá trị khởi tạo vào đệm RAM truyền nhận (chưa mở gửi).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(Xcp_Init(&XcpConfig));` (EcuM_Callout_Stubs.c:L420-L424)
              - Vai trò: [BSW Services — `Xcp`] Khởi tạo giao thức đo đạc & hiệu chuẩn tham số thời gian thực (CANape/INCA).
          ◄── Trả về (Return): `void`
          ──► Gọi: `NO_DRIVER(Dcm_Init());`
              - Vai trò: [BSW Diag — `Dcm`] Khởi tạo bộ xử lý chẩn đoán UDS (session mặc định, buffer Rx/Tx, bảng dịch vụ SID).
          ◄── Trả về (Return): `void`
        ◄── Trả về (Return): `void` (thoát `EcuM_AL_DriverInitTwo` về `EcuM_StartupTwo`).
      ──► Gọi: `Rte_Start();` (nếu bật `USE_RTE`, EcuM.c:L299)
          - Vai trò: [Tầng RTE] Khởi chạy lớp keo nối giao tiếp giữa SWC và BSW (trong `as` là `DECLARE_WEAK` trả `E_OK`).
      ◄── Trả về (Return): `Std_ReturnType`
      - Nếu bật `USE_NVM`, chạy vòng polling chờ `NvM_ReadAll()` nạp xong dữ liệu Flash vào RAM Mirror (EcuM.c:L307-L323):
          ──► Gọi: `Schedule();`
          ◄── Trả về (Return): `StatusType` (nhường CPU cho Task nền).
          ──► Gọi: `SchM_RunMemory();`
          ◄── Trả về (Return): `void` (gọi một nhịp `NvM`/`Fee`/`Fls` xử lý đọc Flash).
          ──► Gọi: `NvM_GetErrorStatus(0, &readAllResult);`
          ◄── Trả về (Return): `E_OK` (thoát vòng polling khi `readAllResult` hết `NVM_REQ_PENDING`).
      ──► Gọi: `EcuM_AL_DriverInitThree(EcuM_World.config);` (EcuM_Callout_Stubs.c:L447-L461)
          ──► Gọi: `Dem_Init();` (khôi phục DTC/FreezeFrame sau khi NvM_ReadAll xong)
              - Vai trò: [BSW Diag — `DEM`] Chép dữ liệu lịch sử DTC/FreezeFrame/Aging từ NvM Mirror lên bảng RAM vận hành.
          ◄── Trả về (Return): `void`
          ──► Gọi: `ComM_Init(ConfigPtr->ComMConfig);`
              - Vai trò: [BSW Services — `ComM`] Khởi tạo bộ điều phối chế độ truyền thông (NO_COM / SILENT_COM / FULL_COM).
          ◄── Trả về (Return): `void`
        ◄── Trả về (Return): `void` (thoát `EcuM_AL_DriverInitThree` về `EcuM_StartupTwo`).
      ──► Gọi: `EcuM_enter_run_mode();` (EcuM_Main.c:L202-L233)
          - Nhiệm vụ: Đặt `set_current_state(ECUM_STATE_APP_RUN);`
          ──► Gọi: `EcuM_OnEnterRun();`
          ◄── Trả về (Return): `void`
        ◄── Trả về (Return): `void` (thoát `EcuM_StartupTwo` về lại `TASK(SchM_Startup)` tại SchM.c:L429).

   c) Kích hoạt chu kỳ BSW & Mở thông mạng CAN trong `TASK(SchM_Startup)` (SchM.c:L433-L488):
      ──► Gọi: `SetRelAlarm(ALARM_ID_Alarm_BswService, 10, SCHM_MAIN_ALARM_CYCLE);` (SchM.c:L433)
          - Nhiệm vụ: Bật Alarm định kỳ cho toàn bộ BSW MainFunctions.
      ◄── Trả về (Return): `StatusType` (`E_OK`).
      ──► Gọi: `EcuM_RequestRUN(ECUM_USER_User_1);` (SchM.c:L436)
      ◄── Trả về (Return): `Std_ReturnType` (`E_OK`).
      ──► Gọi: `Com_IpduGroupStart(COM_DEFAULT_IPDU_GROUP,True);` (SchM.c:L441)
      ◄── Trả về (Return): `void`
      ──► Gọi: `CanSM_RequestComMode(i,COMM_FULL_COMMUNICATION);` (SchM.c:L462) (hoặc `CanIf_SetControllerMode` + `CanIf_SetPduMode` tại SchM.c:L468-L469).
      ◄── Trả về (Return): `Std_ReturnType` (`E_OK`).
      ◄── Trả về / Kết thúc Task: `OsTerminateTask(SchM_Startup);` (SchM.c:L485) — giải phóng Task Startup, chuyển hệ thống sang vòng lặp vận hành chu kỳ qua `TASK(SchM_BswService)` và `TASK(TaskApp)`.
```

💀 **Critical Bug**: Nếu `NvM_ReadAll()` bị kẹt vượt quá `EcuMNvramReadAllTimeout`, vòng polling trong [`EcuM.c: L307-L323`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L307-L323) sẽ hết timeout và tiếp tục `EcuM_AL_DriverInitThree()`, dẫn đến `Dem_Init()` khởi tạo trên dữ liệu DTC chưa được khôi phục đầy đủ từ Flash.

#### 💡 Tổng Hợp Bản Chất Chu Trình Khởi Động ECU (`EcuM_Init` $\rightarrow$ `StartOS` $\rightarrow$ `EcuM_StartupTwo` $\rightarrow$ `APP_RUN`)

> **🎯 Một câu chốt bản chất:** Để ECU vừa bật nguồn thật nhanh vừa đảm bảo các module như `DEM` chỉ khởi tạo sau khi đã đọc xong dữ liệu từ Flash, `EcuM` **chia quá trình khởi động làm 2 pha: pha Pre-OS bật xung nhịp, chân I/O và `StartOS()`, còn pha Post-OS mới chạy `NvM_ReadAll()` trên nền Task** trước khi chuyển sang trạng thái `ECUM_STATE_APP_RUN`.

| Trục Bản Chất | Nội Dung Cốt Lõi |
|---|---|
| **1. Nguyên nhân chủ đạo** | • **Phụ thuộc RTOS & NVRAM (chủ đạo):** `NvM_ReadAll()` cần OS Task chạy nền mới đọc được Flash và `Dem_Init()` phải chờ nó xong $\Rightarrow$ không thể khởi tạo hết trước OS, mà phải tách `DriverInitThree` sang pha Post-OS sau vòng chờ `NvM_ReadAll()`.<br>• **Yêu cầu thời gian boot:** Cần đưa MCU vào `StartOS()` sớm nhất có thể $\Rightarrow$ pha Pre-OS chỉ dựng phần cứng nền tảng (`Mcu`, `Port`, `Gpt`, `Wdg`) rồi trao CPU cho OS ngay. |
| **2. Cách các chặng giải quyết** | • **Chặng 1 — Startup I Pre-OS (`EcuM_Init` $\rightarrow$ `StartOS`):** `DriverInitZero` và `DriverInitOne` chỉ dựng phần cứng nền tảng (`Mcu`, `Det`, `Dem_PreInit`, `Port`, `Gpt`, `Wdg`); `InitOS` và `Os_IsrInit` là hàm `DECLARE_WEAK` rỗng trên Cortex-M3 (`EcuM.c:L121-L122`), rồi trao quyền CPU cho `StartOS()` (nơi thực sự khởi tạo nhân `askar`, không bao giờ quay lại `main()`).<br>• **Chặng 2 — Startup II Post-OS (`TASK(SchM_Startup)`):** Gọi `EcuM_StartupTwo()`, chạy `DriverInitTwo` và vòng chờ `NvM_ReadAll()` tại [`EcuM.c: L307-L323`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L307-L323) xong mới chạy `DriverInitThree` (`Dem_Init()`, `ComM_Init()`).<br>• **Chặng 3 — Chuyển sang `APP_RUN`:** `EcuM_enter_run_mode()` xác nhận `ECUM_STATE_APP_RUN`, bật `SetRelAlarm(Alarm_BswService)`, mở `Com_IpduGroupStart`, đưa `CanSM`/`CanIf` lên Online rồi kết thúc `SchM_Startup`. |
| **3. Lợi ích đạt được** | • **Khởi động đúng thứ tự phụ thuộc:** `Dem_Init()` luôn nhận đủ lịch sử DTC từ Flash thay vì đọc nhầm RAM rỗng.<br>• **Tối ưu thời gian boot & ổn định:** Phần cứng sống còn lên trước, các tác vụ đọc Flash nặng chạy an toàn trong môi trường RTOS đa nhiệm. |

---

### 4.1 Phân Định Khởi Tạo Ngoại Vi: Standalone Mode vs Bootloader Integration
- **Không có BIOS trên MCU:** Tầng MCAL ([`Mcu_Init`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Mcu.c#L261) / [`lm3s/Mcu_Init`](../../as/com/as.infrastructure/arch/lm3s/mcal/Mcu.c#L85), [`Port_Init`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L98), [`Can_Init`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L403) / [`SCan.c`](../../as/com/as.infrastructure/arch/common/mcal/SCan.c#L50)) chính là lớp khởi tạo phần cứng từ con số 0 trong Application.
- **Production Mode (Dual-Binary — `asboot` + `ascore`):** Flash chia 2 vùng tại [`linker-boot.lds#L8-L16`](../../as/com/as.application/board.stm32f107vc/script/linker-boot.lds#L8-L16): Bootloader tại `0x00000000` (64KB, build qua [`asboot/SConscript#L9-L35`](../../as/release/asboot/SConscript#L9-L35)) và `APPCODE` từ `0x00010000` (192KB). Theo chuẩn Cortex-M, Bootloader de-init ngoại vi, nạp `SCB->VTOR`, nạp `MSP` rồi nhảy vào `Reset_Handler` của App; riêng trong `as`, [`bl_core.c#L436-L460`](../../as/com/as.infrastructure/boot/common/bl_core.c#L436-L460) kiểm tra điều kiện nhảy rồi gọi thẳng biểu tượng `application_main` (`0x00010401`).
- **Standalone Development Mode:** `FLASH.ORIGIN` đặt tại `0x00000000` trong [`linker-app.lds#L8-L12`](../../as/com/as.application/board.stm32f107vc/script/linker-app.lds#L8-L12), cho phép nạp trực tiếp qua J-Link hoặc giả lập QEMU ([`board.lm3s6965evb/script/linker.lds#L8-L12`](../../as/com/as.application/board.lm3s6965evb/script/linker.lds#L8-L12)) mà không cần Bootloader.

### 4.2 Kiến Trúc `BswM` Chuẩn AUTOSAR & Pha Tắt Máy (`EcuM_Shutdown` / Sleep)
- **Vai trò của `BswM` (BSW Mode Manager) trong chuẩn công nghiệp:** Nếu `EcuM` quản lý vòng đời phần cứng thô (Startup / Shutdown / Sleep / Wakeup), thì `BswM` đóng vai trò **bộ phân xử luật (Rule Arbitration Engine)** ở tầng Services:
  1. **Mode Request Ports:** Nhận yêu cầu trạng thái từ `EcuM`, `ComM`, `CanSM`, `Dcm`, hoặc SWC qua RTE.
  2. **Rule Evaluation:** Kiểm tra biểu thức logic (ví dụ: *nếu `Ignition` tắt VÀ không có phiên chẩn đoán `Dcm` đang mở*).
  3. **Action Lists:** Kích hoạt chuỗi hành động đồng bộ (`Com_IpduGroupStop`, `CanSM_RequestComMode`, `NvM_WriteAll`, hoặc chuyển sang pha tắt `EcuM_GoDown` theo chuẩn AUTOSAR).
  *(Lưu ý: trong codebase `as`, [`BswM.c`](../../as/com/as.infrastructure/system/BswM/BswM.c#L1-L22) hiện chỉ là file khung trống, và các API `EcuM_GoHalt` / `EcuM_GoDown` chưa có mặt mà thay bằng máy trạng thái nội bộ [`enter_go_sleep_mode` (`EcuM_Main.c#L243-L254`)](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c#L243-L254) và [`enter_go_off_one_mode` (`EcuM_Main.c#L355-L368`)](../../as/com/as.infrastructure/system/EcuM/EcuM_Main.c#L355-L368).)*
- **Pha Tắt Máy & Ngủ Trong `EcuM` (`EcuM_Shutdown`):** Khi toàn bộ `RUN` / `POST_RUN` request đã giải phóng và `NvM_WriteAll()` hoàn tất ở pha GoOffOne, hệ thống gọi [`EcuM_Shutdown` (`EcuM.c:L337-L355`)](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L337-L355) để ngắt nguồn hoặc reset MCU:
  ```c
  void EcuM_Shutdown(void) {
  	set_current_state(ECUM_STATE_GO_OFF_TWO);

  	// Let the last drivers do a nice shutdown
  	EcuM_OnGoOffTwo();

  	if (EcuM_World.shutdown_target == ECUM_STATE_OFF) {
  		EcuM_AL_SwitchOff();
  	} else {
  #if (MCU_PERFORM_RESET_API == STD_ON)
  		Mcu_PerformReset();
  #else
  		for(;;)
  		{
  			;
  		}
  #endif
  	}
  }
  ```

---

## 5. Cơ Chế & Kiến Trúc Khởi Tạo Driver Trong AUTOSAR (Từ Khuôn Mẫu Chung Đến Ví Dụ Thực Tế)

### 5.1 Câu Trả Lời Ngắn: Các Driver Có Một Cách Khởi Tạo Chung Không?

**Có một khuôn mẫu cốt lõi chung**, nhưng **không phải driver nào cũng có chữ ký hàm giống hệt nhau 100%**.

- **Điểm chung (90% giống nhau):** Mọi driver/module trong AUTOSAR đều tách **mã logic tĩnh (`<Mod>.c`)** khỏi **dữ liệu cấu hình (`<Mod>_Cfg.c` / `<Mod>_PBcfg.c`)**, và đi qua đúng khung 4 bước: *Kiểm tra đầu vào (`DET`) → Lưu cấu hình vào biến trạng thái toàn cục → Thiết lập RAM nội bộ / thanh ghi phần cứng → Đổi cờ trạng thái sang sẵn sàng*.
- **Điểm khác nhau (4 kiểu biến thể thực tế):** Tùy thuộc vào việc module đó có chạm thanh ghi phần cứng không, có dùng cấu hình Post-Build (`ConfigPtr`) không, và có phụ thuộc dữ liệu NVRAM sau khi bật OS hay không.

---

### 5.2 Khung 4 Bước & Cấu Trúc Dữ Liệu Khởi Tạo Chung

Trong toàn bộ dự án `as`, bảng cấu hình tổng [`EcuMConfig` (`EcuM_PBcfg.c:L71-L156`)](../../as/com/as.application/common/config/EcuM_PBcfg.c#L71-L135) gom con trỏ cấu hình của từng driver/BSW lại một chỗ rồi truyền vào `DriverInitOne`, `DriverInitTwo`, `DriverInitThree`:

```text
┌─────────────────────────────────────────────────────────────────────────┐
│               EcuMConfig (EcuM_PBcfg.c:L71-L156)                        │
│  • McuConfig  -> McuConfigData       • CanConfig    -> &Can_ConfigData  │
│  • PortConfig -> &PortConfigData     • CanIfConfig  -> &CanIf_Config    │
│  • ComConfig  -> &ComConfiguration   • PduRConfig   -> &PduR_Config     │
└────────────────────────────────────┬────────────────────────────────────┘
                                     │ truyền ConfigPtr tương ứng
                                     ▼
┌─────────────────────────────────────────────────────────────────────────┐
│              KHUNG 4 BƯỚC KHỞI TẠO CHUẨN: <Mod>_Init(ConfigPtr)         │
├─────────────────────────────────────────────────────────────────────────┤
│  Bước 1: VALIDATE (DET)     -> Chặn NULL / chặn gọi lại khi đã INIT     │
│  Bước 2: Save Config & RAM  -> Gán <Mod>_Global.config = ConfigPtr      │
│                                Xóa sạch stats / buffer / job struct     │
│  Bước 3: Hardware / SubInit -> Ghi thanh ghi ngoại vi, gắn ngắt (MCAL)  │
│                                hoặc đưa channel về STOPPED/OFFLINE (BSW)│
│  Bước 4: Ready Flag         -> Đổi trạng thái UNINIT -> READY / IDLE /  │
│                                INITIALIZED để các API khác được phép gọi│
└─────────────────────────────────────────────────────────────────────────┘
```

*(Ý nghĩa sống còn của Bước 4: Mọi API runtime như `Port_SetPinDirection`, `Fee_Read`, `CanIf_InitController` đều kiểm tra cờ này ngay dòng đầu tiên; nếu gọi trước khi Init thì lập tức báo lỗi `*_E_UNINIT` sang `DET` và thoát sớm.)*

---

### 5.3 Phân Tích 4 Kiểu Khởi Tạo Thực Tế Trong Mã Nguồn `as`

#### Kiểu 1: MCAL Driver 1 pha có nhận `ConfigPtr` (Phổ biến nhất)
> **Đối tượng áp dụng:** **Khởi tạo PHẦN CỨNG (tầng MCAL)** — các driver chạm trực tiếp thanh ghi silicon qua MMIO (`Mcu`, `Port`, `Can`, `Fls`, `Gpt`, `Wdg`, `Adc`, `Pwm`, `Spi`, `Dma`).

Nhóm này chạm trực tiếp thanh ghi vi điều khiển và **luôn** nhận con trỏ cấu hình `const <Mod>_ConfigType *` từ `EcuMConfig`. Tuy nhiên, mức độ thao tác phần cứng ngay trong hàm `*_Init` có thể khác nhau tùy bản chất từng ngoại vi:

- **Ví dụ 1A — `Mcu_Init` *(Chuẩn AUTOSAR: chỉ lưu config; clock luôn nằm ở `Mcu_InitClock`)*:**  
  Trích nguyên văn [`as/com/as.infrastructure/arch/stm32f1/mcal/Mcu.c:L261-L270`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Mcu.c#L261-L270):
  ```c
  void Mcu_Init(const Mcu_ConfigType *configPtr)
  {
    VALIDATE( ( NULL != configPtr ), MCU_INIT_SERVICE_ID, MCU_E_PARAM_CONFIG );

    memset(&Mcu_Global.stats,0,sizeof(Mcu_Global.stats));

    Irq_Enable();

    Mcu_Global.config = configPtr;
    Mcu_Global.initRun = 1;
  }
  ```
  *Vì sao chuẩn AUTOSAR luôn tách `Mcu_Init` và `Mcu_InitClock`?* Khác với `Port_Init`/`Can_Init` nạp thẳng thanh ghi ngoại vi trong `*_Init`, một ECU có thể có nhiều mức clock (`RUN` 72MHz, `LOW_POWER` 8MHz/16MHz), nên `Mcu_Init` **chỉ** lưu `configPtr` và bật `Mcu_Global.initRun` lên `1`. Bước cấu hình xung nhịp nằm ở hàm riêng `Mcu_InitClock` (`Mcu.c:L294-L307`, kiểm tra `1 == Mcu_Global.initRun`) để hệ thống có thể đổi clock khi chuyển chế độ nguồn mà không cần Init lại driver.

- **Ví dụ 1B — `Port_Init` *(Chuẩn AUTOSAR: nạp thẳng thanh ghi chân GPIO trong vòng lặp)*:**  
  Trích nguyên văn [`as/com/as.infrastructure/arch/stm32f1/mcal/Port.c:L98-L124`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Port.c#L98-L124):
  ```c
  void Port_Init(const Port_ConfigType *configType)
  {
    VALIDATE_PARAM_CONFIG(configType, PORT_INIT_ID); /** @req PORT105 */
    volatile const uint32 *gpioAddr;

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

  	// Enable remaps
  	for (int portIndex = 0; portIndex < configType->remapCount; portIndex++) {
  		GPIO_PinRemapConfig(configType->remaps[portIndex], ENABLE);
  	}

      _portState = PORT_INITIALIZED;
      _configPtr = (Port_ConfigType *)configType;
      return;
  }
  ```

- **Ví dụ 1C — `Can_Init` *(Chuẩn AUTOSAR: đầy đủ nhất — state + ngắt + controller + ánh xạ HTH)*:**  
  Trích nguyên văn [`as/com/as.infrastructure/arch/stm32f1/mcal/Can.c:L403-L466`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Can.c#L403-L466):
  ```c
  void Can_Init( const Can_ConfigType *config ) {
    Can_UnitType *canUnit;
    const Can_ControllerConfigType *canHwConfig;
    uint32 ctlrId;

    VALIDATE_NO_RV( (Can_Global.initRun == CAN_UNINIT), 0x0, CAN_E_TRANSITION );
    VALIDATE_NO_RV( (config != NULL ), 0x0, CAN_E_PARAM_POINTER );

    // Save config
    Can_Global.config = config;
    Can_Global.initRun = CAN_READY;

    for (int configId=0; configId < CAN_ARC_CTRL_CONFIG_CNT; configId++) {
      canHwConfig = GET_CONTROLLER_CONFIG(configId);
      ctlrId = canHwConfig->CanControllerId;

      // Assign the configuration channel used later..
      Can_Global.channelMap[canHwConfig->CanControllerId] = configId;
      Can_Global.configured |= (1<<ctlrId);

      canUnit = GET_PRIVATE_DATA(ctlrId);
      canUnit->state = CANIF_CS_STOPPED;

      canUnit->lock_cnt = 0;

      // Clear stats
      memset(&canUnit->stats, 0, sizeof(Can_Arc_StatisticsType));

      // Note!
      // Could install handlers depending on HW objects to trap more errors
      // in configuration
      switch( canHwConfig->CanControllerId ) {
  #ifndef STM32F10X_CL
      case CAN_CTRL_1:
          INSTALL_HANDLERS(Can_1, CAN1_SCE_IRQn, USB_LP_CAN1_RX0_IRQn, USB_HP_CAN1_TX_IRQn);	break;
  #else
      case CAN_CTRL_1:
          INSTALL_HANDLERS(Can_1, CAN1_SCE_IRQn, CAN1_RX0_IRQn, CAN1_TX_IRQn);	break;
      case CAN_CTRL_2:
          INSTALL_HANDLERS(Can_2, CAN2_SCE_IRQn, CAN2_RX0_IRQn, CAN2_TX_IRQn);	break;
  #endif
          default:
          asAssert(0);
          break;
      }

      Can_InitController(ctlrId, canHwConfig);

      // Loop through all Hoh:s and map them into the HTHMap
      const Can_HardwareObjectType* hoh;
      hoh = canHwConfig->Can_Arc_Hoh;
      hoh--;
      do
      {
        hoh++;

        if (hoh->CanObjectType == CAN_OBJECT_TYPE_TRANSMIT)
        {
          Can_Global.CanHTHMap[hoh->CanObjectId].CanControllerRef = canHwConfig->CanControllerId;
          Can_Global.CanHTHMap[hoh->CanObjectId].CanHOHRef = hoh;
        }
      } while (!hoh->Can_Arc_EOL);
    }
    return;
  }
  ```
  *Điểm đáng chú ý:* Dù đã gọi `Can_Init` xong, mỗi controller vẫn ở trạng thái **`CANIF_CS_STOPPED`** (chưa tham gia bắn khung lên bus CAN). Phải đợi tới `CanIf_SetControllerMode` / `CanSM_RequestComMode` trong `SchM_Startup` mới chuyển sang `STARTED` (Online).

- **Ví dụ 1D — `Fls_Init` *(Chuẩn AUTOSAR + cơ chế an toàn STM32F1 trong `as`: khóa phần cứng ngay từ đầu)*:**  
  Trích nguyên văn [`as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c:L234-L253`](../../as/com/as.infrastructure/arch/stm32f1/mcal/Fls.c#L234-L253):
  ```c
  void Fls_Init(const Fls_ConfigType *ConfigPtr)
  {
      VALIDATE_NO_RV(ConfigPtr != NULL, FLS_INIT_ID, FLS_E_PARAM_CONFIG);

      Fls_Global.config        = ConfigPtr;
      Fls_Global.status        = MEMIF_IDLE;
      Fls_Global.jobResultType = MEMIF_JOB_OK;
      Fls_Global.jobType       = FLS_JOB_NONE;
      Fls_Global.mode          = MEMIF_MODE_SLOW;
      Fls_Global.remainingBytes = 0;
      Fls_Global.chunkSize     = ConfigPtr->FlsMaxWriteNormalMode ? ConfigPtr->FlsMaxWriteNormalMode : 8;

      /*
       * [TUYẾN 2: HARDWARE LOCK BẢO VỆ PRE-RUN]
       * Đảm bảo phần cứng Flash FPEC bị khóa cứng ngay từ đầu.
       */
      FLASH_Lock();
      FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
  }
  ```

---

#### Kiểu 2: BSW Stack có nhận `ConfigPtr` (Không chạm thanh ghi trực tiếp)
> **Đối tượng áp dụng:** **Khởi tạo thuần PHẦN MỀM có bảng cấu hình Post-Build** (tầng ECU Abstraction / Services / ComStack) — như `CanIf`, `Com`, `PduR`, `CanSM`, `CanNm`, `Nm`, `ComM`, `Xcp`. *(Không chạm thanh ghi; chỉ lưu `ConfigPtr`, dọn RAM, dựng FIFO/buffer và đặt state ban đầu.)*

Nhóm này (`CanIf`, `Com`, `PduR`, `CanSM`, `ComM`...) không truy cập thanh ghi MCU mà chỉ quản lý state machine, bảng ánh xạ và bộ đệm RAM. Trích nguyên văn [`as/com/as.infrastructure/communication/CanIf/CanIf.c:L475-L500`](../../as/com/as.infrastructure/communication/CanIf/CanIf.c#L475-L500):

```c
void CanIf_Init(const CanIf_ConfigType *ConfigPtr)
{
  uint8 i;
  VALIDATE_NO_RV(ConfigPtr != 0, CANIF_INIT_ID, CANIF_E_PARAM_POINTER); /* Only PostBuild case supported */

  CanIf_ConfigPtr = ConfigPtr;

  for (i = 0; i < CANIF_CHANNEL_CNT; i++)
  {
    CanIf_Global.channelData[i].ControllerMode = CANIF_CS_STOPPED;
    CanIf_Global.channelData[i].PduMode = CANIF_GET_OFFLINE;
    CanIf_PreInit_InitController(i, CanIf_ConfigPtr->Arc_ChannelDefaultConfIndex[i]);
  }


  CanIf_Global.initRun = TRUE;

#if defined(USE_SHELL) && !defined(USE_SHELL_SYMTAB)
	SHELL_AddCmd(&canIfCmd);
#endif
#if (CANIF_TASK_FIFO_MODE==STD_ON)
	RB_INIT(canifRx);
	RB_INIT(canifTx);
	RB_INIT(canifTxInd);
#endif
}
```

---

#### Kiểu 3: Module không nhận `ConfigPtr` (`Init(void)`) *(cấu hình Pre-Compile / Link-Time tĩnh)*
> **Đối tượng áp dụng:** **Khởi tạo thuần PHẦN MỀM không cần truyền `ConfigPtr` từ `EcuM`** (dùng cấu hình nội bộ Pre-Compile / Link-Time cố định) — như `Fee`, `NvM`, `CanTp`, `Dcm`, `Det`.

Một số module chỉ có cấu hình **Pre-Compile / Link-Time** cố định (không cần truyền bảng Post-Build qua `EcuM`), ví dụ `Fee_Init`, `NvM_Init`, `CanTp_Init`, `Dcm_Init`. Trích nguyên văn [`as/com/as.infrastructure/memory/Fee/Fee.c:L1442-L1458`](../../as/com/as.infrastructure/memory/Fee/Fee.c#L1442-L1458):

```c
void Fee_Init(void)
{
	/* Reporting information */
	SET_FEE_STATUS(MEMIF_BUSY_INTERNAL);
	SET_FEE_JOBRESULT(MEMIF_JOB_OK);

	memset(&CurrentJob, 0 , sizeof(CurrentJob));
	memset(&AdminFls, 0 , sizeof(AdminFls));

	/* State of device */
	AdminFls.State = FEE_STARTUP_REQUESTED;
#if (FEE_POLLING_MODE == STD_OFF)
	FlsJobReady = TRUE;
#endif
	for(uint16 i = 0; i < FEE_NUM_OF_BLOCKS; i++) {
		AdminFls.GarbageCollect.TotalFeeSize += PAGE_ALIGN(Fee_Config.BlockConfig[i].BlockSize) + ADMIN_SIZE;
	}
}
```
*Vì sao thiết kế thế?*
- **Không nhận `ConfigPtr` (chỉ dùng `#define` Pre-Compile như `FEE_POLLING_MODE`, `FEE_NUM_OF_BLOCKS` và biến tĩnh `Fee_Config` Link-Time):** Khác với `CanIf`/`Com` hay phải đổi bảng CAN ID giữa các bản xe (*Post-Build*), các module như `Fee`/`NvM`/`Det` thường chỉ có **1 cấu hình cố định lúc build** — bỏ `ConfigPtr` giúp gọn code, bớt RAM lưu con trỏ và để compiler cắt luôn nhánh không dùng (`#if`). *(Chuẩn AUTOSAR R4.x thương mại thường vẫn giữ tham số `ConfigPtr` và truyền `NULL_PTR` cho đồng bộ; còn `parai/as` rút gọn thẳng thành `Init(void)`.)*
- **Không đọc Flash nhưng vẫn bắt buộc gọi `Fee_Init()`:** Nếu không gọi, RAM chỉ toàn số `0` (`MEMIF_UNINIT`). Hàm này làm 3 việc để `Fee` "mở ca": (1) đặt `MEMIF_BUSY_INTERNAL` và `FEE_STARTUP_REQUESTED` để `Fee_MainFunction` ở các nhịp OS sau biết phải đi quét header Flash; (2) dọn sạch `CurrentJob`/`AdminFls` bằng `memset`; (3) tính sẵn `TotalFeeSize` dùng lại nhiều lần.

---

#### Kiểu 4: Khởi tạo 2 pha (`PreInit` + `Init`) cho module phụ thuộc NVRAM *(Chuẩn AUTOSAR)*
> **Đối tượng áp dụng:** **Khởi tạo thuần PHẦN MỀM cần sống sớm trước OS nhưng lại phụ thuộc dữ liệu Flash/NVRAM** (điển hình là **`DEM`** — `Dem_PreInit` trước OS, `Dem_Init` sau khi `NvM_ReadAll` xong).

Các module chẩn đoán như `DEM` cần sẵn sàng bắt lỗi từ rất sớm (ngay trước khi bật OS), nhưng dữ liệu lỗi lịch sử lại nằm trong Flash và chỉ được nạp lên RAM sau khi `NvM_ReadAll` hoàn tất ở pha Post-OS. Vì vậy quá trình khởi tạo bắt buộc tách làm 2 hàm:

1. **`Dem_PreInit()`** (gọi ở `EcuM_AL_DriverInitOne`, **trước OS**) — xóa/khởi tạo bộ đệm RAM tạm (`operationCycleStateList`, `eventStatusBuffer`) để sẵn sàng nhận lỗi phát sinh sớm. Trích nguyên văn [`as/com/as.infrastructure/diagnostic/Dem/Dem.c:L2379-L2400`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2379-L2400):
   ```c
   void Dem_PreInit(void)
   {
   	/** @req DEM180 */
   	uint16 i, j;

   	EventStatusRecType *eventStatusRecPtr;
   	const Dem_EventParameterType *eventIdParamList;

   	VALIDATE_NO_RV(DEM_Config.ConfigSet != NULL, DEM_PREINIT_ID, DEM_E_CONFIG_PTR_INVALID);

   	configSet = DEM_Config.ConfigSet;

   	// Initializion of operation cycle states.
   	for (i = 0; i < DEM_OPERATION_CYCLE_ID_ENDMARK; i++) {
   		operationCycleStateList[i] = DEM_CYCLE_STATE_END;
   	}

   	// Initialize the event status buffer
   	for (i = 0; i < DEM_MAX_NUMBER_EVENT; i++) {
   		eventStatusBuffer[i].eventId = DEM_EVENT_ID_NULL;
   		eventStatusBuffer[i].eventParamRef = NULL;
   		eventStatusBuffer[i].faultDetectionCounter = 0;
   ```
2. **`Dem_Init()`** (gọi ở `EcuM_AL_DriverInitThree`, **sau khi `NvM_ReadAll` xong**) — kiểm tra trạng thái `demState` để phân biệt *thức dậy từ Sleep* (giữ nguyên RAM) hay *bật nguồn lạnh* (đồng bộ FreezeFrame/Aging từ NvM Mirror lên RAM). Trích nguyên văn [`as/com/as.infrastructure/diagnostic/Dem/Dem.c:L2459-L2480`](../../as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2459-L2480):
   ```c
   void Dem_Init(void)
   {
   	uint16 i;
   //	ChecksumType cSum;
   	boolean entryValid = FALSE;
   	const Dem_EventParameterType *eventParam;

   	if(DEM_PREINITIALIZED != demState){
   		/*
   		 * Dem_PreInit was has not been called since last time Dem_Shutdown was called.
   		 * This suggests that we are resuming from sleep. According to section 5.7 in
   		 * EcuM specification, RAM content is assumed to be still valid from the previous cycle.
   		 * Do not read from saved error log since buffers already contains this data.
   		 */
   		(void)setOperationCycleState(DEM_ACTIVE, DEM_CYCLE_STATE_START);

   	} else {

   		for(i = 0; i < DEM_MAX_NUMBER_FF_DATA_PRI_MEM; i++){
   			if( E_NOT_OK == copyNvmMirror(FreezeFrameBlockId[i], (uint8 *)&priMemFreezeFrameBuffer[i], (const uint8 *)FreezeFrameMirrorBuffer[i], sizeof(FreezeFrameRecType)) ){
   				//TODO:NVM is busy or block id is 0,report error or what?
   			}
   		}
   ```

---

### 5.4 Bảng Tổng Hợp So Sánh & Lưu Ý Chuẩn AUTOSAR vs `as`

| Kiểu Khởi Tạo | Chữ Ký Hàm | Pha Gọi Trong `EcuM` | Ví Dụ Thực Tế Trong `as` | Đặc Trưng Cốt Lõi |
| :--- | :--- | :--- | :--- | :--- |
| **1. MCAL có `ConfigPtr`** | `<Mod>_Init(const <Mod>_ConfigType *)` | `DriverInitOne` / `Two` | `Mcu_Init`, `Port_Init`, `Can_Init`, `Fls_Init` | Kiểm tra `DET`, lưu `config`, cấu hình thanh ghi / khóa an toàn / cài vector ngắt. |
| **2. BSW có `ConfigPtr`** | `<Mod>_Init(const <Mod>_ConfigType *)` | `DriverInitTwo` / `Three` | `CanIf_Init`, `Com_Init`, `PduR_Init` | Không chạm thanh ghi; quản lý state channel, bảng ánh xạ và ring buffer RAM. |
| **3. Không `ConfigPtr`** | `<Mod>_Init(void)` | `DriverInitTwo` | `Fee_Init`, `NvM_Init`, `CanTp_Init`, `Dcm_Init` | Dùng cấu hình nội bộ (`Fee_Config`), thường khởi động bất đồng bộ ở `MainFunction`. |
| **4. Hai pha (`PreInit`+`Init`)** | `<Mod>_PreInit()` + `<Mod>_Init()` | `InitOne` + `InitThree` | `Dem_PreInit` + `Dem_Init` | Nhận lỗi sớm trước OS; sau khi `NvM_ReadAll` xong mới đồng bộ lịch sử từ Flash lên RAM. |

> [!NOTE]
> **Phân định chuẩn AUTOSAR công nghiệp vs codebase `as`:**  
> - **Chuẩn AUTOSAR Classic:** Cấu hình driver hỗ trợ 3 biến thể *Pre-Compile*, *Link-Time*, và *Post-Build* (`<Mod>_Init(NULL_PTR)` nếu dùng Pre-Compile/Link-Time, hoặc truyền `&<Mod>_Config` nếu dùng Post-Build); `EcuM_PBcfg.c` do toolchain sinh tự động.  
> - **Thực tế trong `as`:** [`EcuM_PBcfg.c`](../../as/com/as.application/common/config/EcuM_PBcfg.c#L71-L135) là file viết tay tĩnh và một số lời gọi trong `EcuM_Callout_Stubs.c` bọc macro `NO_DRIVER(...)` chỉ để gom/in debug hoặc hỗ trợ mô phỏng.

---

## 6. Giám Sát An Toàn Chương Trình (Watchdog Manager - WdgM Masterclass)

> [!NOTE]
> **Phân Định Chuẩn Mực AUTOSAR vs Codebase Dự Án `as`:**  
> Kiến thức về `WdgM` ở mục này trình bày **chuẩn công nghiệp AUTOSAR Classic (`AUTOSAR_SWS_WatchdogManager`)**. Trong codebase `as`, [`EcuM.c: L274-L278`](../../as/com/as.infrastructure/system/EcuM/EcuM.c#L274-L278) và [`EcuM_Callout_Stubs.c: L259-L264`](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L259-L264) có sẵn điểm móc `#if defined(USE_WDGM)` / `#if defined(USE_WDG)` cùng các header giao diện [`Wdg.h`](../../as/com/as.infrastructure/include/Wdg.h), [`WdgIf.h`](../../as/com/as.infrastructure/include/WdgIf.h), [`WdgM.h`](../../as/com/as.infrastructure/include/WdgM.h) và [`SchM_WdgM.h`](../../as/com/as.infrastructure/system/SchM/SchM_WdgM.h), nhưng **file `.c` cài đặt nguồn `WdgM` / `Wdg` chưa được hiện thực hóa** (chỉ có thư viện phần cứng ST [`stm32f10x_iwdg.c`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_iwdg.c) và [`stm32f10x_wwdg.c`](../../as/com/as.infrastructure/arch/stm32f1/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_wwdg.c)).


Để đạt chứng chỉ an toàn chức năng **ISO 26262 ASIL-D**, `WdgM` thực hiện 3 cơ chế giám sát độc lập: Alive, Deadline, Logical.
✅ **Best Practice**: Map WdgM vào một OS Task riêng có độ ưu tiên cao nhất để đảm bảo WdgM luôn được chạy, kể cả khi các Task khác bị treo.

### NÂNG CAO
**Code implement WdgM checkpoint (Alive Supervision)**:
Giả sử ta cần giám sát một Runnable `RE_EngineControl` chạy định kỳ 10ms.

```c
/* Bên trong file code của SWC Application */
#include "WdgM.h"
#include "Rte_WdgM.h" /* Nếu gọi qua RTE */

/* ID của thực thể được giám sát và Checkpoint của nó */
#define SE_ENGINE_CTRL 0
#define CP_ENGINE_START 0

void EngineController_CalculateInjection(void) /* Chu kỳ 10ms */
{
    /* Báo cáo đã đến Checkpoint 0 cho WdgM */
    WdgM_CheckpointReached(SE_ENGINE_CTRL, CP_ENGINE_START);
    
    /* Thực thi logic nghiệp vụ */
    DoInjectionCalculation();
}
```
🔧 **Chuỗi Gọi Hàm & Cơ Chế Giám Sát Runtime Của WdgM (Execution Call Chain)**:

```text
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│                   CHU TRÌNH GIÁM SÁT 3 CẤP & CƠ CHẾ FAIL-SAFE CỦA AUTOSAR WdgM                    │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   [ 1. RUNNABLE APPLICATION BÁO CÁO CHECKPOINT ]                                                 │
│   Hàm nghiệp vụ SWC định kỳ gọi:                                                                 │
│   WdgM_CheckpointReached(SE_ENGINE_CTRL, CP_ENGINE_START)                                        │
│   ├── Ghi nhận số lần chạy thực tế (Alive Counter++)                                             │
│   ├── Đo khoảng thời gian giữa 2 Checkpoint liên tiếp (Deadline Timer Check)                     │
│   └── So khớp luồng chuyển đổi trạng thái đồ thị thuật toán (Logical Graph Transition)           │
│                                                                                                  │
│   [ 2. WdgM_MainFunction() CHU KỲ (DO OS LẬP LỊCH, VÍ DỤ 20ms) ]                                 │
│   1. Đánh giá trạng thái từng Supervised Entity (SE Local Status):                               │
│      - Nếu Alive Counter nằm trong ngưỡng [Min, Max] -> SE Local: WDGM_LOCAL_STATUS_OK           │
│      - Nếu vượt ngoài ngưỡng -> SE Local: WDGM_LOCAL_STATUS_FAILED                               │
│   2. Tổng hợp trạng thái toàn hệ thống (Global Status Evaluation):                               │
│      - WDGM_GLOBAL_STATUS_OK      : Toàn bộ SE hoạt động bình thường.                            │
│      - WDGM_GLOBAL_STATUS_FAILED  : Có ít nhất 1 SE lỗi (chưa vượt quá số chu kỳ Tolerance).     │
│      - WDGM_GLOBAL_STATUS_EXPIRED : Lỗi kéo dài vượt ngưỡng -> Cắt Watchdog Triggering!          │
│      - WDGM_GLOBAL_STATUS_STOPPED : Hệ thống bị phong tỏa.                                       │
│                                                                                                  │
│   [ 3. HÀNH ĐỘNG CAN THIỆP PHẦN CỨNG (FAIL-SAFE REACTION) ]                                      │
│   • Trường hợp OK: WdgM gọi WdgIf_SetTriggerCondition(TriggerValue) để nuôi Watchdog phần cứng.  │
│   • Trường hợp EXPIRED / STOPPED:                                                                │
│     - WdgM ngừng nuôi Watchdog (`TriggerValue` bằng `0`) hoặc gọi `WdgIf_SetMode(WDGIF_OFF_MODE)`.        │
│     - Timer phần cứng của chip Watchdog (nội MCU hoặc chip SBC ngoài) đếm lùi về 0.              │
│     - Khối Watchdog giương chân Reset kéo chân vi điều khiển xuống LOW -> HARDWARE RESET ECU!    │
│     - Đưa toàn bộ hệ thống xe về trạng thái an toàn (Safe State) theo chuẩn ISO 26262 ASIL-D.     │
│                                                                                                  │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

## 7. Bộ Câu Hỏi Phỏng Vấn Thực Chiến (Góc Nhìn Senior VN Hỏi Dân Nhúng / RTOS / Linux Chuyển Sang AUTOSAR)

> 💡 **Bối cảnh buổi phỏng vấn:** Không hỏi thuộc lòng các định nghĩa trong sách; các câu dưới đây mô phỏng đúng cách Senior Integration/BSW ở Việt Nam kiểm tra tư duy thực tế khi bạn chuyển từ Linux/RTOS sang hệ sinh thái ARXML & Toolchain.

1. **Em từng làm Device Tree (`.dts`) và `Kconfig` trên Linux rồi — khi nhìn sang file `ARXML` của AUTOSAR, em liên hệ thế nào cho dễ hiểu? Nó có chứa code `if/else` thực thi không?**
   *Gợi ý trả lời:* ARXML giống như **bản kết hợp giữa `.dts` (mô tả tài nguyên phần cứng/mạng) và `Kconfig` (tham số cấu hình)** — nó hoàn toàn là cơ sở dữ liệu tĩnh, **không chứa logic thực thi**. Toàn bộ thuật toán nằm sẵn trong BSW `.c`; công cụ (DaVinci/Tresos) chỉ đọc ARXML để sinh ra các mảng `const struct` (`*_Cfg.c`, `Rte.c`).
2. **Tại sao trong dự án ô tô người ta không gom toàn bộ cấu hình vào 1 file XML chung cho gọn, mà lại xé lẻ ra `System.arxml`, `EcuExtract.arxml`, `SWCD.arxml`, `BSWMD.arxml`?**
   *Gợi ý trả lời:* Mỗi file đại diện cho ranh giới trách nhiệm của một bên: hãng xe (OEM) xuất `System.arxml` cho cả xe rồi cắt riêng `EcuExtract.arxml` cho từng ECU; team phát triển thuật toán viết `SWCD.arxml`; hãng BSW cấp `BSWMD.arxml` mô tả bộ tham số hợp lệ của module; và trong team còn tách nhỏ theo module để tránh xung đột Git (Merge Conflict) khi nhiều người cùng cấu hình.
3. **Ở một dự án lớn có nhiều biến thể xe (bản thiếu không có Radar, bản đủ có 2 Radar), dân nhúng hay dùng `#ifdef` trong code. Vì sao trong file ARXML chuẩn công nghiệp lại cấm chèn `#ifdef`?**
   *Gợi ý trả lời:* Vì ARXML phải tuân thủ chặt chẽ chuẩn XML Schema (`.xsd`); chèn `#ifdef` sẽ làm trình phân tích của DaVinci/EB tresos báo lỗi cú pháp ngay lập tức. Thay vào đó, AUTOSAR dùng **Variation Points** (`<VARIATION-POINT>`) hợp lệ trong XML để chọn biến thể ngay trên giao diện tool trước khi sinh mã.
4. **Khi sếp yêu cầu đổi kiểu dữ liệu của một tín hiệu CAN (ví dụ từ `uint8` sang `uint16`) trong ARXML, em cần bấm Generate lại những thành phần nào để không bị lỗi lệch dữ liệu?**
   *Gợi ý trả lời:* Phải cập nhật `System.arxml` / `EcuExtract.arxml`, sau đó sinh lại ít nhất **`Com`** (`Com_PbCfg.c` đóng gói lại số bit/byte trên frame), **`PduR`** (nếu thay đổi kích thước PDU) và **`RTE`** (`Rte.c`/`Rte_Type.h` đổi kiểu tham số hàm `Rte_Write`/`Rte_Read`), rồi biên dịch lại cả SWC.
5. **Nếu cấu hình trong DaVinci bị báo lỗi `Unconnected Port` hoặc lỗi map một Runnable 5ms vào OS Task 100ms, bản chất từng lỗi là gì và xử lý ra sao?**
   *Gợi ý trả lời:*
   * `Unconnected Port`: SWC có cổng nhận/gửi nhưng chưa nối dây (Connector) tới đối tác ở tầng Composition trong giai đoạn thiết kế; phải nối cổng hoặc cấp giá trị mặc định.
   * Map Runnable 5ms vào Task 100ms: vi phạm ràng buộc thời gian thực (thuật toán cần chạy 5ms/lần nhưng OS chỉ gọi 100ms/lần $\rightarrow$ trễ vòng điều khiển); phải map lại vào Task 5ms (hoặc sửa chu kỳ kích hoạt cho khớp).
6. **Khi Configurator báo lỗi vòng lặp include header (`Circular Dependency`) giữa các file sinh ra, em khoanh vùng và xử lý thế nào?**
   *Gợi ý trả lời:* Kiểm tra xem 2 module có đang `#include` chéo nhau qua header hay không; tách các kiểu dữ liệu dùng chung ra file header độc lập (`*_Types.h`), dùng forward declaration nếu chỉ truyền con trỏ, và chỉnh danh sách `HeaderFileInclusion` của module trong tool cấu hình.
7. **Tại sao Linker Script của dự án AUTOSAR Classic thường dài hàng ngàn dòng và phức tạp hơn hẳn FreeRTOS hay Linux/Zephyr dù không dùng kỹ thuật gom driver qua `.initcall`?**
   *Gợi ý trả lời:* Vì AUTOSAR đòi hỏi kiểm soát tĩnh từng vùng nhớ cho an toàn chức năng: chia hàng trăm section theo `MemMap.h`, căn chỉnh địa chỉ và kích thước theo **lũy thừa của 2** cho phần cứng **MPU** (lệch 1 byte là HardFault/MemManage Fault), tách RAM cục bộ cho từng lõi (multi-core), tách `.ramcode` cho Flash driver, và ghim địa chỉ tuyệt đối cho vùng hiệu chuẩn `.calib` (CANape/INCA).
8. **Trên thực tế debug khi Linker báo `region 'RAM' overflowed` hoặc chip vừa chạy đã văng `HardFault`, em dùng file `.map` và Linker Script để điều tra ra sao?**
   *Gợi ý trả lời:* Mở file `.map` tìm phần chiếm dụng lớn nhất (stack của Task, buffer `Com`/`Dcm`/`CanTp`, mảng RAM Mirror của `NvM`) để cắt giảm hoặc chuyển hằng số sang `.rodata` trên Flash; nếu vừa boot đã `HardFault` thì đối chiếu địa chỉ PC/LR lúc crash với `.map` và kiểm tra căn chỉnh vùng MPU, vị trí `.ramcode`, hoặc kích thước System Stack.
9. **Trong `EcuM` (ECU State Manager), chuỗi khởi động chia làm 2 pha trước và sau khi bật OS (`DriverInitOne` vs `StartupTwo`) để làm gì?**
   *Gợi ý trả lời:* Pha trước OS (`StartOS()`) chỉ khởi tạo tối thiểu phần cứng lõi (Clock `Mcu_Init`, chân `Port_Init`, bộ đếm `Gpt`) vì lúc này OS chưa chạy và ngắt chưa bật; ngay sau khi OS chạy, `StartupTwo` mới khởi tạo các service cấp cao cần OS/ngắt/Timer như `NvM_ReadAll`, `Com`, `Dcm`, `Dem`, rồi mới gọi `Rte_Start()` mở cổng cho Application chạy.
10. **Nếu đang chạy xe mà bộ giám sát `WdgM` (Watchdog Manager) phát hiện một Task an toàn bị treo hoặc chạy sai thứ tự logic, `WdgM` xử lý thế nào để đưa ECU về trạng thái an toàn?**
    *Gợi ý trả lời:* `WdgM` theo dõi 3 thứ (**Alive** — đúng nhịp, **Deadline** — không quá hạn, **Logical** — đúng thứ tự checkpoint). Khi lỗi vượt ngưỡng chịu đựng, `WdgM` chuyển trạng thái toàn cục sang dừng (`WDGM_GLOBAL_STATUS_STOPPED`) và **ngừng gia hạn (`Wdg_SetTriggerCondition`)** cho Watchdog phần cứng, ép MCU reset lại hệ thống về trạng thái an toàn ban đầu (hoặc chuyển sang trạng thái Limp-Home tùy cấu hình).
11. **Tại sao cùng một khối dữ liệu Odometer hoặc dữ liệu an toàn trong `NvM` lại phải cấu hình dạng `Redundant Block` thay vì `Native Block`?**
    *Gợi ý trả lời:* `Native Block` chỉ có 1 bản lưu; nếu mất điện đúng lúc đang ghi hoặc bị nhiễu hỏng CRC thì mất luôn dữ liệu. `Redundant Block` lưu **2 bản sao độc lập** — nếu bản 1 lỗi CRC lúc đọc lên ở `NvM_ReadAll`, `NvM` tự động lấy bản 2 dự phòng để phục hồi.
12. **Xe đang tắt máy ngủ (`SLEEP`) để tiết kiệm bình ắc quy — làm sao khi có tin nhắn CAN gửi tới, ECU tự tỉnh dậy đúng lúc mà không bỏ sót khung tin đầu tiên?**
    *Gợi ý trả lời:* Chân Rx của bộ thu phát CAN (**CAN Transceiver**) được nối vào ngắt ngoài (External Interrupt / Wakeup pin) của MCU trước khi ngủ. Khi có sườn xung trên dây CAN, phần cứng đánh thức MCU qua ngắt, Wakeup ISR gọi `EcuM_SetWakeupEvent` báo cho `EcuM` xác nhận nguồn đánh thức và bật lại clock/CAN controller để nhận các khung tin kế tiếp.
13. **Khi nhận ARXML từ hãng xe (ví dụ chuẩn 4.3.0) đưa vào toolchain của team (chỉ hỗ trợ 4.2.2), lỗi hay gặp nhất ở đâu và xử lý thế nào?**
    *Gợi ý trả lời:* Hay rớt hoặc sai cấu trúc ở các thẻ mới thay đổi mạnh giữa các đời schema (như Global Time Sync `StbM` hoặc cấu hình `SOME/IP SD`). Không sửa tay bừa bãi mà phải dùng **ARXML Migration Tool** chuyển đổi phiên bản schema hoặc thống nhất baseline version với OEM trước khi import.
14. **Trong một dự án thực tế có E2E Protection (End-to-End) cho tín hiệu an toàn (như góc lái, mô-men phanh), phần mềm nhét thêm bước kiểm tra CRC và Alive Counter ở đâu trong luồng từ SWC xuống CAN?**
    *Gợi ý trả lời:* Thường cấu hình E2E Profile trong ARXML để **RTE tự sinh lớp bọc (E2E Wrapper)** kẹp ngay giữa SWC và `COM` (hoặc dùng thư viện E2E trên COM callout): trước khi gửi, E2E gắn thêm byte **CRC** và **Alive Counter** vào nhóm signal rồi mới đưa xuống `COM` phát ra CAN; ở chiều nhận thì kiểm tra ngược lại trước khi giao cho SWC.
15. **Viết nhanh ví dụ một đoạn code C trong SWC gọi dịch vụ đồng bộ (`Client-Server`) qua RTE — nó khác gì với gọi hàm C thông thường?**
    *Gợi ý trả lời:* Về cú pháp trông giống gọi hàm C (`status = Rte_Call_<Port>_<Operation>(input_val, &output_val);`), nhưng SWC không `#include` file `.h` của module đích mà chỉ gọi qua header do RTE sinh ra (`Rte_<SwcName>.h`). RTE sẽ tự lo định tuyến (cùng core, khác core qua IOC, hay gọi xuống BSW) và trả mã lỗi chuẩn `Std_ReturnType` (`RTE_E_OK` hoặc mã lỗi truyền thông).
