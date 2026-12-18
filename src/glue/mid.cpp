// ---------------------------------------------------------------------------
// mid.cpp - B23-glue group "mid" (129 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/mid.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0042FFFF branches=3 indirect=0 residual=1
uint32_t mid_entry_of_0042FFD0_0042FFFF()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (esi == edi) goto L_00430029;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clInputManager__helper_0084E000(esi);
    At<uint32_t>((esi + 0x40)) = edi;
    At<uint32_t>((esi + 0x44)) = edi;
    At<uint32_t>((esi + 0x48)) = edi;
    At<uint32_t>((esi + 0x4c)) = edi;
    At<uint32_t>((esi + 0x50)) = edi;
    At<uint32_t>((esi + 0x54)) = edi;
    eax = (eax ^ eax);
    ecx = 0x40;
    edi = (esi + 0x58);
    RepStos<uint32_t>(edi, eax, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, _r_eax); _r_edi += (c->df ? -4 : 4); _r_ecx--; } }
    edi = (edi ^ edi);
    L_00430029:
    eax = At<uint32_t>((ebx + 8));
    if (eax == edi) goto L_00430039;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clInputManager__helper_0084E0D0();
    if ((eax & eax) == 0) goto L_00430049;
    L_00430039:
    esi = At<uint32_t>((ebx + 0xc));
    alias_of_clInputManager__dtor_009A0108_00430058();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clInputManager__enumerate_devices();
    alias_of_clInputManager__dtor_009A0108_00430058();
    L_00430049:
    eax = At<uint32_t>(ebx);
    edx = At<uint32_t>((eax + 4));
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    addr_taken_00430050();
    return eax;
    return eax;
}
// @lift 00430058 branches=0 indirect=0 residual=0
uint32_t alias_of_clInputManager__dtor_009A0108_00430058()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>((ebx + 4));
    ecx = At<uint32_t>((ebx + 8));
    edx = At<uint32_t>((ebx + 0xc));
    esi = Pop32();
    edi = Pop32();
    At<uint32_t>(g_EAF498) = eax;
    At<uint32_t>(g_EAF494) = ecx;
    At<uint32_t>(g_EAF490) = edx;
    eax = 1;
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
// @lift 00430063 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00430020_00430063()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    At<uint32_t>(g_EAF498) = eax;
    At<uint32_t>(g_EAF494) = ecx;
    At<uint32_t>(g_EAF490) = edx;
    eax = 1;
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 00433526 branches=10 indirect=0 residual=20
uint32_t mid_entry_of_00433490_00433526()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _n;
    int32_t _d;
    uint32_t loc_m4;
    uint32_t loc_m8;
    uint32_t loc_mC;
    uint32_t loc_m10;
    uint32_t loc_m14;

    (void)_d; // written only
    (void)_n; // written only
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
    alias_of_prng_mod1000_record_shuffle_00433518_00433520();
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
// @lift 004337D3 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00433490_004337D3()
{
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    edi = Pop32();
    At<uint32_t>((ebx + 0x2b4)) = 2;
    esi = Pop32();
    ebx = Pop32();
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 004A274C branches=0 indirect=0 residual=0
uint32_t mid_entry_of_004A2190_004A274C()
{
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>((edi + 0x14a8)) = (At<uint32_t>((edi + 0x14a8)) + 1);
    At<uint32_t>((edi + 0x14f8)) += 1;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 004A42EB branches=0 indirect=0 residual=0
uint32_t mid_entry_of_004A3C40_004A42EB()
{
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>((edi + 0x14a8)) = (At<uint32_t>((edi + 0x14a8)) + 1);
    At<uint32_t>((edi + 0x14f8)) += 1;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 004BD232 branches=0 indirect=1 residual=0 args=7
uint32_t mid_entry_of_004BD220_004BD232(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943440, ecx, ecx, eax, edx, ecx, ecx, 1, 0x4bd263, eax, edx, ecx, eax, edi, esi, 0x4bd23c, edi, 0, ebx);
    return eax;
}
// @lift 004BD7C0 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_004BD630_004BD7C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x4bd7fb, 0x4bd7ed, 0x4bd7e1, eax, 0);
    return eax;
}
// @lift 004E004B branches=0 indirect=0 residual=0 args=1
uint32_t mid_entry_of_004DEC10_004E004B(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    double fp0;

    ecx = a0;
    fp0 = At<float>((ecx + 0x18));
    eax = (ebx + 0x48);
    ecx = (ebx + 0x58);
    At<float>(StackPointer()) = fp0;
    eax = eax;
    ecx = ecx;
    vec3_scaled_accumulate(ecx);
    eax = eax;
    ecx = ecx;
    network__member_004E1F51();
    return eax;
    return eax;
}
// @lift 004F7878 branches=0 indirect=0 residual=0 args=2
uint32_t mid_entry_of_004F6020_004F7878(uint32_t, uint32_t)
{
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp3;
    double fp1;
    uint32_t loc_mC;
    double fp2;
    uint32_t loc_m20;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 1) & 7];
    At<float>((esi + 8)) = fp0;
    fp1 = BitCastFloat(loc_mC);
    At<float>((esi + 0xc)) = fp1;
    fp2 = 1.0;
    At<float>((StackPointer() + 4)) = fp2;
    At<float>(StackPointer()) = fp3;
    fpu_top = (ft0 + 2) & 7;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_particle_billboard_update_n();
    esi = loc_m20;
    goto L_004F7D24;
    L_004F7D24:
    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ebx + 0xcc)) = fp0;
    ebx = (ebx + 0x134);
    At<float>((ebx + 0xffffff9c)) = fp0;
    At<float>((ebx + 0xffffffa0)) = fp0;
    At<float>((ebx + 0xffffffa4)) = fp0;
    At<float>((ebx + 0xffffffe8)) = fp0;
    At<float>((ebx + 0xffffffec)) = fp0;
    At<float>((ebx + 0xfffffff0)) = fp0;
    fp1 = 1.0;
    At<float>((ebx + 0xfffffff4)) = fp1;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    vfx_hash_table_register_004F605C();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    fpu_top = (ft0 + 2) & 7;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 004F7F1A branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F7F1A(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f7f3d, ecx, 0x4f7f22);
    return eax;
}
// @lift 004F7F22 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F7F22(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f7f3d, ecx);
    return eax;
}
// @lift 004F7F29 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F7F29(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f7f3d);
    return eax;
}
// @lift 004F8087 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8087(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f80a2, ecx);
    return eax;
}
// @lift 004F82E1 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F82E1(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8319, 0x4f8311, ecx, 0x4f82fc, ecx);
    return eax;
}
// @lift 004F82E7 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F82E7(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8319, 0x4f8311, ecx, 0x4f82fc, ecx);
    return eax;
}
// @lift 004F8813 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8813(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f882b, ecx);
    return eax;
}
// @lift 004F8A9D branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8A9D(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8ab2, ecx);
    return eax;
}
// @lift 004F8B8A branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8B8A(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8bcc, ecx, 0x4f8bb1, ecx);
    return eax;
}
// @lift 004F8BB7 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8BB7(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8bcc, ecx);
    return eax;
}
// @lift 004F8D92 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_004F7DC0_004F8D92()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edi;
    double fp0;

    fp0 = At<float>((edi + 0x18));
    eax = (ebx + 0x58);
    At<float>(StackPointer()) = fp0;
    ecx = (ebx + 0x68);
    eax = eax;
    ecx = ecx;
    vec3_scaled_accumulate(ecx);
    eax = eax;
    ecx = ecx;
    mid_entry_of_004F7DC0_004F8813(0, 0, 0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 004F8F62 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8F62(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8fac, ecx, 0x4f8f9a, 0x4f8f92, ecx, 0x4f8f7d, ecx);
    return eax;
}
// @lift 004F8F68 branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004F8F68(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce, 0x4f8fac, ecx, 0x4f8f9a, 0x4f8f92, ecx, 0x4f8f7d, ecx);
    return eax;
}
// @lift 004FC14C branches=0 indirect=1 residual=0 args=6
uint32_t mid_entry_of_004F7DC0_004FC14C(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc49b, 0x4fc47e, 0x4fc461, 0x4fc444, 0x4fc411, ecx, ebx, ecx, 0x4fc3f5, edx, eax, ecx, ebx, 0x4fc38e, ecx, 0x4fc385, ecx, ecx, 0x4fc331, ecx, 0x4fc328, ecx, eax, 0x4fc2e0, 0x4fc2c3, 0x4fc2a6, 0x4fc289, 0x4fc256, ecx, ebx, eax, 0x4fc23a, edx, ecx, ecx, ebx, 0x4fc1ce);
    return eax;
}
// @lift 004FC1C6 branches=0 indirect=1 residual=0 args=5
uint32_t mid_entry_of_004F7DC0_004FC1C6(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x4fc1ce);
    return eax;
}
// @lift 004FC4AF branches=0 indirect=1 residual=0 args=5
uint32_t mid_entry_of_004F7DC0_004FC4AF(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax);
    return eax;
}
// @lift 005D65B9 branches=22 indirect=0 residual=12 args=4
uint32_t mid_entry_of_005D6580_005D65B9(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp2;
    uint32_t loc_m10;
    double fp3;
    uint32_t loc_mC;
    uint32_t loc_m8;
    double fp6;
    double fp4;
    double fp5;
    uint32_t loc_m4;
    uint32_t loc_m14;

    (void)fp5; // written only
    (void)fp6; // written only
    At<uint32_t>((StackFrameBase() + 0xc)) = ecx;
    L_005D65BC:
    ebx = (ebx ^ ebx);
    if ((eax & eax) == 0) goto L_005D68D2;
    edi = (esi + 0x54);
    L_005D65C9:
    eax = At<uint32_t>((edx + 0x14));
    ecx = At<uint32_t>((eax + (ebx * 4)));
    eax = At<uint32_t>(ecx);
    eax = At<uint8_t>((eax + g_5D691D));
    _jt = At<uint32_t>(((eax * 4) + g_5D68FC));
    if (_jt==g_5D65DF) goto L_005D65DF;
    if (_jt==g_5D6619) goto L_005D6619;
    if (_jt==g_5D668E) goto L_005D668E;
    if (_jt==g_5D66EF) goto L_005D66EF;
    if (_jt==g_5D6740) goto L_005D6740;
    if (_jt==g_5D67A1) goto L_005D67A1;
    if (_jt==g_5D687E) goto L_005D687E;
    if (_jt==g_5D68C3) goto L_005D68C3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005D65DF:
    if ((esi & esi) == 0) goto L_005D6603;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = esi;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp1;
    At<float>((esi + 0x10)) = fp1;
    At<float>((esi + 0x14)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_curve_billboard_frame();
    esi = (esi + 0x18);
    edi = (edi + 0x18);
    goto L_005D68BD;
    L_005D6603:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    eax = esi;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_curve_billboard_frame();
    esi = (esi + 0x18);
    edi = (edi + 0x18);
    goto L_005D68BD;
    L_005D6619:
    if ((esi & esi) == 0) goto L_005D666C;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>(esi) = fp1;
    At<float>((esi + 4)) = fp1;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp0;
    At<float>((esi + 0x10)) = fp1;
    At<float>((esi + 0x14)) = fp1;
    At<float>((esi + 0x18)) = fp1;
    At<float>((esi + 0x1c)) = fp0;
    At<float>((esi + 0x20)) = fp1;
    At<float>((esi + 0x24)) = fp1;
    At<float>((esi + 0x28)) = fp1;
    At<float>((esi + 0x2c)) = fp0;
    At<float>((esi + 0x30)) = fp1;
    At<float>((esi + 0x34)) = fp1;
    At<float>((esi + 0x38)) = fp1;
    At<float>((esi + 0x3c)) = fp0;
    At<float>((esi + 0x40)) = fp1;
    At<float>((esi + 0x44)) = fp1;
    At<float>((esi + 0x48)) = fp1;
    At<float>((esi + 0x4c)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    goto L_005D6670;
    L_005D666C:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    L_005D6670:
    ecx = At<uint32_t>((edx + 0x14));
    edx = At<uint32_t>((ecx + (ebx * 4)));
    eax = a3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_particle_billboard_update_l(esi, edx);
    esi = (esi + 0x58);
    edi = (edi + 0x58);
    goto L_005D68BD;
    L_005D668E:
    if ((esi & esi) == 0) goto L_005D66D2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>((esi + 0xc)) = fp1;
    At<float>((esi + 0x10)) = fp1;
    At<float>((esi + 0x14)) = fp1;
    At<float>((esi + 0x18)) = fp0;
    At<float>((esi + 0x1c)) = fp1;
    At<float>((esi + 0x20)) = fp1;
    At<float>((esi + 0x24)) = fp1;
    At<float>((esi + 0x28)) = fp0;
    At<float>((esi + 0x2c)) = fp1;
    At<float>((esi + 0x30)) = fp1;
    At<float>((esi + 0x34)) = fp1;
    At<float>((esi + 0x38)) = fp0;
    At<float>((esi + 0x3c)) = fp1;
    At<float>((esi + 0x40)) = fp1;
    At<float>((esi + 0x44)) = fp1;
    At<float>((esi + 0x48)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    goto L_005D66D6;
    L_005D66D2:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    L_005D66D6:
    eax = a3;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_particle_billboard_update_m(ecx);
    esi = (esi + 0x4c);
    edi = (edi + 0x4c);
    goto L_005D68BD;
    L_005D66EF:
    if ((esi & esi) == 0) goto L_005D6722;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>(esi) = fp1;
    At<float>((esi + 4)) = fp1;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp0;
    At<float>((esi + 0x10)) = fp1;
    At<float>((esi + 0x14)) = fp1;
    At<float>((esi + 0x18)) = fp1;
    At<float>((esi + 0x1c)) = fp0;
    At<float>((esi + 0x24)) = fp1;
    At<float>((esi + 0x28)) = fp1;
    At<float>((esi + 0x2c)) = fp1;
    At<float>((esi + 0x30)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    goto L_005D6726;
    L_005D6722:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    L_005D6726:
    eax = At<uint32_t>((edx + 0x14));
    ecx = At<uint32_t>((eax + (ebx * 4)));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_curve_billboard_frame_b(ecx);
    esi = (esi + 0x38);
    edi = (edi + 0x38);
    goto L_005D68BD;
    L_005D6740:
    if ((esi & esi) == 0) goto L_005D6754;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>((esi + 4)) = fp1;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp1;
    At<float>((esi + 0x10)) = fp0;
    st[(ft0 + 0) & 7] = fp0;
    st[(ft0 + 1) & 7] = fp1;
    L_005D6754:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>((esi + 4)) = fp1;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp1;
    At<float>((esi + 0x10)) = fp0;
    eax = At<uint32_t>((ecx + 0x3c));
    eax = eax - 0;
    st[(ft0 + 0) & 7] = fp0;
    st[(ft0 + 1) & 7] = fp1;
    if (eax == 0) goto L_005D6790;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005D6785;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp0 = fp0;
    edx = (ecx + 0x44);
    At<float>(StackPointer()) = fp1;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_curve_eval(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>(esi) = fp0;
    fp1 = 1.0;
    fp2 = 0.0;
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    L_005D6785:
    esi = (esi + 0x14);
    edi = (edi + 0x14);
    goto L_005D68C3;
    L_005D6790:
    fp0 = At<float>((ecx + 0x40));
    esi = (esi + 0x14);
    At<float>((esi + 0xffffffec)) = fp0;
    edi = (edi + 0x14);
    goto L_005D68C3;
    L_005D67A1:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    if ((esi & esi) == 0) goto L_005D67B0;
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_005DA680();
    L_005D67B0:
    edx = a2;
    eax = At<uint32_t>((edx + 0x14));
    ecx = At<uint32_t>((eax + (ebx * 4)));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_hash_table_register_005DAA70(ecx);
    ft0 = fpu_top;
    ecx = a1;
    edx = At<uint32_t>((ecx + 0x5c));
    At<uint32_t>(edi) = edx;
    eax = At<uint32_t>((ecx + 0x60));
    At<uint32_t>((edi + 4)) = eax;
    edx = At<uint32_t>((ecx + 0x64));
    At<uint32_t>((edi + 8)) = edx;
    eax = At<uint32_t>((ecx + 0x68));
    At<uint32_t>((edi + 0xc)) = eax;
    fp0 = At<float>((ecx + 4));
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    fp1 = 0.0;
    fp2 = BitCastFloat(loc_m10);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp2;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 1) & 7];
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    fp1 = At<float>(ecx);
    At<float>((StackFrameBase() + 0xfffffff4)) = fp1;
    fp2 = BitCastFloat(loc_mC);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 1) & 7];
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    fp1 = At<float>((ecx + 0xfffffffc));
    At<float>((StackFrameBase() + 0xfffffff8)) = fp1;
    fp2 = BitCastFloat(loc_m8);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp6 = st[(ft0 + 1) & 7];
    At<float>((StackFrameBase() + 0xfffffff8)) = fp0;
    fp1 = BitCastFloat(loc_m8);
    fp2 = fp1;
    fp3 = BitCastFloat(loc_mC);
    fp4 = fp3;
    fp2 = (fp2 - fp4);
    At<float>((StackFrameBase() + 0xfffffff4)) = fp2;
    fp5 = BitCastFloat(loc_mC);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp3;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_005D6843;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    goto L_005D6845;
    L_005D6843:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    L_005D6845:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp6 = st[(ft0 + 1) & 7];
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    fp1 = BitCastFloat(loc_mC);
    fp2 = fp1;
    fp3 = BitCastFloat(loc_m10);
    fp4 = fp3;
    fp2 = (fp2 - fp4);
    At<float>((StackFrameBase() + 0xfffffff0)) = fp2;
    fp5 = BitCastFloat(loc_m10);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp3;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_005D6869;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    goto L_005D686B;
    L_005D6869:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    L_005D686B:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    esi = (esi + 0x78);
    fp1 = BitCastFloat(loc_m10);
    edi = (edi + 0x78);
    At<float>((esi + 0xffffffd8)) = fp1;
    fp2 = 1.0;
    st[(ft0 + 0) & 7] = fp2;
    goto L_005D68C3;
    L_005D687E:
    if ((esi & esi) == 0) goto L_005D68A1;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>(esi) = fp1;
    At<float>((esi + 4)) = fp1;
    At<float>((esi + 8)) = fp1;
    At<float>((esi + 0xc)) = fp0;
    At<float>((esi + 0x10)) = fp1;
    At<float>((esi + 0x14)) = fp1;
    At<float>((esi + 0x18)) = fp1;
    At<float>((esi + 0x1c)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    goto L_005D68A5;
    L_005D68A1:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    L_005D68A5:
    ecx = At<uint32_t>((edx + 0x14));
    eax = a3;
    ecx = At<uint32_t>((ecx + (ebx * 4)));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vfx_particle_velocity_update(esi);
    esi = (esi + 0x20);
    edi = (edi + 0x20);
    L_005D68BD:
    ft0 = fpu_top;
    fp0 = 1.0;
    fp1 = 0.0;
    st[(ft0 + 6) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    L_005D68C3:
    eax = loc_m4;
    edx = a2;
    ebx = (ebx + 1);
    if (ebx != eax) goto L_005D65C9;
    L_005D68D2:
    ecx = loc_m14;
    At<uint32_t>((StackFrameBase() + 0xc)) = (a1 + 0x160);
    ecx = (ecx + 0x160);
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    if (ecx != a0) goto L_005D65BC;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    fpu_top = (ft0 + 2) & 7;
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
// @lift 005E7C12 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_005E7B1B_005E7C12()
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
// @lift 005E84A1 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_005E8477_005E84A1()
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
// @lift 00600A13 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_00600A10_00600A13()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x600a4e, 0x600a43, 0x600a37, eax, 0);
    return eax;
}
// @lift 00603000 branches=7 indirect=0 residual=2
uint32_t mid_entry_of_00602F30_00603000()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (ZeroFlag()) goto L_00603025;
    if (At<uint8_t>((edi + 0x194)) == (edx & 0xFFu)) goto L_00603023;
    edx = g_EC3738;
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (eax & 0xFFu);
    esi = (esi ^ esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    banapass_cmd_wrapper(edx, ecx);
    goto L_0060303A;
    L_00603023:
    L_00603025:
    edx = g_EC3738;
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (eax & 0xFFu);
    esi = (esi ^ esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    banapass_cmd_wrapper(edx, ecx);
    L_0060303A:
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_0060309A;
    esi = 2;
    if (At<uint32_t>((ebx + 0x50)) == esi) goto L_0060309A;
    edx = 0x1f4;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x152, g_9B5874, 0x3e, 0xffffffff);
    eax = g_EC2A08;
    edx = g_EC3734;
    At<uint8_t>((eax + 0x1a2)) = 1;
    At<uint32_t>((ebx + 0x50)) = esi;
    At<uint8_t>((edi + 0x194)) = 1;
    ecx = (ecx ^ ecx);
    At<uint32_t>((ebx + 0x54)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x4_00601AD0();
    eax = (eax ^ eax);
    esi = Pop32();
    At<uint32_t>((ebx + 0x70)) = eax;
    At<uint32_t>((ebx + 0x78)) = eax;
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0060309A:
    if ((CarryFlag()||ZeroFlag())) goto L_006030D4;
    if (At<uint32_t>((ebx + 0x50)) != 1) goto L_006030D4;
    if (At<uint8_t>((edi + 0x198)) == 0) goto L_006030BE;
    ecx = g_AAAC3C;
    edi = At<uint32_t>(ecx);
    goto L_006030C8;
    L_006030BE:
    edx = g_AAAC3C;
    edi = At<uint32_t>(edx);
    L_006030C8:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    error_queue_emit(0x43, 0x44);
    At<uint32_t>((ebx + 0x50)) = 3;
    L_006030D4:
    edx = 0xd;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    esi = Pop32();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 006053C4 branches=0 indirect=1 residual=0 this=ecx args=2
uint32_t mid_entry_of_006052E0_006053C4(uint32_t self, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;

    VCall(eax, self, eax, ebx, esi, 0x605407, eax);
    return eax;
}
// @lift 00605465 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_006052E0_00605465()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x6054a3, 0x605495, 0x605489, eax, 0);
    return eax;
}
// @lift 006054E0 branches=0 indirect=1 residual=0 this=ecx
uint32_t mid_entry_of_006052E0_006054E0(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax);
    return eax;
}
// @lift 00605523 branches=1 indirect=0 residual=0
uint32_t mid_entry_of_006054E0_00605523()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_m14;

    if (eax != 0xffffffff) goto L_00605531;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = (loc_m14 | 4);
    esi = esi;
    single_call_00605465_0060544F();
    L_00605531:
    esi = esi - 1;
    esi = esi;
    mid_entry_of_006052E0_006054E0(ecx);
    return eax;
    return eax;
}
// @lift 00606F29 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00606F0A_00606F29()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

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
// @lift 00615F6D branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00615F40_00615F6D()
{
    return {};
    return {};
    return {};
}
// @lift 00616000 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_00615FE0_00616000()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0, 0x616014, eax, 0, 0x700);
    return eax;
}
// @lift 006276AD branches=0 indirect=0 residual=0 this=ecx
uint32_t mid_entry_of_00627670_006276AD(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = At<uint32_t>((self + 0x6c));
    At<float>((eax + 0x51c)) = fp0;
    esi = Pop32();
    fp1 = 0.0;
    At<float>((eax + 0x520)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006529B3 branches=3 indirect=0 residual=3 args=3
uint32_t mid_entry_of_0064EE00_006529B3(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp1;
    double st[8];
    double fp0;
    double fp3;
    double fp2;

    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = At<float>((edi + 0x20));
    fp0 = (fp0 * At<float>((ebx + 0x8b8)));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    clmakecarbase__00652F0C();
    ft0 = fpu_top;
    fp0 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp1 = At<float>((ebx + 0x8b8));
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    if (!ZeroFlag()) goto L_006529E0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_006529E0:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 2) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    fp2 = static_cast<double>(g_A177E0);
    fp1 = (fp1 * fp2);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp2;
    if (ParityFlag()) goto L_006529FF;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    clmakecarbase__00652A33();
    L_006529FF:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 1) & 7];
    fp1 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp3 = At<float>((ebx + 0x8b8));
    st[(ft0 + 0) & 7] = fp3;
    st[(ft0 + 2) & 7] = fp1;
    if (!ZeroFlag()) goto L_00652A16;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_00652A16:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp3 = st[(ft0 + 3) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    fp1 = (fp1 * fp2);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    alias_clmakecarbase_00652a33_00652AAD();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp1 = fp0;
    fp3 = fp2;
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 1) & 7] = fp3;
    eax = eax;
    clmakecarbase__00652A33();
    return eax;
    return eax;
}
// @lift 0065302B branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0064EE00_0065302B()
{
    uint32_t eax;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp2;
    double fp1;

    (void)fp2; // written only
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp1 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    clmakecarbase__00652F50();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    clSkinMeshTest__member_00652F52();
    return eax;
    return eax;
}
// @lift 006531F7 branches=5 indirect=0 residual=3 args=14
uint32_t alias_of_clmakecarbase_00652F6A_006531F7(uint32_t, uint32_t a1, uint32_t a2, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a10, uint32_t, uint32_t, uint32_t a13)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    eax = At<uint32_t>((ebx + 0x45c));
    ecx = (ecx ^ ecx);
    eax = eax - ecx;
    mid_entry_of_0064EE00_006532E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    edx = 1;
    eax = eax - edx;
    if (eax == edx) goto L_00653288;
    eax = eax - edx;
    if (eax == edx) goto L_00653262;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint32_t>((ebx + 0x45c)) = ecx;
    At<float>((ebx + 0x460)) = fp0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    mid_entry_of_0064EE00_006532E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    L_00653262:
    fp0 = BitCastFloat(a1);
    fp0 = (fp0 + At<float>((ebx + 0x460)));
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    At<float>((ebx + 0x460)) = fp1;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    mid_entry_of_0064EE00_006532E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    goto L_006532DA;
    L_00653288:
    fp0 = BitCastFloat(a1);
    fp0 = (fp0 + At<float>((ebx + 0x460)));
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    At<float>((ebx + 0x460)) = fp1;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    mid_entry_of_0064EE00_006532E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if (!ZeroFlag()) goto L_006532B8;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ebx + 0x418)) = fp0;
    goto L_006532DA;
    L_006532B8:
    if (!ZeroFlag()) goto L_006532C2;
    eax = a10;
    goto L_006532CB;
    L_006532C2:
    if (!ZeroFlag()) goto L_006532DA;
    eax = a13;
    L_006532CB:
    fp0 = At<float>((eax + 0x44));
    fp0 = (fp0 + static_cast<double>(g_A176D0));
    At<float>((ebx + 0x418)) = fp0;
    L_006532DA:
    At<uint32_t>((ebx + 0x45c)) = At<uint32_t>((ebx + 0x45c)) + edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    mid_entry_of_0064EE00_006532E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 006532E0 branches=11 indirect=0 residual=11 args=14
