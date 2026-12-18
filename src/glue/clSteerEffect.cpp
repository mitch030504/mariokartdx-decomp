// ---------------------------------------------------------------------------
// clSteerEffect.cpp - B23-glue group "clSteerEffect" (16 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clSteerEffect.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004867E0 branches=0 indirect=1 residual=0 args=2
uint32_t clSteerEffect__helper_004867E0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431E0, ecx, 0x48690f, esi, 0x486908, esi, eax, edi, edx, 0, 0x4868e9, edi, 0x4868e1, esi, 0, 0x4868d1, eax, 0x80000000, 1, 0, 3, 0x80, 0, 0x4868b8, 1, 0x27, 0x48688b, 0x486881, esi, 0x48687a, esi, eax, edi, ecx, 0, 0x486862, edi, 0x48685a, esi, 0, 0x48684a, eax, 0x80000000, 1, 0, 3, 0x80, 0, 0x486831, 1, ecx, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 004877F0 branches=3 indirect=0 residual=1
uint32_t nug_table_header_init_004877F0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;

    esi = ecx;
    edi = esi;
    ebx = (ebx ^ ebx);
    ecx = (ecx ^ ecx);
    edi = (edi - g_9B3714);
    edx = (edx & ~0xFFu) | (At<uint8_t>(((edi + (ecx * 1)) + g_9B3714)) & 0xFFu);
    if ((edx & 0xFFu) != At<uint8_t>((ecx + g_9B3714))) goto L_00487854;
    ecx = (ecx + 1);
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>(eax) = ecx;
    edx = At<uint32_t>((esi + 8));
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_00487854;
    if (ecx == ebx) goto L_0048783D;
    ecx = (esi + 0xc);
    esi = At<uint32_t>(eax);
    _p = ((int64_t)(int32_t)(esi) * 0x2c);
    esi = (uint32_t)_p;
    At<uint32_t>((eax + 4)) = ecx;
    ecx = ecx + esi;
    At<uint32_t>((eax + 8)) = ecx;
    ecx = (ecx + (edx * 8));
    At<uint32_t>((eax + 0xc)) = ecx;
    L_0048783D:
    fp0 = 0.0;
    edi = Pop32();
    At<uint32_t>((eax + 0x10)) = ebx;
    At<float>((eax + 0x18)) = fp0;
    At<uint32_t>((eax + 0x14)) = ebx;
    At<uint32_t>((eax + 0x28)) = ebx;
    At<uint32_t>((eax + 0x2c)) = ebx;
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00487854:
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
// @lift 00624830 branches=0 indirect=0 residual=0 args=1
uint32_t clSteerEffect__helper_00624830(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    double fp0;
    int ft0;
    uint32_t fpu_top;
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
    uint32_t sp_4;
    double st[8];

    fp0 = 0.0;
    eax = (StackPointer() + 8);
    At<float>((StackPointer() + 0x10)) = fp0;
    At<float>((StackPointer() + 8)) = fp0;
    At<float>((StackPointer() + 0x1c)) = fp0;
    At<float>((StackPointer() + 0x14)) = fp0;
    At<float>((StackPointer() + 0x28)) = fp0;
    At<float>((StackPointer() + 0x24)) = fp0;
    At<float>((StackPointer() + 0x20)) = fp0;
    eax = eax;
    ecx = ecx;
    msg_fff_00874A60();
    ft0 = fpu_top;
    fp0 = At<float>(esi);
    fp1 = static_cast<double>(g_A177E0);
    eax = a0;
    fp0 = (fp0 * fp1);
    eax = eax + 0x6ffc;
    At<uint32_t>((StackPointer() + 0x7c)) = eax;
    At<uint32_t>((StackPointer() + 0x80)) = 0x10;
    At<float>((StackPointer() + 0xc)) = fp0;
    fp1 = (fp1 * At<float>((esi + 4)));
    At<float>((StackPointer() + 0x18)) = fp1;
    fp2 = At<float>((esi + 8));
    fp3 = static_cast<double>(g_A17730);
    fp2 = (fp2 * fp3);
    fp4 = static_cast<double>(g_A17AC0);
    fp2 = (fp2) / (fp4);
    At<float>((StackPointer() + 0x34)) = fp2;
    fp5 = At<float>((esi + 0xc));
    At<float>((StackPointer() + 0x38)) = fp5;
    fp6 = At<float>((esi + 0x10));
    At<float>((StackPointer() + 0x50)) = fp6;
    fp7 = At<float>((esi + 0x14));
    At<float>((StackPointer() + 0x5c)) = fp7;
    fp8 = At<float>((esi + 0x18));
    At<float>((StackPointer() + 0x60)) = fp8;
    fp9 = At<float>((esi + 0x1c));
    At<float>((StackPointer() + 0x64)) = fp9;
    fp10 = At<float>((esi + 0x20));
    At<float>((StackPointer() + 0x68)) = fp10;
    fp3 = (fp3 * At<float>((esi + 0x24)));
    fp4 = (fp3) / (fp4);
    At<float>((StackPointer() + 4)) = fp4;
    fp11 = BitCastFloat(sp_4);
    st[(ft0 + 7) & 7] = fp11;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    thunk_cicos_008F1C00();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    At<float>((StackPointer() + 0x74)) = fp1;
    fp2 = At<float>((esi + 0x28));
    fp2 = (fp2 * static_cast<double>(g_A17730));
    fp2 = (fp2) / static_cast<double>(g_A17AC0);
    At<float>((StackPointer() + 4)) = fp2;
    fp3 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp3;
    eax = eax;
    ecx = ecx;
    thunk_cicos_008F1C00();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    ecx = (StackPointer() + 8);
    eax = g_EAFF00;
    At<float>((StackPointer() + 0x78)) = fp1;
    At<uint8_t>((StackPointer() + 0x70)) = 1;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    clCarActDamageInSky__update();
    fp0 = static_cast<float>(g_EAFF44);
    At<float>(g_A5C384) = fp0;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00690580 branches=4 indirect=0 residual=2 args=1
uint32_t clSteerEffect__helper_00690580(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = g_EAD0C0;
    edi = a0;
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) ^ (ecx & 0xFFu)) & 0xFFu);
    esi = g_A95970;
    if (!ZeroFlag()) goto L_006905BD;
    eax = At<uint32_t>(esi);
    if ((eax & eax) == 0) goto L_006905BD;
    ecx = At<uint32_t>((esi + 0x2c));
    edx = (edx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (edx & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clVfxManager__create_resource(ebx, eax, 1, ecx, ecx, edi, esi, ebx);
    At<uint32_t>(edi) = eax;
    ecx = (ecx & ~0xFFu) | (1 & 0xFFu);
    L_006905BD:
    if (!ZeroFlag()) goto L_006905ED;
    eax = At<uint32_t>((esi + 4));
    if ((eax & eax) == 0) goto L_006905ED;
    edx = At<uint32_t>((esi + 0x30));
    ecx = (ecx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    edx = (ecx & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clVfxManager__create_resource(ebx, eax, 1, edx, edx);
    At<uint32_t>((edi + 0x614)) = eax;
    ecx = (ecx & ~0xFFu) | (1 & 0xFFu);
    L_006905ED:
    esi = (esi + 0x34);
    edi = (edi + 4);
    eax = (eax ^ eax);
    ecx = a0;
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax + 1;
    At<uint32_t>((ecx + 0xc2c)) = eax;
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
// @lift 006CE0A0 branches=0 indirect=1 residual=0
uint32_t clSteerEffect__helper_006CE0A0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edx, 0x38, 1, 0x6ce19c, ecx, 1, 0x6ce16e, 0x6ce160, 0xa8, 0x6ce0ea, ebx, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 007479B0 branches=6 indirect=0 residual=6 args=5
uint32_t clSteerEffect__helper_007479B0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;

    esi = a0;
    edi = a4;
    eax = (eax ^ eax);
    ebx = (edi + 0xfffffff6);
    eax = 1;
    ebx = a1;
    if (ebx > 8) goto L_00747A1B;
    _jt = At<uint32_t>(((ebx * 4) + g_747A28));
    if (_jt==g_7479DF) goto L_007479DF;
    if (_jt==g_7479F4) goto L_007479F4;
    if (_jt==g_747A01) goto L_00747A01;
    if (_jt==g_747A0E) goto L_00747A0E;
    if (_jt==g_747A1B) goto L_00747A1B;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_007479DF:
    ecx = a2;
    ecx = a3;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clWaterShowerManager__helper_00747B00(esi, edx, ecx, edi, esi, ebx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_007479F4:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSteerEffect__helper_00747BB0(edx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00747A01:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSteerEffect__helper_00747C40(ecx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00747A0E:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSteerEffect__helper_00747CE0(ecx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00747A1B:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSteerEffect__helper_00747A50(ecx);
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
// @lift 00747A50 branches=3 indirect=0 residual=3 args=1
uint32_t clSteerEffect__helper_00747A50(uint32_t a0)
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
    eax = 1;
    if (ebx != 2) goto L_00747A64;
    eax = (ebx + 2);
    L_00747A64:
    eax = At<uint32_t>((esi + 4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clWaterShowerManager__trigger_scan(eax, 0xc, 3, 0x15, 5, edi, ebx, ebx);
    ecx = eax;
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x28)) = ecx;
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 4)) = edi;
    eax = 0x66666667;
    _p = ((int64_t)(int32_t)eax * edi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = ((uint32_t)((int32_t)2 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = eax + edx;
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>(edx) = eax;
    eax = At<uint32_t>((esi + 4));
    edx = At<uint32_t>((eax + 4));
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00747AAE;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00747AAE:
    if (!ZeroFlag()) goto L_00747AB9;
    At<uint32_t>((eax + 8)) = 0;
    goto L_00747AC2;
    L_00747AB9:
    edx = eax;
    At<uint32_t>((edx + 8)) = 1;
    L_00747AC2:
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0xc)) = ebx;
    edx = At<uint8_t>((ecx + 0x2ab));
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x10)) = edx;
    edx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((ecx + 0x2a8)) );
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x14)) = edx;
    ecx = At<uint8_t>((ecx + 0x2aa));
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0x18)) = ecx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 00747BB0 branches=3 indirect=0 residual=1 args=1
uint32_t clSteerEffect__helper_00747BB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>((esi + 4));
    ebx = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clWaterShowerManager__trigger_scan(ebx, 1, 3, 0x15, 5, edi, 5, ebx);
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x28)) = eax;
    edx = At<uint32_t>((esi + 4));
    ecx = At<uint32_t>((edx + 4));
    ecx = (ecx & 0x80000001);
    if ((int32_t)(ecx & 0x80000001) >= 0) goto L_00747BE4;
    ecx = (ecx - 1);
    ecx = (ecx | 0xfffffffe);
    ecx = ecx + 1;
    L_00747BE4:
    ecx = 0;
    if (!ZeroFlag()) goto L_00747BF0;
    At<uint32_t>((edx + 8)) = ecx;
    goto L_00747BF7;
    L_00747BF0:
    At<uint32_t>((edx + 8)) = 1;
    L_00747BF7:
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 4)) = edi;
    ebx = Pop32();
    if ((int32_t)ebx < (int32_t)3) goto L_00747C0F;
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0xc)) = 2;
    goto L_00747C15;
    L_00747C0F:
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0xc)) = ecx;
    L_00747C15:
    ecx = At<uint8_t>((eax + 0x2ab));
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0x10)) = ecx;
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((eax + 0x2a8)) );
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0x14)) = ecx;
    eax = At<uint8_t>((eax + 0x2aa));
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x18)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 00747C40 branches=4 indirect=0 residual=1 args=1
uint32_t clSteerEffect__helper_00747C40(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    eax = 1;
    if (ebx != 2) goto L_00747C54;
    eax = (ebx + 2);
    L_00747C54:
    eax = At<uint32_t>((esi + 4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clWaterShowerManager__trigger_scan(eax, 4, 3, 0x15, 5, edi, 5, ebx);
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x28)) = eax;
    edx = At<uint32_t>((esi + 4));
    ecx = At<uint32_t>((edx + 4));
    ecx = (ecx & 0x80000001);
    if ((int32_t)(ecx & 0x80000001) >= 0) goto L_00747C81;
    ecx = (ecx - 1);
    ecx = (ecx | 0xfffffffe);
    ecx = ecx + 1;
    L_00747C81:
    ecx = 0;
    if (!ZeroFlag()) goto L_00747C8D;
    At<uint32_t>((edx + 8)) = ecx;
    goto L_00747C94;
    L_00747C8D:
    At<uint32_t>((edx + 8)) = 1;
    L_00747C94:
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 4)) = edi;
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0xc)) = ecx;
    ebx = Pop32();
    if (ebx != 2) goto L_00747CB0;
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0xc)) = 2;
    L_00747CB0:
    edx = At<uint8_t>((eax + 0x2ab));
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x10)) = edx;
    edx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((eax + 0x2a8)) );
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x14)) = edx;
    edx = At<uint8_t>((eax + 0x2aa));
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x18)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 00747CE0 branches=4 indirect=0 residual=1 args=1
uint32_t clSteerEffect__helper_00747CE0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    eax = 1;
    if (ebx != 2) goto L_00747CF4;
    eax = (ebx + 2);
    L_00747CF4:
    eax = At<uint32_t>((esi + 4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clWaterShowerManager__trigger_scan(eax, 3, 3, 0x15, 5, edi, 5, ebx);
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x28)) = eax;
    edx = At<uint32_t>((esi + 4));
    ecx = At<uint32_t>((edx + 4));
    ecx = (ecx & 0x80000001);
    if ((int32_t)(ecx & 0x80000001) >= 0) goto L_00747D21;
    ecx = (ecx - 1);
    ecx = (ecx | 0xfffffffe);
    ecx = ecx + 1;
    L_00747D21:
    ecx = 0;
    if (!ZeroFlag()) goto L_00747D2D;
    At<uint32_t>((edx + 8)) = ecx;
    goto L_00747D34;
    L_00747D2D:
    At<uint32_t>((edx + 8)) = 1;
    L_00747D34:
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 4)) = edi;
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((edx + 0xc)) = ecx;
    ebx = Pop32();
    if (ebx != 2) goto L_00747D50;
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0xc)) = 2;
    L_00747D50:
    edx = At<uint8_t>((eax + 0x2ab));
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x10)) = edx;
    edx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>((eax + 0x2a8)) );
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((ecx + 0x14)) = edx;
    edx = At<uint8_t>((eax + 0x2aa));
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x18)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 007480E0 branches=0 indirect=1 residual=0
uint32_t clSteerEffect__vtable_init_007480E0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x748e84, 0x748e6c, edx, 0x10, 0xa, g_6A09C0, g_625D90, 0x748e3e, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748e25, g_EAB8A0, g_A10178, 0xec, ecx, 0x748e09, ebx, ebx, 0x748df8, 0xec, 0x748dbd, 0x748d68, eax, 0x748d3a, esi, 0x748d23, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748d0a, g_EAB8A0, g_A10178, 0x4c, edx, 0x748cf1, ebx, ebx, 0x748ce0, 0x4c, 0x748cc2, esi, 0x748cab, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748c92, g_EAB8A0, g_A10178, 0xf5c, ecx, 0x748c76, ebx, ebx, 0x748c65, 0xf5c, 0x748c0d, edi, 0x748bf5, ecx, ebx, 0x50, 0x748be6, 0x748bbc, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748ba3, g_EAB8A0, g_A10178, 0x64, edx, 0x748b8a, ebx, ebx, 0x748b7d, 0x64, 0x748b5f, esi, eax, 0x748b41, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748b28, g_EAB8A0, g_A10178, 0xc, edx, 0x748b0f, ebx, ebx, 0x748b02, 0xc, 0x748ac7, edx, 0x748aaa, 0x748a73, ebx, g_EAB8A0, g_A10168, 0x51000, 0x748a5a, g_EAB8A0, g_A10178, 0x24, ecx, 0x748a41, ebx, ebx, 0x748a2c, 0x24, 0x748a1e, eax, 0x748a13, 0x7489f5, esi, 0x7489de, esi, g_EAB8A0, g_A10168, 0x51000, 0x7489c5, g_EAB8A0, g_A10178, 0x8c, ecx, 0x7489a9, eax, eax, 0x748998, 0x8c, 0x748987, eax, 0x748970, 0x748961, esi, ecx, 0x7488b0, edx, 0x74887c, 0x748843, 0x748833, edx, 0x748817, ecx, 0x74880b, 0x7487fd, eax, 0x7487c0, esi, 0x7487a9, esi, g_EAB8A0, g_A10168, 0x51000, 0x748790, g_EAB8A0, g_A10178, 0x450, edx, 0x748774, eax, eax, 0x748763, 0x450, 0x748745, ecx, 0x748739, 0x74872e, 0x748721, esi, 0x7486ea, ecx, edx, 0x748686, esi, 0x748651, eax, 0x748637, 0x1c0, 0x7485fa, eax, 0x748483, 0x74845c, eax, 0x748442, 0x84, 0x748416, eax, 0x7483fc, 0xc8, 0x7483dd, 0x7483bc, 0xbc, 0x7483b2, eax, 0x748396, edi, 0x748381, 0x748373, 0x60, 0x748356, edi, 0x748341, 0x748333, 0x60, 0x74831b, edi, 0x748306, 0x7482f8, 0x60, 0x7482e0, edx, 0x7482d4, ecx, 0x7482c6, edx, 0x7482b7, eax, edx, ecx, 0x74827f, 0x748267, eax, 0x748251, 0x3c, 0x748242, eax, 0x748237, edx, 0x74821b, edx, 0x74820f, edi, ecx, eax, edx, ecx, 0x7481e2, eax, 0x7481c0, 0x7481bb, eax, 0x74817b, 0x748176, 0x748171, eax, edi, esi, ebx, eax, g_919B3B, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00748EA0 branches=1 indirect=0 residual=0
uint32_t clSteerEffect__helper_00748EA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = g_EAEE5C;
    esi = At<uint32_t>((eax + 0xe8));
    ecx = (ecx ^ ecx);
    eax = (eax ^ eax);
    edx = At<uint32_t>(((eax * 4) + g_A8F024));
    ecx = (eax + 1);
    eax = ecx;
    esi = (esi - edx);
    esi = Pop32();
    ecx = (ecx ^ ecx);
    goto L_00748EDA;
    ecx = 5;
    L_00748EDA:
    At<uint32_t>(g_EB8FB4) = ecx;
    if ((int32_t)ecx < (int32_t)6) goto L_00748EEF;
    At<uint32_t>(g_EB8FB4) = 5;
    L_00748EEF:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00749580 branches=0 indirect=1 residual=0
