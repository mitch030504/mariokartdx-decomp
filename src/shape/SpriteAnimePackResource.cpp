// SpriteAnimePackResource.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/SpriteAnimePackResource.h"
namespace mkdx {
// @lift 00883AE0
// @this esi
// @class SpriteAnimePackResource
// @branches 34
// @indirect 12
// @delegated 0x8,0xC (offsets reached in the lift but named only through a secondary pointer)
// @extra 0x98,0x9C,0xB4,0x15C,0x160,0x164,0x168,0x16C (members reached through another base register or lea)
uint32_t SpriteAnimePackResource__vtable_init_00883AE0(uint32_t self, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t edx = 0;
    uint32_t esi = self;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_seh_prev;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t t115;
    uint32_t t163;
    uint32_t t47;
    uint32_t t97;
    uint32_t local_16;
    uint32_t local_20;
    uint32_t local_28;
    uint32_t local_32;
    uint32_t local_40;
    uint32_t local_52;
    // SEH: previous exception registration (fs:[0])
    seh_seh_prev = seh_prev;
    seh_ebx = ebx;
    seh_esi = esi;
    eax = *(uint32_t *)&g_A57ABC;
    // unhandled: _r_eax = nf_logic(_r_eax ^ _r_ebp, 4);
    eax = ((uint32_t)&local_16);
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    esi = arg0;
    ebx = 4;
    *(uint32_t *)(uintptr_t)(arg0) = (uint32_t)(4);
    eax = arg2;
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x8))) = (uint32_t)(arg2);
    eax = arg3;
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) = (uint32_t)(arg3);
    if ((arg3 == 4)) goto L_00883B24;
    *(uint32_t *)(uintptr_t)(arg3) = (uint32_t)(*(uint32_t *)(uintptr_t)(arg3));
L_00883B24: ;
    ((SpriteAnimePackResource *)(esi))->field_10 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_14 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_18 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_20 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_24 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_3C = 0xf;
    ((SpriteAnimePackResource *)(esi))->field_38 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_28 = ((ebx) & 0xFFu);
    ((SpriteAnimePackResource *)(esi))->field_44 = ((ebx) & 0xFFu);
    ((SpriteAnimePackResource *)(esi))->field_58 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_1C = ((uint32_t)&g_A14C70);
    ((SpriteAnimePackResource *)(esi))->field_5C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_60 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_64 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_68 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_6C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_70 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_74 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_78 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_7C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_84 = ebx;
    t47 = crt_operator_new(0x28, *(uint32_t *)&g_A57ABC);
    if ((t47 == ebx)) goto L_00883EE6;
    ((SpriteAnimePackResource *)(esi))->field_80 = t47;
    // unhandled store at t47: t47
    eax = ((SpriteAnimePackResource *)(esi))->field_80;
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((SpriteAnimePackResource *)(esi))->field_80) + 0x4))) = (uint32_t)(((SpriteAnimePackResource *)(esi))->field_80);
    ((SpriteAnimePackResource *)(esi))->field_90 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_94 = ebx;
    eax = ((SpriteAnimePackResource *)(esi))->field_98;
    edi = arg1;
    object_assign_00888720(((SpriteAnimePackResource *)(esi))->field_98);
    eax = ((SpriteAnimePackResource *)(esi))->field_9C;
    SpriteAnimePackResource__helper_0088EBB0(((SpriteAnimePackResource *)(esi))->field_9C);
    ((SpriteAnimePackResource *)(esi))->field_CC = ebx;
    ((SpriteAnimePackResource *)(esi))->field_D0 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_D4 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_D8 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_DC = ebx;
    ((SpriteAnimePackResource *)(esi))->field_E0 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_E4 = 0;
    eax = 0xf;
    ((SpriteAnimePackResource *)(esi))->field_FC = 0xf;
    ((SpriteAnimePackResource *)(esi))->field_F8 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_E8 = ((ebx) & 0xFFu);
    ((SpriteAnimePackResource *)(esi))->field_118 = 0xf;
    ((SpriteAnimePackResource *)(esi))->field_114 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_104 = ((ebx) & 0xFFu);
    ((SpriteAnimePackResource *)(esi))->field_120 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_124 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_128 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_12C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_130 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_134 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_138 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_13C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_140 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_144 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_14C = ebx;
    ((SpriteAnimePackResource *)(esi))->field_150 = ((ebx) & 0xFFu);
    ((SpriteAnimePackResource *)(esi))->field_154 = 0xa;
    ((SpriteAnimePackResource *)(esi))->field_158 = ebx;
    edi = ((SpriteAnimePackResource *)(esi))->field_15C;
    ((SpriteAnimePackResource *)(esi))->field_15C = ebx;
    t97 = crt_operator_new(8);
    if ((t97 == ebx)) goto L_00883EC1;
    ((SpriteAnimePackResource *)(esi))->field_15C = t97;
    *(uint32_t *)(uintptr_t)((t97 + 4)) = (uint32_t)(ebx);
    // unhandled store at t97: 0
    eax = ((SpriteAnimePackResource *)(esi))->field_15C;
    *(uint32_t *)(uintptr_t)(((SpriteAnimePackResource *)(esi))->field_15C) = (uint32_t)(((SpriteAnimePackResource *)(esi))->field_15C);
    ((SpriteAnimePackResource *)(esi))->field_160 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_164 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_168 = ebx;
    ((SpriteAnimePackResource *)(esi))->field_16C = ebx;
    edi = ((SpriteAnimePackResource *)(esi))->field_9C;
    SpriteAnimePackResource__helper_0088EF30();
    eax = ((SpriteAnimePackResource *)(esi))->field_98;
    ((SpriteAnimePackResource *)(esi))->field_A0 = ((SpriteAnimePackResource *)(esi))->field_98;
    t115 = crt_operator_new(8);
    if ((t115 == ebx)) goto L_00883CDC;
    // unhandled store at t115: ((uint32_t)&g_A14C2C)
    *(uint32_t *)(uintptr_t)((t115 + 4)) = (uint32_t)(ebx);
    goto L_00883CDE;
