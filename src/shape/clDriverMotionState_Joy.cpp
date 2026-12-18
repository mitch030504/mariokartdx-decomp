// clDriverMotionState_Joy.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_Joy.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 0067EBA0
// @class clDriverMotionState_Joy
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_Joy__vtable_init_0067EBA0()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067EBB5;
    // unhandled store at t1: ((uint32_t)&g_9C2F00)
    return t1;
L_0067EBB5: ;
    return 0;
}
// @lift 0067EBC0
// @class clDriverMotionState_Joy
// @branches 9
// @indirect 0
uint32_t clDriverMotionState_Joy__vslot3_009C2F00(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ecx = 0;
    uint32_t edx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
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
    uint32_t local_24;
    seh_esi = esi;
    esi = arg0;
    edx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114)));
    ecx = 4;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) != 4)) goto L_0067EC1F;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x4))) == ((4) & 0xFFu))) goto L_0067EC41;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if (((((((((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) & 0xFFFFFF00u) | (1 & 0xFFu))) & 0xFFu) & (((((*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu))) & (1)) == 0)) goto L_0067EC4D;
L_0067EBF8: ;
L_0067EBFA: ;
    if ((((eax) & 0xFFu) == ((ecx) & 0xFFu))) goto L_0067EC92;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    seh_edi = edi;
    // x87 compare _fp0 vs *(double *)&g_A17898
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17898); zf = _un || (_fp0 == *(double *)&g_A17898); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17898); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if (parity8((uint8_t)((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 5)) & (1)))) goto L_0067EC51;
    local_24 = 5;
    goto L_0067EC6E;
L_0067EC1F: ;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    eax = *(uint32_t *)(uintptr_t)((edx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x4))) == ((ecx) & 0xFFu))) goto L_0067EC41;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if (((((((((edx & 0xFFFFFF00u) | (1 & 0xFFu))) & 0xFFu) & (((((*(uint32_t *)(uintptr_t)((edx + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu))) & (1)) != 0)) goto L_0067EBF8;
    goto L_0067EBFA;
L_0067EC41: ;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x24));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
L_0067EC4D: ;
    goto L_0067EBFA;
L_0067EC51: ;
    _fp0 = *(float *)(uintptr_t)((esi + 0x164));
    local_24 = 4;
    // x87 compare _fp0 vs *(double *)&g_A17880
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(*(double *)&g_A17880); zf = _un || (_fp0 == *(double *)&g_A17880); pf = _un; cf = _un || (_fp0 < *(double *)&g_A17880); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    if ((((((((((eax & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) == 0)) goto L_0067EC6E;
    local_24 = ecx;
L_0067EC6E: ;
    _fp0 = _fp0;
    edi = ((uint32_t)&local_24);
    _fp1 = *(float *)&g_992668;
    clMakeCarBase__set_anchor_5dword();
    edi = seh_edi;
L_0067EC92: ;
    esi = seh_esi;
    return eax;
}
}
