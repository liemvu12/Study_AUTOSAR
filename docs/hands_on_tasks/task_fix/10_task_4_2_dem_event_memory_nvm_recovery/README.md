# Task 4.2: Khôi Phục & Lưu Trữ `priMemEventBuffer[]` Qua NvM/Flash Trong DEM

## 1. Bối Cảnh & Vấn Đề Phát Hiện
Trong mã nguồn gốc của dự án `as`:
- `Dem_Init()` chỉ gọi `copyNvmMirror()` để khôi phục `priMemFreezeFrameBuffer[]` (`FreezeFrameBlockId`) và `priMemAgingBuffer[]` (`HealingBlockId`) từ NvM RAM Mirror.
- Vùng đệm `priMemEventBuffer[]` (lưu `eventId`, `occurrence`, `eventStatusExtended`, `confirmationCounter`) **chưa có NvM Block riêng**, dẫn đến khi mất nguồn hoàn toàn (Cold Boot), `priMemEventBuffer[]` bị rỗng và `mergeEventStatusRec()` không có dữ liệu lịch sử từ Flash để khôi phục lên `eventStatusBuffer[]`.

---

## 2. Giải Pháp Theo Chuẩn `rule.md` (Source of Truth $\rightarrow$ ArGen $\rightarrow$ Static BSW)

1. **Source of Truth ([autosar.arxml](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.application/common/autosar.arxml)):**
   - Thêm `<Block Name="DemEvent" BlockSize="104" ... />` trong `<Fee><BlockList>`.
   - Thêm `<Block Name="DemEvent" NvramDeviceId="Fee" SelectBlockForReadall="True" BlockUseCrc="True" BlockCRCType="Crc16">` chứa `<Struct ArraySize="12" IsArray="True" Name="EventRec">` (`eventId`, `occurrence`, `eventStatusExtended`, `confirmationCounter`, `checksum`) trong `<NvM><BlockList>`.
   - Thêm thuộc tính `NvMEventBlock="DemEvent"` vào `<Dem><General ... />`.
2. **Code Generator ([GenDem.py](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.tool/config.infrastructure.system/argen/GenDem.py)):**
   - Sinh `#define EventMirrorBuffer ((void*)&NvM_Block_DemEvent_DataGroup_RAM)` trong `Dem_Cfg.h`.
   - Sinh `const NvM_BlockIdType EventBlockId = NVM_BLOCK_ID_DemEvent;` trong `Dem_Cfg.c`.
3. **Static BSW ([Dem.c](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c)):**
   - Khai báo `EventBlockId` ([`L224`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L224)) và `EventIsModified` ([`L251`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L251)) dưới `#ifdef USE_NVM`.
   - Trong `Dem_Init()` ([`L2488`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2488)): gọi `copyNvmMirror(EventBlockId, (uint8*)priMemEventBuffer, (const uint8*)EventMirrorBuffer, sizeof(priMemEventBuffer))` trước vòng lặp `mergeEventStatusRec()`.
   - Bật `EventIsModified = TRUE` trong `deleteEventPriMem()` ([`L1353`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L1353)) và `storeEventEvtMem()` ([`L1376`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L1376)).
   - Trong `Dem_MainFunction()` ([`L2625-L2626`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L2625-L2626)): gọi `storeEventRecPerMem(EventBlockId)` ([`L1646`](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/as/com/as.infrastructure/diagnostic/Dem/Dem.c#L1646)) dùng `memcmp()` để chỉ ghi xuống Flash qua `writeNvmMirror()` khi dữ liệu thực sự thay đổi.

---

## 3. Artifacts Trong Thư Mục Này
- [fix.diff](file:///C:/Users/liem.vu/Liem.vuOD/Study_AUTOSAR-main/docs/hands_on_tasks/task_fix/10_task_4_2_dem_event_memory_nvm_recovery/fix.diff): Bản vá unified diff của 3 tệp nguồn.
- `src_before/`: Mã nguồn gốc trước khi sửa (`autosar.arxml`, `GenDem.py`, `Dem.c`).
- `src_after/`: Mã nguồn sau khi sửa.

---

## 4. Trạng Thái Kiểm Chứng
- **ArGen (`stm32f107vc` / `ascore`):** Sinh thành công `Fee_Cfg.h` (`FEE_BLOCK_NUM_DemEvent`), `Dem_Cfg.h` (`EventMirrorBuffer`), `Dem_Cfg.c` (`EventBlockId`), `NvM_Cfg.c` (`NvM_Block_DemEvent_DataGroup_RAM`).
- **Biên dịch C:** `Dem.c`, `NvM.c`, `MemIf.c` biên dịch sạch 0 lỗi khi bật `DEM`/`NVM`/`MEMIF`/`CRC` trong `SConscript` (`Fee.c` dừng do `stm32f107vc` chưa có `Fee_Memory_Cfg.h`). Build mặc định `stm32f107vc` (`ascore`) link thành công ra `stm32f107vc.exe`.
- **Runtime:** Chưa chạy thực tế trên QEMU/board trong môi trường hiện tại (`lm3s6965evb` vướng `GenOS.py` `KeyError: 'Name'`; `posix` thiếu `lwip-contrib`/`gtk+-3.0`).
