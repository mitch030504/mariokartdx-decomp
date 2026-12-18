// ---------------------------------------------------------------------------
// alias.cpp - B23-glue group "alias" (99 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0040F9A0 branches=0 indirect=0 residual=0 args=2
uint32_t alias_of_thunk_cipow_008F1C0C_0040F9A0(uint32_t a0, uint32_t a1)
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    uint32_t sp_4;

    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    fp1 = BitCastFloat(a1);
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    thunk_cipow_008F1C0C();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp1;
    return {};
    return {};
    return {};
}
// @lift 004100B0 branches=1 indirect=0 residual=1 args=1
uint32_t alias_of_helper_clFrameUnionRival_0040FFC0_004100B0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edx = a0;
    esi = ecx;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x14)) = 7;
    At<uint32_t>((esi + 0x10)) = 0;
    At<uint16_t>(esi) = (eax & 0xFFFFu);
    eax = edx;
    edi = (eax + 2);
    L_004100D2:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_004100D2;
    eax = eax - edi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    helper_clFrameUnionRival_0040FFC0(edx, eax, edi, esi);
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00415430 branches=3 indirect=0 residual=0 args=1
uint32_t alias_of_mem_copy_00413270_00415430(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    esi = ecx;
    edi = eax;
    if (esi == ebx) goto L_00415460;
    L_00415441:
    if ((edi & edi) == 0) goto L_0041544E;
    edx = esi;
    eax = edi;
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mem_copy_00413270(edi, esi, ebx);
    L_0041544E:
    esi = (esi + 0x1a8);
    edi = (edi + 0x1a8);
    if (esi != ebx) goto L_00415441;
    eax = edi;
    L_00415460:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00430100 branches=0 indirect=1 residual=0 args=1
uint32_t alias_of_lazy_singleton_getter_00430100(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;

    VCall(g_943170, eax, 0x43013a, g_EABAAC, 0x430120, g_EABAAC, 0x43010a, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00433520 branches=11 indirect=0 residual=21
uint32_t alias_of_prng_mod1000_record_shuffle_00433518_00433520()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;
    uint32_t loc_m8;
    int64_t _n;
    int32_t _d;
    uint32_t loc_mC;
    uint32_t loc_m10;
    uint32_t loc_m14;

    (void)_d; // written only
    (void)_n; // written only
    L_00433520:
    esi = loc_m4;
    edi = loc_m8;
    eax = g_A9F294;
    edx = g_A9F29C;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F298;
    At<uint32_t>(g_A9F294) = eax;
    At<uint32_t>(g_A9F298) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433588;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433588:
    eax = (edi + (ebx * 1));
    ecx = 0x11;
    edi = (ebx + 0xffffffbc);
    if (!ZeroFlag()) goto L_00433599;
    esi = At<uint32_t>(esi);
    goto L_0043359C;
    L_00433599:
    esi = At<uint32_t>((esi + 4));
    L_0043359C:
    esi = esi + eax;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433602;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433602:
    edi = ebx;
    if (!ZeroFlag()) goto L_00433616;
    edx = loc_m4;
    eax = loc_m8;
    ecx = At<uint32_t>(edx);
    eax = eax + ebx;
    esi = ((eax + (ecx * 1)) + 0x44);
    goto L_00433625;
    L_00433616:
    eax = loc_m4;
    ecx = At<uint32_t>((eax + 4));
    eax = loc_m8;
    eax = eax + ebx;
    esi = ((ecx + (eax * 1)) + 0x44);
    L_00433625:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F29C;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F298;
    At<uint32_t>(g_A9F294) = eax;
    At<uint32_t>(g_A9F298) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_0043368E;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_0043368E:
    edi = (ebx + 0x44);
    if (!ZeroFlag()) goto L_0043369F;
    esi = loc_mC;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = esi + At<uint32_t>(eax);
    goto L_004336AA;
    L_0043369F:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_mC);
    esi = esi + ebx;
    L_004336AA:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433713;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433713:
    edi = (ebx + 0x88);
    if (!ZeroFlag()) goto L_00433727;
    esi = loc_m10;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = esi + At<uint32_t>(eax);
    goto L_00433732;
    L_00433727:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_m10);
    esi = esi + ebx;
    L_00433732:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_0043379B;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_0043379B:
    edi = (ebx + 0xcc);
    if (!ZeroFlag()) goto L_004337AF;
    esi = loc_m14;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = (esi + At<uint32_t>(eax));
    goto L_004337BA;
    L_004337AF:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_m14);
    esi = (esi + ebx);
    L_004337BA:
    ecx = 0x11;
    ebx = ebx + 0x154;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) -= 1;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    if (!ZeroFlag()) goto L_00433520;
    ebx = loc_m4;
    edi = Pop32();
    At<uint32_t>((ebx + 0x2b4)) = 2;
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
// @lift 004337DF branches=0 indirect=0 residual=0
uint32_t alias_of_prng_mod1000_record_shuffle_00433518_004337DF()
{
    uint32_t ebx;

    ebx = Pop32();
    ebx = ebx;
    return {};
    return {};
    return {};
}
// @lift 00433CB0 branches=0 indirect=0 residual=0
uint32_t alias_of_thunk_cisqrt_008F1C06_00433CB0()
{
    uint32_t eax;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    uint32_t sp_4;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((eax + 8));
    fp1 = At<float>(eax);
    fp1 = (fp1 * fp1);
    fp2 = fp0;
    fp0 = (fp0 * fp2);
    fp0 = (fp0 + fp1);
    At<float>((StackPointer() + 4)) = fp0;
    fp3 = BitCastFloat(sp_4);
    st[(ft0 + 7) & 7] = fp3;
    fpu_top = (ft0 + 7) & 7;
    thunk_cisqrt_008F1C06();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp1;
    return eax;
    return eax;
    return eax;
}
// @lift 0046AEE0 branches=0 indirect=0 residual=0 args=2
uint32_t alias_of_helper_clFrameUnionRival_0040FFC0_0046AEE0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    edx = a0;
    esi = ecx;
    ecx = a1;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x14)) = 7;
    At<uint32_t>((esi + 0x10)) = 0;
    ecx = esi;
    At<uint16_t>(esi) = (eax & 0xFFFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    helper_clFrameUnionRival_0040FFC0(edx, ecx, esi);
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00475260 branches=0 indirect=0 residual=0 args=1
uint32_t alias_of_msg_invalid_string_position_004047D0_00475260(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x10)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    At<uint32_t>((esi + 0x14)) = 0xf;
    At<uint8_t>(esi) = (eax & 0xFFu);
    eax = a0;
    eax = eax + 0x558;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    msg_invalid_string_position_004047D0(eax, eax, 0xffffffff, ecx);
    eax = esi;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0047B0F0 branches=1 indirect=0 residual=1 args=1
uint32_t alias_of_helper_clFrameUnionRival_0040FFC0_0047B0F0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = edx;
    esi = (eax + 2);
    L_0047B100:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_0047B100;
    ecx = a0;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    eax = eax;
    ecx = ecx;
    esi = esi;
    helper_clFrameUnionRival_0040FFC0(edx, eax, esi);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0047CC70 branches=4 indirect=0 residual=2
uint32_t alias_of_stl_runtime_00429D30_0047CC70()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = ecx;
    esi = (eax + 1);
    L_0047CC77:
    edx = (edx & ~0xFFu) | (At<uint8_t>(eax) & 0xFFu);
    eax = (eax + 1);
    if (!ZeroFlag()) goto L_0047CC77;
    eax = (eax - esi);
    esi = At<uint32_t>((edi + 0x10));
    ebx = eax;
    eax = esi;
    eax = ebx;
    if (At<uint32_t>((edi + 0x14)) < 0x10) goto L_0047CC97;
    edx = At<uint32_t>(edi);
    goto L_0047CC99;
    L_0047CC97:
    edx = edi;
    L_0047CC99:
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    stl_runtime_00429D30(eax, esi, ebx);
    if (!ZeroFlag()) goto L_0047CCB7;
    if (esi >= ebx) goto L_0047CCB0;
    esi = Pop32();
    eax = (eax | 0xffffffff);
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_0047CCB0:
    eax = (eax ^ eax);
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    L_0047CCB7:
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0047D450 branches=0 indirect=0 residual=0 args=1
uint32_t alias_of_msg_invalid_string_position_004047D0_0047D450(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x10)) = eax;
    At<uint32_t>((esi + 0x14)) = 0xf;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    At<uint8_t>(esi) = (eax & 0xFFu);
    eax = a0;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    msg_invalid_string_position_004047D0(edx, ecx, eax, ecx);
    eax = esi;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0047DF50 branches=0 indirect=0 residual=0
