// ---------------------------------------------------------------------------
// FilterDofElement.cpp - B23-glue group "FilterDofElement" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/FilterDofElement.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E5D40 branches=0 indirect=0 residual=0 this=ecx
uint32_t get_chain_005E5D40(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 4));
    eax = At<uint32_t>((eax + 0x30));
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005E6620 branches=0 indirect=1 residual=0 args=1
uint32_t FilterDofElement__vtable_init_005E6620(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi, 0x5e663b, 0x1c, 0, ebx, StackFrameBase());
    return {};
}
// @lift 005E6690 branches=0 indirect=1 residual=0 args=1
uint32_t FilterDofElement__helper_005E6690(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edx, edi, 0x5e67cb, eax, eax, 0x5e67a0, edx, edx, 0x5e6772, eax, edi, 0x5e673f, eax, 0x5e66da, eax, 0x5e66c6, edx, edi, edi, esi, ebx, StackFrameBase());
    return eax;
}
}
