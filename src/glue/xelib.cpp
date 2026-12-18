// ---------------------------------------------------------------------------
// xelib.cpp - B23-glue group "xelib" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/xelib.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E5CB0 branches=0 indirect=1 residual=0
uint32_t registry_node_unlink_free()
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, esi);
    return {};
}
}
