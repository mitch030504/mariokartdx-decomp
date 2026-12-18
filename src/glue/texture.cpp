// ---------------------------------------------------------------------------
// texture.cpp - B23-glue group "texture" (5 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/texture.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0042C2E0 branches=0 indirect=1 residual=0
uint32_t clTextureBoard__create()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x42c49e, ebx, edx, ecx, esi, 0x42c45a, ebx, eax, 3, edx, eax, edx, 0x42c434, eax, edx, 0x42c425, eax, edi, 0x42c3b1, eax, 0x42c3a9, eax, g_99DC78, 0x42c390, eax, 0x42c388, eax, g_99F874, 0x42c36f, eax, 0x42c367, eax, g_99F86C, 0x42c34e, eax, 0x42c346, eax, g_99F864, 0x42c32d, eax, g_99F85C, 0x42c317, g_99CB2C, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 0042C4B0 branches=0 indirect=1 residual=0
uint32_t clTextureBoard__release()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x42c4e3, eax, 0x42c4c5, eax, edi);
    return eax;
}
// @lift 0042C520 branches=0 indirect=0 residual=0 args=2
uint32_t clTextureBoard__draw_quad_identity(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m44;
    uint32_t loc_mC;
    uint32_t loc_m10;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    eax = a0;
    ebx = a1;
    At<uint32_t>((StackFrameBase() + 0xffffffbc)) = ecx;
    ecx = At<uint32_t>(eax);
    At<uint32_t>((StackFrameBase() + 0xffffffc0)) = ecx;
    ecx = At<uint32_t>((eax + 4));
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>((StackFrameBase() + 0xffffffc4)) = ecx;
    ecx = At<uint32_t>(esi);
    At<uint32_t>((StackFrameBase() + 0xffffffc8)) = eax;
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((StackFrameBase() + 0xffffffcc)) = ecx;
    ecx = At<uint32_t>((esi + 8));
    At<uint32_t>((StackFrameBase() + 0xffffffd0)) = eax;
    eax = At<uint32_t>(edi);
    At<uint32_t>((StackFrameBase() + 0xffffffd4)) = ecx;
    ecx = At<uint32_t>((edi + 4));
    At<uint32_t>((StackFrameBase() + 0xffffffd8)) = eax;
    eax = At<uint32_t>((edi + 8));
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = ecx;
    ecx = At<uint32_t>(ebx);
    At<uint32_t>((StackFrameBase() + 0xffffffe0)) = eax;
    eax = At<uint32_t>((ebx + 4));
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = ecx;
    ecx = At<uint32_t>((ebx + 8));
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = eax;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    ecx = loc_m44;
    eax = (StackFrameBase() + 0xffffffc0);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    clTextureBoard__draw_quad_matrix(eax);
    ecx = (StackFrameBase() + 0xffffffc0);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    ArrayUnwind(ecx, 0xc, 4, g_625D90);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    ebx = Pop32();
    ecx = loc_m10;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 0042C5E0 branches=0 indirect=0 residual=0 args=1
uint32_t clTextureBoard__draw_quad_matrix(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    double fp0;
    double fp1;
    uint32_t loc_mC;
    uint32_t loc_m14;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = eax;
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    fp0 = 0.0;
    eax = a0;
    At<float>((StackFrameBase() + 0xffffffbc)) = fp0;
    edi = edx;
    At<float>((StackFrameBase() + 0xffffffc0)) = fp0;
    At<float>((StackFrameBase() + 0xffffffc4)) = fp0;
    fp1 = 1.0;
    At<float>((StackFrameBase() + 0xffffffc8)) = fp1;
    At<float>((StackFrameBase() + 0xffffffd4)) = fp1;
    At<float>((StackFrameBase() + 0xffffffd8)) = fp1;
    At<float>((StackFrameBase() + 0xffffffe4)) = fp1;
    At<float>((StackFrameBase() + 0xffffffcc)) = fp0;
    At<float>((StackFrameBase() + 0xffffffd0)) = fp0;
    At<float>((StackFrameBase() + 0xffffffdc)) = fp0;
    At<float>((StackFrameBase() + 0xffffffe0)) = fp0;
    At<float>((StackFrameBase() + 0xffffffe8)) = fp0;
    ecx = (StackFrameBase() + 0xffffffbc);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    clTextureBoard__draw_quad(eax, ecx, ecx);
    edx = (StackFrameBase() + 0xffffffbc);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    ArrayUnwind(edx, 0xc, 4, g_625D90);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    ecx = loc_m14;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0042C680 branches=0 indirect=1 residual=0 args=3
uint32_t clTextureBoard__draw_quad(uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x42c937, esi, 4, 0, 0x42c92b, eax, 0, 0x42c921, eax, ebx, 0x42c90d, eax, edx, 0x42c8fb, esi, 5, 0x42c8f1, esi, ebx, 1, eax, eax, edx, 0x42c8cb, esi, edx, 0x42c8bc, eax, edx, 0x42c8aa, eax, edx, 0x42c892, eax, edx, 0x42c876, eax, edx, 0x42c82a, esi, ecx, 0, 0, edx, 0, 0, 0x42c6c2, 0x42c6b8, esi, ebx, StackFrameBase());
    return eax;
}
}
