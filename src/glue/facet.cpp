// ---------------------------------------------------------------------------
// facet.cpp - B23-glue group "facet" (5 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/facet.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0042A0C0 branches=0 indirect=0 residual=0
uint32_t facet__vtable_init_0042A0C0()
{
    uint32_t ecx;

    At<uint32_t>(ecx) = g_944734;
    return {};
    return {};
    return {};
}
// @lift 004BC530 branches=0 indirect=1 residual=0 args=1
uint32_t facet__vtable_init_004BC530(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, esi, StackFrameBase());
    return {};
}
// @lift 004BD310 branches=0 indirect=1 residual=0 args=1
uint32_t facet_vcall_slot3_004BD310(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, esi, esi, ecx, StackFrameBase());
    return {};
}
// @lift 008B6011 branches=0 indirect=0 residual=0
uint32_t facet__vtable_init_008B6011()
{
    uint32_t ecx;

    At<uint32_t>(ecx) = g_944734;
    return {};
    return {};
    return {};
}
// @lift 008C31D3 branches=1 indirect=0 residual=0 args=1
uint32_t facet__dtor_delete_008C31D3(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = edi;
    esi = ecx;
    At<uint32_t>(esi) = g_944734;
    if ((static_cast<uint8_t>(a0) & 1) == 0) goto L_008C31EE;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    operator_delete(esi, esi);
    ecx = Pop32();
    L_008C31EE:
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
