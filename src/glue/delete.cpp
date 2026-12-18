// ---------------------------------------------------------------------------
// delete.cpp - B23-glue group "delete" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/delete.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B5FE0 branches=0 indirect=1 residual=0
uint32_t delete_member_004B5FE0()
{
    uint32_t eax;

    VCall(g_943480, eax);
    return eax;
}
}