L_00883CDC: ;
    eax = 0;
L_00883CDE: ;
    edi = ((SpriteAnimePackResource *)(esi))->field_CC;
    crt_new_8byte_block();
    edi = ((SpriteAnimePackResource *)(esi))->field_D0;
    local_32 = ((SpriteAnimePackResource *)(esi))->field_CC;
    local_28 = ((SpriteAnimePackResource *)(esi))->field_D0;
    if ((((SpriteAnimePackResource *)(esi))->field_D0 == ebx)) goto L_00883D01;
    *(uint32_t *)(uintptr_t)(((SpriteAnimePackResource *)(esi))->field_D0) = (uint32_t)(*(uint32_t *)(uintptr_t)(((SpriteAnimePackResource *)(esi))->field_D0));
L_00883D01: ;
    edx = ((uint32_t)&arg1);
    arg1 = 2;
    SpriteAnimePackResource__helper_0088F080();
    if ((edi == ebx)) goto L_00883D20;
    edi = ((uint32_t)((uint8_t *)(edi) + 0x1));
L_00883D20: ;
    edx = local_32;
    eax = local_32;
    edx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4)));
    arg1 = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4)));
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4))) = (uint32_t)(edi);
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4))) == ebx)) goto L_00883D60;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4)))) = (uint32_t)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4)))));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_32) + 0x4))) != ebx)) goto L_00883D60;
    if ((eax == ebx)) goto L_00883D47;
    edx = *(uint32_t *)(uintptr_t)(eax);
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(eax));
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(eax))))((uintptr_t)(1));
    edx = arg1;
L_00883D47: ;
    if ((edx != ebx)) goto L_00883D60;
    if ((*(uint32_t *)(uintptr_t)((edx + 0x4)) != ebx)) goto L_00883D60;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(edx));
L_00883D60: ;
    t163 = crt_operator_new(4);
    if ((t163 == ebx)) goto L_00883D76;
    // unhandled store at t163: ((uint32_t)&g_A143C4)
    goto L_00883D78;
L_00883D76: ;
    eax = 0;
