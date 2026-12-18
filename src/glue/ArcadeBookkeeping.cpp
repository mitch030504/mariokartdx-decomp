// ---------------------------------------------------------------------------
// ArcadeBookkeeping.cpp - B23-glue group "ArcadeBookkeeping" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeBookkeeping.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005FD300 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeBookkeeping__vtable_init_005FD300(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431A4, edi, 0x5fd33b, esi, 0x5fd332, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 005FD360 branches=0 indirect=1 residual=0
uint32_t ArcadeBookkeeping__vtable_init_005FD360()
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_9431A4, esi, 0x5fd385, eax, esi);
    return eax;
}
}
