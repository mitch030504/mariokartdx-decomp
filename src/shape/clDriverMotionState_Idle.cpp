// clDriverMotionState_Idle.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_Idle.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 0067E430
// @class clDriverMotionState_Idle
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_Idle__vtable_init_0067E430()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067E445;
    // unhandled store at t1: ((uint32_t)&g_9C2EB8)
    return t1;
L_0067E445: ;
    return 0;
}
// @lift 0067E450
// @class clDriverMotionState_Idle
// @branches 19
// @indirect 0
uint32_t clDriverMotionState_Idle__vslot3_009C2EB8(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t _jt;
    double _fp0 = 0;
    double _fp1 = 0;
    uint16_t fpu_sw = 0;
    bool cf = false;
    bool pf = false;
    bool zf = false;
    uint32_t t16;
    uint32_t t33;
    uint32_t t40;
    uint32_t t45;
    uint32_t t50;
    uint32_t t65;
    uint32_t t78;
    uint32_t t83;
    uint32_t t88;
    uint32_t local_24;
    seh_esi = esi;
    esi = arg0;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) == 1)) goto L_0067E5BD;
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x164)));
    seh_edi = edi;
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if (parity8((uint8_t)((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 5)) & (1)))) goto L_0067E518;
    _fp0 = _fp0;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    local_24 = 0x3e;
    _fp1 = *(float *)&g_992668;
    t16 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t16) > (uint32_t)(4))) goto L_0067E5B4;
    _jt = *(uint32_t *)(uintptr_t)(((t16 * 4) + ((uint32_t)&g_67E5C4)));
    if (_jt == 0x0067E4BCu) goto L_0067E4BC;
    if (_jt == 0x0067E4D3u) goto L_0067E4D3;
    if (_jt == 0x0067E4EAu) goto L_0067E4EA;
    if (_jt == 0x0067E501u) goto L_0067E501;
    if (_jt == 0x0067E568u) goto L_0067E568;
    if (_jt == 0x0067E57Fu) goto L_0067E57F;
    if (_jt == 0x0067E596u) goto L_0067E596;
    if (_jt == 0x0067E5ADu) goto L_0067E5AD;
    if (_jt == 0x0067E5B4u) goto L_0067E5B4;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067E4BC: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xd;
    t33 = clMakeCarBase__set_anchor_5dword();
    edi = seh_edi;
    esi = seh_esi;
    return t33;
L_0067E4D3: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xf;
    t40 = clMakeCarBase__set_anchor_5dword();
    return t40;
L_0067E4EA: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x11;
    t45 = clMakeCarBase__set_anchor_5dword();
    return t45;
L_0067E501: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x13;
    t50 = clMakeCarBase__set_anchor_5dword();
    return t50;
L_0067E518: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_0067E5BC;
    _fp0 = _fp0;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
    local_24 = 0x3e;
    _fp1 = *(float *)&g_992668;
    t65 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t65) > (uint32_t)(4))) goto L_0067E5B4;
    _jt = *(uint32_t *)(uintptr_t)(((t65 * 4) + ((uint32_t)&g_67E5D8)));
    if (_jt == 0x0067E568u) goto L_0067E568;
    if (_jt == 0x0067E57Fu) goto L_0067E57F;
    if (_jt == 0x0067E596u) goto L_0067E596;
    if (_jt == 0x0067E5ADu) goto L_0067E5AD;
    if (_jt == 0x0067E5B4u) goto L_0067E5B4;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067E568: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xc;
    t78 = clMakeCarBase__set_anchor_5dword();
    return t78;
L_0067E57F: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xe;
    t83 = clMakeCarBase__set_anchor_5dword();
    return t83;
L_0067E596: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x10;
    t88 = clMakeCarBase__set_anchor_5dword();
    return t88;
L_0067E5AD: ;
    local_24 = 0x12;
L_0067E5B4: ;
    edi = ((uint32_t)&local_24);
    clMakeCarBase__set_anchor_5dword();
L_0067E5BC: ;
L_0067E5BD: ;
    return eax;
}
}
