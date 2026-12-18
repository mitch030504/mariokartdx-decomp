// ---------------------------------------------------------------------------
// clResultConquestClearBackAnimation.h - result animation object
// (group clResultConquestClearBackAnimation)
//
// RTTI vtable 0x009DB4D0 (this object) and 0x009DAB14 (its base, installed by
// the destructor body). 0x006BF6C0 is the deleting destructor, 0x006BF6F0 the
// destructor body with the MSVC SEH frame.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern int32_t g_eaf02c;               // 0x00EAF02C
extern uint32_t g_a9b438;              // 0x00A9B438

void fn_00403270();                    // 0x00403270
void fn_00885CC0(void *object, int mode);  // 0x00885CC0
void fn_00402CD0(void *object);         // 0x00402CD0
void FreeMemory(void *block);          // [0x00943480] (operator delete)

// SEH prologue/epilogue of 0x006BF6F0, modelled: the guest chains a frame
// through fs:[0] with handler 0x009151B5 and the cookie at 0x00A57ABC.
struct ScopedSehFrame {
    explicit ScopedSehFrame(uint32_t cookie) : saved(cookie) {}
    ~ScopedSehFrame() {}
    uint32_t saved;
};

// The object at +0x58: one method is reached at vtable +0x14.
struct Embedded58 {
    virtual int Call14(int arg1, int arg2);
};

// Helper owned through +0x84 (shared-pointer pair with the +0x88 record).
struct AnimHelper {
    int32_t strong;                   // +0x0
    int32_t weak;                     // +0x4
    void *sub08;                      // +0x8
    uint8_t pad0C[0x4C];               // +0xC..0x58
    Embedded58 obj58;                 // +0x58
    uint8_t pad5C[0x18];               // +0x5C..0x74
    uint8_t b74;                      // +0x74
};

// Weak record at +0x88.
struct RefCounted {
    int32_t strong;                   // +0x0
    int32_t weak;                     // +0x4
};

class clResultConquestClearBackAnimation {
public:
    void Release(bool deleting);       // 0x006BF6C0 - deleting destructor
    ~clResultConquestClearBackAnimation();  // 0x006BF6F0 - destructor body

    void *vtable;                      // +0x0 (0x009DB4D0, base 0x009DAB14)
    AnimHelper *sub84;                 // +0x84
    RefCounted *p88;                   // +0x88
};

} // namespace mkdx
