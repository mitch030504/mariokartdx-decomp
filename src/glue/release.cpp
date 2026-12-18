// ---------------------------------------------------------------------------
// release.cpp - B23-glue group "release" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/release.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B8ED0 branches=0 indirect=1 residual=0 args=1
uint32_t release_two_members_004B8ED0(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, esi, 0x4b8f42, ebx, 0x4b8f39, ebx, 0x4b8f10, esi, 0x4b8efe, ebx, 0x4b8ef5, ebx, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 00836080 branches=0 indirect=1 residual=0
uint32_t release_virtual_members_4E20()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x8360ae, eax, 0x836092, eax);
    return eax;
}
}
