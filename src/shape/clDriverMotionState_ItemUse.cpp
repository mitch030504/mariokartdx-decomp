// clDriverMotionState_ItemUse.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_ItemUse.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 0067EA00
// @class clDriverMotionState_ItemUse
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_ItemUse__vtable_init_0067EA00()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067EA15;
    // unhandled store at t1: ((uint32_t)&g_9C2EE8)
    return t1;
L_0067EA15: ;
    return 0;
}
// @lift 0067EA20
// @this esi
// @class clDriverMotionState_ItemUse
// @branches 15
// @indirect 3
uint32_t clDriverMotionState_ItemUse__vslot3_009C2EE8(uint32_t self, uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t esi = self;
    uint32_t edi = 0;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    int _ft0;
    uint32_t seh_edi;
    double _fp0 = 0;
    double _fp1 = 0;
    double st[8] = {};
    int fpu_top = 0;
    uint16_t fpu_sw = 0;
    bool cf = false;
    bool pf = false;
    bool zf = false;
    uint32_t t50;
    uint32_t t61;
    uint32_t local_24;
    seh_ebx = ebx;
    seh_esi = esi;
    esi = arg0;
    ebx = 4;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) != 4)) goto L_0067EA4D;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4))))) + 0x1c)));
    ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4))))) + 0x1c)))))();
    goto L_0067EA63;
L_0067EA4D: ;
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((((clDriverMotionState_ItemUse *)(esi))->field_114 + (((clDriverMotionState_ItemUse *)(esi))->field_128 * 4))));
    ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((((clDriverMotionState_ItemUse *)(esi))->field_114 + (((clDriverMotionState_ItemUse *)(esi))->field_128 * 4))))) + 0x1c)))))();
L_0067EA63: ;
    if ((((eax) & 0xFFu) != ((ebx) & 0xFFu))) goto L_0067EB95;
    if ((((clDriverMotionState_ItemUse *)(esi))->field_12C != ebx)) goto L_0067EB02;
    eax = ((clDriverMotionState_ItemUse *)(esi))->field_124;
    eax = *(uint32_t *)(uintptr_t)((((clDriverMotionState_ItemUse *)(esi))->field_114 + (((clDriverMotionState_ItemUse *)(esi))->field_124 * 4)));
L_0067EA86: ;
    _ft0 = fpu_top;
    _fp0 = *(float *)(uintptr_t)((eax + 0x1c));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)((eax + 0x4)) == ((ebx) & 0xFFu))) goto L_0067EB16;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x20));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) == 0)) goto L_0067EB22;
L_0067EAA2: ;
L_0067EAA4: ;
    if ((((eax) & 0xFFu) == ((ebx) & 0xFFu))) goto L_0067EB95;
    seh_edi = edi;
    edi = ((clDriverMotionState_ItemUse *)(esi))->field_138;
    if ((*(uint32_t *)&g_EAEE9C == ebx)) goto L_0067EB29;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44))) == ebx)) goto L_0067EB29;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc48)));
    t50 = ((GuestFn1)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)&g_EAEE9C)) + 0x30)))))((uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc48)))));
    if ((((((t50) & 0xFFu)) & (1)) == 0)) goto L_0067EB29;
    edi = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44)));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44))) == ebx)) goto L_0067EB29;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44)))) + 0x44)));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44)))) + 0x44))) == 3)) goto L_0067EAEE;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clDriverMotionState_ItemUse *)(esi))->field_138) + 0xc44)))) + 0x44))) != 0x44)) goto L_0067EB29;
L_0067EAEE: ;
    eax = *(uint32_t *)(uintptr_t)((edi + 0x54));
    eax = esi;
    t61 = clMakeCarBase__member_0067B330(*(uint32_t *)(uintptr_t)((edi + 0x54)));
    edi = seh_edi;
    esi = seh_esi;
    ebx = seh_ebx;
    return t61;
L_0067EB02: ;
    eax = ((clDriverMotionState_ItemUse *)(esi))->field_114;
    eax = *(uint32_t *)(uintptr_t)((((clDriverMotionState_ItemUse *)(esi))->field_114 + (((clDriverMotionState_ItemUse *)(esi))->field_128 * 4)));
    goto L_0067EA86;
L_0067EB16: ;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x24));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
L_0067EB22: ;
    goto L_0067EAA4;
L_0067EB29: ;
    _fp0 = ((clDriverMotionState_ItemUse *)(esi))->field_164;
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if (parity8((uint8_t)((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 5)) & (1)))) goto L_0067EB5A;
    _fp0 = _fp0;
    local_24 = 5;
    _fp1 = *(float *)&g_992668;
    goto L_0067EB86;
L_0067EB5A: ;
    _fp0 = ((clDriverMotionState_ItemUse *)(esi))->field_164;
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    eax = ((uint32_t)&local_24);
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_0067EB7E;
    clDriverMotionState_Steering_helper_clDriverMotionState_Steering_00677930();
    local_24 = 4;
    goto L_0067EB86;
L_0067EB7E: ;
    clDriverMotionState_Steering_helper_clDriverMotionState_Steering_00677930();
    local_24 = ebx;
L_0067EB86: ;
    edi = ((uint32_t)&local_24);
    clMakeCarBase__set_anchor_5dword();
L_0067EB95: ;
    return eax;
}
}