L_00883D78: ;
    edi = ((SpriteAnimePackResource *)(esi))->field_DC;
    crt_new_8byte_block();
    edi = ((SpriteAnimePackResource *)(esi))->field_E0;
    eax = ((SpriteAnimePackResource *)(esi))->field_DC;
    local_40 = ((SpriteAnimePackResource *)(esi))->field_DC;
    if ((((SpriteAnimePackResource *)(esi))->field_E0 == ebx)) goto L_00883D98;
    *(uint32_t *)(uintptr_t)(((SpriteAnimePackResource *)(esi))->field_E0) = (uint32_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((SpriteAnimePackResource *)(esi))->field_E0)) + 0x1)));
L_00883D98: ;
    local_32 = eax;
    eax = local_28;
    arg1 = local_28;
    local_28 = edi;
    if ((local_28 == ebx)) goto L_00883DD7;
    *(uint32_t *)(uintptr_t)(local_28) = (uint32_t)(*(uint32_t *)(uintptr_t)(local_28));
    if ((local_28 != ebx)) goto L_00883DD7;
    if ((local_32 == ebx)) goto L_00883DBE;
    eax = *(uint32_t *)(uintptr_t)(local_32);
    edx = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(local_32));
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(local_32))))((uintptr_t)(1));
    eax = arg1;
L_00883DBE: ;
    if ((eax != ebx)) goto L_00883DD7;
    if ((*(uint32_t *)(uintptr_t)((eax + 0x4)) != ebx)) goto L_00883DD7;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(eax));
L_00883DD7: ;
    edx = ((uint32_t)&arg1);
    arg1 = 4;
    SpriteAnimePackResource__helper_0088F080();
    if ((edi == ebx)) goto L_00883DF2;
    edi = ((uint32_t)((uint8_t *)(edi) + 0x1));
L_00883DF2: ;
    edx = local_40;
    eax = local_40;
    edx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4)));
    arg1 = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4)));
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4))) = (uint32_t)(edi);
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4))) == ebx)) goto L_00883E32;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4)))) = (uint32_t)((*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4)))) - 1));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(local_40) + 0x4))) != ebx)) goto L_00883E32;
    if ((eax == ebx)) goto L_00883E19;
    edx = *(uint32_t *)(uintptr_t)(eax);
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(eax));
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(eax))))((uintptr_t)(1));
    edx = arg1;
L_00883E19: ;
    if ((edx != ebx)) goto L_00883E32;
    if ((*(uint32_t *)(uintptr_t)((edx + 0x4)) != ebx)) goto L_00883E32;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(edx));
L_00883E32: ;
    if ((edi == ebx)) goto L_00883E66;
    edi = (edi - 1);
    if ((edi != ebx)) goto L_00883E66;
    if ((local_40 == ebx)) goto L_00883E4D;
    edx = *(uint32_t *)(uintptr_t)(local_40);
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(local_40));
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(local_40))))((uintptr_t)(1));
L_00883E4D: ;
    if ((edi != ebx)) goto L_00883E66;
    if ((*(uint32_t *)(uintptr_t)((edi + 0x4)) != ebx)) goto L_00883E66;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(edi));
L_00883E66: ;
    eax = arg3;
    if ((arg3 == ebx)) goto L_00883EAB;
    *(uint32_t *)(uintptr_t)(arg3) = (uint32_t)((*(uint32_t *)(uintptr_t)(arg3) - 1));
    eax = arg3;
    if ((*(uint32_t *)(uintptr_t)(arg3) != ebx)) goto L_00883EAB;
    if ((arg2 == ebx)) goto L_00883E8F;
    edx = *(uint32_t *)(uintptr_t)(arg2);
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(arg2));
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(arg2))))((uintptr_t)(1));
    eax = arg3;
L_00883E8F: ;
    arg2 = ebx;
    if ((eax != ebx)) goto L_00883EAB;
    if ((*(uint32_t *)(uintptr_t)((eax + 0x4)) != ebx)) goto L_00883EAB;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(eax));
L_00883EAB: ;
    eax = esi;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    edi = seh_esi;
    esi = seh_ebx;
    ebx = seh_seh_prev;
    return esi;
L_00883EC1: ;
    local_20 = ebx;
    ((GuestFn3)(*(uint32_t *)&g_9434B8))((uintptr_t)(((uint32_t)&local_20)), (uintptr_t)(((uint32_t)&g_90A078)), (uintptr_t)(0xffffffff));
    edx = ((uint32_t)&local_52);
    local_52 = ((uint32_t)&g_9446C4);
    crt_throw_exception_thunk(((uint32_t)&local_52), ((uint32_t)&g_A32608));
