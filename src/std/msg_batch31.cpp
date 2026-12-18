// ---------------------------------------------------------------------------
// msg_batch31.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch31.h"
namespace mkdx {
    namespace stdx {
// @lift 006A1060
// @this esi
// @class GodrayHost
// @branches 4
// @indirect 3
void godray_pos_update_6A1060(GodrayHost *self, unsigned char negate)
{
    GodrayOwner *owner = self->_Owner38;                       // +0x38

    std::uint32_t first;
    if (owner->_Sub0 == 0) {
        first = 0;
    } else {
        first = (std::uint32_t)owner->_Sub0->_Vtbl0->_Slot64(
            owner->_Sub0, 0);                                 // vtable +0x64
    }
    g_godrayEAD0B0->_Word4464 = first;                         // 0x00EAD0B0 +0x4464

    int second;
    if (owner->_Sub0 != 0) {
        second = owner->_Sub0->_Vtbl0->_Slot58(
            owner->_Sub0, g_recordFormat9DA014);               // vtable +0x58, 0x009DA014
    } else {
        second = -1;
    }

    GodrayRecord40 *record;
    if (owner->_Sub0 != 0) {
        record = owner->_Sub0->_Vtbl0->_Slot70(
            owner->_Sub0, second);                            // vtable +0x70
    } else {
        record = 0;
    }

    bool doNegate = negate != 0;                               // [ebp+8]
    GodrayRecord40 local = *record;                            // rep movsd 0x40

    std::uint32_t x = local._Word30;
    std::uint32_t y = local._Word34;
    std::uint32_t z = local._Word38;
    if (doNegate) {                                           // float negation (fchs)
        float xf = *(const float *)&local._Word30;
        xf = -xf;
        x = *(const std::uint32_t *)&xf;
    }
    g_godrayEAD0B0->_Word5F94 = x;                             // +0x5F94
    g_godrayEAD0B0->_Word5F98 = y;                             // +0x5F98
    g_godrayEAD0B0->_Word5F9C = z;                             // +0x5F9C

    __security_check_cookie();                                // 0x008C68A1 (scaffolding)
}
    }
}
