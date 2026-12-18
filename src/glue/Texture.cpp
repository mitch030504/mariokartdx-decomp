// ---------------------------------------------------------------------------
// Texture.cpp - B23-glue group "Texture" (14 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Texture.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F45C0 branches=1 indirect=0 residual=0 args=1
uint32_t Texture__vtable_init_005F45C0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = a0;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 6;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    Texture__helper_005F4AE0(eax, edi, esi, ecx, eax, g_8FB341, 0xffffffff);
    if (static_cast<uint8_t>(g_EC2A50) == 0) goto L_005F4604;
    At<uint8_t>(g_EC2A50) = 0;
    L_005F4604:
    eax = esi;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    Texture__helper_005F49E0();
    At<uint32_t>((esi + 0x25c)) = 0;
    edi = (esi + 0x260);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 5;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edi;
    At<uint32_t>(edi) = g_A16E9C;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    Texture__helper_008AB210(edi);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 5;
    At<uint32_t>(edi) = g_A16EA4;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    eax = (esi + 0x38);
    At<uint32_t>((esi + 0xd8)) = g_9B4E04;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 3;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    ArrayUnwind(eax, 0x20, 5, g_8A6710);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((esi + 0x34)) = g_A16940;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    ecx = (esi + 0xc);
    At<uint32_t>((esi + 0x2c)) = g_9B4D34;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    ArrayUnwind(ecx, 0x10, 2, g_8A8940);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    At<uint32_t>((esi + 8)) = g_9B4E14;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F49E0 branches=0 indirect=1 residual=0