L_00883EE6: ;
    eax = ((uint32_t)&local_20);
    local_20 = ebx;
    ((GuestFn1)(*(uint32_t *)&g_9434B8))((uintptr_t)(((uint32_t)&local_20)));
    local_52 = ((uint32_t)&g_9446C4);
    crt_throw_exception_thunk(((uint32_t)&local_52), ((uint32_t)&g_A32608));
}
// @lift 0088EBB0
// @this edi
// @class SpriteAnimePackResource
// @branches 0
// @indirect 0
// @delegated 0x4,0x8,0xC,0x14,0x1C,0x20,0x28,0x2C (offsets reached in the lift but named only through a secondary pointer)
uint32_t SpriteAnimePackResource__helper_0088EBB0(uint32_t self, uint32_t arg0)
{
    uint32_t esi = 0;
    uint32_t edi = self;
    uint32_t seh_prev;
    uint32_t seh_seh_prev;
    uint32_t seh_esi;
    uint32_t t22;
    uint32_t local_16;
    (void)edi;
    // SEH: previous exception registration (fs:[0])
    seh_seh_prev = seh_prev;
    seh_esi = esi;
    // unhandled: _r_eax = nf_logic(_r_eax ^ _r_ebp, 4);
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    edi = arg0;
    esi = 0;
    *(uint32_t *)(uintptr_t)(arg0) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x4))) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x8))) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x20))) = (uint32_t)(0);
    t22 = crt_bad_alloc__vtable_init_004291B0(*(uint32_t *)&g_A57ABC);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))) = (uint32_t)(t22);
    // unhandled store at t22: t22
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c)))) + 0x4))) = (uint32_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))));
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c)))) + 0x8))) = (uint32_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))));
    *(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c)))) + 0x18))) = (uint8_t)(1);
    *(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c)))) + 0x19))) = (uint8_t)(1);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x28))) = (uint32_t)(((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))) | 0xffffffff) | 4));
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x2c))) = (uint32_t)(((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))) | 0xffffffff) | 4));
    std_array_shared_realloc_0088ECC0();
    SpriteAnimePackResource__helper_0088EF30();
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x4))) = (uint32_t)(0);
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    edi = seh_esi;
    esi = seh_seh_prev;
    return arg0;
}
// @lift 0088EF30
// @this eax
// @class SpriteAnimePackResource
// @branches 12
// @indirect 1
// @delegated 0x29 (offsets reached in the lift but named only through a secondary pointer)
uint32_t SpriteAnimePackResource__helper_0088EF30(uint32_t self)
{
    uint32_t eax = self;
    uint32_t ebx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    eax = edi;
    seh_ebx = ebx;
    ebx = 4;
    seh_esi = esi;
    if ((edi == 4)) goto L_0088EF3F;
    eax = *(uint32_t *)(uintptr_t)(edi);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(edi)) + 0x8))) = (uint32_t)(4);
L_0088EF3F: ;
    eax = *(uint32_t *)(uintptr_t)((edi + 0x4));
    if ((*(uint32_t *)(uintptr_t)((edi + 0x4)) == ebx)) goto L_0088EF58;
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x4)));
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x4)))) + 0x4))) = (uint32_t)(ebx);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x4)))) + 0x8))) = (uint32_t)(ebx);
    *(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x4)))) + 0x29))) = (uint8_t)(1);
    *(uint32_t *)(uintptr_t)((edi + 0x8)) = (uint32_t)(ebx);
    *(uint32_t *)(uintptr_t)((edi + 0xc)) = (uint32_t)(ebx);
L_0088EF58: ;
    eax = *(uint32_t *)(uintptr_t)((edi + 0x1c));
    esi = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x1c)));
    if ((*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((edi + 0x1c))) == *(uint32_t *)(uintptr_t)((edi + 0x1c)))) goto L_0088EFAE;
L_0088EF61: ;
    if ((*(uint32_t *)(uintptr_t)((esi + 0x10)) == ebx)) goto L_0088EF6F;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((esi + 0x10)))) + 0x8)));
    ((GuestFn0)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((esi + 0x10)))) + 0x8)))))();
