// ---------------------------------------------------------------------------
// worker.cpp - B23-glue group "worker" (35 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/worker.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00487B50 branches=0 indirect=0 residual=0 args=1
uint32_t worker_reachable_00487B50(uint32_t a0)
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    uint32_t sp_4;

    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    thunk_cilog10_008F1BD0();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp1;
    return {};
    return {};
    return {};
}
// @lift 005E2420 branches=0 indirect=1 residual=0
uint32_t worker_stream_read_block()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, 1, 0x5e253f, eax, 0x5e251d, 0x5e2507, ebx, ecx, esi, 0x5e24d9, 1, 0x5e24cb, eax, 0x5e249d, esi, ecx, ebx, 0x5e246f, 1, 0x5e2461, eax, esi, ebx);
    return eax;
}
// @lift 00805CA0 branches=0 indirect=1 residual=0
uint32_t worker_thread_create_resume_00805CA0()
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_943478, eax, 0x805cd1, eax, 0xfffffffe, 0x805cc2, 0, 0, g_805D90, esi, 4, 0);
    return eax;
}
// @lift 0088B1B0 branches=0 indirect=1 residual=0 args=1
uint32_t worker__member_0088B1B0(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ebx, 0x88b1c1, esi, StackFrameBase());
    return {};
}
// @lift 008B1A70 branches=2 indirect=0 residual=2 this=ecx args=14
uint32_t worker_reachable_008B1A70(uint32_t self, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a12, uint32_t a13)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg xmm6;
    uint64_t _p;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double st[8];

    (void)_p; // written only
    edx = (eax * 4);
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * edx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    eax = At<uint32_t>((self + 0x60));
    eax = (eax + (eax * 2));
    esi = a13;
    edx = (3 >> 4);
    fp0 = At<float>(esi);
    At<float>((self + (eax * 8))) = fp0;
    eax = At<uint32_t>((self + 0x60));
    fp1 = At<float>((esi + 4));
    eax = (eax + (eax * 2));
    At<float>(((self + (eax * 8)) + 4)) = fp1;
    eax = At<uint32_t>((self + 0x60));
    fp2 = At<float>((esi + 8));
    eax = (eax + (eax * 2));
    At<float>(((self + (eax * 8)) + 8)) = fp2;
    eax = At<uint32_t>((self + 0x60));
    fp3 = At<float>((esi + 0xc));
    eax = (eax + (eax * 2));
    At<float>(((self + (eax * 8)) + 0xc)) = fp3;
    eax = At<uint32_t>((self + 0x60));
    fp4 = At<float>((esi + 0x10));
    eax = (eax + (eax * 2));
    At<float>(((self + (eax * 8)) + 0x10)) = fp4;
    eax = At<uint32_t>((self + 0x60));
    fp5 = At<float>((esi + 0x14));
    eax = (eax + (eax * 2));
    At<float>(((self + (eax * 8)) + 0x14)) = fp5;
    At<uint32_t>((self + 0x60)) = (At<uint32_t>((self + 0x60)) + 1);
    esi = (esi ^ esi);
    if ((int32_t)At<uint32_t>((self + 0x60)) < (int32_t)4) goto L_008B1AE3;
    At<uint32_t>((self + 0x60)) = esi;
    L_008B1AE3:
    xmm1.f32[0] = At<float>((self + 4));
    xmm6.f32[0] = At<float>((self + 0x18));
    xmm2.f32[0] = At<float>((self + 8));
    xmm3.f32[0] = At<float>((self + 0xc));
    xmm4.f32[0] = At<float>((self + 0x10));
    xmm5.f32[0] = At<float>((self + 0x14));
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    At<double>((StackPointer() + 0x10)) = xmm0.f64[0];
    xmm2.f32[0] = (xmm2.f32[0] + At<float>((StackPointer() + 0x10)));
    xmm3.f32[0] = (xmm3.f32[0] + At<float>((StackPointer() + 0x14)));
    At<double>((StackPointer() + 0x18)) = xmm0.f64[0];
    xmm4.f32[0] = (xmm4.f32[0] + At<float>((StackPointer() + 0x18)));
    xmm5.f32[0] = (xmm5.f32[0] + At<float>((StackPointer() + 0x1c)));
    At<double>((StackPointer() + 8)) = xmm0.f64[0];
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((StackPointer() + 0xc)));
    xmm0.f32[0] = At<float>(self);
    xmm0.f32[0] = (xmm0.f32[0] + At<float>((StackPointer() + 8)));
    xmm6.f32[0] = (xmm6.f32[0] + xmm0.f32[0]);
    xmm0.f32[0] = At<float>((self + 0x1c));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    xmm1.f32[0] = At<float>((self + 0x20));
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    xmm2.f32[0] = At<float>((self + 0x24));
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    xmm3.f32[0] = At<float>((self + 0x28));
    xmm3.f32[0] = (xmm3.f32[0] + xmm4.f32[0]);
    xmm4.f32[0] = At<float>((self + 0x2c));
    xmm4.f32[0] = (xmm4.f32[0] + xmm5.f32[0]);
    xmm5.f32[0] = At<float>((self + 0x30));
    xmm5.f32[0] = (xmm5.f32[0] + xmm6.f32[0]);
    xmm6.f32[0] = At<float>((self + 0x34));
    xmm6.f32[0] = (xmm6.f32[0] + xmm0.f32[0]);
    xmm0.f32[0] = At<float>((self + 0x38));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    xmm1.f32[0] = At<float>((self + 0x3c));
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    xmm2.f32[0] = At<float>((self + 0x40));
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    xmm3.f32[0] = At<float>((self + 0x44));
    xmm3.f32[0] = (xmm3.f32[0] + xmm4.f32[0]);
    xmm4.f32[0] = At<float>((self + 0x48));
    xmm4.f32[0] = (xmm4.f32[0] + xmm5.f32[0]);
    At<float>((StackPointer() + 8)) = xmm4.f32[0];
    xmm4.f32[0] = At<float>((self + 0x4c));
    xmm4.f32[0] = (xmm4.f32[0] + xmm6.f32[0]);
    At<float>((StackPointer() + 0xc)) = xmm4.f32[0];
    xmm4.f32[0] = At<float>((self + 0x50));
    xmm4.f32[0] = (xmm4.f32[0] + xmm0.f32[0]);
    xmm0.f32[0] = At<float>((self + 0x54));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    At<float>((StackPointer() + 0x14)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((self + 0x58));
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    At<float>((StackPointer() + 0x18)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((self + 0x5c));
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    At<float>((StackPointer() + 0x1c)) = xmm0.f32[0];
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    At<float>((StackPointer() + 0x24)) = xmm0.f32[0];
    xmm0.f32[0] = static_cast<float>(g_94679C);
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    xmm1.f32[0] = edx;
    xmm0.f32[0] = xmm0.f32[0] / xmm1.f32[0];
    At<float>((StackPointer() + 0x10)) = xmm4.f32[0];
    At<float>((StackPointer() + 4)) = xmm0.f32[0];
    goto L_008B1C36;
    L_008B1C30:
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    L_008B1C36:
    xmm1.f32[0] = At<float>(((StackPointer() + (esi * 1)) + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>(StackPointer()) = xmm1.f32[0];
    eax = eax;
    edx = edx;
    esi = esi;
    fn_3_component_vector_arithmetic_00410120(self, esi);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * At<float>((esi + g_A17328)));
    esi = (esi + 4);
    fp0 = (fp0 + BitCastFloat(a12));
    At<float>((StackPointer() + 0x24)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((int32_t)esi < (int32_t)0x18) goto L_008B1C30;
    xmm0.f32[0] = At<float>((StackPointer() + 0x24));
    esi = Pop32();
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B1C80 branches=11 indirect=0 residual=9 this=xmm0
uint32_t worker_reachable_008B1C80(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    (void)fp1; // written only
    xmm2.f32[0] = static_cast<float>(g_A8CFE4);
    xmm0.f32[0] = (xmm0.f32[0] * xmm2.f32[0]);
    ecx = static_cast<uint32_t>(static_cast<int32_t>(xmm0.f32[0]));
    ecx = (ecx ^ ecx);
    L_008B1C9C:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    eax = 0x2bc;
    eax = (eax - ecx);
    edi = 1;
    edx = 0x2b8;
    edx = edx - ecx;
    edx = (2 >> 4);
    edx = (edx + edi);
    eax = ((esi + (ecx * 8)) + 8);
    ecx = (ecx + (edx * 4));
    L_008B1CC6:
    xmm1.f32[0] = At<float>((eax + 0xfffffffc));
    At<uint32_t>((eax + 0xfffffff8)) = (At<uint32_t>((eax + 0xfffffff8)) + edi);
    At<uint32_t>(eax) = (At<uint32_t>(eax) + edi);
    At<uint32_t>((eax + 8)) = (At<uint32_t>((eax + 8)) + edi);
    At<uint32_t>((eax + 0x10)) = (At<uint32_t>((eax + 0x10)) + edi);
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 0xfffffffc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 4));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 0x14)) = xmm1.f32[0];
    eax = (eax + 0x20);
    edx = edx - edi;
    if (edx != edi) goto L_008B1CC6;
    if ((SignFlag()==OverflowFlag())) goto L_008B1D3C;
    goto L_008B1D20;
    L_008B1D20:
    At<uint32_t>((esi + (ecx * 8))) = (At<uint32_t>((esi + (ecx * 8))) + edi);
    xmm1.f32[0] = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(((esi + (ecx * 8)) + 4)));
    At<float>(((esi + (ecx * 8)) + 4)) = xmm1.f32[0];
    ecx = (ecx + edi);
    if ((int32_t)ecx < (int32_t)0x2bc) goto L_008B1D20;
    L_008B1D3C:
    ft0 = fpu_top;
    ecx = At<uint32_t>((esi + 0x15d8));
    fp0 = At<uint32_t>((esi + 0x15d8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(ecx & ecx) >= 0) goto L_008B1D52;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008B1D52:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = At<float>((esi + 0x15dc)) / (fp0);
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_A17714);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B1D90;
    xmm1.f32[0] = static_cast<float>(g_990F68);
    xmm0.f32[0] = xmm1.f32[0];
    goto L_008B1DDB;
    ecx = (0 - ecx);
    if ((int32_t)ecx < (int32_t)0x2bc) goto L_008B1C9C;
    xmm0.f32[0] = At<float>((esi + 0x15e0));
    edi = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    L_008B1D90:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    worker_reachable_00487B50(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * static_cast<float>(g_990F70));
    xmm1.f32[0] = static_cast<float>(g_990F68);
    fp0 = (fp0 - static_cast<float>(g_A17948));
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_990F68);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B1DCD;
    xmm0.f32[0] = xmm1.f32[0];
    goto L_008B1DD3;
    L_008B1DCD:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    L_008B1DD3:
    xmm2.f32[0] = static_cast<float>(g_A8CFE4);
    L_008B1DDB:
    xmm0.f32[0] = (xmm0.f32[0] - xmm2.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] * xmm2.f32[0]);
    eax = static_cast<uint32_t>(static_cast<int32_t>(xmm0.f32[0]));
    eax = (eax ^ eax);
    goto L_008B1DF1;
    eax = (0 - eax);
    L_008B1DF1:
    if ((int32_t)eax < (int32_t)0x2bc) goto L_008B1DFD;
    eax = 0x2bb;
    L_008B1DFD:
    ft0 = fpu_top;
    edx = At<uint32_t>((esi + (eax * 8)));
    fp0 = At<uint32_t>((esi + (eax * 8)));
    eax = (esi + (eax * 8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(edx & edx) >= 0) goto L_008B1E10;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008B1E10:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = At<float>((eax + 4)) / (fp0);
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_A17714);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B1E33;
    xmm0.f32[0] = xmm1.f32[0];
    At<float>((esi + 0x15e0)) = xmm0.f32[0];
    edi = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    L_008B1E33:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    worker_reachable_00487B50(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * static_cast<float>(g_990F70));
    fp0 = (fp0 - static_cast<float>(g_A17948));
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_990F68);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B1E78;
    xmm0.f32[0] = static_cast<float>(g_990F68);
    At<float>((esi + 0x15e0)) = xmm0.f32[0];
    edi = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    L_008B1E78:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    At<float>((esi + 0x15e0)) = xmm0.f32[0];
    edi = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B1EA0 branches=14 indirect=0 residual=12 this=xmm0
