# 08. AUTOSAR Adaptive Platform Overview Masterclass
## Masterclass Kỹ Nghệ: Nền Tảng AUTOSAR Adaptive Platform, Kiến Trúc Hướng Dịch Vụ SOA, ara::com, Execution Management, SOME/IP Protocol & Mô Phỏng C++ iceoryx

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Classic BSW Engineer đến Adaptive HPC Architect)  
> **Tiêu chuẩn tham chiếu:** AUTOSAR Adaptive Platform Release R22-11 / R20-11 (`AUTOSAR_EXP_AdaptivePlatformOverview`)  
> **Mã nguồn đối chiếu trong kho `as`:** [`vsomeip.py`](../../as/com/as.tool/as.one.py/pyas/vsomeip.py), [`SD.c`](../../as/com/as.infrastructure/communication/SD/SD.c), [`RPmsg/readme.md`](../../as/com/as.infrastructure/communication/RPmsg/readme.md), [`aslinux/makefile`](../../as/release/aslinux/makefile), [`cppapp.cpp`](../../as/release/ascore/app/cppapp.cpp)  
> **Vị trí tài liệu:** [`docs/theory/08_AUTOSAR_Adaptive_Platform_Overview.md`](../../docs/theory/08_AUTOSAR_Adaptive_Platform_Overview.md)  

> [!NOTE]
> **Phân Định Chuẩn Mực AUTOSAR Adaptive vs Codebase Dự Án `as`:**  
> Middleware C++ `ara::*` (`ara::com`, `ara::exec`, `ara::per`, `ara::diag`, `ara::ucm`, `ara::phm`) thuộc nền tảng AUTOSAR Adaptive **không được cài đặt hoàn chỉnh** trong kho `as` (vốn là AUTOSAR Classic). Tuy nhiên, `as` có sẵn **3 mảnh ghép thực tế** nối trực tiếp với các khái niệm của chuyên đề này: (1) Bộ mã hóa/giải mã SOME/IP & SD tại [`pyas/vsomeip.py`](../../as/com/as.tool/as.one.py/pyas/vsomeip.py) + module C [`SD.c`](../../as/com/as.infrastructure/communication/SD/SD.c); (2) Kiến trúc hỗn hợp Classic $\leftrightarrow$ Embedded Linux qua [`RPmsg` / `VirtQ` / `aslinux`](../../as/release/aslinux/makefile); và (3) Thử nghiệm C++ heap (`new`/`delete`) tại [`cppapp.cpp`](../../as/release/ascore/app/cppapp.cpp).

---