uint32_t alias_of_memset_0047DF50()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = 0x64634b4d;
    At<uint32_t>((eax + 4)) = 0xf47415;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x1c)) = ecx;
    eax = eax + 0x20;
    eax = eax;
    ecx = ecx;
    memset(eax, ecx, 0xf0);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00481113 branches=0 indirect=0 residual=0
uint32_t alias_of_single_call_security_check_cookie_0048111E_00481113()
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = At<uint32_t>(esi);
    eax = (eax ^ eax);
    At<uint16_t>((edx + 0x3c4)) = (eax & 0xFFFFu);
    eax = eax;
    edx = edx;
    single_call_security_check_cookie_0048111E();
    return eax;
    return eax;
}
// @lift 004BB123 branches=0 indirect=1 residual=0
uint32_t alias_of_fnptr_addr_taken_004bb0f2_004BB120_004BB123()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x4bb15e, 0x4bb153, 0x4bb147, eax, 0);
    return eax;
}
// @lift 004BD5AC branches=0 indirect=1 residual=0
uint32_t alias_of_fnptr_addr_taken_004bd572_004BD5A0_004BD5AC()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x4bd5f7, 0x4bd5e9, 0x4bd5dd, eax, esi);
    return eax;
}
// @lift 004BD720 branches=0 indirect=1 residual=0 args=2
uint32_t alias_of_iostream_state_buffer_copy_004BD720(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, edx, eax, esi, 0x4bd767, eax);
    return eax;
}
// @lift 004BD885 branches=1 indirect=0 residual=0
uint32_t alias_of_streambuf_write_loop_004BD836_004BD885()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t loc_m14;
    uint32_t loc_m1C;

    if (eax != 0xffffffff) goto L_004BD893;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = (loc_m14 | 4);
    ebx = ebx;
    single_call_004BD7BD_004BD7A7();
    L_004BD893:
    ebx = ebx + 0xffffffff;
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = (loc_m1C + 0xffffffff + (CarryFlag() ? 1 : 0));
    ebx = ebx;
    streambuf_write_loop_004BD836();
    return eax;
    return eax;
}
// @lift 005E1F90 branches=0 indirect=0 residual=0
uint32_t alias_of_3_component_vector_subtract_00410140_005E1F90()
{
    uint32_t eax;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    uint32_t loc_m4;
    double st[8];

    eax = (StackFrameBase() + 0xfffffff0);
    eax = eax;
    fn_3_component_vector_subtract_00410140(eax);
    ft0 = fpu_top;
    fp0 = At<float>((eax + 4));
    fp1 = At<float>(eax);
    fp2 = At<float>((eax + 8));
    fp3 = fp1;
    fp1 = (fp1 * fp3);
    fp4 = fp0;
    fp0 = (fp0 * fp4);
    fp0 = (fp0 + fp1);
    fp2 = (fp2 * fp2);
    fp0 = (fp0 + fp2);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp5 = BitCastFloat(loc_m4);
    st[(ft0 + 7) & 7] = fp5;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005E7870 branches=0 indirect=0 residual=0 args=1
uint32_t hash_key_copy_005E7870(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    edi = ecx;
    esi = a0;
    eax = At<uint32_t>(edi);
    At<uint32_t>(esi) = eax;
    ebx = (edi + 4);
    eax = (esi + 4);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_stl_runtime_00403BA0_005E7910(eax, ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    ecx = loc_m10;
    ebx = (ebx + 0xc);
    ecx = ecx + 0xc;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_stl_runtime_00403BA0_005E7910(ecx, ebx);
    edi = edi + 0x1c;
    ebx = (esi + 0x1c);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_stl_runtime_00403BA0_005E7910(ebx, edi);
    edi = (edi + 0xc);
    ebx = ebx + 0xc;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_stl_runtime_00403BA0_005E7910(ebx, edi);
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E7910 branches=0 indirect=0 residual=0 args=2
uint32_t alias_of_stl_runtime_00403BA0_005E7910(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = a0;
    edi = (edi ^ edi);
    At<uint32_t>((esi + 4)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0xc, eax, edi, esi, ebx, eax, g_8F5748, 0xffffffff);
    bad_alloc__vtable_init_005E79A0();
    At<uint32_t>(esi) = eax;
    At<uint32_t>(eax) = eax;
    eax = At<uint32_t>(esi);
    At<uint32_t>((eax + 4)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = At<uint32_t>(esi);
    ecx = At<uint32_t>(eax);
    eax = a1;
    eax = At<uint32_t>(eax);
    edi = a0;
    edx = At<uint32_t>(eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_length_error_005E83F0(esi, ecx, edx, eax, edi);
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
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
// @lift 005EE2E0 branches=0 indirect=0 residual=3 args=2
uint32_t alias_of_fpu_leaf_00899840_005EE2E0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ecx = 0x10;
    esi = edx;
    edi = eax;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    esi = a0;
    ecx = 0x10;
    edi = (eax + 0x40);
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    esi = a1;
    ebx = (eax + 0x80);
    ecx = 0x10;
    edi = ebx;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_00899840(edi, esi, ebx);
    eax = (eax + 0x40);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_00899840();
    eax = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_00899840();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9880 branches=0 indirect=0 residual=0
uint32_t alias_of_network_seen_in_caller_cluster_00464670_005F9880()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 0x1c0)) = 3;
    At<uint8_t>((eax + 0x1ac)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x1b0)) = ecx;
    At<uint32_t>((eax + 0x1bc)) = ecx;
    ecx = ecx;
    network_seen_in_caller_cluster_00464670(g_9B508C);
    ecx = Pop32();
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 006054DB branches=0 indirect=1 residual=0
uint32_t alias_of_single_call_00605465_0060544F_006054DB()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, eax);
    return eax;
}
// @lift 0060C440 branches=0 indirect=0 residual=0
uint32_t alias_of_memset_0060C440()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    ebx = (ebx ^ ebx);
    esi = ecx;
    eax = eax;
    ebx = ebx;
    esi = esi;
    memset(esi, ebx, 0x2c, esi, ebx);
    At<uint32_t>(esi) = ebx;
    At<uint32_t>((esi + 4)) = ebx;
    At<uint32_t>((esi + 8)) = ebx;
    At<uint32_t>((esi + 0x14)) = ebx;
    At<uint32_t>((esi + 0x18)) = ebx;
    At<uint16_t>((esi + 0x1c)) = (ebx & 0xFFFFu);
    At<uint32_t>((esi + 0x20)) = ebx;
    eax = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006113E0 branches=1 indirect=0 residual=1 args=2
uint32_t alias_of_msg_invalid_string_position_00611410_006113E0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = edx;
    esi = (eax + 1);
    L_006113F0:
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(eax) & 0xFFu);
    eax = (eax + 1);
    if (!ZeroFlag()) goto L_006113F0;
    eax = eax - esi;
    eax = a1;
    eax = a0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    msg_invalid_string_position_00611410(eax, edx, eax, esi);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00612400 branches=1 indirect=0 residual=0