uint32_t mid_entry_of_0064EE00_006532E0(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a10, uint32_t, uint32_t, uint32_t a13)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    int ft0;
    uint32_t fpu_top;
    double st[8];
    double fp3;
    double fp2;
    double fp4;
    uint32_t returnAddress;
    double fp5;

    fp0 = At<float>((ebx + 0x418));
    fp1 = At<float>((edi + 0x44));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ecx = 3;
    goto L_00653331;
    fp0 = At<float>((ebx + 0x418));
    edx = a13;
    fp1 = At<float>((edx + 0x44));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ecx = 2;
    goto L_00653331;
    eax = a10;
    fp0 = At<float>((ebx + 0x418));
    fp1 = At<float>((eax + 0x44));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ecx = 1;
    L_00653331:
    At<uint32_t>((ebx + 0x41c)) = ecx;
    if (esi == ecx) goto L_00653398;
    eax = (eax & ~0xFFu) | (At<uint8_t>((ebx + 0x348)) & 0xFFu);
    if ((SignFlag()==OverflowFlag())) goto L_00653398;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    if (!ZeroFlag()) goto L_00653361;
    edx = (edx ^ edx);
    edx = (edx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (ebx + 0xb08);
    //? _r_edx = flags_dec_m(c, _r_edx, 4, 16u);
    edx = (edx & 7);
    goto L_00653389;
    L_00653361:
    ecx = (ebx + 0xb08);
    if (!ZeroFlag()) goto L_0065337C;
    eax = (eax & 0xFFu);
    eax = 0 - eax;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = (eax & 0xfffffff9);
    eax = eax + 8;
    goto L_0065338A;
    L_0065337C:
    edx = (eax & 0xFFu);
    edx = 0 - edx;
    edx = edx - edx - (CarryFlag() ? 1 : 0);
    edx = (edx & 0xfffffff9);
    edx = edx + 9;
    L_00653389:
    L_0065338A:
    eax = eax;
    ecx = ecx;
    edx = edx;
    CHandle__vtable_init_0076A420(edx, eax, 4);
    ft0 = fpu_top;
    fp0 = 0.0;
    fp1 = 0.0;
    st[(ft0 + 6) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    L_00653398:
    fp0 = BitCastFloat(a4);
    fp1 = At<float>((ebx + 0x418));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = At<uint8_t>((ebx + 0x348));
    fp1 = fp0;
    eax = 0 - eax;
    fp1 = fp1;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = (eax & 0xfffffff9);
    eax = eax + 0xd;
    ecx = (ebx + 0xb08);
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    CHandle__vtable_init_0076A420(eax, 4);
    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    goto L_006533DD;
    L_006533DD:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = 0.0;
    st[(ft0 + 0) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ebx + 0x3d8)) = fp0;
    if (!ZeroFlag()) goto L_00653510;
    ft0 = fpu_top;
    fp3 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ebx + 0x430));
    fp0 = (fp0) / static_cast<double>(g_A17738);
    fp1 = 1.0;
    fp2 = fp1;
    fp0 = (fp2 - fp0);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 3) & 7];
    fp0 = fp0;
    fp1 = fp1;
    fp3 = fp2;
    st[(ft0 + 1) & 7] = fp3;
    fpu_top = (ft0 + 1) & 7;
    goto L_0065342B;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_00653429;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    goto L_0065342B;
    L_00653429:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    L_0065342B:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp4 = st[(ft0 + 1) & 7];
    fp0 = BitCastFloat(a1);
    fp0 = -fp0;
    fp1 = (fp1 * fp0);
    At<float>((StackPointer() + 0x20)) = fp1;
    fp2 = BitCastFloat(a3);
    fp2 = (fp2 * static_cast<double>(g_A180C0));
    At<float>((StackPointer() + 0x20)) = fp2;
    fp3 = BitCastFloat(a3);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp3;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = -fp1;
    At<float>((StackPointer() + 0x14)) = fp1;
    goto L_00653460;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x14)) = fp0;
    L_00653460:
    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    fp1 = static_cast<double>(g_A17740);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_00653487;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 3) & 7];
    fp1 = fp0;
    fp2 = At<float>((ebx + 0x8b0));
    fp2 = (fp3 - fp2);
    fp2 = (fp2 * static_cast<double>(g_A177F0));
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 1) & 7] = fp1;
    goto L_006534C5;
    L_00653487:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 2) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 1) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = -fp1;
    At<float>((StackPointer() + 0x14)) = fp1;
    goto L_006534A0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x14)) = fp0;
    L_006534A0:
    fp0 = BitCastFloat(a0);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 3) & 7];
    fp0 = fp0;
    fp1 = At<float>((ebx + 0x8b0));
    fp1 = (fp2 - fp1);
    st[(ft0 + 0) & 7] = fp1;
    goto L_006534C3;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 - At<float>((ebx + 0x8b0)));
    st[(ft0 + 0) & 7] = fp0;
    L_006534C3:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp0 = (fp0 * fp1);
    st[(ft0 + 0) & 7] = fp0;
    L_006534C5:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 1) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a1);
    fp2 = fp1;
    fp2 = -fp2;
    fp2 = (fp2 * fp3);
    fp4 = BitCastFloat(returnAddress);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 6) & 7] = fp4;
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 6) & 7;
    if (ParityFlag()) goto L_006534E5;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp0 = fp0;
    fp2 = fp1;
    st[(ft0 + 2) & 7] = fp2;
    fpu_top = (ft0 + 2) & 7;
    goto L_006534FA;
    L_006534E5:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp3 = st[(ft0 + 3) & 7];
    fp1 = fp0;
    fp2 = (fp2 * fp3);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 1) & 7] = fp2;
    st[(ft0 + 2) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_006534F8;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_006534FA;
    L_006534F8:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_006534FA:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x20)) = fp0;
    fp1 = BitCastFloat(a3);
    fp1 = (fp1 + At<float>((ebx + 0x8b0)));
    At<float>((ebx + 0x8b0)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00653571;
    L_00653510:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ebx + 0x8b0));
    fp0 = (fp1 - fp0);
    fp0 = (fp0 * static_cast<double>(g_A177F0));
    At<float>((StackPointer() + 0x18)) = fp0;
    fp2 = BitCastFloat(a1);
    fp3 = fp2;
    fp3 = -fp3;
    At<float>((StackPointer() + 0x10)) = fp3;
    fp4 = BitCastFloat(a1);
    fp5 = BitCastFloat(returnAddress);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 5) & 7] = fp5;
    st[(ft0 + 6) & 7] = fp4;
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 5) & 7;
    if (!ZeroFlag()) goto L_00653548;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 1) & 7];
    fp1 = fp0;
    fp2 = fp2;
    At<float>((StackPointer() + 0x18)) = fp1;
    fpu_top = (ft0 + 3) & 7;
    goto L_0065355B;
    L_00653548:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp0 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 2) & 7;
    if (!ZeroFlag()) goto L_00653559;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x18)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    goto L_0065355B;
    L_00653559:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_0065355B:
    ft0 = fpu_top;
    fp0 = BitCastFloat(a1);
    fp0 = (fp0 + At<float>((ebx + 0x8b0)));
    At<float>((ebx + 0x8b0)) = fp0;
    fp1 = static_cast<double>(g_A17740);
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    L_00653571:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 1) & 7];
    fp3 = st[(ft0 + 2) & 7];
    fp0 = At<float>((ebx + 0x424));
    At<float>((ebx + 0x428)) = fp0;
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 1) & 7] = fp3;
    st[(ft0 + 2) & 7] = fp2;
    eax = eax;
    ecx = ecx;
    edx = edx;
    clmakecarbase__00653583();
    return eax;
    return eax;
}
// @lift 00657AE3 branches=3 indirect=0 residual=0 args=12
uint32_t mid_entry_of_00657A70_00657AE3(uint32_t, uint32_t, uint32_t a2, uint32_t a3, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a11)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = (eax ^ eax);
    if (At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18)) == 0) goto L_00657AFF;
    if (At<uint32_t>(((StackPointer() + (eax * 8)) + 0x14)) == 0) goto L_00657B09;
    eax = (eax + edi);
    goto L_00657B0D;
    L_00657AFF:
    At<uint32_t>(((StackPointer() + (eax * 8)) + 0x14)) = ecx;
    At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18)) = edi;
    goto L_00657B0D;
    L_00657B09:
    At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18)) = (At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18)) + edi);
    L_00657B0D:
    eax = 3;
    goto L_00657B1D;
    if ((eax & eax) == 0) goto L_00657B45;
    L_00657B1D:
    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18));
    ebx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x14));
    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0xc));
    edx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x10));
    eax = ((StackPointer() + (eax * 8)) + 0x14);
    At<uint32_t>((eax + 0xfffffff8)) = ebx;
    ebx = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0xfffffffc)) = ebx;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = edx;
    L_00657B45:
    esi = (esi + 4);
    At<uint32_t>((StackPointer() + 0x10)) = a2 - edi;
    alias_of___security_check_cookie_00657ACA();
    ecx = a11;
    eax = a3;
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
// @lift 00657B1D branches=0 indirect=0 residual=0 args=12
uint32_t mid_entry_of_00657A70_00657B1D(uint32_t, uint32_t, uint32_t a2, uint32_t a3, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a11)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18));
    ebx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x14));
    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0xc));
    edx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x10));
    eax = ((StackPointer() + (eax * 8)) + 0x14);
    At<uint32_t>((eax + 0xfffffff8)) = ebx;
    ebx = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0xfffffffc)) = ebx;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = edx;
    esi = (esi + 4);
    At<uint32_t>((StackPointer() + 0x10)) = a2 - edi;
    alias_of___security_check_cookie_00657ACA();
    ecx = a11;
    eax = a3;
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
// @lift 0066AFF8 branches=6 indirect=0 residual=4 args=7
uint32_t mid_entry_of_0066A730_0066AFF8(uint32_t a0, uint32_t a1, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a6)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;
    uint32_t loc_m20;
    uint32_t loc_m18;
    uint32_t loc_m28;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];

    (void)fp1; // written only
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x9_006697D0(0);
    ecx = At<uint32_t>(ebx);
    edx = 6;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    ecx = a1;
    goto L_0066B036;
    L_0066B036:
    esi = eax;
    edx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    single_call_clmakecarbase_effect_0_006696C0(ecx);
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    effect_state_predicate_0066A6F0();
    if (!ZeroFlag()) goto L_0066B4CF;
    eax = a0;
    esi = ebx;
    if (!ZeroFlag()) goto L_0066B0B0;
    eax = a1;
    edx = 7;
    edi = (edx + 1);
    L_0066B065:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x9_006697D0(eax);
    ecx = At<uint32_t>(ebx);
    edx = 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    ecx = loc_mC;
    esi = eax;
    edx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    single_call_clmakecarbase_effect_0_006696C0(ecx);
    goto L_0066B4CF;
    L_0066B0B0:
    if (eax != 1) goto L_0066B0E4;
    ecx = a1;
    edx = (eax + 6);
    edi = (eax + 9);
    L_0066B0C0:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x9_006697D0(ecx);
    ecx = At<uint32_t>(ebx);
    edx = 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    edx = loc_m20;
    esi = eax;
    edx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    single_call_clmakecarbase_effect_0_006696C0(edx);
    goto L_0066B4CF;
    L_0066B0E4:
    if (eax != 2) goto L_0066B0F9;
    edx = loc_m18;
    edx = (eax + 5);
    edi = (eax + 0xa);
    goto L_0066B065;
    L_0066B0F9:
    eax = loc_m28;
    edx = 7;
    edi = (edx + 7);
    goto L_0066B0C0;
    L_0066B4CF:
    ft0 = fpu_top;
    fp0 = At<float>((ebx + 0xe4));
    ecx = loc_m28;
    fp0 = (fp0 + At<float>((ebx + 0xe0)));
    At<uint32_t>((ebx + 0xec)) = ecx;
    fp1 = static_cast<double>(g_A178B8);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_0066B4F8;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B4FA;
    L_0066B4F8:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B4FA:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint8_t>((ebx + 0x124)) = (eax & 0xFFu);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_0066B511;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B513;
    L_0066B511:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B513:
    At<uint8_t>((ebx + 0x125)) = (eax & 0xFFu);
    ecx = a6;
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
    security_check_cookie(eax, edx);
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
// @lift 0066B065 branches=2 indirect=0 residual=2 args=20
uint32_t mid_entry_of_0066A730_0066B065(uint32_t, uint32_t a1, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a19)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];

    (void)fp1; // written only
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x9_006697D0(0);
    ecx = At<uint32_t>(ebx);
    edx = 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    ecx = a1;
    esi = eax;
    edx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    single_call_clmakecarbase_effect_0_006696C0(ecx);
    goto L_0066B4CF;
    L_0066B4CF:
    ft0 = fpu_top;
    fp0 = At<float>((ebx + 0xe4));
    ecx = a1;
    fp0 = (fp0 + At<float>((ebx + 0xe0)));
    At<uint32_t>((ebx + 0xec)) = ecx;
    fp1 = static_cast<double>(g_A178B8);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_0066B4F8;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B4FA;
    L_0066B4F8:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B4FA:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint8_t>((ebx + 0x124)) = (eax & 0xFFu);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_0066B511;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B513;
    L_0066B511:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B513:
    At<uint8_t>((ebx + 0x125)) = (eax & 0xFFu);
    ecx = a19;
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
// @lift 0066B0C0 branches=0 indirect=0 residual=0 args=2
uint32_t mid_entry_of_0066B065_0066B0C0(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    ecx = ecx;
    edx = edx;
    esi = esi;
    set_field_0x9_006697D0(0);
    ecx = At<uint32_t>(ebx);
    edx = 7;
    ecx = ecx;
    edx = edx;
    esi = esi;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    edx = a1;
    esi = eax;
    edx = ebx;
    ecx = ecx;
    edx = edx;
    esi = esi;
    single_call_clmakecarbase_effect_0_006696C0(edx);
    ecx = ecx;
    edx = edx;
    esi = esi;
    mid_entry_of_0066A730_0066B4CF(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 0066B43C branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0066A730_0066B43C()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    eax = At<uint32_t>(ebx);
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((eax + 0x348)) & 0xFFu);
    eax = eax + 0x6d8;
    eax = eax;
    ecx = ecx;
    clmakecarbase_effect__006696F0(ebx, eax, esi, 1);
    At<uint32_t>((ebx + 0x8c)) = eax;
    mid_entry_of_0066A730_0066B4CF(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    At<uint8_t>((eax + 9)) = 1;
    eax = eax;
    ecx = ecx;
    mid_entry_of_0066A730_0066B4CF(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 0066B4CF branches=2 indirect=0 residual=2 args=24
uint32_t mid_entry_of_0066A730_0066B4CF(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a5, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a23)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];

    (void)fp1; // written only
    ft0 = fpu_top;
    fp0 = At<float>((ebx + 0xe4));
    ecx = a5;
    fp0 = (fp0 + At<float>((ebx + 0xe0)));
    At<uint32_t>((ebx + 0xec)) = ecx;
    fp1 = static_cast<double>(g_A178B8);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_0066B4F8;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B4FA;
    L_0066B4F8:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B4FA:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint8_t>((ebx + 0x124)) = (eax & 0xFFu);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_0066B511;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    goto L_0066B513;
    L_0066B511:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    L_0066B513:
    At<uint8_t>((ebx + 0x125)) = (eax & 0xFFu);
    ecx = a23;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = (ecx ^ StackPointer());
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00687841 branches=6 indirect=0 residual=2
uint32_t mid_entry_of_00687570_00687841()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_00687878;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax ^ eax);
    At<float>((StackPointer() + 0x30)) = fp1;
    At<uint32_t>((StackPointer() + 0x28)) = eax;
    At<uint16_t>((StackPointer() + 0x2c)) = (esi & 0xFFFFu);
    At<uint32_t>((StackPointer() + 0x24)) = eax;
    At<float>((StackPointer() + 0x34)) = fp0;
    eax = edx;
    edi = (StackPointer() + 0x24);
    esi = ebx;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_clDrawKartObj_0068A1E0();
    ft0 = fpu_top;
    fp0 = 0.0;
    fp1 = static_cast<float>(g_992668);
    esi = 1;
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    L_00687878:
    eax = At<uint32_t>((ebx + 0x8a4));
    ecx = At<uint32_t>(((ebx + (eax * 4)) + 0x894));
    if (At<uint8_t>((ebx + 0x268)) == 0) goto L_006878ED;
    if (At<uint32_t>((ecx + 0x12c)) != esi) goto L_006878B9;
    ecx = At<uint32_t>((ecx + 0x128));
    goto L_006878BF;
    L_006878B9:
    ecx = At<uint32_t>((ecx + 0x124));
    L_006878BF:
    if (!ZeroFlag()) goto L_00687930;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    edi = (StackPointer() + 0x24);
    At<float>((StackPointer() + 0x30)) = fp1;
    esi = ebx;
    At<uint32_t>((StackPointer() + 0x28)) = ecx;
    At<float>((StackPointer() + 0x34)) = fp0;
    At<uint16_t>((StackPointer() + 0x2c)) = 1;
    At<uint32_t>((StackPointer() + 0x24)) = 0xa;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_clDrawKartObj_0068A1E0();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    mid_entry_of_00687570();
    L_006878ED:
    if (!ZeroFlag()) goto L_006878FD;
    ecx = At<uint32_t>((ecx + 0x128));
    goto L_00687903;
    L_006878FD:
    ecx = At<uint32_t>((ecx + 0x124));
    L_00687903:
    if (ecx != 0xa) goto L_00687930;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    ecx = (ecx ^ ecx);
    At<float>((StackPointer() + 0x30)) = fp1;
    edi = (StackPointer() + 0x24);
    esi = ebx;
    At<float>((StackPointer() + 0x34)) = fp0;
    At<uint32_t>((StackPointer() + 0x28)) = ecx;
    At<uint16_t>((StackPointer() + 0x2c)) = 1;
    At<uint32_t>((StackPointer() + 0x24)) = ecx;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_clDrawKartObj_0068A1E0();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    mid_entry_of_00687570();
    L_00687930:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = fp1;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    mid_entry_of_00687570();
    return eax;
    return eax;
}
// @lift 00696172 branches=0 indirect=0 residual=4
uint32_t mid_entry_of_006960D0_00696172()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    edx = (edx ^ edx);
    eax = 4;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x484));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = edx;
    edx = At<uint32_t>((esi + 0x480));
    eax = (edx + (eax * 4));
    edx = 1;
    edx = ((ecx & 0xFFu) << 4);
    At<uint32_t>(eax) = (At<uint32_t>(eax) | edx);
    edx = (edx ^ edx);
    eax = 5;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x484));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = edx;
    edx = At<uint32_t>((esi + 0x480));
    eax = (edx + (eax * 4));
    edx = 1;
    edx = ((ecx & 0xFFu) << 4);
    At<uint32_t>(eax) = (At<uint32_t>(eax) | edx);
    At<uint32_t>((esi + 0x474)) = 0;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00696961 branches=0 indirect=0 residual=2