uint32_t worker_reachable_008B1EA0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    (void)fp1; // written only
    eax = At<uint32_t>((esi + 0xf0));
    At<float>((esi + (eax * 8))) = xmm0.f32[0];
    ecx = At<uint32_t>((esi + 0xf0));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    At<float>(((esi + (ecx * 8)) + 4)) = xmm0.f32[0];
    eax = At<uint32_t>((esi + 0xf4));
    eax = (eax + 1);
    At<uint32_t>((esi + 0xf4)) = eax;
    ebx = At<uint32_t>((esi + 0xf0));
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    xmm0.f32[0] = static_cast<float>(g_990F68);
    ecx = (ecx ^ ecx);
    eax = ebx;
    if ((int32_t)At<uint32_t>((esi + 0xf4)) <= (int32_t)ecx) goto L_008B1F20;
    edi = At<uint32_t>((esi + 0xf4));
    edx = edi;
    goto L_008B1F00;
    L_008B1F00:
    xmm2.f32[0] = At<float>(((esi + (eax * 8)) + 4));
    if ((CarryFlag()||ZeroFlag())) goto L_008B1F11;
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((esi + (eax * 8))));
    ecx = (ecx + 1);
    L_008B1F11:
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 4u);
    if ((int32_t)(xmm2.f32[0] - xmm0.f32[0]) >= 0) goto L_008B1F19;
    eax = 0x1d;
    L_008B1F19:
    edx = edx - 1;
    if (!ZeroFlag()) goto L_008B1F00;
    if (!ZeroFlag()) goto L_008B1F41;
    L_008B1F20:
    eax = (ebx + 1);
    At<uint32_t>((esi + 0xf0)) = eax;
    if ((int32_t)eax < (int32_t)0x1e) goto L_008B2035;
    At<uint32_t>((esi + 0xf0)) = 0;
    edi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008B1F41:
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    xmm2.f32[0] = ecx;
    xmm1.f32[0] = xmm1.f32[0] / xmm2.f32[0];
    xmm2.f32[0] = static_cast<float>(g_A17714);
    if ((CarryFlag()||ZeroFlag())) goto L_008B1F5E;
    xmm1.f32[0] = xmm0.f32[0];
    goto L_008B1F9B;
    L_008B1F5E:
    At<float>(StackPointer()) = xmm1.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    worker_reachable_00487B50(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * static_cast<float>(g_990F70));
    xmm0.f32[0] = static_cast<float>(g_990F68);
    fp0 = (fp0 - static_cast<float>(g_A17948));
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_990F68);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B1F95;
    xmm1.f32[0] = xmm0.f32[0];
    goto L_008B1F9B;
    L_008B1F95:
    xmm1.f32[0] = At<float>((StackPointer() + 0xc));
    L_008B1F9B:
    xmm1.f32[0] = (xmm1.f32[0] - static_cast<float>(g_A8CFE4));
    xmm2.f32[0] = xmm1.f32[0];
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    eax = ebx;
    ecx = (ecx ^ ecx);
    edx = edi;
    L_008B1FB0:
    xmm3.f32[0] = At<float>(((esi + (eax * 8)) + 4));
    if ((CarryFlag()||ZeroFlag())) goto L_008B1FC1;
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((esi + (eax * 8))));
    ecx = (ecx + 1);
    L_008B1FC1:
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 4u);
    if ((int32_t)(xmm3.f32[0] - xmm2.f32[0]) >= 0) goto L_008B1FC9;
    eax = 0x1d;
    L_008B1FC9:
    edx = edx - 1;
    if (!ZeroFlag()) goto L_008B1FB0;
    eax = (ebx + 1);
    At<uint32_t>((esi + 0xf0)) = eax;
    if ((int32_t)eax < (int32_t)0x1e) goto L_008B1FE0;
    At<uint32_t>((esi + 0xf0)) = edx;
    L_008B1FE0:
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    xmm2.f32[0] = ecx;
    xmm1.f32[0] = xmm1.f32[0] / xmm2.f32[0];
    xmm2.f32[0] = static_cast<float>(g_A17714);
    if (xmm2.f32[0] > xmm1.f32[0]) goto L_008B2035;
    At<float>(StackPointer()) = xmm1.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    worker_reachable_00487B50(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * static_cast<float>(g_990F70));
    fp0 = (fp0 - static_cast<float>(g_A17948));
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = static_cast<float>(g_990F68);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B202F;
    xmm0.f32[0] = static_cast<float>(g_990F68);
    edi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008B202F:
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    L_008B2035:
    edi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B2040 branches=7 indirect=0 residual=16 this=xmm0 args=18