L_0088EF6F: ;
    if ((*(uint8_t *)(uintptr_t)((esi + 0x19)) != ((ebx) & 0xFFu))) goto L_0088EFA9;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x8));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x8))) + 0x19))) != ((ebx) & 0xFFu))) goto L_0088EF90;
    esi = *(uint32_t *)(uintptr_t)((esi + 0x8));
    eax = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((esi + 0x8)));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)((esi + 0x8)))) + 0x19))) != ((ebx) & 0xFFu))) goto L_0088EFA9;
L_0088EF85: ;
    esi = eax;
    eax = *((uint32_t *)(eax));
    if ((((SpriteAnimePackResource *)(eax))->field_19 == ((ebx) & 0xFFu))) goto L_0088EF85;
    goto L_0088EFA9;
L_0088EF90: ;
    eax = *(uint32_t *)(uintptr_t)((esi + 0x4));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x4))) + 0x19))) != ((ebx) & 0xFFu))) goto L_0088EFA7;
L_0088EF98: ;
    if ((esi != ((SpriteAnimePackResource *)(eax))->field_08)) goto L_0088EFA7;
    esi = eax;
    eax = ((SpriteAnimePackResource *)(eax))->field_04;
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(((SpriteAnimePackResource *)(eax))->field_04) + 0x19))) == ((ebx) & 0xFFu))) goto L_0088EF98;
L_0088EFA7: ;
    esi = eax;
L_0088EFA9: ;
    if ((esi != *(uint32_t *)(uintptr_t)((edi + 0x1c)))) goto L_0088EF61;
L_0088EFAE: ;
    esi = seh_esi;
    ebx = seh_ebx;
    return eax;
}
// @lift 0088F080
// @class SpriteAnimePackResource
// @branches 5
// @indirect 0
uint32_t SpriteAnimePackResource__helper_0088F080()
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t edx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_seh_prev;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t _p5;
    uint32_t local_16;
    uint32_t local_20;
    uint32_t local_28;
    uint32_t local_36;
    uint32_t local_40;
    // SEH: previous exception registration (fs:[0])
    seh_seh_prev = seh_prev;
    seh_ebx = ebx;
    seh_esi = esi;
    seh_edi = edi;
    eax = *(uint32_t *)&g_A57ABC;
    // unhandled: _r_eax = nf_logic(_r_eax ^ _r_ebp, 4);
    eax = ((uint32_t)&local_16);
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    esi = ecx;
    ecx = *(uint32_t *)(uintptr_t)((ecx + 0x4));
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x4))) + 0x4)));
    ebx = *(uint32_t *)(uintptr_t)((ecx + 0x4));
    if ((*(uint8_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x4))) + 0x4)))) + 0x19))) != 0)) goto L_0088F0D4;
    ecx = edx;
    ebx = *(uint32_t *)(uintptr_t)((ecx + 0x4));
L_0088F0C0: ;
    eax = *(uint32_t *)(uintptr_t)((eax + 0x8));
    goto L_0088F0CE;
L_0088F0CA: ;
    ebx = eax;
L_0088F0CE: ;
    if ((*(uint8_t *)(uintptr_t)((eax + 0x19)) == 0)) goto L_0088F0C0;
L_0088F0D4: ;
    if ((ebx == *(uint32_t *)(uintptr_t)((esi + 0x4)))) goto L_0088F0E0;
    eax = edx;
    if (((int32_t)(edx) >= (int32_t)(*(uint32_t *)(uintptr_t)((ebx + 0xc))))) goto L_0088F13F;
L_0088F0E0: ;
    eax = 0;
    local_28 = 0;
    ecx = edx;
    local_40 = edx;
    local_36 = 0;
    edi = ((uint32_t)&local_40);
    alias_of_bad_alloc__vtable_init_004291B0_0088FB10(*(uint32_t *)&g_A57ABC);
    _p5 = esi;
    esi = ((uint32_t)&local_20);
    stl_map_insert_0088F740(_p5, ebx);
    edi = local_20;
    esi = ((uint32_t)&local_36);
    crt_refcount_release_small();
    esi = ((uint32_t)&local_28);
    crt_refcount_release_small();
    eax = ((uint32_t)((uint8_t *)(local_20) + 0x10));
    ecx = local_16;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    ecx = seh_edi;
    edi = seh_esi;
    esi = seh_ebx;
    ebx = seh_seh_prev;
    return ((uint32_t)((uint8_t *)(local_20) + 0x10));
