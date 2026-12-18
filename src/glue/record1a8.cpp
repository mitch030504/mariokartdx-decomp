// ---------------------------------------------------------------------------
// record1a8.cpp - B23-glue group "record1a8" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record1a8.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00405D10 branches=1 indirect=0 residual=0 args=4
uint32_t record1a8_set_float4_00405D10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    int64_t _p;
    int ft0;
    uint32_t fpu_top;
    double fp1;
    double st[8];

    ecx = eax;
    ecx = At<uint32_t>((edx + 0xeec));
    fp0 = BitCastFloat(a0);
    _p = ((int64_t)(int32_t)(ecx) * 0x1a8);
    ecx = (uint32_t)_p;
    At<float>(((ecx + (edx * 1)) + 0x198)) = fp0;
    ecx = (ecx + edx);
    ecx = eax;
    ecx = At<uint32_t>((edx + 0xeec));
    fp0 = BitCastFloat(a1);
    _p = ((int64_t)(int32_t)(ecx) * 0x1a8);
    ecx = (uint32_t)_p;
    At<float>(((ecx + (edx * 1)) + 0x19c)) = fp0;
    ecx = (ecx + edx);
    ecx = eax;
    ecx = At<uint32_t>((edx + 0xeec));
    ft0 = fpu_top;
    fp0 = BitCastFloat(a3);
    _p = ((int64_t)(int32_t)(ecx) * 0x1a8);
    ecx = (uint32_t)_p;
    At<float>(((ecx + (edx * 1)) + 0x1a0)) = fp0;
    fp1 = BitCastFloat(a2);
    ecx = (ecx + edx);
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)eax < (int32_t)9) goto L_00405D7E;
    eax = At<uint32_t>((edx + 0xeec));
    L_00405D7E:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    _p = ((int64_t)(int32_t)(eax) * 0x1a8);
    eax = (uint32_t)_p;
    At<float>(((eax + (edx * 1)) + 0x1a4)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
}
