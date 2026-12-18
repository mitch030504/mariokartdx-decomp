// ---------------------------------------------------------------------------
// lan.cpp - reconstructed glue sources, group "lan" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/lan.h"
#include "mkdx/glue/mutex.h"
namespace mkdx {
    namespace glue {
// 0x0071D700 - lan_slot_active_predicate
// symbol-map: likely
// returns whether network slot esi is active: true for the own slot, otherwise requires a valid
//   slot and the global session flags, then dispatches through the slot vtable or the mutex
//   transaction
// @lift 0071D700
// @this ecx
// @branches 7
// @indirect 0
// @calls 00717AD0, 007180D0
uint32_t lan_slot_active_predicate(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t r10;
    (void)in_eax;
    (void)self;
    if (g_00A7AF18 == in_esi) {
        L_0071D708:;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    if (in_esi <= 3) {
        if (g_00EAEED4 == 0) goto L_0071D72D;
        if (g_00EC3750 == 0) goto L_0071D72D;
        r10 = sub_00717AD0();
        if ((uint8_t)r10 != 0) goto L_0071D730;
    }
    return eax_unk & 0xFFFFFF00;
    L_0071D730:;
    if (g_00EAEED6 != 0) {
        if (field<uint8_t>(in_esi, 0xeaeee0) != 0) goto L_0071D708;
    return sub_007180D0(g_00EC3750, in_esi);
    }
    return sub_007180D0(g_00EC3750, g_00EC3750, in_esi);
    L_0071D72D:;
}
    }
}