uint32_t mid_entry_of_006968D0_00696961()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    At<uint32_t>(eax) = (At<uint32_t>(eax) | edx);
    edx = (edx ^ edx);
    eax = 2;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x484));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = edx;
    edx = At<uint32_t>((esi + 0x480));
    eax = (edx + (eax * 4));
    edx = 1;
    edx = ((ecx & 0xFFu) << 4);
    esi = Pop32();
    At<uint32_t>(eax) = (At<uint32_t>(eax) | edx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0069A04B branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00699FBC_0069A04B()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    edx = At<uint32_t>((edi + 0x3d4));
    ecx = g_EAF4D4;
    ecx = ecx;
    edx = edx;
    helper_clEventGrd_00859B30(edx);
    ecx = ecx;
    edx = edx;
    mid_entry_of_00699A10_00699FBC();
    return {};
    return {};
}
// @lift 0069E463 branches=3 indirect=0 residual=0
uint32_t mid_entry_of_0069E460_0069E463()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    L_0069E463:
    edx = At<uint32_t>(((esi * 4) + g_A8F4A8));
    eax = (eax ^ eax);
    ecx = (edx + 4);
    if ((edx & edx) == 0) goto L_0069E478;
    if (At<uint32_t>(ecx) == edi) goto L_0069E48B;
    L_0069E478:
    eax = (eax + 1);
    ecx = (ecx + 4);
    esi = (esi + 1);
    if ((int32_t)esi < (int32_t)0x14) goto L_0069E463;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_0069E48B:
    eax = edx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0069E470 branches=2 indirect=0 residual=0
uint32_t mid_entry_of_0069E460_0069E470()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if ((edx & edx) == 0) goto L_0069E478;
    if (At<uint32_t>(ecx) == edi) goto L_0069E48B;
    L_0069E478:
    eax = (eax + 1);
    ecx = (ecx + 4);
    esi = (esi + 1);
    mid_entry_of_0069E460_0069E463();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    L_0069E48B:
    eax = edx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0069E47C branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0069E460_0069E47C()
{
    uint32_t eax;
    uint32_t esi;

    mid_entry_of_0069E460_0069E470();
    esi = (esi + 1);
    mid_entry_of_0069E460_0069E463();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0069E494 branches=4 indirect=0 residual=0
uint32_t mid_entry_of_0069E490_0069E494()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    L_0069E494:
    edx = At<uint32_t>(((esi * 4) + g_A8F4F8));
    ecx = (ecx ^ ecx);
    eax = (edx + 4);
    if ((edx & edx) == 0) goto L_0069E4AF;
    if (At<uint32_t>(eax) == 0) goto L_0069E4AF;
    ebx = At<uint32_t>(eax);
    if (At<uint32_t>(ebx) == edi) goto L_0069E4C3;
    L_0069E4AF:
    ecx = (ecx + 1);
    eax = (eax + 4);
    esi = (esi + 1);
    if ((int32_t)esi < (int32_t)2) goto L_0069E494;
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_0069E4C3:
    esi = Pop32();
    eax = edx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006A0968 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_006A0942_006A0968()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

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
// @lift 006B3E51 branches=0 indirect=1 residual=0 args=1
uint32_t mid_entry_of_006B3E50_006B3E51(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, 0x6b3e85, 0x6b3e6b, 1);
    return eax;
}
// @lift 006BA389 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_006B9C20_006BA389()
{
    uint32_t eax;

    mid_entry_of_006B9C20_006BA423();
    mid_entry_of_006B9C20();
    return eax;
    return eax;
}
// @lift 006BA423 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_006B9C20_006BA423()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edi, ecx, 0x6ba4d9, 0x6ba4cc, eax, edx, 0x6ba4b0, 0x6ba4a1, eax, edx, 0x6ba484, 0x6ba479, eax, edx, 0x6ba45c, 0x6ba43c, eax, ecx);
    return eax;
}
// @lift 0071BD1B branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0071BB70_0071BD1B()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network_destroy_0071DFA0();
    edx = g_A7AF1C;
    eax = g_A7AF18;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clNetwork__create_00716B50(eax, edx);
    At<uint32_t>(g_EAEF2C) = 0x258;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
// @lift 0071BE7C branches=0 indirect=1 residual=0
uint32_t mid_entry_of_0071BB70_0071BE7C()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, 0x71c04a, 0x71c03d, 0x71c02a, 0x71c01d, 0x14, 0x71bf60, 0x71bf53, 0x71bf35, 0x71befc, 0x71bec9);
    return eax;
}
// @lift 0074D3B2 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0074D1A0_0074D3B2()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t loc_m48;

    At<uint16_t>((StackFrameBase() + 0xffffffd4)) = (ecx & 0xFFFFu);
    single_call_security_check_cookie_0074D338();
    edx = loc_m48;
    edx = edx;
    alias_of___security_check_cookie_0074D32D();
    return {};
    return {};
}
// @lift 00780A4D branches=0 indirect=1 residual=0
uint32_t mid_entry_of_00780970_00780A4D()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 1, 0x780da8, eax, eax, 0x780d8a, eax, 1, 0x780d73, edx, 1, 0x780d5c, edx, 2, 0x780d45, edx, 1, 0x780d1f, eax, ecx, 0x780ce8, eax, edx, 0x780c86, edx, 0x780c0b, eax, 0x780b8c, eax, 0x780b04, eax, eax);
    return eax;
}
// @lift 007E8EC1 branches=5 indirect=0 residual=0
uint32_t mid_entry_of_007E89D0_007E8EC1()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    At<uint32_t>(g_networkOwner) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    asset_eggslotitem_bin_007B88A0();
    ecx = At<uint32_t>(g_sequenceManager);
    eax = g_EAEE74;
    if (eax == ebx) goto L_007E8F27;
    if (At<uint32_t>(g_sceneManager) == ebx) goto L_007E8F27;
    if (ecx == 0) goto L_007E8EF2;
    edx = At<uint32_t>((ecx + 0x3c));
    goto L_007E8EF5;
    L_007E8EF2:
    edx = (edx | 0xffffffff);
    L_007E8EF5:
    if (At<uint8_t>(eax) == (ebx & 0xFFu)) goto L_007E8F27;
    ecx = At<uint32_t>((eax + 0x54));
    ecx = (ecx + (ecx * 4));
    At<uint8_t>(((eax + (ecx * 4)) + 4)) = (ebx & 0xFFu);
    ecx = At<uint32_t>((eax + 0x54));
    ecx = (ecx + (ecx * 4));
    if (At<uint32_t>(((eax + (ecx * 4)) + 8)) == edx) goto L_007E8F27;
    ecx = At<uint32_t>((eax + 0x54));
    ecx = (ecx + (ecx * 4));
    At<uint32_t>(((eax + (ecx * 4)) + 8)) = edx;
    ecx = At<uint32_t>((eax + 0x54));
    edx = (ecx + (ecx * 4));
    At<uint32_t>(((eax + (edx * 4)) + 0xc)) = 0x4650;
    L_007E8F27:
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
// @lift 008076FA branches=0 indirect=0 residual=0 args=81
uint32_t mid_entry_of_008073E0_008076FA(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a6, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a16, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a80)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = a16;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_screen_label_append_00849890(0, 0, 0, 0, 0, 0, 0);
    esi = a6;
    edi = (edi + 0x1a);
    ebx = ebx + 0x10;
    goto L_0080777A;
    L_0080777A:
    esi = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackPointer() + 0x24)) = esi;
    msg_exit_008075E0();
    ecx = a80;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = (ecx ^ StackPointer());
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 00807B42 branches=0 indirect=0 residual=0 args=13
uint32_t mid_entry_of_008073E0_00807B42(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a12)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    _p = ((int64_t)(int32_t)(eax) * 0x1a);
    eax = (uint32_t)_p;
    esi = a12;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    font_text_subsystem_004B91C0(eax, edi);
    esi = a4;
    edi = (edi + 0x1a);
    ebx = ebx + 0x10;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clTestModeMenuManager__update();
    return eax;
    return eax;
}
// @lift 00807B47 branches=0 indirect=0 residual=0 args=15
uint32_t mid_entry_of_008073E0_00807B47(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a6, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a14)
{
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    esi = a14;
    ebx = ebx;
    esi = esi;
    edi = edi;
    font_text_subsystem_004B91C0();
    esi = a6;
    edi = (edi + 0x1a);
    ebx = ebx + 0x10;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clTestModeMenuManager__update();
    return {};
    return {};
}
// @lift 00807C10 branches=12 indirect=0 residual=11
uint32_t mid_entry_of_00807BF0_00807C10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    L_00807C10:
    eax = At<uint16_t>((edx + (ecx * 2)));
    edi = 0x30;
    edi = 0x39;
    eax = (eax + 0xfffffee0);
    goto L_00807D30;
    edi = 0x61;
    edi = 0x7a;
    eax = (eax + 0xfffffee0);
    goto L_00807D30;
    edi = 0x41;
    edi = 0x5a;
    eax = (eax + 0xfffffee0);
    goto L_00807D30;
    edi = 0x20;
    if (!ZeroFlag()) goto L_00807C82;
    eax = 0x3000;
    goto L_00807D30;
    L_00807C82:
    edi = 0x2e;
    if (!ZeroFlag()) goto L_00807C96;
    eax = 0xff0e;
    goto L_00807D30;
    L_00807C96:
    edi = 0x2d;
    if (!ZeroFlag()) goto L_00807CAA;
    eax = 0x2010;
    goto L_00807D30;
    L_00807CAA:
    edi = 0x5f;
    if (!ZeroFlag()) goto L_00807CBB;
    eax = 0xff3f;
    goto L_00807D30;
    L_00807CBB:
    edi = 0x3b;
    if (!ZeroFlag()) goto L_00807CCC;
    eax = 0xff1b;
    goto L_00807D30;
    L_00807CCC:
    edi = 0x2c;
    if (!ZeroFlag()) goto L_00807CDD;
    eax = 0xff0c;
    goto L_00807D30;
    L_00807CDD:
    edi = 0x3f;
    if (!ZeroFlag()) goto L_00807CEE;
    eax = 0xff1f;
    goto L_00807D30;
    L_00807CEE:
    edi = 0x28;
    if (!ZeroFlag()) goto L_00807CFF;
    eax = 0xff08;
    goto L_00807D30;
    L_00807CFF:
    edi = 0x29;
    if (!ZeroFlag()) goto L_00807D10;
    eax = 0xff09;
    goto L_00807D30;
    L_00807D10:
    edi = 0x2f;
    if (!ZeroFlag()) goto L_00807D21;
    eax = 0xff0f;
    goto L_00807D30;
    L_00807D21:
    edi = 0x3a;
    if (!ZeroFlag()) goto L_00807D34;
    eax = 0xff1a;
    L_00807D30:
    At<uint16_t>((edx + (ecx * 2))) = (eax & 0xFFFFu);
    L_00807D34:
    ecx = (ecx + 1);
    if ((int32_t)ecx < (int32_t)esi) goto L_00807C10;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00807C50 branches=11 indirect=0 residual=11
