// clDriverMotionState_ItemSwing.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clDriverMotionState_ItemSwing.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 0067E5F0
// @class clDriverMotionState_ItemSwing
// @branches 1
// @indirect 0
uint32_t clDriverMotionState_ItemSwing__vtable_init_0067E5F0()
{
    uint32_t t1;
    t1 = crt_operator_new(4);
    if ((((t1) & (4)) == 0)) goto L_0067E605;
    // unhandled store at t1: ((uint32_t)&g_9C2ED0)
    return t1;
L_0067E605: ;
    return 0;
}
// @lift 0067E610
// @class clDriverMotionState_ItemSwing
// @branches 21
// @indirect 1
uint32_t clDriverMotionState_ItemSwing__vslot3_009C2ED0(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    int _ft0;
    uint32_t seh_ebx;
    uint32_t seh_edi;
    uint32_t seh_ecx;
    uint32_t _jt;
    double _fp0 = 0;
    double _fp1 = 0;
    double _fp2 = 0;
    double _fp3 = 0;
    double _fp4 = 0;
    double _fp5 = 0;
    double _fp6 = 0;
    double st[8] = {};
    int fpu_top = 0;
    uint16_t fpu_sw = 0;
    bool cf = false;
    bool pf = false;
    bool zf = false;
    uint32_t _p1;
    uint32_t t139;
    uint32_t t69;
    uint32_t local_8;
    uint32_t local_12;
    uint32_t local_16;
    uint32_t local_20;
    uint32_t local_24;
    uint32_t local_32;
    uint32_t local_44;
    uint32_t local_48;
    uint32_t local_52;
    uint32_t local_56;
    uint32_t local_60;
    uint32_t local_64;
    uint32_t local_68;
    uint32_t local_80;
    uint32_t local_92;
    uint32_t local_100;
    esi = arg0;
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x12c))) != 0)) goto L_0067E68E;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124)));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114)));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x4))) == 0)) goto L_0067E6B6;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x114))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x124))) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) == 0)) goto L_0067E6C2;
L_0067E647: ;
L_0067E649: ;
    if ((((((eax) & 0xFFu)) & (1)) == 0)) goto L_0067E892;
    _fp0 = *(float *)&g_A181FC;
    eax = *(uint32_t *)(uintptr_t)((esi + 0xf8));
    local_8 = _fp0;
    ecx = *(uint32_t *)&g_EAEE90;
    local_44 = *(uint32_t *)(uintptr_t)((esi + 0xf4));
    seh_ebx = ebx;
    eax = 0;
    seh_edi = edi;
    local_20 = *(uint32_t *)&g_EAEE90;
    local_16 = 3;
    local_12 = 0;
    goto L_0067E6C9;
L_0067E68E: ;
    _ft0 = fpu_top;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x114));
    eax = *(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)));
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x1c)));
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x4))) == 0)) goto L_0067E6B6;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4)))) + 0x20)));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((*(uint32_t *)(uintptr_t)((*(uint32_t *)(uintptr_t)((esi + 0x114)) + (*(uint32_t *)(uintptr_t)((esi + 0x128)) * 4))) & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) != 0)) goto L_0067E647;
    goto L_0067E649;
L_0067E6B6: ;
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = *(float *)(uintptr_t)((eax + 0x24));
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
L_0067E6C2: ;
    goto L_0067E649;
L_0067E6C6: ;
    ecx = local_20;
L_0067E6C9: ;
    _p1 = eax;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(ecx) + 0x18)));
    t69 = ((GuestFn1)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(ecx) + 0x18)))))((uintptr_t)(_p1));
    ecx = t69;
    if ((((t69) & (4)) == 0)) goto L_0067E7E0;
    if ((*(uint32_t *)(uintptr_t)((t69 + 0x320)) == *(uint32_t *)(uintptr_t)((esi + 0x14c)))) goto L_0067E7E0;
    if ((*(uint32_t *)(uintptr_t)((t69 + 0x814)) != 0)) goto L_0067E7E0;
    ecx = *(uint32_t *)(uintptr_t)((t69 + 0xcc));
    eax = ((uint32_t)&local_80);
    math_copy_vec3_from_nested();
    eax = ((uint32_t)&local_80);
    ecx = ((uint32_t)&local_44);
    eax = ((uint32_t)&local_68);
    math_3_component_vector_subtract_00410140(((uint32_t)&local_80));
    ebx = 3;
    esi = 4;
    edi = ((uint32_t)&g_A95938);
