// ---------------------------------------------------------------------------
// clNameEntryScene.cpp - reconstructed runtime sources, group "clNameEntryScene" (25 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clNameEntryScene.h"
namespace mkdx {
    namespace ui {
// 0x007A9EF0 - helper_clNameEntryScene_007A9EF0
// @lift 007A9EF0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00886270, 008905C0, 00891070, 007AA2D0
uint32_t helper_clNameEntryScene_007A9EF0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t79;
    uint32_t t91;
    uint32_t t92;
    uint32_t r93;
    uint32_t t95;
    uint32_t t96;
    uint32_t r97;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    (void)a1;
    field<uint32_t>(in_eax, 0xa4) = 0x9FAC00;
    field<uint32_t>(in_eax, 0xa8) = 0x9FAC00;
    field<uint32_t>(in_eax, 0xac) = 0x9FAC00;
    field<uint32_t>(in_eax, 0xb0) = 0x9FAC00;
    field<uint32_t>(in_eax, 0xb4) = 0x9FAC00;
    field<uint32_t>(in_eax, 0xd0) = 0;
    field<uint32_t>(in_eax, 0xd4) = 0;
    field<uint32_t>(in_eax, 0xe0) = 0;
    field<uint32_t>(in_eax, 0xe4) = 0;
    field<uint32_t>(in_eax, 0xe8) = 0;
    field<uint32_t>(in_eax, 0xec) = 0;
    field<uint32_t>(in_eax, 0xf0) = 0;
    field<uint32_t>(in_eax, 0xf4) = 0x10000;
    field<uint32_t>(in_eax, 0xf8) = 0;
    field<uint32_t>(in_eax, 0xfc) = 0;
    v_m8 = 0xA77E98;
    do {
        do {
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>(ebx_unk + field<uint32_t>(ebp_unk, 0xfffffffc) * 1), 0);
        } while ((int32_t)(ebx_unk + 4) < 0xF0);
        t79 = field<uint32_t>(ebp_unk, 0xfffffffc) + 4;
        field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
    } while ((int32_t)t79 < 0xA77EA4);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x4D082A91, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0xD4EA4C90, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x15649350, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x3C5F86D3, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x12034C47, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0xD5E3B1AE, 0);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0xAABB4CC3, field<uint32_t>(in_eax, 0xd0));
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0xACE7761, 1);
    sub_00886270(field<uint32_t>(in_eax, 0x14), field<uint32_t>(in_eax, 0x14), 1);
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_eax, 0x98), 0x2c), in_eax + 0xA0, in_eax + 0x9C);
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        t91 = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4), 0x4);
        t92 = field<uint32_t>(field<uint32_t>(in_eax, 0x90), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0x7E07F292;
        r93 = sub_00891070(t91);
        r93 = t92;
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        t95 = field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4);
        t96 = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0x900C204;
        r97 = sub_00891070(t95);
        r97 = t96;
    }
    sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x7A9C52AE, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x91ABE9AD, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x7E698293, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x9CB599EA, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0x7377F2D4, 2);
}
// 0x007AA2D0 - clNameEntryScene__helper_007AA2D0
// @lift 007AA2D0
// @branches 15
// @indirect 0
// @calls 007B64C0, 007B62E0, 007B6340, 007B63A0, 007B6400, 007B6460
uint32_t sub_007AA2D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r71;
    uint32_t r72;
    uint32_t r76;
    uint32_t r77;
    uint32_t r83;
    uint32_t r85;
    uint32_t r89;
    uint32_t r91;
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0xd0) == 4) goto L_007AA446;
    if ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4) != 0x26) goto L_007AA357;
    if (field<uint32_t>(in_esi, 0xe8) != 0) goto L_007AA3C9;
    if (field<uint8_t>(in_esi, 0xfb) != 0) {
        sub_007B64C0(field<uint32_t>(in_esi, 0xd0));
    }
    if (field<uint32_t>(in_esi, 0xf0) == 0) goto L_007AA388;
    r71 = sub_007B62E0();
    if ((uint8_t)r71 != 0) {
        r72 = sub_007B6340();
        gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r72;
        gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA4) = 0x9FAC00;
        field<uint16_t>(in_esi, 0xfa) = 1;
    }
    do {
    return 0;
        L_007AA357:;
        if ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4) != 0x27) goto L_007AA3C9;
        if (field<uint32_t>(in_esi, 0xe8) == 0) {
            if (field<uint8_t>(in_esi, 0xfa) != 0) {
                sub_007B63A0(field<uint32_t>(in_esi, 0xd0));
            }
            if (field<uint32_t>(in_esi, 0xf0) == 0) {
                L_007AA388:;
                field<uint32_t>(in_esi, 0xa4) = 0x9FAC00;
    return 0;
            }
            r76 = sub_007B6400();
            if ((uint8_t)r76 == 0) goto L_007AA354;
            r77 = sub_007B6460();
            gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r77;
            gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA4) = 0x9FAC00;
            field<uint16_t>(in_esi, 0xfa) = 0x100;
            return r77;
        }
        gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA4) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xec) * 4 + 0xA78268) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4);
        if (field<uint8_t>(in_esi, 0xfa) != 0) {
            r83 = sub_007B63A0(field<uint32_t>(in_esi, 0xf0));
            gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r83;
            field<uint8_t>(in_esi, 0xfa) = 0;
            return r83;
        }
        if (field<uint8_t>(in_esi, 0xfb) == 0) goto L_007AA354;
        r85 = sub_007B64C0();
        gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r85;
        field<uint8_t>(in_esi, 0xfb) = 0;
        return r85;
        L_007AA446:;
        gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA4) = 0x9FAC00;
        if (field<uint8_t>(in_esi, 0xfa) != 0) {
            r89 = sub_007B63A0(field<uint32_t>(in_esi, 0xf0));
            gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r89;
            field<uint8_t>(in_esi, 0xfa) = 0;
            return r89;
        }
    } while (field<uint8_t>(in_esi, 0xfb) == 0);
    r91 = sub_007B64C0();
    gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0xf0) * 4 + 0xA0) = r91;
    field<uint8_t>(in_esi, 0xfb) = 0;
    return r91;
    L_007AA354:;
    L_007AA3C9:;
}
// 0x007AA950 - clNameEntryScene__init_007AA950
// @lift 007AA950
// @this ecx
// @branches 22
// @indirect 0
// @calls 007AA630, 007B64C0, 007B62E0, 007B63A0, 007B6400, 004B75D0, 007AA2D0
uint32_t clNameEntryScene__init_007AA950(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r71;
    uint32_t eax_unk = guest_undefined();
    uint32_t r74;
    uint32_t t65 = guest_undefined();
    uint32_t t66 = guest_undefined();
    uint32_t _ct;
    uint32_t phi1;
    uint32_t v_m8;
    (void)in_esi;
    (void)a4;
    if (field<uint8_t>(in_eax, 0xf4) != 0) {
        field<uint8_t>(in_eax, 0xfd) = 1;
        sub_007AA630(self, 2, in_edi, in_ebx);
        if (field<uint32_t>(in_eax, 0xd0) != 4) {
            v_m8 = field<uint32_t>(in_eax, 0xd4);
            L_007AA990:;
            --field<uint32_t>(ebp_unk, 0xfffffffc);
            if (!__sf__) {
                if ((ebx_unk << 4) - ebx_unk + field<uint32_t>(ebp_unk, 0xfffffffc) == 0x26) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AAABC;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AA990;
                    if (field<uint8_t>(in_eax, 0xfb) != 0) {
                        sub_007B64C0();
                    }
                    r71 = sub_007B62E0();
                    if ((uint8_t)r71 == 0) goto L_007AA990;
                    field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                    goto L_007AAB3A;
                }
                if (eax_unk == 0x27) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AAABC;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AA990;
                    if (field<uint8_t>(in_eax, 0xfa) != 0) {
                        sub_007B63A0();
                    }
                    r74 = sub_007B6400();
                    if ((uint8_t)r74 == 0) goto L_007AA990;
                    field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                    goto L_007AAB3A;
                }
                if (eax_unk != 0x31) goto L_007AAABC;
                if (field<uint32_t>(in_eax, 0xe8) == 0) goto L_007AA990;
                field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                goto L_007AAB3A;
            }
            field<uint32_t>(in_eax, 0xd0) = ebx_unk - 1;
            if (ebx_unk - 1 < 0) {
                field<uint32_t>(in_eax, 0xd0) = eax_unk + 5;
            }
            if (field<uint32_t>(in_eax, 0xd0) != 4) {
                field<uint32_t>(in_eax, 0xe0) = 0;
                field<uint32_t>(in_eax, 0xe4) = 5;
                field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
                phi1 = t65;
            } else {
                field<uint32_t>(ebp_unk, 0xfffffffc) += 15;
                phi1 = t66;
            }
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, phi1);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
            L_007AAABC:;
            field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
            goto L_007AAB3A;
        }
        --field<uint32_t>(in_eax, 0xe4);
        if ((int32_t)field<uint32_t>(in_eax, 0xd0) < 0) {
            field<uint32_t>(in_eax, 0xd0) = 3;
            field<uint32_t>(in_eax, 0xd4) = 14;
            field<uint32_t>(in_eax, 0xe4) = 0;
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, 3);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
        }
        if (field<uint32_t>(in_eax, 0xe4) != 4) goto L_007AAB3A;
        if (field<uint32_t>(in_eax, 0xf0) != 0) goto L_007AAB3A;
        field<uint32_t>(in_eax, 0xe4) = 3;
        if (0) {
            field<uint32_t>(in_eax, 0xe4) = 9;
        }
        sub_007AA630(0);
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
        }
        sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
    }
    return 0;
    L_007AAB3A:;
}
// 0x007AAB70 - clNameEntryScene__helper_007AAB70
// @lift 007AAB70
// @this ecx
// @branches 22
// @indirect 0
// @calls 007AA630, 007B64C0, 007B62E0, 007B63A0, 007B6400, 004B75D0, 007AA2D0
uint32_t sub_007AAB70(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t t72;
    uint32_t ebx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r74;
    uint32_t eax_unk = guest_undefined();
    uint32_t r77;
    uint32_t t67 = guest_undefined();
    uint32_t t68 = guest_undefined();
    uint32_t _ct;
    uint32_t phi1;
    uint32_t v_m8;
    (void)in_esi;
    (void)a4;
    if (field<uint8_t>(in_eax, 0xf4) != 0) {
        field<uint8_t>(in_eax, 0xfd) = 1;
        sub_007AA630(self, 2, in_edi, in_ebx);
        if (field<uint32_t>(in_eax, 0xd0) != 4) {
            v_m8 = field<uint32_t>(in_eax, 0xd4);
            L_007AABB0:;
            t72 = field<uint32_t>(ebp_unk, 0xfffffffc) + 1;
            ++field<uint32_t>(ebp_unk, 0xfffffffc);
            if ((int32_t)t72 < 15) {
                if ((ebx_unk << 4) - ebx_unk + edx_unk == 0x26) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AACEF;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AABB0;
                    if (field<uint8_t>(in_eax, 0xfb) != 0) {
                        sub_007B64C0();
                    }
                    r74 = sub_007B62E0();
                    if ((uint8_t)r74 == 0) goto L_007AABB0;
                    field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                    goto L_007AAD6F;
                }
                if (eax_unk == 0x27) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AACEF;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AABB0;
                    if (field<uint8_t>(in_eax, 0xfa) != 0) {
                        sub_007B63A0();
                    }
                    r77 = sub_007B6400();
                    if ((uint8_t)r77 == 0) goto L_007AABB0;
                    field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                    goto L_007AAD6F;
                }
                if (eax_unk != 0x31) goto L_007AACEF;
                if (field<uint32_t>(in_eax, 0xe8) == 0) goto L_007AABB0;
                field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
                goto L_007AAD6F;
            }
            field<uint32_t>(in_eax, 0xd0) = ebx_unk + 1;
            if (ebx_unk + 1 >= 5) {
                field<uint32_t>(in_eax, 0xd0) = eax_unk - 5;
            }
            if (field<uint32_t>(in_eax, 0xd0) != 4) {
                field<uint32_t>(in_eax, 0xe0) = 5;
                field<uint32_t>(in_eax, 0xe4) = 0;
                field<uint32_t>(ebp_unk, 0xfffffffc) = 14;
                phi1 = t67;
            } else {
                field<uint32_t>(ebp_unk, 0xfffffffc) = edx_unk - 15;
                phi1 = t68;
            }
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, phi1);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
            L_007AACEF:;
            field<uint32_t>(in_eax, 0xd4) = field<uint32_t>(ebp_unk, 0xfffffffc);
            goto L_007AAD6F;
        }
        ++field<uint32_t>(in_eax, 0xe4);
        if ((int32_t)field<uint32_t>(in_eax, 0xe4) >= 6) {
            field<uint32_t>(in_eax, 0xd0) = 0;
            field<uint32_t>(in_eax, 0xd4) = 0;
            field<uint32_t>(in_eax, 0xe4) = 5;
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, 0);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
        }
        if (field<uint32_t>(in_eax, 0xe4) != 4) goto L_007AAD6F;
        if (field<uint32_t>(in_eax, 0xf0) != 0) goto L_007AAD6F;
        field<uint32_t>(in_eax, 0xe4) = 5;
        if (0) {
            field<uint32_t>(in_eax, 0xe4) = 0xFFFFFFFF;
        }
        sub_007AA630(0);
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
        }
        sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
    }
    return 0;
    L_007AAD6F:;
}
// 0x007AADB0 - clNameEntryScene__helper_007AADB0
// @lift 007AADB0
// @branches 24
// @indirect 0
uint32_t sub_007AADB0(uint32_t in_eax, uint32_t d0)
{
    if (in_eax >= 5) {
        if (field<uint32_t>(d0, 0xe4) == field<uint32_t>(d0, 0xe0)) goto L_007AAF1A;
        if (field<uint32_t>(d0, 0xe4) == 0) {
            field<uint32_t>(d0, 0xd4) = field<uint32_t>(d0, 0xe4);
            return in_eax - 5;
        }
        if (field<uint32_t>(d0, 0xe4) == 1) {
            field<uint32_t>(d0, 0xd4) = 2;
            return in_eax - 5;
        }
        if (field<uint32_t>(d0, 0xe4) == 2) {
            field<uint32_t>(d0, 0xd4) = 4;
            return in_eax - 5;
        }
        if (field<uint32_t>(d0, 0xe4) == 3) {
            field<uint32_t>(d0, 0xd4) = 6;
            return in_eax - 5;
        }
        if (field<uint32_t>(d0, 0xe4) == 4) {
            field<uint32_t>(d0, 0xd4) = 8;
            return in_eax - 5;
        }
        if (field<uint32_t>(d0, 0xe4) != 5) goto L_007AAF1A;
        field<uint32_t>(d0, 0xd4) = 12;
        return in_eax - 5;
    }
    if (in_eax == 4) {
        if (field<uint32_t>(d0, 0xd4) == 0) goto L_007AAF04;
        if (field<uint32_t>(d0, 0xd4) != 1) {
            if (field<uint32_t>(d0, 0xd4) == 2) goto L_007AAEED;
            if (field<uint32_t>(d0, 0xd4) != 3) {
                if (field<uint32_t>(d0, 0xd4) == in_eax) goto L_007AAED6;
                if (field<uint32_t>(d0, 0xd4) != 5) {
                    if (field<uint32_t>(d0, 0xd4) == 6) goto L_007AAEBF;
                    if (field<uint32_t>(d0, 0xd4) != 7) {
                        if (field<uint32_t>(d0, 0xd4) == 8) goto L_007AAEA8;
                        if (field<uint32_t>(d0, 0xd4) == 9) goto L_007AAEA8;
                        if (field<uint32_t>(d0, 0xd4) == 10) goto L_007AAEA8;
                        if (field<uint32_t>(d0, 0xd4) != 11) {
                            if (field<uint32_t>(d0, 0xd4) == 12) goto L_007AAE91;
                            if (field<uint32_t>(d0, 0xd4) != 13) {
                                if (field<uint32_t>(d0, 0xd4) != 14) goto L_007AAF0E;
                            }
                            field<uint32_t>(d0, 0xe4) = 5;
                            field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
                            return in_eax;
                        }
                        field<uint32_t>(d0, 0xe4) = 4;
                        field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
                        return in_eax;
                    }
                    field<uint32_t>(d0, 0xe4) = 3;
                    field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
                    return in_eax;
                }
                field<uint32_t>(d0, 0xe4) = 2;
                field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
                return in_eax;
            }
            field<uint32_t>(d0, 0xe4) = 1;
            field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
            return in_eax;
        }
        field<uint32_t>(d0, 0xe4) = 0;
        L_007AAF0E:;
        field<uint32_t>(d0, 0xe0) = field<uint32_t>(d0, 0xe4);
    }
    return 0;
    L_007AAE91:;
    L_007AAEA8:;
    L_007AAEBF:;
    L_007AAED6:;
    L_007AAEED:;
    L_007AAF04:;
    L_007AAF1A:;
}
// 0x007AAF20 - clNameEntryScene__helper_007AAF20
// @lift 007AAF20
// @branches 12
// @indirect 0
// @calls 007AA630, 007AADB0, 007B62E0, 007B6400, 004B75D0, 007AA2D0
uint32_t sub_007AAF20(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r31;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0xf4) != 0) {
        field<uint8_t>(in_eax, 0xfd) = 1;
        sub_007AA630(2, in_edi, in_ebx);
        do {
            r31 = sub_007AADB0(guest_undefined(), guest_undefined());
            if (r31 != 4) {
                if ((eax_unk << 4) - ebx_unk + field<uint32_t>(in_eax, 0xd4) == 0x26) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AAFD6;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AAF46;
                    sub_007B62E0();
                    goto L_007AAFD0;
                }
                if (eax_unk == 0x27) {
                    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AAFD6;
                    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AAF46;
                    sub_007B6400();
                    goto L_007AAFD0;
                }
                if (eax_unk != 0x31) goto L_007AAFD6;
                goto L_007AAFD0;
            }
            if (field<uint32_t>(in_eax, 0xe4) != 4) goto L_007AAFD6;
            L_007AAFD0:;
        } while (__zf__);
        L_007AAFD6:;
        field<uint32_t>(in_eax, 0xd0) = ebx_unk;
        sub_007AA630(0);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xAABB4CC3, field<uint32_t>(in_eax, 0xd0));
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xACE7761, 1);
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
        }
        sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
    }
    return 0;
    L_007AAF46:;
}
// 0x007AB040 - clNameEntryScene__helper_007AB040
// @lift 007AB040
// @this ecx
// @branches 25
// @indirect 0
// @calls 007AA630, 007AA2D0, 007AA150, 007AA220, 007AA4C0, 007AB330, 007FB880, 004B75D0
uint32_t sub_007AB040(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t t53;
    uint32_t t55;
    uint32_t eax_unk = guest_undefined();
    uint32_t _n = guest_undefined();
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a0;
    (void)a1;
    if (field<uint8_t>(in_eax, 0xf4) != 0) {
        if (field<uint32_t>(in_eax, 0xd0) == 4) goto L_007AB091;
        if (field<uint32_t>(in_eax, 0xf0) != 5) goto L_007AB091;
        if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AB2B3;
        if ((field<uint32_t>(in_eax, 0xd0) << 4) - field<uint32_t>(in_eax, 0xd0) + field<uint32_t>(in_eax, 0xd4) != 0x26) {
            if ((field<uint32_t>(in_eax, 0xd0) << 4) - field<uint32_t>(in_eax, 0xd0) + field<uint32_t>(in_eax, 0xd4) != 0x27) goto L_007AB2B3;
        }
        if (field<uint8_t>(in_eax, 0xfe) != 0) goto L_007AB0B4;
        if (field<uint32_t>(in_eax, 0xd0) != 4) goto L_007AB0B4;
        if (field<uint32_t>(in_eax, 0xe4) == 5) {
            if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AB2B3;
        }
        t53 = field<uint32_t>(in_eax, 0xd0);
        field<uint8_t>(in_eax, 0xfd) = 1;
        sub_007AA630(t53, 1, in_ebx);
        if (field<uint32_t>(in_eax, 0xd0) != 4) {
            if ((int32_t)field<uint32_t>(in_eax, 0xf0) >= 5) goto L_007AB0FC;
            if (field<uint8_t>(in_eax, 0xfa) != 0) goto L_007AB0FC;
            if (field<uint8_t>(in_eax, 0xfb) != 0) goto L_007AB0FC;
            t55 = field<uint32_t>(in_eax, 0xf0) + 1;
            ++field<uint32_t>(in_eax, 0xf0);
            if (t55 == 5) {
                field<uint8_t>(in_eax, 0xf7) = 1;
            }
            sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
            goto L_007AB282;
        }
        if (field<uint32_t>(in_eax, 0xf0) == 5) {
            field<uint8_t>(in_eax, 0xf7) = 0;
        }
        if (field<uint32_t>(in_eax, 0xe4) == 4) {
            if (eax_unk <= 0) goto L_007AB282;
            field<uint32_t>(in_eax, 0xf0) = eax_unk - 1;
            gmem<uint32_t>(in_eax + (eax_unk - 1) * 4 + 0xA4) = 0x9FAC00;
            goto L_007AB282;
        }
        if (field<uint32_t>(in_eax, 0xe4) != 5) goto L_007AB282;
        if (field<uint8_t>(in_eax, 0xfc) == 0) goto L_007AB1F0;
        field<uint32_t>(in_eax, 0xa4) = 0x9FAC00;
        field<uint32_t>(in_eax, 0xa8) = 0x9FAC00;
        field<uint32_t>(in_eax, 0xac) = 0x9FAC00;
        field<uint32_t>(in_eax, 0xb0) = 0x9FAC00;
        field<uint32_t>(in_eax, 0xb4) = 0x9FAC00;
        if (field<uint8_t>(in_eax, 0xfe) == 0) {
            field<uint32_t>(in_eax, 0xf0) = 5;
            field<uint32_t>(in_eax, 0xa4) = 0x9FAC04;
            field<uint32_t>(in_eax, 0xa8) = 0x9FAC08;
            field<uint32_t>(in_eax, 0xac) = 0x9FAC0C;
            field<uint32_t>(in_eax, 0xb0) = 0x9FAC00;
            field<uint32_t>(in_eax, 0xb4) = 0x9FAC00;
            field<uint8_t>(in_eax, 0xfc) = 0;
            sub_007AA150(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_eax);
            sub_007AA220(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_eax);
            sub_007AA4C0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            field<uint32_t>(in_eax, 0x4) = _fp0;
            field<uint8_t>(in_eax, 0xf8) = 1;
            field<uint8_t>(in_eax, 0x8) = 1;
        } else {
            field<uint32_t>(in_eax, 0xf0) = 0;
            goto L_007AB282;
            L_007AB1F0:;
            if (eax_unk > 4) goto L_007AB20E;
            if (eax_unk < 5) {
                guest_rep_stos(in_eax + eax_unk * 4 + 0xA4, 0, _n, 0, 4);
            }
            if (field<uint32_t>(in_eax, 0xf0) == 0) {
                field<uint32_t>(in_eax, 0xf0) = 5;
                field<uint32_t>(in_eax, 0xa4) = 0x9FAC04;
                field<uint32_t>(in_eax, 0xa8) = 0x9FAC08;
                field<uint32_t>(in_eax, 0xac) = 0x9FAC0C;
                field<uint32_t>(in_eax, 0xb0) = 0x9FAC00;
                field<uint32_t>(in_eax, 0xb4) = 0x9FAC00;
                sub_007AA150(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_eax);
                sub_007AA220(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_eax);
                sub_007AA4C0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            }
            sub_007AB330(in_eax);
            field<uint32_t>(in_eax, 0x4) = _fp0;
            field<uint8_t>(in_eax, 0xf8) = 1;
            field<uint8_t>(in_eax, 0x8) = 1;
        }
        sub_007FB880();
        L_007AB282:;
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
        }
        field<uint8_t>(in_eax, 0xf6) = 0;
        field<uint16_t>(in_eax, 0xfa) = 0;
        L_007AB2B3:;
    }
    return 0;
    L_007AB091:;
    L_007AB0B4:;
    L_007AB0FC:;
    L_007AB20E:;
}
// 0x007AB2C0 - clNameEntryScene__animation_step_007AB2C0
// @lift 007AB2C0
// @branches 1
// @indirect 0
// @calls 007AA630, 007AB040
uint32_t clNameEntryScene__animation_step_007AB2C0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0xfe) == 0) {
        sub_007AA630(2, in_edi);
        field<uint32_t>(in_eax, 0xd0) = 4;
        field<uint32_t>(in_eax, 0xe4) = 5;
        sub_007AA630(0);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xAABB4CC3, field<uint32_t>(in_eax, 0xd0));
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xACE7761, 1);
        field<uint8_t>(in_eax, 0xfe) = 1;
    return sub_007AB040(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    return in_eax;
}
// 0x007B62E0 - msg_utf16_table_contains_007B62E0
// @lift 007B62E0
// @branches 6
// @indirect 0
uint32_t msg_utf16_table_contains_007B62E0(uint32_t d0, uint32_t in_ebx, uint32_t in_edi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t esi_unk = guest_undefined();
    (void)d0;
    (void)in_ebx;
    (void)in_edi;
    L_007B62E6:;
    L_007B62F0:;
    if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) goto L_007B6316;
    if ((uint16_t)edx_unk != 0) {
        if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_007B6316;
        if ((uint16_t)edx_unk != 0) goto L_007B62F0;
    }
    phi1 = 0;
    goto L_007B631B;
    L_007B6316:;
    phi1 = -4294967295;
    L_007B631B:;
    if (phi1 != 0) {
        if ((int32_t)(esi_unk + 4) < 0xA78318) goto L_007B62E6;
        return eax_unk & 0xFFFFFF00;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007B63A0 - msg_utf16_table_rlookup_007B63A0
// @lift 007B63A0
// @this ecx
// @branches 6
// @indirect 0
uint32_t msg_utf16_table_rlookup_007B63A0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t edi_unk = guest_undefined();
    (void)in_eax;
    (void)self;
    (void)in_esi;
    L_007B63A4:;
    L_007B63B0:;
    if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) goto L_007B63D6;
    if ((uint16_t)esi_unk != 0) {
        if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_007B63D6;
        if ((uint16_t)esi_unk != 0) goto L_007B63B0;
    }
    phi1 = 0;
    goto L_007B63DB;
    L_007B63D6:;
    phi1 = -4294967295;
    L_007B63DB:;
    if (phi1 != 0) {
        if ((int32_t)(edi_unk + 1) < 0x28) goto L_007B63A4;
    return 0;
    }
    return gmem<uint32_t>(edi_unk * 4 + 0xA78278);
}
// 0x007B6400 - msg_utf16_table2_contains_007B6400
// @lift 007B6400
// @branches 6
// @indirect 0
uint32_t msg_utf16_table2_contains_007B6400(uint32_t d0, uint32_t in_ebx, uint32_t in_edi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t esi_unk = guest_undefined();
    (void)d0;
    (void)in_ebx;
    (void)in_edi;
    L_007B6406:;
    L_007B6410:;
    if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) goto L_007B6436;
    if ((uint16_t)edx_unk != 0) {
        if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_007B6436;
        if ((uint16_t)edx_unk != 0) goto L_007B6410;
    }
    phi1 = 0;
    goto L_007B643B;
    L_007B6436:;
    phi1 = -4294967295;
    L_007B643B:;
    if (phi1 != 0) {
        if ((int32_t)(esi_unk + 4) < 0xA783E0) goto L_007B6406;
        return eax_unk & 0xFFFFFF00;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007B64C0 - msg_utf16_table2_rlookup_007B64C0
// @lift 007B64C0
// @this ecx
// @branches 6
// @indirect 0
uint32_t msg_utf16_table2_rlookup_007B64C0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t edi_unk = guest_undefined();
    (void)in_eax;
    (void)self;
    (void)in_esi;
    L_007B64C4:;
    L_007B64D0:;
    if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) goto L_007B64F6;
    if ((uint16_t)esi_unk != 0) {
        if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_007B64F6;
        if ((uint16_t)esi_unk != 0) goto L_007B64D0;
    }
    phi1 = 0;
    goto L_007B64FB;
    L_007B64F6:;
    phi1 = -4294967295;
    L_007B64FB:;
    if (phi1 != 0) {
        if ((int32_t)(edi_unk + 1) < 10) goto L_007B64C4;
    return 0;
    }
    return gmem<uint32_t>(edi_unk * 4 + 0xA783B8);
}
// 0x007F17D0 - clNameEntryScene__vslot6_00A0943C
// @lift 007F17D0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clNameEntryScene__vslot6_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA093E8, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F1803;
    L_007F1803:;
    return 0;
}
// 0x007F1810 - clNameEntryScene__dtor_00A0943C
// @lift 007F1810
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F1840
uint32_t clNameEntryScene__dtor_00A0943C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F1840(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F1840 - clNameEntryScene__vtable_init_007F1840
// @lift 007F1840
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A9DC0, 007E8F40
uint32_t sub_007F1840(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0943C;
    v_m8 = 1;
    sub_007A9DC0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t14 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t14, t14);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r16 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007F18D0 - clNameEntryScene__vslot7_00A0943C
// @lift 007F18D0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007A9EF0
uint32_t clNameEntryScene__vslot7_00A0943C(uint32_t self)
{
    return sub_007A9EF0(self);
}
// 0x007F18E0 - clNameEntryScene__vslot8_00A0943C
// @lift 007F18E0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007A9EF0, 007AA630, 007FB330, 007B5690
uint32_t clNameEntryScene__vslot8_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    double _fp0 = guest_undefined();
    sub_007A9EF0(self, in_edi, in_esi);
    _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0xC0 + 0x64) + 0x14);
    invoke(_ct, 0x37DBDC3A, 1);
    sub_007AA630(0);
    gmem<uint32_t>(self + 0xC0 + 0x4) = _fp0;
    gmem<uint8_t>(self + 0xC0 + 0x8) = 1;
    sub_007FB330(1);
    sub_007B5690();
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    return invoke(_ct, 0x16EF4ED9, 1);
}
// 0x007F1950 - clNameEntryScene__vslot9_00A0943C
// @lift 007F1950
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B56C0
uint32_t clNameEntryScene__vslot9_00A0943C(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0x37DBDC3A, 2, in_esi);
    field<uint8_t>(self, 0x1bf) = 1;
    return sub_007B56C0();
}
// 0x007F19B0 - clNameEntryScene__vslot12_00A0943C
// @lift 007F19B0
// @this ecx
// @branches 2
// @indirect 0
uint32_t clNameEntryScene__vslot12_00A0943C(uint32_t self)
{
    if (field<uint8_t>(self, 0x1b6) != 0) goto L_007F19C5;
    if (field<uint8_t>(self, 0x1b9) == 0) {
        return 0;
    }
    return 1;
    L_007F19C5:;
}
// 0x007F19D0 - clNameEntryScene__vslot14_00A0943C
// @lift 007F19D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clNameEntryScene__vslot14_00A0943C(uint32_t self)
{
    return (field<uint32_t>(self, 0x190) << 4) - field<uint32_t>(self, 0x190) + field<uint32_t>(self, 0x194);
}
// 0x007F19F0 - clNameEntryScene__vslot15_00A0943C
// @lift 007F19F0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007AA950
uint32_t clNameEntryScene__vslot15_00A0943C(uint32_t self)
{
    return sub_007AA950(self);
}
// 0x007F1A00 - clNameEntryScene__vslot16_00A0943C
// @lift 007F1A00
// @this ecx
// @branches 0
// @indirect 0
// @calls 007AAB70
uint32_t clNameEntryScene__vslot16_00A0943C(uint32_t self)
{
    return sub_007AAB70(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
}
// 0x007F1A10 - clNameEntryScene__vslot17_00A0943C
// @lift 007F1A10
// @this ecx
// @branches 1
// @indirect 0
// @calls 007AB040
uint32_t clNameEntryScene__vslot17_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t24;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t25;
    uint32_t t27;
    sub_007AB040(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), in_edi, in_esi);
    t24 = (field<uint32_t>(self, 0x190) << 4) - field<uint32_t>(self, 0x190) + field<uint32_t>(self, 0x194);
    g_00EB8FA8 = (field<uint32_t>(self, 0x190) << 4) - field<uint32_t>(self, 0x190) + field<uint32_t>(self, 0x194);
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebd) != (uint8_t)(t24 & 0xFFFFFF00)) {
        t25 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14);
        field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x480) = (uint8_t)ecx_unk;
        field<uint8_t>(t25, 0x481) = (uint8_t)ecx_unk;
        return t25;
    }
    t27 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14);
    field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebc) = (uint8_t)ecx_unk;
    return t27;
}
// 0x007F1A60 - clNameEntryScene__vslot18_00A0943C
// @lift 007F1A60
// @this ecx
// @branches 6
// @indirect 0
// @calls 007AAF20
uint32_t clNameEntryScene__vslot18_00A0943C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r19 = invoke(_ct, in_esi, a2);
    if ((uint8_t)r19 == 0) goto L_007F1AB6;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007F1AB6;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        goto L_007F1AB2;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
        goto L_007F1AB2;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6c) != 0) {
        sub_007AAF20(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        goto L_007F1AB6;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) == 0) goto L_007F1AB6;
    L_007F1AB2:;
    invoke(_ct);
    L_007F1AB6:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    return invoke(_ct, self + 0xC0);
}
// 0x007FFAF0 - table_dispatch_007FFAF0
// @lift 007FFAF0
// @this ecx
// @branches 9
// @indirect 0
// @calls 007FB820, 007AA950, 007AAB70, 007AAF20, 007AB040, 007AB2C0
uint32_t table_dispatch_007FFAF0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r19;
    (void)in_edi;
    if (field<uint32_t>(self, 0x1088) == 0) {
        if (field<uint8_t>(self, 0xd8a) == 0) {
            if (gmem<uint8_t>(self + 0xC94 + 0xF9) == 0) goto L_007FFB92;
        }
        if (field<uint8_t>(self, 0xd8d) == 0) {
            field<uint16_t>(g_00EC2A08, 0x164) = 0x101;
            r19 = sub_007FB820(self, in_esi);
            if ((int32_t)r19 > 0) {
                if (field<uint8_t>(g_00EAEE6C, 0x69) != 0) {
    return sub_007AA950();
                }
                if (field<uint8_t>(g_00EAEE6C, 0x6a) != 0) {
    return sub_007AAB70(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
                }
                if (field<uint8_t>(g_00EAEE6C, 0x6c) != 0) {
    return sub_007AAF20(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
                }
                if (field<uint8_t>(g_00EAEE6C, 0x6b) == 0) goto L_007FFB92;
    return sub_007AB040(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            }
    return sub_007AB2C0();
        }
        field<uint16_t>(g_00EC2A08, 0x164) = 0;
        field<uint32_t>(self, 0x1088) = 3;
        L_007FFB92:;
    }
    return 0;
}
    }
}
#include "mkdx/ui/clNameEntryAnimation.h"