L_0088F13F: ;
    eax = (ebx + 0x10);
    ecx = local_16;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    ecx = ((uint32_t)&g_8F7B50);
    edi = 0xffffffff;
    return (ebx + 0x10);
}
// @lift 00891E90
// @this ecx
// @class SpriteAnimePackResource
// @branches 4
// @indirect 0
// @extra 0x2C (members reached through another base register or lea)
uint32_t SpriteAnimePackResource__helper_00891E90(uint32_t self)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = self;
    uint32_t edx = 0;
    uint32_t esi = 0;
    uint32_t seh_esi;
    uint32_t seh_ebx;
    edx = ecx;
    seh_esi = esi;
    eax = ((SpriteAnimePackResource *)(ecx))->field_2C;
    if (((uint32_t)(((SpriteAnimePackResource *)(ecx))->field_1C) <= (uint32_t)(0))) goto L_00891EA8;
    ((SpriteAnimePackResource *)(ecx))->field_1C = ((SpriteAnimePackResource *)(ecx))->field_2C;
    esi = ((SpriteAnimePackResource *)(ecx))->field_20;
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_esi)*(int32_t)(rd32((_r_ecx + 0x0000001Cu))); _r_esi = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    eax = (((SpriteAnimePackResource *)(ecx))->field_2C + ((SpriteAnimePackResource *)(ecx))->field_20);
L_00891EA8: ;
    *(uint32_t *)(uintptr_t)((edx + 0xc)) = (uint32_t)(eax);
    esi = ((SpriteAnimePackResource *)(ecx))->field_14;
    eax = (eax + (((SpriteAnimePackResource *)(ecx))->field_14 * 8));
    goto L_00891EC0;
L_00891EB9: ;
    *(uint32_t *)(uintptr_t)((edx + 0xc)) = (uint32_t)(0);
L_00891EC0: ;
    *(uint32_t *)(uintptr_t)((edx + 0x10)) = (uint32_t)(eax);
    esi = ((SpriteAnimePackResource *)(ecx))->field_18;
    seh_ebx = ebx;
    ebx = (((SpriteAnimePackResource *)(ecx))->field_18 * 8);
    ebx = ((((SpriteAnimePackResource *)(ecx))->field_18 * 8) - ((SpriteAnimePackResource *)(ecx))->field_18);
    eax = (eax + (((((SpriteAnimePackResource *)(ecx))->field_18 * 8) - ((SpriteAnimePackResource *)(ecx))->field_18) * 8));
    ebx = seh_ebx;
    goto L_00891EE3;
L_00891EDC: ;
    *(uint32_t *)(uintptr_t)((edx + 0x10)) = (uint32_t)(0);
L_00891EE3: ;
    if (((uint32_t)(((SpriteAnimePackResource *)(ecx))->field_24) <= (uint32_t)(0))) goto L_00891EF8;
    *(uint32_t *)(uintptr_t)((edx + 0x14)) = (uint32_t)(eax);
    esi = ((SpriteAnimePackResource *)(ecx))->field_24;
    eax = (eax + (((SpriteAnimePackResource *)(ecx))->field_24 * 8));
    *(uint32_t *)(uintptr_t)((edx + 0x18)) = (uint32_t)((eax + (((SpriteAnimePackResource *)(ecx))->field_24 * 8)));
    eax = ((eax + (((SpriteAnimePackResource *)(ecx))->field_24 * 8)) + ((SpriteAnimePackResource *)(ecx))->field_28);
