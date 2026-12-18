// ---------------------------------------------------------------------------
// four.cpp - B23-glue group "four" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/four.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00470410 branches=0 indirect=1 residual=0
uint32_t four_string_members_dtor_00470410()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edi, ecx, eax, 0x470494, edx, 0x470463, ecx, 0x470430, eax, edi, ebx);
    return eax;
}
}
