// ---------------------------------------------------------------------------
// vcall.cpp - B23-glue group "vcall" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/vcall.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BBBF0 branches=0 indirect=1 residual=0 args=4
uint32_t vcall_forward_slot7_004BBBF0(uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, esi, edx, edx, edx, edx, edx, StackFrameBase());
    return eax;
}
}