L_00891EF8: ;
    *(uint32_t *)(uintptr_t)((edx + 0x8)) = (uint32_t)(eax);
    ecx = *((uint32_t *)(ecx));
    eax = (eax + (*((uint32_t *)(ecx)) * 8));
    *(uint32_t *)(uintptr_t)((edx + 0x4)) = (uint32_t)((eax + (*((uint32_t *)(ecx)) * 8)));
    esi = seh_esi;
    return (eax + (*((uint32_t *)(ecx)) * 8));
}
// @lift 00891F60
// @class SpriteAnimePackResource
// @branches 1
// @indirect 1
uint32_t SpriteAnimePackResource__dtor_00A14C70(uint32_t arg0)
{
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t seh_ecx;
    esi = ecx;
    seh_ecx = ecx;
    PackageResource__vtable_init_00883F10();
    if (((((arg0 & ((1) & 0xFFu))) & (1)) == 0)) goto L_00891F86;
    *(uint32_t *)&g_EAF02C = (*(uint32_t *)&g_EAF02C - 1);
    seh_ecx = ecx;
    ((GuestFn0)(*(uint32_t *)&g_943480))();
L_00891F86: ;
    esi = seh_ecx;
    return esi;
}
// @lift 00891F90
// @class SpriteAnimePackResource
// @branches 3
// @indirect 1
uint32_t SpriteAnimePackResource__vslot6_00A14C70(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_ecx;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    bool of = false;
    uint32_t t30;
    uint32_t t63;
    uint32_t local_16;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    // SEH: previous exception registration (fs:[0])
    seh_ecx = ecx;
    seh_ebx = ebx;
    seh_esi = esi;
    seh_edi = edi;
    eax = *(uint32_t *)&g_A57ABC;
    // unhandled: _r_eax = nf_logic(_r_eax ^ _r_ebp, 4);
    eax = ((uint32_t)&local_16);
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    ebx = ecx;
    if ((*(uint32_t *)(uintptr_t)((ecx + 0x40)) != 0)) goto L_00892048;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x2c));
    esi = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)));
    ecx = 4;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)));
    // unhandled: { uint64_t _p=(uint64_t)_r_eax*(uint32_t)(_r_edx); _r_eax=(uint32_t)_p; _r_edx=(uint32_t)(_p>>32); c->cf=c->of=(_r_edx!=0); }
    ecx = (0 - ((4 & 0xFFFFFF00u) | ((of ? 1 : 0) & 0xFFu)));
    ecx = (((0 - ((4 & 0xFFFFFF00u) | ((of ? 1 : 0) & 0xFFu))) | *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)))) | 4);
    eax = 4;
    ecx = ((uint32_t)((uint8_t *)((((0 - ((4 & 0xFFFFFF00u) | ((of ? 1 : 0) & 0xFFu))) | *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)))) | 4)) + 0x4));
    // unhandled SET8L(eax, ((c->cf) ? 1 : 0))
    eax = 0xfffffffc;
    eax = (0xfffffffc | ((uint32_t)((uint8_t *)((((0 - ((4 & 0xFFFFFF00u) | ((of ? 1 : 0) & 0xFFu))) | *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)))) | 4)) + 0x4)));
    t30 = crt_operator_new((0xfffffffc | ((uint32_t)((uint8_t *)((((0 - ((4 & 0xFFFFFF00u) | ((of ? 1 : 0) & 0xFFu))) | *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)))) | 4)) + 0x4))), *(uint32_t *)&g_A57ABC);
    edi = 4;
    if ((t30 == 4)) goto L_00892013;
    edi = (t30 + 4);
    // unhandled store at t30: *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4)))
    crt_ArrayConstruct((t30 + 4), 0x20, *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ecx + 0x2c))) + 0x4))), ((uint32_t)&g_88B8F0), ((uint32_t)&g_625D90));
L_00892013: ;
    eax = *(uint32_t *)(uintptr_t)((ebx + 0x40));
    *(uint32_t *)(uintptr_t)((ebx + 0x40)) = (uint32_t)(edi);
    if ((((*(uint32_t *)(uintptr_t)((ebx + 0x40))) & (4)) == 0)) goto L_00892048;
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x40))) + 0xfffffffc)));
    esi = ((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x40))) + 0xfffffffc));
    crt_ArrayUnwind(*(uint32_t *)(uintptr_t)((ebx + 0x40)), 0x20, *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x40))) + 0xfffffffc))), ((uint32_t)&g_625D90));
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((ebx + 0x40))) + 0xfffffffc))));
L_00892048: ;
    ecx = arg3;
    t63 = SpriteAnimePackResource__helper_00891E90();
    ecx = local_16;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    ecx = seh_edi;
    edi = seh_esi;
    esi = seh_ebx;
    ebx = seh_ecx;
    return ((t63 & 0xFFFFFF00u) | (1 & 0xFFu));
}
}
