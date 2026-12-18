// ---------------------------------------------------------------------------
// clNameEntryAnimation.cpp - reconstructed runtime sources, group "clNameEntryAnimation" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clNameEntryAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A9D90 - clNameEntryAnimation__dtor_delete_009FAC18
// @lift 007A9D90
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A9DC0
uint32_t clNameEntryAnimation__dtor_delete_009FAC18(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007A9DC0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007A9DC0 - clNameEntryAnimation__vtable_init_007A9DC0
// @lift 007A9DC0
// @this ecx
// @branches 5
// @indirect 0
// @calls 004B86A0, 004B9DF0, 0060D900, 00402CD0
uint32_t sub_007A9DC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a11)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t52;
    uint32_t eax_unk = guest_undefined();
    uint32_t t55;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t58;
    uint32_t t61;
    uint32_t t65;
    uint32_t r68;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a11;
    g_exceptionList = frame - 12;
    a0 = 0x9FAC18;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x90) != 0) {
        t52 = field<uint32_t>(a0, 0x90);
        v_m14 = field<uint32_t>(a0, 0x90);
        if (t52 != 0) {
            sub_004B86A0(eax_unk);
            t55 = field<uint32_t>(a0, 0x90);
            --g_00EAF02C;
            free(t55);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x90) = 0;
    }
    if (field<uint32_t>(a0, 0x94) != 0) {
        t58 = field<uint32_t>(a0, 0x94);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0x94);
        if (t58 != 0) {
            sub_004B86A0(eax_unk);
            t61 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t61, t61);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x94) = 0;
    }
    if (field<uint32_t>(a0, 0x98) != 0) {
        sub_004B9DF0();
        t65 = field<uint32_t>(a0, 0x98);
        --g_00EAF02C;
        free(t65);
        field<uint32_t>(a0, 0x98) = 0;
    }
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 2;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r68 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r68;
}
// 0x007AA150 - clNameEntryAnimation__helper_007AA150
// @lift 007AA150
// @this ecx
// @branches 4
// @indirect 0
// @calls 00891070
uint32_t sub_007AA150(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t43;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t44;
    uint32_t edx_unk = guest_undefined();
    uint32_t r47;
    uint32_t _ct;
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    t43 = field<uint32_t>(a0, 0xd0);
    a0 = (field<uint32_t>(a0, 0xd0) << 4) - field<uint32_t>(a0, 0xd0) + field<uint32_t>(a0, 0xd4);
    if (t43 == 4) {
        a0 = 0xFFFFFFFF;
    }
    do {
        t44 = field<uint32_t>(field<uint32_t>(a0, 0x14), 0xd4);
        field<uint32_t>(ebp_unk, 0xfffffff8) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(a0, 0xec) * 4 + 0xA78268) + esi_unk * 4);
        if (t44 != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = edx_unk;
            r47 = sub_00891070(g_00A77EA0);
            r47 = field<uint32_t>(ebp_unk, 0xfffffff8);
        }
        if (esi_unk == field<uint32_t>(ebp_unk, 0x8)) {
        }
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, ecx_unk);
    } while ((int32_t)(esi_unk + 1) < 0x3C);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x10F9AA32, field<uint32_t>(a0, 0xec));
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    return invoke(_ct, 0xADB1B321, field<uint32_t>(a0, 0xe8));
}
// 0x007AA220 - clNameEntryAnimation__helper_007AA220
// @lift 007AA220
// @this ecx
// @branches 8
// @indirect 0
// @calls 00891070
uint32_t sub_007AA220(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r12;
    uint32_t _ct;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    do {
        if (edi_unk == 0) {
            goto L_007AA26E;
        }
        if (edi_unk == 1) {
            goto L_007AA26E;
        }
        if (edi_unk == 2) {
            goto L_007AA26E;
        }
        if (edi_unk == 3) {
            goto L_007AA26E;
        }
        if (edi_unk != 4) goto L_007AA26E;
        L_007AA26E:;
        if (field<uint32_t>(field<uint32_t>(a0, 0x14), 0xd4) != 0) {
            v_m8 = esi_unk;
            r12 = sub_00891070(a0);
            r12 = ebx_unk;
        }
        if (field<uint8_t>(a0, 0xfc) != 0) {
        }
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, esi_unk);
    } while ((int32_t)(edi_unk + 1) < 5);
    return 0;
}
// 0x007AA4C0 - clNameEntryAnimation__helper_007AA4C0
// @lift 007AA4C0
// @branches 16
// @indirect 0
uint32_t sub_007AA4C0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r42;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(in_eax, 0xd0) == 4) {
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
    if (field<uint32_t>(in_eax, 0xf0) == 0) goto L_007AA555;
    if (field<uint32_t>(in_eax, 0xe8) != 0) goto L_007AA555;
    if ((field<uint32_t>(in_eax, 0xd0) << 4) - field<uint32_t>(in_eax, 0xd0) + field<uint32_t>(in_eax, 0xd4) != 0x26) {
        if ((field<uint32_t>(in_eax, 0xd0) << 4) - field<uint32_t>(in_eax, 0xd0) + field<uint32_t>(in_eax, 0xd4) != 0x27) goto L_007AA555;
    }
    L_007AA555:;
    if (edi_unk == 0) {
        goto L_007AA591;
    }
    if (edi_unk == 1) {
        goto L_007AA591;
    }
    if (edi_unk == 2) {
        goto L_007AA591;
    }
    if (edi_unk == 3) {
        goto L_007AA591;
    }
    if (edi_unk != 4) goto L_007AA591;
    L_007AA591:;
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x18);
    r42 = invoke(_ct, ebx_unk);
    if (r42 == 2) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, ebx_unk, 1);
    }
    if ((int32_t)edi_unk > 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x7A9C52AE, 2);
    }
    if ((int32_t)edi_unk > 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x91ABE9AD, 2);
    }
    if ((int32_t)edi_unk > 2) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x7E698293, 2);
    }
    if ((int32_t)edi_unk > 3) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x9CB599EA, 2);
    }
    if ((int32_t)edi_unk > 4) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x7377F2D4, 2);
    }
    return 0;
}
// 0x007AA630 - helper_clNameEntryAnimation_007AA630
// @lift 007AA630
// @this ecx
// @branches 27
// @indirect 0
uint32_t helper_clNameEntryAnimation_007AA630(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t _ct;
    uint32_t t63;
    uint32_t edi_unk = guest_undefined();
    uint32_t t74;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    if (field<uint32_t>(in_esi, 0xd0) != 4) {
        if (a0 != 0) {
            if (a0 != 0) {
                if (a0 != 0) goto L_007AA90C;
                _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xe8) * 4 + 0xA77E98) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4), 0);
            }
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xe8) * 4 + 0xA77E98) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4), 2);
            t63 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xe8) * 4 + 0xA77E98) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4);
            field<uint32_t>(in_esi, 0xd8) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xe8) * 4 + 0xA77E98) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4);
            field<uint8_t>(in_esi, 0xf5) = 1;
            return t63;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0xe8) * 4 + 0xA77E98) + ((field<uint32_t>(in_esi, 0xd0) << 4) - field<uint32_t>(in_esi, 0xd0) + field<uint32_t>(in_esi, 0xd4)) * 4), 1);
    }
    if ((int32_t)field<uint32_t>(in_esi, 0xe4) < 4) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x48D9E9F3, field<uint32_t>(in_esi, 0xe4));
    }
    if (field<uint32_t>(in_esi, 0xe4) == 4) goto L_007AA859;
    if (field<uint32_t>(in_esi, 0xe4) == 4) {
        if (field<uint32_t>(in_esi, 0xe4) != 4) goto L_007AA90C;
        if (field<uint32_t>(in_esi, 0xe4) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x4D082A91, 0);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 1) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0xD4EA4C90, 0);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 2) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x15649350, 0);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 3) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x3C5F86D3, 0);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 4) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x12034C47, 0);
        }
        if (field<uint32_t>(in_esi, 0xe4) != 5) goto L_007AA90C;
    } else {
        if (field<uint32_t>(in_esi, 0xe4) == 0) {
            goto L_007AA81C;
        }
        if (field<uint32_t>(in_esi, 0xe4) == 1) {
            goto L_007AA81C;
        }
        if (field<uint32_t>(in_esi, 0xe4) == 2) {
            goto L_007AA81C;
        }
        if (field<uint32_t>(in_esi, 0xe4) == 3) {
            goto L_007AA81C;
        }
        if (field<uint32_t>(in_esi, 0xe4) == 4) {
            goto L_007AA81C;
        }
        if (field<uint32_t>(in_esi, 0xe4) != 5) goto L_007AA81C;
        L_007AA81C:;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, edi_unk, 2);
        if ((int32_t)field<uint32_t>(in_esi, 0xe4) < 4) {
            t74 = field<uint32_t>(in_esi, 0xe4);
            field<uint32_t>(in_esi, 0xec) = field<uint32_t>(in_esi, 0xe4);
            field<uint32_t>(in_esi, 0xe8) = (int32_t)(t74 - (t74 & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
        }
        field<uint32_t>(in_esi, 0xd8) = edi_unk;
        field<uint8_t>(in_esi, 0xf5) = 1;
    return 0;
        L_007AA859:;
        if (field<uint32_t>(in_esi, 0xe4) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x4D082A91, 1);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 1) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0xD4EA4C90, 1);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 2) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x15649350, 1);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 3) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x3C5F86D3, 1);
        }
        if (field<uint32_t>(in_esi, 0xe4) == 4) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0x12034C47, 1);
        }
        if (field<uint32_t>(in_esi, 0xe4) != 5) goto L_007AA90C;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, 0xD5E3B1AE);
    L_007AA90C:;
    return 0;
}
// 0x007AA920 - clNameEntryAnimation__vslot2_009FAC18
// @lift 007AA920
// @this ecx
// @branches 3
// @indirect 0
uint32_t clNameEntryAnimation__vslot2_009FAC18(uint32_t self)
{
    if (field<uint8_t>(self, 0x80) == 0) goto L_007AA94B;
    if (field<uint8_t>(field<uint32_t>(self, 0x90), 0x40) == 0) goto L_007AA94B;
    if (field<uint8_t>(field<uint32_t>(self, 0x94), 0x40) != 0) {
        return 1;
    }
    return 0;
    L_007AA94B:;
}
// 0x007AB470 - clNameEntryAnimation__dtor_009FAC18
// @lift 007AB470
// @this ecx
// @branches 22
// @indirect 0
// @calls 004B8C30, 007AA630, 007AA950, 007AA2D0, 007C31C0, 007AA150, 007AA220, 007AA4C0
uint32_t clNameEntryAnimation__dtor_009FAC18(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t _ct;
    uint32_t r67;
    uint32_t r68;
    uint32_t t73;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r81;
    double _fp0;
    (void)in_ebx;
    sub_004B8C30(self, in_edi, in_esi);
    sub_004B8C30(field<uint32_t>(self, 0x94));
    if (field<uint8_t>(self, 0x80) == 0) goto L_007AB647;
    if (field<uint8_t>(self, 0xf4) != 0) goto L_007AB4BB;
    _fp0 = field<uint32_t>(self, 0x4);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        field<uint8_t>(self, 0xf4) = 1;
    }
    if (field<uint8_t>(self, 0xff) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r67 = invoke(_ct, 0x37DBDC3A);
        if ((uint8_t)r67 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007AB647;
        }
        field<uint8_t>(self, 0xff) = 0;
    }
    if (field<uint8_t>(self, 0xf5) == 0) goto L_007AB626;
    if (field<uint8_t>(self, 0xf8) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r68 = invoke(_ct, field<uint32_t>(self, 0xd8));
        if ((uint8_t)r68 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007AB626;
        }
        if (field<uint8_t>(self, 0xf7) != 0) {
            sub_007AA630(2);
            field<uint32_t>(self, 0xd0) = 4;
            field<uint32_t>(self, 0xe4) = 5;
            sub_007AA630(0);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, field<uint32_t>(self, 0xd0));
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
            field<uint8_t>(self, 0xf7) = 0;
        }
        t73 = field<uint32_t>(self, 0xd0);
        field<uint16_t>(self, 0xf5) = 0x100;
        if (t73 != 4) {
            if (field<uint32_t>(self, 0xe8) != 0) goto L_007AB626;
            if ((ecx_unk << 4) - ecx_unk + field<uint32_t>(self, 0xd4) != 0x26) {
                if (eax_unk != 0x27) goto L_007AB626;
            }
            sub_007AA950();
            goto L_007AB626;
        }
        if (field<uint32_t>(self, 0xe4) != 4) goto L_007AB626;
        if (field<uint32_t>(self, 0xf0) == 0) {
            sub_007AA630(2);
            field<uint32_t>(self, 0xd0) = 0;
            field<uint32_t>(self, 0xd4) = 0;
            field<uint32_t>(self, 0xe4) = 0;
            sub_007AA630(0);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xAABB4CC3, field<uint32_t>(self, 0xd0));
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xACE7761, 1);
            sub_007AA2D0(guest_undefined(), guest_undefined(), guest_undefined());
        }
        if (field<uint8_t>(self, 0xf8) == 0) goto L_007AB64A;
    }
    _fp0 = field<uint32_t>(self, 0x4);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        field<uint8_t>(self, 0xf9) = 1;
    }
    L_007AB647:;
    return 0;
    L_007AB64A:;
    if (field<uint8_t>(self, 0xfd) != 0) {
        field<uint32_t>(self, 0xc4) = 0;
        gmem<uint32_t>(self + 0xC4 + 0x4) = 0;
        gmem<uint32_t>(self + 0xC4 + 0x8) = 0;
        goto L_007AB670;
        L_007AB670:;
        if (field<uint32_t>(self, 0xf0) != eax_unk) {
            esi_unk = (uint16_t)(gmem<uint32_t>(edx_unk) & 0xFFFF0000 | gmem<uint16_t>(gmem<uint32_t>(edx_unk)) & 0xFFFF);
            if ((int32_t)(eax_unk + 1) < 5) goto L_007AB670;
        }
        r81 = sub_007C31C0(self + 0xC4, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        field<uint8_t>(self, 0xfc) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | r81 != 0 & 0xFF);
        field<uint8_t>(self, 0xfd) = 0;
    }
    sub_007AA150(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self);
    sub_007AA220(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self);
    return sub_007AA4C0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    L_007AB4BB:;
    L_007AB626:;
}
// 0x007C2390 - clNameEntryAnimation__get_field_0x2_007C2390
// @lift 007C2390
// @this ecx
// @branches 5
// @indirect 0
// @calls 008C68A1
uint32_t clNameEntryAnimation__get_field_0x2_007C2390(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t8;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    if ((uint16_t)gmem<uint16_t>(self) != 0) {
        do {
            if ((uint16_t)eax_unk == 0x20) goto L_007C23C9;
            if ((uint16_t)eax_unk != 0x3000) {
                esi_unk = (uint16_t)eax_unk;
            }
        } while ((uint16_t)field<uint16_t>(ecx_unk, 0x2) != 0);
    }
    esi_unk = 0;
    do {
        t8 = gmem<uint16_t>(eax_unk);
        gmem<uint16_t>(d0 - (frame - 0x204) + eax_unk * 1) = (uint16_t)gmem<uint16_t>(eax_unk);
    } while ((uint16_t)t8 != 0);
    return sub_008C68A1(g_00A57ABC);
    L_007C23C9:;
}
// 0x007C24A0 - clNameEntryAnimation__helper_007C24A0
// @lift 007C24A0
// @this ecx
// @branches 21
// @indirect 0
// @calls 008C68A1
uint32_t sub_007C24A0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t15;
    uint32_t t16;
    uint32_t v_m8;
    uint32_t v_m20C;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    t14 = gmem<uint16_t>(self);
    v_m20C = 0;
    if ((uint16_t)t14 != 0) {
        do {
            L_007C24D5:;
            if ((uint16_t)edi_unk == gmem<uint16_t>(eax_unk * 2 + 0x98D1C8)) {
                if (eax_unk + 1 < 0x1D) goto L_007C24D5;
            } else {
                if (eax_unk + 1 != 0) goto L_007C2513;
            }
            do {
                if ((uint16_t)edi_unk == gmem<uint16_t>(eax_unk)) goto L_007C2513;
            } while (eax_unk + 2 < 0x98D40A);
            if ((uint16_t)ecx_unk != 0x3000) {
                if (eax_unk != 0x20) goto L_007C2521;
            }
        } while ((uint16_t)field<uint16_t>(esi_unk, 0x2) != 0);
        goto L_007C2543;
        L_007C2521:;
        if ((uint16_t)gmem<uint16_t>(esi_unk) != 0) {
            do {
                t15 = gmem<uint16_t>(esi_unk + ebx_unk * 1 + 0x2);
                ebx_unk = (uint16_t)ecx_unk;
            } while ((uint16_t)t15 != 0);
        }
    }
    if ((uint16_t)field<uint16_t>(ebx_unk, 0xfffffffe) == 0) goto L_007C259B;
    do {
        L_007C2552:;
        if ((uint16_t)ecx_unk == gmem<uint16_t>(eax_unk * 2 + 0x98D1C8)) {
            if (eax_unk + 1 < 0x1D) goto L_007C2552;
        } else {
            if (eax_unk + 1 != 0) goto L_007C258F;
        }
        do {
            if ((uint16_t)ecx_unk == gmem<uint16_t>(eax_unk)) goto L_007C258F;
        } while (eax_unk + 2 < 0x98D40A);
        if ((uint16_t)ecx_unk != 0x3000) {
            if ((uint16_t)ecx_unk != 0x20) goto L_007C259B;
        }
    } while ((uint16_t)field<uint16_t>(ebx_unk, 0xfffffffc) != 0);
    L_007C259B:;
    ebx_unk = 0;
    do {
        t16 = gmem<uint16_t>(eax_unk);
        gmem<uint16_t>(d0 - (frame - 0x206) + eax_unk * 1) = (uint16_t)gmem<uint16_t>(eax_unk);
    } while ((uint16_t)t16 != 0);
    return sub_008C68A1(g_00A57ABC);
    L_007C2513:;
    L_007C2543:;
    L_007C258F:;
}
// 0x007C25D0 - utf16_copy_at_to_a_007C25D0
// @lift 007C25D0
// @this ecx
// @branches 5
// @indirect 0
uint32_t utf16_copy_at_to_a_007C25D0(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)d0;
    do {
    } while ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    if ((int32_t)(eax_unk - (in_eax + 2)) >> 1 > 0) {
        do {
            if (gmem<uint16_t>(in_eax - self + ecx_unk * 1) == 0x40) {
                goto L_007C260F;
            }
            if ((uint16_t)eax_unk != 0xFF20) goto L_007C260F;
            L_007C260F:;
            ecx_unk = (uint16_t)eax_unk;
        } while (esi_unk - 1 != 0);
        ecx_unk = 0;
    return 0;
    }
    self = 0;
    return 0;
}
// 0x007C26C0 - clNameEntryAnimation__helper_007C26C0
// @lift 007C26C0
// @this ecx
// @branches 17
// @indirect 0
uint32_t sub_007C26C0(uint32_t self, uint32_t d0, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    goto L_007C26D0;
    L_007C26D0:;
    if ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0) goto L_007C26D0;
    if ((int32_t)(eax_unk - (a0 + 2)) >> 1 > 0) {
        L_007C26F0:;
        goto L_007C2700;
        L_007C2700:;
        if ((uint16_t)ecx_unk == gmem<uint16_t>(eax_unk * 2 + 0x98D830)) goto L_007C2721;
        if ((uint16_t)ecx_unk != gmem<uint16_t>(eax_unk * 2 + 0x98D832)) {
            if (eax_unk + 2 < 0x9E) goto L_007C2700;
            goto L_007C2721;
        }
        L_007C2721:;
        if (eax_unk == 0x9E) {
            if ((uint16_t)ecx_unk != 0xFF9E) goto L_007C2763;
            if (esi_unk != 0) {
                L_007C2740:;
                if ((uint16_t)ecx_unk != gmem<uint16_t>(eax_unk * 2 + 0x98DAB0)) {
                    if (eax_unk + 1 < 0x17) goto L_007C2740;
                }
                if (eax_unk == 0x17) goto L_007C27B6;
                field<uint16_t>(edx_unk, 0xfffffffe) = (uint16_t)(eax_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk * 2 + 0x98DAE0) & 0xFFFF);
                goto L_007C27B6;
            }
            if ((uint16_t)ecx_unk != 0xFF9F) goto L_007C27A3;
            if (esi_unk != 0) {
                goto L_007C2780;
                L_007C2780:;
                if ((uint16_t)ecx_unk != gmem<uint16_t>(eax_unk * 2 + 0x98D40C)) {
                    if (eax_unk + 1 < 5) goto L_007C2780;
                }
                if (eax_unk == 0x17) goto L_007C27B6;
                field<uint16_t>(edx_unk, 0xfffffffe) = (uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk * 2 + 0x98D6DC) & 0xFFFF);
                goto L_007C27B6;
            }
            edx_unk = (uint16_t)(eax_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk * 2 + 0x98D970) & 0xFFFF);
        } else {
            edx_unk = (uint16_t)ecx_unk;
        }
        L_007C27B6:;
        a0 = a0_unk + 2;
        if ((int32_t)(esi_unk + 1) < (int32_t)edi_unk) goto L_007C26F0;
        edx_unk = 0;
    return 0;
    }
    d0 = 0;
    return 0;
    L_007C2763:;
    L_007C27A3:;
}
// 0x007C3140 - clNameEntryAnimation__helper_007C3140
// @lift 007C3140
// @branches 1
// @indirect 0
// @calls 007C25D0, 007C2FF0, 008C68A1, 007C28C0
uint32_t sub_007C3140(uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r20;
    uint32_t v_m8;
    (void)a1;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    sub_007C25D0(frame - 0x204);
    r20 = sub_007C2FF0(frame - 0x204);
    if (r20 != 0) {
    return sub_008C68A1(g_00A57ABC);
    }
    sub_007C28C0(frame - 0x204, frame - 0x204, frame - 0x204);
    sub_007C2FF0(frame - 0x204);
    return sub_008C68A1(g_00A57ABC);
}
// 0x007C31C0 - clNameEntryAnimation__helper_007C31C0
// @lift 007C31C0
// @this ecx
// @branches 25
// @indirect 0
// @calls 007C2630, 007C26C0, 007C27E0, 007C2390, 007C2D70, 007C1E70, 007C2850, 007C2410, 008C68A1, 007C24A0, 007C3140, 007C2070, 007C25D0, 007C2FF0, 007C28C0
uint32_t sub_007C31C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r65;
    uint32_t edi_unk = guest_undefined();
    uint32_t r66;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r73;
    uint32_t r74;
    uint32_t r76;
    uint32_t r78;
    uint32_t r79;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    sub_007C2630(in_edi, in_esi);
    sub_007C26C0(guest_undefined(), guest_undefined(), frame - 0x404);
    sub_007C27E0(frame - 0x404);
    sub_007C2390(frame - 0x404);
    r65 = sub_007C2D70();
    if (r65 == 0) goto L_007C3252;
    if (g_00A779A8 != 0) {
        do {
            r66 = sub_007C1E70(edi_unk, 2);
            if (r66 == 0) goto L_007C32EA;
        } while (gmem<uint32_t>(esi_unk * 4 + 0xA779AC) != 0);
    }
    sub_007C2850(ebp_unk - 0x204);
    sub_007C2410(ebp_unk - 0x204);
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    if ((int32_t)(eax_unk - edx_unk) >> 1 >= 7) {
        if (g_00A7797C == 0) goto L_007C32D4;
        do {
            do {
            } while ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            if (eax_unk == esi_unk) goto L_007C3300;
            L_007C32C0:;
            if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(edx_unk + ecx_unk * 1) & 0xFFFF) == (uint16_t)(ebx_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF)) {
                if (eax_unk != 0) goto L_007C32C0;
                L_007C32D4:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
                L_007C32EA:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            }
        } while (gmem<uint32_t>(edi_unk * 4 + 0xA77980) != 0);
    }
    sub_007C24A0(ebp_unk - 0x404, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (g_00A77BA0 != 0) {
        do {
            do {
            } while ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            if (eax_unk == esi_unk) goto L_007C3397;
            do {
            } while ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            if ((int32_t)(eax_unk - edi_unk) >> 1 != esi_unk) goto L_007C3397;
            L_007C3370:;
            if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk + ecx_unk * 1) & 0xFFFF) == (uint16_t)(edi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF)) {
                if (esi_unk != 0) goto L_007C3370;
                L_007C3384:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            }
        } while (gmem<uint32_t>(ebx_unk * 4 + 0xA77BA4) != 0);
    }
    r73 = sub_007C3140(guest_undefined(), ebp_unk - 0x404);
    if (r73 != 0) goto L_007C32D4;
    r74 = sub_007C2070(ebp_unk - 0x204, ebp_unk - 0x404, ebp_unk - 0x204, 0);
    if (r74 == 0) goto L_007C3384;
    goto L_007C33E0;
    L_007C33E0:;
    sub_007C25D0(ebp_unk - 0x604);
    r76 = sub_007C2FF0(ebp_unk - 0x604);
    if (r76 != 0) goto L_007C32D4;
    sub_007C28C0(ebp_unk - 0x604, ebp_unk - 0x604, ebp_unk - 0x604);
    r78 = sub_007C2FF0(ebp_unk - 0x604);
    if (r78 != 0) goto L_007C32D4;
    r79 = sub_007C2070(ebp_unk - 0x404, ebp_unk - 0x204, esi_unk);
    if (r79 != 0) goto L_007C33E0;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_007C3252:;
    L_007C3300:;
    L_007C3397:;
}
    }
}
#include "mkdx/ui/clNameEntryScene.h"
