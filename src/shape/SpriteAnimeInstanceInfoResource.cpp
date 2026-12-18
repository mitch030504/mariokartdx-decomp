// SpriteAnimeInstanceInfoResource.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/SpriteAnimeInstanceInfoResource.h"
namespace mkdx {
// @lift 00883040
// @class SpriteAnimeInstanceInfoResource
// @branches 1
// @indirect 2
uint32_t SpriteAnimeInstanceInfoResource__dtor_00A143D4(uint32_t arg0)
{
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_prev;
    uint32_t seh_seh_prev;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t local_16;
    uint32_t local_28;
    // SEH: previous exception registration (fs:[0])
    seh_seh_prev = seh_prev;
    seh_ebx = ebx;
    seh_esi = esi;
    seh_edi = edi;
    // unhandled: _r_eax = flags_logicz(c, _r_eax ^ _r_ebp, 4)
    // SEH: install the exception registration (fs:[0] = ((uint32_t)&local_16))
    seh_prev = ((uint32_t)&local_16);
    ebx = ecx;
    esi = (ecx + 0x6c);
    ecx = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((ecx + 0x6c)) + 0x4))));
    edi = ((uint32_t)&local_28);
    stl_map_erase_node(*(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((ecx + 0x6c)) + 0x4)))), *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((ecx + 0x6c)) + 0x4))), *(uint32_t *)&g_A57ABC);
    esi = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((ecx + 0x6c)) + 0x4)));
    esi = *(uint32_t *)&g_943480;
    edi = 1;
    *(uint32_t *)&g_EAF02C = (*(uint32_t *)&g_EAF02C - 1);
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)((ecx + 0x6c)) + 0x4)))));
    FileResource__vtable_init_00830F00();
    if (((((arg0 & 1)) & (1)) == 0)) goto L_008830C7;
    *(uint32_t *)&g_EAF02C = (*(uint32_t *)&g_EAF02C - 1);
    ((GuestFn1)(*(uint32_t *)&g_943480))((uintptr_t)(ecx));
L_008830C7: ;
    ecx = local_16;
    // SEH: uninstall the exception registration
    seh_prev = local_16;
    ecx = seh_edi;
    edi = seh_esi;
    esi = seh_ebx;
    ebx = seh_seh_prev;
    return ebx;
}
// @lift 00892170
// @this eax
// @class SpriteAnimeInstanceInfoResource
// @branches 3
// @indirect 0
// @delegated 0xC,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C,0x30,0x34,0x38 (offsets reached in the lift but named only through a secondary pointer)
uint32_t SpriteAnimeInstanceInfoResource__vslot5_00A143D4(uint32_t self, uint32_t arg0)
{
    uint32_t ebx = 0;
    uint32_t ecx = 0;
    uint32_t esi = 0;
    uint32_t edi = 0;
    uint32_t seh_ebx;
    uint32_t seh_esi;
    uint32_t seh_edi;
    uint32_t t37;
    (void)self;
    seh_ebx = ebx;
    seh_esi = esi;
    esi = ecx;
    *(uint32_t *)(uintptr_t)((ecx + 0x2c)) = (uint32_t)(arg0);
    *(uint32_t *)(uintptr_t)((ecx + 0x30)) = (uint32_t)(((uint32_t)((uint8_t *)(arg0) + 0x3c)));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14)));
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_ecx)*(int32_t)(rd32((_r_eax + 0x0000000Cu))); _r_ecx = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    ecx = (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c)));
    *(uint32_t *)(uintptr_t)((ecx + 0x34)) = (uint32_t)((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c))));
    ebx = ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) * 4));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)));
    ecx = (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18))));
    ecx = (((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18))))) - 1);
    ecx = (((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18))))) - 1) & ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) * 4))) | 4);
    *(uint32_t *)(uintptr_t)((ecx + 0x3c)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18))))) - 1) & ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) * 4))) | 4));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)));
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_edx)*(int32_t)(_r_ecx); _r_edx = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    seh_edi = edi;
    ebx = (((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x14))) + ((uint32_t)((uint8_t *)(arg0) + 0x3c))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0xc))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x1c))));
    edi = 4;
    if ((((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(arg0) + 0x18)))) & (4)) == 0)) goto L_008921E1;
L_008921B7: ;
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_eax)*(int32_t)(_r_edi); _r_eax = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    if ((((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x1c)))) + (*(uint32_t *)(uintptr_t)((esi + 0x3c)))) == 0)) goto L_008921C9;
L_008921C9: ;
    t37 = helper_SpriteAnimeTextureProducer_0088D750((esi + 0x6c));
    // unhandled store at t37: edi
    ecx = *(uint32_t *)(uintptr_t)((esi + 0x2c));
    edi = (edi + 0x1);
L_008921E1: ;
    *(uint32_t *)(uintptr_t)((esi + 0x40)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))))) - 1) & ebx) | 4));
    ecx = *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18)));
    ecx = (ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4));
    *(uint32_t *)(uintptr_t)((esi + 0x44)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x20)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x20))))) - 1) & (ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4))) | 4));
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_edx)*(int32_t)(rd32((_r_eax + 0x00000020u))); _r_edx = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    ecx = ((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24))));
    *(uint32_t *)(uintptr_t)((esi + 0x5c)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))))) - 1) & ((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24))))) | 4));
    edi = (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2));
    *(uint32_t *)(uintptr_t)((esi + 0x60)) = (uint32_t)((((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28)))) + 0x1f)) >> 5));
    ecx = (((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8));
    *(uint32_t *)(uintptr_t)((esi + 0x64)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))))) - 1) & (((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8))) | 4));
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_edx)*(int32_t)(rd32((_r_esi + 0x00000060u))); _r_edx = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    ecx = ((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4));
    *(uint32_t *)(uintptr_t)((esi + 0x48)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x30)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x30))))) - 1) & ((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4))) | 4));
    // unhandled: { int64_t _p=(int64_t)(int32_t)(_r_edx)*(int32_t)(rd32((_r_eax + 0x00000030u))); _r_edx = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); }
    ecx = (((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x34))));
    *(uint32_t *)(uintptr_t)((esi + 0x68)) = (uint32_t)((((((0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x38)))) - (0 - *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x38))))) - 1) & (((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x34))))) | 4));
    ecx = ((((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x34)))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x38))) * 8));
    edi = seh_edi;
    *(uint32_t *)(uintptr_t)((esi + 0x4c)) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)((esi + 0x50)) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)((esi + 0x54)) = (uint32_t)(0);
    *(uint32_t *)(uintptr_t)((esi + 0x38)) = (uint32_t)(((((((ebx + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x18))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x24)))) + ((*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x28))) * 2)) * 8)) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x2c))) * 4)) + *(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x34)))) + (*(uint32_t *)(uintptr_t)(((uint32_t)((uint8_t *)(*(uint32_t *)(uintptr_t)((esi + 0x2c))) + 0x38))) * 8)));
    esi = seh_esi;
    ebx = seh_ebx;
    return ((0 & 0xFFFFFF00u) | (1 & 0xFFu));
}
}
