// ---------------------------------------------------------------------------
// clHintAnimation.h - hint animation task (group clHintAnimation)
//
// RTTI vtable 0x009DAB2C, base 0x009DAB14. Five assigned bodies: deleting
// destructor, destructor body, the update, a table dispatch and a predicate.
// Field roles beyond the accessed offsets are not established.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "seh_model.h"

namespace mkdx {

extern void *g_eaee60;                 // 0x00EAEE60
extern double g_a17a20;                // 0x00A17A20
extern double g_a17738;                // 0x00A17738
extern void *g_ec2a34;                 // 0x00EC2A34

void fn_004B8C30(void *object);        // 0x004B8C30
uint8_t fn_006CAF80(void *object);    // 0x006CAF80 (this in EDI)
void fn_00800C70();                   // 0x00800C70
void fn_004B75D0(void *object, int a, int b);  // 0x004B75D0
void fn_00885AD0(void *object);        // 0x00885AD0
void fn_004B86A0(void *object);        // 0x004B86A0
void DestroySequenceVector(void *object, int a, int b, void *c);  // 0x008C69E3
void fn_0060D900(void *object);        // 0x0060D900
void fn_00402CD0(void *object);        // 0x00402CD0
void FreeMemory(void *block);          // [0x00943480]

// The +0x64 embedded object's vtable entries reached by the update.
struct Embedded64 {
    virtual int Call14(int a, int b);  // vtable +0x14
    virtual int Call20(int a);        // vtable +0x20
};

// The object the update's vtable slot 2 runs on (model of the guest vtable).
struct HintVtable {
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Slot2();
};

class clHintAnimation {
public:
    void Release(bool deleting);       // 0x006B4C30 - deleting destructor
    ~clHintAnimation();                // 0x006B4C60 - destructor body
    void Update();                     // 0x006B4EF0
    void TableDispatch();              // 0x006B5040
    bool IsReady();                    // 0x006B5060 - vtable slot 2

    void *vtable;                      // +0x0 (0x009DAB2C, base 0x009DAB14)
    float f04;                         // +0x4
    uint8_t b08;                       // +0x8
    Embedded64 sub64;                  // +0x64
    uint8_t b80;                       // +0x80
    void *p14;                         // +0x14
    int32_t i94;                       // +0x94
    void *p98;                         // +0x98
    void *p9C;                         // +0x9C
    void *pA0;                         // +0xA0
    void *pA4;                         // +0xA4
};

} // namespace mkdx
