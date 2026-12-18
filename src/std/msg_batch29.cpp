// ---------------------------------------------------------------------------
// msg_batch29.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch29.h"
namespace mkdx {
    namespace stdx {
// @lift 00741410
// @this edi
// @class LookupHost
// @branches 10
// @indirect 3
bool msg_owner_item_lookup_741410(LookupHost *self, void *key, ThreeDword *out)
{
    if (self->_Owner38 == 0)                                   // +0x38
        return false;
    if (self->_Owner38->_Array2594 == 0)                       // +0x2594
        return false;

    for (std::int32_t i = 0; i < self->_Owner38->_Count2590; ++i) { // signed, +0x2590
        LookupItem *item = self->_Owner38->_Array2594[i];     // +0x2594
        if (item == 0)
            continue;
        LookupSub *sub = item->_Sub0;                          // +0x00
        if (sub != 0) {
            if (sub->_Vtbl0->_Slot1C(sub) == 0)                // vtable +0x1C
                continue;
        }

        const char *text = std_string_c_str_00404CE0(key);    // 0x00404CE0
        sub = self->_Owner38->_Array2594[i]->_Sub0;            // re-read
        if (sub == 0)
            continue;
        int result = sub->_Vtbl0->_Slot58(sub, text);          // vtable +0x58
        if (result < 0)
            continue;

        LookupSub *hit = self->_Owner38->_Array2594[i]->_Sub0;
        ThreeDword *value;
        if (hit == 0)
            value = 0;
        else
            value = hit->_Vtbl0->_Slot6C(hit, result);         // vtable +0x6C
        out->_Word0 = value->_Word0;                            // no null check
        out->_Word1 = value->_Word1;
        out->_Word2 = value->_Word2;
        return true;
    }
    return false;
}
    }
}
