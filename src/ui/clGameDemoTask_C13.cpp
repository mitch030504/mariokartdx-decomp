// ---------------------------------------------------------------------------
// clGameDemoTask_C13.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask_C13.h"
namespace mkdx {
// 0x00616550 - vtable slot 0: deleting destructor. Installs vtable 0x009BBBF4,
// runs the base destructor, and frees the object when bit 0 of the argument is
// set. Returns the object pointer.
// @lift 00616550
// @this esi
// @class clGameDemoTask_C13
// @branches 1
// @indirect 1
void clGameDemoTask_C13::Release(bool deleting)
{
    vtable = reinterpret_cast<void *>(0x009BBBF4);  // +0x0
    fn_00613920();                   // 0x00613920, base destructor
    if (deleting) {
        --g_eaf02c;                  // 0x00EAF02C
        FreeMemory(this);            // [0x00943480] (operator delete)
    }
}
// 0x00616590 - vtable slot 7: stores the two handler objects at +0x50/+0x54
// (calling their init when non-null), clears +0x38 and starts the +0x58
// embedded object of the +0x50 holder (method at vtable +0x14).
// @lift 00616590
// @this edi
// @class clGameDemoTask_C13
// @branches 2
// @indirect 1
void clGameDemoTask_C13::SetHandlers(void *a, void *b)
{
    sub50 = static_cast<Holder50 *>(a);  // +0x50
    if (a != nullptr)
        fn_00613DA0();               // 0x00613DA0
    p54 = b;                         // +0x54
    if (b != nullptr)
        fn_00613E10();               // 0x00613E10

    Holder50 *holder = sub50;
    i38 = 0;                         // +0x38
    holder->obj58.Call14(static_cast<int>(g_a95850), 1);  // vtable +0x14
    i3C = 1;                         // +0x3C
}
// 0x006165E0 - vtable slot 15: asks the +0x58 object for its state (method at
// vtable +0x20) and advances +0x3C to 6 on state 2 or 4.
// @lift 006165E0
// @this esi
// @class clGameDemoTask_C13
// @branches 2
// @indirect 1
void clGameDemoTask_C13::CheckState()
{
    Holder50 *holder = sub50;        // +0x50
    int state = holder->obj58.Call20(static_cast<int>(g_a95850));  // vtable +0x20
    if (state == 2 || state == 4)
        i3C = 6;                     // +0x3C
}
// 0x00616610 - vtable slot 16: starts the +0x58 object (method at vtable
// +0x14, mode 0) and flags +0x18.
// @lift 00616610
// @this esi
// @class clGameDemoTask_C13
// @branches 0
// @indirect 1
void clGameDemoTask_C13::Begin()
{
    Holder50 *holder = sub50;        // +0x50
    holder->obj58.Call14(static_cast<int>(g_a95850), 0);  // vtable +0x14
    b18 = 1;                         // +0x18
}
}
