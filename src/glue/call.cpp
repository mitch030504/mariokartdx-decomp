// ---------------------------------------------------------------------------
// call.cpp - B23-glue group "call" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/call.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00401C40 branches=0 indirect=1 residual=0 args=2
uint32_t call_range_stride_00401C40(uint32_t, uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, ecx, edi, esi, ebx, StackFrameBase());
    return {};
}
}