uint32_t clSteerEffect__helper_00749580()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x7495e5, eax, 0x7495c1, 1, 0x7495b2, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 0074BA60 branches=3 indirect=0 residual=0
uint32_t clSteerEffect__helper_0074BA60()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (g_EAEE5C == 0) goto L_0074BB6F;
    ecx = g_EB8F88;
    At<uint32_t>((eax + 0xd8)) = ecx;
    edx = g_EB8FA8;
    At<uint32_t>((eax + 0xdc)) = edx;
    ecx = g_EB8FAC;
    At<uint32_t>((eax + 0xe0)) = ecx;
    edx = g_EB8FB0;
    At<uint32_t>((eax + 0xe4)) = edx;
    ecx = g_EB8FA4;
    At<uint32_t>((eax + 0xe8)) = ecx;
    edx = static_cast<uint8_t>(g_EB8F98);
    At<uint8_t>((eax + 0xb9)) = (edx & 0xFFu);
    ecx = static_cast<uint8_t>(g_EB8FE0);
    At<uint8_t>((eax + 0xba)) = (ecx & 0xFFu);
    edx = static_cast<uint8_t>(g_EB8F9C);
    At<uint8_t>((eax + 0xbb)) = (edx & 0xFFu);
    ecx = static_cast<uint8_t>(g_EB8FDC);
    At<uint8_t>((eax + 0xbc)) = (ecx & 0xFFu);
    ecx = g_EAEEB8;
    edx = At<uint8_t>((ecx + 4));
    At<uint8_t>((eax + 0xbd)) = (edx & 0xFFu);
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    At<uint16_t>((eax + 0xbe)) = (ecx & 0xFFFFu);
    edx = static_cast<uint8_t>(g_EB8FE4);
    At<uint8_t>((eax + 0xc0)) = (edx & 0xFFu);
    ecx = static_cast<uint8_t>(g_EB8FE8);
    At<uint8_t>((eax + 0xc1)) = (ecx & 0xFFu);
    edx = static_cast<uint8_t>(g_EB8FEC);
    At<uint8_t>((eax + 0xc2)) = (edx & 0xFFu);
    ecx = (ecx ^ ecx);
    L_0074BB22:
    esi = g_EAEE5C;
    edi = At<uint32_t>((esi + 0x14));
    edx = At<uint32_t>(esi);
    goto L_0074BB36;
    edx = esi;
    L_0074BB36:
    if (At<uint8_t>((edx + (ecx * 1))) == 0) goto L_0074BB61;
    esi = At<uint32_t>(esi);
    edx = (edx & ~0xFFu) | (At<uint8_t>((esi + (ecx * 1))) & 0xFFu);
    At<uint8_t>(((eax + (ecx * 1)) + 0xa8)) = (edx & 0xFFu);
    At<uint8_t>(((ecx + (eax * 1)) + 0xa9)) = 0;
    ecx = (ecx + 1);
    if ((int32_t)ecx < (int32_t)0x10) goto L_0074BB22;
    esi = g_EAEE5C;
    L_0074BB61:
    ecx = At<uint32_t>((esi + 0x108));
    edi = Pop32();
    At<uint32_t>((eax + 0xc8)) = ecx;
    esi = Pop32();
    L_0074BB6F:
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0076AAF0 branches=0 indirect=1 residual=0 args=1
uint32_t clSteerEffect__vtable_init_0076AAF0(uint32_t)
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, esi, 0x76ab15, eax, edi, esi, StackFrameBase());
    return eax;
}
// @lift 0076B350 branches=1 indirect=0 residual=0
uint32_t clSteerEffect__helper_0076B350()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x94c, esi, ebx, ecx);
    ebx = (ebx ^ ebx);
    if (eax == ebx) goto L_0076B36F;
    esi = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clSteerEffect__reset_0076A760();
    goto L_0076B371;
    L_0076B36F:
    eax = (eax ^ eax);
    L_0076B371:
    At<uint32_t>(g_EAEF50) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    asset_carsteereffectparam_bin_0076A800();
    fp0 = 0.0;
    At<uint32_t>((edi + 4)) = 0x86;
    eax = (eax ^ eax);
    At<uint32_t>((edi + 8)) = eax;
    At<uint32_t>((edi + 0xc)) = eax;
    At<uint32_t>((edi + 0x10)) = eax;
    At<uint32_t>((edi + 0x14)) = eax;
    At<uint32_t>((edi + 0x18)) = eax;
    At<uint32_t>((edi + 0x1c)) = eax;
    At<uint32_t>((edi + 0x20)) = eax;
    At<uint32_t>((edi + 0x24)) = eax;
    At<uint32_t>((edi + 0x28)) = eax;
    At<uint32_t>((edi + 0x2c)) = eax;
    At<uint32_t>((edi + 0x30)) = eax;
    At<uint32_t>((edi + 0x34)) = eax;
    At<uint32_t>((edi + 0x38)) = eax;
    At<uint32_t>((edi + 0x3c)) = eax;
    At<uint32_t>((edi + 0x40)) = eax;
    At<uint32_t>((edi + 0x44)) = eax;
    At<uint32_t>((edi + 0x48)) = eax;
    At<uint32_t>((edi + 0x4c)) = eax;
    At<uint32_t>((edi + 0x50)) = eax;
    At<uint32_t>((edi + 0x54)) = eax;
    At<uint32_t>((edi + 0x58)) = eax;
    At<uint32_t>((edi + 0x5c)) = eax;
    At<uint32_t>((edi + 0x60)) = eax;
    At<uint32_t>((edi + 0x64)) = eax;
    At<uint32_t>((edi + 0x68)) = eax;
    At<uint32_t>((edi + 0x6c)) = eax;
    At<uint32_t>((edi + 0x70)) = eax;
    At<uint32_t>((edi + 0x74)) = eax;
    At<uint32_t>((edi + 0x78)) = eax;
    At<uint32_t>((edi + 0x7c)) = eax;
    At<uint32_t>((edi + 0x80)) = eax;
    At<uint32_t>((edi + 0x84)) = eax;
    At<uint32_t>((edi + 0x88)) = eax;
    At<uint32_t>((edi + 0x8c)) = eax;
    At<uint32_t>((edi + 0x90)) = eax;
    At<uint32_t>((edi + 0x94)) = eax;
    At<float>((edi + 0x98)) = fp0;
    eax = g_EC2A08;
    At<float>((edi + 0xa0)) = fp0;
    At<uint8_t>((edi + 0xa4)) = (ebx & 0xFFu);
    At<float>((edi + 0xb8)) = fp0;
    At<uint32_t>((edi + 0xa8)) = ebx;
    At<uint32_t>((edi + 0xac)) = ebx;
    At<uint32_t>((edi + 0xb0)) = ebx;
    At<uint32_t>((edi + 0xb4)) = ebx;
    ecx = (ecx ^ ecx);
    esi = Pop32();
    At<uint8_t>((eax + 0x13c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x138)) = 0x1e0028;
    At<uint16_t>((eax + 0x136)) = (ecx & 0xFFFFu);
    ebx = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
}
