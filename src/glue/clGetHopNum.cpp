// ---------------------------------------------------------------------------
// clGetHopNum.cpp - B23-glue group "clGetHopNum" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clGetHopNum.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004638E0 branches=0 indirect=1 residual=0 args=1
uint32_t clGetHopNum__dtor_009B0DDC(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, edi, 0x463919, 0x463912, 0x46390a, ecx, 0x4638fc, eax, 0xffffffff, edi, esi, StackFrameBase());
    return eax;
}
}