uint32_t mid_entry_of_00807BF0_00807C50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    edi = 0x41;
    edi = 0x5a;
    eax = (eax + 0xfffffee0);
    goto L_00807D30;
    edi = 0x20;
    if (!ZeroFlag()) goto L_00807C82;
    eax = 0x3000;
    goto L_00807D30;
    L_00807C82:
    edi = 0x2e;
    if (!ZeroFlag()) goto L_00807C96;
    eax = 0xff0e;
    goto L_00807D30;
    L_00807C96:
    edi = 0x2d;
    if (!ZeroFlag()) goto L_00807CAA;
    eax = 0x2010;
    goto L_00807D30;
    L_00807CAA:
    edi = 0x5f;
    if (!ZeroFlag()) goto L_00807CBB;
    eax = 0xff3f;
    goto L_00807D30;
    L_00807CBB:
    edi = 0x3b;
    if (!ZeroFlag()) goto L_00807CCC;
    eax = 0xff1b;
    goto L_00807D30;
    L_00807CCC:
    edi = 0x2c;
    if (!ZeroFlag()) goto L_00807CDD;
    eax = 0xff0c;
    goto L_00807D30;
    L_00807CDD:
    edi = 0x3f;
    if (!ZeroFlag()) goto L_00807CEE;
    eax = 0xff1f;
    goto L_00807D30;
    L_00807CEE:
    edi = 0x28;
    if (!ZeroFlag()) goto L_00807CFF;
    eax = 0xff08;
    goto L_00807D30;
    L_00807CFF:
    edi = 0x29;
    if (!ZeroFlag()) goto L_00807D10;
    eax = 0xff09;
    goto L_00807D30;
    L_00807D10:
    edi = 0x2f;
    if (!ZeroFlag()) goto L_00807D21;
    eax = 0xff0f;
    goto L_00807D30;
    L_00807D21:
    edi = 0x3a;
    if (!ZeroFlag()) goto L_00807D34;
    eax = 0xff1a;
    L_00807D30:
    At<uint16_t>((edx + (ecx * 2))) = (eax & 0xFFFFu);
    L_00807D34:
    ecx = (ecx + 1);
    mid_entry_of_00807BF0_00807C10();
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0080FF20 branches=32 indirect=0 residual=17 args=661
uint32_t mid_entry_of_0080F370_0080FF20(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a660)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    int64_t _n;
    int32_t _d;
    uint8_t loc_mF;
    double fp1;
    uint8_t loc_mB;

    (void)_d; // written only
    (void)_n; // written only
    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (At<uint32_t>((esi + 0x30)) == 6) goto L_008100C8;
    eax = g_EC29F4;
    ecx = At<uint32_t>((eax + 0x10));
    ecx = At<uint32_t>((ecx + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0080FF5E;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0080FF62;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mF) & 0xFFu);
    L_0080FF5E:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_0080FFB1;
    L_0080FF62:
    eax = At<uint32_t>((esi + 0x10));
    edx = At<uint32_t>(((eax * 4) + g_98BE7C));
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = At<uint32_t>(((eax * 4) + g_98BE6C));
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = ecx;
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = (At<uint32_t>(((esi + (eax * 4)) + 0x14)) + 1);
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    L_0080FFB1:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0080FFCB;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0080FFCF;
    L_0080FFCB:
    if ((ecx & 0xFFu) == 0) goto L_00810004;
    L_0080FFCF:
    eax = At<uint32_t>((esi + 0x10));
    edx = At<uint32_t>(((eax * 4) + g_98BE6C));
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = At<uint32_t>(((eax * 4) + g_98BE7C));
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = ecx;
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = (At<uint32_t>(((esi + (eax * 4)) + 0x14)) - 1);
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    L_00810004:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_00810006:
    eax = At<uint32_t>((esi + 0x10));
    if (!ZeroFlag()) goto L_00810018;
    eax = At<uint32_t>((esi + 0x18));
    goto L_00810086;
    L_00810018:
    if (!ZeroFlag()) goto L_00810089;
    eax = At<uint32_t>((esi + 0x18));
    if (eax >= At<uint32_t>((esi + 0x1c))) goto L_00810089;
    edx = g_EC29F4;
    eax = At<uint32_t>((edx + 0x10));
    ecx = At<uint32_t>((eax + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_00810058;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0081005C;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mF) & 0xFFu);
    L_00810058:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_00810065;
    L_0081005C:
    At<uint32_t>((esi + 0x1c)) = 1;
    goto L_00810089;
    L_00810065:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0081007F;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_00810083;
    L_0081007F:
    if ((ecx & 0xFFu) == 0) goto L_00810089;
    L_00810083:
    eax = At<uint32_t>((esi + 0x18));
    L_00810086:
    At<uint32_t>((esi + 0x1c)) = eax;
    L_00810089:
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    if ((At<uint8_t>((edx + 0x80)) & 0x10) == 0) goto L_008101C9;
    eax = g_EC2A08;
    ecx = At<uint32_t>((eax + 0x190));
    ecx = ecx + 0x30;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    asset_testmode_bin_00600F20();
    At<uint32_t>((esi + 0x30)) = 6;
    goto L_008101C9;
    L_008100C8:
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    ecx = At<uint32_t>((edx + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_008100FB;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_008100FF;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mB) & 0xFFu);
    L_008100FB:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_0081012E;
    L_008100FF:
    eax = (eax ^ eax);
    edx = (eax + 4);
    ecx = (ecx | 0xffffffff);
    At<uint32_t>((esi + 0x10)) = At<uint32_t>((esi + 0x10)) + ecx;
    if (!SignFlag()) goto L_0081010F;
    At<uint32_t>((esi + 0x10)) = edx;
    L_0081010F:
    edi = At<uint32_t>((esi + 0x10));
    edi = (edi + edi);
    if (At<uint8_t>(((StackPointer() + (edi * 8)) + 0x28)) == 0) goto L_00810123;
    eax = (eax + 1);
    goto L_00810177;
    L_00810123:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810179;
    L_0081012E:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_00810148;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0081014C;
    L_00810148:
    if ((ecx & 0xFFu) == 0) goto L_00810172;
    L_0081014C:
    eax = (eax ^ eax);
    edx = 4;
    At<uint32_t>((esi + 0x10)) = (At<uint32_t>((esi + 0x10)) + 1);
    At<uint32_t>((esi + 0x10)) = ebx;
    ecx = At<uint32_t>((esi + 0x10));
    ecx = (ecx + ecx);
    if (At<uint8_t>(((StackPointer() + (ecx * 8)) + 0x28)) == 0) goto L_00810123;
    eax = (eax + 1);
    goto L_00810177;
    L_00810172:
    edx = 4;
    L_00810177:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_00810179:
    eax = g_EC29F4;
    ecx = At<uint32_t>((eax + 0x10));
    if ((At<uint8_t>((ecx + 0x80)) & 0x10) == 0) goto L_008101C9;
    eax = At<uint32_t>((esi + 0x10));
    if (!ZeroFlag()) goto L_008101C9;
    eax = g_EAD0C8;
    if (eax == 0) goto L_008101C9;
    edx = At<uint32_t>((eax + 0x38));
    eax = At<uint32_t>(edx);
    if (eax == 0) goto L_008101C9;
    L_008101B0:
    if (esi == 0) goto L_008101BE;
    eax = At<uint32_t>((eax + 0x10));
    if (!ZeroFlag()) goto L_008101B0;
    goto L_008101C9;
    L_008101BE:
    At<uint32_t>(eax) = 3;
    goto L_008101C9;
    At<uint32_t>((esi + 0x30)) = eax;
    L_008101C9:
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
    ecx = a660;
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
// @lift 0080FF22 branches=31 indirect=0 residual=14
uint32_t alias_of_mid_entry_of_0080F370_0080FF20_0080FF22()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _n;
    int32_t _d;
    uint8_t loc_mF;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    uint8_t loc_mB;

    (void)_d; // written only
    (void)_n; // written only
    if (At<uint32_t>((esi + 0x30)) == 6) goto L_008100C8;
    eax = g_EC29F4;
    ecx = At<uint32_t>((eax + 0x10));
    ecx = At<uint32_t>((ecx + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0080FF5E;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0080FF62;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mF) & 0xFFu);
    L_0080FF5E:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_0080FFB1;
    L_0080FF62:
    eax = At<uint32_t>((esi + 0x10));
    edx = At<uint32_t>(((eax * 4) + g_98BE7C));
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = At<uint32_t>(((eax * 4) + g_98BE6C));
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = ecx;
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = (At<uint32_t>(((esi + (eax * 4)) + 0x14)) + 1);
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    L_0080FFB1:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0080FFCB;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0080FFCF;
    L_0080FFCB:
    if ((ecx & 0xFFu) == 0) goto L_00810004;
    L_0080FFCF:
    eax = At<uint32_t>((esi + 0x10));
    edx = At<uint32_t>(((eax * 4) + g_98BE6C));
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = At<uint32_t>(((eax * 4) + g_98BE7C));
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = ecx;
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint32_t>(((esi + (eax * 4)) + 0x14)) = (At<uint32_t>(((esi + (eax * 4)) + 0x14)) - 1);
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810006;
    L_00810004:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_00810006:
    eax = At<uint32_t>((esi + 0x10));
    if (!ZeroFlag()) goto L_00810018;
    eax = At<uint32_t>((esi + 0x18));
    if (eax >= At<uint32_t>((esi + 0x1c))) goto L_00810089;
    goto L_00810086;
    L_00810018:
    if (eax != 2) goto L_00810089;
    eax = At<uint32_t>((esi + 0x18));
    if (eax >= At<uint32_t>((esi + 0x1c))) goto L_00810089;
    edx = g_EC29F4;
    eax = At<uint32_t>((edx + 0x10));
    ecx = At<uint32_t>((eax + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_00810058;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0081005C;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mF) & 0xFFu);
    L_00810058:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_00810065;
    L_0081005C:
    At<uint32_t>((esi + 0x1c)) = 1;
    goto L_00810089;
    L_00810065:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_0081007F;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_00810083;
    L_0081007F:
    if ((ecx & 0xFFu) == (ebx & 0xFFu)) goto L_00810089;
    L_00810083:
    eax = At<uint32_t>((esi + 0x18));
    L_00810086:
    At<uint32_t>((esi + 0x1c)) = eax;
    L_00810089:
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    eax = g_EC2A08;
    ecx = At<uint32_t>((eax + 0x190));
    ecx = ecx + 0x30;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    asset_testmode_bin_00600F20();
    At<uint32_t>((esi + 0x30)) = 6;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    L_008100C8:
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    ecx = At<uint32_t>((edx + 0x80));
    eax = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((5 >> 1) & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((StackPointer() + 0xf)) = (edx & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_008100FB;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_008100FF;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(loc_mB) & 0xFFu);
    L_008100FB:
    if ((edx & 0xFFu) == (ebx & 0xFFu)) goto L_0081012E;
    L_008100FF:
    eax = (eax ^ eax);
    edx = (eax + 4);
    ecx = (ecx | 0xffffffff);
    L_00810107:
    At<uint32_t>((esi + 0x10)) = At<uint32_t>((esi + 0x10)) + ecx;
    if (!SignFlag()) goto L_0081010F;
    At<uint32_t>((esi + 0x10)) = edx;
    L_0081010F:
    edi = At<uint32_t>((esi + 0x10));
    edi = (edi + edi);
    if (At<uint8_t>(((StackPointer() + (edi * 8)) + 0x28)) == 1) goto L_00810123;
    eax = (eax + 1);
    if ((int32_t)eax < (int32_t)5) goto L_00810107;
    goto L_00810177;
    L_00810123:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((esi + 0x24)) = fp0;
    fp1 = At<float>((esi + 0x28));
    At<float>((esi + 0x2c)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00810179;
    L_0081012E:
    eax = At<uint32_t>((esi + 0xc));
    ecx = (ecx & ~0xFFu) | ((6 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    if ((int32_t)eax <= (int32_t)0x14) goto L_00810148;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if ((edx & edx) == 0) goto L_0081014C;
    L_00810148:
    if ((ecx & 0xFFu) == (ebx & 0xFFu)) goto L_00810172;
    L_0081014C:
    eax = (eax ^ eax);
    edx = 4;
    L_00810153:
    At<uint32_t>((esi + 0x10)) = (At<uint32_t>((esi + 0x10)) + 1);
    At<uint32_t>((esi + 0x10)) = ebx;
    ecx = At<uint32_t>((esi + 0x10));
    ecx = (ecx + ecx);
    if (At<uint8_t>(((StackPointer() + (ecx * 8)) + 0x28)) == 1) goto L_00810123;
    eax = (eax + 1);
    if ((int32_t)eax < (int32_t)5) goto L_00810153;
    goto L_00810177;
    L_00810172:
    edx = 4;
    L_00810177:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_00810179:
    eax = g_EC29F4;
    ecx = At<uint32_t>((eax + 0x10));
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    eax = At<uint32_t>((esi + 0x10));
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if ((int32_t)eax <= (int32_t)3) goto L_008101C6;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    eax = g_EAD0C8;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    edx = At<uint32_t>((eax + 0x38));
    eax = At<uint32_t>(edx);
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    L_008101B0:
    if (esi == At<uint32_t>((eax + 4))) goto L_008101BE;
    eax = At<uint32_t>((eax + 0x10));
    if (eax != ebx) goto L_008101B0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    L_008101BE:
    At<uint32_t>(eax) = 3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    L_008101C6:
    At<uint32_t>((esi + 0x30)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_0080F370_008101C9(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 008143E2 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008131F0_008143E2(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    Sprite__vtable_init_004B9240(esi, edx);
    ecx = g_A5C8FC;
    eax = a3;
    eax = (eax + 1);
    At<uint32_t>((StackPointer() + 0x20)) = eax;
    alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008141D7();
    eax = g_EAEC58;
    edi = 0x1a;
    alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_0081457D();
    edi = 0xf;
    alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008144E3();
    eax = At<uint32_t>((esi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_00814482;
    eax = At<uint32_t>((esi + 0x94));
    At<uint32_t>((esi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    edx = (edi + (edi * 2));
    ecx = 0x190;
    ecx = (ecx - edx);
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x530));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    Sprite__vtable_init_004B9240(esi, edx, ecx, 0x2a4, ecx, edx, ebx, 0, 0);
    L_00814482:
    eax = At<uint32_t>((esi + 0xa0));
    ecx = At<uint32_t>(eax);
    mid_entry_of_008131F0_00814633();
    eax = At<uint32_t>((esi + 0x94));
    At<uint32_t>((esi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    edx = ((edi + (edi * 2)) + 0x2a8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_008131F0_008144B6();
    return eax;
    return eax;
}
// @lift 008144B6 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008131F0_008144B6()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x81481b, 0x81480c, eax, 0x8147fc, edx, ebx, 0x8147eb, ecx, 0x8147d7, edx, ebx, 0x814633, esi, ecx, edx, 0x2a4, ecx);
    return eax;
}
// @lift 00814633 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008131F0_00814633()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edi, ecx, 0x81481b, 0x81480c, eax, 0x8147fc, edx, ebx, 0x8147eb, ecx, 0x8147d7, edx, ebx);
    return eax;
}
// @lift 0082FDF0 branches=24 indirect=0 residual=4 args=949
uint32_t mid_entry_of_0082F290_0082FDF0(uint32_t, uint32_t a1, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a77, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a84, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a945, uint32_t, uint32_t, uint32_t a948)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;
    uint32_t loc_m20;
    uint32_t loc_m8;
    uint32_t loc_m3C;
    uint32_t loc_m44;
    double fp0;
    double fp1;
    uint32_t loc_m1C;
    double fp2;
    uint32_t loc_m2C;
    double fp3;
    uint32_t loc_m28;
    uint32_t loc_m24;
    double fp4;
    uint32_t loc_m48;
    uint32_t loc_m40;
    uint32_t loc_m164;

    if (!ZeroFlag()) goto L_0082FE30;
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_0082FEEC;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1f8;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4ed0));
    edx = a1;
    edx = edx + 0x1b3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_0082FEE5_0082FD20(ebx, 0, 0);
    L_0082FE30:
    eax = a84;
    ecx = g_9B5874;
    L_0082FE40:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_0082FE66;
    if (((edx & 0xFFFFu) & (edx & 0xFFFFu)) == 0) goto L_0082FE62;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_0082FE66;
    eax = (eax + 4);
    ecx = (ecx + 4);
    if (!ZeroFlag()) goto L_0082FE40;
    L_0082FE62:
    eax = (eax ^ eax);
    goto L_0082FE6B;
    L_0082FE66:
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = eax - 0xffffffff - (CarryFlag() ? 1 : 0);
    L_0082FE6B:
    if (!ZeroFlag()) goto L_0082FEC7;
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_0082FEEC;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1f9;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4ef8));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x4f00));
    edx = loc_m4;
    ecx = At<uint32_t>((eax + 4));
    edx = (edx + 0x1b3);
    edx = At<uint32_t>((eax + 8));
    ecx = (ecx + (ecx * 4));
    ecx = (edx + (ecx * 2));
    edx = At<uint32_t>((eax + 0x4f18));
    ecx = ((edx + (ecx * 4)) + 0xc);
    ecx = ecx + eax;
    goto L_0082FEE5;
    L_0082FEC7:
    eax = loc_m20;
    eax = eax + 0x1b3;
    edx = loc_m8;
    ecx = a77;
    L_0082FEE5:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, ecx, eax, esi, 0, 0, ebx, edx, 0, edx, esi, ecx, edx, ebx, 0, 0);
    L_0082FEEC:
    eax = loc_m3C;
    eax = (eax + 1);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    clTestModeMenuUpDateCheck__member_0082FA54();
    ebx = loc_m44;
    edx = ebx;
    edx = (0x10 >> 4);
    eax = (edx & 0xFFu);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    ecx = ebx;
    ecx = (8 >> 4);
    fp0 = At<uint32_t>((StackPointer() + 0x10));
    edx = (ecx & 0xFFu);
    fp1 = static_cast<double>(g_A17920);
    fp0 = (fp0 * fp1);
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    esi = loc_m1C;
    eax = (ebx & 0xFFu);
    At<float>((StackPointer() + 0x28)) = fp0;
    fp2 = At<uint32_t>((StackPointer() + 0x10));
    edx = loc_m2C;
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    fp2 = (fp2 * fp1);
    ecx = ebx;
    ecx = (0x18 >> 4);
    At<float>((StackPointer() + 0x3c)) = fp2;
    eax = StackPointer();
    fp3 = At<uint32_t>((StackPointer() + 0x20));
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    ecx = loc_m28;
    At<uint32_t>(eax) = edx;
    fp3 = (fp3 * fp1);
    At<uint32_t>((eax + 4)) = ecx;
    At<float>((StackPointer() + 0x48)) = fp3;
    edx = loc_m24;
    fp4 = At<uint32_t>((StackPointer() + 0x28));
    At<uint32_t>((eax + 8)) = edx;
    edx = 0x190;
    fp1 = (fp1 * fp4);
    At<float>((StackPointer() + 0x4c)) = fp1;
    ecx = loc_m20;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = 0x23c;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    screen_label_append(g_A0EC30, 0);
    fp0 = 1.0;
    At<float>((StackPointer() + 0x38)) = fp0;
    edx = loc_m48;
    At<float>((StackPointer() + 0x3c)) = fp0;
    ecx = loc_m44;
    At<float>((StackPointer() + 0x40)) = fp0;
    eax = StackPointer();
    At<float>((StackPointer() + 0x44)) = fp0;
    At<uint32_t>(eax) = edx;
    edx = loc_m40;
    At<uint32_t>((eax + 4)) = ecx;
    ecx = loc_m3C;
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = 0x1f0;
    edx = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    screen_label_append(g_A0EE78, 0);
    eax = g_EAEC58;
    if ((eax & eax) == 0) goto L_00830024;
    edx = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(edx);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_00830084;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1a7;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4228));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x4230));
    goto L_00830060;
    L_00830024:
    ecx = At<uint32_t>((edi + 0xa0));
    edx = At<uint32_t>(ecx);
    if (At<uint8_t>((edx + 0x40)) == 0) goto L_00830084;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1a7;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4228));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x4230));
    L_00830060:
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x4248));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x190, 0x1a0, ecx, edx, ebx, 0, 0, 0xfa, 0x1a0, ecx, edx, ebx, 0, 0);
    eax = g_EAEC58;
    L_00830084:
    esi = 0x1a;
    if ((eax & eax) == 0) goto L_008301FF;
    esi = 0xf;
    if (eax == 0) goto L_00830163;
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_00830101;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    edx = (esi + (esi * 2));
    ecx = 0x190;
    ecx = (ecx - edx);
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x530));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, ecx, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_00830101:
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    edx = ((esi + (esi * 2)) + 0x2a8);
    L_00830136:
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x540));
    ecx = At<uint32_t>((eax + 4));
    edx = At<uint32_t>((eax + 8));
    ecx = (ecx + (ecx * 4));
    ecx = (edx + (ecx * 2));
    edx = At<uint32_t>((eax + 0x558));
    ecx = ((edx + (ecx * 4)) + 0xc);
    ecx = ecx + eax;
    goto L_008302B1;
    L_00830163:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_008301C5;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    ecx = 0x50;
    ecx = (ecx - esi);
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 4));
    edx = At<uint32_t>((eax + 8));
    ecx = (ecx + (ecx * 4));
    ecx = (edx + (ecx * 2));
    edx = At<uint32_t>((eax + 0x530));
    ecx = ((edx + (ecx * 4)) + 0xc);
    ecx = ecx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, ecx, edx, 0x2a4, ecx, edx, 0xffffffff, 0, 0, ecx, edx, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_008301C5:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    edx = ((esi + (esi * 4)) + 0x2a8);
    goto L_00830136;
    L_008301FF:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_0083025B;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x530));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x190, 0x2a4, ecx, edx, 0xffffffff, 0, 0, edx, 0xffffffff, 0, 0);
    L_0083025B:
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x540));
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x558));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    L_008302B1:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x2a8, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_008302B7:
    esi = loc_m164;
    eax = (esi + 0x1c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_1_na_mpr0_008083E0(eax);
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    if ((At<uint8_t>((edx + 0x80)) & 0x10) == 0) goto L_0083030F;
    eax = g_EAD0C8;
    if ((eax & eax) == 0) goto L_0083030F;
    eax = At<uint32_t>((eax + 0x38));
    eax = At<uint32_t>(eax);
    if ((eax & eax) == 0) goto L_0083030F;
    L_008302E8:
    if (esi == At<uint32_t>((eax + 4))) goto L_00830309;
    eax = At<uint32_t>((eax + 0x10));
    if (!ZeroFlag()) goto L_008302E8;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = a945;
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
    L_00830309:
    At<uint32_t>(eax) = 3;
    L_0083030F:
    ecx = a948;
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
// @lift 0082FED0 branches=16 indirect=0 residual=1 args=960
uint32_t mid_entry_of_0082F290_0082FED0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a7, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a88, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a956, uint32_t, uint32_t, uint32_t a959)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;
    uint32_t loc_m18;
    double fp0;
    double fp1;
    double fp2;
    uint32_t loc_m0;
    double fp3;
    uint32_t returnAddress;
    double fp4;
    uint32_t loc_m1C;
    uint32_t loc_m14;
    uint32_t loc_m138;

    edx = a7;
    ecx = a88;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, ecx, eax, esi, 0, 0, ebx, edx, 0);
    eax = loc_m10;
    eax = (eax + 1);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    clTestModeMenuUpDateCheck__member_0082FA54();
    ebx = loc_m18;
    edx = ebx;
    edx = (0x10 >> 4);
    eax = (edx & 0xFFu);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    ecx = ebx;
    ecx = (8 >> 4);
    fp0 = At<uint32_t>((StackPointer() + 0x10));
    edx = (ecx & 0xFFu);
    fp1 = static_cast<double>(g_A17920);
    fp0 = (fp0 * fp1);
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    esi = a2;
    eax = (ebx & 0xFFu);
    At<float>((StackPointer() + 0x28)) = fp0;
    fp2 = At<uint32_t>((StackPointer() + 0x10));
    edx = loc_m0;
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    fp2 = (fp2 * fp1);
    ecx = ebx;
    ecx = (0x18 >> 4);
    At<float>((StackPointer() + 0x3c)) = fp2;
    eax = StackPointer();
    fp3 = At<uint32_t>((StackPointer() + 0x20));
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    ecx = returnAddress;
    At<uint32_t>(eax) = edx;
    fp3 = (fp3 * fp1);
    At<uint32_t>((eax + 4)) = ecx;
    At<float>((StackPointer() + 0x48)) = fp3;
    edx = a0;
    fp4 = At<uint32_t>((StackPointer() + 0x28));
    At<uint32_t>((eax + 8)) = edx;
    edx = 0x190;
    fp1 = (fp1 * fp4);
    At<float>((StackPointer() + 0x4c)) = fp1;
    ecx = a1;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = 0x23c;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    screen_label_append(g_A0EC30, 0);
    fp0 = 1.0;
    At<float>((StackPointer() + 0x38)) = fp0;
    edx = loc_m1C;
    At<float>((StackPointer() + 0x3c)) = fp0;
    ecx = loc_m18;
    At<float>((StackPointer() + 0x40)) = fp0;
    eax = StackPointer();
    At<float>((StackPointer() + 0x44)) = fp0;
    At<uint32_t>(eax) = edx;
    edx = loc_m14;
    At<uint32_t>((eax + 4)) = ecx;
    ecx = loc_m10;
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = 0x1f0;
    edx = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    screen_label_append(g_A0EE78, 0);
    eax = g_EAEC58;
    if ((eax & eax) == 0) goto L_00830024;
    edx = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(edx);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_00830084;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1a7;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4228));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x4230));
    goto L_00830060;
    L_00830024:
    ecx = At<uint32_t>((edi + 0xa0));
    edx = At<uint32_t>(ecx);
    if (At<uint8_t>((edx + 0x40)) == 0) goto L_00830084;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x1a7;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x4228));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x4230));
    L_00830060:
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x4248));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x190, 0x1a0, ecx, edx, ebx, 0, 0, 0xfa, 0x1a0, ecx, edx, ebx, 0, 0);
    eax = g_EAEC58;
    L_00830084:
    esi = 0x1a;
    if ((eax & eax) == 0) goto L_008301FF;
    esi = 0xf;
    if (eax == 0) goto L_00830163;
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_00830101;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    edx = (esi + (esi * 2));
    ecx = 0x190;
    ecx = (ecx - edx);
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x530));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, ecx, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_00830101:
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    edx = ((esi + (esi * 2)) + 0x2a8);
    L_00830136:
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x540));
    ecx = At<uint32_t>((eax + 4));
    edx = At<uint32_t>((eax + 8));
    ecx = (ecx + (ecx * 4));
    ecx = (edx + (ecx * 2));
    edx = At<uint32_t>((eax + 0x558));
    ecx = ((edx + (ecx * 4)) + 0xc);
    ecx = ecx + eax;
    goto L_008302B1;
    L_00830163:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_008301C5;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    ecx = 0x50;
    ecx = (ecx - esi);
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 4));
    edx = At<uint32_t>((eax + 8));
    ecx = (ecx + (ecx * 4));
    ecx = (edx + (ecx * 2));
    edx = At<uint32_t>((eax + 0x530));
    ecx = ((edx + (ecx * 4)) + 0xc);
    ecx = ecx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, ecx, edx, 0x2a4, ecx, edx, 0xffffffff, 0, 0, ecx, edx, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_008301C5:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    edx = ((esi + (esi * 4)) + 0x2a8);
    goto L_00830136;
    L_008301FF:
    edx = At<uint32_t>((edi + 0xa0));
    eax = At<uint32_t>(edx);
    if (At<uint8_t>((eax + 0x40)) == 0) goto L_0083025B;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x20;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x510));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x518));
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x530));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x190, 0x2a4, ecx, edx, 0xffffffff, 0, 0, edx, 0xffffffff, 0, 0);
    L_0083025B:
    eax = At<uint32_t>((edi + 0xa0));
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x40)) == 0) goto L_008302B7;
    eax = At<uint32_t>((edi + 0x94));
    At<uint32_t>((edi + 4)) = 0x21;
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>((ecx + 0x538));
    eax = ecx;
    ecx = At<uint32_t>((ecx + 0x540));
    ecx = At<uint32_t>((eax + 4));
    edx = (ecx + (ecx * 4));
    ecx = At<uint32_t>((eax + 8));
    edx = (ecx + (edx * 2));
    ecx = At<uint32_t>((eax + 0x558));
    edx = ((ecx + (edx * 4)) + 0xc);
    edx = edx + eax;
    L_008302B1:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Sprite__vtable_init_004B9240(edi, edx, 0x2a8, 0x2a4, ecx, edx, 0xffffffff, 0, 0);
    L_008302B7:
    esi = loc_m138;
    eax = (esi + 0x1c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_1_na_mpr0_008083E0(eax);
    ecx = g_EC29F4;
    edx = At<uint32_t>((ecx + 0x10));
    if ((At<uint8_t>((edx + 0x80)) & 0x10) == 0) goto L_0083030F;
    eax = g_EAD0C8;
    if ((eax & eax) == 0) goto L_0083030F;
    eax = At<uint32_t>((eax + 0x38));
    eax = At<uint32_t>(eax);
    if ((eax & eax) == 0) goto L_0083030F;
    L_008302E8:
    if (esi == At<uint32_t>((eax + 4))) goto L_00830309;
    eax = At<uint32_t>((eax + 0x10));
    if (!ZeroFlag()) goto L_008302E8;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = a956;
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
    L_00830309:
    At<uint32_t>(eax) = 3;
    L_0083030F:
    ecx = a959;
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
// @lift 00830BB9 branches=8 indirect=0 residual=2
uint32_t mid_entry_of_008303D0_00830BB9()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m8;
    uint32_t loc_mC;

    esi = (esi ^ esi);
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
// @lift 00834B1A branches=0 indirect=1 residual=0
uint32_t mid_entry_of_fnptr_addr_taken_00834AE9_00834B17_00834B1A()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x834b55, 0x834b4a, 0x834b3e, eax, 0);
    return eax;
}
// @lift 00834B1D branches=0 indirect=1 residual=0 this=ecx
uint32_t mid_entry_of_fnptr_addr_taken_00834AE9_00834B17_00834B1D(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    VCall(edx, self, 0x834b55, 0x834b4a, 0x834b3e, eax, 0);
    return eax;
}
// @lift 008689F2 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008689C6_008689F2()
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
// @lift 0087664D branches=0 indirect=1 residual=0 args=2
uint32_t mid_entry_of_008764D0_0087664D(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x876799, 0x876792, ecx, 0x876784, 0x87677b, 0x876767, 0x876736, eax, 0x876721, ebx, 0x87671b, 0x876712, ebx, 0x87670c, 0x8766c7);
    return eax;
}
// @lift 00878C3C branches=5 indirect=0 residual=4 args=29
uint32_t mid_entry_of_00877B50_00878C3C(uint32_t, uint32_t, uint32_t a2, uint32_t, uint32_t a4, uint32_t a5, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a10, uint32_t a11, uint32_t a12, uint32_t a13, uint32_t a14, uint32_t a15, uint32_t, uint32_t, uint32_t, uint32_t a19, uint32_t a20, uint32_t a21, uint32_t a22, uint32_t, uint32_t, uint32_t, uint32_t a26, uint32_t a27, uint32_t a28)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;
    double fp8;
    double fp9;
    double fp10;
    double fp11;
    double fp12;
    double fp13;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    ecx = a4;
    At<float>((StackPointer() + 0x1c)) = fp1;
    fp2 = BitCastFloat(a5);
    fp3 = fp2;
    fp3 = (fp3 * At<float>(esi));
    At<float>(esi) = fp3;
    fp4 = fp2;
    fp4 = (fp4 * At<float>((esi + 4)));
    At<float>((esi + 4)) = fp4;
    fp2 = (fp2 * At<float>((esi + 8)));
    At<float>((esi + 8)) = fp2;
    fp5 = BitCastFloat(a13);
    fp6 = static_cast<double>(g_A17D60);
    fp5 = (fp5 * fp6);
    At<float>((StackPointer() + 0x3c)) = fp5;
    fp7 = BitCastFloat(a14);
    fp7 = (fp7 * fp6);
    st[(ft0 + 0) & 7] = fp6;
    st[(ft0 + 1) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp7;
    fpu_top = (ft0 + 7) & 7;
    goto L_00878CDB;
    L_00878CDB:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>((StackPointer() + 0x40)) = fp0;
    fp1 = (fp1 * BitCastFloat(a15));
    At<float>((StackPointer() + 0x44)) = fp1;
    fpu_top = (ft0 + 2) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = BitCastFloat(a26);
    fp2 = fp1;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp3 = BitCastFloat(a15);
    fp4 = BitCastFloat(a14);
    fp5 = BitCastFloat(a13);
    fp6 = BitCastFloat(a21);
    st[(ft0 + 4) & 7] = fp6;
    st[(ft0 + 5) & 7] = fp5;
    st[(ft0 + 6) & 7] = fp4;
    st[(ft0 + 7) & 7] = fp3;
    fpu_top = (ft0 + 4) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 4) & 7];
    fp0 = BitCastFloat(a27);
    fp2 = fp1;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ft0 = fpu_top;
    fp1 = st[(ft0 + 4) & 7];
    fp0 = BitCastFloat(a28);
    fp2 = fp1;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    ft0 = fpu_top;
    fp1 = st[(ft0 + 2) & 7];
    fp3 = st[(ft0 + 1) & 7];
    fp4 = st[(ft0 + 0) & 7];
    fp6 = st[(ft0 + 3) & 7];
    fp8 = st[(ft0 + 4) & 7];
    fp0 = BitCastFloat(a20);
    fp0 = (fp0 * fp1);
    fp2 = BitCastFloat(a19);
    fp2 = (fp2 * fp3);
    fp0 = (fp0 + fp2);
    fp5 = fp4;
    fp5 = (fp5 * fp6);
    fp0 = (fp0 + fp5);
    At<float>((StackPointer() + 0x1c)) = fp0;
    fp7 = BitCastFloat(a5);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if ((((eax >> 8) & 0xFFu) & 0x41) == 0) goto L_00878D75;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 1) & 7];
    edx = At<uint32_t>((ebx + 0x74));
    fp1 = fp0;
    fp3 = fp2;
    fp3 = fp3;
    fp1 = fp1;
    fp4 = At<float>((edx + 4));
    fp5 = static_cast<float>(g_EAFF4C);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 4) & 7;
    ft0 = fpu_top;
    fp0 = At<float>(((ebx + (ecx * 4)) + 0x90));
    fp0 = (fp0 * static_cast<double>(g_A17EB8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    goto L_00878DD8;
    L_00878D75:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 0) & 7];
    fp4 = st[(ft0 + 2) & 7];
    fp6 = st[(ft0 + 3) & 7];
    fp0 = At<float>(esi);
    fp1 = (fp1 + fp0);
    At<float>(esi) = fp1;
    fp3 = At<float>((esi + 4));
    fp4 = (fp4 + fp3);
    At<float>((esi + 4)) = fp4;
    fp5 = At<float>((esi + 8));
    fp6 = (fp6 + fp5);
    At<float>((esi + 8)) = fp6;
    fp7 = At<float>(esi);
    fp7 = (fp7 - BitCastFloat(a10));
    At<float>(esi) = fp7;
    fp8 = At<float>((esi + 4));
    fp8 = (fp8 - BitCastFloat(a11));
    At<float>((esi + 4)) = fp8;
    fp9 = At<float>((esi + 8));
    fp9 = (fp9 - BitCastFloat(a12));
    At<float>((esi + 8)) = fp9;
    fp10 = BitCastFloat(a20);
    fp10 = (fp10 * At<float>((esi + 4)));
    fp11 = BitCastFloat(a19);
    fp11 = (fp11 * At<float>(esi));
    fp10 = (fp10 + fp11);
    fp12 = At<float>((esi + 8));
    fp2 = (fp2 * fp12);
    fp2 = (fp2 + fp10);
    At<float>((StackPointer() + 0x1c)) = fp2;
    fp13 = BitCastFloat(a5);
    fp13 = (fp13) / static_cast<double>(g_A18090);
    fp13 = (fp13 + At<float>(((ebx + (ecx * 4)) + 0x90)));
    st[(ft0 + 3) & 7] = fp13;
    fpu_top = (ft0 + 3) & 7;
    L_00878DD8:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>(((ebx + (ecx * 4)) + 0x90)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>(((StackPointer() + (ecx * 4)) + 0x2b0)) = fp0;
    alias_of_mid_entry_of_00877B50_00878E61_00878E8A(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    ft0 = fpu_top;
    fp0 = At<float>((ebx + 0x62c));
    fp0 = (fp0 * BitCastFloat(a22));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    if (!ZeroFlag()) goto L_00878E08;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_00878E59;
    L_00878E08:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp0 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp3 = At<float>(((ebx + (ecx * 4)) + 0x90));
    st[(ft0 + 0) & 7] = fp3;
    st[(ft0 + 1) & 7] = fp2;
    st[(ft0 + 2) & 7] = fp1;
    if (!ZeroFlag()) goto L_00878E23;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_00878E23:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_00878E57;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp2 = At<float>(((ebx + (ecx * 4)) + 0x90));
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 1) & 7] = fp1;
    if (!ZeroFlag()) goto L_00878E4D;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_00878E4D:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    st[(ft0 + 0) & 7] = fp1;
    goto L_00878E59;
    L_00878E57:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 1) & 7] = fp0;
    L_00878E59:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x1c)) = fp0;
    fp1 = BitCastFloat(a5);
    st[(ft0 + 0) & 7] = fp1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    mid_entry_of_00877B50_00878E61();
    return eax;
    return eax;
}
// @lift 00878E61 branches=1 indirect=0 residual=1
uint32_t mid_entry_of_00877B50_00878E61()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp2;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>(((StackPointer() + (ecx * 4)) + 0x2b0)) = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp2 = At<float>(((ebx + (ecx * 4)) + 0x90));
    st[(ft0 + 0) & 7] = fp1;
    st[(ft0 + 1) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 7) & 7;
    if (ParityFlag()) goto L_00878F1F;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 2) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp0 = (fp1 - fp0);
    st[(ft0 + 2) & 7] = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    clAbnmlRabbitEar__member_00878F21();
    L_00878F1F:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 2) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + fp1);
    st[(ft0 + 2) & 7] = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    clAbnmlRabbitEar__member_00878F21();
    return eax;
    return eax;
}
// @lift 00878E8A branches=4 indirect=0 residual=4 args=30
uint32_t alias_of_mid_entry_of_00877B50_00878E61_00878E8A(uint32_t, uint32_t, uint32_t a2, uint32_t, uint32_t, uint32_t a5, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a22, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a29)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    double fp2;
    double fp3;

    ft0 = fpu_top;
    eax = a29;
    At<uint32_t>((eax + 0x48)) = (At<uint32_t>((eax + 0x48)) & 0xfff7ffff);
    fp0 = At<float>((ebx + 0x630));
    fp0 = (fp0 * BitCastFloat(a22));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    if (!ZeroFlag()) goto L_00878EB6;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    At<float>((StackPointer() + 0x1c)) = fp1;
    fp2 = BitCastFloat(a5);
    st[(ft0 + 1) & 7] = fp2;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    mid_entry_of_00877B50_00878E61();
    L_00878EB6:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 2) & 7];
    fp0 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp3 = At<float>(((ebx + (ecx * 4)) + 0x90));
    st[(ft0 + 0) & 7] = fp3;
    st[(ft0 + 1) & 7] = fp2;
    st[(ft0 + 2) & 7] = fp1;
    if (!ZeroFlag()) goto L_00878ED1;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_00878ED1:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp2 = st[(ft0 + 2) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_00878F10;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp2 = At<float>(((ebx + (ecx * 4)) + 0x90));
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 1) & 7] = fp1;
    if (!ZeroFlag()) goto L_00878EFB;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = -fp0;
    st[(ft0 + 0) & 7] = fp0;
    L_00878EFB:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 0x10)) = fp0;
    fp1 = BitCastFloat(a2);
    At<float>((StackPointer() + 0x1c)) = fp1;
    fp2 = BitCastFloat(a5);
    st[(ft0 + 0) & 7] = fp2;
    eax = eax;
    mid_entry_of_00877B50_00878E61();
    L_00878F10:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<float>((StackPointer() + 0x1c)) = fp1;
    fp2 = BitCastFloat(a5);
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 1) & 7] = fp0;
    eax = eax;
    mid_entry_of_00877B50_00878E61();
    return eax;
    return eax;
}
// @lift 00891E6E branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00891E4D_00891E6E()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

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
// @lift 00896DA1 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00896D83_00896DA1()
{
    uint32_t eax;
    uint32_t ecx;

    msg_missing_or_object_member_n_00896CFA();
    ecx = (StackFrameBase() + 0xffffffb0);
    eax = eax;
    ecx = ecx;
    std_string_dtor();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    single_call_security_check_cookie_00896D83();
    return eax;
    return eax;
}
// @lift 00896DAB branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008968A0_00896DAB()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (StackFrameBase() + 0xffffffb0);
    eax = eax;
    ecx = ecx;
    std_string_dtor();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    single_call_security_check_cookie_00896D83();
    return eax;
    return eax;
}
// @lift 00896E93 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008968A0_00896E93()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;

    eax = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    get_field_0x28_00897FB0(2);
    ecx = (StackFrameBase() + 0xffffffb0);
    ebx = (ebx & ~0xFFu) | ((eax & 0xFFu) & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    std_string_dtor();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    single_call_security_check_cookie_00896D81();
    return eax;
    return eax;
}
// @lift 00896FCB branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00896F93_00896FCB()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;

    ecx = ecx;
    ebx = ebx;
    get_field_0x28_00897FB0(2);
    ecx = (StackFrameBase() + 0xffffffb0);
    ebx = (ebx & ~0xFFu) | ((eax & 0xFFu) & 0xFFu);
    ecx = ecx;
    ebx = ebx;
    std_string_dtor();
    ecx = ecx;
    ebx = ebx;
    single_call_security_check_cookie_00896D81();
    return eax;
    return eax;
}
// @lift 00897A20 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008979FB_00897A20()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(g_943480, ecx, 0x897aec, eax, 0x897acf, eax, 0, 0xffffffff, 0x897ab8, edx, ecx, 0x897aa3, ebx, ecx, eax, 9, 0xd, 0xa, 0xc, 8, 0x5c, 0x2f, 0x22);
    return eax;
}
// @lift 00897A23 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_00897980_00897A23()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(g_943480, ecx, 0x897aec, eax, 0x897acf, eax, 0, 0xffffffff, 0x897ab8, edx, ecx, 0x897aa3, ebx, ecx, eax, 9, 0xd, 0xa, 0xc, 8, 0x5c, 0x2f, 0x22);
    return eax;
}
// @lift 00897B0A branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00897980_00897B0A()
{
    uint32_t ecx;
    uint32_t esi;

    ecx = esi;
    ecx = ecx;
    stl_string_runtime_00428320(1);
    mid_entry_of_008979FB_00897A20();
    ecx = ecx;
    single_call_008979FB_008979F9();
    return {};
    return {};
}
// @lift 00897B13 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00897980_00897B13()
{
    mid_entry_of_008979FB_00897A20();
    single_call_008979FB_008979F9();
    return {};
    return {};
}
// @lift 008ABE6E branches=2 indirect=0 residual=0
uint32_t mid_entry_of_008AB990_008ABE6E()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    uint32_t loc_m8;
    uint32_t loc_m14;
    uint32_t loc_m1C;

    L_008ABE6E:
    eax = At<uint8_t>((edi + 0x6c));
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = eax;
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = ecx;
    eax = g_94866C;
    if (eax > 0x10) goto L_008ABE85;
    eax = (StackFrameBase() + 0xffffffdc);
    L_008ABE85:
    if (ecx >= At<uint32_t>(eax)) goto L_008ABEAB;
    eax = loc_m8;
    edx = loc_m14;
    eax = (eax + ecx);
    eax = (eax & ~0xFFFFu) | (At<uint16_t>(((eax * 2) + g_EC6874)) & 0xFFFFu);
    edx = (edx + ecx);
    ecx = g_EC28A8;
    At<uint16_t>((ecx + (edx * 2))) = (eax & 0xFFFFu);
    ecx = loc_m1C;
    ecx = (ecx + 1);
    goto L_008ABE6E;
    L_008ABEAB:
    ecx = (ecx ^ ecx);
    eax = (edi + 0xbc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    mid_entry_of_008AB990_008ABEB3();
    return eax;
    return eax;
}
// @lift 008ABEB3 branches=4 indirect=0 residual=2
uint32_t mid_entry_of_008AB990_008ABEB3()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    L_008ABEB3:
    edx = At<uint8_t>((edi + 0x6b));
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = edx;
    edx = g_948670;
    if (edx > 4) goto L_008ABEC7;
    edx = (StackFrameBase() + 0xffffffdc);
    L_008ABEC7:
    if (ecx >= At<uint32_t>(edx)) goto L_008ABF38;
    if (!ZeroFlag()) goto L_008ABEF0;
    if (!ZeroFlag()) goto L_008ABEF0;
    ebx = g_EC28B0;
    edx = loc_m4;
    edx = (edx + ecx);
    edx = ((ebx + (edx * 2)) + 0xfffffff8);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>(edx) & 0xFFFFu);
    At<uint16_t>(eax) = (ebx & 0xFFFFu);
    ebx = (ebx ^ ebx);
    At<uint16_t>(edx) = (ebx & 0xFFFFu);
    L_008ABEF0:
    ebx = At<uint16_t>((eax + 0xfffffffc));
    edx = g_EC28A8;
    edx = (edx + (ecx * 8));
    At<uint16_t>(((edx + (esi * 1)) + 0x2ac)) = (ebx & 0xFFFFu);
    ebx = At<uint16_t>(eax);
    edx = g_EC28A8;
    edx = (edx + (ecx * 8));
    At<uint16_t>(((edx + (esi * 1)) + 0x2ae)) = (ebx & 0xFFFFu);
    edx = At<uint8_t>((eax + 2));
    ebx = g_EC28A8;
    ebx = (ebx + (ecx * 8));
    At<uint32_t>(((ebx + (esi * 1)) + 0x2b0)) = edx;
    ecx = (ecx + 1);
    eax = (eax + 0x1c);
    ebx = (ebx ^ ebx);
    goto L_008ABEB3;
    L_008ABF38:
    ecx = (ecx ^ ecx);
    eax = (edi + 0x12c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    network__member_008ABF40();
    return eax;
    return eax;
}
// @lift 008AC004 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008AB990_008AC004()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(g_943140, ecx, ecx, 0x8ac0ed, eax);
    return eax;
}
// @lift 008B7BC6 branches=3 indirect=0 residual=0 args=2
uint32_t mid_entry_of_008B7BC0_008B7BC6(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ebx = a1;
    if ((ebx & ebx) == 0) goto L_008B7BE9;
    if (At<uint32_t>((esi + 0x14)) < 8) goto L_008B7BD7;
    eax = At<uint32_t>(esi);
    goto L_008B7BD9;
    L_008B7BD7:
    eax = esi;
    L_008B7BD9:
    ecx = (ebx + (ebx * 1));
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    thunk_memcpy_008C6E50(a0, eax, ecx);
    L_008B7BE9:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    money_get__tidy_008B6CC8(1, 0);
    eax = a0;
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 0x14)) = edi;
    At<uint32_t>((esi + 0x10)) = ebx;
    if (edi >= 8) goto L_008B7C06;
    eax = esi;
    L_008B7C06:
    ecx = (ecx ^ ecx);
    At<uint16_t>((eax + (ebx * 2))) = (ecx & 0xFFFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    security_failure_stub();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008BB704 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BB6AF_008BB704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>((StackFrameBase() + 0x10)) = eax;
    goto L_008BB916;
    L_008BB916:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BB929;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BB929:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BB78A branches=1 indirect=0 residual=0 args=8
uint32_t mid_entry_of_008BB6AF_008BB78A(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ecx = a7;
    At<uint32_t>((ecx + 0x14)) = eax;
    goto L_008BB916;
    L_008BB916:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BB929;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BB929:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BB79E branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BB6AF_008BB79E(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_time_get_008B8C5F(ecx, eax, eax, 1);
    At<uint32_t>(esi) = (At<uint32_t>(esi) | eax);
    goto L_008BB916;
    L_008BB916:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BB929;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BB929:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BB7A0 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BB6AF_008BB7A0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_time_get_008B8C5F(ecx, eax, eax);
    At<uint32_t>(esi) = (At<uint32_t>(esi) | eax);
    goto L_008BB916;
    L_008BB916:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BB929;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BB929:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BB916 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BB6AF_008BB916(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BB929;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BB929:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BBC84 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BBC2F_008BBC84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>((StackFrameBase() + 0x10)) = eax;
    goto L_008BBE96;
    L_008BBE96:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BBEA9;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BBEA9:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BBD0A branches=1 indirect=0 residual=0 args=8
uint32_t mid_entry_of_008BBC2F_008BBD0A(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ecx = a7;
    At<uint32_t>((ecx + 0x14)) = eax;
    goto L_008BBE96;
    L_008BBE96:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BBEA9;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BBEA9:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BBD1E branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BBC2F_008BBD1E(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_time_get_008B8C5F(ecx, eax, eax, 1);
    At<uint32_t>(esi) = (At<uint32_t>(esi) | eax);
    goto L_008BBE96;
    L_008BBE96:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BBEA9;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BBEA9:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BBD20 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BBC2F_008BBD20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    helper_time_get_008B8C5F(ecx, eax, eax);
    At<uint32_t>(esi) = (At<uint32_t>(esi) | eax);
    goto L_008BBE96;
    L_008BBE96:
    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BBEA9;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BBEA9:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BBE96 branches=1 indirect=0 residual=0 args=4
uint32_t mid_entry_of_008BBC2F_008BBE96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = (StackFrameBase() + 0x14);
    ecx = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_istreambuf_iterator_equal(eax);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008BBEA9;
    At<uint32_t>(esi) = (At<uint32_t>(esi) | 1);
    L_008BBEA9:
    ecx = a1;
    eax = a0;
    At<uint32_t>(eax) = ecx;
    ecx = a2;
    edi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008BFE66 branches=7 indirect=0 residual=2
uint32_t mid_entry_of_008BFB66_008BFE66()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    uint32_t loc_m18;
    uint32_t loc_m2C;

    L_008BFE66:
    money_get__member_008BFECA();
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(edx) & 0xFFu);
    money_get__member_008BFECA();
    edi = edi - 1;
    if (edi == 1) goto L_008BFE85;
    eax = loc_m2C;
    if (loc_m18 >= 0x10) goto L_008BFE80;
    eax = (StackFrameBase() + 0xffffffd4);
    L_008BFE80:
    if ((ecx & 0xFFu) != At<uint8_t>((eax + (edi * 1)))) goto L_008BFEA2;
    L_008BFE85:
    if (!ZeroFlag()) goto L_008BFE99;
    eax = loc_m2C;
    if (loc_m18 >= 0x10) goto L_008BFE95;
    eax = (StackFrameBase() + 0xffffffd4);
    L_008BFE95:
    if ((int32_t)(ecx & 0xFFu) < (int32_t)At<uint8_t>(eax)) goto L_008BFEA2;
    L_008BFE99:
    if ((int32_t)At<uint8_t>((edx + 1)) <= (int32_t)0) goto L_008BFE66;
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 16u);
    goto L_008BFE66;
    L_008BFEA2:
    At<uint8_t>((StackFrameBase() + 0xfffffe9f)) = 1;
    ecx = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    std_string_assign_n(1, 0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_008BFB66();
    return eax;
    return eax;
}
// @lift 008C28CA branches=7 indirect=0 residual=2
uint32_t mid_entry_of_008C25CA_008C28CA()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    uint32_t loc_m18;
    uint32_t loc_m2C;

    L_008C28CA:
    money_get__member_008C292E();
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(edx) & 0xFFu);
    money_get__member_008C292E();
    edi = edi - 1;
    if (edi == 1) goto L_008C28E9;
    eax = loc_m2C;
    if (loc_m18 >= 0x10) goto L_008C28E4;
    eax = (StackFrameBase() + 0xffffffd4);
    L_008C28E4:
    if ((ecx & 0xFFu) != At<uint8_t>((eax + (edi * 1)))) goto L_008C2906;
    L_008C28E9:
    if (!ZeroFlag()) goto L_008C28FD;
    eax = loc_m2C;
    if (loc_m18 >= 0x10) goto L_008C28F9;
    eax = (StackFrameBase() + 0xffffffd4);
    L_008C28F9:
    if ((int32_t)(ecx & 0xFFu) < (int32_t)At<uint8_t>(eax)) goto L_008C2906;
    L_008C28FD:
    if ((int32_t)At<uint8_t>((edx + 1)) <= (int32_t)0) goto L_008C28CA;
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 16u);
    goto L_008C28CA;
    L_008C2906:
    At<uint8_t>((StackFrameBase() + 0xfffffe9f)) = 1;
    ecx = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    std_string_assign_n(1, 0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    mid_entry_of_008C25CA();
    return eax;
    return eax;
}
// @lift 008C5002 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008C4F2F_008C5002()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edi;
    uint32_t loc_m16C;
    uint32_t loc_m194;
    uint32_t loc_m188;
    uint32_t loc_m1A4;

    VCall(At<uint32_t>((eax + 0x1c)), ecx, 0x8c5859, 1, edi, 0x8c584e, 1, edi, 0x8c5843, eax, 0x8c5827, 0, 1, 0x2d, 0x8c580e, 0, 0xffffffff, 0x8c57eb, 0x8c57dd, 0x8c57cd, loc_m16C, 0xf, 0x8c5773, loc_m16C, 0x8c5766, 0x8c5752, 0x8c5743, 1, 0, 0x8c5715, loc_m16C, 0x8c5708, 0x8c56f9, 0x8c56c9, 0, 0xffffffff, 0x8c56aa, 0x8c569a, loc_m16C, 0x8c566b, 0x8c565b, loc_m16C, 0x8c5644, eax, 0x8c5621, 1, 0, 0x8c560f, eax, 0x8c55f5, 1, ebx, 0x8c55e4, eax, 0x8c55d0, 1, ebx, 0x8c55be, eax, 0x8c55b1, eax, 0x8c559f, 0x8c558f, 1, ebx, 0x8c556a, 1, ebx, 0x8c5537, 0x8c5510, eax, 0x8c54ee, eax, ebx, 0x8c54d0, eax, 0x8c54c3, eax, 0x8c54b1, 0x8c54a1, 1, ebx, 0x8c547c, 1, ebx, 0x8c5447, 0x8c5420, eax, 0x8c53fd, eax, 0x8c53e3, loc_m16C, 0x8c53ce, 1, 0x30, 0x8c537d, loc_m16C, 0x8c5370, 0x8c5363, 1, loc_m1A4, 0x8c534a, 0x8c5337, 0x8c5324, 0x8c52fe, 0x8c52e2, loc_m16C, 0x8c52d3, 0x8c52c4, loc_m16C, 0x8c52b7, 0x8c52b0, 1, loc_m188, 0x8c5297, 0x8c5284, 0x8c5271, 0x8c5262, 1, 0, 0x8c524a, 1, 0, 0x8c51be, loc_m16C, 0x8c51b1, 0x8c51a9, 1, 0, 0x8c5198, 0x8c5156, 1, loc_m194, 0x8c513d, 0x8c512a, 0x8c5117, 0x8c5102, loc_m16C, 0x8c50ef, 1, 0, 0x8c50b9, 0x8c50a4, eax, 0x8c5093, 0x8c507a, 0x8c5068, eax, 0x8c505e, eax);
    return eax;
}
// @lift 008C5252 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008C524A_008C5252()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t loc_m16C;
    uint32_t loc_m1A4;

    VCall(At<uint32_t>((eax + 4)), ecx, 1, 0x30, 0x8c537d, loc_m16C, 0x8c5370, 0x8c5363, 1, loc_m1A4, 0x8c534a, 0x8c5337, 0x8c5324, 0x8c52fe, 0x8c52e2, loc_m16C, 0x8c52d3, 0x8c5262, 1, 0);
    return eax;
}
// @lift 008C813A branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008C7F70_008C813A()
{
    mid_entry_of_008C7F70_008C813B();
    return {};
    return {};
}
// @lift 008C813B branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008C7F70_008C813B()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t edi;

    At<uint32_t>((ebx + 0x89102444)) = (At<uint32_t>((ebx + 0x89102444)) - 1);
    edx = (edx + 1);
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) + 0x33) & 0xFFu);
    At<uint8_t>((edi + 0x5e)) = RotateRightThroughCarry<uint32_t>(0x5b, 1);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CB605 branches=31 indirect=0 residual=21 args=22
