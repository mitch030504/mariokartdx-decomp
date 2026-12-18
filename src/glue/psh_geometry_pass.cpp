// ---------------------------------------------------------------------------
// psh_geometry_pass.cpp - B23-glue group "psh_geometry_pass" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/psh_geometry_pass.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005EE890 branches=1 indirect=0 residual=0 this=ecx
uint32_t psh_geometry_pass__helper_005EE890(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    if ((eax & eax) == 0) goto L_005EE8C0;
    edx = At<uint32_t>(eax);
    At<uint32_t>((self + 0x2c0)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x2c4)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c8)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x2cc)) = edx;
    eax = At<uint32_t>((eax + 0x10));
    At<uint32_t>((self + 0x2d0)) = eax;
    L_005EE8C0:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008A8260 branches=0 indirect=1 residual=0 args=1
uint32_t psh_geometry_pass__helper_008A8260(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(ecx, ecx, edi, esi, 0, 0x8a8277, edi, ebx, edi, ebx, StackFrameBase());
    return {};
}
}
