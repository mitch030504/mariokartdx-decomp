// ---------------------------------------------------------------------------
// time.cpp - B23-glue group "time" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/time.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BDFF0 branches=0 indirect=1 residual=0 args=2
uint32_t time_diff_004BDFF0(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_9433AC, ecx, 0, StackFrameBase());
    return {};
}
// @lift 005FE170 branches=0 indirect=1 residual=0 this=ecx
uint32_t time_gate_check_005FE170(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_9433AC, self, esi, 0x5fe19e, 0, 0x5fe17c, eax, self);
    return eax;
}
// @lift 00794AB0 branches=0 indirect=1 residual=0 args=1
uint32_t time_format_00794AB0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(esi, ecx, 0x794d14, eax, ebx, 0x794c6e, eax, ecx, 0x794c2e, eax, edi, 0x794bfa, eax, edi, 0x794be6, eax, ecx, 0x794ba6, eax, edi, 0x794b6f, eax, edi, 0x794b3c, edx, 0x794b20, ecx, 0x794b13, 9, eax, edx, edi, ecx, 0x794aee, ebx, 0x794ae2, ebx, 0x794ad7, ebx, edi, esi, ebx, StackFrameBase());
    return eax;
}
}
