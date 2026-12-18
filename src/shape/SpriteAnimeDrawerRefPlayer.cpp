// SpriteAnimeDrawerRefPlayer.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/SpriteAnimeDrawerRefPlayer.h"
namespace { inline int parity8(uint32_t v) { v ^= v >> 16; v ^= v >> 8; v &= 0xF; return (0x6996 >> v) & 1; } }
namespace mkdx {
// @lift 00882F00
// @this esi
// @class SpriteAnimeDrawerRefPlayer
// @branches 4
// @indirect 2
// @extra 0xC (members reached through another base register or lea)
uint32_t SpriteAnimeDrawerRefPlayer__helper_00882F00(uint32_t self)
{
    uint32_t eax = 0;
    uint32_t esi = self;
    int _ft0;
    double _fp0 = 0;
    double _fp1 = 0;
    double st[8] = {};
    int fpu_top = 0;
    uint16_t fpu_sw = 0;
    bool cf = false;
    bool pf = false;
    bool zf = false;
    uint32_t t19;
    uint32_t t9;
    uint32_t local_8;
    uint32_t local_12;
    if ((((SpriteAnimeDrawerRefPlayer *)(esi))->field_04 == 0)) goto L_00882F55;
    eax = ((SpriteAnimeDrawerRefPlayer *)(esi))->field_08;
    local_8 = ((SpriteAnimeDrawerRefPlayer *)(esi))->field_08;
    if (((int32_t)((((SpriteAnimeDrawerRefPlayer *)(esi))->field_08) & (4)) < 0)) goto L_00882F55;
    _fp0 = local_8;
    eax = *(uint32_t *)(uintptr_t)(((SpriteAnimeDrawerRefPlayer *)(esi))->field_04);
    local_12 = _fp0;
    t9 = ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((SpriteAnimeDrawerRefPlayer *)(esi))->field_04)) + 0x4)))))();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    // x87 compare _fp0 vs local_12
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(local_12); zf = _un || (_fp0 == local_12); pf = _un; cf = _un || (_fp0 < local_12); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((t9 & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 1)) & (1)) != 0)) goto L_00882F4F;
    eax = *(uint32_t *)(uintptr_t)(((SpriteAnimeDrawerRefPlayer *)(esi))->field_04);
    t19 = ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((SpriteAnimeDrawerRefPlayer *)(esi))->field_04)) + 0x4)))))();
    _ft0 = fpu_top;
    _fp1 = st[(_ft0 + 0) & 7];
    _fp0 = ((SpriteAnimeDrawerRefPlayer *)(esi))->field_0C;
    // x87 compare _fp0 vs _fp1
    { bool _un = __builtin_isnan(_fp0) || __builtin_isnan(_fp1); zf = _un || (_fp0 == _fp1); pf = _un; cf = _un || (_fp0 < _fp1); fpu_sw = (uint16_t)((zf ? 0x4000 : 0) | (pf ? 0x0400 : 0) | (cf ? 0x0100 : 0)); }
    fpu_top = (_ft0 + 1) & 7;
    if ((((((((((t19 & 0xFFFF0000u) | (fpu_sw & 0xFFFFu))) >> 8) & 0xFFu) & 0x41)) & (1)) != 0)) goto L_00882F4F;
    eax = 1;
    return 1;
L_00882F4F: ;
    eax = 0;
    return 0;
L_00882F55: ;
    return ((eax & 0xFFFFFF00u) | (1 & 0xFFu));
}
// @lift 00883930
// @class SpriteAnimeDrawerRefPlayer
// @branches 6
// @indirect 2
uint32_t SpriteAnimeDrawerRefPlayer__vtable_init_00883930(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
    uint32_t eax = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    *(uint32_t *)(uintptr_t)((esi + 0x4)) = (uint32_t)(eax);
    eax = arg0;
    *(uint32_t *)(uintptr_t)((esi + 0x8)) = (uint32_t)(ecx);
    *(uint32_t *)(uintptr_t)((esi + 0xc)) = (uint32_t)(arg4);
    *(uint8_t *)(uintptr_t)((esi + 0x10)) = (uint8_t)(1);
    esi = ((uint32_t)&g_A1452C);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)&g_A1452C + 0x14))) = (uint32_t)(arg0);
    eax = arg1;
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)&g_A1452C + 0x18))) = (uint32_t)(arg1);
    if ((((arg1) & (4)) == 0)) goto L_0088395E;
    *(uint32_t *)(uintptr_t)(arg1) = (uint32_t)(*(uint32_t *)(uintptr_t)(arg1));
    eax = arg1;
