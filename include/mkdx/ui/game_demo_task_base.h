// ---------------------------------------------------------------------------
// game_demo_task_base.h - shared shape of the clGameDemoTask_Cxx objects
// (groups clGameDemoTask_C13 and clGameDemoTask_C24)
//
// The two classes are byte-for-byte the same shape; they differ only in the
// vtable literal, the [0x00A958xx] global and the RTTI name. The layout below
// is exactly the offsets the assigned lifts touch.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern int32_t g_eaf02c;                // 0x00EAF02C
extern uint32_t g_a95850;               // 0x00A95850
extern uint32_t g_a95880;               // 0x00A95880

void fn_00613920();                     // 0x00613920 - base destructor
void fn_00613DA0();                     // 0x00613DA0
void fn_00613E10();                     // 0x00613E10
void FreeMemory(void *block);           // [0x00943480] (operator delete)

// The object embedded at +0x58 of the +0x50 holder. Only two vtable entries
// are reached: +0x14 (two arguments) and +0x20 (one argument). The names say
// where they are called from, not what they do.
struct Embedded58 {
    virtual int Call14(int arg1, int arg2);    // vtable +0x14
    virtual int Call20(int arg1);              // vtable +0x20
};

struct Holder50 {
    uint8_t pad00[0x58];               // +0x0..0x58
    Embedded58 obj58;                 // +0x58
};

// The 0x14-byte stack descriptor passed to 0x00613370 / 0x0067C350 / 0x0068A1E0.
struct DemoItem {
    uint32_t f0;                       // +0x0
    uint32_t f4;                       // +0x4
    uint32_t f8;                       // +0x8 (a word in some stores)
    float fC;                          // +0xC
    float f10;                         // +0x10
};

// Panel object owned at +0x44. Only four guest vtable entries are reached;
// the declaration order below is not the guest order.
struct DemoPanel {
    virtual int Call08();              // guest vtable +0x08
    virtual int Call10(void *arg);      // guest vtable +0x10
    virtual int Call3C();              // guest vtable +0x3C
    virtual double Call44();           // guest vtable +0x44
};

// Fields only; every concrete subclass below gets its own four methods,
// because each body uses the object's vtable and global.
class GameDemoTaskBase {
public:
    void *vtable;                      // +0x0
    uint8_t b18;                       // +0x18
    uint32_t i38;                      // +0x38
    uint32_t i3C;                      // +0x3C
    Holder50 *sub50;                   // +0x50
    void *p54;                         // +0x54
};

} // namespace mkdx
