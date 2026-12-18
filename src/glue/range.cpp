// ---------------------------------------------------------------------------
// range.cpp - B23-glue group "range" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/range.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00489670 branches=5 indirect=0 residual=6 args=2
uint32_t range_contains_00489670(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    edi = eax;
    eax = a0;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    ecx = At<uint32_t>((edi + 8));
    esi = At<uint32_t>((edi + 4));
    edi = At<uint32_t>((edi + 0x10));
    edx = (edi + (ecx * 1));
    ecx = esi;
    ecx = (ecx - edi);
    if ((SignFlag()==OverflowFlag())) goto L_004896EE;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_004896EE;
    esi = Pop32();
    ebx = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    ebx = At<uint32_t>((edi + 0xc));
    eax = ebx;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    eax = (eax + esi);
    if ((SignFlag()==OverflowFlag())) goto L_004896EE;
    eax = a1;
    ebx = (ebx + esi);
    edx = (ecx + (eax * 1));
    ecx = At<uint32_t>((edi + 0xc));
    eax = ecx;
    eax = (eax - At<uint32_t>((edi + 0x10)));
    eax = eax + esi;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = edx;
    eax = a0;
    if ((int32_t)eax <= (int32_t)esi) goto L_004896E5;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_004896EE;
    L_004896E5:
    esi = Pop32();
    ebx = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_004896EE:
    esi = Pop32();
    ebx = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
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
