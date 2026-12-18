// ---------------------------------------------------------------------------
// clItemHarisen.cpp - clItemHarisen (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHarisen.h"
namespace mkdx {
// @lift 006E1C10
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemHarisen
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x63, swing fields, the
// three class vtables and gate state 1.
clItemHarisen *clItemHarisen::Init(int itemParam)
{
    clItemBaseCtor(this, 0x63, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    swing_state = 0;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E3BBC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E3D48);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E3D60);
    gate_state = 1;
    return this;
}
// @lift 006E4230
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHarisen
// @branches 0
// @indirect 1
//
// Runs the front helper, then virtual +0x124 with (1).
void clItemHarisen::SlotUpdate()
{
    clItemFrontHelper_6D6F10(this); // 0x006D6F10
    CallVirtual(this, 0x124, 1);
}
// @lift 006E1C60
// @this ecx  (this stays in ECX; ESI is reused for the effect instance)
// @class clItemHarisen
// @branches 0
// @indirect 0
// @extra 0x7C  (ESI is reused for the effect instance; the field is not reached through the this register)
//
// Runs the shared swing dispatch, then the effect state update on the
// effect instance (+0x7C) with (2, 1, float at 0x00992668).
void clItemHarisen::SlotEffect()
{
    clItemSwingDispatch(this); // 0x006D9200
    void *effect = effect_instance;
    BananaTrainEffectState(effect, 2, 1, g_itemFloat_992668); // 0x0068C680
}
// @lift 006E1C90
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHarisen
// @branches 0
// @indirect 3
//
// Slot 74 (+0x128): reads a float from slot +0x14C, feeds it with the
// constant 9 into slot +0x114, then passes the returned float to slot +0x11C.
void clItemHarisen::Slot74()
{
    float angle = CallVirtualR<float>(this, 0x14C);
    float scaled = CallVirtualR<float>(this, 0x114, 9, angle);
    CallVirtual(this, 0x11C, scaled);
}
}
