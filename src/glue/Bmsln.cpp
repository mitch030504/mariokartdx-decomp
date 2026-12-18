// ---------------------------------------------------------------------------
// Bmsln.cpp - B23-glue group "Bmsln" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Bmsln.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005EA320 branches=0 indirect=1 residual=0 args=1
uint32_t Bmsln__dtor_009B4360(uint32_t)
{
    uint32_t edi;

    VCall(g_943480, edi, 0x5ea32b, edi, StackFrameBase());
    return {};
}
// @lift 005EA350 branches=0 indirect=1 residual=0
uint32_t Bmsln__vtable_init_005EA350()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, 0x5ea37c, eax, 0x5ea35f, esi);
    return eax;
}
// @lift 005EA3A0 branches=0 indirect=0 residual=0 this=ecx
uint32_t get_field_005EA3A0(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 8));
    eax = eax;
    return eax;
    return eax;
    return eax;
}
}