uint32_t worker_sse_block(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a9, uint32_t, uint32_t a11, uint32_t a12, uint32_t a13, uint32_t, uint32_t a15, uint32_t a16, uint32_t a17)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg xmm6;
    XmmReg xmm7;
    uint64_t _p;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    (void)fp1; // written only
    (void)_p; // written only
    ebx = a15;
    eax = (eax & ~0xFFu) | (At<uint8_t>((ebx + 0x10)) & 0xFFu);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008B2059;
    esi = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008B2680(xmm0.u32[0]);
    L_008B2059:
    eax = At<uint32_t>((ebx + 4));
    edx = (edx ^ edx);
    esi = (esi ^ esi);
    At<uint8_t>((StackPointer() + 0x34)) = (edx & 0xFFu);
    At<uint32_t>((StackPointer() + 0x20)) = 6;
    At<uint32_t>((StackPointer() + 0x20)) = eax;
    ecx = (ecx ^ ecx);
    edx = a16;
    xmm7.f32[0] = static_cast<float>(g_A17DD0);
    esi = (ebx + 0x24);
    At<uint32_t>((StackPointer() + 0x1c)) = edx;
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    eax = a9;
    edi = At<uint32_t>((ebx + 8));
    xmm4.f32[0] = At<float>((esi + 0xfffffffc));
    xmm3.f32[0] = At<float>(esi);
    xmm1.f32[0] = At<float>((esi + 4));
    xmm6.f32[0] = At<float>((esi + 8));
    At<uint32_t>((StackPointer() + 0x38)) = eax;
    eax = a17;
    edx = (edx ^ edx);
    eax = eax + 0xfffffffc;
    eax = (2 >> 4);
    eax = (eax + 1);
    edx = (eax * 4);
    At<uint32_t>((StackPointer() + 0x24)) = eax;
    At<uint32_t>((StackPointer() + 0x2c)) = edx;
    L_008B20DE:
    eax = a16;
    xmm2.f32[0] = At<float>(eax);
    xmm5.f32[0] = static_cast<float>(g_A17DCC);
    xmm0.f32[0] = xmm4.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * xmm7.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm3.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC8));
    xmm3.f32[0] = (xmm3.f32[0] * static_cast<float>(g_A17DC4));
    xmm2.f32[0] = (xmm2.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC0));
    xmm7.f32[0] = xmm4.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm7.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    xmm3.f32[0] = xmm1.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] * static_cast<float>(g_A17DBC));
    xmm0.f32[0] = (xmm0.f32[0] - xmm3.f32[0]);
    xmm3.f32[0] = xmm6.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] * static_cast<float>(g_A17DB8));
    xmm0.f32[0] = (xmm0.f32[0] - xmm3.f32[0]);
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    xmm3.f32[0] = xmm1.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] * static_cast<float>(g_A17C04));
    xmm3.f32[0] = (xmm3.f32[0] + xmm0.f32[0]);
    esi = ((ebx + (eax * 4)) + 0x80);
    xmm3.f32[0] = (xmm3.f32[0] + xmm6.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] * xmm3.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] + At<float>(esi));
    eax = 0xcccccccd;
    At<float>(esi) = xmm3.f32[0];
    _p = ((uint64_t)eax * At<uint32_t>(ebx));
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    edi = (edi + 1);
    edi = (edi ^ edi);
    _s = xmm3;
    xmm3.u64[0] ^= _s.u64[0];
    xmm3.u64[1] ^= _s.u64[1];
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    esi = ((ebx + (eax * 4)) + 0x80);
    At<float>(esi) = xmm3.f32[0];
    At<uint8_t>((StackPointer() + 0x34)) = 1;
    edx = At<uint32_t>((ebx + 4));
    eax = a16;
    xmm3.f32[0] = At<float>((eax + (edx * 4)));
    xmm7.f32[0] = static_cast<float>(g_A17DD0);
    xmm6.f32[0] = xmm1.f32[0];
    eax = (eax + (edx * 4));
    At<float>((StackPointer() + 0x14)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x18)) = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DBC));
    xmm2.f32[0] = (xmm2.f32[0] * xmm7.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] - xmm2.f32[0]);
    xmm2.f32[0] = At<float>((StackPointer() + 0x14));
    xmm1.f32[0] = xmm4.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DC8));
    xmm4.f32[0] = (xmm4.f32[0] * static_cast<float>(g_A17DC4));
    xmm3.f32[0] = (xmm3.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm3.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DC0));
    xmm2.f32[0] = (xmm2.f32[0] * xmm5.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    xmm2.f32[0] = At<float>((StackPointer() + 0x18));
    xmm1.f32[0] = (xmm1.f32[0] + xmm4.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm6.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DB8));
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17C04));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm6.f32[0]);
    At<uint32_t>((StackPointer() + 0x38)) = eax;
    xmm0.f32[0] = (xmm0.f32[0] * xmm0.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + At<float>(esi));
    eax = 0xcccccccd;
    At<float>(esi) = xmm0.f32[0];
    _p = ((uint64_t)eax * At<uint32_t>(ebx));
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    edi = (edi + 1);
    edi = (edi ^ edi);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    esi = ((ebx + (eax * 4)) + 0x80);
    At<float>(esi) = xmm0.f32[0];
    At<uint8_t>((StackPointer() + 0x34)) = 1;
    edx = At<uint32_t>((ebx + 4));
    eax = a16;
    xmm4.f32[0] = At<float>((StackPointer() + 0x14));
    eax = (eax + (edx * 4));
    xmm6.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = At<float>(eax);
    At<float>((StackPointer() + 0x14)) = xmm3.f32[0];
    At<float>((StackPointer() + 0x18)) = xmm1.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DBC));
    xmm3.f32[0] = (xmm3.f32[0] * xmm7.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] - xmm3.f32[0]);
    xmm3.f32[0] = At<float>((StackPointer() + 0x14));
    xmm0.f32[0] = xmm4.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC8));
    xmm4.f32[0] = (xmm4.f32[0] * static_cast<float>(g_A17DC4));
    xmm2.f32[0] = (xmm2.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC0));
    xmm3.f32[0] = (xmm3.f32[0] * xmm5.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    xmm3.f32[0] = At<float>((StackPointer() + 0x18));
    xmm0.f32[0] = (xmm0.f32[0] + xmm4.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm6.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DB8));
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm3.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17C04));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm6.f32[0]);
    At<uint32_t>((StackPointer() + 0x38)) = eax;
    xmm1.f32[0] = (xmm1.f32[0] * xmm1.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(esi));
    eax = 0xcccccccd;
    At<float>(esi) = xmm1.f32[0];
    _p = ((uint64_t)eax * At<uint32_t>(ebx));
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    edi = (edi + 1);
    edi = (edi ^ edi);
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    esi = ((ebx + (eax * 4)) + 0x80);
    At<float>(esi) = xmm1.f32[0];
    At<uint8_t>((StackPointer() + 0x34)) = 1;
    edx = At<uint32_t>((ebx + 4));
    eax = a16;
    xmm4.f32[0] = At<float>((eax + (edx * 4)));
    xmm5.f32[0] = At<float>((StackPointer() + 0x14));
    eax = (eax + (edx * 4));
    xmm6.f32[0] = xmm2.f32[0];
    At<float>((StackPointer() + 0x18)) = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DBC));
    xmm2.f32[0] = (xmm2.f32[0] * xmm7.f32[0]);
    xmm4.f32[0] = (xmm4.f32[0] - xmm2.f32[0]);
    xmm1.f32[0] = xmm5.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DC8));
    xmm5.f32[0] = (xmm5.f32[0] * static_cast<float>(g_A17DC4));
    xmm4.f32[0] = (xmm4.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm4.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * static_cast<float>(g_A17DC0));
    xmm2.f32[0] = xmm6.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * static_cast<float>(g_A17DCC));
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    xmm2.f32[0] = At<float>((StackPointer() + 0x18));
    xmm1.f32[0] = (xmm1.f32[0] + xmm5.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm3.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DB8));
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17C04));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    At<uint32_t>((StackPointer() + 0x38)) = eax;
    xmm0.f32[0] = (xmm0.f32[0] * xmm0.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + At<float>(esi));
    eax = 0xcccccccd;
    At<float>(esi) = xmm0.f32[0];
    _p = ((uint64_t)eax * At<uint32_t>(ebx));
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    edi = (edi + 1);
    edi = (edi ^ edi);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    At<float>(((ebx + (eax * 4)) + 0x80)) = xmm0.f32[0];
    At<uint8_t>((StackPointer() + 0x34)) = 1;
    At<uint32_t>((StackPointer() + 0x24)) = (a11 - 1);
    eax = a16;
    edx = At<uint32_t>((ebx + 4));
    edx = (eax + (edx * 4));
    xmm3.f32[0] = xmm6.f32[0];
    xmm6.f32[0] = xmm2.f32[0];
    At<uint32_t>((StackPointer() + 0x38)) = edx;
    if (!ZeroFlag()) goto L_008B20DE;
    eax = a17;
    esi = a12;
    edx = a13;
    eax = (eax - edx);
    At<uint32_t>((StackPointer() + 0x24)) = eax;
    ebx = ebx;
    L_008B2460:
    eax = a16;
    xmm5.f32[0] = At<float>(eax);
    xmm0.f32[0] = xmm4.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * xmm7.f32[0]);
    xmm5.f32[0] = (xmm5.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm3.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC8));
    xmm3.f32[0] = (xmm3.f32[0] * static_cast<float>(g_A17DC4));
    xmm5.f32[0] = (xmm5.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm5.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17DC0));
    xmm2.f32[0] = xmm4.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * static_cast<float>(g_A17DCC));
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    xmm2.f32[0] = xmm1.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * static_cast<float>(g_A17DBC));
    xmm0.f32[0] = (xmm0.f32[0] - xmm2.f32[0]);
    xmm2.f32[0] = xmm6.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * static_cast<float>(g_A17DB8));
    xmm0.f32[0] = (xmm0.f32[0] - xmm2.f32[0]);
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    xmm2.f32[0] = xmm1.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * static_cast<float>(g_A17C04));
    xmm2.f32[0] = (xmm2.f32[0] + xmm0.f32[0]);
    eax = ((ebx + (eax * 4)) + 0x80);
    xmm2.f32[0] = (xmm2.f32[0] + xmm6.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] * xmm2.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + At<float>(eax));
    At<float>(eax) = xmm2.f32[0];
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * At<uint32_t>(ebx));
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    edi = (edi + 1);
    edi = (edi ^ edi);
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    edx = (edi + (edi * 2));
    eax = (ecx + (edx * 2));
    At<float>(((ebx + (eax * 4)) + 0x80)) = xmm2.f32[0];
    At<uint8_t>((StackPointer() + 0x34)) = 1;
    At<uint32_t>((StackPointer() + 0x24)) = (a11 - 1);
    eax = a16;
    edx = At<uint32_t>((ebx + 4));
    xmm7.f32[0] = static_cast<float>(g_A17DD0);
    edx = (eax + (edx * 4));
    xmm3.f32[0] = xmm4.f32[0];
    xmm6.f32[0] = xmm1.f32[0];
    xmm4.f32[0] = xmm5.f32[0];
    xmm1.f32[0] = xmm0.f32[0];
    At<uint32_t>((StackPointer() + 0x38)) = edx;
    if (!ZeroFlag()) goto L_008B2460;
    At<uint32_t>((StackPointer() + 0x1c)) = (a9 + 4);
    At<float>((esi + 0xfffffffc)) = xmm4.f32[0];
    At<float>(esi) = xmm3.f32[0];
    At<float>((esi + 4)) = xmm1.f32[0];
    At<float>((esi + 8)) = xmm6.f32[0];
    ecx = (ecx + 1);
    esi = (esi + 0x10);
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    if (static_cast<uint8_t>(a15) == 0) goto L_008B2655;
    eax = At<uint32_t>((ebx + 8));
    eax = (eax + (eax * 2));
    ecx = ((ebx + (eax * 8)) + 0x80);
    eax = At<uint32_t>(ebx);
    ecx = (ebx + 0xb0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008B1A70(ecx, ecx, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    xmm1.f32[0] = static_cast<float>(g_A17714);
    At<float>((StackPointer() + 0x3c)) = xmm0.f32[0];
    if ((CarryFlag()||ZeroFlag())) goto L_008B25C4;
    xmm1.f32[0] = static_cast<float>(g_990F68);
    xmm2.f32[0] = xmm1.f32[0];
    At<float>((StackPointer() + 0x34)) = xmm2.f32[0];
    goto L_008B2618;
    L_008B25C4:
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_00487B50(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * static_cast<float>(g_990F70));
    xmm1.f32[0] = static_cast<float>(g_990F68);
    fp0 = (fp0 - static_cast<float>(g_A17948));
    At<float>((StackPointer() + 0x34)) = fp0;
    fp1 = static_cast<float>(g_990F68);
    //? fcompare_eflags(c, _fp1, _fp0);
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    if ((CarryFlag()||ZeroFlag())) goto L_008B25FB;
    xmm0.f32[0] = xmm1.f32[0];
    goto L_008B2601;
    L_008B25FB:
    xmm0.f32[0] = At<float>((StackPointer() + 0x34));
    L_008B2601:
    xmm2.f32[0] = xmm0.f32[0];
    At<float>((StackPointer() + 0x34)) = xmm2.f32[0];
    if ((CarryFlag()||ZeroFlag())) goto L_008B2612;
    xmm1.f32[0] = xmm0.f32[0];
    L_008B2612:
    xmm0.f32[0] = At<float>((StackPointer() + 0x3c));
    L_008B2618:
    esi = (ebx + 0x16f8);
    At<float>((ebx + 0x14)) = xmm1.f32[0];
    At<float>(StackPointer()) = xmm2.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008B1EA0(xmm0.u32[0]);
    At<float>((ebx + 0x18)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 0x3c));
    At<float>(StackPointer()) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 0x38));
    esi = (ebx + 0x114);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008B1C80(xmm0.u32[0]);
    At<float>((ebx + 0x1c)) = xmm0.f32[0];
    L_008B2655:
    At<uint32_t>((ebx + 8)) = edi;
    At<uint32_t>((ebx + 0xc)) = StackFrameBase();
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
    edi = Pop32();
    At<uint32_t>((ebx + 0xc)) = esi;
    esi = Pop32();
    At<uint32_t>((ebx + 8)) = edx;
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
// @lift 008B2680 branches=1 indirect=0 residual=0 this=xmm0
uint32_t worker_reachable_008B2680(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg _s;

    ebx = (ebx ^ ebx);
    edi = (esi + 0xb0);
    eax = eax;
    ebx = ebx;
    edi = edi;
    memset(edi, ebx, 0x60, edi, ebx);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm1.f32[0] = static_cast<float>(g_990F68);
    At<uint32_t>((edi + 0x60)) = ebx;
    eax = (eax ^ eax);
    L_008B26A6:
    At<float>(((esi + (eax * 8)) + 0x16f8)) = xmm0.f32[0];
    At<float>(((esi + (eax * 8)) + 0x16fc)) = xmm1.f32[0];
    eax = (eax + 1);
    if ((int32_t)eax < (int32_t)0x1e) goto L_008B26A6;
    edi = (esi + 0x114);
    At<uint32_t>((esi + 0x17e8)) = ebx;
    At<uint32_t>((esi + 0x17ec)) = ebx;
    eax = eax;
    ebx = ebx;
    edi = edi;
    memset(edi, ebx, 0x15e0);
    xmm0.f32[0] = static_cast<float>(g_990F68);
    At<float>((edi + 0x15e0)) = xmm0.f32[0];
    At<float>((esi + 0x14)) = xmm0.f32[0];
    At<float>((esi + 0x18)) = xmm0.f32[0];
    At<float>((esi + 0x1c)) = xmm0.f32[0];
    edi = Pop32();
    At<uint8_t>((esi + 0x10)) = (ebx & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008C7680 branches=9 indirect=0 residual=3 this=xmm0 args=65
uint32_t worker_float_accumulate(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a16, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a22, uint32_t a23, uint32_t a24, uint32_t a25, uint32_t a26, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a46, uint32_t a47, uint32_t a48, uint32_t a49, uint32_t a50, uint32_t a51, uint32_t, uint32_t a53, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a60, uint32_t a61, uint32_t a62, uint32_t a63, uint32_t a64)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg xmm6;
    XmmReg xmm7;
    XmmReg _s;
    int64_t _p;
    double fp0;
    double fp1;

    eax = a16;
    ebx = a49;
    if ((ebx & ebx) == 0) goto L_008C76BD;
    esi = a64;
    edx = (ebx * 4);
    ecx = edx;
    ecx = (2 >> 4);
    edi = (StackPointer() + 0x54);
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    ecx = edx;
    ecx = (2 >> 4);
    esi = eax;
    edi = (StackPointer() + 0x3c);
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    L_008C76BD:
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    At<uint32_t>((StackPointer() + 0x78)) = 0;
    At<float>((StackPointer() + 0x24)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x28)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x2c)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x30)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x34)) = xmm2.f32[0];
    At<float>((StackPointer() + 0x38)) = xmm2.f32[0];
    if ((StackFrameBase() & StackFrameBase()) == 0) goto L_008C79F0;
    esi = a49;
    eax = a46;
    _p = ((int64_t)(int32_t)(esi) * ebx);
    esi = (uint32_t)_p;
    xmm3.f32[0] = At<float>((StackPointer() + 0x9c));
    xmm4.f32[0] = At<float>((StackPointer() + 0x98));
    xmm5.f32[0] = At<float>((StackPointer() + 0x94));
    xmm6.f32[0] = At<float>((StackPointer() + 0x90));
    xmm1.f32[0] = At<float>((StackPointer() + 0xa0));
    At<uint32_t>((StackPointer() + 0x80)) = esi;
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    At<uint32_t>((StackPointer() + 0x20)) = StackFrameBase();
    goto L_008C7747;
    L_008C7740:
    esi = a50;
    L_008C7747:
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((StackPointer() + 0xa4)));
    eax = a61;
    At<float>((StackPointer() + 0xa0)) = xmm1.f32[0];
    edi = a62;
    esi = esi + 0xfffffffc;
    edx = (edi + 0xc);
    esi = (2 >> 4);
    edi = (edi - eax);
    esi = (esi + 1);
    ecx = (eax + 4);
    goto L_008C7790;
    L_008C7790:
    xmm0.f32[0] = At<float>((edx + 0xfffffff4));
    xmm0.f32[0] = (xmm0.f32[0] + At<float>((ecx + 0xfffffffc)));
    At<float>((ecx + 0xfffffffc)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((edi + (ecx * 1)));
    xmm0.f32[0] = (xmm0.f32[0] + At<float>(ecx));
    At<float>(ecx) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((edx + 0xfffffffc));
    xmm0.f32[0] = (xmm0.f32[0] + At<float>((ecx + 4)));
    At<float>((ecx + 4)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((ecx + 8));
    xmm0.f32[0] = (xmm0.f32[0] + At<float>(edx));
    At<float>((ecx + 8)) = xmm0.f32[0];
    ecx = (ecx + 0x10);
    edx = (edx + 0x10);
    esi = esi - 1;
    if (esi != 1) goto L_008C7790;
    esi = a50;
    esi = a62;
    edx = a50;
    esi = (esi - eax);
    ecx = (eax + (StackFrameBase() * 4));
    edx = (edx - StackFrameBase());
    L_008C77F2:
    xmm0.f32[0] = At<float>((ecx + (esi * 1)));
    xmm0.f32[0] = (xmm0.f32[0] + At<float>(ecx));
    At<float>(ecx) = xmm0.f32[0];
    ecx = (ecx + 4);
    edx = edx - 1;
    if (edx != 1) goto L_008C77F2;
    esi = a53;
    ecx = a48;
    goto L_008C7820;
    L_008C7820:
    esi = (esi - StackFrameBase());
    ecx = (ecx + 1);
    At<uint32_t>((StackPointer() + 0x78)) = ecx;
    At<uint32_t>((StackPointer() + 0x8c)) = esi;
    edi = a47;
    ecx = a49;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    eax = a60;
    At<uint32_t>((StackPointer() + 0x10)) = 0;
    eax = (eax - edi);
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    L_008C7860:
    edx = At<uint32_t>(edi);
    ecx = a48;
    ecx = (edx + (ecx * 2));
    edx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((ecx + 2)) );
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(ecx) );
    _p = ((int64_t)(int32_t)(edx) * esi);
    edx = (uint32_t)_p;
    _p = ((int64_t)(int32_t)(ecx) * StackFrameBase());
    ecx = (uint32_t)_p;
    edx = (edx + ecx);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm0.f32[0] = edx;
    ecx = (ecx ^ ecx);
    xmm0.f32[0] = (xmm0.f32[0] * xmm1.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((eax + (edi * 1))));
    edx = a23;
    esi = (ebx + 0xfffffffd);
    goto L_008C78A0;
    L_008C78A0:
    xmm7.f32[0] = xmm0.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * At<float>(edx));
    xmm7.f32[0] = (xmm7.f32[0] + At<float>(((StackPointer() + (ecx * 4)) + 0x24)));
    At<float>(((StackPointer() + (ecx * 4)) + 0x24)) = xmm7.f32[0];
    xmm7.f32[0] = At<float>((edx + 4));
    xmm7.f32[0] = (xmm7.f32[0] * xmm0.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + At<float>(((StackPointer() + (ecx * 4)) + 0x28)));
    At<float>(((StackPointer() + (ecx * 4)) + 0x28)) = xmm7.f32[0];
    xmm7.f32[0] = At<float>((edx + 8));
    xmm7.f32[0] = (xmm7.f32[0] * xmm0.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + At<float>(((StackPointer() + (ecx * 4)) + 0x2c)));
    At<float>(((StackPointer() + (ecx * 4)) + 0x2c)) = xmm7.f32[0];
    xmm7.f32[0] = At<float>((edx + 0xc));
    xmm7.f32[0] = (xmm7.f32[0] * xmm0.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + At<float>(((StackPointer() + (ecx * 4)) + 0x30)));
    At<float>(((StackPointer() + (ecx * 4)) + 0x30)) = xmm7.f32[0];
    ecx = (ecx + 4);
    edx = (edx + 0x10);
    esi = a53;
    edx = a22;
    esi = a61;
    edx = (edx + ecx);
    edx = (esi + (edx * 4));
    goto L_008C7920;
    L_008C7920:
    xmm7.f32[0] = At<float>(edx);
    xmm7.f32[0] = (xmm7.f32[0] * xmm0.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + At<float>(((StackPointer() + (ecx * 4)) + 0x24)));
    At<float>(((StackPointer() + (ecx * 4)) + 0x24)) = xmm7.f32[0];
    ecx = (ecx + 1);
    edx = (edx + 4);
    esi = a53;
    At<uint32_t>((StackPointer() + 0x10)) = (a22 + ebx);
    ecx = (ebx * 4);
    At<uint32_t>((StackPointer() + 0x14)) = (a23 + ecx);
    edi = (edi + 4);
    At<uint32_t>((StackPointer() + 0x1c)) = (a25 - 1);
    if (edx != 1) goto L_008C7860;
    ecx = (ecx ^ ecx);
    if ((ebx & ebx) == 0) goto L_008C79C6;
    edx = a24;
    xmm7.f32[0] = At<float>(((StackPointer() + (ecx * 4)) + 0x54));
    xmm0.f32[0] = xmm6.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * At<float>(((StackPointer() + (ecx * 4)) + 0x24)));
    xmm1.f32[0] = xmm5.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * At<float>(((StackPointer() + (ecx * 4)) + 0x3c)));
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm0.f32[0];
    At<float>(((StackPointer() + (ecx * 4)) + 0x3c)) = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * xmm4.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] * xmm3.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] - xmm7.f32[0]);
    At<float>(((StackPointer() + (ecx * 4)) + 0x54)) = xmm1.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    At<float>(((StackPointer() + (ecx * 4)) + 0x24)) = xmm2.f32[0];
    At<float>(edx) = xmm0.f32[0];
    ecx = (ecx + 1);
    edx = (edx + 4);
    xmm1.f32[0] = At<float>((StackPointer() + 0xa0));
    L_008C79C6:
    esi = (esi + a51);
    eax = (ebx * 4);
    At<uint32_t>((StackPointer() + 0x18)) = (a24 + eax);
    At<uint32_t>((StackPointer() + 0x20)) = (a26 - 1);
    At<uint32_t>((StackPointer() + 0x8c)) = esi;
    if (!ZeroFlag()) goto L_008C7740;
    eax = a63;
    L_008C79F0:
    if ((ebx & ebx) == 0) goto L_008C7A24;
    edi = a64;
    edx = (StackPointer() + 0x3c);
    esi = (StackPointer() + 0x54);
    edx = (edx - eax);
    esi = (esi - eax);
    ecx = eax;
    edi = (edi - eax);
    goto L_008C7A10;
    L_008C7A10:
    fp0 = At<float>((edx + (ecx * 1)));
    ecx = (ecx + 4);
    ebx = ebx - 1;
    At<float>((ecx + 0xfffffffc)) = fp0;
    fp1 = At<float>(((esi + (ecx * 1)) + 0xfffffffc));
    At<float>(((edi + (ecx * 1)) + 0xfffffffc)) = fp1;
    if (ebx != 1) goto L_008C7A10;
    L_008C7A24:
    eax = a53;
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
// @lift 008C7A40 branches=11 indirect=0 residual=5 this=xmm0 args=2
uint32_t worker_reciprocal_clamp(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    ebx = a1;
    esi = eax;
    if ((edi & edi) == 0) goto L_008C7A6F;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    ecx = ebx;
    eax = StackFrameBase();
    ecx = (ecx - StackFrameBase());
    edx = edi;
    ecx = ecx;
    L_008C7A60:
    At<float>((ecx + (eax * 1))) = xmm0.f32[0];
    At<float>(eax) = xmm0.f32[0];
    eax = (eax + 4);
    //? _r_edx = flags_dec_m(c, _r_edx, 4, 18u);
    if (!ZeroFlag()) goto L_008C7A60;
    L_008C7A6F:
    eax = a0;
    At<uint32_t>((StackPointer() + 0xc)) = eax;
    if ((eax & eax) == 0) goto L_008C7AD3;
    xmm2.f32[0] = static_cast<float>(g_A17930);
    L_008C7A83:
    edx = edi;
    if ((edi & edi) == 0) goto L_008C7AC9;
    ecx = ebx;
    ecx = ecx - a1;
    eax = StackFrameBase();
    L_008C7A91:
    xmm1.f32[0] = At<float>(eax);
    xmm0.f32[0] = At<float>(esi);
    if (xmm0.f32[0] > xmm1.f32[0]) goto L_008C7AA6;
    _s = xmm2;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    if ((CarryFlag()||ZeroFlag())) goto L_008C7AAA;
    L_008C7AA6:
    At<float>(eax) = xmm0.f32[0];
    L_008C7AAA:
    xmm0.f32[0] = At<float>(esi);
    xmm0.f32[0] = (xmm0.f32[0] * xmm0.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + At<float>((eax + (ecx * 1))));
    At<float>((eax + (ecx * 1))) = xmm0.f32[0];
    esi = (esi + 4);
    eax = eax + 4;
    edx = edx - 1;
    if (!ZeroFlag()) goto L_008C7A91;
    L_008C7AC9:
    At<uint32_t>((StackPointer() + 0xc)) -= 1;
    if (!ZeroFlag()) goto L_008C7A83;
    eax = a0;
    L_008C7AD3:
    esi = (esi ^ esi);
    if ((edi & edi) == 0) goto L_008C7B14;
    ft0 = fpu_top;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    fp0 = At<uint32_t>((StackPointer() + 0x14));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(eax & eax) >= 0) goto L_008C7AEB;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008C7AEB:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = 1.0;
    fp1 = (fp0) / (fp1);
    At<float>((StackPointer() + 0x14)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    L_008C7AF3:
    xmm0.f32[0] = At<float>((StackPointer() + 0x14));
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((ebx + (esi * 4))));
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    fn_3_component_vector_arithmetic_00410120(ecx, esi, ebx, ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ebx + (esi * 4))) = fp0;
    esi = (esi + 1);
    fpu_top = (ft0 + 1) & 7;
    if (esi < edi) goto L_008C7AF3;
    L_008C7B14:
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008C81F0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t worker_subobject_walk(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(eax, ecx, ebx, 0, eax, 0x8c8300, eax, edx, eax, 0x8c823f, eax, ebx, ecx, 0x8c8222, edx, ecx, ebx, ebx, edx, ecx, 0xc000, edi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008C83C0 branches=0 indirect=1 residual=0 this=xmm0 args=3
uint32_t worker_per_node_accumulate(uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, ecx, eax, eax, edi, ecx, edx, ebx, ecx, ecx, edx, ecx, edx, ecx, 0x8c84c9, eax, edi, edx, eax, edx, eax, eax, 0xc000, 0x8c8429, ecx, ebx, ebx, edx, ecx, edx, ecx, 0xc000, edi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008C8A10 branches=8 indirect=0 residual=5 this=xmm0 args=2
uint32_t worker_list_driver(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    int64_t _p;

    ebx = g_EAD090;
    eax = At<uint32_t>((ebx + 0x1c));
    esi = At<uint32_t>((eax + 8));
    edi = g_EAFBE8;
    if ((esi & esi) == 0) goto L_008C8A42;
    edi = edi;
    L_008C8A30:
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_per_node_accumulate(xmm0.u32[0], edi, edi, esi);
    esi = At<uint32_t>((esi + 8));
    if (!ZeroFlag()) goto L_008C8A30;
    L_008C8A42:
    ecx = At<uint32_t>((ebx + 0x20));
    esi = At<uint32_t>((ecx + 8));
    if ((esi & esi) == 0) goto L_008C8A64;
    L_008C8A50:
    ecx = edi;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_subobject_walk(xmm0.u32[0]);
    esi = At<uint32_t>((esi + 8));
    if (!ZeroFlag()) goto L_008C8A50;
    L_008C8A64:
    edx = a1;
    eax = a0;
    ecx = At<uint32_t>((ebx + 4));
    edi = At<uint32_t>((ebx + 0xc));
    eax = StackFrameBase();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reciprocal_clamp(xmm0.u32[0], ecx, eax);
    eax = At<uint32_t>((ebx + 0xc));
    _p = ((int64_t)(int32_t)(eax) * At<uint32_t>((ebx + 4)));
    eax = (uint32_t)_p;
    ecx = StackFrameBase();
    if ((eax & eax) == 0) goto L_008C8AC0;
    xmm1.f32[0] = static_cast<float>(g_94679C);
    xmm2.f32[0] = static_cast<float>(g_992668);
    L_008C8AA0:
    xmm0.f32[0] = At<float>(ecx);
    if ((CarryFlag()||ZeroFlag())) goto L_008C8AAE;
    xmm0.f32[0] = xmm1.f32[0];
    goto L_008C8AB6;
    L_008C8AAE:
    if ((CarryFlag()||ZeroFlag())) goto L_008C8AB6;
    xmm0.f32[0] = xmm2.f32[0];
    L_008C8AB6:
    At<float>(ecx) = xmm0.f32[0];
    ecx = ecx + 4;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_008C8AA0;
    L_008C8AC0:
    edi = Pop32();
    esi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008C8AD0 branches=6 indirect=0 residual=0 this=xmm0 args=5
uint32_t worker_clamp_accumulate(uint32_t, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg xmm6;
    XmmReg xmm7;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    uint32_t loc_m4;
    uint32_t loc_m8;
    uint32_t loc_m0;

    eax = (eax ^ eax);
    ecx = (ecx ^ ecx);
    if ((int32_t)StackFrameBase() < (int32_t)4) goto L_008C8B13;
    ebx = (StackFrameBase() + 0xfffffffc);
    ebx = (2 >> 4);
    ebx = (ebx + 1);
    ecx = (ebx * 4);
    L_008C8AF0:
    fp0 = At<float>((edx + (eax * 4)));
    At<float>((esi + (eax * 4))) = fp0;
    eax = (eax + edi);
    fp1 = At<float>((edx + (eax * 4)));
    At<float>((esi + (eax * 4))) = fp1;
    eax = (eax + edi);
    fp2 = At<float>((edx + (eax * 4)));
    At<float>((esi + (eax * 4))) = fp2;
    eax = (eax + edi);
    fp3 = At<float>((edx + (eax * 4)));
    At<float>((esi + (eax * 4))) = fp3;
    eax = (eax + edi);
    ebx = ebx - 1;
    if (ebx != 1) goto L_008C8AF0;
    L_008C8B13:
    ebx = a4;
    edx = (edx - esi);
    eax = (esi + (eax * 4));
    ebx = (ebx - ecx);
    L_008C8B30:
    fp0 = At<float>((edx + (eax * 1)));
    At<float>(eax) = fp0;
    eax = (eax + StackFrameBase());
    ebx = ebx - 1;
    if (ebx != 1) goto L_008C8B30;
    eax = a2;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    ebx = a3;
    ecx = a0;
    edx = a1;
    ebx = (ebx + 8);
    At<uint32_t>((StackPointer() + 0xc)) = ebx;
    edx = (edx - ecx);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    goto L_008C8B70;
    L_008C8B70:
    xmm0.f32[0] = At<float>((ebx + 0xc));
    xmm3.f32[0] = At<float>((ebx + 0xfffffffc));
    xmm4.f32[0] = At<float>(ebx);
    xmm5.f32[0] = At<float>((ebx + 4));
    xmm6.f32[0] = At<float>((ebx + 8));
    eax = (eax ^ eax);
    At<float>((StackPointer() + 0x20)) = xmm0.f32[0];
    At<uint32_t>((StackPointer() + 8)) = eax;
    ebx = (StackFrameBase() * 4);
    At<uint32_t>((StackPointer() + 8)) = ebx;
    L_008C8BB0:
    xmm0.f32[0] = At<float>((esi + (eax * 4)));
    xmm1.f32[0] = At<float>(ecx);
    xmm2.f32[0] = At<float>((ecx + (edx * 1)));
    xmm7.f32[0] = xmm1.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm3.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] * xmm6.f32[0]);
    xmm7.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((StackPointer() + 0x20)));
    xmm7.f32[0] = (xmm7.f32[0] * xmm4.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    xmm7.f32[0] = xmm0.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm7.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    At<float>((esi + (eax * 4))) = xmm1.f32[0];
    fp0 = At<float>(ecx);
    At<float>((ecx + (edx * 1))) = fp0;
    At<float>(ecx) = xmm0.f32[0];
    xmm2.f32[0] = At<float>((ecx + (edx * 1)));
    xmm0.f32[0] = (xmm0.f32[0] * xmm3.f32[0]);
    eax = (eax + edi);
    xmm1.f32[0] = At<float>((esi + (eax * 4)));
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((StackPointer() + 0x20)));
    xmm0.f32[0] = (xmm0.f32[0] * xmm4.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = At<float>(ecx);
    xmm0.f32[0] = (xmm0.f32[0] * xmm6.f32[0]);
    xmm7.f32[0] = xmm1.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm7.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    At<float>((esi + (eax * 4))) = xmm0.f32[0];
    fp1 = At<float>(ecx);
    At<float>((ecx + (edx * 1))) = fp1;
    At<float>(ecx) = xmm1.f32[0];
    xmm2.f32[0] = At<float>((ecx + (edx * 1)));
    xmm1.f32[0] = (xmm1.f32[0] * xmm3.f32[0]);
    eax = (eax + edi);
    xmm0.f32[0] = At<float>((esi + (eax * 4)));
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((StackPointer() + 0x20)));
    xmm1.f32[0] = (xmm1.f32[0] * xmm4.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm1.f32[0] = At<float>(ecx);
    xmm7.f32[0] = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * xmm6.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm7.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    At<float>((esi + (eax * 4))) = xmm1.f32[0];
    fp2 = At<float>(ecx);
    At<float>((ecx + (edx * 1))) = fp2;
    At<float>(ecx) = xmm0.f32[0];
    xmm2.f32[0] = At<float>((ecx + (edx * 1)));
    xmm0.f32[0] = (xmm0.f32[0] * xmm3.f32[0]);
    eax = (eax + edi);
    xmm1.f32[0] = At<float>((esi + (eax * 4)));
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((StackPointer() + 0x20)));
    xmm0.f32[0] = (xmm0.f32[0] * xmm4.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] - xmm0.f32[0]);
    xmm0.f32[0] = At<float>(ecx);
    xmm0.f32[0] = (xmm0.f32[0] * xmm6.f32[0]);
    xmm7.f32[0] = xmm1.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm7.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    At<float>((esi + (eax * 4))) = xmm0.f32[0];
    fp3 = At<float>(ecx);
    eax = (eax + edi);
    At<float>((ecx + (edx * 1))) = fp3;
    At<float>(ecx) = xmm1.f32[0];
    if (eax != edx) goto L_008C8BB0;
    ebx = loc_m4;
    ebx = a4;
    ebx = (ebx - loc_m8);
    eax = (esi + (eax * 4));
    L_008C8D02:
    xmm1.f32[0] = At<float>(ecx);
    xmm0.f32[0] = At<float>(eax);
    xmm2.f32[0] = At<float>((ecx + (edx * 1)));
    xmm7.f32[0] = xmm1.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm3.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    xmm7.f32[0] = xmm2.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((StackPointer() + 0x20)));
    xmm7.f32[0] = (xmm7.f32[0] * xmm4.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    xmm7.f32[0] = xmm0.f32[0];
    xmm7.f32[0] = (xmm7.f32[0] * xmm5.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] * xmm6.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + xmm1.f32[0]);
    xmm7.f32[0] = (xmm7.f32[0] + xmm2.f32[0]);
    At<float>(eax) = xmm7.f32[0];
    fp0 = At<float>(ecx);
    eax = (eax + StackFrameBase());
    At<float>((ecx + (edx * 1))) = fp0;
    ebx = ebx - 1;
    At<float>(ecx) = xmm0.f32[0];
    if (ebx != 1) goto L_008C8D02;
    ebx = loc_m4;
    ebx = (ebx + 0x18);
    ecx = (ecx + 4);
    At<uint32_t>((StackPointer() + 0x10)) = (loc_m0 - 1);
    At<uint32_t>((StackPointer() + 0xc)) = ebx;
    if (ebx != 1) goto L_008C8B70;
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008C9460 branches=3 indirect=0 residual=1 this=xmm0 args=7
uint32_t worker__helper_008C9460(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg _s;

    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_008C9485;
    xmm0.f32[0] = static_cast<float>(g_990B48);
    At<uint32_t>((StackFrameBase() + 0x288)) = g_A58520;
    At<float>((StackFrameBase() + 0x20)) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008C9485:
    if ((int32_t)esi <= (int32_t)0x3200) goto L_008C94A8;
    xmm0.f32[0] = static_cast<float>(g_A1768C);
    At<uint32_t>((StackFrameBase() + 0x288)) = g_A586EC;
    At<float>((StackFrameBase() + 0x20)) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008C94A8:
    edi = 1;
    ebx = 0x17;
    L_008C94B4:
    eax = (ebx + (edi * 1));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    ecx = At<uint32_t>(((eax * 4) + g_9467C8));
    if ((int32_t)At<uint32_t>(((eax * 4) + g_9467C4)) < (int32_t)esi) goto L_008C94DC;
    ebx = eax;
    goto L_008C94B4;
    edi = eax;
    goto L_008C94B4;
    L_008C94DC:
    xmm0.u64[0] = At<uint32_t>(((eax * 4) + g_9467C8));
    xmm0.u64[1] = 0;
    eax = (eax + (eax * 4));
    edi = Pop32();
    ecx = ((eax * 4) + g_A58520);
    _s = xmm0;
    xmm0.f32[0] = (float)_s.i32[0];
    xmm0.f32[1] = (float)_s.i32[1];
    xmm0.f32[2] = (float)_s.i32[2];
    xmm0.f32[3] = (float)_s.i32[3];
    ebx = Pop32();
    At<uint32_t>((StackFrameBase() + 0x288)) = ecx;
    At<float>((StackFrameBase() + 0x20)) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008C95A0 branches=1 indirect=0 residual=0 this=xmm0
uint32_t worker__helper_008C95A0(uint32_t)
{
    uint32_t eax;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg _s;

    xmm0.f32[0] = At<float>((eax + 0x1c));
    xmm2.f32[0] = static_cast<float>(g_94679C);
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm4.f32[0] = xmm0.f32[0];
    xmm4.f32[0] = (xmm4.f32[0] + xmm2.f32[0]);
    xmm4.f32[0] = (xmm4.f32[0] * static_cast<float>(g_98BCBC));
    xmm4.f32[0] = (xmm4.f32[0] * xmm1.f32[0]);
    At<float>((eax + 0x10)) = xmm4.f32[0];
    xmm4.f32[0] = xmm2.f32[0];
    xmm4.f32[0] = (xmm4.f32[0] - xmm0.f32[0]);
    xmm4.f32[0] = (xmm4.f32[0] * static_cast<float>(g_98BCBC));
    xmm4.f32[0] = (xmm4.f32[0] * xmm1.f32[0]);
    At<float>((eax + 0x14)) = xmm4.f32[0];
    if (At<uint8_t>((eax + 0x24)) == 0) goto L_008C95F4;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm1.f32[0] = xmm2.f32[0];
    At<float>(eax) = xmm0.f32[0];
    goto L_008C960A;
    L_008C95F4:
    xmm3.f32[0] = static_cast<float>(g_946778);
    xmm1.f32[0] = At<float>((eax + 4));
    xmm0.f32[0] = At<float>((eax + 8));
    At<float>(eax) = xmm3.f32[0];
    L_008C960A:
    At<float>((eax + 0x28)) = xmm1.f32[0];
    At<float>((eax + 0x108)) = xmm1.f32[0];
    At<float>((eax + 0x30)) = xmm0.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] - xmm0.f32[0]);
    At<float>((eax + 0x34)) = xmm2.f32[0];
    At<float>((eax + 0x110)) = xmm0.f32[0];
    At<float>((eax + 0x114)) = xmm2.f32[0];
    At<float>((eax + 0x44)) = xmm1.f32[0];
    At<float>((eax + 0x124)) = xmm1.f32[0];
    At<float>((eax + 0x4c)) = xmm0.f32[0];
    At<float>((eax + 0x50)) = xmm2.f32[0];
    At<float>((eax + 0x12c)) = xmm0.f32[0];
    At<float>((eax + 0x130)) = xmm2.f32[0];
    At<float>((eax + 0x60)) = xmm1.f32[0];
    At<float>((eax + 0x140)) = xmm1.f32[0];
    At<float>((eax + 0x68)) = xmm0.f32[0];
    At<float>((eax + 0x6c)) = xmm2.f32[0];
    At<float>((eax + 0x148)) = xmm0.f32[0];
    At<float>((eax + 0x14c)) = xmm2.f32[0];
    At<float>((eax + 0x7c)) = xmm1.f32[0];
    At<float>((eax + 0x15c)) = xmm1.f32[0];
    At<float>((eax + 0x84)) = xmm0.f32[0];
    At<float>((eax + 0x88)) = xmm2.f32[0];
    At<float>((eax + 0x164)) = xmm0.f32[0];
    At<float>((eax + 0x168)) = xmm2.f32[0];
    At<float>((eax + 0x98)) = xmm1.f32[0];
    At<float>((eax + 0x178)) = xmm1.f32[0];
    At<float>((eax + 0xa0)) = xmm0.f32[0];
    At<float>((eax + 0xa4)) = xmm2.f32[0];
    At<float>((eax + 0x180)) = xmm0.f32[0];
    At<float>((eax + 0x184)) = xmm2.f32[0];
    At<float>((eax + 0xb4)) = xmm1.f32[0];
    At<float>((eax + 0x194)) = xmm1.f32[0];
    At<float>((eax + 0xbc)) = xmm0.f32[0];
    At<float>((eax + 0xc0)) = xmm2.f32[0];
    At<float>((eax + 0x19c)) = xmm0.f32[0];
    At<float>((eax + 0x1a0)) = xmm2.f32[0];
    At<float>((eax + 0xd0)) = xmm1.f32[0];
    At<float>((eax + 0x1b0)) = xmm1.f32[0];
    At<float>((eax + 0xd8)) = xmm0.f32[0];
    At<float>((eax + 0xdc)) = xmm2.f32[0];
    At<float>((eax + 0x1b8)) = xmm0.f32[0];
    At<float>((eax + 0x1bc)) = xmm2.f32[0];
    At<float>((eax + 0xec)) = xmm1.f32[0];
    At<float>((eax + 0x1cc)) = xmm1.f32[0];
    At<float>((eax + 0xf4)) = xmm0.f32[0];
    At<float>((eax + 0xf8)) = xmm2.f32[0];
    At<float>((eax + 0x1d4)) = xmm0.f32[0];
    At<float>((eax + 0x1d8)) = xmm2.f32[0];
    return eax;
    return eax;
    return eax;
}
// @lift 008C9780 branches=16 indirect=0 residual=12 this=xmm0 args=4
uint32_t worker_ring_append(uint32_t, uint32_t a0, uint32_t a1, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg xmm6;
    XmmReg xmm7;
    XmmReg _s;
    uint32_t loc_m0;
    uint32_t loc_m10;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m4;

    esi = a0;
    if (At<uint8_t>((eax + 0x25)) == 0) goto L_008C9797;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker__helper_008C95A0(xmm0.u32[0]);
    At<uint8_t>((eax + 0x25)) = 0;
    L_008C9797:
    _s = xmm5;
    xmm5.u64[0] ^= _s.u64[0];
    xmm5.u64[1] ^= _s.u64[1];
    edx = (ecx * 4);
    ecx = loc_m0;
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    edx = a0;
    edx = (edx - esi);
    At<uint32_t>((StackPointer() + 8)) = edx;
    edx = a1;
    ecx = (ecx - esi);
    edx = (edx - esi);
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    At<uint32_t>((StackPointer() + 0x18)) = edx;
    goto L_008C97E0;
    L_008C97E0:
    xmm0.f32[0] = At<float>(esi);
    xmm0.f32[0] = (xmm0.f32[0] + At<float>((ecx + (esi * 1))));
    ecx = At<uint32_t>((eax + 0x274));
    At<uint32_t>((StackPointer() + 0x34)) = (a3 - StackFrameBase());
    xmm0.f32[0] = (xmm0.f32[0] * At<float>(eax));
    xmm6.f32[0] = xmm5.f32[0];
    xmm4.f32[0] = xmm5.f32[0];
    xmm1.f32[0] = xmm0.f32[0];
    if ((ecx & ecx) == 0) goto L_008C983D;
    edx = At<uint32_t>((eax + 0x268));
    xmm1.f32[0] = At<float>((ecx + (edx * 4)));
    ecx = (ecx + (edx * 4));
    At<float>(ecx) = xmm0.f32[0];
    At<uint32_t>((eax + 0x268)) = (At<uint32_t>((eax + 0x268)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x268));
    At<uint32_t>((eax + 0x268)) = 0;
    L_008C983D:
    ecx = At<uint32_t>((eax + 0x288));
    if ((ecx & ecx) == 0) goto L_008C98BD;
    xmm0.f32[0] = At<float>((ecx + 4));
    xmm7.f32[0] = At<float>(ecx);
    xmm2.f32[0] = At<float>((eax + 0x278));
    xmm3.f32[0] = At<float>((eax + 0x280));
    xmm7.f32[0] = (xmm7.f32[0] * xmm1.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] * xmm2.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm7.f32[0]);
    xmm7.f32[0] = At<float>((ecx + 8));
    xmm7.f32[0] = (xmm7.f32[0] * At<float>((eax + 0x27c)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm7.f32[0]);
    xmm7.f32[0] = At<float>((ecx + 0xc));
    xmm7.f32[0] = (xmm7.f32[0] * xmm3.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    xmm7.f32[0] = At<float>((ecx + 0x10));
    xmm7.f32[0] = (xmm7.f32[0] * At<float>((eax + 0x284)));
    xmm0.f32[0] = (xmm0.f32[0] - xmm7.f32[0]);
    At<float>((eax + 0x27c)) = xmm2.f32[0];
    At<float>((eax + 0x278)) = xmm1.f32[0];
    At<float>((eax + 0x284)) = xmm3.f32[0];
    At<float>((eax + 0x280)) = xmm0.f32[0];
    goto L_008C98C0;
    L_008C98BD:
    xmm0.f32[0] = xmm1.f32[0];
    L_008C98C0:
    ecx = (eax + 0x2c);
    edi = 8;
    goto L_008C98D0;
    L_008C98D0:
    edx = At<uint32_t>((ecx + 0x14));
    ebx = At<uint32_t>((ecx + 0xc));
    xmm1.f32[0] = At<float>((ebx + (edx * 4)));
    edx = (ebx + (edx * 4));
    At<float>((StackPointer() + 0x2c)) = xmm1.f32[0];
    if (!ZeroFlag()) goto L_008C98F1;
    xmm1.f32[0] = xmm5.f32[0];
    L_008C98F1:
    xmm2.f32[0] = At<float>((ecx + 4));
    xmm2.f32[0] = (xmm2.f32[0] * At<float>(ecx));
    xmm3.f32[0] = xmm1.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] * At<float>((ecx + 8)));
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>(ecx) = xmm2.f32[0];
    if (!ZeroFlag()) goto L_008C9916;
    At<float>(ecx) = xmm5.f32[0];
    L_008C9916:
    xmm2.f32[0] = At<float>((ecx + 0xfffffffc));
    xmm2.f32[0] = (xmm2.f32[0] * At<float>(ecx));
    xmm2.f32[0] = (xmm2.f32[0] + xmm0.f32[0]);
    At<float>(edx) = xmm2.f32[0];
    At<uint32_t>((ecx + 0x14)) = (At<uint32_t>((ecx + 0x14)) + StackFrameBase());
    edx = At<uint32_t>((ecx + 0x14));
    At<uint32_t>((ecx + 0x14)) = 0;
    ebx = At<uint32_t>((ecx + 0xec));
    edx = At<uint32_t>((ecx + 0xf4));
    edx = (ebx + (edx * 4));
    xmm4.f32[0] = (xmm4.f32[0] + xmm1.f32[0]);
    xmm1.f32[0] = At<float>(edx);
    At<float>((StackPointer() + 0x30)) = xmm1.f32[0];
    ebx = 0x7f800000;
    if (!ZeroFlag()) goto L_008C9964;
    xmm1.f32[0] = xmm5.f32[0];
    L_008C9964:
    xmm2.f32[0] = At<float>((ecx + 0xe8));
    xmm3.f32[0] = At<float>((ecx + 0xe4));
    xmm3.f32[0] = (xmm3.f32[0] * At<float>((ecx + 0xe0)));
    xmm2.f32[0] = (xmm2.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>((ecx + 0xe0)) = xmm2.f32[0];
    if (!ZeroFlag()) goto L_008C999C;
    At<float>((ecx + 0xe0)) = xmm5.f32[0];
    L_008C999C:
    xmm2.f32[0] = At<float>((ecx + 0xdc));
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((ecx + 0xe0)));
    xmm2.f32[0] = (xmm2.f32[0] + xmm0.f32[0]);
    At<float>(edx) = xmm2.f32[0];
    At<uint32_t>((ecx + 0xf4)) = (At<uint32_t>((ecx + 0xf4)) + StackFrameBase());
    edx = At<uint32_t>((ecx + 0xf4));
    edx = (edx ^ edx);
    At<uint32_t>((ecx + 0xf4)) = edx;
    goto L_008C99D4;
    edx = (edx ^ edx);
    L_008C99D4:
    ecx = (ecx + 0x1c);
    edi = edi - StackFrameBase();
    xmm1.f32[0] = (xmm1.f32[0] + xmm6.f32[0]);
    xmm6.f32[0] = xmm1.f32[0];
    if (edi != StackFrameBase()) goto L_008C98D0;
    ecx = At<uint32_t>((eax + 0x1f4));
    edi = At<uint32_t>((eax + 0x1ec));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x28)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9A09;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9A09:
    xmm2.f32[0] = At<float>((eax + 0x1e8));
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm4.f32[0]);
    At<float>(ecx) = xmm2.f32[0];
    At<uint32_t>((eax + 0x1f4)) = (At<uint32_t>((eax + 0x1f4)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x1f4));
    xmm1.f32[0] = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] - xmm4.f32[0]);
    At<uint32_t>((eax + 0x1f4)) = edx;
    ecx = At<uint32_t>((eax + 0x234));
    edi = At<uint32_t>((eax + 0x22c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x24)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9A61;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9A61:
    xmm4.f32[0] = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((eax + 0x228)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm6.f32[0]);
    At<float>(ecx) = xmm0.f32[0];
    At<uint32_t>((eax + 0x234)) = (At<uint32_t>((eax + 0x234)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x234));
    xmm4.f32[0] = (xmm4.f32[0] - xmm6.f32[0]);
    At<uint32_t>((eax + 0x234)) = edx;
    ecx = At<uint32_t>((eax + 0x204));
    edi = At<uint32_t>((eax + 0x1fc));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x28)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9AB5;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9AB5:
    xmm3.f32[0] = At<float>((eax + 0x1f8));
    xmm3.f32[0] = (xmm3.f32[0] * xmm0.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] + xmm1.f32[0]);
    At<float>(ecx) = xmm3.f32[0];
    At<uint32_t>((eax + 0x204)) = (At<uint32_t>((eax + 0x204)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x204));
    xmm2.f32[0] = xmm0.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] - xmm1.f32[0]);
    At<uint32_t>((eax + 0x204)) = edx;
    ecx = At<uint32_t>((eax + 0x244));
    edi = At<uint32_t>((eax + 0x23c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x24)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9B0D;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9B0D:
    xmm3.f32[0] = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((eax + 0x238)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm4.f32[0]);
    At<float>(ecx) = xmm0.f32[0];
    At<uint32_t>((eax + 0x244)) = (At<uint32_t>((eax + 0x244)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x244));
    xmm3.f32[0] = (xmm3.f32[0] - xmm4.f32[0]);
    At<uint32_t>((eax + 0x244)) = edx;
    ecx = At<uint32_t>((eax + 0x214));
    edi = At<uint32_t>((eax + 0x20c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x28)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9B61;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9B61:
    xmm4.f32[0] = At<float>((eax + 0x208));
    xmm4.f32[0] = (xmm4.f32[0] * xmm0.f32[0]);
    xmm4.f32[0] = (xmm4.f32[0] + xmm2.f32[0]);
    At<float>(ecx) = xmm4.f32[0];
    At<uint32_t>((eax + 0x214)) = (At<uint32_t>((eax + 0x214)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x214));
    xmm1.f32[0] = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] - xmm2.f32[0]);
    At<uint32_t>((eax + 0x214)) = edx;
    ecx = At<uint32_t>((eax + 0x254));
    edi = At<uint32_t>((eax + 0x24c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x24)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9BB9;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9BB9:
    xmm2.f32[0] = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((eax + 0x248)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm3.f32[0]);
    At<float>(ecx) = xmm0.f32[0];
    At<uint32_t>((eax + 0x254)) = (At<uint32_t>((eax + 0x254)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x254));
    xmm2.f32[0] = (xmm2.f32[0] - xmm3.f32[0]);
    At<uint32_t>((eax + 0x254)) = edx;
    ecx = At<uint32_t>((eax + 0x224));
    edi = At<uint32_t>((eax + 0x21c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x28)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9C0D;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9C0D:
    xmm4.f32[0] = At<float>((eax + 0x218));
    xmm4.f32[0] = (xmm4.f32[0] * xmm0.f32[0]);
    xmm4.f32[0] = (xmm4.f32[0] + xmm1.f32[0]);
    At<float>(ecx) = xmm4.f32[0];
    At<uint32_t>((eax + 0x224)) = (At<uint32_t>((eax + 0x224)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x224));
    xmm3.f32[0] = xmm0.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] - xmm1.f32[0]);
    At<uint32_t>((eax + 0x224)) = edx;
    ecx = At<uint32_t>((eax + 0x264));
    edi = At<uint32_t>((eax + 0x25c));
    xmm0.f32[0] = At<float>((edi + (ecx * 4)));
    ecx = (edi + (ecx * 4));
    At<float>((StackPointer() + 0x24)) = xmm0.f32[0];
    if (!ZeroFlag()) goto L_008C9C65;
    xmm0.f32[0] = xmm5.f32[0];
    L_008C9C65:
    xmm1.f32[0] = xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] * At<float>((eax + 0x258)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    At<float>(ecx) = xmm0.f32[0];
    At<uint32_t>((eax + 0x264)) = (At<uint32_t>((eax + 0x264)) + StackFrameBase());
    ecx = At<uint32_t>((eax + 0x264));
    xmm1.f32[0] = (xmm1.f32[0] - xmm2.f32[0]);
    At<uint32_t>((eax + 0x264)) = edx;
    xmm0.f32[0] = At<float>((eax + 0x14));
    xmm2.f32[0] = At<float>((eax + 0x10));
    ecx = loc_m10;
    edi = loc_mC;
    xmm0.f32[0] = (xmm0.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] * xmm3.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    xmm2.f32[0] = At<float>((eax + 0x18));
    xmm2.f32[0] = (xmm2.f32[0] * At<float>((ecx + (esi * 1))));
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    At<float>((edi + (esi * 1))) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((eax + 0x10));
    edi = loc_m8;
    xmm0.f32[0] = (xmm0.f32[0] * xmm1.f32[0]);
    xmm1.f32[0] = At<float>((eax + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm3.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    xmm1.f32[0] = At<float>(esi);
    xmm1.f32[0] = (xmm1.f32[0] * At<float>((eax + 0x18)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    At<float>((edi + (esi * 1))) = xmm0.f32[0];
    esi = (esi + loc_m4);
    edi = Pop32();
    ebx = Pop32();
    esi = Pop32();
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCF80 branches=0 indirect=1 residual=0 this=xmm0 args=28
uint32_t worker_job_handoff(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, edx, ecx, edi, 0x8cd29b, eax, ecx, eax, edi, esi, 0x8cd120, eax, 0, edi, 0x8cd0ca, eax, 0, edx, 0x8cd082, ecx, 0x8ccfb7, eax, 0x8ccfae, edx, 0xffffffff, edi, esi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008CD580 branches=1 indirect=0 residual=0 this=ecx
uint32_t worker_reachable_008CD580(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    edx = At<uint32_t>((self + 0xc));
    if ((edx & edx) == 0) goto L_008CD590;
    At<uint32_t>((edx + 8)) = eax;
    edx = At<uint32_t>((self + 0xc));
    At<uint32_t>((eax + 0xc)) = edx;
    L_008CD590:
    At<uint32_t>((self + 0xc)) = eax;
    At<uint32_t>((eax + 8)) = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD5B0 branches=2 indirect=0 residual=0
uint32_t worker_reachable_008CD5B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    ecx = At<uint32_t>((eax + 0xc));
    edx = (edx ^ edx);
    if (ecx == 0) goto L_008CD5C0;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((ecx + 8)) = esi;
    L_008CD5C0:
    ecx = At<uint32_t>((eax + 8));
    if (ecx == edx) goto L_008CD5CD;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((ecx + 0xc)) = esi;
    L_008CD5CD:
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0xc)) = edx;
    esi = Pop32();
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD5E0 branches=1 indirect=0 residual=0 this=ecx
uint32_t worker_reachable_008CD5E0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    edx = At<uint32_t>((self + 8));
    if ((edx & edx) == 0) goto L_008CD5F0;
    At<uint32_t>((edx + 0xc)) = eax;
    edx = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 8)) = edx;
    L_008CD5F0:
    At<uint32_t>((self + 8)) = eax;
    At<uint32_t>((eax + 0xc)) = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD660 branches=3 indirect=0 residual=0
uint32_t worker_reachable_008CD660()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = (eax + 8);
    if (At<uint32_t>((eax + 8)) == 0) goto L_008CD67B;
    L_008CD670:
    eax = At<uint32_t>(ecx);
    ecx = (eax + 8);
    if (At<uint32_t>((eax + 8)) != 0) goto L_008CD670;
    L_008CD67B:
    ecx = At<uint32_t>((eax + 8));
    if ((ecx & ecx) == 0) goto L_008CD68B;
    At<uint32_t>((ecx + 0xc)) = edx;
    ecx = At<uint32_t>((eax + 8));
    At<uint32_t>((edx + 8)) = ecx;
    L_008CD68B:
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((edx + 0xc)) = eax;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD7B0 branches=2 indirect=0 residual=0
uint32_t worker_reachable_008CD7B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = (eax ^ eax);
    ecx = (edx + 0x58);
    L_008CD7B5:
    if (At<uint32_t>(ecx) == 0) goto L_008CD7C9;
    eax = (eax + 1);
    ecx = (ecx + 4);
    if (eax < 4) goto L_008CD7B5;
    eax = 0x80000001;
    eax = eax;
    ecx = ecx;
    return eax;
    L_008CD7C9:
    ecx = returnAddress;
    At<uint32_t>(((edx + (eax * 4)) + 0x58)) = ecx;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD9D0 branches=5 indirect=0 residual=1 args=2
uint32_t worker_reachable_008CD9D0(uint32_t a0, uint32_t)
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
    double fp2;
    double fp3;
    uint32_t loc_m0;
    uint32_t loc_m4;

    esi = eax;
    edi = ecx;
    eax = At<uint32_t>((edi + 0x38));
    _p = ((int64_t)(int32_t)(eax) * a0);
    eax = (uint32_t)_p;
    ecx = At<uint32_t>((edi + 0x10));
    eax = (eax + At<uint32_t>((ecx + 0x20)));
    edx = (edx ^ edx);
    ebx = ((edi + (eax * 4)) + 0xc0);
    ecx = (StackFrameBase() + 0xc);
    edx = (esi + 0xfffffffc);
    edx = (2 >> 4);
    At<uint32_t>((StackPointer() + 0x10)) = StackFrameBase();
    edx = (edx + 1);
    At<uint32_t>((StackPointer() + 0x14)) = StackFrameBase();
    eax = (ebx + 4);
    ecx = ecx;
    L_008CDA20:
    fp0 = At<float>((ecx + 0xfffffff4));
    eax = (eax + 0x10);
    At<float>((eax + 0xffffffec)) = fp0;
    ecx = (ecx + 0x10);
    edx = edx - 1;
    fp1 = At<float>(((eax + (StackFrameBase() * 1)) + 0xfffffff0));
    At<float>((eax + 0xfffffff0)) = fp1;
    fp2 = At<float>((ecx + 0xffffffec));
    At<float>((eax + 0xfffffff4)) = fp2;
    fp3 = At<float>((ecx + 0xfffffff0));
    At<float>((eax + 0xfffffff8)) = fp3;
    if (edx != 1) goto L_008CDA20;
    edx = loc_m0;
    ecx = StackFrameBase();
    ecx = (ecx - ebx);
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    ecx = esi;
    eax = (ebx + (edx * 4));
    ecx = (ecx - edx);
    ecx = ecx;
    L_008CDA60:
    edx = loc_m4;
    fp0 = At<float>((eax + (edx * 1)));
    eax = (eax + 4);
    ecx = ecx - 1;
    At<float>((eax + 0xfffffffc)) = fp0;
    if (ecx != 1) goto L_008CDA60;
    if (!ZeroFlag()) goto L_008CDAFE;
    eax = At<uint32_t>((edi + 0x38));
    ecx = At<uint32_t>((edi + 0x10));
    edx = At<uint32_t>((edi + 0x38));
    _p = ((int64_t)(int32_t)(edx) * a0);
    edx = (uint32_t)_p;
    eax = (eax + 1);
    _p = ((int64_t)(int32_t)(eax) * At<uint32_t>((ecx + 0x20)));
    eax = (uint32_t)_p;
    eax = (eax + edx);
    ecx = (ecx ^ ecx);
    edi = ((edi + (eax * 4)) + 0xc0);
    edx = StackFrameBase();
    edx = edx - edi;
    At<uint32_t>((StackPointer() + 0x1c)) = edx;
    edx = (esi + 0xfffffffc);
    edx = (2 >> 4);
    edx = (edx + 1);
    ebx = (edx * 4);
    At<uint32_t>((StackPointer() + 0x14)) = ebx;
    ebx = a0;
    ecx = (StackFrameBase() + 0xc);
    eax = (edi + 4);
    L_008CDAC1:
    fp0 = At<float>((ecx + 0xfffffff4));
    eax = (eax + 0x10);
    At<float>((eax + 0xffffffec)) = fp0;
    ecx = (ecx + 0x10);
    edx = edx - 1;
    fp1 = At<float>(((ebx + (eax * 1)) + 0xfffffff0));
    At<float>((eax + 0xfffffff0)) = fp1;
    fp2 = At<float>((ecx + 0xffffffec));
    At<float>((eax + 0xfffffff4)) = fp2;
    fp3 = At<float>((ecx + 0xfffffff0));
    At<float>((eax + 0xfffffff8)) = fp3;
    if (edx != 1) goto L_008CDAC1;
    ecx = loc_m0;
    eax = (edi + (ecx * 4));
    esi = (esi - ecx);
    L_008CDAF2:
    fp0 = At<float>((eax + (StackFrameBase() * 1)));
    eax = (eax + 4);
    esi = esi - 1;
    At<float>((eax + 0xfffffffc)) = fp0;
    if (esi != 1) goto L_008CDAF2;
    L_008CDAFE:
    edi = Pop32();
    esi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008CDB10 branches=2 indirect=0 residual=0 this=xmm0
uint32_t worker_reachable_008CDB10(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    uint32_t loc_m4;

    At<float>((esi + 0x34)) = xmm0.f32[0];
    if (xmm0.f32[0] < static_cast<float>(g_A1771C)) goto L_008CDB3E;
    xmm0.f32[0] = static_cast<float>(g_94679C);
    At<float>((esi + 0xa0)) = xmm0.f32[0];
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    At<float>((esi + 0xa4)) = xmm0.f32[0];
    eax = (eax ^ eax);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008CDB3E:
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    if (xmm1.f32[0] < xmm0.f32[0]) goto L_008CDB5A;
    At<float>((esi + 0xa0)) = xmm1.f32[0];
    At<float>((esi + 0xa4)) = xmm1.f32[0];
    eax = (eax ^ eax);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008CDB5A:
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_948708));
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17944));
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    cos_wrapper(ecx, ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (static_cast<float>(g_946780) - fp0);
    At<float>((StackPointer() + 4)) = fp0;
    fp0 = (fp0 * fp0);
    fp0 = (fp0 - static_cast<float>(g_94679C));
    At<float>(StackPointer()) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    fn_3_component_vector_arithmetic_00410120();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 - BitCastFloat(loc_m4));
    eax = (eax ^ eax);
    At<float>((esi + 0xa4)) = fp0;
    fp0 = (fp0 + static_cast<float>(g_94679C));
    At<float>((esi + 0xa0)) = fp0;
    ecx = Pop32();
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CDBB0 branches=2 indirect=0 residual=0 this=xmm0
uint32_t worker_reachable_008CDBB0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    uint32_t loc_m4;

    At<float>((esi + 0x30)) = xmm0.f32[0];
    if (xmm0.f32[0] < static_cast<float>(g_A1771C)) goto L_008CDBDE;
    xmm0.f32[0] = static_cast<float>(g_94679C);
    At<float>((esi + 0x98)) = xmm0.f32[0];
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    At<float>((esi + 0x9c)) = xmm0.f32[0];
    eax = (eax ^ eax);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008CDBDE:
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    if (xmm1.f32[0] < xmm0.f32[0]) goto L_008CDBFA;
    At<float>((esi + 0x98)) = xmm1.f32[0];
    At<float>((esi + 0x9c)) = xmm1.f32[0];
    eax = (eax ^ eax);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    L_008CDBFA:
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_948708));
    xmm0.f32[0] = (xmm0.f32[0] * static_cast<float>(g_A17944));
    At<float>(StackPointer()) = xmm0.f32[0];
    eax = eax;
    ecx = ecx;
    cos_wrapper(ecx, ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (static_cast<float>(g_946780) - fp0);
    At<float>((StackPointer() + 4)) = fp0;
    fp0 = (fp0 * fp0);
    fp0 = (fp0 - static_cast<float>(g_94679C));
    At<float>(StackPointer()) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    fn_3_component_vector_arithmetic_00410120();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 - BitCastFloat(loc_m4));
    eax = (eax ^ eax);
    At<float>((esi + 0x9c)) = fp0;
    fp0 = (fp0 + static_cast<float>(g_94679C));
    At<float>((esi + 0x98)) = fp0;
    ecx = Pop32();
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CDC50 branches=2 indirect=0 residual=1 this=xmm0
uint32_t worker_reachable_008CDC50(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    XmmReg xmm0;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    eax = At<uint32_t>((esi + 0x10));
    eax = At<uint32_t>((eax + 0x24));
    if ((CarryFlag()||ZeroFlag())) goto L_008CDC65;
    At<float>((esi + 0x2c)) = xmm0.f32[0];
    L_008CDC65:
    ft0 = fpu_top;
    At<uint32_t>(StackPointer()) = eax;
    fp0 = At<uint32_t>(StackPointer());
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(eax & eax) >= 0) goto L_008CDC75;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008CDC75:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * At<float>((esi + 0x2c)));
    st[(ft0 + 0) & 7] = fp0;
    eax = eax;
    ecx = ecx;
    ftol2(ecx);
    At<uint32_t>((esi + 0x4c)) = eax;
    eax = (eax ^ eax);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CDD40 branches=0 indirect=1 residual=0
