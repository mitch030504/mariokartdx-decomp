// ---------------------------------------------------------------------------
// clOpningTitleAnimation.cpp - reconstructed runtime sources, group "clOpningTitleAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clOpningTitleAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007ABB60 - clOpningTitleAnimation__dtor_delete_009FAC48
// @lift 007ABB60
// @this ecx
// @branches 1
// @indirect 0
// @calls 007ABB90
uint32_t clOpningTitleAnimation__dtor_delete_009FAC48(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007ABB90(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007ABB90 - clOpningTitleAnimation__vtable_init_007ABB90
// @lift 007ABB90
// @this ecx
// @branches 2
// @indirect 0
// @calls 004B86A0, 004B9DF0, 0060D900, 00402CD0
uint32_t sub_007ABB90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a11)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t18;
    uint32_t t21;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24;
    uint32_t g_exceptionList;
    uint32_t v_m8;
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
    a0 = 0x9FAC48;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x9c) != 0) {
        sub_004B86A0(field<uint32_t>(a0, 0x9c));
        t18 = field<uint32_t>(a0, 0x9c);
        --g_00EAF02C;
        free(t18);
        field<uint32_t>(a0, 0x9c) = 0;
    }
    if (field<uint32_t>(a0, 0x94) != 0) {
        sub_004B9DF0();
        t21 = field<uint32_t>(a0, 0x94);
        --g_00EAF02C;
        free(t21);
        field<uint32_t>(a0, 0x94) = 0;
    }
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 2;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r24 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r24;
}
// 0x007ABC60 - clOpningTitleAnimation__dtor_009FAC48
// @lift 007ABC60
// @this ecx
// @branches 37
// @indirect 0
// @calls 004B8C30, 007AC150, 0071D190, 0071DB00, 007A3590, 004032B0, 008864F0
uint32_t clOpningTitleAnimation__dtor_009FAC48(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t r153;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t154;
    uint32_t _ct;
    uint32_t phi1;
    uint32_t r160;
    uint32_t r161;
    uint32_t r162;
    uint32_t r163;
    uint32_t r164;
    uint32_t r165;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t _jt;
    uint32_t phi4;
    uint32_t esi_unk = guest_undefined();
    uint32_t t178;
    uint32_t r193;
    uint32_t r194;
    uint32_t r195;
    uint32_t r196;
    uint32_t r198;
    uint32_t v_m5;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007ABC8B;
    if (field<uint8_t>(field<uint32_t>(self, 0x94), 0x38) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x9c), 0x40) != 0) goto L_007ABC9C;
    }
    return sub_004B8C30();
    L_007ABC9C:;
    if (field<uint8_t>(self, 0x91) == 0) {
        sub_007AC150(field<uint32_t>(self, 0x9c), guest_undefined(), guest_undefined(), guest_undefined());
    }
    if ((uint8_t)(ecx_unk & 0xFFFFFF00 | g_00EAD0D0 & 0xFF) == 1) {
        sub_0071D190(ecx_unk & 0xFFFFFF00 | g_00EAD0D0 & 0xFF);
        r153 = sub_0071DB00();
        if (r153 == 0) goto L_007ABCDF;
        if (g_00EC3750 == 0) goto L_007ABCDF;
        if (field<uint32_t>(g_00EC3750, 0x8) != 0) {
            if ((uint8_t)ebx_unk != 0) goto L_007ABD27;
        }
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe14) == 0) goto L_007ABD3B;
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) != 0) goto L_007ABD3B;
        t154 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 0;
        _ct = field<uint32_t>(field<uint32_t>(t154, 0xdf8), 0x14);
        invoke(_ct, g_00A9C6C8, 1);
        field<uint8_t>(t154, 0xe20) = 1;
        goto L_007ABD3B;
        L_007ABD27:;
        sub_007A3590(g_00EAEE6C);
        L_007ABD3B:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xC8219163, 1);
    }
    if (field<uint32_t>(self, 0x8c) == 0) {
        if ((uint8_t)ecx_unk != 1) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x3E495219, 1);
            phi1 = 0x8B370566;
        } else {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x3E495219, 0);
            phi1 = 0x9770111F;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        r160 = invoke(_ct, phi1, 1);
        ++field<uint32_t>(self, 0x8c);
        return r160;
    }
    if (field<uint32_t>(self, 0x8c) == 1) {
        if ((uint8_t)ecx_unk != 1) goto L_007AC12E;
        r161 = sub_004032B0(self + 12, 0xBBCEB8D1);
        if ((uint8_t)r161 != 0) goto L_007ABDEC;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r162 = invoke(_ct, 0xBBCEB8D1);
        if (r162 == 2) {
            g_00EB9249 = 1;
            goto L_007ABDF9;
        }
        if (g_00EB9249 != 1) goto L_007AC12E;
        L_007ABDF9:;
        v_m5 = 0;
        r163 = sub_004032B0(self + 12, 0xBBCEB8D1);
        if ((uint8_t)r163 != 0) goto L_007ABE3E;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r164 = invoke(_ct, 0xBBCEB8D1);
        if (r164 != 0) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
            r165 = invoke(_ct, 0xBBCEB8D1);
            if (r165 != 2) goto L_007ABE3E;
        }
        goto L_007ABE41;
        L_007ABE3E:;
        L_007ABE41:;
        if (g_00EB9248 != 1) goto L_007ABF7A;
        if ((uint8_t)eax_unk == 1) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xDD5E6A8, g_00EB9240 - 1);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x1B7052E9, g_00EB9240 - 1);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xEA595167, 0);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x735000DD, 1);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x457304B, 2);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x9A33A5E8, 3);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x5D563C3B, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xC45F6D81, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xB3585D17, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x2D3CC8B4, 6);
            field<uint32_t>(ebp_unk, 0xfffffff8) = 0xEB9230;
            do {
                if (gmem<uint32_t>(eax_unk) <= 3) {
                    _jt = gmem<uint32_t>(eax_unk * 4 + 0x7AC138);
                    if (_jt != 0x7ABF3E) {
                        if (_jt == 0x7ABF45) goto L_007ABF45;
                        if (_jt == 0x7ABF4C) goto L_007ABF4C;
                        if (_jt == 0x7ABF53) goto L_007ABF53;
    return invoke(_jt);
                    }
                    phi4 = 0x5D563C3B;
                    goto L_007ABF58;
                    L_007ABF45:;
                    phi4 = 0xC45F6D81;
                    goto L_007ABF58;
                    L_007ABF4C:;
                    phi4 = 0xB3585D17;
                    goto L_007ABF58;
                    L_007ABF53:;
                    phi4 = 0x2D3CC8B4;
                    L_007ABF58:;
                    sub_008864F0(phi4, esi_unk);
                }
                t178 = field<uint32_t>(ebp_unk, 0xfffffff8) + 4;
                field<uint32_t>(ebp_unk, 0xfffffff8) += 4;
            } while ((int32_t)t178 < 0xEB9240);
            goto L_007AC08C;
        }
        if ((uint8_t)eax_unk != 0) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xDD5E6A8, 3);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x1B7052E9, 3);
            sub_008864F0(0x5D563C3B, 0xEB9160);
            sub_008864F0(0xC45F6D81, 0xEB9194);
            sub_008864F0(0xB3585D17, 0xEB91C8);
            sub_008864F0(0x2D3CC8B4, 0xEB91FC);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x5D563C3B, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xC45F6D81, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xB3585D17, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x2D3CC8B4, 6);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xEA595167, 4);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x735000DD, 4);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x457304B, 4);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x9A33A5E8, 4);
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r193 = invoke(_ct, 0xBBCEB8D1);
        if (r193 == 0) goto L_007AC0CD;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r194 = invoke(_ct, 0xBBCEB8D1);
        if (r194 != 2) {
            r195 = sub_004032B0(self + 12, 0xBBCEB8D1);
            if ((uint8_t)r195 != 0) goto L_007AC0F2;
            goto L_007AC0E1;
        }
        r196 = sub_004032B0(self + 12, 0xBBCEB8D1);
        if ((uint8_t)r196 != 0) goto L_007AC0F2;
        L_007AC0E1:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xBBCEB8D1);
        L_007AC0F2:;
        g_00EB9249 = 0;
    return 0;
    }
    if (field<uint32_t>(self, 0x8c) != 2) goto L_007AC12E;
    if ((uint8_t)ecx_unk == 1) goto L_007AC117;
    L_007AC117:;
    r198 = sub_004032B0(self + 12, eax_unk);
    if ((uint8_t)r198 == 0) {
        ++field<uint32_t>(self, 0x8c);
        field<uint8_t>(self, 0x90) = 1;
    }
    return 0;
    L_007ABC8B:;
    L_007ABCDF:;
    L_007ABDEC:;
    L_007ABF7A:;
    L_007AC08C:;
    L_007AC0CD:;
    L_007AC12E:;
}
// 0x007AC150 - clOpningTitleAnimation__helper_007AC150
// @lift 007AC150
// @this ecx
// @branches 2
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t sub_007AC150(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t22;
    uint32_t t23;
    uint32_t r24;
    uint32_t v_mC;
    (void)self;
    (void)in_edi;
    (void)a2;
    sub_00886270(field<uint32_t>(in_esi, 0x14), 0x15);
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x2c), frame - 4, in_esi + 0x98);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t22 = field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4);
        t23 = field<uint32_t>(field<uint32_t>(in_esi, 0x9c), 0x2c);
        v_mC = 0xE6D061D;
        r24 = sub_00891070(t22);
        r24 = t23;
    }
    field<uint8_t>(in_esi, 0x91) = 1;
    return 0;
}
// 0x008864F0 - helper_clOpningTitleAnimation_008864F0
// @lift 008864F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00891070
uint32_t helper_clOpningTitleAnimation_008864F0(uint32_t in_eax, uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t r6;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    if (field<uint32_t>(in_eax, 0xd4) != 0) {
        v_m8 = a0;
        r6 = sub_00891070(a0);
        r6 = a1;
    }
    return 0;
}
    }
}
