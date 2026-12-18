// ---------------------------------------------------------------------------
// gameeffect.cpp - reconstructed glue sources, group "gameeffect" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/gameeffect.h"
namespace mkdx {
    namespace glue {
// 0x0068B790 - msg_eff_vapour_r_0068B790
// symbol-map: likely, cdecl
// uses literal 'eff_vapour_R'
// @lift 0068B790
// @branches 4
// @indirect 2
// @calls 00690940
uint32_t msg_eff_vapour_r_0068B790(uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    double _fp0;
    double _fp1;
    uint32_t t25;
    uint32_t r27;
    uint32_t r28;
    uint32_t eax_unk = guest_undefined();
    uint32_t r30;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m10;
    (void)a1;
    _fp0 = 0.0;
    v_mC = _fp0;
    _fp1 = g_00992668;
    field<uint32_t>(in_esi, 0x154) = 1;
    v_m8 = _fp1;
    field<uint32_t>(in_esi, 0x158) = 8;
    v_m10 = 0;
    field<uint32_t>(in_esi, 0x15c) = 0;
    field<uint32_t>(in_esi, 0x160) = _fp0;
    t25 = field<uint32_t>(in_esi, 0x108);
    field<uint32_t>(in_esi, 0x164) = _fp1;
    field<uint8_t>(in_esi, 0x168) = 1;
    field<uint8_t>(t25, 0x18) = 1;
    if (field<uint32_t>(in_esi, 0x138) != 0) {
        field<uint8_t>(field<uint32_t>(in_esi, 0x138), 0x18) = 1;
    }
    if (field<uint32_t>(in_esi, 0x14c) == 0) {
        r27 = sub_00690940(in_esi + 0xC4, 0, in_edi);
        field<uint32_t>(in_esi, 0x17c) = r27;
        r28 = sub_00690940(in_esi + 0xC4, 0);
        field<uint32_t>(in_esi, 0x180) = r28;
        if (field<uint32_t>(in_esi, 0x108) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x108), 0x58), 0x9D37DC);
        }
        field<uint32_t>(in_esi, 0x184) = eax_unk;
        if (field<uint32_t>(in_esi, 0x108) != 0) {
            r30 = invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x108), 0x58), 0x9D37EC);
            field<uint32_t>(in_esi, 0x188) = r30;
            return r30;
        }
        field<uint32_t>(in_esi, 0x188) = field<uint32_t>(in_esi, 0x108) | 0xFFFFFFFF;
    }
    return guest_undefined();
}
// 0x00690940 - gameeffect__00690940
// symbol-map: confirmed, cdecl
// member of ..\Game\Effect\GameEffect.cpp (function-local source path)
// @lift 00690940
// @this ecx
// @branches 7
// @indirect 0
// @calls 005E5900, 005E5AB0, 008386E0, 004C1920
uint32_t gameeffect__00690940(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    int64_t _p = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t37;
    uint32_t r38;
    uint32_t r39;
    uint32_t t41;
    uint32_t ebx_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    uint64_t _n = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    (void)a0;
    (void)a2;
    if (in_eax <= 0x184) {
        if (in_eax != 0x184) goto L_0069096B;
    }
    return 0;
    L_0069096B:;
    if (a1 != 0) {
        if (gmem<uint32_t>(_p + 0xA95970 + 4) == 0) goto L_0069097C;
    }
    if (eax_unk == 0) goto L_00690962;
    t37 = ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF;
    v_m8 = (uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF);
    r38 = sub_005E5900(t37, g_00EAD0C0, eax_unk, 0, (uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF), 1);
    r39 = sub_005E5AB0(r38, g_00EAD0C0);
    field<uint32_t>(r39, 0x4c) = gmem<uint32_t>(_p + 0xA95970 + 0x10);
    t41 = gmem<uint32_t>(_p + 0xA95970 + 0x14);
    field<uint32_t>(r39, 0x50) = gmem<uint32_t>(_p + 0xA95970 + 0x14);
    field<uint32_t>(r39, 0x54) = gmem<uint32_t>(_p + 0xA95970 + 0x18);
    field<uint32_t>(r39, 0x58) = gmem<uint32_t>(_p + 0xA95970 + 0x1C);
    _fp0 = gmem<uint32_t>(_p + 0xA95970 + 8);
    v_m8 = _fp0;
    _fp1 = _fp0;
    _fp1 = _fp1 * _fp1;
    field<uint32_t>(r39, 0x64) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(_p + 0xA95970 + 12);
    field<uint32_t>(r39, 0x60) = f2u(_fp2);
    sub_008386E0(t41, 0x346);
    sub_004C1920(r39);
    if (gmem<uint8_t>(_p + 0xA95970 + 0x21) == 0) {
        field<uint32_t>(ebx_unk, 0x68) = 6;
    } else {
        field<uint32_t>(ebx_unk, 0x68) = gmem<uint32_t>(_p + 0xA95970 + 0x24);
    }
    if (gmem<uint8_t>(_p + 0xA95970 + 0x20) != 0) {
        _d = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x4C);
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x48) + _n / _d * 4) |= c << 1;
    }
    return ebx_unk;
    L_00690962:;
    L_0069097C:;
}
// 0x00690A30 - gameeffect__00690A30
// symbol-map: confirmed, thiscall
// member of ..\Game\Effect\GameEffect.cpp (function-local source path)
// @lift 00690A30
// @this ecx
// @branches 5
// @indirect 0
// @calls 005E5900, 005E5B70, 008386E0, 004C1920
uint32_t gameeffect__00690A30(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    int64_t _p = guest_undefined();
    uint32_t t41;
    uint32_t t40;
    uint32_t r42;
    uint32_t r43;
    uint32_t t45;
    uint32_t ebx_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    if (in_eax <= 0x184) {
        if (in_eax != 0x184) goto L_00690A5D;
    }
    return 0;
    L_00690A5D:;
    if (field<uint32_t>(_p, 0xa95970) == 0) goto L_00690A54;
    t40 = field<uint32_t>(_p, 0xa95970);
    t41 = self & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF;
    v_m8 = (uint8_t)(self & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF);
    r42 = sub_005E5900(t41, g_00EAD0C0, t40, 0, (uint8_t)(self & 0xFFFFFF00 | gmem<uint8_t>(_p + 0xA95970 + 0x28) == 0 & 0xFF), 1);
    r43 = sub_005E5B70(r42, g_00EAD0C0);
    field<uint32_t>(r43, 0x4c) = gmem<uint32_t>(_p + 0xA95970 + 0x10);
    t45 = gmem<uint32_t>(_p + 0xA95970 + 0x14);
    field<uint32_t>(r43, 0x50) = gmem<uint32_t>(_p + 0xA95970 + 0x14);
    field<uint32_t>(r43, 0x54) = gmem<uint32_t>(_p + 0xA95970 + 0x18);
    field<uint32_t>(r43, 0x58) = gmem<uint32_t>(_p + 0xA95970 + 0x1C);
    _fp0 = gmem<uint32_t>(_p + 0xA95970 + 8);
    v_m8 = _fp0;
    _fp1 = _fp0;
    _fp1 = _fp1 * _fp1;
    field<uint32_t>(r43, 0x64) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(_p + 0xA95970 + 12);
    field<uint32_t>(r43, 0x60) = f2u(_fp2);
    sub_008386E0(t45, 0x363);
    sub_004C1920(r43);
    if (gmem<uint8_t>(_p + 0xA95970 + 0x21) == 0) {
        field<uint32_t>(ebx_unk, 0x68) = 6;
    } else {
        field<uint32_t>(ebx_unk, 0x68) = gmem<uint32_t>(_p + 0xA95970 + 0x24);
    }
    if (gmem<uint8_t>(_p + 0xA95970 + 0x20) != 0) {
        _d = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x4C);
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x48) + _n / _d * 4) |= c << 1;
    }
    return ebx_unk;
    L_00690A54:;
}
// 0x00691160 - gameeffect_spawn_by_id_00691160
// symbol-map: likely
// Maps an effect id through a 24-entry jump table and spawns the effect via
//   gameeffect__00690940.
// @lift 00691160
// @this ecx
// @branches 30
// @indirect 2
// @calls 00690940, 005E3D40
uint32_t gameeffect_spawn_by_id_00691160(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t _jt;
    uint32_t r17;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + a1 * 4) != 0) {
        return a1 & 0xFFFFFF00;
    }
    if (a1 <= 0x15) {
        _jt = gmem<uint32_t>(a1 * 4 + 0x6912A8);
        if (_jt == 0x691190) goto L_00691190;
        if (_jt == 0x69119A) {
            if (_jt == 0x6911A4) goto L_006911A4;
            if (_jt == 0x6911AE) goto L_006911AE;
            if (_jt == 0x6911B5) goto L_006911B5;
            if (_jt == 0x6911BC) goto L_006911BC;
            if (_jt == 0x6911C3) goto L_006911C3;
            if (_jt == 0x6911CA) goto L_006911CA;
            if (_jt == 0x6911D1) goto L_006911D1;
            if (_jt == 0x6911D8) goto L_006911D8;
            if (_jt == 0x6911DF) goto L_006911DF;
            if (_jt == 0x6911E6) goto L_006911E6;
            if (_jt == 0x6911ED) goto L_006911ED;
            if (_jt == 0x6911F4) goto L_006911F4;
            if (_jt == 0x6911FB) goto L_006911FB;
            if (_jt == 0x691202) goto L_00691202;
            if (_jt == 0x691209) goto L_00691209;
            if (_jt == 0x691210) goto L_00691210;
            if (_jt == 0x691217) goto L_00691217;
            if (_jt == 0x69121E) goto L_0069121E;
            if (_jt == 0x691225) goto L_00691225;
            if (_jt == 0x69122C) goto L_0069122C;
            if (_jt == 0x69126A) goto L_0069126A;
            if (_jt == 0x691271) goto L_00691271;
    return invoke(_jt, a1, a0);
            L_00691190:;
        } else {
            goto L_00691231;
            L_006911A4:;
            goto L_00691231;
            L_006911AE:;
            goto L_00691231;
            L_006911B5:;
            goto L_00691231;
            L_006911BC:;
            goto L_00691231;
            L_006911C3:;
            goto L_00691231;
            L_006911CA:;
            goto L_00691231;
            L_006911D1:;
            goto L_00691231;
            L_006911D8:;
            goto L_00691231;
            L_006911DF:;
            goto L_00691231;
            L_006911E6:;
            goto L_00691231;
            L_006911ED:;
            goto L_00691231;
            L_006911F4:;
            goto L_00691231;
            L_006911FB:;
            goto L_00691231;
            L_00691202:;
            goto L_00691231;
            L_00691209:;
            goto L_00691231;
            L_00691210:;
            goto L_00691231;
            L_00691217:;
            goto L_00691231;
            L_0069121E:;
            goto L_00691231;
            L_00691225:;
            goto L_00691231;
            L_0069122C:;
        }
        r17 = sub_00690940(a0 + 0x38, 0);
        if (r17 != 0) {
            sub_005E3D40(field<uint32_t>(a0, 0x78), a0 + 0x38, 0);
            if (a1 - 4 <= 0x10) {
                _jt = gmem<uint32_t>(gmem<uint8_t>(a1 - 4 + 0x691308) * 4 + 0x691300);
                if (_jt == 0x69126A) goto L_0069126A;
                if (_jt == 0x691271) goto L_00691271;
    return invoke(_jt, a1, a0);
            }
            field<uint32_t>(esi_unk, 0x68) = 4;
            L_00691271:;
            field<uint8_t>(esi_unk, 0x9) = 1;
            gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + ecx_unk * 4) = esi_unk;
            return ecx_unk & 0xFFFFFF00 | gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + ecx_unk * 4) != 0 & 0xFF;
        }
    }
    return a1 & 0xFFFFFF00 | gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + a1 * 4) != 0 & 0xFF;
    L_00691231:;
    L_0069126A:;
}
    }
}
