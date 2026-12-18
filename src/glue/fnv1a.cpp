// ---------------------------------------------------------------------------
// fnv1a.cpp - B23-glue group "fnv1a" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/fnv1a.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005EA220 branches=2 indirect=0 residual=3 args=1
uint32_t fnv1a_hash_005EA220(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _p;

    ebx = a0;
    edi = At<uint32_t>((ebx + 0x10));
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * edi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    ecx = (ecx ^ ecx);
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 16u);
    esi = 0x811c9dc5;
    if ((edi & edi) == 0) goto L_005EA260;
    L_005EA242:
    eax = At<uint32_t>(ebx);
    goto L_005EA24E;
    eax = ebx;
    L_005EA24E:
    eax = At<uint16_t>((eax + (ecx * 2)));
    _p = ((int64_t)(int32_t)(esi) * 0x1000193);
    esi = (uint32_t)_p;
    ecx = (ecx + edx);
    esi = (esi ^ eax);
    if (ecx < edi) goto L_005EA242;
    L_005EA260:
    edi = Pop32();
    eax = esi;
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
