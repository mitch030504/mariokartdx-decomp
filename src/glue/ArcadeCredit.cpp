// ---------------------------------------------------------------------------
// ArcadeCredit.cpp - B23-glue group "ArcadeCredit" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeCredit.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00600240 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeCredit__dtor_009B53B4(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, esi, 0x60026c, ecx, 0x600259, eax, edi, esi, StackFrameBase());
    return eax;
}
// @lift 006002A0 branches=0 indirect=1 residual=0
uint32_t ArcadeCredit__vtable_init_006002A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, ecx, 0x6002b6, eax, edi, esi);
    return eax;
}
}