## Mục Lục
1. [Tại Sao AUTOSAR Adaptive Ra Đời?](#1-tại-sao-autosar-adaptive-ra-đời)
2. [So Sánh Toàn Diện: Adaptive vs Classic Architecture](#2-kiến-trúc-adaptive-vs-classic)
3. [Kiến Trúc AUTOSAR Adaptive Stack (ara::*)](#3-autosar-adaptive-stack-architecture)
4. [Kiến Trúc Hướng Dịch Vụ: Service-Oriented Architecture (SOA)](#4-service-oriented-architecture-soa)
5. [Mổ Xẻ Tầng Truyền Thông: ara::com Deep Dive](#5-aracom-deep-dive)
6. [Giao Thức Mạng SOME/IP & SOME/IP-SD (Service Discovery)](#6-someip-protocol)
   - [6.1 Chu Trình Bắt Tay Động Của SOME/IP-SD (Offer, Find, Subscribe, Ack)](#61-chu-trình-bắt-tay-động-của-someip-sd-offer-find-subscribe-ack)
7. [Quản Lý Vòng Đời Ứng Dụng: Execution Management (ara::exec)](#7-execution-management--application-lifecycle)
8. [Quản Lý Bộ Nhớ Bền Vững: Persistency (ara::per)](#8-persistency-araper)
9. [Chẩn Đoán Trong Adaptive Platform: Diagnostics (ara::diag & DoIP)](#9-diagnostics-trong-adaptive-aradiag)
10. [Ví Dụ Ứng Dụng Thực Tế Trên Xe (Real Vehicle Use Cases)](#10-real-vehicle-examples)
11. [Lộ Trình Chuyển Đổi: Migration Path Classic ──► Adaptive](#11-migration-path-classic--adaptive)
12. [Bộ Câu Hỏi Phỏng Vấn Thực Chiến AUTOSAR Adaptive (Góc Nhìn Senior VN Hỏi Dân Embedded Linux / C++ Chuyển Sang)](#12-bộ-câu-hỏi-phỏng-vấn-thực-chiến-autosar-adaptive-góc-nhìn-senior-vn-hỏi-dân-embedded-linux--c-chuyển-sang)
13. [Bài Tập Thực Hành Hands-on: Mô Phỏng SOA Bằng C++ và Eclipse iceoryx](#13-hands-on-exercise-mô-phỏng-soa-với-iceoryx)

---

## 1. Tại Sao AUTOSAR Adaptive Ra Đời?

Sự tiến hóa của ngành công nghiệp ô tô với các xu hướng như Xe Tự Hành (Autonomous Driving), Kết nối (Connectivity), và Điện hóa (Electrification) đã đặt ra những yêu cầu chưa từng có đối với phần mềm trên xe. AUTOSAR Classic, vốn được thiết kế cho các bộ điều khiển vi điều khiển (Microcontrollers) tài nguyên thấp, đã chạm đến những giới hạn của nó.

### Giới hạn của Classic AUTOSAR:
- **Static Configuration (Cấu hình tĩnh):** Trong Classic AUTOSAR, toàn bộ kiến trúc mạng, task, memory allocation và routing được định nghĩa tĩnh tại thời điểm biên dịch (build-time). Điều này khiến việc cập nhật một phần mềm (OTA - Over-the-Air) trở nên cực kỳ khó khăn hoặc không thể thực hiện nếu không flash lại toàn bộ ECU.
- **OSEK/VDX OS không có POSIX:** Hệ điều hành trong Classic AUTOSAR không hỗ trợ chuẩn POSIX (Portable Operating System Interface). Do đó, không thể chạy các ứng dụng được phát triển trên Linux (như các framework AI, ROS2).
- **Thiếu hỗ trợ Ethernet/IP Stack phức tạp:** Mặc dù Classic có hỗ trợ Ethernet, nhưng nó được thiết kế chủ yếu cho tín hiệu tĩnh (Signal-based) thay vì kiến trúc hướng dịch vụ (Service-Oriented Architecture - SOA) quy mô lớn cần băng thông cao.
- **Không phù hợp cho ADAS & Autonomous Driving:** Các hệ thống này cần sức mạnh tính toán khổng lồ (High-performance Computing - HPC), bộ nhớ động, tính toán AI (Inference), xử lý video/camera, điều mà Classic không hỗ trợ.

### Use cases mà AUTOSAR Adaptive giải quyết:
- **OTA (Over-the-Air software update):** Hỗ trợ cập nhật ứng dụng riêng lẻ mà không cần dừng toàn bộ hệ thống hoặc flash lại toàn bộ firmware.
- **High-performance ECUs (Central Compute Unit):** Chạy trên các bộ vi xử lý mạnh mẽ (SoC - System on Chip) thay vì chỉ Microcontroller, hỗ trợ bộ nhớ lớn và Multi-core/Multi-OS.
- **ADAS + Camera/Radar Fusion:** Cung cấp môi trường để chạy các thuật toán tổng hợp cảm biến (Sensor Fusion) và Machine Learning.
- **Service-oriented communication (Vehicle to Cloud & V2X):** Giao tiếp linh hoạt với Cloud và cơ sở hạ tầng giao thông thông qua các giao thức IoT và Internet tiêu chuẩn.

---

## 2. Kiến Trúc Adaptive vs Classic

Sự khác biệt giữa Classic và Adaptive không chỉ nằm ở code, mà ở triết lý thiết kế.

### So sánh bảng đầy đủ

| Feature | AUTOSAR Classic | AUTOSAR Adaptive |
|---------|----------------|------------------|
| **OS** | OSEK/VDX (AUTOSAR OS) | POSIX (Linux-based, QNX, VxWorks) |
| **Memory** | Static allocation (ROM/RAM tĩnh) | Dynamic allocation (C++ `std::shared_ptr`, `new`/`delete` có kiểm soát) |
| **Programming Language** | C (Chủ yếu), ASM | C++14 / C++17 |
| **Middleware** | RTE (Runtime Environment) | `ara::com` (Communication Management) |
| **Communication Paradigm** | Signal-based (CAN, LIN, FlexRay) | Service-based (SOA - SOME/IP, DDS) |
| **Deployment & Configuration** | Build-time configuration | Runtime manifest (ARXML / JSON), Dynamic deployment |
| **OTA Updates** | Không hỗ trợ bản chất (cần custom bootloader flash toàn bộ) | Hỗ trợ natively qua module UCM (Update & Configuration Management) |
| **Target Hardware** | Microcontroller (MCU) - 16/32 bit, KB/MB RAM | Microprocessor (MPU/SoC) - 64 bit, GB RAM |
| **Use case** | Safety-critical BSW, Engine Control, Body Control | High-compute ADAS, Infotainment (IVI), Gateway |

---

## 3. AUTOSAR Adaptive Stack Architecture

Kiến trúc của AUTOSAR Adaptive được chia thành các lớp logic rõ ràng. Các ứng dụng (Adaptive Applications) tương tác với hệ thống thông qua các giao diện API C++ tiêu chuẩn, thường bắt đầu bằng namespace `ara::`.

```text
[Application] (ara:: namespace)
      |
[Adaptive Application Layer]
      |
[ARA Services Layer (AUTOSAR Runtime for Adaptive)]
├── ara::com   (Communication Management)
├── ara::diag  (Diagnostics Management)
├── ara::exec  (Execution Management)
├── ara::log   (Logging & Tracing)
├── ara::per   (Persistency)
├── ara::phm   (Platform Health Management)
├── ara::iam   (Identity and Access Management)
├── ara::crypto(Cryptography)
└── ara::ucm   (Update & Configuration Management)
      |
[Operating System Interface (POSIX PSE51/PSE52)]
      |
[Hardware / Hypervisor]
```

### Giải thích các module chính (ara::xxx):
- **`ara::com` (Communication):** Xương sống của kiến trúc SOA. Quản lý việc truyền nhận dữ liệu giữa các Adaptive Applications trong cùng một ECU (Inter-Process Communication - IPC) hoặc giữa các ECU qua mạng (Network Communication - SOME/IP).
- **`ara::diag` (Diagnostics):** Cung cấp API cho các dịch vụ chẩn đoán, chủ yếu dựa trên giao thức UDS (ISO 14229) qua DoIP (Diagnostics over IP).
- **`ara::exec` (Execution Management):** Chịu trách nhiệm khởi động, dừng và quản lý vòng đời của các tiến trình (Processes). Dựa vào các tệp tin manifest để cấu hình quyền và tài nguyên.
- **`ara::log` (Logging & Tracing):** Cung cấp API tiêu chuẩn hóa cho việc ghi log (Console, File, Network). Hỗ trợ DLT (Diagnostic Log and Trace).
- **`ara::per` (Persistency):** Lưu trữ dữ liệu không bay hơi (non-volatile). Cung cấp cơ chế Key-Value storage hoặc File System proxy an toàn.
- **`ara::phm` (Platform Health Management):** Theo dõi sức khỏe hệ thống (Alive supervision, Deadline supervision, Logical supervision). Tương tự như Watchdog Manager trong Classic.
- **`ara::ucm` (Update & Configuration Management):** Quản lý quá trình cài đặt, cập nhật, gỡ bỏ phần mềm (Software Packages) qua mạng (OTA).

---

## 4. Service-Oriented Architecture (SOA)

### SOA là gì? So sánh Signal-based vs Service-based
Trong mô hình **Signal-based** (như CAN), dữ liệu được truyền định kỳ hoặc khi có sự thay đổi. Các ECU cứ "gửi mù" tín hiệu lên bus, ai cần thì lấy. Rất lãng phí băng thông nếu dữ liệu không có ai đọc.
Trong mô hình **Service-based** (SOA), chức năng được đóng gói thành các "Dịch vụ" (Services). Một dịch vụ chỉ truyền dữ liệu khi có người dùng yêu cầu hoặc đăng ký nhận (Subscribe).

### Provider/Consumer Pattern
- **Service Provider:** ECU hoặc tiến trình cung cấp dịch vụ (Ví dụ: ECU Camera cung cấp dịch vụ `ObjectDetectionService`).
- **Service Consumer:** ECU hoặc tiến trình sử dụng dịch vụ (Ví dụ: ECU ADAS cần dữ liệu từ Camera).

### Service Discovery (SD)
Làm sao Consumer biết Provider ở đâu trên mạng Ethernet?
Đó là nhờ **Service Discovery**. Khi Provider khởi động, nó sẽ "Offer" (chào hàng) dịch vụ của mình lên mạng (qua Multicast). Consumer khi cần sẽ "Find" hoặc "Subscribe" dịch vụ đó. Nếu Provider sập, Consumer sẽ nhận được thông báo ngắt kết nối.

### Publish-Subscribe vs Request-Response
- **Publish-Subscribe (Events/Fields):** Consumer đăng ký nhận (Subscribe) sự kiện. Mỗi khi có sự kiện (ví dụ: phát hiện vật cản), Provider tự động gửi (Publish/Notify) đến tất cả những ai đã đăng ký.
- **Request-Response (Methods):** Consumer gửi yêu cầu tính toán hoặc thực thi hành động tới Provider, và chờ kết quả trả về (Giống RPC - Remote Procedure Call).

### Ví dụ thực tế
Camera ECU đóng vai trò là Provider của `VideoFrameService`. Nó offer dịch vụ qua SOME/IP.
ADAS Domain Controller (Consumer) tìm kiếm `VideoFrameService` và Subscribe sự kiện `OnNewFrame`.
Mỗi khi Camera chụp xong một frame 60fps, nó Publish frame đó qua mạng Ethernet. ADAS nhận frame để xử lý Deep Learning.

---

## 5. ara::com Deep Dive

Trong AUTOSAR Adaptive, `ara::com` sử dụng mô hình proxy/skeleton được sinh ra (generated code) từ file ARXML cấu hình giao diện (Service Interface).

### SkeletonType (Server side) vs ProxyType (Client side)
- **Skeleton (Khung xương):** Được sử dụng bởi Provider. Lập trình viên kế thừa class Skeleton được sinh ra để cài đặt logic thực tế của dịch vụ.
- **Proxy (Đại diện):** Được sử dụng bởi Consumer. Cung cấp một object đại diện cho dịch vụ từ xa. Khi gọi hàm trên Proxy, dữ liệu sẽ được serialize và gửi qua mạng đến Skeleton.

### Code Ví Dụ C++17 (Đơn giản hóa)

```cpp
// ==========================================
// Service Provider (Camera ECU - Skeleton)
// ==========================================
#include "ara/com/skeleton/camera_service_skeleton.h" // Generated file

class CameraServiceImpl : public ara::com::skeleton::CameraServiceSkeleton {
public:
    // Cài đặt constructor
    CameraServiceImpl(ara::com::InstanceIdentifier id) 
        : CameraServiceSkeleton(id) {}

    // Hàm ứng dụng gọi khi có frame mới từ phần cứng
    void OnNewHardwareFrame(const Frame& frame) {
        // Broadcast (Publish) sự kiện đến tất cả subscribers
        camera_frame_event_.Send(frame);
    }
    
    // Cài đặt Method (Request-Response) nếu có
    ara::core::Future<ResetCameraOutput> ResetCamera() override {
        // Logic reset camera...
        ResetCameraOutput out;
        out.status = true;
        ara::core::Promise<ResetCameraOutput> promise;
        promise.set_value(out);
        return promise.get_future();
    }
};

// Khởi tạo và Offer Service
CameraServiceImpl camera_srv(instance_id);
camera_srv.OfferService();

// ==========================================
// Service Consumer (ADAS ECU - Proxy)
// ==========================================
#include "ara/com/proxy/camera_service_proxy.h" // Generated file

// 1. Tìm kiếm service (FindService)
auto handles = CameraServiceProxy::FindService(ara::com::InstanceIdentifier::Any);
if (!handles.empty()) {
    // 2. Tạo Proxy object từ handle đầu tiên
    std::shared_ptr<CameraServiceProxy> proxy = 
        std::make_shared<CameraServiceProxy>(handles[0]);
    
    // 3. Subscribe vào event
    proxy->camera_frame_event_.Subscribe(ara::com::EventCacheUpdatePolicy::kNewestN, 10);
    
    // 4. Đăng ký callback khi có data mới
    proxy->camera_frame_event_.SetReceiveHandler([proxy]() {
        proxy->camera_frame_event_.GetNewSamples([](auto sample) {
            const Frame& f = *sample;
            ProcessFrame(f); // Logic xử lý ADAS
        });
    });
}
```

**Giải thích:** Các file ARXML định nghĩa Service Interface (dữ liệu truyền đi, events, methods) được đưa vào Toolchain (như Vector DaVinci, EB corbos). Toolchain sinh ra các header files chứa định nghĩa Skeleton/Proxy và mã Serialization/Deserialization. Developer chỉ việc viết logic nghiệp vụ.

---

## 6. SOME/IP Protocol

SOME/IP (Scalable service-Oriented MiddlewarE over IP) là giao thức truyền tải chính trong mạng ô tô hiện đại.

### Tổng quan SOME/IP
Nó không chỉ là một giao thức Serialization mà còn là Middleware hỗ trợ SOA, RPC, và Event-driven architecture.
- **Giao thức mạng:** UDP (thường dùng cho Events, data nhẹ, tốc độ cao) hoặc TCP (thường dùng cho các Request-Response cần độ tin cậy, truyền dữ liệu lớn > 1400 bytes).

### Cấu trúc Header (SOME/IP Header)
Mỗi gói tin SOME/IP có header 16 byte:
1. **Message ID (32 bit):** Bao gồm Service ID (16 bit) + Method ID / Event ID (16 bit).
2. **Length (32 bit):** Chiều dài gói tin kể từ trường Request ID.
3. **Request ID (32 bit):** Bao gồm Client ID (16 bit) + Session ID (16 bit). Để Consumer biết response này là của request nào.
4. **Protocol Version (8 bit):** Phiên bản SOME/IP (thường là 0x01).
5. **Interface Version (8 bit):** Phiên bản của Service Interface.
6. **Message Type (8 bit):** Xác định đây là loại gói tin gì (`REQUEST`, `RESPONSE`, `ERROR`, `NOTIFICATION`).
7. **Return Code (8 bit):** Trạng thái (`E_OK`, `E_NOT_OK`, v.v.).

### SOME/IP-SD (Service Discovery)
Là giao thức con chạy trên nền UDP Multicast (Port 30490) để các Service Consumer và Service Provider tự động tìm thấy nhau mà không cần cấu hình IP/Port cứng lúc build-time.

### 6.1 Chu Trình Bắt Tay Động Của SOME/IP-SD (Offer, Find, Subscribe, Ack)

```
┌──────────────────────────────────────────────────────────────────────────────────────────────────┐
│                   CHU TRÌNH BẮT TAY DỊCH VỤ ĐỘNG QUA SOME/IP-SD (PORT 30490)                     │
├──────────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                                  │
│   SERVICE PROVIDER (Camera ECU)                                SERVICE CONSUMER (ADAS HPC)       │
│   [IP: 192.168.1.10:30500]                                     [IP: 192.168.1.50:40100]          │
│                │                                                            │                    │
│                │  1. SOME/IP-SD OfferService (UDP Multicast 224.0.0.1)      │                    │
│                │  "Dịch vụ CameraServiceID 0x1234 có sẵn tại IP:192.168.1.10"│                    │
│                │───────────────────────────────────────────────────────────>│                    │
│                │                                                            │                    │
│                │  (Hoặc Consumer chủ động: 1*. SOME/IP-SD FindService)      │                    │
│                │< - - - - - - - - - - - - - - - - - - - - - - - - - - - - - │                    │
│                │                                                            │                    │
│                │  2. SOME/IP-SD SubscribeEventgroup (UDP Unicast)           │                    │
│                │  "Cho phép tôi đăng ký nhận Eventgroup 0x0001 (Frame ảnh)" │                    │
│                │<───────────────────────────────────────────────────────────│                    │
│                │                                                            │                    │
│                │  3. SOME/IP-SD SubscribeEventgroupAck                      │                    │
│                │  "Xác nhận chấp thuận đăng ký, TTL = 10 giây"             │                    │
│                │───────────────────────────────────────────────────────────>│                    │
│                │                                                            │                    │
│                │  ════════════ BƯỚC VÀO PHA TRUYỀN DỮ LIỆU THỰC SỰ ═════════│                    │
│                │  4. SOME/IP Event Notification (TCP hoặc UDP Payload)      │                    │
│                │  (Dữ liệu video streaming, đối tượng nhận diện ADAS)       │                    │
│                │───────────────────────────────────────────────────────────>│                    │
│                │                                                            │                    │
└──────────────────────────────────────────────────────────────────────────────────────────────────┘
```

### Serialization
Các kiểu dữ liệu C++ (`struct`, `vector`, `string`) được chuyển thành mảng byte thô. Ví dụ, `uint32` mất 4 byte Big-endian. Array có thể có trường độ dài (Length field) đi kèm.

### Wireshark Decode
Khi debug mạng ô tô, sử dụng Wireshark với bộ lọc `someip`. Wireshark hỗ trợ parse cấu trúc SOME/IP và SOME/IP-SD rất rõ ràng nếu cấu hình đúng file FIBEX hoặc ARXML (tùy phiên bản/plugin).

---

## 7. Execution Management & Application Lifecycle

Khác với Classic AUTOSAR (task do OSEK OS lập lịch), trong Adaptive, hệ thống chạy dựa trên khái niệm Process của POSIX OS (như Linux).

### Application là POSIX Process
Mỗi Adaptive Application là một file nhị phân (Executable) chạy trong môi trường User-space của Linux. Việc tạo Task, Thread đều gọi qua chuẩn POSIX (`pthread` hoặc C++ `std::thread`).

### Manifest file
Mỗi Application đi kèm một Execution Manifest (JSON cấu hình). Nó định nghĩa:
- Tên process, đường dẫn file executable.
- Quyền hệ thống, UID, GID, Network Capabilities.
- Các biến môi trường, tham số command line.
- Các Service Interfaces mà app sử dụng / cung cấp.
- State Machine và Dependency (Khởi động sau app nào).

### State Machine Lifecycle
Các trạng thái chính của Application:
- **Initializing:** Đang đọc cấu hình, chuẩn bị tài nguyên.
- **Running:** Đang hoạt động bình thường, trao đổi `ara::com`.
- **ShuttingDown:** Đang dọn dẹp bộ nhớ, đóng kết nối.

`ara::exec::ApplicationClient` là API để ứng dụng tự báo cáo trạng thái của mình cho tiến trình quản lý hệ thống (Execution Management daemon - EM). Nếu app kẹt ở Initializing quá lâu, EM có thể kill app đó.

---

## 8. Persistency (ara::per)

Bất kỳ hệ thống nào cũng cần lưu cấu hình, thông số học máy, thông tin lỗi (DTC). Classic dùng NvM (Non-Volatile RAM Manager), còn Adaptive dùng `ara::per`.

### Key-Value Storage
Lưu trữ dạng từ điển (Dictionary) cho dữ liệu nhỏ. Ví dụ lưu vị trí ghế ngồi:
```cpp
auto kv = ara::per::OpenKeyValueStorage("SeatPositionStorage");
kv->SetValue<int>("PositionX", 100);
kv->SyncToStorage();
```

### File Proxy
API cho phép đọc/ghi file như file POSIX thông thường, nhưng được bọc thêm các cơ chế bảo mật và an toàn dữ liệu (Atomic write, CRC check) để tránh hỏng dữ liệu khi sập nguồn đột ngột.

### Redundancy Options
Trong đặc tả chuẩn `AUTOSAR_SWS_Persistency`, `ara::per` hỗ trợ cơ chế lưu trữ dự phòng **M-out-of-N** kết hợp kiểm tra tính toàn vẹn CRC trên từng Key-Value / File Proxy để bảo đảm dữ liệu an toàn chức năng vẫn phục hồi được khi một bản sao trên vùng nhớ phi bốc hơi bị hỏng.

---

## 9. Diagnostics trong Adaptive (ara::diag)

Trong Classic, module DCM (Diagnostic Communication Manager) rất phức tạp vì phải lo từ tín hiệu CAN vật lý đến ứng dụng. Ở Adaptive, Diagnostics được hiện đại hóa đáng kể.

### UDS over DoIP
DoIP (Diagnostics over Internet Protocol) tiêu chuẩn hóa việc vận chuyển bản tin UDS (ISO 14229-5) qua nền tảng TCP/UDP. Một máy tính chẩn đoán (Tester) từ ngoài xưởng có thể cắm cáp Ethernet vào xe, xin IP, và gửi UDS trực tiếp.

### Khác biệt so với Classic DCM
- Tính phi tập trung: `ara::diag` sinh ra các C++ class (Diagnostic Port) mà Application tự triển khai. Hệ thống DM (Diagnostic Manager) daemon sẽ nhận yêu cầu từ DoIP và route (chuyển tiếp) đến đúng Application đang nắm giữ dữ liệu đó.
- Không cần cấu hình toàn cục tĩnh (Static Config) như DCM. App tự đăng ký các DID (Data Identifier), Routine, hoặc DTC (Diagnostic Trouble Code) của mình lúc runtime.

---

## 10. Real Vehicle Examples

AUTOSAR Adaptive không phải là lý thuyết, nó đang chạy trên đường.

- **Tesla:** Mặc dù Tesla không dùng AUTOSAR chính thức, kiến trúc của họ đại diện cho triết lý này: Central Compute (máy tính trung tâm chạy Linux/C++ tương tự Adaptive) + Zonal/Body Gateway (MCU chạy phần mềm nhúng tương đương Classic).
- **BMW iX / i7:** Sử dụng kiến trúc E/E mới với Central Computing. BSW do các đối tác như Elektrobit (EB corbos) hoặc Vector cung cấp. Các ECU trung tâm này chạy song song Classic (cho Wakeup/CAN) và Adaptive (cho SOME/IP, Routing).
- **VinFast VF9:** Hỗ trợ tính năng FOTA (Firmware Over-The-Air) toàn diện. Các bản cập nhật được đẩy xuống Telematics hoặc Central Gateway (môi trường Linux POSIX, có thể dùng mô hình tương đương Adaptive UCM), từ đó gateway phân phối ROM mới cho các ECU nhánh (Classic).
- **ADAS Domain Controller:** ECU của các hãng như Bosch, Continental, Aptiv... dùng chip Nvidia Orin, Qualcomm Snapdragon. Hệ điều hành QNX + AUTOSAR Adaptive (ara::com) dùng để truyền hình ảnh, point-cloud từ Lidar, và gửi tín hiệu phanh/lái (Steering) về xe qua Ethernet.

---

## 11. Migration Path Classic → Adaptive

Adaptive **KHÔNG** sinh ra để thay thế hoàn toàn Classic. Chúng tồn tại song song trong một chiếc xe.

### Kiến trúc hỗn hợp (Heterogeneous Architecture)
- **Classic AUTOSAR:** Vẫn tiếp tục thống trị ở hệ thống Phanh (Braking), Động cơ (Powertrain), Túi khí (Airbag) do tính chất thời gian thực nghiêm ngặt (Hard Real-time) cỡ micro-giây, và chuẩn an toàn ASIL D.
- **Adaptive AUTOSAR:** Thống trị ở ADAS, Gateway, Infotainment, Telematics - những nơi cần sức mạnh tính toán.

### Integration Point (Điểm hội tụ)
- **SOME/IP Gateway:** Một ECU trung tâm sẽ đóng vai trò Gateway. Nó chạy song song cả Classic stack (để đọc CAN) và Adaptive stack (hoặc ít nhất SOME/IP Classic stack).
- Khi có tín hiệu CAN (VD: tốc độ bánh xe), Gateway nhận tín hiệu định tuyến sang nhánh Ethernet, chuyển đổi thành SOME/IP Event (Publish) để ADAS ECU (chạy Adaptive) Subscribe nhận lấy.

### 11.1 Đối Chiếu Mã Nguồn Thực Tế Trong Kho `as`: Cầu Nối Hỗn Hợp Linux–Classic (`RPmsg`/`VirtQ`) & SOME/IP-SD

Dù `as` không phải là Adaptive Platform, kho mã nguồn có sẵn **3 bằng chứng triển khai thực tế** cho mô hình kiến trúc hỗn hợp và SOA:

1. **Bộ đóng gói SOME/IP Header 16-byte & SD Parser (`pyas/vsomeip.py`):**  
   Tại [`as/com/as.tool/as.one.py/pyas/vsomeip.py: L43-L98`](../../as/com/as.tool/as.one.py/pyas/vsomeip.py#L43-L98), cấu trúc 16-byte SOME/IP header chuẩn công nghiệp được hiện thực hóa bằng dịch bit Big-Endian trực tiếp:
   ```python
       def set_service(self, service):
           self.header[0] = (service>>8)&0xFF
           self.header[1] = (service>>0)&0xFF

       def get_service(self):
           return (self.header[0]<<8)+self.header[1]

       def set_method(self, method):
           self.header[2] = (method>>8)&0xFF
           self.header[3] = (method>>0)&0xFF

       def set_event(self, event):
           self.header[2] = ((event>>8)|0x80)&0xFF
           self.header[3] = (event>>0)&0xFF
   ```
   *(Chú ý dòng `L64`: `((event>>8)|0x80)&0xFF` bật bit MSB của Method ID lên `1` để phân biệt Notification/Event với Method RPC theo đúng đặc tả SOME/IP! Lớp `SDMessage` từ `L152-L209` dùng `VSOMEIP_SD_SERVICE` bằng `0xFFFF`, `VSOMEIP_SD_METHOD` bằng `0x8100` để giải mã các SD Entry Type `[0, 1, 6, 7]`: FindService, OfferService, SubscribeEventgroup, SubscribeEventgroupAck).*

2. **Tích hợp `vsomeip` SD & Module Classic `SD` (`SD.c`, `SD_Cfg.c`):**  
   * Tệp [`vsomeip/SConscript: L10-L23`](../../as/com/as.infrastructure/communication/vsomeip/SConscript#L10-L23) kéo mã nguồn C++ `service_discovery/src/*.cpp`, còn [`SD.c: L81-L112`](../../as/com/as.infrastructure/communication/SD/SD.c#L81-L112) cung cấp lệnh shell `sd find <id>` / `sd offer <id>` gọi `Sd_ClientServiceSetState` và `Sd_ServerServiceSetState` dùng cấu hình timer (`InitialFindDelayMax_ms`, `InitialOfferRepetitionBaseDelay_ms`, `OfferCyclicDelay_ms = 2000`) trong [`SD_Cfg.c: L25-L49`](../../as/com/as.application/common/config/SD_Cfg.c#L25-L49).

3. **Cầu nối Kiến trúc Hỗn hợp Classic AUTOSAR $\leftrightarrow$ Embedded Linux (`aslinux` & `RPmsg`/`VirtQ`):**  
   Trong thực tế dự án `as`, nhánh [`as/release/aslinux/`](../../as/release/aslinux/makefile) minh họa mô hình Asymmetric Multiprocessing (AMP): lõi vi điều khiển thời gian thực (M3) chạy AUTOSAR Classic kết nối với lõi vi xử lý chạy Linux (A9) qua bộ nhớ dùng chung `VirtQ` / `RPmsg` (`r_ring` và `w_ring` tại [`RPmsg/readme.md: L36-L46`](../../as/com/as.infrastructure/communication/RPmsg/readme.md#L36-L46), được khởi tạo trong `EcuM_AL_DriverInitOne()` tại [`EcuM_Callout_Stubs.c: L285-L296`](../../as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L285-L296)). Bên phía Linux, kernel driver ảo RPmsg/CAN và plugin [`automotive-message-broker`](../../as/release/aslinux/automotive-message-broker/plugins/autosar/autosarplugin.cpp) nhận tín hiệu từ AUTOSAR Classic đưa lên tầng ứng dụng Linux/IVI.

4. **Chạy C++ (`new`/`delete`) trên `ascore` (`cppapp.cpp`):**  
   Khác với chuẩn Classic thuần C, dự án `as` thử nghiệm khả năng liên kết C++ ở [`as/release/ascore/app/cppapp.cpp: L50-L58`](../../as/release/ascore/app/cppapp.cpp#L50-L58) với `new` / `delete` qua heap `CLIB_ASHEAP` (chỉ phục vụ nghiên cứu, không dùng cho code đạt chuẩn an toàn ASIL).

---

## 12. Bộ Câu Hỏi Phỏng Vấn Thực Chiến AUTOSAR Adaptive (Góc Nhìn Senior VN Hỏi Dân Embedded Linux / C++ Chuyển Sang)

> **Bối cảnh buổi phỏng vấn:** Bạn xuất thân làm Embedded Linux / C++ (hoặc ROS2, gRPC, POSIX socket) và đang ứng tuyển vào mảng xe tự hành / buồng lái thông minh dùng **AUTOSAR Adaptive**. Anh Senior không bắt học vẹt tên class C++, mà hỏi xem bạn chuyển tư duy từ Linux thuần sang Adaptive như thế nào.

---

### Vòng 1: Chuyển Đổi Tư Duy Từ Linux / Classic Sang Adaptive

**Câu 1 (Senior hỏi):** *"Em làm Embedded Linux quen cài app, mở socket, dùng `systemd` quản lý process rồi. Sao trên xe tự hành hay buồng lái không dùng thẳng Linux + gRPC/ROS2 mà phải sinh ra thêm bộ chuẩn AUTOSAR Adaptive làm gì?"*
* **Gợi ý trả lời ghi điểm:**
  * Linux + gRPC rất mạnh về tính năng, nhưng ngành ô tô bắt buộc phải chuẩn hóa giao tiếp giữa hàng chục nhà cung cấp (Tier-1) khác nhau, kiểm soát chặt quyền truy cập (IAM), cấu hình khởi động xác định (Execution Management) và đồng bộ quy trình an toàn/chẩn đoán chung với hệ thống xe.
  * AUTOSAR Adaptive chính là lớp chuẩn hóa xây **trên nền hệ điều hành chuẩn POSIX** (như Linux hoặc QNX), giữ lại sự linh hoạt của C++ và tiến trình động nhưng đóng khung lại theo quy tắc an toàn, bảo mật và cấu hình khai báo bằng ARXML/Manifest.

**Câu 2 (Senior hỏi):** *"Nếu em từng làm AUTOSAR Classic hoặc nhúng MCU quen chia Task cố định và giao tiếp qua tín hiệu CAN (Signal-based), thì sang Adaptive mọi thứ đổi khác chỗ nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Classic hướng tín hiệu (*Signal-based*): biên dịch tĩnh toàn bộ, gửi nhận từng bit/byte cố định theo chu kỳ trên bus CAN.
  * Adaptive hướng dịch vụ (*Service-Oriented Architecture — SOA*): các ứng dụng chạy thành tiến trình độc lập có vùng nhớ riêng nhờ MMU, trao đổi dữ liệu lớn (ảnh camera, điểm lidar) theo kiểu Ai cung cấp dịch vụ (*Provider*) và Ai đăng ký dùng (*Consumer*), chỉ gửi khi có sự kiện hoặc khi có bên đăng ký.

**Câu 3 (Senior hỏi):** *"Trên Linux em hay viết service bằng `systemd` với file `.service` để chỉnh thứ tự chạy và giới hạn tài nguyên. Sang Adaptive thì cái gì thay thế `systemd`?"*
* **Gợi ý trả lời ghi điểm:**
  * Tương ứng với `systemd` là **Execution Management (`ara::exec`)** kết hợp với các file **Execution Manifest** (thường chuyển từ ARXML sang JSON lúc đóng gói).
  * Execution Management đọc Manifest để biết tiến trình nào thuộc trạng thái máy nào (*Function Group State* — ví dụ trạng thái đỗ xe hay chạy cao tốc), chạy trên nhân CPU nào (*core affinity*), quyền hạn ra sao và app nào phải khởi động xong trước app nào.

---

### Vòng 2: Giao Tiếp SOA (`ara::com`), SOME/IP & Vòng Đời Tiến Trình

**Câu 4 (Senior hỏi):** *"Làm mạng Linux hay dùng HTTP/REST hoặc gRPC + JSON. Tại sao lên xe ô tô giao tiếp qua Ethernet lại ưu tiên dùng giao thức **SOME/IP** hơn?"*
* **Gợi ý trả lời ghi điểm:**
  * HTTP/JSON tốn nhiều băng thông cho chữ text, phân tích cú pháp chậm và nặng CPU nhúng.
  * SOME/IP được thiết kế gọn nhẹ cho ô tô: đóng gói nhị phân (*binary serialization*) trực tiếp sát chuẩn, header rất nhỏ, hỗ trợ sẵn Multicast (*Publish/Subscribe* một nguồn phát nhiều ECU nhận) và tích hợp cơ chế tự tìm nhau (*SOME/IP-SD*) mà không cần server trung tâm nặng nề như mô hình cloud.

**Câu 5 (Senior hỏi):** *"Khi app Camera khởi động chậm hơn app Xử lý ảnh 2 giây, làm sao app Xử lý ảnh biết được Camera nằm ở địa chỉ IP/Port nào để kết nối mà không cần fix cứng IP trong code?"*
* **Gợi ý trả lời ghi điểm:**
  * Nhờ cơ chế **Service Discovery (SOME/IP-SD)**: khi app Camera sẵn sàng, nó phát bản tin Multicast `OfferService` thông báo Service ID, Instance ID và địa chỉ IP/Port. Phía app Xử lý ảnh lắng nghe hoặc chủ động phát `FindService` rồi gửi gói đăng ký `SubscribeEventgroup` để bắt đầu nhận dữ liệu.
  * Điểm hay của `ara::com` là sinh ra cặp **Skeleton** (phía cung cấp) và **Proxy** (phía gọi): dev C++ chỉ làm việc với object Proxy như gọi hàm cục bộ, còn chuyện tìm dịch vụ hay đóng gói mạng nằm hết bên dưới.

**Câu 6 (Senior hỏi):** *"Trong `ara::com`, nếu hai app nằm trên cùng một con chip Linux/QNX, rồi sau này tách sang hai con chip khác nhau qua dây Ethernet, em có phải viết lại code C++ ứng dụng không?"*
* **Gợi ý trả lời ghi điểm:**
  * Không cần sửa code logic C++ dùng Proxy/Skeleton, vì `ara::com` tách biệt giao diện lập trình khỏi **Binding** (lớp truyền tải bên dưới).
  * Khi nằm cùng một chip, cấu hình binding chọn IPC/Shared Memory để copy bộ nhớ cực nhanh; khi tách ra hai chip khác nhau, chỉ cần đổi cấu hình binding sang SOME/IP qua Socket mạng và sinh lại mã cấu hình.

---

### Vòng 3: C++ Thực Chiến, An Toàn Bộ Nhớ & Bảo Mật Trên Adaptive

**Câu 7 (Senior hỏi):** *"Dân C++ hiện đại hay dùng `try / catch` để bắt lỗi và cấp phát `new` / `std::vector` liên tục lúc runtime. Sao sang AUTOSAR Adaptive lại hạn chế `try / catch` và khuyên không cấp phát động giữa chừng?"*
* **Gợi ý trả lời ghi điểm:**
  * `try / catch` trong C++ làm phình kích thước code và khó tính toán trước thời gian thực thi xấu nhất (*WCET*). Thay vào đó Adaptive dùng kiểu trả về **`ara::core::Result`** (mang giá trị thành công hoặc mã lỗi tường minh) để ép dev phải xử lý lỗi ngay tại chỗ gọi.
  * Về bộ nhớ, dù chạy trên POSIX có heap, nhưng nếu cấp phát/giải phóng liên tục trong vòng lặp chạy xe sẽ gây *phân mảnh bộ nhớ* (memory fragmentation) hoặc giật khựng lúc hệ thống cần phản hồi nhanh. Vì vậy chuẩn mực là cấp phát xong hết ở giai đoạn khởi tạo (*Initializing*), lúc xe chạy (*Running*) chỉ tái sử dụng vùng nhớ sẵn có.

**Câu 8 (Senior hỏi):** *"Linux có thể cài thêm app hoặc chạy nhiều tiến trình phức tạp, vậy làm sao đảm bảo một app giải trí bị hack không thể gọi chui dịch vụ phanh hoặc làm sập cả cụm SoC?"*
* **Gợi ý trả lời ghi điểm:**
  * Adaptive bảo vệ theo 3 lớp:
    1. **IAM (Identity and Access Management):** Kiểm soát quyền gọi dịch vụ — app nào không được cấp quyền trong Manifest thì không thể kết nối vào Proxy dịch vụ quan trọng.
    2. **PHM (Platform Health Management):** Giám sát nhịp sống (*Alive*), hạn xử lý (*Deadline*) và thứ tự logic của từng tiến trình tương tự như Watchdog ở Classic.
    3. **Giới hạn thực tế với ASIL D:** Vì nhân Linux/POSIX rất lớn và khó chứng minh đạt ASIL D, các hệ thống an toàn sinh tử thường chạy phần tính toán nặng trên SoC Adaptive (như nhận diện vật cản), rồi gửi lệnh qua một vi điều khiển an toàn (*Safety MCU* chạy AUTOSAR Classic) kiểm tra lại lần cuối trước khi điều khiển phanh/lái thật.

---

### Vòng 4: Góc Nhìn Mở Rộng — Mô Hình Dữ Liệu SOA, Lưu Trữ, OTA & Debug

**Câu 9 (Senior hỏi):** *"Trong `ara::com` có 3 khái niệm là **Method**, **Event** và **Field**. Nếu so với MQTT/gRPC hay lập trình hướng đối tượng bình thường, em phân biệt **Event** và **Field** sao cho đúng?"*
* **Gợi ý trả lời ghi điểm:**
  * **Method** giống RPC (gọi hàm từ xa, có thể trả về kết quả *Request/Response* hoặc bắn đi không chờ *Fire & Forget*).
  * **Event** chỉ là sự kiện phát đi tại thời điểm xảy ra (ví dụ vừa phát hiện vật cản) — app nào lúc đó chưa đăng ký thì không thấy lại dữ liệu cũ.
  * Còn **Field** là một trạng thái lưu giữ lâu dài (stateful — ví dụ chế độ lái `Eco/Sport` hay độ sáng màn hình): ngoài việc thông báo khi thay đổi (Notifier), Consumer mới khởi động lên có thể chủ động gọi **Getter** để hỏi giá trị hiện tại hoặc **Setter** để yêu cầu đổi trạng thái.

**Câu 10 (Senior hỏi):** *"Khi Consumer gọi một Method bất đồng bộ trên `ara::com` trả về `ara::core::Future`, nếu em cứ gọi `.get` đứng chờ ngay tại chỗ thì có nguy cơ gì cho ứng dụng?"*
* **Gợi ý trả lời ghi điểm:**
  * Gọi `.get` làm luồng hiện tại bị chặn (*blocking*) cho tới khi mạng trả lời hoặc hết timeout; nếu Service Provider ở bên ECU khác bị treo hoặc rớt mạng, luồng giao diện/xử lý chính trên Consumer sẽ đứng khựng theo và có thể bị `PHM` đánh lỗi trễ hạn (*Deadline Violation*).
  * Cách viết chuẩn là gắn callback xử lý kết quả bất đồng bộ (như `.then`) hoặc kiểm tra trạng thái sẵn sàng của `Future` trước khi lấy dữ liệu, giữ cho vòng lặp chính luôn phản hồi mượt.

**Câu 11 (Senior hỏi):** *"Trên Linux dùng `fopen`/`fwrite` ghi file cấu hình xuống ổ eMMC/UFS, nếu xe đang ghi dở mà mất điện thì file rất dễ bị hỏng (corrupted). Tầng lưu trữ **Persistency (`ara::per`)** của Adaptive xử lý chuyện này thế nào?"*
* **Gợi ý trả lời ghi điểm:**
  * `ara::per` cung cấp cơ chế cập nhật nguyên tử (*Atomic Update* — kiểu *Key-Value Storage* hoặc *File Proxy*): dữ liệu mới không bao giờ ghi đè trực tiếp lên file đang sống, mà được ghi vào một bản nháp tạm kèm kiểm tra toàn vẹn rồi mới đổi trỏ sang bản mới ở bước cuối cùng. Nhờ vậy nếu cúp điện giữa chừng, hệ thống khởi động lại vẫn đọc được dữ liệu cũ nguyên vẹn.

**Câu 12 (Senior hỏi):** *"Trên Linux nhúng hay dùng `RAUC` hoặc `Mender` để cập nhật OTA. Sang AUTOSAR Adaptive, module **`ara::ucm`** đóng vai trò gì trong chuỗi cập nhật phần mềm trên xe?"*
* **Gợi ý trả lời ghi điểm:**
  * **`ara::ucm` (Update and Configuration Management)** là trình quản lý cập nhật chuẩn hóa cho toàn cụm SoC Adaptive: tiếp nhận gói phần mềm (Software Package), kiểm tra chữ ký số xác thực, kiểm tra sự tương thích giữa các phiên bản app phụ thuộc lẫn nhau trong Manifest, cài đặt chuyển vùng A/B an toàn và hỗ trợ **Rollback** quay về bản cũ nếu bản mới khởi động thất bại.

**Câu 13 (Senior hỏi):** *"Làm C++ trên Linux em hay dùng `printf` hoặc `syslog` in chuỗi log ra terminal để debug. Vì sao trên AUTOSAR Adaptive lại dùng chuẩn **DLT (Diagnostic Log and Trace)** thay cho in chuỗi text thuần?"*
* **Gợi ý trả lời ghi điểm:**
  * Trên xe có hàng chục tiến trình chạy song song phát sinh rất nhiều log, nếu tiến trình nào cũng format chuỗi text dài qua `printf` rồi đẩy qua mạng Ethernet/UART sẽ tốn CPU và nghẽn băng thông.
  * **DLT** hỗ trợ chế độ truyền nhị phân gọn nhẹ (Non-Verbose Mode): ECU chỉ gửi ID thông điệp + tham số thô (vài byte), còn công cụ DLT Viewer trên máy tính sẽ tự ghép ID với file mô tả (ARXML/FIBEX) để hiển thị thành câu tiếng Anh hoàn chỉnh cho kỹ sư đọc.

**Câu 14 (Senior hỏi):** *"Nếu máy chẩn đoán bên ngoài muốn kích hoạt một bài kiểm tra tự động (UDS `RoutineControl 0x31`) trên một app chạy AUTOSAR Adaptive, luồng đi từ cổng Ethernet vào app như thế nào?"*
* **Gợi ý trả lời ghi điểm:**
  * Gói UDS đi qua Ethernet dưới dạng **DoIP** vào tiến trình **Diagnostic Manager (`ara::diag`)**. `ara::diag` giải mã dịch vụ `0x31` cùng Routine ID tương ứng, rồi gọi tới đúng hàm **Method** mà ứng dụng Adaptive đã đăng ký cung cấp cho Diagnostic Service Interface đó để thực thi và trả kết quả phản hồi ngược lại cho máy chẩn đoán.

## 13. Hands-on Exercise: Mô phỏng SOA với iceoryx

Nếu bạn chưa có bộ Toolchain trả phí (Vector/EB), bạn có thể mô phỏng `ara::com` IPC bằng thư viện mã nguồn mở **Eclipse iceoryx** (Zero-copy IPC).

**Chuẩn bị:** Môi trường Linux (Ubuntu), cài đặt g++, cmake, git.

1. **Clone iceoryx:**
```bash
git clone https://github.com/eclipse-iceoryx/iceoryx.git
cd iceoryx
cmake -Bbuild -Hiceoryx_meta -DBUILD_TESTING=OFF
cmake --build build
sudo cmake --build build --target install
```

2. **Chạy RouDi (Daemon quản lý shared memory - Tương đương Service Registry):**
```bash
iox-roudi
```

3. **Mô phỏng Publisher (C++ - Provider):**
```cpp
// Tạo file publisher.cpp
#include "iceoryx_posh/popo/publisher.hpp"
#include "iceoryx_posh/runtime/posh_runtime.hpp"
#include <iostream>

struct RadarData { double distance; double speed; };

int main() {
    iox::runtime::PoshRuntime::initRuntime("radar_app");
    iox::popo::Publisher<RadarData> publisher({"Sensor", "Radar", "Front"});

    while (true) {
        publisher.loan().and_then([&](auto& sample) {
            sample->distance = 50.5;
            sample->speed = 100.0;
            sample.publish();
            std::cout << "Published radar data" << std::endl;
        });
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
```

4. **Mô phỏng Subscriber (C++ - Consumer):**
```cpp
// Tạo file subscriber.cpp
#include "iceoryx_posh/popo/subscriber.hpp"
#include "iceoryx_posh/runtime/posh_runtime.hpp"
#include <iostream>

struct RadarData { double distance; double speed; };

int main() {
    iox::runtime::PoshRuntime::initRuntime("adas_app");
    iox::popo::Subscriber<RadarData> subscriber({"Sensor", "Radar", "Front"});
    subscriber.subscribe();

    while (true) {
        subscriber.take().and_then([](auto& sample) {
            std::cout << "Received distance: " << sample->distance 
                      << " speed: " << sample->speed << std::endl;
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}
```
*Ghi chú: Biên dịch 2 file trên liên kết với thư viện `iceoryx_posh` và `iceoryx_hoofs`.*

---
*Tài liệu này được soạn thảo dựa trên kinh nghiệm thực tiễn và chuẩn mực AUTOSAR Foundation/Adaptive Platform mới nhất.*
