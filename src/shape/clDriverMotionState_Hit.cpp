// clDriverMotionState_Hit.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_Hit.h"
namespace mkdx {
// @lift 0067E410
// @class clDriverMotionState_Hit
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_Hit__vtable_init_0067E410()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067E425;
    // unhandled store at t1: ((uint32_t)&g_9C2EA0)
    return t1;
L_0067E425: ;
    return 0;
}
// @lift 0067ECF0
// @class clDriverMotionState_Hit
// @branches 42
// @indirect 0
uint32_t clDriverMotionState_Hit_table_dispatch_0067ECF0(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t edx = 0;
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
    uint32_t t100;
    uint32_t t105;
    uint32_t t124;
    uint32_t t141;
    uint32_t t146;
    uint32_t t151;
    uint32_t t156;
    uint32_t t166;
    uint32_t t179;
    uint32_t t184;
    uint32_t t189;
    uint32_t t66;
    uint32_t t87;
    uint32_t t95;
    uint32_t local_24;
    seh_ebx = ebx;
    seh_esi = esi;
    esi = arg0;
    edx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c)));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114)));
    ebx = 4;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) != 4)) goto L_0067ED7B;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x4))) == ((4) & 0xFFu))) goto L_0067ED9C;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) == 0)) goto L_0067EDA8;
L_0067ED2A: ;
L_0067ED2C: ;
    if ((((eax) & 0xFFu) == ((ebx) & 0xFFu))) goto L_0067EF57;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    seh_edi = edi;
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    local_24 = 0x3e;
    _fp0 = _fp0;
    _fp1 = *(float *)&g_992668;
    if ((edx != 1)) goto L_0067EDAC;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067EDB2;
L_0067ED7B: ;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    eax = *(uint32_t *)(uintptr_t)((ecx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x4))) == ((ebx) & 0xFFu))) goto L_0067ED9C;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((*(uint32_t *)(uintptr_t)((ecx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) != 0)) goto L_0067ED2A;
    goto L_0067ED2C;
L_0067ED9C: ;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x24));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
L_0067EDA8: ;
    goto L_0067ED2C;
L_0067EDAC: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067EDB2: ;
    t66 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t66) > (uint32_t)(4))) goto L_0067EF4E;
    _jt = *(uint32_t *)(uintptr_t)(((t66 * 4) + ((uint32_t)&g_67EF60)));
    if (_jt == 0x0067EDC7u) goto L_0067EDC7;
    if (_jt == 0x0067EDDFu) goto L_0067EDDF;
    if (_jt == 0x0067EDF7u) goto L_0067EDF7;
    if (_jt == 0x0067EE0Fu) goto L_0067EE0F;
    if (_jt == 0x0067EE7Cu) goto L_0067EE7C;
    if (_jt == 0x0067EE94u) goto L_0067EE94;
    if (_jt == 0x0067EEACu) goto L_0067EEAC;
    if (_jt == 0x0067EEC0u) goto L_0067EEC0;
    if (_jt == 0x0067EF03u) goto L_0067EF03;
    if (_jt == 0x0067EF17u) goto L_0067EF17;
    if (_jt == 0x0067EF2Fu) goto L_0067EF2F;
    if (_jt == 0x0067EF47u) goto L_0067EF47;
    if (_jt == 0x0067EF4Eu) goto L_0067EF4E;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067EDC7: ;
    edi = ((uint32_t)&local_24);
    local_24 = 5;
    t87 = clMakeCarBase__set_anchor_5dword();
    edi = seh_edi;
    esi = seh_esi;
    ebx = seh_ebx;
    return t87;
L_0067EDDF: ;
    edi = ((uint32_t)&local_24);
    local_24 = 7;
    t95 = clMakeCarBase__set_anchor_5dword();
    return t95;
L_0067EDF7: ;
    edi = ((uint32_t)&local_24);
    local_24 = 9;
    t100 = clMakeCarBase__set_anchor_5dword();
    return t100;
L_0067EE0F: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xb;
    t105 = clMakeCarBase__set_anchor_5dword();
    return t105;
L_0067EE27: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    _fp1 = _fp0;
    _fp2 = *(float *)&g_992668;
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_0067EED8;
    ecx = 8;
    if ((edx != 1)) goto L_0067EE61;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067EE67;
L_0067EE61: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067EE67: ;
    t124 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t124) > (uint32_t)(4))) goto L_0067EF4E;
    _jt = *(uint32_t *)(uintptr_t)(((t124 * 4) + ((uint32_t)&g_67EF74)));
    if (_jt == 0x0067EE7Cu) goto L_0067EE7C;
    if (_jt == 0x0067EE94u) goto L_0067EE94;
    if (_jt == 0x0067EEACu) goto L_0067EEAC;
    if (_jt == 0x0067EEC0u) goto L_0067EEC0;
    if (_jt == 0x0067EF03u) goto L_0067EF03;
    if (_jt == 0x0067EF17u) goto L_0067EF17;
    if (_jt == 0x0067EF2Fu) goto L_0067EF2F;
    if (_jt == 0x0067EF47u) goto L_0067EF47;
    if (_jt == 0x0067EF4Eu) goto L_0067EF4E;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067EE7C: ;
    edi = ((uint32_t)&local_24);
    local_24 = 4;
    t141 = clMakeCarBase__set_anchor_5dword();
    return t141;
L_0067EE94: ;
    edi = ((uint32_t)&local_24);
    local_24 = 6;
    t146 = clMakeCarBase__set_anchor_5dword();
    return t146;
L_0067EEAC: ;
    edi = ((uint32_t)&local_24);
    local_24 = ecx;
    t151 = clMakeCarBase__set_anchor_5dword();
    return t151;
L_0067EEC0: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xa;
    t156 = clMakeCarBase__set_anchor_5dword();
    return t156;
L_0067EED8: ;
    if ((edx != 1)) goto L_0067EEEC;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067EEF2;
L_0067EEEC: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067EEF2: ;
    t166 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t166) > (uint32_t)(4))) goto L_0067EF4E;
    _jt = *(uint32_t *)(uintptr_t)(((t166 * 4) + ((uint32_t)&g_67EF88)));
    if (_jt == 0x0067EF03u) goto L_0067EF03;
    if (_jt == 0x0067EF17u) goto L_0067EF17;
    if (_jt == 0x0067EF2Fu) goto L_0067EF2F;
    if (_jt == 0x0067EF47u) goto L_0067EF47;
    if (_jt == 0x0067EF4Eu) goto L_0067EF4E;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067EF03: ;
    edi = ((uint32_t)&local_24);
    local_24 = ebx;
    t179 = clMakeCarBase__set_anchor_5dword();
    return t179;
L_0067EF17: ;
    edi = ((uint32_t)&local_24);
    local_24 = 1;
    t184 = clMakeCarBase__set_anchor_5dword();
    return t184;
L_0067EF2F: ;
    edi = ((uint32_t)&local_24);
    local_24 = 2;
    t189 = clMakeCarBase__set_anchor_5dword();
    return t189;
L_0067EF47: ;
    local_24 = 3;
L_0067EF4E: ;
    edi = ((uint32_t)&local_24);
    clMakeCarBase__set_anchor_5dword();
L_0067EF57: ;
    return eax;
}
}
