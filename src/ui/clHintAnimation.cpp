// ---------------------------------------------------------------------------
// clHintAnimation.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHintAnimation.h"
#include "mkdx/ui/clAreaSelectAnimation.h"
namespace mkdx {
// 0x006B4C30 - deleting destructor wrapper: runs the destructor body and,
// when bit 0 of the argument is set, decrements [0x00EAF02C] and frees.
// @lift 006B4C30
// @this esi
// @class clHintAnimation
// @branches 1
// @indirect 1
void clHintAnimation::Release(bool deleting)
{
    this->~clHintAnimation();        // 0x006B4C60
    if (deleting) {
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(this);            // [0x00943480]
    }
}
// 0x006B4C60 - destructor body (object in [ebp+8], kept in ESI): vtable
// 0x009DAB2C, releases +0xA0 and +0xA4 (each a refcounted block whose first
// dword is its own strong pointer), then destroys +0x84 and +0xC and installs
// the base vtable 0x009DAB14.
// @lift 006B4C60
// @this esi
// @class clHintAnimation
// @branches 4
// @indirect 4
clHintAnimation::~clHintAnimation()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x0091572B

    // vtable = 0x009DAB2C (implicit)
    void *block = pA0;               // +0xA0
    if (block != nullptr) {
        void *owned = *reinterpret_cast<void **>(block);
        if (owned != nullptr) {
            fn_004B86A0(owned);      // 0x004B86A0
            --g_liveBlockCount;      // 0x00EAF02C
            FreeMemory(owned);       // [0x00943480]
            *reinterpret_cast<void **>(block) = nullptr;
        }
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(block);           // [0x00943480]
        pA0 = nullptr;               // +0xA0
    }
    block = pA4;                    // +0xA4
    if (block != nullptr) {
        void *owned = *reinterpret_cast<void **>(block);
        if (owned != nullptr) {
            fn_004B86A0(owned);      // 0x004B86A0
            --g_liveBlockCount;      // 0x00EAF02C
            FreeMemory(owned);       // [0x00943480]
            *reinterpret_cast<void **>(block) = nullptr;
        }
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(block);           // [0x00943480]
        pA4 = nullptr;               // +0xA4
    }
    DestroySequenceVector(static_cast<uint8_t *>(static_cast<void *>(this)) + 0x98, 4, 2, reinterpret_cast<void *>(0x004BA390));  // 0x008C69E3
    fn_00606C50(static_cast<uint8_t *>(static_cast<void *>(this)) + 0x8C);  // 0x00606C50
    // vtable = 0x009DAB14 (base, implicit)
    fn_0060D900(static_cast<uint8_t *>(static_cast<void *>(this)) + 0x84);  // 0x0060D900
    fn_00402CD0(static_cast<uint8_t *>(static_cast<void *>(this)) + 0x0C);  // 0x00402CD0
}
// 0x006B4EF0 - per-frame update (this in ECX, kept in EBX): runs the two
// +0xA0/+0xA4 helper objects, dispatches vtable slot 2 and steps the +0x94
// state machine (1 -> 2 -> 3 -> 4) that drives the +0x64 embedded object.
// @lift 006B4EF0
// @this ebx
// @class clHintAnimation
// @branches 11
// @indirect 4
void clHintAnimation::Update()
{
    fn_004B8C30(*reinterpret_cast<void **>(pA0));  // +0xA0, 0x004B8C30
    fn_004B8C30(*reinterpret_cast<void **>(pA4));  // +0xA4, 0x004B8C30

    bool active = reinterpret_cast<HintVtable *>(this)->Slot2();  // vtable +0x8
    if (!active)
        return;

    int32_t state = i94;             // +0x94
    --state;
    AreaSelectGlobal *scene = g_ec2a08;  // 0x00EC2A08
    if (state == 0) {               // original state 1
        sub64.Call14(0x0E474D4E, 1);     // +0x64, vtable +0x14
        f04 = 0.0f;                 // +0x4
        b08 = 1;                    // +0x8
        i94 = 2;                    // +0x94
        if (g_ec2a34 != nullptr)     // 0x00EC2A34
            fn_004B75D0(g_ec2a34, 0, 4);  // 0x004B75D0
        return;
    }
    --state;
    if (state == 0) {               // original state 2
        scene->b165 = 1;            // +0x165
        uint8_t flag = fn_006CAF80(g_eaee60);  // 0x006CAF80 (this in EDI, returns AL)
        bool inRange = true;
        if (f04 < static_cast<float>(g_a17a20)) {  // 0x00A17A20 (fcomp)
            if (f04 < static_cast<float>(g_a17738) || flag == 0)  // 0x00A17738
                inRange = false;
        }
        if (inRange) {
            sub64.Call14(0x0E474D4E, 2);     // +0x64, vtable +0x14
            f04 = 0.0f;             // +0x4
            i94 = 3;                // +0x94
            b08 = 0;                // +0x8
            scene->f16C = 0;        // +0x16C
            if (flag != 0)
                fn_00800C70();      // 0x00800C70
        }
        return;
    }
    --state;
    if (state != 0)                 // original state not 3
        return;
    int r = sub64.Call20(0x0E474D4E);  // +0x64, vtable +0x20
    if (r == 2 || r == 4)
        i94 = 4;                    // +0x94
}
// 0x006B5040 - table dispatch (this in ECX, kept in ESI): calls vtable slot 2
// and, when it returns true and +0x14 is non-null, tail-calls 0x00885AD0.
// @lift 006B5040
// @this esi
// @class clHintAnimation
// @branches 2
// @indirect 1
void clHintAnimation::TableDispatch()
{
    bool r = reinterpret_cast<HintVtable *>(this)->Slot2();  // vtable +0x8
    if (!r)
        return;
    void *target = p14;             // +0x14
    if (target == nullptr)
        return;
    fn_00885AD0(target);            // 0x00885AD0
}
// 0x006B5060 - vtable slot 2 predicate: true only when +0x80, both +0xA0/
// +0xA4 owners' +0x40 bytes and both +0x98/+0x9C +0x38 bytes are all non-zero.
// @lift 006B5060
// @this ecx
// @class clHintAnimation
// @branches 5
// @indirect 0
// @delegated 0x38
bool clHintAnimation::IsReady()
{
    if (b80 == 0)                   // +0x80
        return false;
    uint8_t *o = static_cast<uint8_t *>(*reinterpret_cast<void **>(pA0));  // +0xA0
    if (o[0x40] == 0)
        return false;
    o = static_cast<uint8_t *>(*reinterpret_cast<void **>(pA4));  // +0xA4
    if (o[0x40] == 0)
        return false;
    o = static_cast<uint8_t *>(p98);  // +0x98
    if (o[0x38] == 0)
        return false;
    o = static_cast<uint8_t *>(p9C);  // +0x9C
    if (o[0x38] == 0)
        return false;
    return true;
}
}