uint32_t alias_of_alias_of_uses_crt_005E3880_005E3E60_00612400()
{
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    esi = At<uint32_t>((edi + 0x48));
    if ((esi & esi) == 0) goto L_00612417;
    esi = esi;
    edi = edi;
    alias_of_uses_crt_005E3880_005E3E60(edi, esi);
    At<uint32_t>((edi + 0x48)) = 0;
    L_00612417:
    edi = Pop32();
    esi = Pop32();
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 00658F50 branches=0 indirect=1 residual=0 this=ecx
uint32_t alias_of_car_state_slot_array_get_00658F50(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 0x658f69, esi);
    return eax;
}
// @lift 0068B0D0 branches=1 indirect=0 residual=0
uint32_t alias_of_draw_object_transform_0068B0D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    double fp0;
    double fp1;

    edi = eax;
    if (At<uint8_t>((edi + 0x168)) == 0) goto L_0068B11B;
    fp0 = At<float>((edi + 0x164));
    eax = At<uint8_t>((edi + 0x15d));
    ecx = At<uint8_t>((edi + 0x15c));
    edx = At<uint32_t>((edi + 0x158));
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = At<float>((edi + 0x160));
    At<float>(StackPointer()) = fp1;
    edx = At<uint32_t>((edi + 0x154));
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    draw_object_transform(edx, ecx, eax, edi);
    At<uint8_t>((edi + 0x168)) = 0;
    L_0068B11B:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0069E570 branches=1 indirect=0 residual=0
uint32_t alias_of_msg_test_0069E5C0_0069E570()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    edx = 3;
    eax = g_EB9184;
    ecx = (ecx ^ ecx);
    L_0069E580:
    At<uint32_t>((eax + 0xfffffffc)) = ecx;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = 0xffffffff;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint8_t>((eax + 0xc)) = 1;
    At<uint32_t>((eax + 0xffffffdc)) = ecx;
    At<uint32_t>((eax + 0xffffffe0)) = ecx;
    At<uint32_t>((eax + 0xffffffe4)) = ecx;
    At<uint32_t>((eax + 0xffffffe8)) = ecx;
    At<uint32_t>((eax + 0xffffffec)) = ecx;
    At<uint32_t>((eax + 0xfffffff0)) = ecx;
    At<uint32_t>((eax + 0xfffffff4)) = ecx;
    At<uint32_t>((eax + 0xfffffff8)) = ecx;
    eax = eax + 0x34;
    edx = edx - 1;
    if ((int32_t)edx >= 0) goto L_0069E580;
    eax = eax;
    ecx = ecx;
    edx = edx;
    msg_test_0069E5C0();
    eax = g_EB9160;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0069FCA0 branches=2 indirect=0 residual=1 args=1
uint32_t alias_of_log_printf_va_0069FCA0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;

    eax = g_EAEE5C;
    ecx = At<uint32_t>((eax + 0x276c));
    if ((int32_t)(ecx & ecx) < 0) goto L_0069FCCD;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_0069FCCD;
    eax = 2;
    eax = eax;
    ecx = ecx;
    log_printf_va(g_9D9F70);
    eax = eax;
    ecx = ecx;
    return eax;
    L_0069FCCD:
    ecx = a0;
    At<uint32_t>((eax + 0x276c)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 006BF800 branches=0 indirect=1 residual=0
uint32_t alias_of_pool_commit_range_006BF800()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x6bf81e, edi, esi);
    return eax;
}
// @lift 006CA0A0 branches=1 indirect=0 residual=0 this=ecx
uint32_t alias_of_crt_allshl_008F1B90_006CA0A0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = 1;
    edx = (edx ^ edx);
    eax = eax;
    self = self;
    edx = edx;
    crt_allshl_008F1B90();
    self = g_EC29F4;
    self = At<uint32_t>((self + 4));
    eax = (eax & At<uint32_t>((self + 0x40)));
    edx = (edx & At<uint32_t>((self + 0x44)));
    eax = (eax | edx) - 4;
    if ((eax | edx) == 0) goto L_006CA0CC;
    eax = 1;
    edx = (edx ^ edx);
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_006CA0CC:
    eax = (eax ^ eax);
    edx = (edx ^ edx);
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006CAEB0 branches=3 indirect=0 residual=2 this=ecx
uint32_t alias_of_alias_of_input_state_test_006CB150_006CAEB0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (At<uint32_t>((self + 0xc)) == 0) goto L_006CAED8;
    eax = g_EC29F4;
    edx = At<uint32_t>((eax + 0x10));
    if (!ZeroFlag()) goto L_006CAED6;
    eax = eax;
    edx = edx;
    alias_of_input_state_test_006CB150(self);
    if (!ZeroFlag()) goto L_006CAED6;
    eax = eax;
    edx = edx;
    return eax;
    L_006CAED6:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    L_006CAED8:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006CAEE0 branches=3 indirect=0 residual=2 this=ecx
