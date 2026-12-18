// SpriteAnimeDrawerMaskSet.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/SpriteAnimeDrawerMaskSet.h"
namespace mkdx {
// @lift 00884E00
// @class SpriteAnimeDrawerMaskSet
// @branches 13
// @indirect 2
uint32_t SpriteAnimeDrawerMaskSet__vtable_init_00884E00(uint32_t arg0, uint32_t arg1)
{
    uint32_t eax = 0;
    uint32_t ebx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_seh_prev;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t t40;
    uint32_t t70;
    uint32_t local_16;
    uint32_t local_20;
    uint32_t local_24;
    uint32_t local_28;
    uint32_t local_36;
    uint32_t local_76;
    // SEH: previous exception registration (fs:[0])
    seh_seh_prev = seh_prev;
    seh_ebx = ebx;
    seh_esi = esi;
    eax = *(uint32_t *)&g_A57ABC;
    // unhandled: _r_eax = flags_logicz(c, _r_eax ^ _r_ebp, 4)
    eax = ((uint32_t)&local_16);
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    esi = arg1;
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)));
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38)));
    edi = (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4));
    eax = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)));
    eax = *(uint32_t *)(uintptr_t)(arg0);
    ebx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8))) + 0xc)));
    eax = (*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8));
    eax = 4;
    local_36 = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8))) + 0x8)));
    if ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8))) + 0xc))) == 4)) goto L_00884E65;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8))) + 0xc)))) = (uint32_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4))) * 8) - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)))) + 0x38))) + (((arg1 << 4) + arg1) * 4))) + 0x4)))) * 8))) + 0xc))))) + 0x1)));
L_00884E65: ;
    if ((*(uint32_t *)(uintptr_t)((edi + 0x1c)) == 4)) goto L_00884EC2;
    if (((uint32_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((edi + 0x1c))) + 0xfffffffb))) > (uint32_t)(2))) goto L_00884F28;
    t40 = crt_operator_new(0x18, *(uint32_t *)&g_A57ABC);
    if ((((t40) & (4)) == 0)) goto L_00884EBE;
    if ((((local_36) & (4)) == 0)) goto L_00884E96;
    esi = ((uint32_t)((uint8_t *)(local_36) + 0x14));
    goto L_00884E98;
L_00884E96: ;
    esi = 4;
L_00884E98: ;
    edi = *(uint32_t *)(uintptr_t)((edi + 0x1c));
    *(uint32_t *)(uintptr_t)((eax + 0x4)) = (uint32_t)(esi);
    esi = arg1;
    *(uint32_t *)(uintptr_t)((eax + 0x8)) = (uint32_t)(*(uint32_t *)(uintptr_t)((edi + 0xc)));
    *(uint32_t *)(uintptr_t)((eax + 0xc)) = (uint32_t)((*(uint32_t *)(uintptr_t)((edi + 0x10)) + *(uint32_t *)(uintptr_t)((edi + 0xc))));
    *(uint8_t *)(uintptr_t)((eax + 0x10)) = (uint8_t)(1);
    eax = ((uint32_t)&g_A14C54);
    *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)&g_A14C54 + 0x14))) = (uint32_t)(*(uint32_t *)(uintptr_t)((edi + 0x1c)));
    goto L_00884F28;
L_00884EBE: ;
    eax = 4;
    goto L_00884F28;
L_00884EC2: ;
    eax = *(uint32_t *)(uintptr_t)((edi + 0x28));
    local_24 = *(uint32_t *)(uintptr_t)((edi + 0x24));
    local_20 = *(uint32_t *)(uintptr_t)((edi + 0x28));
    t70 = crt_operator_new(0x24);
    local_28 = t70;
    if ((((t70) & (4)) == 0)) goto L_00884F22;
    esi = local_36;
    if ((((local_36) & (4)) == 0)) goto L_00884EEF;
    eax = ((uint32_t)((uint8_t *)(local_36) + 0x14));
    goto L_00884EF1;
L_00884EEF: ;
    eax = 4;
L_00884EF1: ;
    local_24 = ((uint32_t)&local_76);
    local_76 = esi;
    *(uint32_t *)(uintptr_t)((((uint32_t)&local_76) + 4)) = (uint32_t)(ebx);
    if ((((ebx) & (4)) == 0)) goto L_00884F15;
L_00884F15: ;
    esi = local_28;
    SpriteAnimeDrawerRefPlayer__vtable_init_00883930(local_24, local_20, (*(uint32_t *)(uintptr_t)((edi + 0x10)) + *(uint32_t *)(uintptr_t)((edi + 0xc))));
    esi = arg1;
    goto L_00884F24;
L_00884F22: ;
    eax = 4;
L_00884F24: ;
L_00884F28: ;
    edi = ((uint32_t)((uint8_t *)((*(uint32_t *)(uintptr_t)(arg0) + (((esi * 8) - esi) * 8))) + 0x10));
    crt_new_8byte_block();
    if ((((ebx) & (4)) == 0)) goto L_00884F7B;
    ebx = (ebx - 1);
    if ((*(uint32_t *)(uintptr_t)((ebx - 1)) != 0)) goto L_00884F7B;
    if ((((local_36) & (4)) == 0)) goto L_00884F60;
    eax = *(uint32_t *)(uintptr_t)(local_36);
    ((GuestFn1)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(local_36))))((uintptr_t)(1));
L_00884F60: ;
    if ((ebx != 0)) goto L_00884F7B;
    if ((*(uint32_t *)(uintptr_t)((ebx + 0x4)) != 0)) goto L_00884F7B;
    *(uint32_t *)&g_EAF02C = *(uint32_t *)&g_EAF02C;
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(ebx));
L_00884F7B: ;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    edi = seh_esi;
    esi = seh_ebx;
    ebx = seh_seh_prev;
    return eax;
}
// @lift 00890270
// @class SpriteAnimeDrawerMaskSet
// @branches 2
// @indirect 1
uint32_t SpriteAnimeDrawerMaskSet__dtor_delete_00A14C54(uint32_t arg0)
{
    uint32_t eax = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t seh_esi;
    uint32_t t2;
    uint32_t local_80;
    seh_esi = esi;
    esi = ecx;
    t2 = SpriteAnimeDrawerRefPlayer__helper_00882F00();
    if ((((((t2) & 0xFFu)) & (1)) == 0)) goto L_008902B8;
    eax = *(uint32_t *)(uintptr_t)((ecx + 0x14));
    esi = arg0;
    ecx = ((uint32_t)&local_80);
    ecx = ((uint32_t)((uint8_t *)(arg0) + 0x18));
    eax = ((uint32_t)&arg0);
    local_80 = 4;
    Sprite__helper_0088F160(((uint32_t)&local_80));
    eax = arg0;
    if ((arg0 == *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))))) goto L_008902B8;
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10)));
    eax = ((uint32_t)&local_80);
    ((GuestFn2)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x10))))) + 0x4)))))((uintptr_t)(arg0), (uintptr_t)(((uint32_t)&local_80)));
L_008902B8: ;
    esi = seh_esi;
    return eax;
}
}
