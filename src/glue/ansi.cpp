// ---------------------------------------------------------------------------
// ansi.cpp - B23-glue group "ansi" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ansi.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BA7F0 branches=0 indirect=1 residual=0 args=2
uint32_t ansi_to_utf8_004BA7F0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431EC, ecx, edi, 0x4ba8d1, esi, 0x4ba8bb, edx, esi, eax, 0x4ba8ab, esi, 0x4ba8a4, 0xfde9, 0, edi, 0xffffffff, esi, ebx, 0, 0, 0x4ba88b, esi, 0, eax, 0x4ba87d, eax, 0x4ba86c, edi, 0x4ba84a, 0xfde9, 0, edi, 0xffffffff, 0, 0, 0, 0, 0x4ba832, 0, 0, esi, 0xffffffff, edi, ebx, 0x4ba81e, ecx, 0x4ba812, 0, 0, esi, 0xffffffff, 0, 0, edi, esi, ebx, StackFrameBase());
    return eax;
}
}