uint32_t Texture__helper_005F49E0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, 0x5f4a23, g_EC3384, 0x5f49fe, eax, edi, esi, ebx);
    return eax;
}
// @lift 005F4D60 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__dtor_009B4E44(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, 0x5f4d6c, esi, esi, StackFrameBase());
    return {};
}
// @lift 005F4D90 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__vtable_init_005F4D90(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(esi, ecx, 0x5f4e68, 0x5f4e3c, eax, 0x5f4e02, eax, 0x5f4de0, eax, edi, esi, ebx, eax, g_8F890A, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 008A8000 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__helper_008A8000(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x8a8063, eax, 0x8a8041, eax, 0x8a801f, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A8A50 branches=0 indirect=1 residual=0 args=1
uint32_t texture_atlas_release_008A8A50(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, eax, 0x8a8aff, ecx, edx, 0x8a8ae0, eax, 0x8a8ab1, 0x8a8a96, 1, 0x8a8a87, ebx, edi, esi, StackFrameBase());
    return eax;
}
// @lift 008A8B20 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__vtable_init_008A8B20(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x8a8c5e, edi, 0x8a8c4c, 0x8a8c44, ecx, 0x8a8c35, eax, ebx, 0xffffffff, 0x8a8c23, esi, eax, 0x8a8be1, eax, 0x8a8bbc, 0x8a8ba7, edx, eax, ecx, 0x8a8b77, 0x1c, 0x8a8b5e, eax, eax, edi, esi, ebx, eax, g_8FD270, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 008A8C80 branches=6 indirect=0 residual=2 args=1
uint32_t Texture__helper_008A8C80(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    edi = At<uint32_t>(eax);
    eax = At<uint32_t>((eax + 4));
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    if (edi == eax) goto L_008A8CED;
    L_008A8C93:
    eax = a0;
    edx = (eax + 1);
    L_008A8CA0:
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(eax) & 0xFFu);
    eax = (eax + 1);
    if (!ZeroFlag()) goto L_008A8CA0;
    esi = At<uint32_t>((edi + 0x10));
    eax = (eax - edx);
    ebx = eax;
    eax = esi;
    eax = esi;
    eax = ebx;
    if (At<uint32_t>((edi + 0x14)) < 0x10) goto L_008A8CC6;
    edx = At<uint32_t>(edi);
    goto L_008A8CC8;
    L_008A8CC6:
    edx = edi;
    L_008A8CC8:
    ecx = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_runtime_00429D30(eax, edi, esi, ebx, ecx);
    if (!ZeroFlag()) goto L_008A8CE5;
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    if ((eax & eax) == 0) goto L_008A8CF8;
    L_008A8CE5:
    edi = (edi + 0x3c);
    if (edi != loc_m4) goto L_008A8C93;
    L_008A8CED:
    edi = Pop32();
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008A8CF8:
    eax = At<uint32_t>((edi + 0x38));
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008A8D10 branches=3 indirect=0 residual=2 args=1
uint32_t Texture__helper_008A8D10(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    uint32_t loc_mC;

    (void)_p; // written only
    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    edi = ecx;
    ebx = a0;
    ecx = At<uint32_t>((ebx + 4));
    eax = At<uint32_t>(ebx);
    edi = (edi - eax);
    eax = 0x88888889;
    _p = ((int64_t)(int32_t)eax * edi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + edi;
    edx = ((uint32_t)((int32_t)5 >> 4));
    esi = edx;
    esi = (0x1f >> 4);
    esi = (esi + edx);
    if (ecx != At<uint32_t>((ebx + 8))) goto L_008A8D69;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vector_length_error_direct(eax, edi, esi, ebx, ecx, eax, g_8FC352, 0xffffffff);
    L_008A8D69:
    ecx = At<uint32_t>(ebx);
    eax = esi;
    eax = (4 << 4);
    eax = eax - esi;
    edi = (ecx + (eax * 4));
    eax = At<uint32_t>((ebx + 4));
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    goto L_008A8DA3;
    if (ecx != At<uint32_t>((ebx + 8))) goto L_008A8D93;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vector_length_error_direct();
    L_008A8D93:
    eax = At<uint32_t>((ebx + 4));
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    L_008A8DA3:
    if ((eax & eax) == 0) goto L_008A8DAD;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_copy_00746F10(eax);
    L_008A8DAD:
    At<uint32_t>((ebx + 4)) = At<uint32_t>((ebx + 4)) + 0x3c;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008AAE50 branches=0 indirect=0 residual=0
uint32_t Texture__vtable_init_008AAE50()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 4)) = ecx;
    At<uint8_t>((eax + 8)) = (ecx & 0xFFu);
    At<uint32_t>(eax) = g_A16E9C;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008AAE70 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__vtable_init_008AAE70(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, esi, 0x8aaeac, esi, eax, esi, ecx, eax, g_8F7A58, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 008AAEE0 branches=0 indirect=0 residual=0
uint32_t Texture__vtable_init_008AAEE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = esi;
    At<uint32_t>(esi) = g_A16E9C;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    Texture__helper_008AB210(esi);
    At<uint32_t>(esi) = g_A16EA4;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008AAF40 branches=3 indirect=0 residual=0
uint32_t Texture__helper_008AAF40()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t loc_m4;
    int64_t _p;

    if ((eax & eax) == 0) goto L_008AAF68;
    ecx = g_EC29D4;
    ecx = At<uint32_t>(ecx);
    eax = (StackFrameBase() + 0xfffffffc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    helper_clItemCharaKanban_0084AF40(eax, eax, 0);
    eax = (eax & 0xFFu);
    eax = 0 - eax;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = (eax & loc_m4);
    L_008AAF68:
    At<uint32_t>((esi + 4)) = eax;
    if ((eax & eax) == 0) goto L_008AAFA2;
    if ((int32_t)At<uint32_t>((eax + 0x130)) < (int32_t)0) goto L_008AAFA2;
    edx = At<uint32_t>((eax + 0x13c));
    At<uint32_t>((esi + 0x10)) = edx;
    eax = At<uint32_t>((eax + 0x140));
    ecx = edx;
    _p = ((int64_t)(int32_t)(ecx) * eax);
    ecx = (uint32_t)_p;
    At<uint32_t>((esi + 0x14)) = eax;
    At<uint32_t>((esi + 0x18)) = 0;
    At<uint32_t>(g_EC38A8) = g_EC38A8 + ecx;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008AAFA2:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008AB210 branches=0 indirect=1 residual=0 args=1
uint32_t Texture__helper_008AB210(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, esi, 0x8ab23a, 1, 0x8ab22b, ebx, StackFrameBase());
    return {};
}
}