uint32_t worker_reachable_008CDD40()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, edx, ecx);
    return eax;
}
// @lift 008CDDE0 branches=0 indirect=1 residual=0
uint32_t worker_reachable_008CDDE0()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx);
    return {};
}
// @lift 008CE150 branches=0 indirect=1 residual=0 this=xmm0
uint32_t worker_thread_entry(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9433F8, ecx, 1, 0x8ce505, eax, ebx, ebx, 0x8ce4d1, eax, ecx, ebx, 0x8ce493, ecx, eax, edx, ecx, StackFrameBase(), 0x8ce3a8, edx, eax, edx, edx, edx, 0x8ce344, g_EC38C8, edi, ecx, 0x8ce238, eax, 0x8ce22e, edx, ecx, 0x8ce21f, eax, 0x8ce215, edi, edx, ecx, 0x8ce1fd, 0x8ce1eb, edi, ebx, StackFrameBase(), 0x8ce1d4, eax, 0x8ce1cd, 0x8ce1c8, edx, 0x8ce1af, ecx, 0xffffffff, 0x8ce178, eax, 0x1000000, 0x3000000, edi, esi, StackFrameBase(), ebx, StackFrameBase());
    return eax;
}
// @lift 008D0F80 branches=0 indirect=1 residual=0 this=xmm0 args=4
uint32_t worker_sse_vector_math(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d108e, 0x8d1065, 0x8d0fb6, eax, 0x8d0fad, edx, 0xffffffff, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008D68F0 branches=0 indirect=1 residual=0
uint32_t worker_reachable_008D68F0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x8d6919, ecx, edi, esi, StackFrameBase(), ebx);
    return {};
}
// @lift 008D6A50 branches=34 indirect=0 residual=0 this=xmm0
uint32_t worker_reachable_008D6A50(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    XmmReg xmm0;
    double fp0;
    XmmReg _s;
    int64_t _p;

    esi = eax;
    eax = At<uint32_t>(esi);
    if (eax > 0x6c6f7676) goto L_008D6BA9;
    if (eax == 0x6c6f7676) goto L_008D6B7D;
    if (eax > 0x66706876) goto L_008D6B02;
    if (eax == 0x66706876) goto L_008D6AF1;
    if (eax > 0x63747076) goto L_008D6AC7;
    if (eax == 0x63747076) goto L_008D6AB6;
    if (eax == 0) goto L_008D6A9D;
    if (eax != 0x636c7076) goto L_008D6CD6;
    ecx = At<uint32_t>((esi + 0xc));
    eax = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CDD40();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6A9D:
    esi = At<uint32_t>((esi + 8));
    At<uint8_t>((esi + 0x1c)) = 1;
    if (At<uint8_t>((esi + 0x20)) == 0) goto L_008D6CD6;
    At<uint8_t>((esi + 0x20)) = 0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6AB6:
    xmm0.f32[0] = At<float>((esi + 0xc));
    esi = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CDC50(xmm0.u32[0]);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6AC7:
    if (eax == 0x656d7362) goto L_008D6AE4;
    if (eax != 0x65727076) goto L_008D6CD6;
    eax = At<uint32_t>((esi + 8));
    At<uint8_t>((eax + 0x22)) = 1;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6AE4:
    ecx = At<uint32_t>((esi + 8));
    edx = (edx & ~0xFFu) | (At<uint8_t>((esi + 0xc)) & 0xFFu);
    At<uint8_t>((ecx + 0x32)) = (edx & 0xFFu);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6AF1:
    xmm0.f32[0] = At<float>((esi + 0xc));
    esi = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CDB10(xmm0.u32[0]);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B02:
    if (eax > 0x6c657262) goto L_008D6B52;
    if (eax == 0x6c657262) goto L_008D6B47;
    if (eax == 0x66706c76) goto L_008D6B36;
    if (eax != 0x6b6e6c62) goto L_008D6CD6;
    eax = At<uint32_t>((esi + 0xc));
    if (At<uint32_t>((eax + 8)) != 0) goto L_008D6CD6;
    ecx = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD5E0(ecx);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B36:
    xmm0.f32[0] = At<float>((esi + 0xc));
    esi = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CDBB0(xmm0.u32[0]);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B47:
    eax = At<uint32_t>((esi + 8));
    At<uint8_t>((eax + 0x30)) = 1;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B52:
    if (eax == 0x6c657276) goto L_008D6B71;
    if (eax != 0x6c6f7662) goto L_008D6CD6;
    ecx = At<uint32_t>((esi + 8));
    fp0 = At<float>((esi + 0xc));
    At<float>((ecx + 0x1c)) = fp0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B71:
    eax = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CDDE0();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6B7D:
    xmm0.f32[0] = At<float>((esi + 0xc));
    esi = At<uint32_t>((esi + 8));
    At<float>((esi + 0x24)) = xmm0.f32[0];
    if (At<uint8_t>((esi + 0x1d)) != 0) goto L_008D6CD6;
    if (At<uint32_t>((esi + 0xb0)) == 0) goto L_008D6BA0;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    L_008D6BA0:
    At<float>((esi + 0x28)) = xmm0.f32[0];
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6BA9:
    if (eax > 0x76686376) goto L_008D6C5B;
    if (eax == 0x76686376) goto L_008D6C47;
    if (eax > 0x73756262) goto L_008D6C13;
    if (eax == 0x73756262) goto L_008D6BF3;
    if (eax == 0x706b6c62) goto L_008D6BE4;
    if (eax != 0x70747376) goto L_008D6CD6;
    esi = At<uint32_t>((esi + 8));
    At<uint8_t>((esi + 0x22)) = 0;
    At<uint8_t>((esi + 0x1c)) = 0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6BE4:
    eax = At<uint32_t>((esi + 0xc));
    ecx = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD580(ecx);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6BF3:
    eax = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD5B0();
    eax = At<uint32_t>((esi + 8));
    ecx = At<uint32_t>((esi + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD580(ecx);
    eax = At<uint32_t>((esi + 0xc));
    edx = At<uint32_t>((esi + 8));
    At<uint32_t>((edx + 0x20)) = eax;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6C13:
    if (eax == 0x73756276) goto L_008D6C34;
    if (eax != 0x746b6c76) goto L_008D6CD6;
    edx = At<uint32_t>((esi + 0xc));
    eax = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD660();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6C34:
    ecx = At<uint32_t>((esi + 0xc));
    edx = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD7B0();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6C47:
    eax = At<uint32_t>((esi + 8));
    fp0 = At<float>((esi + 0x10));
    edx = At<uint32_t>((esi + 0xc));
    At<float>(((eax + (edx * 4)) + 0xc0)) = fp0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6C5B:
    if (eax > 0x76736262) goto L_008D6CB2;
    if (eax == 0x76736262) goto L_008D6CA5;
    eax = eax - 0x76707362;
    if (eax == 0x76707362) goto L_008D6C8A;
    eax = eax - 0x14;
    if (eax != 0x14) goto L_008D6CD6;
    edx = At<uint32_t>((esi + 0xc));
    eax = At<uint32_t>((esi + 0x10));
    ecx = (esi + 0x14);
    ecx = At<uint32_t>((esi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    worker_reachable_008CD9D0(edx, ecx);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6C8A:
    eax = At<uint32_t>((esi + 8));
    fp0 = At<float>((esi + 0x10));
    ecx = At<uint32_t>((eax + 0x14));
    ecx = (ecx + 2);
    _p = ((int64_t)(int32_t)(ecx) * At<uint32_t>((eax + 0x18)));
    ecx = (uint32_t)_p;
    ecx = ecx + At<uint32_t>((esi + 0xc));
    At<float>(((eax + (ecx * 4)) + 0x40)) = fp0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6CA5:
    edx = At<uint32_t>((esi + 8));
    fp0 = At<float>((esi + 0x10));
    At<float>((edx + 0x24)) = fp0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6CB2:
    if (eax == 0x76786662) goto L_008D6CCD;
    if (eax != 0x78666162) goto L_008D6CD6;
    eax = At<uint32_t>((esi + 8));
    ecx = At<uint32_t>((esi + 0xc));
    At<uint32_t>((eax + 0x28)) = ecx;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008D6CCD:
    edx = At<uint32_t>((esi + 8));
    fp0 = At<float>((esi + 0x10));
    At<float>((edx + 0x2c)) = fp0;
    L_008D6CD6:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D6D40 branches=0 indirect=1 residual=0 this=ecx
uint32_t worker_reachable_008D6D40(uint32_t self)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, self, 0x8d6e80, edi, esi, ebx);
    return eax;
}
}
