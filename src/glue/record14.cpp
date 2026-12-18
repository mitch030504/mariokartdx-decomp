// ---------------------------------------------------------------------------
// record14.cpp - B23-glue group "record14" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record14.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004D4400 branches=3 indirect=0 residual=5 args=1
uint32_t record14_lower_bound_float_004D4400(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    (void)_p; // written only
    ebx = a0;
    edi = ecx;
    eax = eax - edi;
    ecx = eax;
    eax = 0x66666667;
    _p = ((int64_t)(int32_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = ((uint32_t)((int32_t)3 >> 4));
    esi = edx;
    esi = (0x1f >> 4);
    esi = esi + edx;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_004D4454;
    L_004D4424:
    eax = esi;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    ecx = eax;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    eax = (ecx + (ecx * 4));
    edx = (edi + (eax * 4));
    fp0 = At<float>((edx + 0x10));
    fp1 = At<float>((ebx + 0x10));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_004D444E;
    edi = (edx + 0x14);
    edx = (edx | 0xffffffff);
    edx = (edx - ecx);
    esi = esi + edx;
    goto L_004D4450;
    L_004D444E:
    esi = ecx;
    L_004D4450:
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_004D4424;
    L_004D4454:
    eax = edi;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
