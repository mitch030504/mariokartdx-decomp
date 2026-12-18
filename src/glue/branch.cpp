// ---------------------------------------------------------------------------
// branch.cpp - B23-glue group "branch" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/branch.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BD5A5 branches=0 indirect=1 residual=0
uint32_t branch_target_of_fnptr_addr_taken_004bd572_004BD5A0_004BD5A5()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x4bd5f7, 0x4bd5e9, 0x4bd5dd, eax, esi);
    return eax;
}
}