uint32_t alias_of_alias_of_input_state_test_006CB190_006CAEE0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (At<uint32_t>((self + 0xc)) == 0) goto L_006CAF08;
    eax = g_EC29F4;
    edx = At<uint32_t>((eax + 0x10));
    if (!ZeroFlag()) goto L_006CAF06;
    eax = eax;
    edx = edx;
    alias_of_input_state_test_006CB190(self);
    if (!ZeroFlag()) goto L_006CAF06;
    eax = eax;
    edx = edx;
    return eax;
    L_006CAF06:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    L_006CAF08:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006CB040 branches=0 indirect=1 residual=0
uint32_t alias_of_input_device_flag_query_006CB040()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, 0x6cb070, esi);
    return eax;
}
// @lift 006CB150 branches=4 indirect=0 residual=3 this=ecx
uint32_t alias_of_input_state_test_006CB150(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (At<uint32_t>((self + 0xc)) == 0) goto L_006CB18A;
    edx = g_EC29F4;
    eax = At<uint32_t>((edx + 4));
    eax = At<uint32_t>((eax + 0x48));
    eax = (eax & 4);
    self = (self ^ self);
    eax = (eax | self);
    if (!ZeroFlag()) goto L_006CB188;
    self = (eax + 9);
    eax = eax;
    self = self;
    edx = edx;
    input_state_test();
    if (!ZeroFlag()) goto L_006CB188;
    self = 0x15;
    eax = eax;
    self = self;
    edx = edx;
    input_state_test();
    if (!ZeroFlag()) goto L_006CB188;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_006CB188:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    L_006CB18A:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006CB190 branches=4 indirect=0 residual=3 this=ecx
uint32_t alias_of_input_state_test_006CB190(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (At<uint32_t>((self + 0xc)) == 0) goto L_006CB1CA;
    edx = g_EC29F4;
    eax = At<uint32_t>((edx + 4));
    eax = At<uint32_t>((eax + 0x48));
    eax = (eax & 8);
    self = (self ^ self);
    eax = (eax | self);
    if (!ZeroFlag()) goto L_006CB1C8;
    self = (eax + 8);
    eax = eax;
    self = self;
    edx = edx;
    input_state_test();
    if (!ZeroFlag()) goto L_006CB1C8;
    self = 0x14;
    eax = eax;
    self = self;
    edx = edx;
    input_state_test();
    if (!ZeroFlag()) goto L_006CB1C8;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_006CB1C8:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    L_006CB1CA:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006F3B50 branches=0 indirect=1 residual=0
uint32_t alias_of_helper_clMemorialPhotoAnimation_007BE800_006F3B50()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x6f3b5c, esi);
    return {};
}
// @lift 006FE680 branches=1 indirect=0 residual=0
uint32_t alias_of_std_string_assign_006FE680()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    ecx = (esi + 4);
    At<uint32_t>((ecx + 0x10)) = 0;
    if (At<uint32_t>((esi + 0x18)) < 0x10) goto L_006FE694;
    eax = At<uint32_t>(ecx);
    goto L_006FE696;
    L_006FE694:
    eax = ecx;
    L_006FE696:
    At<uint8_t>(eax) = 0;
    eax = eax;
    ecx = ecx;
    std_string_assign(g_99CEA0, 0);
    At<uint32_t>((esi + 0x20)) = 0;
    At<uint32_t>((esi + 0x24)) = 0;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0071D420 branches=2 indirect=0 residual=1
uint32_t alias_of_helper_clCourseSelectScene_006F9C80_0071D420()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    if (At<uint8_t>(g_netSyncFlag) == 0) goto L_0071D432;
    eax = At<uint32_t>(g_netSyncObject);
    if (!ZeroFlag()) goto L_0071D435;
    L_0071D432:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    L_0071D435:
    esi = g_A7AF18;
    edi = At<uint32_t>((eax + 4));
    eax = eax;
    esi = esi;
    edi = edi;
    helper_clCourseSelectScene_006F9C80(edi, esi);
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0071DAA0 branches=2 indirect=0 residual=0 args=1
uint32_t alias_of_asset_boot_limit_bin_004681D0_0071DAA0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC2A00;
    if ((int32_t)At<uint32_t>((eax + 0x2c)) < (int32_t)3) goto L_0071DAB2;
    At<uint8_t>((StackFrameBase() + 8)) = 1;
    L_0071DAB2:
    eax = g_EC2A0C;
    if ((eax & eax) == 0) goto L_0071DAC6;
    edx = a0;
    eax = eax;
    edx = edx;
    asset_boot_limit_bin_004681D0(eax, edx, ecx);
    L_0071DAC6:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0071DAD0 branches=2 indirect=0 residual=1
uint32_t alias_of_net_state_active_3_8_0071DAD0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = g_EC29FC;
    eax = eax;
    ecx = ecx;
    net_state_active_3_8(eax, ecx);
    if (!ZeroFlag()) goto L_0071DAF1;
    eax = g_EC2A0C;
    if ((eax & eax) == 0) goto L_0071DAF1;
    eax = (eax & ~0xFFu) | (At<uint8_t>((eax + 0xdb0)) & 0xFFu);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_0071DAF1:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007206E0 branches=4 indirect=0 residual=0 args=1
