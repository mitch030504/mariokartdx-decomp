// ---------------------------------------------------------------------------
// RenderTexture.cpp - B23-glue group "RenderTexture" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/RenderTexture.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E9B10 branches=0 indirect=1 residual=0 args=2
uint32_t RenderTexture__vtable_init_005E9B10(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x5e9b83, 0x5e9b36, edx, edi, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008AA890 branches=0 indirect=0 residual=0 args=1
uint32_t RenderTexture__vtable_init_008AA890(uint32_t a0)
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
    edi = (edi ^ edi);
    At<uint32_t>((esi + 4)) = edi;
    At<uint32_t>((esi + 8)) = edi;
    At<uint32_t>((esi + 0xc)) = edi;
    At<uint32_t>((esi + 0x10)) = edi;
    eax = (esi + 0x24);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    At<uint32_t>(esi) = g_A16E84;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    ArrayConstruct(eax, 0x1c, 4, g_8AAE50, g_8AAEE0, eax, edi, esi, eax, g_8F7A88, 0xffffffff);
    At<uint32_t>((esi + 0xa4)) = edi;
    At<uint32_t>((esi + 0x94)) = edi;
    At<uint32_t>((esi + 0x98)) = edi;
    At<uint32_t>((esi + 0x9c)) = edi;
    At<uint32_t>((esi + 0xa0)) = edi;
    eax = esi;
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
// @lift 008AA920 branches=0 indirect=1 residual=0 args=1
uint32_t RenderTexture__vtable_init_008AA920(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, esi, 0x8aa972, eax, 0x1c, 4, g_8AAEE0, 0x8aa95c, esi, eax, esi, ecx, eax, g_8F92CE, 0xffffffff, StackFrameBase());
    return eax;
}
}
