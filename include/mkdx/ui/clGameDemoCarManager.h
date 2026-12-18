// ---------------------------------------------------------------------------
// clGameDemoCarManager.h - demo car manager (group clGameDemoCarManager)
//
// One object: a vtable pointer, one int, eight 0x10-byte slots and eight
// owned pointers. 0x00613250 constructs it, 0x00613330 releases the owners.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// The owned objects expose a virtual slot 0 taking an int (deleting dtor
// shape: the lift calls vtable[0] with argument 1 and then clears the slot).
struct CarOwner {
    virtual void Release(int mode);
};

// One 0x10-byte slot: three ints and a byte, constructed as {-1, 0, 0, 0}.
struct CarSlot {
    int32_t a;                          // +0x0
    int32_t b;                          // +0x4
    int32_t c;                          // +0x8
    uint8_t d;                          // +0xC
};

class clGameDemoCarManager {
public:
    void Construct();                   // 0x00613250
    void Release();                     // 0x00613330

    void *vtable;                       // +0x0 (0x009BB564)
    uint32_t i04;                       // +0x4
    CarSlot slots[8];                   // +0x8
    CarOwner *owners[8];                // +0x88
};

} // namespace mkdx
