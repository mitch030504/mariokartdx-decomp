// ---------------------------------------------------------------------------
// clVersionUpdateAnimation.cpp - reconstructed runtime sources, group "clVersionUpdateAnimation" (8 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clVersionUpdateAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007B56F0 - clVersionUpdateAnimation__vslot6_009FB540
// @lift 007B56F0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clVersionUpdateAnimation__vslot6_009FB540(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9FB4A0, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007B5717;
    L_007B5717:;
    return 0;
}
// 0x007B58B0 - clVersionUpdateAnimation__dtor_009FB540
// @lift 007B58B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B58E0
uint32_t clVersionUpdateAnimation__dtor_009FB540(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007B58E0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007B58E0 - clVersionUpdateAnimation__vtable_init_007B58E0
// @lift 007B58E0
// @this ecx
// @branches 11
// @indirect 0
// @calls 005E5CB0, 004B9DF0, 004B86A0, 00402CD0
uint32_t sub_007B58E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t76;
    uint32_t t78;
    uint32_t t80;
    uint32_t t83;
    uint32_t t86;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t89;
    uint32_t t91;
    uint32_t eax_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FB540;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0xb8) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb8) = 0;
    }
    if (field<uint32_t>(a0, 0xf4) != 0) {
        t76 = field<uint32_t>(a0, 0xf4);
        --g_00EAF02C;
        free(t76);
        field<uint32_t>(a0, 0xf4) = 0;
    }
    field<uint32_t>(a0, 0xfc) = 0;
    if (field<uint32_t>(a0, 0xec) >= 8) {
        t78 = field<uint32_t>(a0, 0xd8);
        --g_00EAF02C;
        free(t78);
    }
    field<uint32_t>(a0, 0xec) = 7;
    field<uint32_t>(a0, 0xe8) = 0;
    field<uint16_t>(a0, 0xd8) = 0;
    if (field<uint32_t>(a0, 0xd0) >= 8) {
        t80 = field<uint32_t>(a0, 0xbc);
        --g_00EAF02C;
        free(t80);
    }
    field<uint32_t>(a0, 0xd0) = 7;
    field<uint32_t>(a0, 0xcc) = 0;
    field<uint16_t>(a0, 0xbc) = 0;
    if (field<uint32_t>(a0, 0xb4) != 0) {
        sub_004B9DF0(0);
        t83 = field<uint32_t>(a0, 0xb4);
        --g_00EAF02C;
        free(t83);
        field<uint32_t>(a0, 0xb4) = 0;
    }
    if (field<uint32_t>(a0, 0xb0) != 0) {
        sub_004B86A0(field<uint32_t>(a0, 0xb0));
        t86 = field<uint32_t>(a0, 0xb0);
        --g_00EAF02C;
        free(t86);
        field<uint32_t>(a0, 0xb0) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00402CD0(a0 + 0x38);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t89 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t89);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t91 = field<uint32_t>(a0, 0x4);
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t91 + t91 * 2) * 4) == a0) {
        eax_unk = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == a0) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(a0, 0xc);
    }
    if (field<uint32_t>(a0, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0xc), 0x10) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(a0, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0x10), 0xc) = field<uint32_t>(a0, 0xc);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
}
// 0x007B5C60 - clVersionUpdateAnimation__vslot2_009FB540
// @lift 007B5C60
// @this ecx
// @branches 12
// @indirect 0
// @calls 007B5FC0, 007B6090, 007B5EC0, 007B6240, 00402DE0, 00884F90, 005E5CB0
uint32_t clVersionUpdateAnimation__vslot2_009FB540(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t r39;
    uint32_t phi1;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t43;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r46;
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    _d = field<uint32_t>(self, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(self, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) == 0) {
        sub_007B5FC0(_n % _d, guest_undefined(), guest_undefined());
    return sub_007B6090(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    if (field<uint32_t>(self, 0x10c) == 0) goto L_007B5CEC;
    r39 = sub_007B5EC0(_n % _d);
    if ((uint8_t)r39 == 0) {
        if (field<uint32_t>(self, 0x10c) - 1 != 0) {
            if (field<uint32_t>(self, 0x10c) - 1 - 1 != 0) {
                if (field<uint32_t>(self, 0x10c) - 1 - 1 - 1 != 0) goto L_007B5CD6;
                phi1 = 0xDC2E2DEB;
                goto L_007B5CD0;
            }
            phi1 = 0x5ABA5F45;
            goto L_007B5CD0;
        }
        phi1 = 0x91E68CE0;
        L_007B5CD0:;
        sub_007B6240(guest_undefined(), guest_undefined(), guest_undefined(), phi1);
        L_007B5CD6:;
        field<uint32_t>(self, 0x108) = field<uint32_t>(self, 0x10c);
        field<uint32_t>(self, 0x10c) = 0;
    }
    gmem<uint8_t>(self + 0x38 + 0x75) = 1;
    if (field<uint32_t>(self, 0x40) == 0) goto L_007B5D24;
    if (gmem<uint8_t>(self + 0x38 + 0x74) == 0) {
        sub_00402DE0(self + 0x38);
    }
    if (gmem<uint32_t>(self + 0x38 + 0x8) != 0) {
        t43 = gmem<uint32_t>(self + 0x38 + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t43, ecx_unk);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x38 + 0x58) + 0x8);
        invoke(_ct);
    }
    _d = field<uint32_t>(self, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(self, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) != 0) goto L_007B5D69;
    r46 = sub_007B5EC0(_n % _d);
    if ((uint8_t)r46 != 0) goto L_007B5D69;
    if (field<uint32_t>(self, 0xb8) != 0) {
        sub_005E5CB0();
        field<uint32_t>(self, 0xb8) = 0;
    }
    return 0;
    L_007B5CEC:;
    L_007B5D24:;
    L_007B5D69:;
}
// 0x007B5EC0 - helper_clVersionUpdateAnimation_007B5EC0
// @lift 007B5EC0
// @this ecx
// @branches 7
// @indirect 0
uint32_t helper_clVersionUpdateAnimation_007B5EC0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t _ct;
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t r11;
    uint32_t r12;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    _d = field<uint32_t>(in_eax, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(in_eax, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) == 0) goto L_007B5F39;
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x90), 0x20);
    r10 = invoke(_ct, 0x91E68CE0);
    if ((uint8_t)r10 == 2) goto L_007B5F0B;
    if ((uint8_t)eax_unk == 4) goto L_007B5F0B;
    L_007B5F06:;
    return eax_unk & 0xFFFFFF00 | 1;
    L_007B5F0B:;
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x90), 0x20);
    r11 = invoke(_ct, 0x5ABA5F45);
    if ((uint8_t)r11 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007B5F06;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x90), 0x20);
    r12 = invoke(_ct, 0xDC2E2DEB);
    if ((uint8_t)r12 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007B5F06;
    }
    return eax_unk & 0xFFFFFF00;
    L_007B5F39:;
}
// 0x007B5FC0 - clVersionUpdateAnimation__helper_007B5FC0
// @lift 007B5FC0
// @this ecx
// @branches 8
// @indirect 0
// @calls 00402DE0, 00884F90, 004B8C30
uint32_t sub_007B5FC0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t23;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_esi;
    _d = field<uint32_t>(in_edi, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(in_edi, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) == 0) goto L_007B6086;
    _d = field<uint32_t>(in_edi, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(in_edi, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) != 0) goto L_007B6086;
    gmem<uint8_t>(in_edi + 0x38 + 0x75) = 1;
    if (field<uint32_t>(in_edi, 0x40) == 0) goto L_007B6039;
    if (gmem<uint8_t>(in_edi + 0x38 + 0x74) == 0) {
        sub_00402DE0(_n % _d, in_edi + 0x38);
    }
    if (gmem<uint32_t>(in_edi + 0x38 + 0x8) != 0) {
        t23 = gmem<uint32_t>(in_edi + 0x38 + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t23, ecx_unk);
        _ct = gmem<uint32_t>(gmem<uint32_t>(in_edi + 0x38 + 0x58) + 0x8);
        invoke(_ct);
    }
    sub_004B8C30();
    if (field<uint8_t>(in_edi, 0xac) == 0) goto L_007B6086;
    if (field<uint8_t>(field<uint32_t>(in_edi, 0xb0), 0x40) == 0) goto L_007B6086;
    if (field<uint8_t>(field<uint32_t>(in_edi, 0xb4), 0x38) != 0) {
        _d = field<uint32_t>(in_edi, 0xf8);
        gmem<uint32_t>(field<uint32_t>(in_edi, 0xf4) + _n / _d * 4) |= 1 << (uint8_t)(_n % _d);
    }
    return 0;
    L_007B6039:;
    L_007B6086:;
}
// 0x007B6090 - clVersionUpdateAnimation__helper_007B6090
// @lift 007B6090
// @branches 12
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t sub_007B6090(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t t53;
    uint32_t t54;
    uint32_t r55;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r57;
    uint32_t r59;
    uint32_t edi_unk = guest_undefined();
    uint32_t r61;
    uint32_t r63;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_edi;
    (void)a2;
    _d = field<uint32_t>(in_esi, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) == 0) goto L_007B622D;
    _d = field<uint32_t>(in_esi, 0xf8);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0xf4) + _n / _d * 4) & 1 << (uint8_t)(_n % _d)) == 0) {
        v_m8 = 0;
        sub_00886270(_n % _d, field<uint32_t>(in_esi, 0x40), 0x10);
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0xb4), 0x2c), frame - 4, frame - 8);
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            t53 = field<uint32_t>(in_esi, 0xb0);
            t54 = field<uint32_t>(field<uint32_t>(in_esi, 0xb0), 0x2c);
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0x7E07F292;
            r55 = sub_00891070(t53);
            r55 = t54;
        }
        if (field<uint32_t>(in_esi, 0xd0) >= 8) {
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0x8749DFD5;
            r57 = sub_00891070();
            r57 = ebx_unk;
        }
        if (gmem<uint32_t>(in_esi + 0xBC + 0x14) >= 8) {
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0x9032CB96;
            r59 = sub_00891070();
            r59 = ebx_unk;
        }
        if (gmem<uint32_t>(in_esi + 0xBC + 0x14) < 8) goto L_007B61B3;
        L_007B61B3:;
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0xA9BFF753;
            r61 = sub_00891070();
            r61 = edi_unk;
        }
        if (field<uint32_t>(in_esi, 0xec) >= 8) {
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0xd4) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0xDEB8C7C5;
            r63 = sub_00891070();
            r63 = edi_unk;
        }
        _d = field<uint32_t>(in_esi, 0xf8);
        gmem<uint32_t>(field<uint32_t>(in_esi, 0xf4) + _n / _d * 4) |= 1 << (uint8_t)(_n % _d);
    }
    return 0;
    L_007B622D:;
}
// 0x007B6240 - clVersionUpdateAnimation__helper_007B6240
// @lift 007B6240
// @branches 2
// @indirect 0
// @calls 00830CA0, 00847890
uint32_t sub_007B6240(uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r15;
    uint32_t r13 = guest_undefined();
    uint32_t phi1;
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t t17;
    field<uint32_t>(in_edi, 0x104) = a0;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x14);
    invoke(_ct, a0, 1, a3);
    if (field<uint32_t>(in_edi, 0xb8) == 0) {
        r15 = sub_00830CA0(0x1C);
        if (r15 == 0) {
            sub_00847890(0x1E, in_edi, 0x7B5D70, 0, in_esi);
            phi1 = r13;
        } else {
            phi1 = 0;
        }
        field<uint32_t>(in_edi, 0xb8) = phi1;
    }
    _d = field<uint32_t>(in_edi, 0xf8);
    t17 = field<uint32_t>(in_edi, 0xf4) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(in_edi, 0xf4) + _n / _d * 4) |= 1 << (uint8_t)(_n % _d);
    return t17;
}
    }
}
