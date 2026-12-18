// ---------------------------------------------------------------------------
// clEventDashPanelSwitchAir.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEventDashPanelSwitchAir.h"
namespace mkdx {
// 0x00692490 - vtable slot 21: formats the 8-byte name at +0x28, loads three
// float defaults, sets +0x3CC to 2 and raises bitset bits 0, 1 and 2.
// @lift 00692490
// @this esi
// @class clEventDashPanelSwitchAir
// @branches 0
// @indirect 1
// @extra 0x28
void clEventDashPanelSwitchAir::Slot21()
{
    SprintfS(name28, 8, reinterpret_cast<const char *>(0x009D8AF0));  // [0x009434C4]
    f48 = g_996e80;                  // +0x48
    f4C = g_a176e8;                  // +0x4C
    f50 = g_a8cfe4;                  // +0x50
    i3CC = 2;                         // +0x3CC
    for (int bit = 0; bit < 3; ++bit) {
        uint32_t *word = bits480 + bit / count484;   // +0x480, +0x484
        *word |= 1u << (bit % count484);
    }
}
// 0x00692530 - vtable slot 10 (stdcall, one argument): if the inner object's
// +0x810 flags have neither 0x200 nor 0x400 set, or have 0x400 set, forwards
// to 0x0065C4C0.
// @lift 00692530
// @this none
// @branches 2
// @indirect 0
void clEventDashPanelSwitchAir::Slot10(DashPanelOwner *owner)
{
    uint32_t flags = owner->inner->flags810;  // [arg] -> inner -> +0x810
    if ((flags & 0x600) == 0 || (flags & 0x400) != 0)
        fn_0065C4C0();               // 0x0065C4C0
}
// 0x0069CE00 - vtable slot 0: deleting destructor. Installs vtable 0x009D9C54,
// runs the base destructor, and when bit 0 of the argument is set decrements
// [0x00EAF02C] and frees the object. Returns the object pointer.
// @lift 0069CE00
// @this esi
// @class clEventDashPanelSwitchAir
// @branches 1
// @indirect 1
void clEventDashPanelSwitchAir::Release(bool deleting)
{
    vtable = reinterpret_cast<void *>(0x009D9C54);  // +0x0
    fn_0069ACD0();                   // 0x0069ACD0, base destructor
    if (deleting) {
        --g_eaf02c;                  // 0x00EAF02C
        FreeMemory(this);            // [0x00943480] (operator delete)
    }
}
}