L_0067E723: ;
    eax = arg0;
    ecx = (edi + 0xfffffff4);
    eax = ((uint32_t)((uint8_t *)(arg0) + 0xc4));
    shape_single_call_00837BC0_00849D50((edi + 0xfffffff4));
    ecx = ((uint32_t)&local_92);
    eax = ((uint32_t)&local_56);
    math_3_component_vector_subtract_00410140(((uint32_t)&local_80));
    _fp0 = local_52;
    _fp1 = local_56;
    _fp2 = local_48;
    _fp3 = edi;
    local_32 = _fp3;
    _fp4 = _fp1;
    _fp1 = (_fp1 * _fp4);
    _fp5 = _fp0;
    _fp0 = (_fp0 * _fp5);
    _fp0 = (_fp0 + _fp1);
    _fp2 = (_fp2 * _fp2);
    _fp0 = (_fp0 + _fp2);
    local_24 = _fp0;
    _fp6 = local_24;
    math_3_component_vector_arithmetic_00410120(((uint32_t)&local_92));
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    // x87 compare _fp0 vs local_32
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(local_32); zf = _un || (_fp0 == local_32); pf = _un; cf = _un || (_fp0 < local_32); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    ebx = esi;
L_0067E785: ;
    edi = (edi + 0x10);
    esi = (esi + 0x1);
    if ((ebx == 3)) goto L_0067E7DD;
    _fp0 = local_64;
    seh_ecx = ecx;
    _fp1 = local_68;
    _fp2 = local_60;
    _fp3 = _fp1;
    _fp1 = (_fp1 * _fp3);
    _fp4 = _fp0;
    _fp0 = (_fp0 * _fp4);
    _fp0 = (_fp0 + _fp1);
    _fp2 = (_fp2 * _fp2);
    _fp0 = (_fp0 + _fp2);
    local_24 = _fp0;
    _fp5 = local_24;
    local_32 = _fp5;
    t139 = math_3_component_vector_arithmetic_00410120();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    local_24 = _fp0;
    _fp1 = local_24;
    _fp2 = local_8;
    // x87 compare _fp2 vs _fp1
    { bool _un = __builtin_isnan(_fp2) || __builtin_isnan(_fp1); zf = _un || (_fp2 == _fp1); pf = _un; cf = _un || (_fp2 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    st[(_ft0 + 0) & 7] = _fp1;
    if ((((((((((t139 & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_0067E7DB;
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    local_8 = _fp0;
    local_16 = ebx;
    fpu_top = (_ft0 + 1) & 7;
    goto L_0067E7DD;
L_0067E7DB: ;
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    _fp0 = _fp0;
    fpu_top = (_ft0 + 1) & 7;
L_0067E7DD: ;
    esi = arg0;
L_0067E7E0: ;
    eax = local_12;
    eax = ((uint32_t)((uint8_t *)(local_12) + 0x1));
    local_12 = ((uint32_t)((uint8_t *)(local_12) + 0x1));
    if (((int32_t)(((uint32_t)((uint8_t *)(local_12) + 0x1))) < (int32_t)(8))) goto L_0067E6C6;
    _fp0 = _fp0;
    eax = local_16;
    _fp1 = *(float *)&g_992668;
    if ((local_16 == 3)) goto L_0067E823;
    ecx = 4;
    local_92 = ((4) & 0xFFFFu);
    eax = esi;
    if ((local_16 != 4)) goto L_0067E81C;
    clDriverMotionState_ItemSwing__helper_0067E920();
    goto L_0067E837;
L_0067E81C: ;
    clDriverMotionState_ItemSwing__helper_0067E990();
    goto L_0067E837;
L_0067E823: ;
    eax = esi;
    local_92 = 0;
    clDriverMotionState_ItemSwing__helper_0067E8B0();
L_0067E837: ;
    edi = ((uint32_t)&local_100);
    local_100 = eax;
    clMakeCarBase__set_anchor_5dword();
    edi = seh_ecx;
    ebx = seh_edi;
    if ((*(uint32_t *)(uintptr_t)((esi + 0x12c)) != 1)) goto L_0067E855;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x128));
    goto L_0067E85B;
L_0067E855: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x124));
L_0067E85B: ;
    eax = (eax + 0xffffffd0);
    eax = *(uint8_t *)(uintptr_t)(((eax + 0xffffffd0) + ((uint32_t)&g_67E8A4)));
    _jt = *(uint32_t *)(uintptr_t)(((*(uint8_t *)(uintptr_t)(((eax + 0xffffffd0) + ((uint32_t)&g_67E8A4))) * 4) + ((uint32_t)&g_67E89C)));
    if (_jt == 0x0067E871u) goto L_0067E871;
    if (_jt == 0x0067E87Au) goto L_0067E87A;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)ecx);
L_0067E871: ;
    goto L_0067E87E;
L_0067E87A: ;
L_0067E87E: ;
    ecx = *(uint32_t *)(uintptr_t)((esi + 0x138));
    ecx = ((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x138))) + 0xb3c));
    CHandle__vtable_init_0076A420(0x62, 0xffffffff, 0x436, 0xffffffff);
L_0067E892: ;
    esi = seh_ebx;
    return eax;
}
// @lift 0067E8B0
// @this eax
// @class clDriverMotionState_ItemSwing
// @branches 6
// @indirect 0
// @extra 0xFFFFFFD0 (members reached through another base register or lea)
uint32_t clDriverMotionState_ItemSwing__helper_0067E8B0(uint32_t self)
{
    uint32_t eax = self;
    uint32_t _jt;
    if ((((clDriverMotionState_ItemSwing *)(eax))->field_12C != 1)) goto L_0067E8C1;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_128;
    goto L_0067E8C7;
L_0067E8C1: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_124;
L_0067E8C7: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0;
    eax = *(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E910)));
    _jt = *(uint32_t *)(uintptr_t)(((*(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E910))) * 4) + ((uint32_t)&g_67E908)));
    if (_jt == 0x0067E8DDu) goto L_0067E8DD;
    if (_jt == 0x0067E8E1u) goto L_0067E8E1;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)eax);
