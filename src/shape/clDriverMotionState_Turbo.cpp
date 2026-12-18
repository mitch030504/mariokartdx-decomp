// clDriverMotionState_Turbo.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_Turbo.h"
namespace mkdx {
// @lift 0067F790
// @class clDriverMotionState_Turbo
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_Turbo__vtable_init_0067F790()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067F7A5;
    // unhandled store at t1: ((uint32_t)&g_9C2F78)
    return t1;
L_0067F7A5: ;
    return 0;
}
// @lift 0067F7B0
// @this esi
// @class clDriverMotionState_Turbo
// @branches 5
// @indirect 1
// @delegated 0x44,0x54,0xC44,0xC48 (offsets reached in the lift but named only through a secondary pointer)
uint32_t clDriverMotionState_Turbo__vslot2_009C2F78(uint32_t self, uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t esi = self;
    uint32_t edi = 0;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t t11;
    seh_esi = esi;
    seh_edi = edi;
    edi = arg0;
    esi = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)));
    if ((((*(uint32_t *)&g_EAEE9C) & (4)) == 0)) goto L_0067F7FE;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc44))) == 0)) goto L_0067F7FE;
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)&g_EAEE9C);
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)&g_EAEE9C)) + 0x30)));
    t11 = ((GuestFn1)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)&g_EAEE9C)) + 0x30)))))((uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc48)))));
    if ((((((t11) & 0xFFu)) & (1)) == 0)) goto L_0067F7FE;
    esi = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc44)));
    if ((((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc44)))) & (4)) == 0)) goto L_0067F7FE;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc44)))) + 0x44))) != 0x67)) goto L_0067F7FE;
    eax = arg0;
    clMakeCarBase__member_0067B330(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x138)))) + 0xc44)))) + 0x54))));
L_0067F7FE: ;
    edi = seh_edi;
    esi = seh_esi;
    return eax;
}
// @lift 0067F810
// @class clDriverMotionState_Turbo
// @branches 44
// @indirect 1
uint32_t clDriverMotionState_Turbo__vslot3_009C2F78(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    int _ft0;
    uint32_t seh_edi;
    uint32_t _jt;
    double _fp0 = 0;
    double _fp1 = 0;
    double _fp2 = 0;
    double st[8] = {};
    int fpu_top = 0;
    uint16_t fpu_sw = 0;
    bool cf = false;
    bool pf = false;
    bool zf = false;
    uint32_t t103;
    uint32_t t108;
    uint32_t t113;
    uint32_t t132;
    uint32_t t148;
    uint32_t t153;
    uint32_t t158;
    uint32_t t169;
    uint32_t t182;
    uint32_t t187;
    uint32_t t192;
    uint32_t t33;
    uint32_t t41;
    uint32_t t75;
    uint32_t t95;
    uint32_t local_24;
    seh_ebx = ebx;
    seh_esi = esi;
    esi = arg0;
    ebx = 4;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) != 4)) goto L_0067F8FB;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114)));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)));
L_0067F838: ;
    _ft0 = fpu_top;
    _fp0 = *(float *)(uintptr_t)((eax + 0x1c));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)((eax + 0x4)) == ((ebx) & 0xFFu))) goto L_0067F90F;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x20));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) == 0)) goto L_0067F91F;
L_0067F854: ;
L_0067F856: ;
    if ((((eax) & 0xFFu) == ((ebx) & 0xFFu))) goto L_0067FAC1;
    ecx = *(uint32_t *)&g_EAEE9C;
    seh_edi = edi;
    edi = *(uint32_t *)(uintptr_t)((esi + 0x138));
    if ((*(uint32_t *)&g_EAEE9C == ebx)) goto L_0067F8B1;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44))) == ebx)) goto L_0067F8B1;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc48)));
    t33 = ((GuestFn1)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)&g_EAEE9C)) + 0x30)))))((uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc48)))));
    if ((((((t33) & 0xFFu)) & (1)) == 0)) goto L_0067F8B1;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44)));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44))) == ebx)) goto L_0067F8B1;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44)))) + 0x44))) != 0x67)) goto L_0067F8B1;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44)))) + 0x54)));
    eax = esi;
    t41 = clMakeCarBase__member_0067B330(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xc44)))) + 0x54))));
    // unhandled SET8L(eax, ((c->zf) ? 1 : 0))
    if ((((t41) & 0xFFu) == ((ebx) & 0xFFu))) goto L_0067FAC0;
L_0067F8B1: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    local_24 = 0x3e;
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    _fp0 = _fp0;
    _fp1 = *(float *)&g_992668;
    if ((*(uint32_t *)(uintptr_t)((esi + 0x12c)) != 1)) goto L_0067F926;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067F92C;
L_0067F8FB: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x114));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)));
    goto L_0067F838;
L_0067F90F: ;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x24));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
L_0067F91F: ;
    goto L_0067F856;
