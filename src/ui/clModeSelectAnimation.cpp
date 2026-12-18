// ---------------------------------------------------------------------------
// clModeSelectAnimation.cpp - reconstructed runtime sources, group "clModeSelectAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clModeSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A72F0 - clModeSelectAnimation__vslot2_009FAB70
// @lift 007A72F0
// @this ecx
// @branches 2
// @indirect 0
uint32_t clModeSelectAnimation__vslot2_009FAB70(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x8c), 0x4);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 != 0) goto L_007A7308;
    do {
        return eax_unk & 0xFFFFFF00;
        L_007A7308:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x4);
        r8 = invoke(_ct);
    } while ((uint8_t)r8 == 0);
    return eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
}
// 0x007A75A0 - clModeSelectAnimation__dtor_delete_009FAB70
// @lift 007A75A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A75D0
uint32_t clModeSelectAnimation__dtor_delete_009FAB70(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007A75D0(self, guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007A75D0 - clModeSelectAnimation__vtable_init_007A75D0
// @lift 007A75D0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007A75D0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r8;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    (void)a3;
    (void)a7;
    (void)a5;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0x9FAB70;
    v_m8 = 1;
    sub_00606C50(a0 + 0x94, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x913353, 0xFFFFFFFF, a1);
    v_m8 = 0;
    sub_00606C50(a0 + 0x8C);
    a0 = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r8 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r8;
}
// 0x007A7B60 - clModeSelectAnimation__dtor_009FAB70
// @lift 007A7B60
// @this ecx
// @branches 10
// @indirect 0
// @calls 0071D700, 004032E0, 00886730, 007865E0
uint32_t clModeSelectAnimation__dtor_009FAB70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t r33;
    uint32_t t34;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r35;
    uint32_t _p = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r38;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r33 = invoke(_ct, in_ebx);
    if ((uint8_t)r33 != 0) {
        if (field<uint8_t>(self, 0xa4) != 0) {
            t34 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t34, 0xebd) = 1;
            if (field<uint8_t>(t34, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                field<uint8_t>(eax_unk, 0x480) = 1;
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
            }
            field<uint8_t>(self, 0xa4) = 0;
        }
        v_m8 = 0;
        v_m10 = 0;
        v_mC = 0;
        v_m14 = 0xEB8FF4;
        do {
            if (g_00A7AF18 != esi_unk) {
                r35 = sub_0071D700();
                if ((uint8_t)r35 == 0) goto L_007A7CCA;
                if (esi_unk >= 0) {
                    if (esi_unk <= 3) goto L_007A7BFA;
                }
                L_007A7BFA:;
                if (gmem<uint32_t>(_p + g_00EC3730 * 1 + 0x838) == 0) goto L_007A7C5F;
                if (g_00EC3730 + (eax_unk + eax_unk * 4) * 4 + 0x6B0 != 0) {
                    sub_004032E0(field<uint32_t>(ebp_unk, 0xfffffffc), gmem<uint32_t>((field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(self, 0xa0) * 2 + field<uint32_t>(self, 0xa0)) * 4 + 0xA786A8), eax_unk);
                    sub_00886730(field<uint32_t>(ebp_unk, 0xfffffffc), gmem<uint32_t>((field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(self, 0xa0) * 2 + field<uint32_t>(self, 0xa0)) * 4 + 0xA786CC));
                    goto L_007A7CCA;
                }
                r38 = sub_007865E0(field<uint8_t>(edi_unk, 0x13), field<uint8_t>(edi_unk, 0x13));
                sub_004032E0(field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(self, 0xa0) * 2 + field<uint32_t>(self, 0xa0), gmem<uint32_t>((field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(self, 0xa0) * 2 + field<uint32_t>(self, 0xa0)) * 4 + 0xA786A8), field<uint32_t>(field<uint32_t>(self, 0x8c), 0x40) + (r38 + r38 * 4) * 4);
                sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0x94), 0x40) + field<uint32_t>(ebp_unk, 0xfffffff8), gmem<uint32_t>((field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(self, 0xa0) * 2 + field<uint32_t>(self, 0xa0)) * 4 + 0xA786CC), field<uint32_t>(field<uint32_t>(self, 0x94), 0x40) + field<uint32_t>(ebp_unk, 0xfffffff8));
                L_007A7CCA:;
                ++field<uint32_t>(ebp_unk, 0xfffffffc);
            }
            field<uint32_t>(ebp_unk, 0xfffffff8) += 0x14;
            field<uint32_t>(ebp_unk, 0xfffffff4) = esi_unk + 1;
            field<uint32_t>(ebp_unk, 0xfffffff0) = edi_unk + 0x2C;
        } while ((int32_t)(edi_unk + 0x2C) < 0xEB90A4);
    }
    return 0;
    L_007A7C5F:;
}
    }
}
