# 08. AUTOSAR Adaptive Platform Overview Masterclass
## Masterclass Kỹ Nghệ: Nền Tảng AUTOSAR Adaptive Platform, Kiến Trúc Hướng Dịch Vụ SOA, ara::com, Execution Management, SOME/IP Protocol & Mô Phỏng C++ iceoryx

> **Ngôn ngữ:** Tiếng Việt Kỹ Nghệ Chuẩn Mực  
> **Cấp độ:** Universal Learning Resource (Từ Classic BSW Engineer đến Adaptive HPC Architect)  
> **Tiêu chuẩn tham chiếu:** AUTOSAR Adaptive Platform Release R22-11 / R20-11 (`AUTOSAR_EXP_AdaptivePlatformOverview`)  
> **Mã nguồn đối chiếu trong kho `as`:** [`vsomeip.py`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/as.one.py/pyas/vsomeip.py), [`SD.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/SD/SD.c), [`RPmsg/readme.md`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/RPmsg/readme.md), [`aslinux/makefile`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/aslinux/makefile), [`cppapp.cpp`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/ascore/app/cppapp.cpp)  
> **Vị trí tài liệu:** [`docs/theory/08_AUTOSAR_Adaptive_Platform_Overview.md`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/docs/theory/08_AUTOSAR_Adaptive_Platform_Overview.md)  

> [!NOTE]
> **Phân Định Chuẩn Mực AUTOSAR Adaptive vs Codebase Dự Án `as`:**  
> Middleware C++ `ara::*` (`ara::com`, `ara::exec`, `ara::per`, `ara::diag`, `ara::ucm`, `ara::phm`) thuộc nền tảng AUTOSAR Adaptive **không được cài đặt hoàn chỉnh** trong kho `as` (vốn là AUTOSAR Classic). Tuy nhiên, `as` có sẵn **3 mảnh ghép thực tế** nối trực tiếp với các khái niệm của chuyên đề này: (1) Bộ mã hóa/giải mã SOME/IP & SD tại [`pyas/vsomeip.py`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/as.one.py/pyas/vsomeip.py) + module C [`SD.c`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/SD/SD.c); (2) Kiến trúc hỗn hợp Classic $\leftrightarrow$ Embedded Linux qua [`RPmsg` / `VirtQ` / `aslinux`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/aslinux/makefile); và (3) Thử nghiệm C++ heap (`new`/`delete`) tại [`cppapp.cpp`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/ascore/app/cppapp.cpp).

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
12. [Bộ 30 Câu Hỏi Phỏng Vấn Kỹ Sư AUTOSAR Adaptive Platform](#12-interview-qa--30-câu-hỏi-phỏng-vấn-kỹ-sư-autosar-adaptive)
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
   Tại [`as/com/as.tool/as.one.py/pyas/vsomeip.py: L43-L98`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/as.one.py/pyas/vsomeip.py#L43-L98), cấu trúc 16-byte SOME/IP header chuẩn công nghiệp được hiện thực hóa bằng dịch bit Big-Endian trực tiếp:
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
   *(Chú ý dòng `L64`: `((event>>8)|0x80)&0xFF` bật bit MSB của Method ID lên `1` để phân biệt Notification/Event với Method RPC theo đúng đặc tả SOME/IP! Lớp `SDMessage` từ `L152-L209` dùng `VSOMEIP_SD_SERVICE=0xFFFF`, `VSOMEIP_SD_METHOD=0x8100` để giải mã các SD Entry Type `[0, 1, 6, 7]`: FindService, OfferService, SubscribeEventgroup, SubscribeEventgroupAck).*

2. **Tích hợp `vsomeip` SD & Module Classic `SD` (`SD.c`, `SD_Cfg.c`):**  
   * Tệp [`vsomeip/SConscript: L10-L23`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/vsomeip/SConscript#L10-L23) kéo mã nguồn C++ `service_discovery/src/*.cpp`, còn [`SD.c: L81-L112`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/SD/SD.c#L81-L112) cung cấp lệnh shell `sd find <id>` / `sd offer <id>` gọi `Sd_ClientServiceSetState` và `Sd_ServerServiceSetState` dùng cấu hình timer (`InitialFindDelayMax_ms`, `InitialOfferRepetitionBaseDelay_ms`, `OfferCyclicDelay_ms = 2000`) trong [`SD_Cfg.c: L25-L49`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.application/common/config/SD_Cfg.c#L25-L49).

3. **Cầu nối Kiến trúc Hỗn hợp Classic AUTOSAR $\leftrightarrow$ Embedded Linux (`aslinux` & `RPmsg`/`VirtQ`):**  
   Trong thực tế dự án `as`, nhánh [`as/release/aslinux/`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/aslinux/makefile) minh họa mô hình Asymmetric Multiprocessing (AMP): lõi vi điều khiển thời gian thực (M3) chạy AUTOSAR Classic kết nối với lõi vi xử lý chạy Linux (A9) qua bộ nhớ dùng chung `VirtQ` / `RPmsg` (`r_ring` và `w_ring` tại [`RPmsg/readme.md: L36-L46`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/communication/RPmsg/readme.md#L36-L46), được khởi tạo trong `EcuM_AL_DriverInitOne()` tại [`EcuM_Callout_Stubs.c: L285-L296`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/system/EcuM/EcuM_Callout_Stubs.c#L285-L296)). Bên phía Linux, kernel driver ảo RPmsg/CAN và plugin [`automotive-message-broker`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/aslinux/automotive-message-broker/plugins/autosar/autosarplugin.cpp) nhận tín hiệu từ AUTOSAR Classic đưa lên tầng ứng dụng Linux/IVI.

4. **Chạy C++ (`new`/`delete`) trên `ascore` (`cppapp.cpp`):**  
   Khác với chuẩn Classic thuần C, dự án `as` thử nghiệm khả năng liên kết C++ ở [`as/release/ascore/app/cppapp.cpp: L50-L58`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/release/ascore/app/cppapp.cpp#L50-L58) với `new` / `delete` qua heap `CLIB_ASHEAP` (chỉ phục vụ nghiên cứu, không dùng cho code đạt chuẩn an toàn ASIL).

---

## 12. Interview Q&A — 30 Câu Hỏi Phỏng Vấn Kỹ Sư AUTOSAR Adaptive

*Phần này tập trung vào các câu hỏi thường gặp trong phỏng vấn vị trí Senior/Architect.*

1. **Câu hỏi:** Khác biệt cốt lõi nhất giữa AUTOSAR Classic và Adaptive là gì?
   **Trả lời:** Classic dựa trên kiến trúc hướng tín hiệu (Signal-based), cấu hình tĩnh (static build) và hệ điều hành thời gian thực OSEK. Adaptive dựa trên kiến trúc hướng dịch vụ (SOA), cấu hình động (dynamic deployment, manifest) và chạy trên hệ điều hành POSIX.
2. **Câu hỏi:** Giải thích mô hình Proxy-Skeleton trong ara::com?
   **Trả lời:** Skeleton là khung sườn do Service Provider implement để cung cấp dịch vụ. Proxy là đại diện (client-side stub) mà Consumer khởi tạo để gọi dịch vụ từ xa như thể nó là object cục bộ. `ara::com` ẩn đi quá trình IPC/Network.
3. **Câu hỏi:** SOME/IP là gì? Tại sao không dùng HTTP/REST cho ô tô?
   **Trả lời:** SOME/IP tối ưu hóa cho Automotive với header nhỏ, hỗ trợ Multicast (Publish/Subscribe), serialization nhị phân, tiết kiệm băng thông và tài nguyên hơn hẳn chuỗi JSON/HTTP.
4. **Câu hỏi:** Làm sao một Consumer biết Provider đang ở IP nào?
   **Trả lời:** Thông qua SOME/IP-SD (Service Discovery). Provider gửi bản tin `OfferService` (Multicast). Consumer lắng nghe hoặc gửi chủ động `FindService`.
5. **Câu hỏi:** C++14/17 mang lại lợi ích gì cho Adaptive so với C trong Classic?
   **Trả lời:** Hỗ trợ OOP mạnh mẽ, RAII để quản lý tài nguyên an toàn, STL, smart pointers (tránh rò rỉ bộ nhớ), template meta-programming, và threading tiêu chuẩn phù hợp với hệ thống lớn như AI, ADAS.
6. **Câu hỏi:** Execution Manifest chứa những gì?
   **Trả lời:** Cấu hình runtime của Application: tên process, quyền (capabilities), CPU core affinity, scheduling policy, dependency (app nào khởi động trước), và định nghĩa các service port.
7. **Câu hỏi:** `ara::exec` khác gì AUTOSAR OS Task?
   **Trả lời:** OS Task quản lý bởi OSEK Scheduler, cấu hình tĩnh chung file. `ara::exec` quản lý các tiến trình POSIX độc lập (Process), không gian địa chỉ riêng biệt (MMU).
8. **Câu hỏi:** Làm thế nào để thực hiện OTA trong Adaptive?
   **Trả lời:** Sử dụng module `ara::ucm` (Update and Configuration Management). Nó nhận package phần mềm, kiểm tra chữ ký (Signature), cài đặt an toàn, và cập nhật manifest.
9. **Câu hỏi:** DoIP khác gì CAN-TP trong Diagnostics?
   **Trả lời:** CAN-TP chia nhỏ UDS payload thành các frame CAN 8 byte. DoIP bọc toàn bộ UDS payload (có thể đến MB) vào TCP/IP stream, truyền tốc độ cao qua Ethernet, phục vụ flash ROM kích thước lớn.
10. **Câu hỏi:** Giải thích các hình thức giao tiếp trong SOA?
    **Trả lời:** (1) Fire & Forget (Method không return); (2) Request-Response (Method có return); (3) Publish-Subscribe (Events); (4) Fields (Có Getter/Setter/Notifier).
11. **Câu hỏi:** Trong ara::com, Event khác Field ở điểm nào?
    **Trả lời:** Event chỉ gửi data khi xảy ra sự kiện. Field có trạng thái lưu lại (stateful), Consumer có thể gọi Getter để đọc trạng thái hiện tại, Setter để đổi, hoặc nhận Notify khi trạng thái thay đổi.
12. **Câu hỏi:** Platform Health Management (PHM) làm gì?
    **Trả lời:** Giám sát tiến trình (Alive Supervision - ping định kỳ, Deadline Supervision - giới hạn thời gian thực thi, Logical Supervision - đúng luồng logic). Nó tương tự Watchdog.
13. **Câu hỏi:** Định dạng cấu hình chính trong Adaptive là gì?
    **Trả lời:** ARXML (cấu hình Service Interface, Machine, System) và JSON (thường dùng lúc runtime cho Manifest sau khi compile).
14. **Câu hỏi:** Tại sao cần Identity and Access Management (IAM) trong Adaptive?
    **Trả lời:** POSIX OS cho phép cài thêm app. IAM giới hạn ứng dụng A chỉ được gọi Service B nếu có quyền, ngăn chặn app bị hack can thiệp phanh xe.
15. **Câu hỏi:** Persistency file proxy giải quyết vấn đề gì?
    **Trả lời:** Đảm bảo tính nguyên vẹn dữ liệu (Atomic updates). Nếu hệ thống mất nguồn lúc đang ghi file, dữ liệu cũ không bị hỏng (thường dùng cơ chế write-to-new, swap pointer).
16. **Câu hỏi:** Skeleton tạo bao nhiêu instance?
    **Trả lời:** Tùy ý. Mỗi Service instance có một Instance ID duy nhất trên mạng SOME/IP (ví dụ Camera Trước ID 1, Sau ID 2).
17. **Câu hỏi:** Future/Promise trong C++14 dùng ở đâu trong ara::com?
    **Trả lời:** Dùng cho Request-Response (Method). Skeleton trả về `Future`, Consumer gọi `.get()` để lấy kết quả đồng bộ, hoặc `.then()` để lấy bất đồng bộ.
18. **Câu hỏi:** Làm sao thiết kế hệ thống đảm bảo ASIL-D trên POSIX OS?
    **Trả lời:** Thường không thể. Linux/POSIX khó đạt ASIL-D. Các hệ thống ASIL-D dùng vi điều khiển phụ trợ (Safety MCU) bên cạnh SoC, hoặc dùng OS QNX chuẩn an toàn.
19. **Câu hỏi:** Machine Manifest là gì?
    **Trả lời:** Cấu hình dành riêng cho cái ECU (Machine) đó: Địa chỉ IP, Mac Address, cấu hình VLAN, các cấu hình mạng Ethernet.
20. **Câu hỏi:** Lợi thế của việc chia nhỏ Service Interface?
    **Trả lời:** Tái sử dụng cao. Nhiều Consumer có thể dùng một Service nhỏ thay vì bị kẹp vào khối monolithic khổng lồ, giảm thiểu re-test khi OTA.
21. **Câu hỏi:** Gói tin SOME/IP Payload serialize dạng nào?
    **Trả lời:** Nhị phân (Binary stream), Big-endian hoặc Little-endian (do config). Không có tag tên trường như JSON để tiết kiệm dung lượng.
22. **Câu hỏi:** Khi một app (Consumer) sập, làm sao Provider biết?
    **Trả lời:** Tùy vào TCP/UDP. Nếu TCP, socket bị đóng. Nếu UDP, Provider có thể không biết trừ khi có cơ chế Heartbeat, nhưng SOME/IP-SD daemon ở client sẽ ngừng phản hồi.
23. **Câu hỏi:** Binding trong ara::com nghĩa là gì?
    **Trả lời:** Là cách ara::com ánh xạ xuống giao thức thật. Mặc định là SOME/IP binding, nhưng có thể là DDS binding hoặc IPC binding (nếu app cùng 1 OS).
24. **Câu hỏi:** Sự khác biệt giữa ara::com IPC và Network?
    **Trả lời:** Trong code C++ hoàn toàn giống nhau (ẩn đi). Tuy nhiên cấu hình binding khác nhau: IPC dùng Shared Memory / POSIX message queue nhanh hơn; Network dùng Socket/SOME/IP.
25. **Câu hỏi:** Vòng đời (Lifecycle) của Service Discovery?
    **Trả lời:** Down → Initial Wait Phase → Repetition Phase (gửi Offer liên tục để bù mất mát mạng) → Main Phase (gửi định kỳ chậm lại).
26. **Câu hỏi:** DLT (Diagnostic Log and Trace) trong log có ưu điểm gì?
    **Trả lời:** DLT không lưu chuỗi dài vào bộ nhớ. Nó lưu ID và metadata nhị phân. Công cụ Viewer trên PC sẽ nối ID với chuỗi Text thực tế (qua ARXML/FIBEX) tiết kiệm băng thông mạng.
27. **Câu hỏi:** Nêu khó khăn khi chuyển từ tín hiệu CAN sang SOA?
    **Trả lời:** Mindset thay đổi. Phải phân chia hệ thống theo hành vi (hướng đối tượng) thay vì luồng dữ liệu thô. Cần Gateway dịch từ CAN signal sang SOME/IP event.
28. **Câu hỏi:** Lỗi `ara::core::Result` là gì?
    **Trả lời:** Adaptive dùng `Result<T, ErrorCode>` thay cho C++ Exception (try/catch) vì Exception gây tốn tài nguyên và khó tính toán Worst Case Execution Time (WCET).
29. **Câu hỏi:** Ứng dụng Adaptive được cấp phát tĩnh hay động bộ nhớ?
    **Trả lời:** Cấp phát động (`new`, `malloc`) nhưng khuyến cáo giới hạn ở phase Initializing. Giai đoạn Running hạn chế cấp phát để tránh Memory Fragmentation.
30. **Câu hỏi:** UDS RoutineControl (31) map vào Adaptive thế nào?
    **Trả lời:** Map vào các Method của Diagnostic Service Interface mà Application implement. DM (Diagnostic Manager) gọi Method đó khi có DoIP request.

---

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