L_0088395E: ;
    ecx = arg2;
    *(uint32_t *)(uintptr_t)((esi + 0x1c)) = (uint32_t)(arg2);
    *(uint32_t *)(uintptr_t)((esi + 0x20)) = (uint32_t)(arg3);
    if ((((eax) & (4)) == 0)) goto L_008839AC;
    eax = (eax - 1);
    eax = arg1;
    if ((*(uint32_t *)(uintptr_t)(arg1) != 0)) goto L_008839AC;
    ecx = arg0;
    if ((((arg0) & (4)) == 0)) goto L_0088398A;
    eax = *(uint32_t *)(uintptr_t)(arg0);
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(arg0))))((uintptr_t)(1));
    eax = arg1;
L_0088398A: ;
    arg0 = 0;
    if ((eax != 0)) goto L_008839AC;
    if ((*(uint32_t *)(uintptr_t)((eax + 0x4)) != 0)) goto L_008839AC;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(eax));
L_008839AC: ;
    eax = esi;
    return esi;
}
// @lift 008839C0
// @this esi
// @class SpriteAnimeDrawerRefPlayer
// @branches 1
// @indirect 0
// @delegated 0x14,0x1C,0x20 (offsets reached in the lift but named only through a secondary pointer)
uint32_t SpriteAnimeDrawerRefPlayer__dtor_delete_00A1452C(uint32_t self, uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ecx = 0;
    uint32_t esi = self;
    uint32_t seh_esi;
    uint32_t t2;
    seh_esi = esi;
    esi = ecx;
    t2 = SpriteAnimeDrawerRefPlayer__helper_00882F00();
    if ((((((t2) & 0xFFu)) & (1)) == 0)) goto L_008839E3;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x1c));
    ecx = arg0;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x20));
    SpriteAnimeDrawerRefPlayer__helper_0088A7A0(*(uint32_t *)(uintptr_t)((ecx + 0x14)), arg0, *(uint32_t *)(uintptr_t)((ecx + 0x1c)));
L_008839E3: ;
    esi = seh_esi;
    return eax;
}
// @lift 008839F0
// @class SpriteAnimeDrawerRefPlayer
// @branches 1
// @indirect 1
uint32_t SpriteAnimeDrawerRefPlayer__dtor_00A1452C(uint32_t arg0)
{
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_ecx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t local_16;
    // SEH: previous exception registration (fs:[0])
    seh_ecx = ecx;
    seh_esi = esi;
    seh_edi = edi;
    // unhandled: _r_eax = flags_logicz(c, _r_eax ^ _r_ebp, 4)
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    edi = ecx;
    esi = (ecx + 0x14);
    crt_refcount_release_small(*(uint32_t *)&g_A57ABC);
    ecx = ((uint32_t)&g_A143B8);
    if (((((arg0 & ((1) & 0xFFu))) & (1)) == 0)) goto L_00883A49;
    *(uint32_t *)&g_EAF02C = (*(uint32_t *)&g_EAF02C - 1);
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(ecx));
L_00883A49: ;
    ecx = local_16;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    ecx = seh_edi;
    edi = seh_esi;
    esi = seh_ecx;
    return edi;
}
// @lift 0088A7A0
// @class SpriteAnimeDrawerRefPlayer
// @branches 5
// @indirect 2
uint32_t SpriteAnimeDrawerRefPlayer__helper_0088A7A0(uint32_t arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    int _ft0;
    double _fp0 = 0;
    double st[8] = {};
    int fpu_top = 0;
    seh_ebx = ebx;
    ebx = arg0;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10))) == 0)) goto L_0088A7EF;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x40))) == 0)) goto L_0088A7EF;
    seh_esi = esi;
    esi = arg2;
    esi = (arg2 + eax);
    seh_edi = edi;
    edi = (arg2 + eax);
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_edi)*(int32_t)(0x2Cu); _r_edi = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
L_0088A7C0: ;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x14))) + 0x4)));
    edi = (edi - 0x2c);
    ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x14))) + 0x4)))))();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    _fp0 = _fp0;
    esi = (esi - 0x1);
    fpu_top = (_ft0 + 1) & 7;
    if ((((int32_t)((esi) - 1) < 0))) goto L_0088A7E8;
    eax = *(uint32_t *)(uintptr_t)((ebx + 0x20));
    eax = (*(uint32_t *)(uintptr_t)((ebx + 0x20)) + (edi - 0x2c));
    if ((((*(uint32_t *)(uintptr_t)((ebx + 0x20))) + ((edi - 0x2c))) == 0)) goto L_0088A7E8;
    eax = arg1;
    ((GuestFn2)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(ebx) + 0x28)))))((uintptr_t)(arg1), (uintptr_t)((*(uint32_t *)(uintptr_t)((ebx + 0x20)) + (edi - 0x2c))));
L_0088A7E8: ;
    if ((esi != arg2)) goto L_0088A7C0;
    edi = seh_edi;
    esi = seh_esi;
L_0088A7EF: ;
    ebx = seh_ebx;
    return eax;
}
}
