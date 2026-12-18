// ---------------------------------------------------------------------------
// FilterGlareElement.cpp - B23-glue group "FilterGlareElement" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/FilterGlareElement.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E6800 branches=0 indirect=1 residual=0 args=1
uint32_t FilterGlareElement__vtable_init_005E6800(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi, 0x5e681b, 0x1c, 0, ebx, StackFrameBase());
    return {};
}
// @lift 005E6870 branches=0 indirect=1 residual=0 args=1
uint32_t FilterGlareElement__helper_005E6870(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edx, edi, 0x5e69ab, eax, eax, 0x5e6980, edx, edx, 0x5e6952, eax, edi, 0x5e691f, eax, 0x5e68ba, eax, 0x5e68a6, edx, edi, edi, esi, ebx, StackFrameBase());
    return eax;
}
}
