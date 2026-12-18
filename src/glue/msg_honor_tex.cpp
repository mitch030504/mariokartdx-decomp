// ---------------------------------------------------------------------------
// msg_honor_tex.cpp - reconstructed glue sources, group "msg_honor_tex" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_honor_tex.h"
namespace mkdx {
    namespace glue {
// 0x006A3170 - msg_honor_tex__helper_006A3170
// symbol-map: likely
// Honor-texture message helper.
// @lift 006A3170
// @this ecx
// @branches 5
// @indirect 0
uint32_t sub_006A3170(uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    v_m8 = (g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2;
    if ((int32_t)((g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2) > 0) {
        do {
            if (eax_unk == 0) goto L_006A31D1;
            if (g_00EB8FA8 >= 6) {
            }
            if (eax_unk <= ecx_unk) goto L_006A31CC;
            L_006A31CC:;
        } while ((int32_t)(esi_unk + 1) < (int32_t)((g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2));
    }
    return guest_undefined();
    L_006A31D1:;
}
// 0x006A31E0 - msg_honor_tex__helper_006A31E0
// symbol-map: likely
// Honor-texture message helper with a security cookie.
// @lift 006A31E0
// @branches 8
// @indirect 0
// @calls 008C68A1
uint32_t sub_006A31E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    v_m28 = (g_00EB8FA8 != 0 & 0xFF) * 4 + 3;
    v_m2C = (g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2;
    if ((g_00EB8FA8 != 0 & 0xFF) * 4 + 3 > 0) {
        do {
            if (eax_unk == 0) goto L_006A329C;
            if ((g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2 > 0) {
                do {
                    if (eax_unk == 0) goto L_006A3296;
                    v_m24 = 0;
                    v_m20 = 1;
                    v_m1C = 2;
                    v_m18 = 10;
                    v_m14 = 11;
                    v_m10 = 3;
                    v_mC = 4;
                    if (g_00EB8FA8 >= 6) {
                    }
                    if (eax_unk <= edx_unk) goto L_006A3291;
                    L_006A3291:;
                } while (esi_unk + 1 < (g_00EB8FA8 != 0 & 0xFF) + (g_00EB8FA8 != 0 & 0xFF) * 1 + 2);
            }
        } while ((int32_t)(edi_unk + 1) < (int32_t)((g_00EB8FA8 != 0 & 0xFF) * 4 + 3));
    }
    return sub_008C68A1(g_00A57ABC);
    L_006A3296:;
    L_006A329C:;
}
// 0x006A47F0 - msg_honor_tex__helper_006A47F0
// symbol-map: likely
// Honor-texture message helper over fields +0x14/+0x114.
// @lift 006A47F0
// @this ecx
// @branches 0
// @indirect 6
uint32_t sub_006A47F0(uint32_t self, uint32_t in_esi)
{
    invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0xDA5E0B41, 0, in_esi);
    invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0x5CCA79EF, 0);
    invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0x9796AA4A, 0);
    invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0x8A939AF2, 0);
    invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0x41CF4957, 1);
    return invoke(field<uint32_t>(field<uint32_t>(self, 0x114), 0x14), 0xC75B3BF9, 2);
}
// 0x006A4E60 - msg_honor_tex__helper_006A4E60
// symbol-map: likely
// Honor-texture message helper over fields +0x14/+0x20/+0x114.
// @lift 006A4E60
// @branches 1
// @indirect 10
uint32_t sub_006A4E60(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r31;
    r31 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EAEE90) + 0x20));
    if (field<uint8_t>(r31, 0x348) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x19B6A8FD, 0, in_esi);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x40DE1CE6, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x6BC749F7, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x8D004049, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0xA59C073F, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0xC0B4F831, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x50EB88D2, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0xD51CFDEC, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x114), 0x14), 0x69C69BF, 0);
        field<uint8_t>(in_edi, 0xdf8) = 0;
        field<uint32_t>(in_edi, 0xdfc) = 0;
        field<uint32_t>(in_edi, 0xdf4) = 0;
    }
    return guest_undefined();
}
// 0x006A5700 - msg_honor_tex__helper_006A5700
// symbol-map: likely
// Honor-texture message helper: font text and result-area animation.
// @lift 006A5700
// @branches 35
// @indirect 15
// @calls 004B8C30, 006A2730, 006BDFE0
uint32_t sub_006A5700(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r56;
    uint32_t r57;
    uint32_t r58;
    uint32_t r59;
    uint32_t r60;
    uint32_t r61;
    uint32_t r62;
    uint32_t r63;
    uint32_t r64;
    uint32_t r65;
    uint32_t r66;
    uint32_t r67;
    uint32_t r68;
    uint32_t r69;
    uint32_t r70;
    uint32_t r71;
    uint32_t r72;
    sub_004B8C30(in_edi, in_esi);
    if (field<uint8_t>(in_eax, 0x130) != 0) {
        if (field<uint8_t>(in_eax, 0x1a8) == 0) goto L_006A593A;
        if (field<uint32_t>(in_eax, 0x1bc) != 0) {
            if (field<uint8_t>(field<uint32_t>(in_eax, 0x1bc), 0x74) == 0) goto L_006A593A;
        }
        if (field<uint8_t>(in_eax, 0x244) == 0) goto L_006A593A;
        r56 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x248), 0x8));
        if ((uint8_t)r56 == 0) goto L_006A593A;
        if (field<uint32_t>(in_eax, 0x630) != 0) {
            r57 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x630), 0x8));
            if ((uint8_t)r57 == 0) goto L_006A593A;
        }
        r58 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x578), 0x8));
        if ((uint8_t)r58 == 0) goto L_006A593A;
        r59 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x638), 0x8));
        if ((uint8_t)r59 == 0) goto L_006A593A;
        r60 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x884), 0x8));
        if ((uint8_t)r60 == 0) goto L_006A593A;
        if (field<uint32_t>(in_eax, 0x958) != 0) {
            r61 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x958), 0x8));
            if ((uint8_t)r61 == 0) goto L_006A593A;
            r62 = invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x958), 0xc4), 0x8));
            if ((uint8_t)r62 == 0) goto L_006A593A;
        }
        if (field<uint32_t>(in_eax, 0x95c) != 0) {
            r63 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x95c), 0x8));
            if ((uint8_t)r63 == 0) goto L_006A593A;
        }
        if (field<uint32_t>(in_eax, 0x960) != 0) {
            r64 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x960), 0x8));
            if ((uint8_t)r64 == 0) goto L_006A593A;
        }
        r65 = sub_006A2730();
        if ((uint8_t)r65 == 0) goto L_006A593A;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0xdf0), 0xa4) == 0) goto L_006A593A;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0xdf0), 0x11c) == 0) goto L_006A593A;
        r66 = invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0xdf0), 0x120), 0x4));
        if ((uint8_t)r66 == 0) goto L_006A593A;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x1ac), 0x38) == 0) goto L_006A593A;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x1b0), 0x38) == 0) goto L_006A593A;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x1b4), 0x40) == 0) goto L_006A593A;
        r67 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x8c), 0x4));
        if ((uint8_t)r67 == 0) goto L_006A593A;
        r68 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x4));
        if ((uint8_t)r68 == 0) goto L_006A593A;
        r69 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x9c), 0x4));
        if ((uint8_t)r69 == 0) goto L_006A593A;
        r70 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0xa4), 0x4));
        if ((uint8_t)r70 == 0) goto L_006A593A;
        r71 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0xac), 0x4));
        if ((uint8_t)r71 == 0) goto L_006A593A;
        if (field<uint32_t>(in_eax, 0xf10) != 0) {
            r72 = sub_006BDFE0();
            if ((uint8_t)r72 == 0) goto L_006A593A;
        }
        if (field<uint32_t>(in_eax, 0xf08) != 0) {
            if (field<uint32_t>(field<uint32_t>(in_eax, 0xf08), 0x4) == 0) goto L_006A5932;
            if (field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0xf08), 0x4), 0x74) == 0) goto L_006A593A;
        }
        return 1;
    }
    return 0;
    L_006A5932:;
    L_006A593A:;
}
    }
}
