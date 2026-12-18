// ---------------------------------------------------------------------------
// clQRManager.h - the QR worker singleton at [0x00EC3754].
//
// RTTI clQRManager, vtable 0x00A0E064, 1 slot. Allocated with 0x406C bytes by
// 0x00606A20. Layout from the lift (00805790 ctor / 00805840 dtor) and
// docs/plans/re/camera-qr-okao.md §1.4:
//   +0x0004 QR handle          +0x0008 running flag (word)
//   +0x000A active flag        +0x000C imaging buffer
//   +0x0010 0x2000 text buffer +0x2010 0x2000 published text
//   +0x4010 decode-info fields +0x404C critical section
//   +0x4068 owned heap block
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

extern GuestPtr g_qrWorker;                 // 0x00EC3754

class clQRManager {
public:
    clQRManager();                          // 0x00805790 (this in ESI)
    ~clQRManager();                         // 0x00805840 (dtor body)

    void *vtable;                           // +0x0000 (0x00A0E064)
    void *qrHandle;                         // +0x0004
    u16 runningFlag;                        // +0x0008
    u8 busyFlag09;                          // +0x0009
    u8 activeFlag;                          // +0x000A
    u8 pad0B;                               // +0x000B
    void *imagingBuffer;                    // +0x000C
    u8 textBuffer[0x2000];                  // +0x0010
    u8 publishedText[0x2000];               // +0x2010
    u32 decodeInfo0;                        // +0x4010
    u32 decodeInfo1;                        // +0x4014 (init 9)
    u32 decodeInfo2;                        // +0x4018 (init 5)
    u32 decodeInfo3;                        // +0x401C (init 0x2A)
    u32 decodeInfo4;                        // +0x4020 (init 3)
    u8 pad4024[0x28];                        // +0x4024..0x404C
    u8 decodeLock[0x18];                    // +0x404C (CRITICAL_SECTION)
    u8 pad4064[4];                          // +0x4064..0x4068
    void *ownedBlock68;                     // +0x4068
};

// 0x00606A20 - lazily create the singleton (0x406C bytes).
void CreateQRManager();

// Constructor reached with the object in ESI (0x00805790); a thin name so the
// call site is readable.
void ConstructQRManager(void *memory);

} // namespace mkdx