L_0067E8DD: ;
    eax = 4;
    goto L_0067E8ED;
L_0067E8E1: ;
    eax = 1;
    goto L_0067E8ED;
L_0067E8E8: ;
    eax = 3;
L_0067E8ED: ;
    eax = (eax - 0x0);
    if ((eax == 0)) goto L_0067E901;
    eax = ((eax - 0x0) - 1);
    if (((((eax - 0x0)) - 1) == 0)) goto L_0067E8FB;
    eax = 0x3e;
    return 0x3e;
L_0067E8FB: ;
    eax = 0x31;
    return 0x31;
L_0067E901: ;
    eax = 0x34;
    return 0x34;
}
// @lift 0067E920
// @this eax
// @class clDriverMotionState_ItemSwing
// @branches 6
// @indirect 0
// @extra 0xFFFFFFD0 (members reached through another base register or lea)
uint32_t clDriverMotionState_ItemSwing__helper_0067E920(uint32_t self)
{
    uint32_t eax = self;
    uint32_t _jt;
    if ((((clDriverMotionState_ItemSwing *)(eax))->field_12C != 1)) goto L_0067E931;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_128;
    goto L_0067E937;
L_0067E931: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_124;
L_0067E937: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0;
    eax = *(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E980)));
    _jt = *(uint32_t *)(uintptr_t)(((*(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E980))) * 4) + ((uint32_t)&g_67E978)));
    if (_jt == 0x0067E94Du) goto L_0067E94D;
    if (_jt == 0x0067E951u) goto L_0067E951;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)eax);
L_0067E94D: ;
    eax = 4;
    goto L_0067E95D;
L_0067E951: ;
    eax = 1;
    goto L_0067E95D;
L_0067E958: ;
    eax = 3;
L_0067E95D: ;
    eax = (eax - 0x0);
    if ((eax == 0)) goto L_0067E971;
    eax = ((eax - 0x0) - 1);
    if (((((eax - 0x0)) - 1) == 0)) goto L_0067E96B;
    eax = 0x3e;
    return 0x3e;
L_0067E96B: ;
    eax = 0x33;
    return 0x33;
L_0067E971: ;
    eax = 0x36;
    return 0x36;
}
// @lift 0067E990
// @this eax
// @class clDriverMotionState_ItemSwing
// @branches 6
// @indirect 0
// @extra 0xFFFFFFD0 (members reached through another base register or lea)
uint32_t clDriverMotionState_ItemSwing__helper_0067E990(uint32_t self)
{
    uint32_t eax = self;
    uint32_t _jt;
    if ((((clDriverMotionState_ItemSwing *)(eax))->field_12C != 1)) goto L_0067E9A1;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_128;
    goto L_0067E9A7;
L_0067E9A1: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_124;
L_0067E9A7: ;
    eax = ((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0;
    eax = *(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E9F0)));
    _jt = *(uint32_t *)(uintptr_t)(((*(uint8_t *)(uintptr_t)((((clDriverMotionState_ItemSwing *)(eax))->field_FFFFFFD0 + ((uint32_t)&g_67E9F0))) * 4) + ((uint32_t)&g_67E9E8)));
    if (_jt == 0x0067E9BDu) goto L_0067E9BD;
    if (_jt == 0x0067E9C1u) goto L_0067E9C1;
    // 0x: indirect tail jump through _jt
    return ((GuestFn1)(_jt))((uintptr_t)eax);
L_0067E9BD: ;
    eax = 4;
    goto L_0067E9CD;
L_0067E9C1: ;
    eax = 1;
    goto L_0067E9CD;
L_0067E9C8: ;
    eax = 3;
L_0067E9CD: ;
    eax = (eax - 0x0);
    if ((eax == 0)) goto L_0067E9E1;
    eax = ((eax - 0x0) - 1);
    if (((((eax - 0x0)) - 1) == 0)) goto L_0067E9DB;
    eax = 0x3e;
    return 0x3e;
L_0067E9DB: ;
    eax = 0x32;
    return 0x32;
L_0067E9E1: ;
    eax = 0x35;
    return 0x35;
}
}
