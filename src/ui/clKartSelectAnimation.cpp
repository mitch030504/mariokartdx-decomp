// ---------------------------------------------------------------------------
// clKartSelectAnimation.cpp - reconstructed runtime sources, group "clKartSelectAnimation" (22 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clKartSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00779D70 - clKartSelectAnimation__vector_reserve_00779D70
// @lift 00779D70
// @this ecx
// @branches 18
// @indirect 0
// @calls 008B2BC6, 007A27E0
uint32_t clKartSelectAnimation__vector_reserve_00779D70(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t t50;
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t53;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t54;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t56;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t59;
    uint32_t t58;
    uint32_t t65;
    uint32_t t64;
    uint32_t v_m8;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_edi;
    (void)a4;
    t50 = field<uint32_t>(in_esi, 0x4);
    v_m8 = gmem<uint32_t>(in_eax + self * 4 + 0x9C);
    if ((int32_t)(t50 - gmem<uint32_t>(in_esi)) >> 3 != 0) {
        do {
            if (gmem<uint32_t>(edi_unk) == gmem<uint32_t>(in_eax + self * 4 + 0x9C)) goto L_00779DEC;
        } while (ecx_unk + 1 < (int32_t)(field<uint32_t>(in_esi, 0x4) - gmem<uint32_t>(in_esi)) >> 3);
    }
    t53 = gmem<uint32_t>(in_eax + self * 4 + 0x9C);
    t54 = field<uint32_t>(in_esi, 0x4);
    v_m8 = a0;
    v_mC = t53;
    if (frame - 8 >= t54) goto L_00779E5D;
    if (edx_unk > frame - 8) goto L_00779E5D;
    if (edi_unk != field<uint32_t>(in_esi, 0x8)) goto L_00779E3A;
    if (eax_unk <= 0x1FFFFFFE) goto L_00779E0D;
    sub_008B2BC6(field<uint32_t>(in_esi, 0x8), 0x99C72C);
    L_00779DEC:;
    if ((int32_t)gmem<uint32_t>(edx_unk + ecx_unk * 8 + 0x4) > (int32_t)field<uint32_t>(ebp_unk, 0x8)) {
        t56 = field<uint32_t>(ebp_unk, 0x8);
        gmem<uint32_t>(edx_unk + ecx_unk * 8 + 0x4) = field<uint32_t>(ebp_unk, 0x8);
        return t56 & 0xFFFFFF00 | 1;
    }
    return field<uint32_t>(ebp_unk, 0x8) & 0xFFFFFF00;
    L_00779E0D:;
    if (eax_unk + 1 > (int32_t)(field<uint32_t>(in_esi, 0x8) - edx_unk) >> 3) {
        if (0x1FFFFFFF - (ecx_unk >> 1) < ecx_unk) {
        }
        if (ecx_unk >= eax_unk) goto L_00779E32;
        L_00779E32:;
        sub_007A27E0(in_esi, ecx_unk);
    }
    if (field<uint32_t>(in_esi, 0x4) == 0) goto L_00779EB1;
    t58 = field<uint32_t>(in_esi, 0x4);
    t59 = gmem<uint32_t>(in_esi);
    field<uint32_t>(in_esi, 0x4) = gmem<uint32_t>(gmem<uint32_t>(in_esi) + ebx_unk * 8);
    field<uint32_t>(t58, 0x4) = gmem<uint32_t>(t59 + ebx_unk * 8 + 0x4);
    field<uint32_t>(in_esi, 0x4) += 8;
    return t58 & 0xFFFFFF00 | 1;
    L_00779E5D:;
    if (edi_unk != field<uint32_t>(in_esi, 0x8)) goto L_00779EA2;
    if (eax_unk > 0x1FFFFFFE) {
        sub_008B2BC6(field<uint32_t>(in_esi, 0x8), 0x99C72C);
    }
    if (eax_unk + 1 > (int32_t)(ecx_unk - edx_unk) >> 3) {
        if (0x1FFFFFFF - ((int32_t)(ecx_unk - edx_unk) >> 3 >> 1) < (int32_t)(ecx_unk - edx_unk) >> 3) {
        }
        if (ecx_unk >= eax_unk + 1) goto L_00779E9A;
        L_00779E9A:;
        sub_007A27E0(in_esi, ecx_unk);
    }
    if (field<uint32_t>(in_esi, 0x4) != 0) {
        t64 = field<uint32_t>(in_esi, 0x4);
        t65 = field<uint32_t>(ebp_unk, 0xfffffffc);
        field<uint32_t>(in_esi, 0x4) = ebx_unk;
        field<uint32_t>(t64, 0x4) = t65;
    }
    field<uint32_t>(in_esi, 0x4) += 8;
    return eax_unk & 0xFFFFFF00 | 1;
    L_00779E3A:;
    L_00779EA2:;
    L_00779EB1:;
}
// 0x007A1050 - clKartSelectAnimation__dtor_delete_009FA784
// @lift 007A1050
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A1080
uint32_t clKartSelectAnimation__dtor_delete_009FA784(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007A1080(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007A1080 - clKartSelectAnimation__vtable_init_007A1080
// @lift 007A1080
// @this ecx
// @branches 0
// @indirect 0
// @calls 007A1490, 007A1620, 0042FAB0, 00606C50, 0060D900, 00402CD0
uint32_t sub_007A1080(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t12;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a1;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0x9FA784;
    v_m8 = 2;
    sub_007A1490(g_00A57ABC ^ frame, in_edi, in_esi, g_exceptionList, 0x916C02, 0xFFFFFFFF, a2);
    sub_007A1620();
    sub_0042FAB0();
    t12 = field<uint32_t>(a0, 0x1c8);
    --g_00EAF02C;
    free(t12);
    v_m8 = 0;
    sub_00606C50(a0 + 0x1C0);
    a0 = 0x9DAB14;
    v_m8 = 3;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r16 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007A1130 - clKartSelectAnimation__vslot5_009FA784
// @lift 007A1130
// @this ecx
// @branches 13
// @indirect 0
// @calls 007A2E00
uint32_t clKartSelectAnimation__vslot5_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t v_m8_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t136;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t144;
    uint32_t t143;
    uint32_t t145;
    uint32_t t146;
    uint32_t t147;
    uint32_t t148;
    uint32_t t149;
    uint32_t r150;
    uint32_t t153;
    uint32_t t151;
    uint32_t t154;
    uint32_t t155;
    uint32_t t156;
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m10 = self;
    v_m8 = self + 0x10C;
    v_mC = 0x1E;
    do {
        if (gmem<uint32_t>(v_m8_unk) != 0xFFFFFFFF) {
            field<uint8_t>(eax_unk, 0xffffffe2) = 0;
        } else {
            field<uint8_t>(eax_unk, 0xffffffe2) = (uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(edi_unk + g_00EAEE5C * 1 + 0x670) & 0xFF);
        }
        eax_unk = (uint8_t)gmem<uint8_t>(edi_unk + g_00EAEE5C * 1 + 0x671);
        eax_unk = gmem<uint8_t>(eax_unk) | (uint8_t)gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6AD);
        t136 = (g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6AF) & 0xFF) & 0xFFFFFF00 | ((uint8_t)(g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6AF) & 0xFF) | gmem<uint8_t>(eax_unk)) & 0xFF;
        eax_unk = (uint8_t)((g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6AF) & 0xFF) & 0xFFFFFF00 | ((uint8_t)(g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6AF) & 0xFF) | gmem<uint8_t>(eax_unk)) & 0xFF);
        eax_unk = (uint8_t)(gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6B1) & 0xFFFFFF00 | ((uint8_t)gmem<uint8_t>(esi_unk + g_00EAEE5C * 1 + 0x6B1) | (uint8_t)t136) & 0xFF);
        if (field<uint8_t>(eax_unk, 0xffffffe2) != 0) {
            ++field<uint32_t>(self, 0x94);
        }
        v_m8 = v_m8_unk + 4;
        v_mC = v_mC_unk - 1;
    } while (v_mC_unk != 1);
    field<uint32_t>(self, 0x8c) = 0;
    if (field<uint8_t>(g_00EAEE6C, 0x60) == 0) goto L_007A120B;
    L_007A11F6:;
    if (gmem<uint32_t>(ecx_unk) != g_00EB8F9C) {
        if ((int32_t)(eax_unk + 1) < 0x1E) goto L_007A11F6;
        goto L_007A120B;
    }
    field<uint32_t>(self, 0x8c) = eax_unk;
    L_007A120B:;
    field<uint32_t>(self, 0x4) = _fp0;
    field<uint32_t>(self, 0x90) = 0;
    field<uint16_t>(self, 0x180) = 0;
    field<uint8_t>(self, 0x8) = 1;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x4C5CE1DE, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x97B822AC, 13);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x2A724E62, 14);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x776B57C5, 1);
    v_m8 = self + 0x98;
    do {
        if (field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0x74) == 0xFFFFFFFF) goto L_007A131D;
        if (ebx_unk != 0) {
            sub_007A2E00(g_00EB8FE0, g_00EB8F98);
        }
        t143 = gmem<uint32_t>(edi_unk * 4 + 0xA78768);
        t144 = gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8;
        field<uint32_t>(ebp_unk, 0xffffffe0) = _fp0;
        field<uint32_t>(ebp_unk, 0xffffffe4) = _fp0;
        t145 = field<uint32_t>(ebp_unk, 0xfffffff4);
        t146 = gmem<uint32_t>((t144 - t143) * 8 + 0xA9D3F4);
        field<uint32_t>(ebp_unk, 0xffffffe8) = _fp1;
        t147 = field<uint32_t>(t145, 0x14);
        field<uint32_t>(ebp_unk, 0xffffffec) = _fp1;
        t148 = field<uint32_t>(field<uint32_t>(t145, 0x1c0), 0x40);
        field<uint32_t>(ebp_unk, 0xfffffff8) = t146;
        t149 = field<uint32_t>(t147, 0x70);
        field<uint32_t>(ebp_unk, 0xffffffdc) = t148 + (ebx_unk + ebx_unk * 4) * 4;
        field<uint32_t>(ebp_unk, 0xfffffff0) = t149;
        if (t149 != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
            r150 = invoke(_ct, field<uint32_t>(ebp_unk, 0xfffffff8));
            t151 = field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff0), 0x1c) + (r150 + r150 * 4) * 4;
            t153 = field<uint32_t>(ebp_unk, 0xffffffe0);
            gmem<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff0), 0x1c) + (r150 + r150 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffdc);
            t154 = field<uint32_t>(ebp_unk, 0xffffffe4);
            field<uint32_t>(t151, 0x4) = t153;
            t155 = field<uint32_t>(ebp_unk, 0xffffffe8);
            field<uint32_t>(t151, 0x8) = t154;
            t156 = field<uint32_t>(ebp_unk, 0xffffffec);
            field<uint32_t>(t151, 0xc) = t155;
            field<uint32_t>(t151, 0x10) = t156;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x14), ((int32_t)edi_unk >= 14 & 0xFF) + 7);
        if (ebx_unk != 0xFFFFFFFF) {
            if (gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffff4) * 1 + 0x182) != 0) {
                goto L_007A138E;
            }
            goto L_007A138E;
        }
        L_007A138E:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((ecx_unk - eax_unk) * 8 + 0xA9D3C0 + 0x28));
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0xC), 0);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 0);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x8), 0);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x10), gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc) * 4 + 0x98F0D8));
        field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
    } while (edi_unk + 1 < 0x1D);
    if (field<uint8_t>(g_00EAEE6C, 0x7c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0x2BFCBA59, 0);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0x2BFCBA59, 1);
    L_007A131D:;
}
// 0x007A1490 - helper_clKartSelectAnimation_007A1490
// @lift 007A1490
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_clKartSelectAnimation_007A1490(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t _ct;
    (void)self;
    (void)in_edi;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    if (in_eax == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 1);
    }
    if (in_eax == 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 2);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0xC), 1);
    }
    if (in_eax == 2) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 2);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x8), 1);
    }
    return 0;
}
// 0x007A1620 - helper_clKartSelectAnimation_007A1620
// @lift 007A1620
// @branches 14
// @indirect 0
uint32_t helper_clKartSelectAnimation_007A1620(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t r33;
    uint32_t r35;
    (void)in_esi;
    if (in_eax == 1) {
        if (field<uint32_t>(in_edi, 0x8c) == 0) goto L_007A167E;
        if (field<uint32_t>(in_edi, 0x8c) - 1 < 0) goto L_007A167E;
        L_007A1642:;
        if (gmem<uint8_t>(gmem<uint32_t>(ecx_unk) + in_edi * 1 + 0x182) == 0) {
            if (!__sf__) goto L_007A1642;
            goto L_007A167E;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x24), 1);
        L_007A167E:;
        if (field<uint32_t>(in_edi, 0x8c) == 0x1C) goto L_007A16DF;
        if ((int32_t)(field<uint32_t>(in_edi, 0x8c) + 1) >= 0x1D) goto L_007A16DF;
        goto L_007A16A0;
        L_007A16A0:;
        if (gmem<uint8_t>(gmem<uint32_t>(ecx_unk) + in_edi * 1 + 0x182) == 0) {
            if ((int32_t)(eax_unk + 1) < 0x1D) goto L_007A16A0;
            goto L_007A16DF;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x20), 1);
        L_007A16DF:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(in_edi) + 0x2C);
        r33 = invoke(_ct, 0);
        if ((uint8_t)r33 == 0) goto L_007A1721;
        if ((int32_t)field<uint32_t>(in_edi, 0x8c) < 14) {
            _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x1C), 1);
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(in_edi) + 0x2C);
        r35 = invoke(_ct, 0);
        if ((uint8_t)r35 == 0) goto L_007A182D;
        if ((int32_t)field<uint32_t>(in_edi, 0x8c) < 14) goto L_007A182D;
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x18), 1);
    }
    if (in_eax == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x20), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x24), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x1C), 0);
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(in_edi, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x18), 0);
    }
    return 0;
    L_007A1721:;
    L_007A182D:;
}
// 0x007A1830 - clKartSelectAnimation__helper_007A1830
// @lift 007A1830
// @branches 7
// @indirect 0
uint32_t sub_007A1830(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t __pf__ = guest_undefined();
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t r19;
    uint32_t eax_unk = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_eax;
    (void)in_edi;
    if (__pf__) goto L_007A1913;
    if ((int32_t)field<uint32_t>(in_esi, 0x90) < 15) {
        if (field<uint32_t>(in_esi, 0x90) < 14) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(0xA7879C - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90)))) * 8 - gmem<uint32_t>(0xA7879C - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90))))) * 8 + 0xA9D3C0), 1);
        }
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0xA787A0) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0xA787A0)) * 8 + 0xA9D3C0), 1, edi_unk);
        ++field<uint32_t>(in_esi, 0x90);
        if (field<uint32_t>(in_esi, 0x90) == 15) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
            invoke(_ct, 0x3A23B27C, 1);
            _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x1C);
            r19 = invoke(_ct);
            if (r19 == 0x1A) goto L_007A1900;
            if (eax_unk == 0x18) goto L_007A1900;
            if (eax_unk != 0x1C) {
                _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
                invoke(_ct, 0xD7B62B27, 1);
            }
            field<uint16_t>(in_esi, 0x180) = 1;
        }
        field<uint8_t>(in_esi, 0x8) = 1;
        field<uint32_t>(in_esi, 0x4) = _fp0;
    }
    return 0;
    L_007A1900:;
    L_007A1913:;
}
// 0x007A1920 - clKartSelectAnimation__vslot6_009FA784
// @lift 007A1920
// @this ecx
// @branches 8
// @indirect 0
uint32_t clKartSelectAnimation__vslot6_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t r13;
    uint32_t eax_unk = guest_undefined();
    uint32_t r14;
    uint32_t r15;
    uint32_t r16;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    do {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r13 = invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9D3C0));
        if ((uint8_t)r13 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007A19E0;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r14 = invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9D3C0 + 0xC));
        if ((uint8_t)r14 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007A19E0;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r15 = invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9D3C0 + 0x4));
        if (r15 == 1) goto L_007A19CC;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r16 = invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9D3C0 + 0x4));
        if ((uint8_t)r16 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007A19E0;
        }
    } while ((int32_t)(edi_unk + 4) < 0xA787DC);
    return eax_unk & 0xFFFFFF00 | 1;
    L_007A19E0:;
    return eax_unk & 0xFFFFFF00;
    L_007A19CC:;
}
// 0x007A19F0 - clKartSelectAnimation__vslot7_009FA784
// @lift 007A19F0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clKartSelectAnimation__vslot7_009FA784(uint32_t self)
{
    return gmem<uint32_t>(self + field<uint32_t>(self, 0x8c) * 4 + 0x98);
}
// 0x007A1A00 - clKartSelectAnimation__vslot8_009FA784
// @lift 007A1A00
// @this ecx
// @branches 0
// @indirect 0
uint32_t clKartSelectAnimation__vslot8_009FA784(uint32_t self)
{
    return gmem<uint32_t>(self + field<uint32_t>(self, 0x8c) * 4 + 0x10C);
}
// 0x007A1A10 - clKartSelectAnimation__vslot9_009FA784
// @lift 007A1A10
// @this ecx
// @branches 0
// @indirect 0
// @calls 007FB330
uint32_t clKartSelectAnimation__vslot9_009FA784(uint32_t self, uint32_t in_esi)
{
    field<uint8_t>(self, 0x181) = 1;
    return sub_007FB330(g_00EAEE6C, 1, in_esi);
}
// 0x007A1A30 - clKartSelectAnimation__vslot10_009FA784
// @lift 007A1A30
// @this ecx
// @branches 3
// @indirect 0
uint32_t clKartSelectAnimation__vslot10_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t r23;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    goto L_007A1A40;
    L_007A1A40:;
    if (edi_unk == field<uint32_t>(self, 0x8c)) {
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, eax_unk);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(edi_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x2C), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(edi_unk * 4 + 0xA78768) * 4 + 0xA9DD98), 0);
    if ((int32_t)(edi_unk + 1) < 0x1D) goto L_007A1A40;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x3A23B27C, 2);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
    r23 = invoke(_ct, 0xD7B62B27);
    if (r23 == 1) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xD7B62B27, 2);
    }
    return 0;
}
// 0x007A1B00 - clKartSelectAnimation__helper_007A1B00
// @lift 007A1B00
// @this ecx
// @branches 5
// @indirect 0
uint32_t sub_007A1B00(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (field<uint32_t>(d0, 0x8c) == 0) {
        return field<uint32_t>(d0, 0x8c) & 0xFFFFFF00;
    }
    if ((int32_t)field<uint32_t>(d0, 0x8c) >= 0) {
        goto L_007A1B20;
        L_007A1B20:;
        if (gmem<uint8_t>(gmem<uint32_t>(ecx_unk) + d0 * 1 + 0x182) != 0) goto L_007A1B36;
        if (!__sf__) goto L_007A1B20;
    }
    return eax_unk & 0xFFFFFF00;
    L_007A1B36:;
    if (in_esi != 0) {
        in_esi = eax_unk;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007A1B40 - clKartSelectAnimation__helper_007A1B40
// @lift 007A1B40
// @this ecx
// @branches 5
// @indirect 0
uint32_t sub_007A1B40(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (field<uint32_t>(d0, 0x8c) == 0x1C) {
        return field<uint32_t>(d0, 0x8c) & 0xFFFFFF00;
    }
    if ((int32_t)(field<uint32_t>(d0, 0x8c) + 1) < 0x1D) {
        do {
            if (gmem<uint8_t>(gmem<uint32_t>(ecx_unk) + d0 * 1 + 0x182) != 0) goto L_007A1B79;
        } while ((int32_t)(eax_unk + 1) < 0x1D);
    }
    return eax_unk & 0xFFFFFF00;
    L_007A1B79:;
    if (in_esi != 0) {
        in_esi = eax_unk;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007A1B90 - clKartSelectAnimation__vslot11_009FA784
// @lift 007A1B90
// @this ecx
// @branches 9
// @indirect 0
uint32_t clKartSelectAnimation__vslot11_009FA784(uint32_t in_eax, uint32_t self, uint32_t a0)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    L_007A1BA0:;
    if (edx_unk != 0x1C) goto L_007A1BFC;
    if (gmem<uint8_t>(field<uint32_t>(self, 0xcc) + self * 1 + 0x182) != 0) goto L_007A1C06;
    L_007A1BC5:;
    if ((int32_t)field<uint32_t>(self, 0x8c) >= 14) goto L_007A1C1D;
    goto L_007A1BE0;
    L_007A1BE0:;
    if (gmem<uint8_t>(gmem<uint32_t>(esi_unk) + self * 1 + 0x182) != 0) goto L_007A1C1F;
    if ((int32_t)(edx_unk + 1) < 0x1D) goto L_007A1BE0;
    return in_eax & 0xFFFFFF00;
    L_007A1BFC:;
    if (edx_unk + esi_unk < 0x1D) goto L_007A1C06;
    L_007A1C06:;
    if (edx_unk == field<uint32_t>(self, 0x8c)) goto L_007A1BC5;
    if (gmem<uint8_t>(gmem<uint32_t>(self + edx_unk * 4 + 0x98) + self * 1 + 0x182) == 0) goto L_007A1BA0;
    goto L_007A1C1F;
    L_007A1C1D:;
    L_007A1C1F:;
    if (a0 != 0) {
        a0 = edx_unk;
    }
    return in_eax & 0xFFFFFF00 & 0xFFFFFF00 | 1;
}
// 0x007A1C40 - clKartSelectAnimation__vslot12_009FA784
// @lift 007A1C40
// @this ecx
// @branches 6
// @indirect 0
// @calls 007A1B00, 007A1620, 004B75D0
uint32_t clKartSelectAnimation__vslot12_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t r37;
    uint32_t _ct;
    uint32_t r46;
    uint32_t eax_unk = guest_undefined();
    uint32_t r47;
    uint32_t v_m8;
    v_m8 = 0;
    r37 = sub_007A1B00(self, guest_undefined(), guest_undefined(), in_edi, in_esi, self, a1);
    if ((uint8_t)r37 == 0) goto L_007A1DBA;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 2);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x8), 1);
    sub_007A1620();
    field<uint32_t>(self, 0x8c) = 0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((g_00A78768 * 8 - g_00A78768) * 8 + 0xA9D3C0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 1);
    sub_007A1620();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
    r46 = invoke(_ct);
    if (r46 == 0x1A) goto L_007A1D91;
    if (eax_unk != 0x18) {
        if (eax_unk != 0x1C) goto L_007A1DBA;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
    r47 = invoke(_ct, 0xD7B62B27);
    if (r47 == 1) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xD7B62B27, 2);
    }
    return 0;
    L_007A1D91:;
    L_007A1DBA:;
}
// 0x007A1DC0 - clKartSelectAnimation__vslot13_009FA784
// @lift 007A1DC0
// @this ecx
// @branches 6
// @indirect 0
// @calls 007A1B40, 007A1620, 004B75D0
uint32_t clKartSelectAnimation__vslot13_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t r37;
    uint32_t _ct;
    uint32_t r46;
    uint32_t eax_unk = guest_undefined();
    uint32_t r47;
    uint32_t v_m8;
    v_m8 = 0;
    r37 = sub_007A1B40(self, guest_undefined(), guest_undefined(), in_edi, in_esi, self, a1);
    if ((uint8_t)r37 == 0) goto L_007A1F3A;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 2);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x8), 1);
    sub_007A1620();
    field<uint32_t>(self, 0x8c) = 0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((g_00A78768 * 8 - g_00A78768) * 8 + 0xA9D3C0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 1);
    sub_007A1620();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
    r46 = invoke(_ct);
    if (r46 == 0x1A) goto L_007A1F11;
    if (eax_unk != 0x18) {
        if (eax_unk != 0x1C) goto L_007A1F3A;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
    r47 = invoke(_ct, 0xD7B62B27);
    if (r47 == 1) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xD7B62B27, 2);
    }
    return 0;
    L_007A1F11:;
    L_007A1F3A:;
}
// 0x007A1F40 - clKartSelectAnimation__vslot14_009FA784
// @lift 007A1F40
// @this ecx
// @branches 6
// @indirect 0
// @calls 007A1620, 004B75D0
uint32_t clKartSelectAnimation__vslot14_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t _ct;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r45;
    uint32_t r54;
    uint32_t eax_unk = guest_undefined();
    uint32_t r55;
    uint32_t v_m8;
    v_m8 = 0;
    r45 = invoke(_ct, frame - 4, in_edi, self, a2);
    if ((uint8_t)r45 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 0, in_esi);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0), 2);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x8), 1);
        sub_007A1620();
        field<uint32_t>(self, 0x8c) = 0;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((g_00A78768 * 8 - g_00A78768) * 8 + 0xA9D3C0), 0);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768) * 8 - gmem<uint32_t>(field<uint32_t>(self, 0x8c) * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x4), 1);
        sub_007A1620();
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
        r54 = invoke(_ct);
        if (r54 == 0x1A) goto L_007A2094;
        if (eax_unk != 0x18) {
            if (eax_unk != 0x1C) goto L_007A20BD;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r55 = invoke(_ct, 0xD7B62B27);
        if (r55 == 1) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0xD7B62B27, 2);
        }
    }
    return 0;
    L_007A2094:;
    L_007A20BD:;
}
// 0x007A20D0 - clKartSelectAnimation__vslot15_009FA784
// @lift 007A20D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A1490, 007A1620, 004B75D0
uint32_t clKartSelectAnimation__vslot15_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    sub_007A1490(self, in_edi, in_esi);
    sub_007A1620();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
}
// 0x007A2110 - clKartSelectAnimation__dtor_009FA784
// @lift 007A2110
// @this ecx
// @branches 14
// @indirect 0
// @calls 007A1490, 007A1620, 007A1830
uint32_t clKartSelectAnimation__dtor_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t t87;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t96;
    uint32_t t98;
    uint32_t t97;
    uint32_t t100;
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r101;
    uint32_t t103;
    uint32_t t102;
    uint32_t t105;
    uint32_t t106;
    uint32_t t107;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint8_t>(self, 0x80) != 0) {
        if (field<uint8_t>(self, 0x180) != 0) {
            sub_007A1490(self);
            sub_007A1620();
            t87 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t87, 0xebd) = 1;
            if (field<uint8_t>(t87, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                field<uint8_t>(eax_unk, 0x480) = 1;
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
            }
            field<uint8_t>(self, 0x180) = 0;
            v_m8 = self + 0x98;
            goto L_007A21A0;
            L_007A21A0:;
            if (gmem<uint8_t>(gmem<uint32_t>(v_m8_unk) + self * 1 + 0x1A0) == 0) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, gmem<uint32_t>((ecx_unk - eax_unk) * 8 + 0xA9D3C0 + 0x2C), 1);
            } else {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, gmem<uint32_t>((ecx_unk - eax_unk) * 8 + 0xA9D3C0 + 0x2C), 0);
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(ebx_unk) * 4 + 0xA9DD98));
            v_m8 = v_m8_unk + 4;
            if (ebx_unk + 4 < 0xA787DC) goto L_007A21A0;
        }
        if (field<uint8_t>(self, 0x181) != 0) {
            sub_007A1830(guest_undefined(), guest_undefined(), guest_undefined());
        }
        if (g_00EAF498 == 0) goto L_007A238F;
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) != 0) {
            field<uint32_t>(self, 0x94) = 0;
            do {
                gmem<uint8_t>(self + eax_unk * 1 + 0x182) = 1;
                ++field<uint32_t>(self, 0x94);
            } while (eax_unk + 1 < 0x1E);
            field<uint32_t>(ebp_unk, 0xfffffffc) = self + 0x10C;
            do {
                if (field<uint32_t>(ebp_unk, 0xfffffffc) != 0xFFFFFFFF) {
                    if (field<uint32_t>(ebp_unk, 0xfffffffc) == 0) {
                    }
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    t96 = field<uint32_t>(self, 0x1c0);
                    field<uint32_t>(ebp_unk, 0xffffffec) = _fp0;
                    t97 = field<uint32_t>(t96, 0x40);
                    field<uint32_t>(ebp_unk, 0xfffffff0) = _fp0;
                    t98 = field<uint32_t>(self, 0x14);
                    field<uint32_t>(ebp_unk, 0xfffffff4) = _fp1;
                    field<uint32_t>(ebp_unk, 0xfffffff8) = _fp1;
                    t100 = field<uint32_t>(t98, 0x70);
                    field<uint32_t>(ebp_unk, 0xffffffe8) = t97 + (eax_unk + eax_unk * 4) * 4;
                    if (t100 != 0) {
                        _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                        r101 = invoke(_ct, edx_unk);
                        t102 = field<uint32_t>(esi_unk, 0x1c) + (r101 + r101 * 4) * 4;
                        t103 = field<uint32_t>(ebp_unk, 0xffffffec);
                        gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r101 + r101 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffe8);
                        t105 = field<uint32_t>(ebp_unk, 0xfffffff0);
                        field<uint32_t>(t102, 0x4) = t103;
                        t106 = field<uint32_t>(ebp_unk, 0xfffffff4);
                        field<uint32_t>(t102, 0x8) = t105;
                        t107 = field<uint32_t>(ebp_unk, 0xfffffff8);
                        field<uint32_t>(t102, 0xc) = t106;
                        field<uint32_t>(t102, 0x10) = t107;
                    }
                    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(ebx_unk * 4 + 0xA78768) * 8 - gmem<uint32_t>(ebx_unk * 4 + 0xA78768)) * 8 + 0xA9D3C0 + 0x14), ((int32_t)ebx_unk >= 14 & 0xFF) + 7);
                    if (gmem<uint8_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0xffffff8c) + self * 1 + 0x182) != 0) {
                        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                        invoke(_ct, eax_unk, 1);
                        goto L_007A2377;
                    }
                    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                    invoke(_ct, eax_unk, 2);
                    goto L_007A2377;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                L_007A2377:;
                field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
            } while ((int32_t)(ebx_unk + 1) < 0x1D);
            sub_007A1620();
        }
    }
    return 0;
    L_007A238F:;
}
// 0x007A23A0 - clKartSelectAnimation__vslot17_009FA784
// @lift 007A23A0
// @this ecx
// @branches 17
// @indirect 0
// @calls 007A2590, 00779FC0, 007A27E0, 008B2BC6
uint32_t clKartSelectAnimation__vslot17_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t esp_after_call24 = guest_undefined();
    uint32_t t82;
    uint32_t esp_after_call25 = guest_undefined();
    uint32_t esp_after_call26 = guest_undefined();
    uint32_t t86;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t87;
    uint32_t phi1;
    uint32_t edi_unk = guest_undefined();
    uint32_t t90;
    uint32_t t91;
    uint32_t phi2;
    uint32_t t96;
    uint32_t t95;
    uint32_t t97;
    uint32_t t99;
    uint32_t t98;
    uint32_t esi_unk = guest_undefined();
    uint32_t g_exceptionList;
    g_exceptionList = esp_after_call24 + -16 + 0x38;
    gmem<uint32_t>(esp_after_call24 + -16 + 0x14) = self;
    t82 = field<uint32_t>(self, 0x8c);
    gmem<uint32_t>(esp_after_call24 + -16 + 0x18) = field<uint32_t>(self, 0x8c);
    gmem<uint32_t>(esp_after_call24 + -16 + 0x24) = 0;
    gmem<uint32_t>(esp_after_call24 + -16 + 0x28) = 0;
    gmem<uint32_t>(esp_after_call24 + -16 + 0x2C) = 0;
    gmem<uint32_t>(esp_after_call24 + -32 + 0x50) = 0;
    sub_007A2590(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), t82, a0, esp_after_call24 + -20 + 0x28, 0, g_00A57ABC ^ esp_after_call24 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F3848, 0xFFFFFFFF, a4);
    sub_00779FC0(gmem<uint32_t>(esp_after_call25 + 0x24), gmem<uint32_t>(esp_after_call25 + 0x24), gmem<uint32_t>(esp_after_call25 + 0x28), (int32_t)(gmem<uint32_t>(esp_after_call25 + 0x28) - gmem<uint32_t>(esp_after_call25 + 0x24)) >> 3, 0x779A90);
    t86 = (int32_t)(gmem<uint32_t>(esp_after_call26 + 0x38) - gmem<uint32_t>(esp_after_call26 + 0x34)) >> 3;
    gmem<uint32_t>(esp_after_call26 + 0x10 + 0x20) = 0;
    gmem<uint32_t>(esp_after_call26 + 0x10 + 0x10) = 0;
    if (t86 != 0) {
        do {
            t87 = field<uint32_t>(a1, 0x4);
            field<uint32_t>(esp_unk, 0x1c) = gmem<uint32_t>(ecx_unk + eax_unk * 8);
            if (esp_unk + 0x1C >= t87) goto L_007A24CE;
            if (gmem<uint32_t>(a1) <= ecx_unk) {
                if (eax_unk != field<uint32_t>(a1, 0x8)) goto L_007A24B7;
                if ((int32_t)(eax_unk - gmem<uint32_t>(a1)) >> 3 > 0x1FFFFFFE) goto L_007A257D;
                if (eax_unk + 1 > (int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) {
                    if (0x1FFFFFFF - ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3 >> 1) >= (int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) {
                        phi1 = 0;
                    } else {
                        phi1 = ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) + ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3 >> 1);
                    }
                    if (phi1 >= eax_unk) goto L_007A24AF;
                    L_007A24AF:;
                    sub_007A27E0(a1, ecx_unk);
                }
                if (field<uint32_t>(a1, 0x4) == 0) goto L_007A2524;
                t90 = gmem<uint32_t>(a1);
                t91 = field<uint32_t>(a1, 0x4);
                field<uint32_t>(a1, 0x4) = gmem<uint32_t>(gmem<uint32_t>(a1) + edi_unk * 8);
                field<uint32_t>(t91, 0x4) = gmem<uint32_t>(t90 + edi_unk * 8 + 0x4);
                goto L_007A2524;
            }
            if (eax_unk != field<uint32_t>(a1, 0x8)) goto L_007A2514;
            if ((int32_t)(eax_unk - gmem<uint32_t>(a1)) >> 3 > 0x1FFFFFFE) goto L_007A257D;
            if (eax_unk + 1 > (int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) {
                if (0x1FFFFFFF - ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3 >> 1) >= (int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) {
                    phi2 = 0;
                } else {
                    phi2 = ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3) + ((int32_t)(field<uint32_t>(a1, 0x8) - gmem<uint32_t>(a1)) >> 3 >> 1);
                }
                if (phi2 >= eax_unk) goto L_007A250C;
                L_007A250C:;
                sub_007A27E0(a1, ecx_unk);
            }
            if (field<uint32_t>(a1, 0x4) != 0) {
                t95 = field<uint32_t>(a1, 0x4);
                t96 = field<uint32_t>(esp_unk, 0x20);
                field<uint32_t>(a1, 0x4) = edi_unk;
                field<uint32_t>(t95, 0x4) = t96;
            }
            t97 = field<uint32_t>(esp_unk, 0x10);
            t98 = field<uint32_t>(esp_unk, 0x24);
            t99 = field<uint32_t>(esp_unk, 0x28);
            field<uint32_t>(a1, 0x4) += 8;
            field<uint32_t>(esp_unk, 0x10) = t97 + 1;
        } while (t97 + 1 < (int32_t)(t99 - t98) >> 3);
    }
    field<uint32_t>(esi_unk, 0x8c) = edi_unk;
    if (ecx_unk != 0) {
        --g_00EAF02C;
        free(ecx_unk);
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0x38);
    return 0;
    L_007A257D:;
    sub_008B2BC6(field<uint32_t>(a1, 0x8), 0x99C72C);
    L_007A24B7:;
    L_007A24CE:;
    L_007A2514:;
    L_007A2524:;
}
// 0x007A2590 - clKartSelectAnimation__helper_007A2590
// @lift 007A2590
// @this ecx
// @branches 4
// @indirect 0
// @calls 007A2680, 007A2590, 007A1B40, 007A1B00
uint32_t sub_007A2590(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a10, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a15, uint32_t a11)
{
    uint32_t r34;
    uint32_t _ct = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r36;
    uint32_t v_m8 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r39;
    uint32_t t41;
    uint32_t r42;
    (void)a4;
    (void)a10;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)a15;
    (void)a11;
    field<uint32_t>(self, 0x8c) = a0;
    r34 = sub_007A2680(self, a3, in_edi, in_esi, in_ebx, self, a5);
    field<uint32_t>(self, 0x8c) = a0;
    if ((uint8_t)r34 != 0) {
        a3 = a3 + 1;
        r36 = invoke(_ct, frame - 4);
        if ((uint8_t)r36 != 0) {
            sub_007A2590(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), v_m8, a1, a2, (a1 != 0 & 0xFF) + (a1 != 0 & 0xFF) * 1 + 2 + (a3 + 1), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        }
        field<uint32_t>(self, 0x8c) = field<uint32_t>(ebp_unk, 0x8);
        r39 = sub_007A1B40(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        if ((uint8_t)r39 != 0) {
            sub_007A2590(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(ebp_unk, 0xfffffffc), a1, field<uint32_t>(ebp_unk, 0x10), ((a1 != 0xFFFFFFFF & 0xFF) - 1 & 4) + field<uint32_t>(ebp_unk, 0x14), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        }
        t41 = field<uint32_t>(ebp_unk, 0x8);
        field<uint32_t>(self, 0x8c) = field<uint32_t>(ebp_unk, 0x8);
        r42 = sub_007A1B00(t41, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        if ((uint8_t)r42 != 0) {
            sub_007A2590(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(ebp_unk, 0xfffffffc), a1, field<uint32_t>(ebp_unk, 0x10), 4 + field<uint32_t>(ebp_unk, 0x14), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        }
        field<uint32_t>(self, 0x8c) = field<uint32_t>(ebp_unk, 0x8);
    }
    return 0;
}
    }
}
