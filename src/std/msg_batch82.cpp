// ---------------------------------------------------------------------------
// msg_batch82.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch82.h"
namespace mkdx {
    namespace stdx {
// @lift 0073ECD0
// @this esi
// @class MsgObject82
// @extra 0x25B0   (only its address is taken with lea)
// @branches 13
// @indirect 8
void update_0073ECD0(MsgObject82 *self)
{
    if (self->_Byte2542 == 0)                                // 0073ECD4 / 0073ECDB
        return;
    if (self->_Ptr2594 == 0)                                 // 0073ECE1 / 0073ECE8
        goto L_EE19;
    {
        std::int32_t i = 0;                                 // 0073ECEF: edi
        if (static_cast<std::int32_t>(self->_Count2590) <= 0) // 0073ECF1 / 0073ECF7: jle
            goto L_EE18;
        do {
            MsgEntry82 *entry = self->_Ptr2594[i];          // 0073ED00 / 0073ED0A
            if (entry == 0)                                 // 0073ED0D
                goto L_EE0A;
            if (self->_Field25AC != 0) {                     // 0073ED13 / 0073ED1A
                MsgFlags82 *flags = &self->_Array25B0;       // 0073ED1C: lea
                // The lea result is tested for null at 0073ED22; an address
                // can never be null, so only the count test remains.
                if (i < static_cast<std::int32_t>(flags->_Count0)
                    && flags->_Flags4[i] == 0) {             // 0073ED28 / 0073ED2A
                    if (self->_Byte18CB84 != 0)              // 0073ED31 / 0073ED38
                        goto L_EE0A;
                }
            }
            {
                MsgInner82 *inner = entry->_Inner0;          // 0073ED3E
                std::uint32_t a = inner->_Vtbl0->_Slot5C(inner, g_text9F082C); // 0073ED4C
                if (a == 0xFFFFFFFFu)                        // 0073ED4E / 0073ED51
                    goto L_EE0A;
                inner = entry->_Inner0;                      // 0073ED60
                std::uint32_t b = inner->_Vtbl0->_Slot5C(inner, g_text9F084C); // 0073ED6C
                inner = entry->_Inner0;                      // 0073ED7B
                std::uint32_t saved = inner->_Vtbl0->_Slot5C(inner, g_text9F0850); // 0073ED85
                MsgFloater82 *floater = entry->_Floater8;     // 0073ED90
                if (floater == 0)                            // 0073ED98
                    goto L_EE0A;
                float f = floater->_Vtbl0->_Slot34(floater);  // 0073ED9F
                if (f < g_floatA18650) {                      // 0073EDA1 / 0073EDAC: jne (C0)
                    inner = entry->_Inner0;                  // 0073EDE6
                    inner->_Vtbl0->_Slot7C(inner, b, 1);      // 0073EDF0
                    inner = entry->_Inner0;                  // 0073EDFB
                    inner->_Vtbl0->_Slot7C(inner, saved, 0);  // 0073EE08
                } else {
                    inner = entry->_Inner0;                  // 0073EDB7
                    inner->_Vtbl0->_Slot7C(inner, b, 0);      // 0073EDC1
                    inner = entry->_Inner0;                  // 0073EDCC
                    inner->_Vtbl0->_Slot7C(inner, saved, 1);  // 0073EDD9
                }
            }
        L_EE0A:
            ++i;                                            // 0073EE0A
        } while (i < static_cast<std::int32_t>(self->_Count2590)); // 0073EE0B / 0073EE11: jl
    }
L_EE18:
L_EE19:
    helper_740860(self);                                    // 0073EE1A: push esi / call 0x740860
}
    }
}
