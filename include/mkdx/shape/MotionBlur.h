// ---------------------------------------------------------------------------
// MotionBlur.h - MotionBlur object (group MotionBlur, 2 functions)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// No type-corpus entry; members are named from the lift only (LIKELY).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

// Global allocator interface used by the shape objects ([0xEC2B50]). Only
// the slots the lift calls are declared; offsets are guest vtable offsets.
struct ShapeAllocator {
    virtual void Slot0();                        // vtable +0x00
    virtual void *Allocate(uint32_t size, int arg); // vtable +0x04
    virtual void Release(void *block, int arg);   // vtable +0x08
};

// Second global interface ([0xEC2B68]) used for the small owned members. It
// is a different class from ShapeAllocator: its +0x08 slot takes no argument
// at these call sites.
struct ShapePool {
    virtual void Slot0();       // vtable +0x00
    virtual void Slot1();       // vtable +0x04
    virtual void Release();     // vtable +0x08
    virtual void Slot3();       // vtable +0x0C
    virtual void Slot4();       // vtable +0x10
    virtual void Slot5();       // vtable +0x14
    virtual void Slot6();       // vtable +0x18
    virtual void Slot7();       // vtable +0x1C
    virtual void Slot8();       // vtable +0x20
    virtual void Slot9();       // vtable +0x24
    virtual void Slot10();      // vtable +0x28
    virtual void Slot11();      // vtable +0x2C
    virtual void Slot12();      // vtable +0x30
    virtual void Slot13();      // vtable +0x34
    virtual void Slot14();      // vtable +0x38
};

extern ShapeAllocator *g_shapeAllocator;    // 0x00EC2B50
extern ShapePool *g_shapePool;              // 0x00EC2B68
extern uint32_t g_shapeBytes;               // 0x00EC2B28

class MotionBlur {
public:
    ~MotionBlur();                  // 0x0089CDC0 (this in ESI)
    MotionBlur *Delete(bool flag);   // 0x0089CE30 (vtable 0x00A1659C)

    uint32_t field04;       // +0x04
    uint32_t field08;       // +0x08
    uint32_t field0C;       // +0x0C
    uint32_t field10;       // +0x10
    uint32_t field14;       // +0x14
};

} // namespace mkdx::shape
