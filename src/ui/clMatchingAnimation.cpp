// ---------------------------------------------------------------------------
// clMatchingAnimation.cpp - reconstructed runtime sources, group "clMatchingAnimation" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clMatchingAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A5D20 - clMatchingAnimation__dtor_009FA8E0
// @lift 007A5D20
// @this ecx
// @branches 11
// @indirect 0
// @calls 0071D870
uint32_t clMatchingAnimation__dtor_009FA8E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x80) != 0) {
        if (g_00EAD0D0 != 1) goto L_007A5D5D;
        if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) == 0x24) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xA256B905, 0);
        }
        if ((int32_t)g_00A7AF18 < 0) goto L_007A5E12;
        if ((int32_t)g_00A7AF18 < 4) {
            if (g_00EAD0D0 != 1) goto L_007A5DE4;
            if (field<uint8_t>(self, 0x92) == 0) goto L_007A5DB0;
            r19 = sub_0071D870();
            if ((int32_t)r19 >= 2) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xBF625AEA, 0);
                goto L_007A5DC5;
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xBF625AEA, 1);
            L_007A5DC5:;
            if (field<uint8_t>(self, 0x93) != 0) goto L_007A5DE4;
            if (field<uint8_t>(self, 0x94) == 0) {
                field<uint8_t>(g_00EC2A08, 0x165) = 0;
                field<uint8_t>(g_00EC2A08, 0x164) = (uint8_t)eax_unk;
            }
            goto L_007A5DF0;
            L_007A5DF0:;
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>(esi_unk * 4 + 0xA9C6F8), esi_unk == g_00A7AF18 & 0xFF);
            if ((int32_t)(esi_unk + 1) < 4) goto L_007A5DF0;
        }
    }
    return 0;
    L_007A5D5D:;
    L_007A5DB0:;
    L_007A5DE4:;
    L_007A5E12:;
}
    }
}
