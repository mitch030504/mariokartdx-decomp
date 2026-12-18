// ---------------------------------------------------------------------------
// clMatchingSelectAnimation.cpp - reconstructed runtime sources, group "clMatchingSelectAnimation" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clMatchingSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A6EC0 - clMatchingSelectAnimation__dtor_009FA99C
// @lift 007A6EC0
// @this ecx
// @branches 4
// @indirect 0
// @calls 0071DB00
uint32_t clMatchingSelectAnimation__dtor_009FA99C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r11;
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m8;
    (void)in_esi;
    (void)a2;
    if (field<uint8_t>(self, 0x80) != 0) {
        r10 = sub_0071DB00(self);
        v_mC = r10;
        v_m10 = 1;
        v_m8 = 2;
        if ((int32_t)r10 > 2) {
            if ((int32_t)eax_unk < 1) goto L_007A6EFF;
        }
        L_007A6EFF:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r11 = invoke(_ct, 0x81621DCC, in_edi);
        if (r11 != gmem<uint32_t>(eax_unk)) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x81621DCC, gmem<uint32_t>(eax_unk));
        }
    }
    return 0;
}
    }
}
