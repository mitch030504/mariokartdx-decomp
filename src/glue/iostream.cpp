// ---------------------------------------------------------------------------
// iostream.cpp - B23-glue group "iostream" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/iostream.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BD630 branches=0 indirect=1 residual=0 args=2
uint32_t iostream_state_buffer_copy(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edx, eax, esi, 0x4bd767, eax, 0x4bd6e7, 0x4bd6c5, eax, edi, esi, ebx, eax, g_8FB44A, 0xffffffff, StackFrameBase());
    return eax;
}
}
