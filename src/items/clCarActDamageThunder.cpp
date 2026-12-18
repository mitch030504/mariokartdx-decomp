// ---------------------------------------------------------------------------
// clCarActDamageThunder.cpp - clCarActDamageThunder (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clCarActDamageThunder.h"
namespace mkdx {
// @lift 0062F220
// @this eax  (the object arrives in EAX; no stack cleanup)
// @class clCarActDamageThunder
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: zeros the float fields, sets the type word at +0x04 to
// 0x0E, the state sentinel at +0x3C to -1, two counters to zero, one scale to
// 1.0, and installs vtable 0x009BD01C. No base constructor is called.
void clCarActDamageThunder::Init()
{
    field_04 = 0x0E;
    field_08 = 0.0f;
    field_0C = 0.0f;
    field_10 = 0;
    field_14 = 0;
    field_20 = 0.0f;
    field_1C = 0.0f;
    field_18 = 0.0f;
    field_24 = 1.0f;
    field_28 = 0.0f;
    field_2C = 0.0f;
    field_30 = 0;
    field_34 = 0.0f;
    field_38 = 0;
    field_3C = -1;
    field_40 = 0.0f;
    field_44 = 0.0f;
    field_48 = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009BD01C);
}
}
