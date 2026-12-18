// ---------------------------------------------------------------------------
// clPlayData_JudgeData.cpp - B23-glue group "clPlayData_JudgeData" (4 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clPlayData_JudgeData.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B61E0 branches=3 indirect=0 residual=0 args=1
uint32_t set_field_0x4_004B61E0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    ecx = a0;
    if (ecx == edx) goto L_004B6209;
    goto L_004B61F0;
    L_004B61F0:
    if ((eax & eax) == 0) goto L_004B61FE;
    esi = At<uint32_t>(ecx);
    At<uint32_t>(eax) = esi;
    esi = At<uint32_t>((ecx + 4));
    At<uint32_t>((eax + 4)) = esi;
    L_004B61FE:
    ecx = (ecx + 8);
    eax = (eax + 8);
    if (ecx != edx) goto L_004B61F0;
    esi = Pop32();
    L_004B6209:
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D00C0 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_JudgeData__destroy(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, ebx, ecx, 0x7d01a4, 0x7d0194, edx, 0x7d0174, edi, ecx, 0x7d0164, edx, 0x7d012e, edx, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 007D13F0 branches=2 indirect=0 residual=1
uint32_t clPlayData_JudgeData__helper_007D13F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (eax ^ eax);
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 4)) = eax;
    At<uint32_t>((esi + 8)) = eax;
    if (edi != eax) goto L_007D1401;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_007D1401:
    if ((CarryFlag()||ZeroFlag())) goto L_007D1413;
    eax = eax;
    ecx = ecx;
    length_error__vtable_init_008B2BC6(g_99C72C);
    L_007D1413:
    ecx = edi;
    eax = eax;
    ecx = ecx;
    bad_alloc__vtable_init_0079A7D0();
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 4)) = eax;
    eax = (eax + (edi * 8));
    At<uint32_t>((esi + 8)) = eax;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007D1430 branches=2 indirect=0 residual=0 args=1
uint32_t clPlayData_JudgeData__set_field_0x4_007D1430(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = a0;
    if (ecx == edx) goto L_007D1455;
    goto L_007D1440;
    L_007D1440:
    esi = At<uint32_t>(ecx);
    At<uint32_t>(eax) = esi;
    esi = At<uint32_t>((ecx + 4));
    At<uint32_t>((eax + 4)) = esi;
    ecx = (ecx + 8);
    eax = (eax + 8);
    if (ecx != edx) goto L_007D1440;
    esi = Pop32();
    L_007D1455:
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
}
