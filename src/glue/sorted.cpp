// ---------------------------------------------------------------------------
// sorted.cpp - B23-glue group "sorted" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/sorted.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004D47E0 branches=0 indirect=0 residual=0 args=2
uint32_t sorted_array_lower_bound_key_004D47E0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    uint32_t loc_m40;
    double fp1;
    double fp2;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    fp0 = 0.0;
    eax = a0;
    At<float>((StackFrameBase() + 0xffffffc8)) = fp0;
    ecx = 1;
    At<float>((StackFrameBase() + 0xffffffcc)) = fp0;
    At<uint8_t>((StackFrameBase() + 0xffffffc0)) = 0;
    edx = loc_m40;
    At<float>((StackFrameBase() + 0xffffffd4)) = fp0;
    At<float>((StackFrameBase() + 0xffffffd8)) = fp0;
    At<float>((StackFrameBase() + 0xffffffe0)) = fp0;
    At<uint32_t>((StackFrameBase() + 0xffffffc4)) = ecx;
    At<float>((StackFrameBase() + 0xffffffe4)) = fp0;
    At<uint32_t>((StackFrameBase() + 0xffffffd0)) = ecx;
    At<float>((StackFrameBase() + 0xffffffe8)) = fp0;
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = ecx;
    ecx = At<uint32_t>((eax + 4));
    At<float>((StackFrameBase() + 0xffffffec)) = fp0;
    eax = At<uint32_t>(eax);
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    fp1 = 1.0;
    edx = (StackFrameBase() + 0xffffffc4);
    At<float>((StackFrameBase() + 0xfffffff4)) = fp1;
    fp2 = BitCastFloat(a1);
    edx = (eax * 8);
    edx = edx - eax;
    At<float>((StackFrameBase() + 0xfffffff8)) = fp2;
    eax = (ecx + (edx * 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    sorted_array_lower_bound_005D3FF0(edx);
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D3FF0 branches=3 indirect=0 residual=5 args=1
uint32_t sorted_array_lower_bound_005D3FF0(uint32_t a0)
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
    eax = (eax - edi);
    ecx = eax;
    eax = 0x92492493;
    _p = ((int64_t)(int32_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + ecx;
    edx = ((uint32_t)((int32_t)5 >> 4));
    esi = edx;
    esi = (0x1f >> 4);
    esi = esi + edx;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005D404C;
    L_005D4016:
    eax = esi;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    ecx = eax;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    eax = (ecx * 8);
    eax = eax - ecx;
    edx = (edi + (eax * 8));
    fp0 = At<float>((edx + 0x34));
    fp1 = At<float>((ebx + 0x34));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005D4046;
    edi = (edx + 0x38);
    edx = (edx | 0xffffffff);
    edx = (edx - ecx);
    esi = esi + edx;
    goto L_005D4048;
    L_005D4046:
    esi = ecx;
    L_005D4048:
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005D4016;
    L_005D404C:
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
// @lift 007A2680 branches=0 indirect=1 residual=0 args=1
uint32_t sorted_kv_vector_update_max_007A2680(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x7a2787, g_99C72C, 0x7a274b, eax, 0x7a26fd, g_99C72C, 0x7a268f, edi, ebx, StackFrameBase());
    return eax;
}
}
