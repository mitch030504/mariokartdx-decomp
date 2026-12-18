// ---------------------------------------------------------------------------
// container.cpp - B23-glue group "container" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/container.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00402360 branches=0 indirect=1 residual=0 args=1
uint32_t container_foreach_call_00402360(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, ecx, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00403270 branches=0 indirect=1 residual=0
uint32_t container_foreach_call_00403270()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, ecx, esi, ebx, ecx, StackFrameBase());
    return eax;
}
}
