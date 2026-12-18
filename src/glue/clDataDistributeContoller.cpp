// ---------------------------------------------------------------------------
// clDataDistributeContoller.cpp - reconstructed glue sources, group "clDataDistributeContoller" (17 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clDataDistributeContoller.h"
#include "mkdx/glue/lan.h"
#include "mkdx/glue/mutex.h"
#include "mkdx/glue/scoped.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006FB8B0 - clDataDistributeContoller__vslot6_009ED7D8
// symbol-map: class clDataDistributeContoller, confirmed, thiscall
// vtable slot 6 of clDataDistributeContoller (RTTI vftable 0x9ed7d8)
// @lift 006FB8B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clDataDistributeContoller__vslot6_009ED7D8(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9ED768, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_006FB8D7;
    L_006FB8D7:;
    return guest_undefined();
}
// 0x006FB9F0 - clDataDistributeContoller__helper_006FB9F0
// symbol-map: class clDataDistributeContoller, likely, cdecl
// helper used only by clDataDistributeContoller methods (1/1 named callers)
// @lift 006FB9F0
// @this ecx
// @branches 2
// @indirect 1
uint32_t sub_006FB9F0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    (void)in_eax;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = 4;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            free();
            gmem<uint32_t>(esi_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    g_00EAF02C = edi_unk;
    return guest_undefined();
}
// 0x006FBA40 - clDataDistributeContoller__member_006FBA40
// symbol-map: class clDataDistributeContoller, likely, stdcall, 8 args
// member of clDataDistributeContoller inferred from its field signature (no role recovered)
// @lift 006FBA40
// @this ecx
// @branches 3
// @indirect 1
// @calls 006FBD10, 008C6E50
uint32_t clDataDistributeContoller__member_006FBA40(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t t18;
    uint32_t c = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if ((int32_t)field<uint32_t>(in_eax, 0x850) >= 0) {
        if (field<uint8_t>(in_eax, 0x899) != 0) goto L_006FBADE;
        if (gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x850) * 4 + 0x854) != 0) {
            t18 = field<uint32_t>(in_eax, 0x850);
            --g_00EAF02C;
            free();
            gmem<uint32_t>(in_eax + t18 * 4 + 0x854) = 0;
        }
        gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x850) * 4 + 0x864) = 0;
        field<uint32_t>(in_eax, 0x888) = 0;
        sub_006FBD10(a1, a1);
        sub_008C6E50(field<uint32_t>(in_eax, 0x850), gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x850) * 4 + 0x854), a0, a1);
        field<uint16_t>(in_eax, 0x898) = 0x100;
        field<uint32_t>(in_eax, 0x888) = c << 1;
    }
    return guest_undefined();
    L_006FBADE:;
}
// 0x006FBAF0 - clDataDistributeContoller__member_006FBAF0
// symbol-map: class clDataDistributeContoller, likely, thiscall, 4 args
// member of clDataDistributeContoller inferred from its field signature (no role recovered)
// @lift 006FBAF0
// @this ecx
// @branches 19
// @indirect 1
// @calls 006FBD10, 00854FB0, 00854F70, 006FBFE0
uint32_t clDataDistributeContoller__member_006FBAF0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t t86;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r92;
    uint32_t t95;
    uint32_t t99;
    uint32_t r102;
    uint32_t edx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    int64_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if ((int32_t)field<uint32_t>(self, 0x850) >= 0) {
        if (gmem<uint8_t>(in_eax + self * 1 + 0x884) == 0) {
            if (field<uint32_t>(self, 0x890) != 1) {
                if ((uint16_t)gmem<uint16_t>(self) < (uint16_t)gmem<uint16_t>(a0)) {
                    field<uint32_t>(self, 0x890) = 0;
                    goto L_006FBB91;
                }
                if ((uint16_t)gmem<uint16_t>(self) != (uint16_t)gmem<uint16_t>(a0)) goto L_006FBB91;
                if (in_eax >= field<uint32_t>(self, 0x850)) goto L_006FBB91;
                field<uint32_t>(self, 0x890) = 0;
            } else {
                if (field<uint32_t>(self, 0x890) != 2) goto L_006FBB91;
                if (in_eax >= field<uint32_t>(self, 0x894)) goto L_006FBB91;
                if (gmem<uint16_t>(self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x800) != 1) goto L_006FBB91;
                t86 = self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x800;
                field<uint32_t>(self, 0x890) = 0;
                gmem<uint32_t>(t86) = 0;
                field<uint32_t>(t86, 0x4) = 0;
                field<uint32_t>(t86, 0x8) = 0;
                field<uint32_t>(t86, 0xc) = 0;
                field<uint32_t>(t86, 0x10) = 0;
            }
            if (field<uint32_t>(self, 0x890) != 0) {
                if (field<uint32_t>(self, 0x890) != 2) goto L_006FBCFF;
                if (field<uint32_t>(self, 0x894) != in_eax) goto L_006FBCFF;
            }
            field<uint32_t>(self, 0x890) = 2;
            field<uint32_t>(self, 0x894) = in_eax;
            if (gmem<uint16_t>(a0) == 1) {
                if (gmem<uint32_t>(self + in_eax * 4 + 0x854) != 0) {
                    if (gmem<uint32_t>(self + in_eax * 4 + 0x864) == field<uint32_t>(a0, 0x4)) goto L_006FBBE5;
                }
                sub_006FBD10(field<uint32_t>(a0, 0x4));
            }
            if (gmem<uint16_t>(self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x800) + 1 != gmem<uint16_t>(a0)) goto L_006FBCF0;
            field<uint32_t>(esp_unk, 0x1c) = 0;
            field<uint32_t>(esp_unk, 0x20) = 0;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = 0x10;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x1C) = 0xA001;
            gmem<uint16_t>(esp_after_call0 + -4 + 0x28) = 1;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x18) = 0x98A078;
            sub_00854FB0(a0 + 0x10, 0x7F0);
            r92 = sub_00854F70(guest_undefined(), guest_undefined(), guest_undefined());
            if (field<uint32_t>(a0, 0x8) == r92) {
                if (gmem<uint32_t>(self + in_eax * 4 + 0x854) == 0) {
                    sub_006FBD10(field<uint32_t>(a0, 0x4), field<uint32_t>(a0, 0x4));
                }
                _p = gmem<uint16_t>(a0) * 0x7F0;
                memcpy_s(_p, gmem<uint32_t>(self + field<uint32_t>(self, 0x894) * 4 + 0x854) + _p * 1 - 0x7F0, gmem<uint32_t>(self + field<uint32_t>(self, 0x894) * 4 + 0x874), a0 + 0x10, 0x7F0);
                t95 = self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x800;
                gmem<uint32_t>(self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x800) = gmem<uint32_t>(a0);
                field<uint32_t>(t95, 0x4) = field<uint32_t>(a0, 0x4);
                t99 = field<uint32_t>(a0, 0x8);
                field<uint32_t>(t95, 0x8) = field<uint32_t>(a0, 0x8);
                field<uint32_t>(t95, 0xc) = field<uint32_t>(a0, 0xc);
                if ((uint16_t)(t99 & 0xFFFF0000 | gmem<uint16_t>(a0) & 0xFFFF) != field<uint16_t>(a0, 0x2)) goto L_006FBCDE;
                gmem<uint8_t>(field<uint32_t>(self, 0x894) + self * 1 + 0x884) = 1;
                r102 = sub_006FBFE0(self);
                field<uint8_t>(self, 0x898) = (uint8_t)r102;
            }
            gmem<uint8_t>(self + (field<uint32_t>(self, 0x894) + field<uint32_t>(self, 0x894) * 4) * 4 + 0x810) = (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(self, 0x894) & 0xFF);
        }
        field<uint32_t>(self, 0x88c) |= c << 1;
    }
    return guest_undefined();
    L_006FBB91:;
    L_006FBBE5:;
    L_006FBCDE:;
    L_006FBCF0:;
    L_006FBCFF:;
}
// 0x006FBD10 - alias_of_operator_new_006FBD10
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around operator_new
// @lift 006FBD10
// @this ecx
// @branches 0
// @indirect 0
// @calls 00830CA0
uint32_t alias_of_operator_new_006FBD10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    int64_t _p = guest_undefined();
    uint32_t r2;
    (void)self;
    gmem<uint32_t>(in_edi + in_esi * 4 + 0x874) = _p + 0x7F & 0xFFFFFF80;
    r2 = sub_00830CA0(_p + 0x7F & 0xFFFFFF80, _p + 0x7F & 0xFFFFFF80, in_ebx, a3);
    gmem<uint32_t>(in_edi + in_esi * 4 + 0x864) = a0;
    gmem<uint32_t>(in_edi + in_esi * 4 + 0x854) = r2;
    return r2;
}
// 0x006FBE10 - helper_clDataDistributeContoller_006FBE10
// symbol-map: class clDataDistributeContoller, likely, stdcall, 16 args
// helper in the clDataDistributeContoller call-graph cluster
// @lift 006FBE10
// @this ecx
// @branches 6
// @indirect 0
// @calls 00854F70
uint32_t helper_clDataDistributeContoller_006FBE10(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t t57;
    uint32_t t58;
    uint32_t t59;
    uint32_t t60;
    uint32_t t61;
    uint32_t t62;
    uint32_t t63;
    uint32_t t64;
    uint32_t t65;
    uint32_t r67;
    uint32_t t68;
    uint32_t v_m1C;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m18;
    int64_t _p = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    gmem<uint16_t>(a1) = (uint16_t)in_eax;
    if (!__df__) {
        if (_n) {
            if (a1 + 0x10 - (_p + a2 * 1 - 0x7F0) >= _cb && _p + a2 * 1 - 0x7F0 - (a1 + 0x10) >= _cb) {
                guest_memcpy(a1 + 0x10, _p + a2 * 1 - 0x7F0, _cb);
            }
            __l_loop55:;
            if (_n) {
                gmem<uint32_t>(a1 + 0x10 + _cb) = gmem<uint32_t>(_p + a2 * 1 - 0x7F0 + _cb);
                goto __l_loop55;
            }
        }
    }
    __l_loop56:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop56;
    }
    v_m1C = 0x10;
    v_m14 = 0xA001;
    v_m10 = 0;
    v_mC = 0;
    v_m8 = 1;
    v_m18 = 0x98A078;
    goto L_006FBE70;
    do {
        t57 = c >> eax_unk ^ gmem<uint32_t>((gmem<uint8_t>(ecx_unk) ^ v_m10_unk) * 4 + 0x98A078);
        t58 = field<uint8_t>(ecx_unk, 0x1);
        t59 = (uint8_t)(c >> eax_unk ^ gmem<uint32_t>((gmem<uint8_t>(ecx_unk) ^ v_m10_unk) * 4 + 0x98A078));
        v_m10 = c >> eax_unk ^ gmem<uint32_t>((gmem<uint8_t>(ecx_unk) ^ v_m10_unk) * 4 + 0x98A078);
        t60 = c >> t57 ^ gmem<uint32_t>((t58 ^ t59) * 4 + 0x98A078);
        t61 = field<uint8_t>(ecx_unk, 0x2);
        t62 = (uint8_t)(c >> t57 ^ gmem<uint32_t>((t58 ^ t59) * 4 + 0x98A078));
        v_m10 = c >> t57 ^ gmem<uint32_t>((t58 ^ t59) * 4 + 0x98A078);
        t63 = c >> t60 ^ gmem<uint32_t>((t61 ^ t62) * 4 + 0x98A078);
        t64 = field<uint8_t>(ecx_unk, 0x3);
        t65 = (uint8_t)(c >> t60 ^ gmem<uint32_t>((t61 ^ t62) * 4 + 0x98A078));
        v_m10 = c >> t60 ^ gmem<uint32_t>((t61 ^ t62) * 4 + 0x98A078);
        v_m10 = c >> t63 ^ gmem<uint32_t>((t64 ^ t65) * 4 + 0x98A078);
    } while ((t64 ^ t65) != 0);
    r67 = sub_00854F70(guest_undefined(), guest_undefined(), guest_undefined());
    field<uint32_t>(a1, 0x8) = r67;
    t68 = r67 & 0xFFFFFF00 | field<uint8_t>(a0, 0x89c) & 0xFF;
    field<uint8_t>(a1, 0xc) = (uint8_t)(r67 & 0xFFFFFF00 | field<uint8_t>(a0, 0x89c) & 0xFF);
    return t68 & 0xFFFFFF00 | _p >= a3 & 0xFF;
    L_006FBE70:;
}
// 0x006FBF00 - clDataDistributeContoller__helper_006FBF00
// symbol-map: class clDataDistributeContoller, likely, stdcall, 12 args
// helper used only by clDataDistributeContoller methods (1/1 named callers)
// @lift 006FBF00
// @this ecx
// @branches 7
// @indirect 2
// @calls 0071D700
uint32_t sub_006FBF00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r46;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t50;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    (void)a1;
    v_m8 = 0;
    gmem<uint32_t>(a2) = 0;
    v_m10 = 0;
    v_mC = 0x104;
    goto L_006FBF25;
    do {
        L_006FBF25:;
        if (esi_unk != field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x850)) {
            r46 = sub_0071D700();
            if ((uint8_t)r46 == 0) goto L_006FBF74;
            gmem<uint32_t>(edi_unk) |= ebx_unk;
            WaitForSingleObject(g_00EC3750, field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
            if (gmem<uint16_t>(gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8) + field<uint32_t>(g_00EC3750, 0x4) * 1)) == (uint16_t)(field<uint32_t>(g_00EC3750, 0x4) & 0xFFFF0000 | field<uint16_t>(ebp_unk, 0xc) & 0xFFFF)) goto L_006FBF99;
            field<uint32_t>(ebp_unk, 0xfffffffc) |= ebx_unk;
            L_006FBF6A:;
            L_006FBF6E:;
            ReleaseMutex();
        }
        t50 = field<uint32_t>(ebp_unk, 0xfffffff8) + 4;
        ++field<uint32_t>(ebp_unk, 0xfffffff4);
        field<uint32_t>(ebp_unk, 0xfffffff8) = t50;
    } while ((int32_t)t50 < 0x114);
    return field<uint32_t>(ebp_unk, 0xfffffffc);
    L_006FBF99:;
    if (field<uint8_t>(eax_unk, 0x10) != field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x850)) {
        field<uint32_t>(ebp_unk, 0xfffffffc) |= ebx_unk;
        goto L_006FBF6E;
    }
    L_006FBFB8:;
    if (gmem<uint32_t>(eax_unk + ecx_unk * 1) == gmem<uint32_t>(ecx_unk)) {
        if (edx_unk - 4 >= 4) goto L_006FBFB8;
        goto L_006FBF6A;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) |= ebx_unk;
    goto L_006FBF6E;
    L_006FBF74:;
}
// 0x006FBFE0 - helper_clDataDistributeContoller_006FBFE0
// symbol-map: class clDataDistributeContoller, likely, stdcall, 4 args
// helper in the clDataDistributeContoller call-graph cluster
// @lift 006FBFE0
// @this ecx
// @branches 13
// @indirect 3
// @calls 007180D0, 006F9D30
uint32_t helper_clDataDistributeContoller_006FBFE0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r25;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t30;
    uint32_t v_m8;
    uint32_t v_mC;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    v_m8 = 0;
    v_mC = 0x12174;
    goto L_006FC000;
    L_006FC000:;
    if (g_00A7AF18 != esi_unk) {
        if (esi_unk > 3) goto L_006FC0C6;
        if (g_00EAEED4 == 0) goto L_006FC0C6;
        if (g_00EC3750 == 0) goto L_006FC0C6;
        if ((int32_t)esi_unk >= 4) goto L_006FC0C6;
        r25 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(eax_unk + g_00EC373C * 1)) + 4));
        if ((uint8_t)r25 == 0) goto L_006FC0C6;
        if (g_00EAEED6 == 0) {
            if (field<uint8_t>(esi_unk, 0xeaeee0) != 0) goto L_006FC0B9;
            sub_007180D0(g_00EC3750, g_00EC3750, esi_unk);
        } else {
            WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
            ReleaseMutex(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10));
            if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28) == 0xFFFFFFFF) {
                if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x150) == field<uint32_t>(ebp_unk, 0xfffffffc)) goto L_006FC0B9;
                goto L_006FC0C6;
            }
            sub_006F9D30(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28));
        }
        if ((uint8_t)eax_unk == 0) goto L_006FC0C6;
    }
    if (gmem<uint8_t>(esi_unk + field<uint32_t>(ebp_unk, 0x8) * 1 + 0x884) != 0) {
        L_006FC0C6:;
        t30 = field<uint32_t>(ebp_unk, 0xfffffff8) + 4;
        field<uint32_t>(ebp_unk, 0xfffffffc) = esi_unk + 1;
        field<uint32_t>(ebp_unk, 0xfffffff8) = t30;
        if ((int32_t)t30 < 0x12184) goto L_006FC000;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return field<uint32_t>(ebp_unk, 0x8) & 0xFFFFFF00;
    L_006FC0B9:;
}
// 0x006FC200 - clDataDistributeContoller__dtor_009ED7D8
// symbol-map: class clDataDistributeContoller, confirmed, thiscall, 4 args
// vtable slot 0 of clDataDistributeContoller (RTTI vftable 0x9ed7d8)
// @lift 006FC200
// @this ecx
// @branches 1
// @indirect 1
// @calls 006FC230
uint32_t clDataDistributeContoller__dtor_009ED7D8(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    sub_006FC230(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006FC230 - clDataDistributeContoller__vtable_init_006FC230
// symbol-map: class clDataDistributeContoller, confirmed, cdecl
// installs the clDataDistributeContoller vtable 0x9ed7d8 (constructor/destructor)
// @lift 006FC230
// @this ecx
// @branches 7
// @indirect 2
// @calls 006FB9F0
uint32_t sub_006FC230(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t49;
    uint32_t t51;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    (void)a0;
    (void)a1;
    gmem<uint32_t>(in_edi) = 0x9ED7D8;
    v_m8 = 2;
    do {
        if (gmem<uint32_t>(ebx_unk) != 0) {
            sub_006FB9F0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            --g_00EAF02C;
            free(esi_unk);
            gmem<uint32_t>(ebx_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    if (field<uint32_t>(in_edi, 0x30) >= 0x10) {
        t49 = field<uint32_t>(in_edi, 0x1c);
        --g_00EAF02C;
        free(t49);
    }
    field<uint32_t>(in_edi, 0x30) = 15;
    field<uint32_t>(in_edi, 0x2c) = 0;
    field<uint8_t>(in_edi, 0x1c) = 0;
    t51 = field<uint32_t>(in_edi, 0x4);
    gmem<uint32_t>(in_edi) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t51 + t51 * 2) * 4) == in_edi) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(in_edi, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == in_edi) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(in_edi, 0xc);
    }
    if (field<uint32_t>(in_edi, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0xc), 0x10) = field<uint32_t>(in_edi, 0x10);
    }
    if (field<uint32_t>(in_edi, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0x10), 0xc) = field<uint32_t>(in_edi, 0xc);
    }
    return guest_undefined();
}
// 0x006FC380 - clDataDistributeContoller__helper_006FC380
// symbol-map: class clDataDistributeContoller, likely, cdecl
// helper with a clDataDistributeContoller plurality among named callers (1/2)
// @lift 006FC380
// @this ecx
// @branches 4
// @indirect 0
// @calls 00830CA0, 006FC100, 006FBA40
uint32_t sub_006FC380(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (g_00EAEED0 == 0) {
        r10 = sub_00830CA0(0x40);
        if (r10 == 0) {
            sub_006FC100();
        }
        g_00EAEED0 = eax_unk;
    }
    L_006FC3B4:;
    if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x89C) != esi_unk) {
        if ((int32_t)(eax_unk + 1) < 2) goto L_006FC3B4;
    return guest_undefined();
    }
    return sub_006FBA40(a0, a0, a1);
}
// 0x006FC3E0 - clDataDistributeContoller__vslot2_009ED7D8
// symbol-map: class clDataDistributeContoller, confirmed, thiscall, 4 args
// vtable slot 2 of clDataDistributeContoller (RTTI vftable 0x9ed7d8)
// @lift 006FC3E0
// @this ecx
// @branches 23
// @indirect 0
// @calls 006FBD60, 006FBFE0, 006FBE10, 006FBF00, 008C6F7E, 006F8210, 008C68A1, 0071D700
uint32_t clDataDistributeContoller__vslot2_009ED7D8(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t esp_after_call40 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r108;
    uint32_t t110;
    uint32_t c = guest_undefined();
    uint32_t t111;
    uint32_t edx_unk = guest_undefined();
    uint32_t t113;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t114;
    uint32_t esp_unk = guest_undefined();
    uint32_t r115;
    uint32_t esp_after_call44 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t esp_after_call46 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t125;
    uint32_t r129;
    uint32_t t131;
    uint32_t r132;
    uint32_t g_exceptionList;
    uint64_t _p = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>(esp_after_call40 + -12 - 0x830 + 0x828) = g_00A57ABC ^ esp_after_call40 + -12 - 0x830;
    g_exceptionList = esp_after_call40 + -16 + 0x840;
    gmem<uint32_t>(esp_after_call40 + -16 + 0x14) = self + 0x38;
    gmem<uint32_t>(esp_after_call40 + -16 + 0x1C) = 2;
    L_006FC42F:;
    if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x850) < 0) goto L_006FC608;
    if (field<uint32_t>(edi_unk, 0x88c) != 0) {
        do {
            if ((field<uint32_t>(edi_unk, 0x88c) & esi_unk) != 0) {
                sub_006FBD60(ebx_unk, edi_unk);
            }
            field<uint32_t>(edi_unk, 0x88c) &= ~esi_unk;
        } while ((int32_t)(ebx_unk + 1) < 4);
    }
    if (field<uint32_t>(edi_unk, 0x890) == 0) {
        if (field<uint32_t>(edi_unk, 0x888) != 0) {
            if (field<uint8_t>(edi_unk, 0x898) != 0) goto L_006FC608;
            if (field<uint8_t>(edi_unk, 0x899) == 0) goto L_006FC608;
            r108 = sub_006FBFE0(0, edi_unk);
            field<uint8_t>(edi_unk, 0x898) = (uint8_t)r108;
        } else {
            t110 = field<uint32_t>(edi_unk, 0x850);
            field<uint32_t>(edi_unk, 0x8) = 0;
            field<uint32_t>(edi_unk, 0x890) = 1;
            t111 = gmem<uint32_t>(edi_unk + t110 * 4 + 0x864);
            field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(edi_unk + t110 * 4 + 0x864);
            gmem<uint16_t>(edi_unk) = 1;
            field<uint16_t>(edi_unk, 0x2) = (uint16_t)(c >> (c >> t111 + 0x7EF - (_p >> 0x20)) + (_p >> 0x20));
            sub_006FBE10(gmem<uint32_t>(edi_unk + t110 * 4 + 0x854), edi_unk, edi_unk, gmem<uint32_t>(edi_unk + t110 * 4 + 0x854), gmem<uint32_t>(edi_unk + t110 * 4 + 0x864));
            do {
                t113 = gmem<uint32_t>(edx_unk);
                gmem<uint32_t>(gmem<uint32_t>(edx_unk)) = 0;
                field<uint32_t>(t113, 0x4) = 0;
                field<uint32_t>(t113, 0x8) = 0;
                field<uint32_t>(t113, 0xc) = 0;
                field<uint32_t>(t113, 0x10) = 0;
            } while (esi_unk - 1 != 0);
            L_006FC53A:;
            t114 = gmem<uint16_t>(edi_unk);
            gmem<uint32_t>(esp_after_call0 + -12 + 0x24) = 0;
            r115 = sub_006FBF00(t114, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), edi_unk, gmem<uint16_t>(edi_unk), esp_unk + 0x18);
            gmem<uint32_t>(esp_after_call44 + 0x20) = r115;
            if (r115 == 0) {
                ++gmem<uint16_t>(edi_unk);
                if ((uint16_t)(eax_unk & 0xFFFF0000 | gmem<uint16_t>(edi_unk) & 0xFFFF) > field<uint16_t>(edi_unk, 0x2)) goto L_006FC686;
                sub_006FBE10(gmem<uint32_t>(edi_unk + field<uint32_t>(edi_unk, 0x850) * 4 + 0x854), edi_unk, edi_unk, gmem<uint32_t>(edi_unk + field<uint32_t>(edi_unk, 0x850) * 4 + 0x854), gmem<uint32_t>(edi_unk + field<uint32_t>(edi_unk, 0x850) * 4 + 0x864));
                gmem<uint32_t>(esp_after_call45 + 0x20) = gmem<uint32_t>(esp_after_call45 + 0x18);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x38) = 0;
            gmem<uint32_t>(esp_after_call0 + -12 + 0x30) = 0x9ED740;
            gmem<uint16_t>(esp_after_call0 + -12 + 0x49) = 0;
            gmem<uint8_t>(esp_after_call0 + -12 + 0x4B) = 0;
            sub_008C6F7E(esp_after_call0 + -4 + 0x44, esp_after_call0 + -4 + 0x44, 0, 0x7F0);
            gmem<uint32_t>(esp_after_call46 + 12 + 0x848) = 0;
            if (!__df__) {
                if (_n) {
                    if (esp_after_call46 + 12 + 0x30 - edi_unk >= _cb && edi_unk - (esp_after_call46 + 12 + 0x30) >= _cb) {
                        guest_memcpy(esp_after_call46 + 12 + 0x30, edi_unk, _cb);
                    }
                    __l_loop122:;
                    if (_n) {
                        gmem<uint32_t>(esp_after_call46 + 12 + 0x30 + _cb) = gmem<uint32_t>(edi_unk + _cb);
                        goto __l_loop122;
                    }
                }
            }
            __l_loop123:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop123;
            }
            gmem<uint32_t>(esp_after_call46 + 12 + 0x28) = 13;
            do {
                if ((field<uint32_t>(esp_unk, 0x20) & edi_unk) != 0) {
                    sub_006F8210(g_00EC373C, esi_unk, esp_unk + 0x24);
                }
            } while (esi_unk + 1 < 4);
            field<uint32_t>(esp_unk, 0x848) = 0xFFFFFFFF;
        }
        t125 = field<uint32_t>(esp_unk, 0x14) + 4;
        --field<uint32_t>(esp_unk, 0x1c);
        field<uint32_t>(esp_unk, 0x14) = t125;
        if (field<uint32_t>(esp_unk, 0x1c) - 1 != 0) goto L_006FC42F;
        g_exceptionList = field<uint32_t>(esp_unk, 0x840);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x828) ^ esp_after_call0 + 16);
    }
    if (field<uint32_t>(edi_unk, 0x890) != 2) goto L_006FC53A;
    if (field<uint32_t>(edi_unk, 0x894) < 0) goto L_006FC608;
    if (gmem<uint8_t>(field<uint32_t>(edi_unk, 0x894) + edi_unk * 1 + 0x884) != 0) {
        field<uint32_t>(edi_unk, 0x890) = 0;
        goto L_006FC608;
    }
    r129 = sub_0071D700(0);
    if ((uint8_t)r129 != 0) goto L_006FC608;
    field<uint32_t>(edi_unk, 0x890) = 0;
    field<uint32_t>(edi_unk, 0x894) = 0xFFFFFFFF;
    goto L_006FC608;
    L_006FC686:;
    t131 = field<uint32_t>(edi_unk, 0x850);
    field<uint32_t>(edi_unk, 0x888) = 0;
    field<uint32_t>(edi_unk, 0x890) = 0;
    gmem<uint8_t>(t131 + edi_unk * 1 + 0x884) = 1;
    r132 = sub_006FBFE0(edi_unk);
    field<uint8_t>(edi_unk, 0x898) = (uint8_t)r132;
    goto L_006FC608;
    L_006FC608:;
}
// 0x006FC740 - clDataDistributeContoller__member_006FC740
// symbol-map: class clDataDistributeContoller, likely, cdecl
// member of clDataDistributeContoller inferred from its field signature (no role recovered)
// @lift 006FC740
// @this ecx
// @branches 5
// @indirect 0
uint32_t clDataDistributeContoller__member_006FC740(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t8;
    (void)self;
    (void)in_edi;
    gmem<uint32_t>(a0) = 0;
    if (g_00EAEED0 != 0) {
        do {
            if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x89C) == edi_unk) goto L_006FC778;
        } while ((int32_t)(eax_unk + 1) < 2);
    }
    return 0;
    L_006FC778:;
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEED0 + eax_unk * 4 + 0x38) + 0x850) < 0) goto L_006FC773;
    if (gmem<uint8_t>(eax_unk + in_esi * 1 + 0x884) == 0) goto L_006FC773;
    t8 = gmem<uint32_t>(eax_unk + in_esi * 4 + 0x854);
    gmem<uint32_t>(a0) = gmem<uint32_t>(eax_unk + in_esi * 4 + 0x864);
    return t8;
    L_006FC773:;
}
// 0x0074AC60 - clDataDistributeContoller__member_0074AC60
// symbol-map: class clDataDistributeContoller, likely, stdcall, 4 args
// member of clDataDistributeContoller inferred from its field signature (no role recovered)
// @lift 0074AC60
// @this ecx
// @branches 12
// @indirect 0
// @calls 0071D870, 0071D700, 006FC740, 00804950, 0071D560
uint32_t clDataDistributeContoller__member_0074AC60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t r22;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r23;
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t r24;
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t r25;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t27;
    uint32_t fpu_sw;
    double _fp0;
    double _fp1;
    (void)a0;
    gmem<uint32_t>(esp_after_call15 + -16 + 12) = 0x36EB0;
    r22 = sub_0071D870(self, in_edi, in_esi, in_ebx, self, a5);
    if (r22 < 2) {
        if (g_00EAEED0 != 0) {
            do {
                if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x89C) == 1) goto L_0074ACA8;
            } while (eax_unk + 1 < 2);
        }
        goto L_0074ACFD;
        L_0074ACA8:;
        if (gmem<uint8_t>(gmem<uint32_t>(g_00EAEED0 + eax_unk * 4 + 0x38) + 0x898) == 0) goto L_0074ACA4;
        do {
            r23 = sub_0071D700();
            if ((uint8_t)r23 != 0) {
                if (field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x10) == esi_unk) goto L_0074ACF3;
                r24 = sub_006FC740(esp_unk + 12);
                r25 = sub_00804950(guest_undefined(), g_00EC3730, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), r24, gmem<uint32_t>(esp_after_call18 + 0x10));
                if ((uint8_t)r25 != 0) goto L_0074ACF3;
            }
        } while ((int32_t)(esi_unk + 1) < 4);
    }
    if (g_00EAEE58 != 0) {
        if ((uint8_t)ebx_unk != 1) goto L_0074AD1D;
    }
    field<uint32_t>(ebp_unk, 0x8) = 4;
    return guest_undefined();
    L_0074AD1D:;
    _fp0 = field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x828);
    _fp0 = _fp0 + g_00A176D0;
    t27 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
    _fp1 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(t27, 0x828) = f2u(_fp1);
    fpu_sw = fcompare(_fp1, g_00A17E90);
    if (((uint8_t)((t27 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        sub_0071D560();
    }
    return guest_undefined();
    L_0074ACA4:;
    L_0074ACF3:;
    L_0074ACFD:;
}
// 0x007C1D90 - clDataDistributeContoller__member_007C1D90
// symbol-map: class clDataDistributeContoller, likely, stdcall, 4 args
// member of clDataDistributeContoller inferred from its field signature (no role recovered)
// @lift 007C1D90
// @this ecx
// @branches 10
// @indirect 0
// @calls 0071D700, 006FC740, 00804EA0, 006FC380
uint32_t clDataDistributeContoller__member_007C1D90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t r18;
    uint32_t esi_unk = guest_undefined();
    uint32_t r19;
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (gmem<uint8_t>(a0) == 0) {
        if (g_00EAEED0 == 0) goto L_007C1E65;
        goto L_007C1DC0;
        L_007C1DC0:;
        if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x89C) != 0) {
            if ((int32_t)(eax_unk + 1) < 2) goto L_007C1DC0;
    return guest_undefined();
        }
        if (gmem<uint8_t>(gmem<uint32_t>(g_00EAEED0 + eax_unk * 4 + 0x38) + 0x898) == 0) goto L_007C1E65;
        field<uint32_t>(esp_unk, 0xc) = 0;
        do {
            r18 = sub_0071D700();
            if ((uint8_t)r18 != 0) {
                if (g_00A7AF18 == esi_unk) goto L_007C1E25;
                r19 = sub_006FC740(esp_unk + 12, esp_unk + 12);
                sub_00804EA0(g_00EC3730, r19, gmem<uint32_t>(esp_after_call18 + 0x10));
            }
        } while ((int32_t)(esi_unk + 1) < 4);
        gmem<uint8_t>(edi_unk) = 1;
    return guest_undefined();
    }
    if (field<uint8_t>(a0, 0x1) == 0) {
        if (field<uint32_t>(a0, 0x4) == 15) {
            sub_006FC380(field<uint32_t>(g_00EC3730, 0x4), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(g_00EC3730, 0x4), 0x36EB0);
            field<uint8_t>(a0, 0x1) = 1;
        }
        ++field<uint32_t>(a0, 0x4);
    }
    return guest_undefined();
    L_007C1E25:;
    L_007C1E65:;
}
// 0x00804950 - clDataDistributeContoller__helper_00804950
// symbol-map: class clDataDistributeContoller, likely, thiscall, 8 args
// helper used only by clDataDistributeContoller methods (1/1 named callers)
// @lift 00804950
// @this ecx
// @branches 7
// @indirect 3
// @calls 00804760, 008C6E50
uint32_t sub_00804950(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_mC = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    int64_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (field<uint32_t>(self, 0xd54) == in_eax) {
        L_00804965:;
        return eax_unk & 0xFFFFFF00;
    }
    if (in_eax >= 0) {
        if (in_eax <= 3) goto L_0080497B;
    }
    L_0080497B:;
    if (a1 != 0x36EB0) goto L_00804965;
    a1 = _p + self;
    invoke(t22);
    if (gmem<uint8_t>(a0) != 0) {
        sub_00804760(self, esi_unk);
        if (gmem<uint32_t>(_p + self + 0x190) == 0) goto L_00804965;
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(_p + self + 0x190)) + 0x28), gmem<uint32_t>(_p + self + 0x190), 0, 4, 0, frame - 8);
        do {
            _p = field<uint32_t>(ebp_unk, 0xfffffffc) * esi_unk;
            sub_008C6E50(_p + v_mC, edi_unk, 0x354);
        } while ((int32_t)(esi_unk + 1) < 0x108);
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xc), 0x190), 0x2c), field<uint32_t>(field<uint32_t>(ebp_unk, 0xc), 0x190), 0);
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x00854F70 - clDataDistributeContoller__helper_00854F70
// symbol-map: class clDataDistributeContoller, likely, cdecl
// helper used only by clDataDistributeContoller methods (2/2 named callers)
// @lift 00854F70
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_00854F70(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)self;
    (void)d0;
    if (gmem<uint32_t>(in_eax) == 0x20) {
    }
    if (field<uint8_t>(in_eax, 0x15) != 0) {
        if ((int32_t)gmem<uint32_t>(in_eax) <= 0) goto L_00854FAE;
        do {
        } while ((eax_unk + eax_unk | edx_unk & 1) != 0);
    }
    return guest_undefined();
    L_00854FAE:;
}
    }
}
