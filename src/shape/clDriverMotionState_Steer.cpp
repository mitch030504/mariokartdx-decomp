// clDriverMotionState_Steer.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_Steer.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 0067EFA0
// @class clDriverMotionState_Steer
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_Steer__vtable_init_0067EFA0()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067EFB5;
    // unhandled store at t1: ((uint32_t)&g_9C2F30)
    return t1;
L_0067EFB5: ;
    return 0;
}
// @lift 0067EFD0
// @class clDriverMotionState_Steer
// @branches 21
// @indirect 0
uint32_t clDriverMotionState_Steer__vslot3_009C2F30(uint32_t arg0)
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
    uint32_t t24;
    uint32_t t41;
    uint32_t t48;
    uint32_t t53;
    uint32_t t58;
    uint32_t t6;
    uint32_t t73;
    uint32_t t86;
    uint32_t t91;
    uint32_t t96;
    uint32_t local_24;
    seh_esi = esi;
    esi = arg0;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) == 1)) goto L_0067F153;
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    seh_edi = edi;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    t6 = clDriverMotionState_Steering_helper_clDriverMotionState_Steering_0067DEE0();
    eax = (t6 - 4);
    if ((t6 == 4)) goto L_0067F0B2;
    eax = ((t6 - 4) - 1);
    if (!((((t6 - 4)) - 1) == 0)) goto L_0067F152;
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x164)));
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if ((((((((((((t6 - 4) - 1) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) == 0)) goto L_0067F152;
    _fp0 = _fp0;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    local_24 = 0x3e;
    _fp1 = *(float *)&g_992668;
    t24 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t24) > (uint32_t)(4))) goto L_0067F14A;
    _jt = *(uint32_t *)(uintptr_t)(((t24 * 4) + ((uint32_t)&g_67F15C)));
    if (_jt == 0x0067F056u) goto L_0067F056;
    if (_jt == 0x0067F06Du) goto L_0067F06D;
    if (_jt == 0x0067F084u) goto L_0067F084;
    if (_jt == 0x0067F09Bu) goto L_0067F09B;
    if (_jt == 0x0067F0FEu) goto L_0067F0FE;
    if (_jt == 0x0067F115u) goto L_0067F115;
    if (_jt == 0x0067F12Cu) goto L_0067F12C;
    if (_jt == 0x0067F143u) goto L_0067F143;
    if (_jt == 0x0067F14Au) goto L_0067F14A;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067F056: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xc;
    t41 = clMakeCarBase__set_anchor_5dword();
    edi = seh_edi;
    esi = seh_esi;
    return t41;
L_0067F06D: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xe;
    t48 = clMakeCarBase__set_anchor_5dword();
    return t48;
L_0067F084: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x10;
    t53 = clMakeCarBase__set_anchor_5dword();
    return t53;
L_0067F09B: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x12;
    t58 = clMakeCarBase__set_anchor_5dword();
    return t58;
L_0067F0B2: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if (!(parity8((uint8_t)((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 5)) & (1))))) goto L_0067F152;
    _fp0 = _fp0;
    eax = ecx;
    local_24 = 0x3e;
    _fp1 = *(float *)&g_992668;
    t73 = clMakeCarBase__state_predicate();
    if (((uint32_t)(t73) > (uint32_t)(4))) goto L_0067F14A;
    _jt = *(uint32_t *)(uintptr_t)(((t73 * 4) + ((uint32_t)&g_67F170)));
    if (_jt == 0x0067F0FEu) goto L_0067F0FE;
    if (_jt == 0x0067F115u) goto L_0067F115;
    if (_jt == 0x0067F12Cu) goto L_0067F12C;
    if (_jt == 0x0067F143u) goto L_0067F143;
    if (_jt == 0x0067F14Au) goto L_0067F14A;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067F0FE: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xd;
    t86 = clMakeCarBase__set_anchor_5dword();
    return t86;
L_0067F115: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0xf;
    t91 = clMakeCarBase__set_anchor_5dword();
    return t91;
L_0067F12C: ;
    edi = ((uint32_t)&local_24);
    local_24 = 0x11;
    t96 = clMakeCarBase__set_anchor_5dword();
    return t96;
L_0067F143: ;
    local_24 = 0x13;
L_0067F14A: ;
    edi = ((uint32_t)&local_24);
    clMakeCarBase__set_anchor_5dword();
L_0067F152: ;
L_0067F153: ;
    return eax;
}
}
