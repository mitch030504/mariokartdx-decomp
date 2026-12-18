// ---------------------------------------------------------------------------
// fputc.cpp - B23-glue group "fputc" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/fputc.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00427780 branches=0 indirect=1 residual=0 args=2
uint32_t fputc_checked_00427780(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;

    VCall(g_9434DC, ecx, ecx, eax, StackFrameBase());
    return eax;
}
}
