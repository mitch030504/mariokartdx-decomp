// ---------------------------------------------------------------------------
// clAreaSelectAnimation.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clAreaSelectAnimation.h"
namespace mkdx {
// 0x00772D60 - deleting destructor (this in ECX, kept in ESI): vtable
// 0x009F6354, destroys +0x204, rebases the vtable to 0x009DAB14, destroys
// +0x84 and +0xC, and when bit 0 of the argument is set decrements
// [0x00EAF02C] and frees the object. SEH frame as in the guest.
// @lift 00772D60
// @this esi
// @class clAreaSelectAnimation
// @branches 1
// @indirect 1
// @extra 0x204,0x84,0xC
void clAreaSelectAnimation::Release(bool deleting)
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x009119C5
    vtable = reinterpret_cast<void *>(0x009F6354);  // +0x0
    fn_00606C50(&sub204);            // 0x00606C50, this = &field204
    vtable = reinterpret_cast<void *>(0x009DAB14);  // +0x0 (base vtable)
    fn_0060D900(&sub84);             // 0x0060D900, this = &field84
    fn_00402CD0(&sub0C);             // 0x00402CD0, this = &field0C
    if (deleting) {
        --g_eaf02c;                  // 0x00EAF02C
        FreeMemory(this);            // [0x00943480] (operator delete)
    }
}
// 0x00772E00 - destructor body (object in [ebp+8], kept in ESI): same three
// sub-object destructions as the deleting destructor, without the free.
// @lift 00772E00
// @this esi
// @class clAreaSelectAnimation
// @branches 0
// @indirect 0
// @extra 0x204,0x84,0xC
clAreaSelectAnimation::~clAreaSelectAnimation()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x00912745
    vtable = reinterpret_cast<void *>(0x009F6354);  // +0x0
    fn_00606C50(&sub204);            // 0x00606C50, this = &field204
    vtable = reinterpret_cast<void *>(0x009DAB14);  // +0x0 (base vtable)
    fn_0060D900(&sub84);             // 0x0060D900, this = &field84
    fn_00402CD0(&sub0C);             // 0x00402CD0, this = &field0C
}
// 0x00773030 - vtable slot 2: returns bit 0 of the +0x80 flag ANDed with the
// byte returned by slot 1 of the +0x204 object.
// @lift 00773030
// @this ecx
// @class clAreaSelectAnimation
// @branches 0
// @indirect 1
uint8_t clAreaSelectAnimation::IsEnabled()
{
    uint8_t flag = b80;              // +0x80
    uint8_t result = sub204->Slot1();  // +0x204, vtable +0x04
    return static_cast<uint8_t>(result & flag);
}
// 0x00773240 - per-frame update: handles the +0x9B transition when the +0x4
// float equals [0x0098CE18] (then notifies the +0x165 byte of [0x00EC2A08]
// and calls 0x007732C0), then, when +0x98 is set, looks the current record up
// in the +0x9C table, resolves it through [0x00A9C8F0] and marks +0x99 when
// the +0x64 selector reports state 2 or 4.
// @lift 00773240
// @this esi
// @class clAreaSelectAnimation
// @branches 6
// @indirect 1
// @extra 0x9C
void clAreaSelectAnimation::Update()
{
    if (b80 == 0)                    // +0x80
        return;
    if (b9B != 0) {                  // +0x9B
        if (g_98ce18 <= f04) {       // 0x0098CE18, +0x04 (fcomp; test ah,0x41 / jp)
            g_ec2a08->b165 = 1;      // 0x00EC2A08, +0x165
            b9B = 0;                 // +0x9B
            fn_007732C0();           // 0x007732C0
        }
    }
    if (b98 == 0)                    // +0x98
        return;

    uint32_t record = table9C[(i94 * 9 + i8C)];  // +0x9C, +0x94, +0x8C
    uint32_t id = g_a9c8f0[record];  // 0x00A9C8F0
    int state = sub64->Slot8(id);    // +0x64, vtable +0x20
    if (state == 2 || state == 4)
        b99 = 1;                    // +0x99
}
}
