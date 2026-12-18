// clFlashFont.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/clFlashFont.h"
namespace mkdx {
// @lift 007C3560
// @this esi
// @class clFlashFont
// @branches 8
// @indirect 0
// @delegated 0x80,0x90 (offsets reached in the lift but named only through a secondary pointer)
uint32_t clFlashFont__dtor_00A03C94(uint32_t self)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = self;
    uint32_t edi = 0;
    uint32_t seh_esi;
    uint32_t seh_ebx;
    uint32_t seh_edi;
    double _fp0 = 0;
    double _fp1 = 0;
    double _fp2 = 0;
    double _fp3 = 0;
    uint32_t t41;
    uint32_t local_8;
    uint32_t local_12;
    seh_esi = esi;
    esi = ecx;
    if ((*(uint8_t *)(uintptr_t)((ecx + 0x80)) == 0)) goto L_007C364C;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x90));
    if ((((*(uint32_t *)(uintptr_t)((ecx + 0x90))) & (4)) == 0)) goto L_007C364C;
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x90)));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x90)))) + 0x38))) == 0)) goto L_007C364C;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x98));
    if ((((*(uint32_t *)(uintptr_t)((ecx + 0x98))) & (4)) == 0)) goto L_007C364C;
    ecx = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x98)));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x98)))) + 0x40))) == 0)) goto L_007C364C;
    if ((*(uint8_t *)(uintptr_t)((ecx + 0x8c)) != 0)) goto L_007C3622;
    seh_ebx = ebx;
    seh_edi = edi;
    edi = *(uint32_t *)(uintptr_t)((ecx + 0x14));
    clHudEffectMikeMessage__update(*(uint32_t *)(uintptr_t)((ecx + 0x14)), 0x11);
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x14))) + 0xd4)));
    if ((((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x14))) + 0xd4)))) & (4)) == 0)) goto L_007C35E6;
    eax = ((uint32_t)&local_8);
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x90)));
    bad_alloc__vtable_init_008905C0(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((ecx + 0x90)))) + 0x2c))), ((uint32_t)&local_8), (ecx + 0x94));
L_007C35E6: ;
    eax = ((clFlashFont *)(esi))->field_98;
    edi = *(uint32_t *)(uintptr_t)((edi + 0xd4));
    ecx = *(uint32_t *)(uintptr_t)(((clFlashFont *)(esi))->field_98);
    ebx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((clFlashFont *)(esi))->field_98)) + 0x2c)));
    if ((((*(uint32_t *)(uintptr_t)((edi + 0xd4))) & (4)) == 0)) goto L_007C3619;
    eax = local_8;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edi + 0xd4))) + 0x4)));
    eax = ((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edi + 0xd4))) + 0x4))) + ((local_8 + (local_8 * 2)) * 8))) + 0x8));
    local_12 = 0xe6d061d;
    t41 = stl_std_map_get_or_insert();
    // unhandled store at t41: *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((clFlashFont *)(esi))->field_98)) + 0x2c)))
L_007C3619: ;
    edi = seh_edi;
    ((clFlashFont *)(esi))->field_8C = 1;
    ebx = seh_ebx;
L_007C3622: ;
    _fp0 = ((clFlashFont *)(esi))->field_29C;
    ecx = ((clFlashFont *)(esi))->field_14;
    local_12 = _fp0;
    _fp1 = ((clFlashFont *)(esi))->field_2A0;
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clFlashFont *)(esi))->field_14) + 0x7c))));
    local_8 = _fp1;
    *(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clFlashFont *)(esi))->field_14) + 0x7c))))) + 0x3d))) = (uint8_t)(0);
    _fp2 = local_12;
    *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clFlashFont *)(esi))->field_14) + 0x7c))))) + 0x14))) = _fp2;
    _fp3 = local_8;
    *(float *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((clFlashFont *)(esi))->field_14) + 0x7c))))) + 0x18))) = _fp3;
L_007C364C: ;
    esi = seh_esi;
    return eax;
}
// @lift 007C3660
// @this ecx
// @class clFlashFont
// @branches 6
// @indirect 0
uint32_t clFlashFont__vslot2_00A03C94(uint32_t self)
{
    uint32_t ecx = self;
    if ((((clFlashFont *)(ecx))->field_80 == 0)) goto L_007C369C;
    if ((((((clFlashFont *)(ecx))->field_90) & (4)) == 0)) goto L_007C369C;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((clFlashFont *)(ecx))->field_90)) + 0x38))) == 0)) goto L_007C369C;
    if ((((((clFlashFont *)(ecx))->field_98) & (4)) == 0)) goto L_007C369C;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((clFlashFont *)(ecx))->field_98)) + 0x40))) == 0)) goto L_007C369C;
    if ((((clFlashFont *)(ecx))->field_8C == 0)) goto L_007C369C;
    return 1;
L_007C369C: ;
    return 0;
}
}