L_0067F926: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067F92C: ;
    t75 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t75) > (uint32_t)(4))) goto L_0067FAB8;
    _jt = *(uint32_t *)(uintptr_t)(((t75 * 4) + ((uint32_t)&g_67FACC)));
    if (_jt == 0x0067F941u) goto L_0067F941;
    if (_jt == 0x0067F959u) goto L_0067F959;
    if (_jt == 0x0067F971u) goto L_0067F971;
    if (_jt == 0x0067F989u) goto L_0067F989;
    if (_jt == 0x0067F9F6u) goto L_0067F9F6;
    if (_jt == 0x0067FA0Eu) goto L_0067FA0E;
    if (_jt == 0x0067FA26u) goto L_0067FA26;
    if (_jt == 0x0067FA71u) goto L_0067FA71;
    if (_jt == 0x0067FA85u) goto L_0067FA85;
    if (_jt == 0x0067FA99u) goto L_0067FA99;
    if (_jt == 0x0067FAB1u) goto L_0067FAB1;
    if (_jt == 0x0067FAB8u) goto L_0067FAB8;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067F941: ;
    edi = ((uint32_t)&local_24);
    local_24 = 5;
    t95 = clMakeCarBase__set_anchor_5dword();
    edi = seh_edi;
    esi = seh_esi;
    ebx = seh_ebx;
    return t95;
L_0067F959: ;
    edi = ((uint32_t)&local_24);
    local_24 = 7;
    t103 = clMakeCarBase__set_anchor_5dword();
    return t103;
L_0067F971: ;
    edi = ((uint32_t)&local_24);
    local_24 = 9;
    t108 = clMakeCarBase__set_anchor_5dword();
    return t108;
L_0067F989: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xb;
    t113 = clMakeCarBase__set_anchor_5dword();
    return t113;
L_0067F9A1: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    _fp1 = _fp0;
    _fp2 = *(float *)&g_992668;
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_0067FA3E;
    ecx = 8;
    if ((*(uint32_t *)(uintptr_t)((esi + 0x12c)) != 1)) goto L_0067F9DB;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067F9E1;
L_0067F9DB: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067F9E1: ;
    t132 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t132) > (uint32_t)(4))) goto L_0067FAB8;
    _jt = *(uint32_t *)(uintptr_t)(((t132 * 4) + ((uint32_t)&g_67FAE0)));
    if (_jt == 0x0067F9F6u) goto L_0067F9F6;
    if (_jt == 0x0067FA0Eu) goto L_0067FA0E;
    if (_jt == 0x0067FA26u) goto L_0067FA26;
    if (_jt == 0x0067FA71u) goto L_0067FA71;
    if (_jt == 0x0067FA85u) goto L_0067FA85;
    if (_jt == 0x0067FA99u) goto L_0067FA99;
    if (_jt == 0x0067FAB1u) goto L_0067FAB1;
    if (_jt == 0x0067FAB8u) goto L_0067FAB8;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067F9F6: ;
    edi = ((uint32_t)&local_24);
    local_24 = 4;
    t148 = clMakeCarBase__set_anchor_5dword();
    return t148;
L_0067FA0E: ;
    edi = ((uint32_t)&local_24);
    local_24 = 6;
    t153 = clMakeCarBase__set_anchor_5dword();
    return t153;
L_0067FA26: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xa;
    t158 = clMakeCarBase__set_anchor_5dword();
    return t158;
L_0067FA3E: ;
    ecx = 1;
    if ((*(uint32_t *)(uintptr_t)((esi + 0x12c)) != 1)) goto L_0067FA5A;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067FA60;
L_0067FA5A: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067FA60: ;
    t169 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t169) > (uint32_t)(4))) goto L_0067FAB8;
    _jt = *(uint32_t *)(uintptr_t)(((t169 * 4) + ((uint32_t)&g_67FAF4)));
    if (_jt == 0x0067FA71u) goto L_0067FA71;
    if (_jt == 0x0067FA85u) goto L_0067FA85;
    if (_jt == 0x0067FA99u) goto L_0067FA99;
    if (_jt == 0x0067FAB1u) goto L_0067FAB1;
    if (_jt == 0x0067FAB8u) goto L_0067FAB8;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067FA71: ;
    edi = ((uint32_t)&local_24);
    local_24 = ebx;
    t182 = clMakeCarBase__set_anchor_5dword();
    return t182;
L_0067FA85: ;
    edi = ((uint32_t)&local_24);
    local_24 = ecx;
    t187 = clMakeCarBase__set_anchor_5dword();
    return t187;
L_0067FA99: ;
    edi = ((uint32_t)&local_24);
    local_24 = 2;
    t192 = clMakeCarBase__set_anchor_5dword();
    return t192;
L_0067FAB1: ;
    local_24 = 3;
L_0067FAB8: ;
    edi = ((uint32_t)&local_24);
    clMakeCarBase__set_anchor_5dword();
L_0067FAC0: ;
L_0067FAC1: ;
    return eax;
}
}