uint32_t mid_entry_of_008CB5B0_008CB605(uint32_t, uint32_t, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t, uint32_t a8, uint32_t a9, uint32_t a10, uint32_t a11, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a20, uint32_t a21)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;
    int64_t _p;

    L_008CB605:
    eax = a10;
    ecx = a4;
    edi = At<uint32_t>((eax + (ecx * 1)));
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_008CB876;
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((edi * 2) + g_946764)) );
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((edi * 2) + g_9471A8)) );
    ecx = ((ecx * 2) + g_945390);
    At<uint32_t>((StackPointer() + 0x24)) = StackFrameBase();
    At<uint32_t>((StackPointer() + 0x34)) = ecx;
    At<uint32_t>((StackPointer() + 0x28)) = eax;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_008CB876;
    edx = a21;
    eax = a20;
    edx = ((uint32_t)((int32_t)5 >> 4));
    edx = (eax + (edx * 4));
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    goto L_008CB664;
    ecx = a11;
    L_008CB664:
    eax = (eax ^ eax);
    if ((a5 & ebx) == 0) goto L_008CB66D;
    eax = eax + 1;
    L_008CB66D:
    ebx = (1 >> 4);
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((ecx + (eax * 2))) );
    if (!ZeroFlag()) goto L_008CB683;
    edx = At<uint32_t>(esi);
    ebx = 0x80000000;
    At<uint32_t>((StackPointer() + 0x1c)) = edx;
    esi = esi + 4;
    L_008CB683:
    At<uint32_t>((StackPointer() + 0x14)) = esi;
    if (esi > a2) goto L_008CB8EF;
    eax = (0 - eax);
    if (edi > 6) goto L_008CB7FA;
    _jt = At<uint32_t>(((edi * 4) + g_8CB9F8));
    if (_jt==g_8CB6A7) goto L_008CB6A7;
    if (_jt==g_8CB6DF) goto L_008CB6DF;
    if (_jt==g_8CB70F) goto L_008CB70F;
    if (_jt==g_8CB74A) goto L_008CB74A;
    if (_jt==g_8CB796) goto L_008CB796;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008CB6A7:
    ecx = eax;
    eax = (1 >> 4);
    edx = eax;
    ecx = (ecx & 1);
    eax = (1 >> 4);
    edx = (edx & 1);
    At<uint32_t>((StackPointer() + 0x50)) = ecx;
    ecx = eax;
    eax = (1 >> 4);
    At<uint32_t>((StackPointer() + 0x4c)) = edx;
    edx = eax;
    ecx = (ecx & 1);
    edx = (edx & 1);
    eax = (1 >> 4);
    eax = (eax & 1);
    At<uint32_t>((StackPointer() + 0x48)) = ecx;
    At<uint32_t>((StackPointer() + 0x44)) = edx;
    At<uint32_t>((StackPointer() + 0x40)) = eax;
    goto L_008CB7FA;
    L_008CB6DF:
    ecx = eax;
    eax = (2 >> 4);
    ecx = (ecx & 3);
    edx = eax;
    eax = (2 >> 4);
    At<uint32_t>((StackPointer() + 0x4c)) = ecx;
    ecx = eax;
    edx = (edx & 3);
    ecx = (ecx & 3);
    eax = (2 >> 4);
    eax = (eax & 3);
    At<uint32_t>((StackPointer() + 0x48)) = edx;
    At<uint32_t>((StackPointer() + 0x44)) = ecx;
    At<uint32_t>((StackPointer() + 0x40)) = eax;
    goto L_008CB7FA;
    L_008CB70F:
    edx = At<uint16_t>(((edi * 2) + g_9471C8));
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((edi * 2) + g_9471B8)) );
    ecx = edx;
    _p = ((int64_t)(int32_t)(ecx) * eax);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    _p = ((int64_t)(int32_t)(edx) * ecx);
    edx = (uint32_t)_p;
    _p = ((int64_t)(int32_t)(StackFrameBase()) * ecx);
    edx = (0x10 >> 4);
    _p = ((int64_t)(int32_t)(edx) * esi);
    edx = (uint32_t)_p;
    esi = a3;
    eax = (eax - StackFrameBase());
    At<uint32_t>((StackPointer() + 0x44)) = eax;
    ecx = (ecx - edx);
    goto L_008CB7F6;
    L_008CB74A:
    ecx = eax;
    _p = ((int64_t)(int32_t)(ecx) * 0x3334);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 4));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x4c)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * 0x3334);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 4));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x48)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * 0x3334);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 4));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x44)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(eax) * 0x3334);
    eax = (uint32_t)_p;
    eax = (0x10 >> 4);
    eax = (eax + (eax * 4));
    goto L_008CB7F4;
    L_008CB796:
    ecx = eax;
    _p = ((int64_t)(int32_t)(ecx) * 0x5556);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 2));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x50)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * 0x5556);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 2));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x4c)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * 0x5556);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 2));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x48)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * 0x5556);
    ecx = (uint32_t)_p;
    ecx = (0x10 >> 4);
    edx = (ecx + (ecx * 2));
    eax = eax - edx;
    At<uint32_t>((StackPointer() + 0x44)) = eax;
    eax = ecx;
    _p = ((int64_t)(int32_t)(eax) * 0x5556);
    eax = (uint32_t)_p;
    eax = (0x10 >> 4);
    eax = (eax + (eax * 2));
    L_008CB7F4:
    ecx = (ecx - eax);
    L_008CB7F6:
    At<uint32_t>((StackPointer() + 0x40)) = ecx;
    L_008CB7FA:
    ecx = (ecx ^ ecx);
    edx = (edx ^ edx);
    if ((SignFlag()==OverflowFlag())) goto L_008CB861;
    L_008CB808:
    ecx = At<uint32_t>(((StackPointer() + (edx * 4)) + 0x40));
    eax = (eax ^ eax);
    if ((ecx & ecx) == 0) goto L_008CB845;
    eax = edi;
    eax = (4 << 4);
    eax = eax + ecx;
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((eax * 2) + g_946DA8)) );
    ecx = a4;
    _p = ((int64_t)(int32_t)(eax) * At<uint32_t>(ecx));
    eax = (uint32_t)_p;
    eax = ((uint32_t)((int32_t)0xc >> 4));
    if (!ZeroFlag()) goto L_008CB833;
    eax = 0 - eax;
    L_008CB833:
    ebx = (1 >> 4);
    if (0 != eax) goto L_008CB845;
    ecx = At<uint32_t>(esi);
    ebx = 0x80000000;
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    esi = (esi + 4);
    L_008CB845:
    At<uint16_t>(StackFrameBase()) = (eax & 0xFFFFu);
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((edi * 2) + g_947198)) );
    edx = (edx + 1);
    if ((int32_t)edx < (int32_t)eax) goto L_008CB808;
    At<uint32_t>((StackPointer() + 0x24)) = StackFrameBase();
    At<uint32_t>((StackPointer() + 0x14)) = esi;
    L_008CB861:
    eax = a8;
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 16u);
    At<uint32_t>((StackPointer() + 0x28)) = eax;
    At<uint32_t>((StackPointer() + 0x10)) = ebx;
    L_008CB876:
    if ((int32_t)edi < (int32_t)5) goto L_008CB9D7;
    L_008CB87F:
    ecx = g_A58700;
    _p = ((int64_t)(int32_t)(ecx) * 0x10dcd);
    ecx = (uint32_t)_p;
    eax = 0x5a82;
    At<uint16_t>((StackPointer() + 0x3c)) = (eax & 0xFFFFu);
    eax = a6;
    At<uint32_t>((StackPointer() + 0x38)) = 0x200016a1;
    edx = At<uint16_t>(((StackPointer() + (edi * 2)) + 0x2e));
    At<uint32_t>(g_A58700) = ecx;
    ecx = a4;
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>(ecx));
    edx = (uint32_t)_p;
    edx = ((uint32_t)((int32_t)0xf >> 4));
    edx = StackFrameBase();
    edx = (0 - edx);
    edx = (edx & 0xFFFFu);
    if ((SignFlag()==OverflowFlag())) goto L_008CB9A3;
    esi = 0x12;
    edi = edi;
    if (At<uint16_t>(eax) != 0) goto L_008CB8FD;
    ebx = g_A58700;
    ecx = (esi + 2);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB8FA;
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    goto L_008CB8FD;
    L_008CB8EF:
    At<uint32_t>((StackPointer() + 0x10)) = ebx;
    edi = 7;
    goto L_008CB87F;
    L_008CB8FA:
    At<uint16_t>(eax) = (StackFrameBase() & 0xFFFFu);
    L_008CB8FD:
    if (At<uint16_t>((eax + 2)) != 0) goto L_008CB922;
    ebx = g_A58700;
    ecx = (esi + 1);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB91E;
    At<uint16_t>((eax + 2)) = (edx & 0xFFFFu);
    goto L_008CB922;
    L_008CB91E:
    At<uint16_t>((eax + 2)) = (StackFrameBase() & 0xFFFFu);
    L_008CB922:
    if (At<uint16_t>((eax + 4)) != 0) goto L_008CB946;
    ebx = g_A58700;
    ecx = esi;
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB942;
    At<uint16_t>((eax + 4)) = (edx & 0xFFFFu);
    goto L_008CB946;
    L_008CB942:
    At<uint16_t>((eax + 4)) = (StackFrameBase() & 0xFFFFu);
    L_008CB946:
    if (At<uint16_t>((eax + 6)) != 0) goto L_008CB96B;
    ebx = g_A58700;
    ecx = (esi + 0xffffffff);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB967;
    At<uint16_t>((eax + 6)) = (edx & 0xFFFFu);
    goto L_008CB96B;
    L_008CB967:
    At<uint16_t>((eax + 6)) = (StackFrameBase() & 0xFFFFu);
    L_008CB96B:
    if (At<uint16_t>((eax + 8)) != 0) goto L_008CB990;
    ebx = g_A58700;
    ecx = (esi + 0xfffffffe);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB98C;
    At<uint16_t>((eax + 8)) = (edx & 0xFFFFu);
    goto L_008CB990;
    L_008CB98C:
    At<uint16_t>((eax + 8)) = (StackFrameBase() & 0xFFFFu);
    L_008CB990:
    esi = (esi - 5);
    ecx = (esi + 2);
    eax = (eax + 0xa);
    goto L_008CB9D3;
    L_008CB9A3:
    esi = 0x14;
    goto L_008CB9B0;
    L_008CB9B0:
    ebx = g_A58700;
    ecx = esi;
    ebx = ((ecx & 0xFFu) >> 4);
    if (!ZeroFlag()) goto L_008CB9C4;
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    goto L_008CB9C7;
    L_008CB9C4:
    At<uint16_t>(eax) = (StackFrameBase() & 0xFFFFu);
    L_008CB9C7:
    esi = (esi - 1);
    eax = eax + 2;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_008CB9B0;
    ebx = a2;
    L_008CB9D3:
    esi = a3;
    L_008CB9D7:
    At<uint32_t>((StackPointer() + 0x20)) = (a6 + 0x28);
    At<uint32_t>((StackPointer() + 0x18)) = (a4 + 4);
    At<uint32_t>((StackPointer() + 0x2c)) = (a9 - 1);
    if (!ZeroFlag()) goto L_008CB605;
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 008CB87F branches=13 indirect=0 residual=8 args=10
uint32_t mid_entry_of_008CB5B0_008CB87F(uint32_t, uint32_t, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t, uint32_t a6, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    ecx = g_A58700;
    _p = ((int64_t)(int32_t)(ecx) * 0x10dcd);
    ecx = (uint32_t)_p;
    eax = 0x5a82;
    At<uint16_t>((StackPointer() + 0x3c)) = (eax & 0xFFFFu);
    eax = a6;
    At<uint32_t>((StackPointer() + 0x38)) = 0x200016a1;
    edx = At<uint16_t>(((StackPointer() + (edi * 2)) + 0x2e));
    At<uint32_t>(g_A58700) = ecx;
    ecx = a4;
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>(ecx));
    edx = (uint32_t)_p;
    edx = ((uint32_t)((int32_t)0xf >> 4));
    edx = StackFrameBase();
    edx = (0 - edx);
    edx = (edx & 0xFFFFu);
    if ((SignFlag()==OverflowFlag())) goto L_008CB9A3;
    esi = 0x12;
    edi = edi;
    if (At<uint16_t>(eax) != 0) goto L_008CB8FD;
    ebx = g_A58700;
    ecx = (esi + 2);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB8FA;
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    goto L_008CB8FD;
    L_008CB8FA:
    At<uint16_t>(eax) = (StackFrameBase() & 0xFFFFu);
    L_008CB8FD:
    if (At<uint16_t>((eax + 2)) != 0) goto L_008CB922;
    ebx = g_A58700;
    ecx = (esi + 1);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB91E;
    At<uint16_t>((eax + 2)) = (edx & 0xFFFFu);
    goto L_008CB922;
    L_008CB91E:
    At<uint16_t>((eax + 2)) = (StackFrameBase() & 0xFFFFu);
    L_008CB922:
    if (At<uint16_t>((eax + 4)) != 0) goto L_008CB946;
    ebx = g_A58700;
    ecx = esi;
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB942;
    At<uint16_t>((eax + 4)) = (edx & 0xFFFFu);
    goto L_008CB946;
    L_008CB942:
    At<uint16_t>((eax + 4)) = (StackFrameBase() & 0xFFFFu);
    L_008CB946:
    if (At<uint16_t>((eax + 6)) != 0) goto L_008CB96B;
    ebx = g_A58700;
    ecx = (esi + 0xffffffff);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB967;
    At<uint16_t>((eax + 6)) = (edx & 0xFFFFu);
    goto L_008CB96B;
    L_008CB967:
    At<uint16_t>((eax + 6)) = (StackFrameBase() & 0xFFFFu);
    L_008CB96B:
    if (At<uint16_t>((eax + 8)) != 0) goto L_008CB990;
    ebx = g_A58700;
    ecx = (esi + 0xfffffffe);
    ebx = ((ecx & 0xFFu) >> 4);
    ebx = a2;
    if (!ZeroFlag()) goto L_008CB98C;
    At<uint16_t>((eax + 8)) = (edx & 0xFFFFu);
    goto L_008CB990;
    L_008CB98C:
    At<uint16_t>((eax + 8)) = (StackFrameBase() & 0xFFFFu);
    L_008CB990:
    esi = (esi - 5);
    ecx = (esi + 2);
    eax = (eax + 0xa);
    goto L_008CB9D3;
    L_008CB9A3:
    esi = 0x14;
    goto L_008CB9B0;
    L_008CB9B0:
    ebx = g_A58700;
    ecx = esi;
    ebx = ((ecx & 0xFFu) >> 4);
    if (!ZeroFlag()) goto L_008CB9C4;
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    goto L_008CB9C7;
    L_008CB9C4:
    At<uint16_t>(eax) = (StackFrameBase() & 0xFFFFu);
    L_008CB9C7:
    esi = (esi - 1);
    eax = eax + 2;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_008CB9B0;
    ebx = a2;
    L_008CB9D3:
    esi = a3;
    At<uint32_t>((StackPointer() + 0x20)) = (a6 + 0x28);
    At<uint32_t>((StackPointer() + 0x18)) = a4 + 4;
    At<uint32_t>((StackPointer() + 0x2c)) -= 1;
    mid_entry_of_008CB5B0_008CB605(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 008CE0FA branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008CE090_008CE0FA()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    ecx = loc_m10;
    WriteFsDword(0, ecx);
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
// @lift 008CFECD branches=0 indirect=0 residual=0 args=9
uint32_t mid_entry_of_008CEED0_008CFECD(uint32_t, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t, uint32_t a8)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>((StackPointer() + 0x10)) = esi;
    At<uint32_t>((StackPointer() + 0x10)) = (a2 ^ edx);
    edx = static_cast<uint8_t>(a8);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    esi = a2;
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    esi = (esi ^ At<uint32_t>((eax + 0x1348)));
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    esi = a8;
    esi = (0x18 >> 4);
    edx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (ebx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = a5;
    esi = (esi + esi);
    edx = (edx + 0x31);
    edx = edx + edx;
    edx = At<uint32_t>((eax + (edx * 8)));
    edx = (edx ^ At<uint32_t>(((eax + (esi * 8)) + 0x314)));
    ebx = (8 >> 4);
    esi = (ebx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + esi);
    edx = (edx ^ At<uint32_t>(((eax + (esi * 8)) + 0x318)));
    esi = static_cast<uint8_t>(a1);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = esi + esi;
    edx = (edx ^ At<uint32_t>(((eax + (esi * 8)) + 0x31c)));
    esi = a3;
    edx = (edx ^ At<uint32_t>((eax + 0x134c)));
    esi = (0x18 >> 4);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + 0x31);
    esi = esi + esi;
    ebx = edx;
    esi = At<uint32_t>((eax + (esi * 8)));
    ebx = (0x10 >> 4);
    edi = (ebx & 0xFFu);
    edi = At<uint8_t>(((edi + (eax * 1)) + 0x100));
    ebx = a2;
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x314)));
    ebx = (8 >> 4);
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    esi = (ebx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + esi);
    esi = At<uint32_t>(((eax + (esi * 8)) + 0x318));
    At<uint32_t>((StackPointer() + 0x28)) = (a8 ^ esi);
    esi = static_cast<uint8_t>(a4);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = a8;
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x31c)));
    ebx = edx;
    esi = (esi ^ At<uint32_t>((eax + 0x1330)));
    ebx = (8 >> 4);
    At<uint32_t>((StackPointer() + 0xc)) = esi;
    esi = a4;
    esi = (0x18 >> 4);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + 0x31);
    esi = (esi + esi);
    esi = At<uint32_t>((eax + (esi * 8)));
    edi = (ebx & 0xFFu);
    edi = At<uint8_t>(((edi + (eax * 1)) + 0x100));
    ebx = a3;
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x318)));
    ebx = (0x10 >> 4);
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    esi = (ebx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + esi);
    esi = At<uint32_t>(((eax + (esi * 8)) + 0x314));
    At<uint32_t>((StackPointer() + 0x28)) = (a8 ^ esi);
    esi = static_cast<uint8_t>(a2);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = a8;
    ebx = a4;
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x31c)));
    ebx = (0x10 >> 4);
    esi = (esi ^ At<uint32_t>((eax + 0x1334)));
    edi = (ebx & 0xFFu);
    edi = At<uint8_t>(((edi + (eax * 1)) + 0x100));
    ebx = a3;
    At<uint32_t>((StackPointer() + 0x1c)) = esi;
    esi = a2;
    esi = (0x18 >> 4);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = (esi + 0x31);
    esi = (esi + esi);
    esi = At<uint32_t>((eax + (esi * 8)));
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x314)));
    ebx = (8 >> 4);
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    esi = (ebx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = a8;
    esi = (esi + esi);
    ebx = (ebx ^ At<uint32_t>(((eax + (esi * 8)) + 0x318)));
    esi = (edx & 0xFFu);
    esi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = esi + esi;
    ebx = (ebx ^ At<uint32_t>(((eax + (esi * 8)) + 0x31c)));
    edx = (0x18 >> 4);
    esi = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = a2;
    ebx = (ebx ^ At<uint32_t>((eax + 0x1338)));
    esi = (esi + 0x31);
    esi = esi + esi;
    edx = (0x10 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    esi = At<uint32_t>((eax + (esi * 8)));
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x314)));
    edx = a4;
    edx = (8 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + edx);
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x318)));
    edx = static_cast<uint8_t>(a3);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    edx = a1;
    esi = (esi ^ At<uint32_t>((eax + 0x133c)));
    edx = (0x18 >> 4);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + 0x31);
    edx = edx + edx;
    ecx = esi;
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    ecx = (0x10 >> 4);
    esi = (ecx & 0xFFu);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = At<uint32_t>((eax + (edx * 8)));
    ecx = a8;
    edx = ebx;
    edx = (8 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + edx);
    edx = At<uint32_t>(((eax + (edx * 8)) + 0x318));
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x314)));
    ecx = (8 >> 4);
    At<uint32_t>((StackPointer() + 0x18)) = esi;
    At<uint32_t>((StackPointer() + 0x18)) = (a4 ^ edx);
    edx = static_cast<uint8_t>(a5);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    esi = a4;
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    edx = a5;
    esi = (esi ^ At<uint32_t>((eax + 0x1320)));
    edx = (0x18 >> 4);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + 0x31);
    edx = edx + edx;
    At<uint32_t>((StackPointer() + 0x14)) = esi;
    esi = (ecx & 0xFFu);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = At<uint32_t>((eax + (edx * 8)));
    edx = a1;
    edx = (0x10 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    ecx = a5;
    edx = (edx + edx);
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x318)));
    ecx = (0x10 >> 4);
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x314)));
    edx = (ebx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    edx = ebx;
    esi = (esi ^ At<uint32_t>((eax + 0x1324)));
    edx = (0x18 >> 4);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    At<uint32_t>((StackPointer() + 0x18)) = esi;
    esi = (ecx & 0xFFu);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    edx = (edx + 0x31);
    edx = (edx + edx);
    esi = At<uint32_t>((eax + (edx * 8)));
    edx = a1;
    edi = edi + edi;
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x314)));
    edx = (8 >> 4);
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + edx);
    edx = At<uint32_t>(((eax + (edx * 8)) + 0x318));
    At<uint32_t>((StackPointer() + 0x10)) = (a2 ^ edx);
    edx = static_cast<uint8_t>(a8);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    esi = a2;
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    ebx = (0x10 >> 4);
    esi = (esi ^ At<uint32_t>((eax + 0x1328)));
    ecx = a6;
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    esi = a8;
    esi = (0x18 >> 4);
    edx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    edx = (edx + 0x31);
    edx = edx + edx;
    esi = (ebx & 0xFFu);
    edi = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    esi = At<uint32_t>((eax + (edx * 8)));
    edx = a5;
    edx = (8 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx + edx);
    edi = (edi + edi);
    esi = (esi ^ At<uint32_t>(((eax + (edi * 8)) + 0x314)));
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x318)));
    edx = static_cast<uint8_t>(a1);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = edx + edx;
    esi = (esi ^ At<uint32_t>(((eax + (edx * 8)) + 0x31c)));
    edx = a3;
    esi = (esi ^ At<uint32_t>((eax + 0x132c)));
    edx = (0x18 >> 4);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) ^ At<uint8_t>((eax + 0x1313))) & 0xFFu);
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    At<uint8_t>(ecx) = (edx & 0xFFu);
    edx = esi;
    edx = (0x10 >> 4);
    edx = (edx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) ^ At<uint8_t>((eax + 0x1312))) & 0xFFu);
    At<uint8_t>((ecx + 1)) = (edx & 0xFFu);
    ebx = At<uint32_t>((eax + 0x1310));
    edx = a2;
    ebx = (8 >> 4);
    edx = (8 >> 4);
    edx = (edx & 0xFFu);
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>(((edx + (eax * 1)) + 0x100))) & 0xFFu);
    edx = a4;
    At<uint8_t>((ecx + 2)) = (ebx & 0xFFu);
    esi = (edx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x1310))) & 0xFFu);
    esi = edx;
    At<uint8_t>((ecx + 3)) = (ebx & 0xFFu);
    esi = (0x18 >> 4);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x1317))) & 0xFFu);
    At<uint8_t>((ecx + 4)) = (ebx & 0xFFu);
    ebx = a3;
    ebx = (0x10 >> 4);
    esi = (ebx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x1316))) & 0xFFu);
    At<uint8_t>((ecx + 5)) = (ebx & 0xFFu);
    ebx = a8;
    ebx = (8 >> 4);
    esi = (ebx & 0xFFu);
    ebx = At<uint32_t>((eax + 0x1314));
    ebx = (8 >> 4);
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>(((esi + (eax * 1)) + 0x100))) & 0xFFu);
    esi = static_cast<uint8_t>(a2);
    At<uint8_t>((ecx + 6)) = (ebx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x1314))) & 0xFFu);
    At<uint8_t>((ecx + 7)) = (ebx & 0xFFu);
    esi = a2;
    esi = (0x18 >> 4);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x131b))) & 0xFFu);
    edi = Pop32();
    At<uint8_t>((ecx + 8)) = (ebx & 0xFFu);
    ebx = edx;
    ebx = (0x10 >> 4);
    esi = (ebx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x131a))) & 0xFFu);
    edx = (8 >> 4);
    At<uint8_t>((ecx + 9)) = (ebx & 0xFFu);
    ebx = a3;
    ebx = (8 >> 4);
    esi = (ebx & 0xFFu);
    ebx = At<uint32_t>((eax + 0x1318));
    ebx = (8 >> 4);
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>(((esi + (eax * 1)) + 0x100))) & 0xFFu);
    esi = static_cast<uint8_t>(a8);
    At<uint8_t>((ecx + 0xa)) = (ebx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x1318))) & 0xFFu);
    esi = a8;
    At<uint8_t>((ecx + 0xb)) = (ebx & 0xFFu);
    esi = (0x18 >> 4);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x131f))) & 0xFFu);
    edx = (edx & 0xFFu);
    At<uint8_t>((ecx + 0xc)) = (ebx & 0xFFu);
    ebx = a2;
    ebx = (0x10 >> 4);
    esi = (ebx & 0xFFu);
    ebx = At<uint8_t>(((esi + (eax * 1)) + 0x100));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>((eax + 0x131e))) & 0xFFu);
    esi = Pop32();
    At<uint8_t>((ecx + 0xd)) = (ebx & 0xFFu);
    ebx = At<uint32_t>((eax + 0x131c));
    ebx = (8 >> 4);
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ At<uint8_t>(((edx + (eax * 1)) + 0x100))) & 0xFFu);
    edx = static_cast<uint8_t>(a3);
    At<uint8_t>((ecx + 0xe)) = (ebx & 0xFFu);
    edx = At<uint8_t>(((edx + (eax * 1)) + 0x100));
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) ^ At<uint8_t>((eax + 0x131c))) & 0xFFu);
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    At<uint8_t>((ecx + 0xf)) = (edx & 0xFFu);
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
// @lift 008D60A7 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008D6040_008D60A7()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    ecx = loc_m10;
    WriteFsDword(0, ecx);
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
// @lift 008E75A1 branches=0 indirect=1 residual=0
uint32_t mid_entry_of_008E7550_008E75A1()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, edx, 0x8e75ae);
    return {};
}
// @lift 008EAB52 branches=0 indirect=0 residual=0
uint32_t mid_instruction_008EAB52()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx & ~0xFF00u) | (((((ecx >> 8) & 0xFFu) - At<uint8_t>(ecx) - (CarryFlag() ? 1 : 0)) & 0xFFu) << 8);
    At<uint8_t>(eax) = static_cast<uint8_t>(At<uint8_t>(eax) + (eax & 0xFFu));
    ecx = Pop32();
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008F0012 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_008EFFB0_008F0012()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    At<uint8_t>(eax) = (At<uint8_t>(eax) + (eax & 0xFFu));
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) + 0xb8) & 0xFFu);
    At<uint8_t>(eax) = (At<uint8_t>(eax) + (eax & 0xFFu));
    At<uint8_t>((eax + 0x8f0004c3)) = (At<uint8_t>((eax + 0x8f0004c3)) + (eax & 0xFFu));
    At<uint8_t>(esi) = (At<uint8_t>(esi) + (edx & 0xFFu));
    At<uint8_t>((edi + 0x8f001600)) = (At<uint8_t>((edi + 0x8f001600)) + (ecx & 0xFFu));
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) + ((edx >> 8) & 0xFFu)) & 0xFFu);
    At<uint32_t>((esi + 0x8efff800)) = (At<uint32_t>((esi + 0x8efff800)) - 1);
    edx = (edx & ~0xFF00u) | (((((edx >> 8) & 0xFFu) + ((ebx >> 8) & 0xFFu)) & 0xFFu) << 8);
    At<uint32_t>((esi + 0x8f000a00)) = (At<uint32_t>((esi + 0x8f000a00)) - 1);
    At<uint8_t>(eax) = (At<uint8_t>(eax) + (edx & 0xFFu));
    At<uint8_t>((edi + 0xcccccc00)) = static_cast<uint8_t>(At<uint8_t>((edi + 0xcccccc00)) + (ecx & 0xFFu));
    return eax;
}
// @lift 0091CD52 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0091CCE0_0091CD52()
{
    int ft0;
    uint32_t fpu_top;
    double fp1;
    double st[8];
    double fp0;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;

    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = static_cast<double>(g_A17E60);
    fp0 = (fp1 - fp0);
    At<float>(g_EB5968) = fp0;
    fp2 = static_cast<double>(g_A17C60);
    fp2 = (fp1 - fp2);
    At<float>(g_EB596C) = fp2;
    fp3 = fp1;
    fp4 = static_cast<double>(g_A176D8);
    fp3 = (fp3 - fp4);
    At<float>(g_EB5970) = fp3;
    fp5 = fp1;
    fp6 = static_cast<double>(g_A17AC8);
    fp5 = (fp5 - fp6);
    At<float>(g_EB5974) = fp5;
    fp7 = fp1;
    fp7 = (fp7 + fp1);
    At<float>(g_EB5978) = fp7;
    fp6 = (fp6 + fp1);
    At<float>(g_EB597C) = fp6;
    fp4 = (fp4 + fp1);
    At<float>(g_EB5980) = fp4;
    fp1 = (fp1 + static_cast<double>(g_A18810));
    At<float>(g_EB5984) = fp1;
    fpu_top = (ft0 + 1) & 7;
    return {};
    return {};
    return {};
}
// @lift 00924102 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00924090_00924102()
{
    int ft0;
    uint32_t fpu_top;
    double fp1;
    double st[8];
    double fp0;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;

    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = static_cast<double>(g_A17E60);
    fp0 = (fp1 - fp0);
    At<float>(g_EB8838) = fp0;
    fp2 = static_cast<double>(g_A17C60);
    fp2 = (fp1 - fp2);
    At<float>(g_EB883C) = fp2;
    fp3 = fp1;
    fp4 = static_cast<double>(g_A176D8);
    fp3 = (fp3 - fp4);
    At<float>(g_EB8840) = fp3;
    fp5 = fp1;
    fp6 = static_cast<double>(g_A17AC8);
    fp5 = (fp5 - fp6);
    At<float>(g_EB8844) = fp5;
    fp7 = fp1;
    fp7 = (fp7 + fp1);
    At<float>(g_EB8848) = fp7;
    fp6 = (fp6 + fp1);
    At<float>(g_EB884C) = fp6;
    fp4 = (fp4 + fp1);
    At<float>(g_EB8850) = fp4;
    fp1 = (fp1 + static_cast<double>(g_A18810));
    At<float>(g_EB8854) = fp1;
    fpu_top = (ft0 + 1) & 7;
    return {};
    return {};
    return {};
}
// @lift 00938372 branches=0 indirect=0 residual=0
uint32_t mid_entry_of_0093835A_00938372()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp2;
    double fp3;
    double fp1;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 2) & 7];
    fp2 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 1) & 7];
    fp1 = fp0;
    fp1 = (fp1 + fp0);
    At<float>(g_EBF398) = fp1;
    fp2 = (fp2 + fp0);
    At<float>(g_EBF39C) = fp2;
    fp3 = (fp3 + fp0);
    At<float>(g_EBF3A0) = fp3;
    fp0 = (fp0 + static_cast<double>(g_A18810));
    At<float>(g_EBF3A4) = fp0;
    fpu_top = (ft0 + 3) & 7;
    return {};
    return {};
    return {};
}
// @lift 0093838C branches=0 indirect=0 residual=0
uint32_t mid_entry_of_00938372_0093838C()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<double>(g_A18810));
    At<float>(g_EBF3A4) = fp0;
    fpu_top = (ft0 + 1) & 7;
    return {};
    return {};
    return {};
}
}
