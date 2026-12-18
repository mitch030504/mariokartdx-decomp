// ---------------------------------------------------------------------------
// clUnionKartPopAnimation.h - union-kart pop animation object
// (vtable 0x009DC0B8).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// Minimal polymorphic view of the object at +0x8C.
class PopAnimationTarget {
public:
    virtual void TargetSlot0();
    virtual bool TargetSlot1();        // +0x04
};

class clUnionKartPopAnimation {
public:
    clUnionKartPopAnimation *Release(bool deleteThis); // 0x006C9B70 (slot 0)
    bool Slot2();                                      // 0x006C9D00 ([vtable+0x08])

    uint8_t field80;                   // +0x80  active byte
    uint8_t pad81[0x0B];               // +0x81
    void *field8C;                    // +0x8C  released by the destructor
};

// 0x006C5350 - initialises the sub-objects of the object passed on the stack:
// the shared-pointer at +0xC4, the refcounted object at +0x84 and the
// base object at +0xC (none of them is the function's own `this`).
void ConstructUnionKartPopAnimation(void *object);

} // namespace mkdx
