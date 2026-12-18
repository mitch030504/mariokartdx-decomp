// ---------------------------------------------------------------------------
// clAreaSelectAnimation.h - area-select animation object
// (group clAreaSelectAnimation)
//
// RTTI vtable 0x009F6354, base vtable 0x009DAB14. The four assigned functions
// are the deleting destructor, the destructor body, a small vtable slot and
// the per-frame state update. Field roles beyond the offsets are not
// established; shape names are used where the lift does not decide.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "seh_model.h"

namespace mkdx {

extern int32_t g_eaf02c;               // 0x00EAF02C
extern float g_98ce18;                 // 0x0098CE18
extern uint32_t g_a9c8f0[];            // 0x00A9C8F0 - id -> object table

struct AreaSelectGlobal {
    uint8_t pad00[0x165];              // +0x0..0x165
    uint8_t b165;                     // +0x165
    uint8_t pad166[0x6];              // +0x166..0x16C
    uint32_t f16C;                    // +0x16C
};
extern AreaSelectGlobal *g_ec2a08;     // 0x00EC2A08

void fn_00606C50(void *object);        // 0x00606C50
void fn_0060D900(void *object);        // 0x0060D900
void fn_00402CD0(void *object);        // 0x00402CD0
void fn_007732C0();                   // 0x007732C0
void FreeMemory(void *block);          // [0x00943480] (operator delete)

struct Selector64 {
    virtual int Slot8(uint32_t arg);   // vtable +0x20
};

struct Object204 {
    virtual uint8_t Slot1();           // vtable +0x04
};

class clAreaSelectAnimation {
public:
    void Release(bool deleting);       // 0x00772D60 - deleting destructor
    ~clAreaSelectAnimation();          // 0x00772E00 - destructor body
    uint8_t IsEnabled();               // 0x00773030 - vtable slot 2
    void Update();                     // 0x00773240

    void *vtable;                      // +0x0 (0x009F6354, base 0x009DAB14)
    float f04;                         // +0x4
    uint8_t sub0C;                     // +0xC - destroyed by 0x00402CD0
    Selector64 *sub64;                 // +0x64
    uint8_t b80;                       // +0x80
    uint8_t sub84;                     // +0x84 - passed to 0x0060D900
    uint32_t i8C;                      // +0x8C
    uint32_t i94;                      // +0x94
    uint8_t b98;                       // +0x98
    uint8_t b99;                       // +0x99
    uint8_t b9B;                       // +0x9B
    uint32_t table9C[1];              // +0x9C - 9-dword records
    Object204 *sub204;                 // +0x204
};

} // namespace mkdx