uint32_t alias_of_network_sync_state_query_007206E0(uint32_t a0)
{
    uint32_t eax;
    uint32_t esi;

    if (At<uint8_t>(esi) != 0) goto L_007206EE;
    L_007206E8:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    L_007206EE:
    eax = eax;
    network_sync_state_query();
    if ((int32_t)eax <= (int32_t)1) goto L_007206E8;
    if (At<uint8_t>((esi + 0x58)) == 0) goto L_0072070F;
    eax = At<uint32_t>((esi + 0x5c));
    if (eax != a0) goto L_0072070F;
    eax = 1;
    eax = eax;
    return eax;
    L_0072070F:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00739D50 branches=1 indirect=0 residual=0
uint32_t alias_of_uses_crt_005E3880_00739D50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = At<uint32_t>((esi + 0xc0));
    eax = eax;
    ecx = ecx;
    uses_crt_005E3880(eax);
    eax = At<uint32_t>((esi + 8));
    ecx = (ecx ^ ecx);
    if (eax == ecx) goto L_00739D68;
    At<uint8_t>((eax + 0x18)) = (ecx & 0xFFu);
    L_00739D68:
    At<uint32_t>((esi + 0xc4)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0074E84C branches=0 indirect=0 residual=0 args=3
uint32_t alias_of_addr_taken_0074E830_0074E84C(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    ecx = a2;
    edx = a2;
    eax = At<uint32_t>((edi + 4));
    edx = a1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mem_copy_0074F210(edx, ecx);
    ecx = At<uint32_t>((edi + 4));
    ebx = (ebx + (ebx * 2));
    ebx = (4 << 4);
    eax = (ebx + (ecx * 1));
    ecx = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_mem_copy_0074F240_0074EBB0(ecx);
    At<uint32_t>((edi + 4)) = At<uint32_t>((edi + 4)) + ebx;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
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
// @lift 0074E87A branches=0 indirect=0 residual=0
uint32_t alias_of_addr_taken_0074E830_0074E87A()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 0074EBB0 branches=2 indirect=0 residual=2 args=1
uint32_t alias_of_mem_copy_0074F240_0074EBB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    (void)_p; // written only
    ebx = a0;
    edi = ecx;
    esi = eax;
    if (edi == ebx) goto L_0074EBF1;
    if (ebx == esi) goto L_0074EBF1;
    eax = ebx;
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mem_copy_0074F240(edi, esi, edi, esi, ebx);
    esi = esi - ebx;
    eax = 0x2aaaaaab;
    _p = ((int64_t)(int32_t)eax * esi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = ((uint32_t)((int32_t)3 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = eax + edx;
    eax = (eax + (eax * 2));
    eax = (4 << 4);
    eax = eax + edi;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0074EBF1:
    eax = edi;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00758343 branches=0 indirect=0 residual=0 this=ecx
uint32_t alias_of_msg_errorcode_d_00758120_00758343(uint32_t self)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    eax = eax;
    self = self;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_id_save_007D58F0();
    At<uint32_t>((edi + 0x2c)) = 0;
    eax = g_EAEE5C;
    At<uint32_t>((eax + 0x2768)) = 2;
    self = At<uint32_t>(g_sceneManager);
    At<uint8_t>((self + 0xc5)) = 1;
    goto L_007583B8;
    L_007583B8:
    eax = At<uint32_t>((ebx + 0x1178));
    self = g_EAEE5C;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>((self + 0x2770)) = eax;
    ebx = Pop32();
    eax = eax;
    self = self;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0076E5A6 branches=1 indirect=0 residual=0 args=2
uint32_t alias_of_0076E547_0076E5A6(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    ecx = a1;
    esi = eax;
    At<uint32_t>((edi + 0x48)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    draw_obj_init_from_names(ecx, ebx, 4, ebx, 1, ebx);
    edi = At<uint32_t>((edi + 0x48));
    eax = At<uint32_t>(edi);
    if (eax == 0) goto L_0076E5CE;
    At<uint32_t>((eax + 0x134)) = 2;
    L_0076E5CE:
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = loc_m4 + 4;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) -= 1;
    clWaterRipple__vector_grow_0076E4F0();
    edx = a0;
    edi = Pop32();
    esi = Pop32();
    At<uint8_t>((edx + 0x244)) = (ebx & 0xFFu);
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
// @lift 0076FA30 branches=3 indirect=0 residual=1 args=4
uint32_t alias_of_d3d10_resource_effect_registry_00408810_0076FA30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = a3;
    if (!ZeroFlag()) goto L_0076FA43;
    eax = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_0076FA43:
    if (At<uint8_t>((eax + 4)) != 0) goto L_0076FA72;
    ecx = a1;
    eax = a0;
    edx = a2;
    At<uint32_t>(g_EAB89C) = ecx;
    ecx = g_EAD0B0;
    At<uint32_t>(g_EABAA8) = eax;
    At<uint32_t>(g_EABAA4) = edx;
    if ((ecx & ecx) == 0) goto L_0076FA72;
    eax = eax;
    ecx = ecx;
    edx = edx;
    d3d10_resource_effect_registry_00408810();
    L_0076FA72:
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00799500 branches=1 indirect=0 residual=0
uint32_t alias_of_refcount_pair_array_release_00799500()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>((edi + 0x304));
    ecx = (eax + 1);
    At<uint32_t>((edi + 0x304)) = ecx;
    if ((int32_t)ecx < (int32_t)2) goto L_0079951F;
    At<uint32_t>((edi + 0x304)) = 1;
    L_0079951F:
    eax = (eax + (eax * 2));
    eax = (7 << 4);
    ecx = ((eax + (edi * 1)) + 4);
    eax = At<uint32_t>((edi + 0x304));
    edx = (eax + (eax * 2));
    edx = (7 << 4);
    esi = ((edx + (edi * 1)) + 4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    refcount_pair_array_release(ecx, esi);
    eax = At<uint32_t>((edi + 0x304));
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007A7095 branches=0 indirect=1 residual=0 args=1
uint32_t alias_of_msg_sw_panel_007A6FC0_007A7095(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x7a7127, eax, 0x7a70c7, eax, edx, 0x7a70a1, ebx);
    return eax;
}
// @lift 007BE780 branches=2 indirect=0 residual=0
uint32_t alias_of_operator_new_007BE780()
{
    uint32_t eax;
    uint32_t esi;

    esi = At<uint32_t>(g_sceneManager);
    if (At<uint32_t>((esi + 0x90)) != 0) goto L_007BE7BA;
    eax = eax;
    esi = esi;
    operator_new(8, esi);
    if ((eax & eax) == 0) goto L_007BE7B2;
    At<uint16_t>(eax) = 0;
    At<uint32_t>((eax + 4)) = 0;
    At<uint32_t>((esi + 0x90)) = eax;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    L_007BE7B2:
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x90)) = eax;
    L_007BE7BA:
    eax = At<uint32_t>((esi + 0x90));
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007BF580 branches=0 indirect=1 residual=0
uint32_t alias_of_log_printf_va_007BF580()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(g_943190, ecx, g_9FC65C, 0x7bf598, eax, StackFrameBase());
    return eax;
}
// @lift 007BF630 branches=0 indirect=1 residual=0
uint32_t alias_of_log_printf_va_007BF630()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943190, ecx, g_9FC670, 0x7bf64f, eax, esi, StackFrameBase());
    return eax;
}
// @lift 007E74D1 branches=1 indirect=0 residual=0
uint32_t alias_of_007E74CD_007E74D1()
{
    uint32_t eax;
    uint32_t edi;

    eax = (edi + 0xa4);
    edi = Pop32();
    if (At<uint32_t>((edi + 0xb8)) < 0x10) goto L_007E74E3;
    eax = At<uint32_t>(eax);
    L_007E74E3:
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 007E74E1 branches=0 indirect=0 residual=0
uint32_t alias_of_007E74D1_007E74E1()
{
    uint32_t eax;

    eax = At<uint32_t>(eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007E7EC0 branches=0 indirect=1 residual=0
uint32_t alias_of_notify_state_end_007E7EC0()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, edx, 2, 0x7e7ecd);
    return {};
}
// @lift 007E9440 branches=6 indirect=0 residual=0
uint32_t alias_of_network_sync_state_query_007E9440()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    if (At<uint32_t>(g_sceneManager) != 0) goto L_007E944C;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    L_007E944C:
    eax = At<uint32_t>(g_sequenceManager);
    if ((eax & eax) == 0) goto L_007E945C;
    edi = At<uint32_t>((eax + 0x3c));
    goto L_007E945F;
    L_007E945C:
    edi = (edi | 0xffffffff);
    L_007E945F:
    esi = g_EAEE74;
    if (At<uint8_t>(esi) == 0) goto L_007E947F;
    eax = eax;
    esi = esi;
    edi = edi;
    network_sync_state_query(edi, esi);
    if ((int32_t)eax <= (int32_t)1) goto L_007E947F;
    if (At<uint8_t>((esi + 0x58)) == 0) goto L_007E9484;
    if (At<uint32_t>((esi + 0x5c)) != edi) goto L_007E9484;
    L_007E947F:
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    L_007E9484:
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008101C9 branches=0 indirect=0 residual=0 args=662
uint32_t mid_entry_of_0080F370_008101C9(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a661)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = g_EC2A08;
    edx = At<uint32_t>((eax + 4));
    ecx = 1;
    At<uint32_t>((edx + 0xc)) = ecx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((edx + 0x10)) = ecx;
    edx = At<uint32_t>((esi + 0x14));
    At<uint32_t>((eax + 0x10)) = edx;
    edx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((eax + 8)) = edx;
    edx = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((eax + 0xc)) = edx;
    edx = At<uint32_t>((eax + 4));
    ecx = (ecx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    At<uint8_t>(edx) = (ecx & 0xFFu);
    ecx = a661;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = (ecx ^ StackPointer());
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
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
// @lift 00823A05 branches=1 indirect=0 residual=0
uint32_t alias_of_msg_getnetworkparams_failed_2_008264F0_00823A05()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_getnetworkparams_failed_2_008264F0(esi);
    eax = At<uint32_t>((esi + 0x44));
    edi = Pop32();
    ebx = Pop32();
    if ((int32_t)eax <= (int32_t)edi) goto L_00823A18;
    eax = eax - 1;
    At<uint32_t>((esi + 0x44)) = eax;
    L_00823A18:
    esi = Pop32();
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00830BBB branches=8 indirect=0 residual=2
uint32_t alias_of_mid_entry_of_008303D0_00830BB9_00830BBB()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m8;
    uint32_t loc_mC;

    edx = g_EC29F4;
    eax = At<uint32_t>((edx + 0x10));
    if ((At<uint8_t>((eax + 0x80)) & 0x10) == 0) goto L_00830C7F;
    ecx = At<uint32_t>((ebx + 0x10));
    At<uint32_t>(((ebx + (ecx * 4)) + 0x20)) = (At<uint32_t>(((ebx + (ecx * 4)) + 0x20)) + 1);
    eax = ((ebx + (ecx * 4)) + 0x20);
    eax = At<uint32_t>((ebx + 0x10));
    edx = At<uint32_t>(((ebx + (eax * 4)) + 0x20));
    At<uint32_t>(((ebx + (eax * 4)) + 0x20)) = esi;
    eax = At<uint32_t>((ebx + 0x10));
    eax = eax - esi;
    if (eax == esi) goto L_00830C38;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_00830C7F;
    eax = g_EAD0C8;
    if (eax == esi) goto L_00830C7F;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    linked_list_set_state_3_00806BD0();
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
    L_00830C38:
    eax = At<uint32_t>((ebx + 0x20));
    if (!ZeroFlag()) goto L_00830C78;
    eax = At<uint32_t>((ebx + 0x14));
    if (eax == esi) goto L_00830C4C;
    if (eax != 3) goto L_00830C7F;
    L_00830C4C:
    eax = loc_m8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    helper_clTestModeMenuRWVender_00604C50();
    ecx = (ecx ^ ecx);
    edx = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x4_00601AD0();
    eax = loc_mC;
    At<uint32_t>((ebx + 0x14)) = 1;
    At<uint32_t>((ebx + 0x18)) = esi;
    At<uint8_t>((eax + 0x210)) = 0;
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
    L_00830C78:
    if (eax != esi) goto L_00830C7F;
    At<uint32_t>((ebx + 0x14)) = esi;
    L_00830C7F:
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
// @lift 0083B020 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B020()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b03c, g_EABAAC, 0x83b026, esi);
    return {};
}
// @lift 0083B0A0 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B0A0()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b0bc, g_EABAAC, 0x83b0a6, esi);
    return {};
}
// @lift 0083B0E0 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B0E0()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b0fc, g_EABAAC, 0x83b0e6, esi);
    return {};
}
// @lift 0083B120 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B120()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b13c, g_EABAAC, 0x83b126, esi);
    return {};
}
// @lift 0083B160 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B160()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b17c, g_EABAAC, 0x83b166, esi);
    return {};
}
// @lift 0083B210 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B210()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b22c, g_EABAAC, 0x83b216, esi);
    return {};
}
// @lift 0083B2D0 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B2D0()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b2f2, g_EABAAC, 0x83b2dc, esi, StackFrameBase());
    return {};
}
// @lift 0083B320 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B320()
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b340, g_EABAAC, 0x83b32a, esi, ecx, StackFrameBase());
    return {};
}
// @lift 0083B3B0 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B3B0()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b3cc, g_EABAAC, 0x83b3b6, esi);
    return {};
}
// @lift 0083B3F0 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B3F0()
{
    uint32_t ebx;
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b40d, g_EABAAC, 0x83b3f7, esi, ebx);
    return {};
}
// @lift 0083B520 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B520()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b53c, g_EABAAC, 0x83b526, esi);
    return {};
}
// @lift 0083B560 branches=0 indirect=1 residual=0
uint32_t alias_of_lazy_singleton_getter_0083B560()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b57c, g_EABAAC, 0x83b566, esi);
    return {};
}
// @lift 0083EC50 branches=17 indirect=0 residual=1 args=2
uint32_t sprite_ui__helper_0083EC50(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a1;
    if ((esi & esi) == 0) goto L_0083ECE2;
    eax = At<uint32_t>(edi);
    if (At<uint32_t>(esi) != eax) goto L_0083ECE2;
    if (!ZeroFlag()) goto L_0083EC9F;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    alias_of_lazy_singleton_getter_0083B0A0();
    if ((eax & eax) == 0) goto L_0083ECE2;
    ebx = a0;
    if ((ebx & ebx) == 0) goto L_0083EC82;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    alias_of_lazy_singleton_getter_0083B0A0();
    if (ebx != eax) goto L_0083ECE2;
    L_0083EC82:
    eax = At<uint32_t>((esi + 4));
    if (eax != At<uint32_t>((edi + 4))) goto L_0083ECE2;
    ecx = At<uint32_t>((esi + 8));
    if (ecx != At<uint32_t>((edi + 8))) goto L_0083ECE2;
    edx = At<uint32_t>((esi + 0x10));
    if (edx != At<uint32_t>((edi + 0x10))) goto L_0083ECE2;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_0083EC9F:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    alias_of_lazy_singleton_getter_0083B0E0();
    if ((eax & eax) == 0) goto L_0083ECE2;
    if ((ebx & ebx) == 0) goto L_0083ECB5;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    alias_of_lazy_singleton_getter_0083B0E0();
    if (ebx != eax) goto L_0083ECE2;
    L_0083ECB5:
    eax = At<uint32_t>((esi + 4));
    if (eax != At<uint32_t>((edi + 4))) goto L_0083ECE2;
    ecx = At<uint32_t>((esi + 8));
    if (ecx != At<uint32_t>((edi + 8))) goto L_0083ECE2;
    edx = At<uint32_t>((esi + 0x4c));
    if (edx != At<uint32_t>((edi + 0x4c))) goto L_0083ECE2;
    eax = At<uint32_t>((esi + 0x2c));
    if (eax != At<uint32_t>((edi + 0x2c))) goto L_0083ECE2;
    ecx = At<uint32_t>((esi + 0x30));
    if (ecx != At<uint32_t>((edi + 0x30))) goto L_0083ECE2;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_0083ECE2:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008481F0 branches=0 indirect=1 residual=0
uint32_t alias_of_set_field_0x90_008483A0_008481F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x84822a, eax, 0x848218, eax, 0x848204, eax, edi, esi);
    return eax;
}
// @lift 00849890 branches=0 indirect=0 residual=0 args=7
uint32_t alias_of_screen_label_append_00849890(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = a3;
    edx = a4;
    eax = StackPointer();
    At<uint32_t>(eax) = ecx;
    ecx = a5;
    At<uint32_t>((eax + 4)) = edx;
    edx = a6;
    At<uint32_t>((eax + 8)) = ecx;
    ecx = a1;
    At<uint32_t>((eax + 0xc)) = edx;
    eax = a2;
    edx = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    screen_label_append(eax, 0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0084A6D0 branches=1 indirect=0 residual=1 args=1
uint32_t alias_of_helper_clItemCharaKanban_0084AF40_0084A6D0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    if (!ZeroFlag()) goto L_0084A6DD;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_0084A6DD:
    eax = a0;
    ecx = At<uint32_t>(eax);
    edx = (StackFrameBase() + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    helper_clItemCharaKanban_0084AF40(edx, eax, ecx, ecx);
    eax = (eax & 0xFFu);
    eax = 0 - eax;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = (eax & a0);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00854240 branches=0 indirect=1 residual=0
uint32_t alias_of_helper_SerialControlerWindows_00853AF0_00854240()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x85425d, 0x85424c, esi);
    return {};
}
// @lift 0085DC10 branches=1 indirect=0 residual=0
uint32_t alias_of_vec3_transform_perspective_0085DC10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    if ((At<uint8_t>((esi + 0x29c)) & 2) == 0) goto L_0085DC4F;
    ecx = (esi + 0x28c);
    edx = (StackFrameBase() + 0xfffffff4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    vec3_transform_perspective(eax);
    ecx = At<uint32_t>(eax);
    At<uint32_t>((esi + 0x2e0)) = ecx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((esi + 0x2e4)) = edx;
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>((esi + 0x2e8)) = eax;
    At<uint8_t>((esi + 0x29c)) = (At<uint8_t>((esi + 0x29c)) & 0xfd);
    L_0085DC4F:
    eax = (esi + 0x2e0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00866B00 branches=3 indirect=0 residual=0 args=1
uint32_t alias_of_mem_copy_0085B1B0_00866B00(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    esi = ecx;
    edi = eax;
    if (esi == ebx) goto L_00866B30;
    L_00866B11:
    if ((edi & edi) == 0) goto L_00866B1E;
    edx = esi;
    eax = edi;
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mem_copy_0085B1B0(edi, esi, ebx);
    L_00866B1E:
    esi = (esi + 0xd4);
    edi = (edi + 0xd4);
    if (esi != ebx) goto L_00866B11;
    eax = edi;
    L_00866B30:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00870700 branches=0 indirect=1 residual=0 args=5
uint32_t alias_of_d3d10_resource_loader_a_00870700(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, ecx, ecx, edx, ecx, edx, 0x1d, ecx, 0x870708, StackFrameBase());
    return eax;
}
// @lift 008740C0 branches=0 indirect=0 residual=0 args=1
uint32_t alias_of_3_component_vector_add_0040F9C0_008740C0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m4;

    ecx = At<uint32_t>(eax);
    esi = At<uint32_t>((ecx + 0x6c));
    ecx = a0;
    esi = esi + 0x4c;
    eax = (StackFrameBase() + 0xfffffff4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    fn_3_component_vector_add_0040F9C0(esi, esi);
    edx = loc_mC;
    eax = loc_m8;
    ecx = loc_m4;
    At<uint32_t>(esi) = edx;
    At<uint32_t>((esi + 4)) = eax;
    At<uint32_t>((esi + 8)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00879CB0 branches=0 indirect=0 residual=0
uint32_t alias_of_3_component_vector_add_0040F9C0_00879CB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    double fp0;

    fp0 = 0.0;
    At<float>((esi + 8)) = fp0;
    At<float>((esi + 4)) = fp0;
    eax = (StackFrameBase() + 0xfffffff4);
    At<float>(esi) = fp0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    fn_3_component_vector_add_0040F9C0(eax);
    ecx = At<uint32_t>(eax);
    At<uint32_t>(esi) = ecx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((esi + 4)) = edx;
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>((esi + 8)) = eax;
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0087D550 branches=0 indirect=0 residual=0
uint32_t alias_of_vector_length_normalize_0040FA40_0087D550()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    eax = At<uint32_t>((eax + 0x6c));
    esi = ecx;
    ecx = At<uint32_t>((eax + 0x1c));
    At<uint32_t>(esi) = ecx;
    edx = At<uint32_t>((eax + 0x20));
    At<uint32_t>((esi + 4)) = edx;
    eax = At<uint32_t>((eax + 0x24));
    At<uint32_t>((esi + 8)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    vector_length_normalize_0040FA40(esi);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    eax = esi;
    esi = Pop32();
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008864B0 branches=1 indirect=0 residual=0 args=2
uint32_t alias_of_std_map_get_or_insert_008864B0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((eax + 0xd4));
    if ((eax & eax) == 0) goto L_008864DB;
    edx = a0;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edx;
    edx = At<uint32_t>((eax + 4));
    ecx = (ecx + (ecx * 2));
    eax = ((edx + (ecx * 8)) + 8);
    edx = (StackFrameBase() + 0xfffffffc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    std_map_get_or_insert(ecx);
    ecx = a1;
    At<uint32_t>(eax) = ecx;
    L_008864DB:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008A8E50 branches=2 indirect=0 residual=0 args=1
uint32_t alias_of_msg_invalid_string_position_004047D0_008A8E50(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    esi = ecx;
    edi = eax;
    if (esi == ebx) goto L_008A8E8F;
    L_008A8E61:
    ecx = edi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_invalid_string_position_004047D0(esi, 0, 0xffffffff, edi, esi, ebx);
    eax = (esi + 0x1c);
    ecx = (edi + 0x1c);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_invalid_string_position_004047D0(eax, 0, 0xffffffff);
    ecx = At<uint32_t>((esi + 0x38));
    At<uint32_t>((edi + 0x38)) = ecx;
    esi = (esi + 0x3c);
    edi = (edi + 0x3c);
    if (esi != ebx) goto L_008A8E61;
    eax = edi;
    L_008A8E8F:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B2760 branches=0 indirect=1 residual=0
uint32_t alias_of_network_record_clear_008B2760()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8b277e, edi, esi, ebx);
    return {};
}
// @lift 008B6B06 branches=2 indirect=0 residual=0 args=1
uint32_t alias_of_std_sputc_008B696F_008B6B06(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = edi;
    esi = ecx;
    ecx = At<uint32_t>((esi + 4));
    if ((ecx & ecx) == 0) goto L_008B6B27;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_sputc_008B696F(a0, esi);
    ecx = 0xffff;
    if ((ecx & 0xFFFFu) != (eax & 0xFFFFu)) goto L_008B6B2A;
    L_008B6B27:
    At<uint8_t>(esi) = 1;
    L_008B6B2A:
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B6C87 branches=3 indirect=0 residual=1 args=3
uint32_t alias_of_mem_fill_006001B0_008B6C87(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    edi = edi;
    if (!ZeroFlag()) goto L_008B6CA7;
    if (At<uint32_t>((ecx + 0x14)) < 8) goto L_008B6C9A;
    ecx = At<uint32_t>(ecx);
    L_008B6C9A:
    eax = a0;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(a2) & 0xFFFFu);
    At<uint16_t>((ecx + (eax * 2))) = (edx & 0xFFFFu);
    goto L_008B6CC4;
    L_008B6CA7:
    if (At<uint32_t>((ecx + 0x14)) < 8) goto L_008B6CAF;
    ecx = At<uint32_t>(ecx);
    L_008B6CAF:
    eax = a0;
    eax = (ecx + (eax * 2));
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mem_fill_006001B0(eax, a2, a1);
    L_008B6CC4:
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CEC40 branches=0 indirect=1 residual=0
uint32_t alias_of_memset_008CEC40()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8cec4e, esi, 0, 0x44, edi, esi);
    return eax;
}
// @lift 008D84A0 branches=0 indirect=1 residual=0
uint32_t alias_of_set_field_0x4_008D8440_008D84A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_94318C, ecx, esi, 0x8d84ad, eax);
    return eax;
}
// @lift 008D8610 branches=1 indirect=0 residual=0
uint32_t alias_of_memset_008D8610()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    if ((eax & eax) == 0) goto L_008D8640;
    ecx = (eax + 0x20);
    At<uint32_t>(eax) = 0x75716e62;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0x10)) = 0;
    At<uint32_t>((eax + 0xc)) = 0;
    eax = eax;
    ecx = ecx;
    memset(ecx, 0, edx);
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    L_008D8640:
    eax = 0x80000003;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D9F90 branches=0 indirect=1 residual=0
uint32_t alias_of_memset_008D9F90()
{
    uint32_t esi;

    VCall(g_9430C0, 0, 0, 0, 0x8d9fa4, esi, 0, 0x110, esi);
    return {};
}
// @lift 008EFAC0 branches=3 indirect=0 residual=1
uint32_t alias_of_msg_masterbus_008EEB20_008EFAC0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    if (static_cast<uint8_t>(g_EAF506) == 0) goto L_008EFAD1;
    eax = 0x80000002;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008EFAD1:
    if (static_cast<uint8_t>(g_EAF505) != 0) goto L_008EFAE1;
    eax = 0x80000003;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008EFAE1:
    if (!ZeroFlag()) goto L_008EFAEC;
    eax = 0x80000005;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008EFAEC:
    ecx = StackPointer();
    eax = eax;
    ecx = ecx;
    msg_masterbus_008EEB20(edx, ecx, ecx);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008F0550 branches=0 indirect=1 residual=0
uint32_t alias_of_sound_interface_slot13C_cache_008F0550()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8f0595, 0x8f0583, 0x8f0577, 0x8f056a, edx, ecx, 0, 0, esi);
    return eax;
}
// @lift 008F0630 branches=0 indirect=1 residual=0
uint32_t alias_of_sound_interface_slot38_cache_008F0630()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8f066c, 0x8f065d, 0x8f0651, 0x8f0644, edx, ecx, 0, 0, esi);
    return eax;
}
// @lift 008F18E0 branches=0 indirect=0 residual=0
uint32_t alias_of_msg_null_008E49D0_008F18E0()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = ecx;
    msg_null_008E49D0();
    At<uint32_t>(eax) = g_A15188;
    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 0x68)) = g_A15D04;
    At<uint32_t>((eax + 0x6c)) = ecx;
    At<uint32_t>((eax + 0x70)) = ecx;
    At<uint32_t>((eax + 0x74)) = ecx;
    At<uint32_t>((eax + 0x78)) = ecx;
    At<uint32_t>((eax + 0x7c)) = ecx;
    At<uint32_t>((eax + 0x80)) = ecx;
    At<uint32_t>((eax + 0x8c)) = ecx;
    At<uint32_t>((eax + 0x90)) = ecx;
    At<uint32_t>((eax + 0x94)) = ecx;
    At<uint16_t>((eax + 0x98)) = (ecx & 0xFFFFu);
    At<uint32_t>((eax + 0x9c)) = ecx;
    At<uint32_t>((eax + 0xa0)) = ecx;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
}
