// ---------------------------------------------------------------------------
// pointer.cpp - B23-glue group "pointer" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/pointer.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B5F60 branches=0 indirect=1 residual=0
uint32_t pointer_vector_release_004B5F60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edi;

    VCall(ebx, ecx, eax, 0x4b5fa8, ecx, edi, ebx);
    return eax;
}
// @lift 00848140 branches=0 indirect=1 residual=0 args=1
uint32_t d3d10_effect_chain__release_00848140(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, ecx, edx, 0x8481c5, 0x8481b1, ecx, 0x8481a6, 0x848192, eax, 0x848181, 0x848176, eax, edi, esi, ebx, eax, g_8F4B57, 0xffffffff, StackFrameBase());
    return eax;
}
}
