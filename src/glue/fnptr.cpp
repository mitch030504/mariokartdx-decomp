// ---------------------------------------------------------------------------
// fnptr.cpp - B23-glue group "fnptr" (123 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/fnptr.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00410110 branches=0 indirect=0 residual=0
uint32_t fnptr_fpu_heavy_transform_geometry_00410110()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 4)) = fp0;
    At<float>(eax) = fp0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0042C950 branches=0 indirect=0 residual=0
uint32_t fnptr_cleffectprojectionshadow_vta_0042C950()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>((eax + 0x2c)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00431230 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_0062a080_00431230()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 8)) = fp0;
    At<float>((eax + 4)) = fp0;
    At<float>(eax) = fp0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0046C170 branches=0 indirect=0 residual=0
uint32_t fnptr_network_member_00463ac0_0046C170()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint8_t>((eax + 4)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0048B1A0 branches=0 indirect=1 residual=0
uint32_t fnptr_cllivesound_vtable_init_0048_0048B1A0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, eax, 0x48b1bf, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 004B8760 branches=1 indirect=0 residual=0 args=3
uint32_t fnptr_asset_bfnt_004b8ab0_004B8760(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = a2;
    if (At<uint32_t>((eax + 0x3c)) != 0) goto L_004B877F;
    ecx = a0;
    edx = a1;
    At<uint32_t>((eax + 0x30)) = ecx;
    At<uint32_t>((eax + 0x34)) = edx;
    At<uint32_t>((eax + 0x3c)) = 1;
    L_004B877F:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 004BA330 branches=1 indirect=0 residual=0
uint32_t fnptr_clmenuanimationbase_vtable_i_004BA330()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = ecx;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    operator_new(0x58, eax, edi, esi, ecx, eax, g_90A4CB, 0xffffffff);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    if ((eax & eax) == 0) goto L_004BA378;
    edi = eax;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    msg_data_004B9C80();
    goto L_004BA37A;
    L_004BA378:
    eax = (eax ^ eax);
    L_004BA37A:
    At<uint32_t>(esi) = eax;
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005D6B80 branches=3 indirect=0 residual=0 args=6
uint32_t fnptr_giant_x87_transform_005D6B80(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;

    eax = a4;
    edx = a3;
    ecx = (edx + 0x39c);
    if ((eax & eax) == 0) goto L_005D6B99;
    ecx = (edx + 0x3d4);
    L_005D6B99:
    esi = a0;
    edi = a5;
    if ((int32_t)At<uint32_t>((ecx + 4)) <= (int32_t)0) goto L_005D6C0A;
    ecx = (edx + 0x39c);
    if ((eax & eax) == 0) goto L_005D6BB7;
    ecx = (edx + 0x3d4);
    L_005D6BB7:
    edx = a1;
    eax = (5 << 4);
    eax = At<uint32_t>(((eax + (edx * 1)) + 0xfc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    default_transform_init_004BEFC0(ecx);
    fp0 = At<float>((eax + 4));
    At<float>(esi) = fp0;
    ecx = (esi + (edi * 2));
    fp1 = At<float>((eax + 8));
    At<float>((esi + 4)) = fp1;
    fp2 = At<float>((eax + 4));
    At<float>((esi + (edi * 1))) = fp2;
    fp3 = At<float>((eax + 0x10));
    fp3 = (fp3 + At<float>((eax + 8)));
    At<float>(((esi + (edi * 1)) + 4)) = fp3;
    fp4 = At<float>((eax + 0xc));
    fp4 = (fp4 + At<float>((eax + 4)));
    At<float>((esi + (edi * 2))) = fp4;
    fp5 = At<float>((eax + 0x10));
    fp5 = (fp5 + At<float>((eax + 8)));
    At<float>(((esi + (edi * 2)) + 4)) = fp5;
    fp6 = At<float>((eax + 0xc));
    fp6 = (fp6 + At<float>((eax + 4)));
    At<float>((ecx + (edi * 1))) = fp6;
    fp7 = At<float>((eax + 8));
    At<float>(((ecx + (edi * 1)) + 4)) = fp7;
    L_005D6C0A:
    fp0 = At<float>(esi);
    edx = (esi + (edi * 4));
    At<float>((esi + (edi * 4))) = fp0;
    eax = (edi + (edx * 1));
    fp1 = At<float>((esi + 4));
    At<float>(((esi + (edi * 4)) + 4)) = fp1;
    fp2 = At<float>((esi + (edi * 2)));
    At<float>(eax) = fp2;
    fp3 = At<float>(((esi + (edi * 2)) + 4));
    edi = Pop32();
    At<float>((eax + 4)) = fp3;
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
// @lift 005D6E90 branches=0 indirect=0 residual=0 args=6
uint32_t fnptr_giant_x87_transform_005D6E90(uint32_t a0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;

    eax = a0;
    ecx = a5;
    fp0 = At<float>(eax);
    At<float>((eax + (ecx * 4))) = fp0;
    edx = (eax + (ecx * 4));
    fp1 = At<float>((eax + 4));
    At<float>(((eax + (ecx * 4)) + 4)) = fp1;
    fp2 = At<float>((eax + (ecx * 2)));
    At<float>((edx + (ecx * 1))) = fp2;
    fp3 = At<float>(((eax + (ecx * 2)) + 4));
    At<float>(((edx + (ecx * 1)) + 4)) = fp3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D6EC0 branches=1 indirect=0 residual=2 args=6
uint32_t fnptr_vfx_matrix_batch_kernel_005b_005D6EC0(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    uint32_t loc_m4;
    double fp7;
    double fp8;
    uint32_t loc_m8;
    double fp9;
    double fp10;
    double fp11;
    double fp12;
    double fp13;

    ecx = a4;
    if (!ZeroFlag()) goto L_005D6ED8;
    eax = a3;
    eax = At<uint32_t>((eax + 0x300));
    goto L_005D6EE1;
    L_005D6ED8:
    edx = a3;
    eax = At<uint32_t>((edx + 0x338));
    L_005D6EE1:
    eax = At<uint32_t>(((eax * 4) + g_AA0C0C));
    edx = At<uint32_t>(eax);
    ecx = (5 << 4);
    esi = a1;
    ecx = At<uint32_t>(((ecx + (esi * 1)) + 0xcc));
    //? _r_edx = flags_dec_m(c, _r_edx, 4, 16u);
    ecx = (ecx & edx);
    edx = At<uint32_t>((eax + 0xc));
    fp0 = At<float>((edx + (ecx * 8)));
    ecx = (edx + (ecx * 8));
    At<float>((StackFrameBase() + 0x18)) = fp0;
    esi = Pop32();
    fp1 = At<float>((ecx + 4));
    ecx = a5;
    At<float>((StackFrameBase() + 0xc)) = fp1;
    fp2 = At<float>((eax + 4));
    At<float>((StackFrameBase() + 0xfffffff8)) = fp2;
    fp3 = At<float>((eax + 8));
    eax = a0;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp3;
    edx = (eax + (ecx * 2));
    fp4 = BitCastFloat(a4);
    At<float>(eax) = fp4;
    fp5 = BitCastFloat(a1);
    At<float>((eax + 4)) = fp5;
    At<float>((eax + (ecx * 1))) = fp4;
    fp6 = BitCastFloat(loc_m4);
    fp6 = (fp6 + fp5);
    At<float>((StackFrameBase() + 0x18)) = fp6;
    fp7 = BitCastFloat(a4);
    At<float>(((eax + (ecx * 1)) + 4)) = fp7;
    fp8 = BitCastFloat(loc_m8);
    fp4 = (fp4 + fp8);
    At<float>((StackFrameBase() + 0x18)) = fp4;
    fp9 = BitCastFloat(a4);
    At<float>((eax + (ecx * 2))) = fp9;
    At<float>(((eax + (ecx * 2)) + 4)) = fp7;
    At<float>((edx + (ecx * 1))) = fp9;
    At<float>(((edx + (ecx * 1)) + 4)) = fp5;
    edx = (eax + (ecx * 4));
    fp10 = At<float>(eax);
    At<float>((eax + (ecx * 4))) = fp10;
    fp11 = At<float>((eax + 4));
    At<float>(((eax + (ecx * 4)) + 4)) = fp11;
    fp12 = At<float>((eax + (ecx * 2)));
    At<float>((edx + (ecx * 1))) = fp12;
    fp13 = At<float>(((eax + (ecx * 2)) + 4));
    At<float>(((edx + (ecx * 1)) + 4)) = fp13;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005D6F80 branches=7 indirect=0 residual=4 args=6
uint32_t fnptr_vfx_matrix_batch_kernel_005b_005D6F80(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    uint32_t loc_m4;
    uint32_t loc_m8;
    double fp5;

    ecx = a4;
    edx = a1;
    eax = ecx;
    eax = (5 << 4);
    fp0 = At<float>(((eax + (edx * 1)) + 0xd4));
    At<float>((StackFrameBase() + 0x18)) = fp0;
    fp1 = At<float>(((eax + (edx * 1)) + 0xd8));
    eax = a3;
    At<float>((StackFrameBase() + 0xc)) = fp1;
    if (!ZeroFlag()) goto L_005D6FB4;
    edx = At<uint32_t>((eax + 0x300));
    goto L_005D6FBA;
    L_005D6FB4:
    edx = At<uint32_t>((eax + 0x338));
    L_005D6FBA:
    fp0 = At<float>(((edx * 8) + g_9B41B4));
    At<float>((StackFrameBase() + 0xfffffff8)) = fp0;
    if (!ZeroFlag()) goto L_005D6FD0;
    edx = At<uint32_t>((eax + 0x300));
    goto L_005D6FD6;
    L_005D6FD0:
    edx = At<uint32_t>((eax + 0x338));
    L_005D6FD6:
    fp0 = At<float>(((edx * 8) + g_9B41B8));
    edx = (eax + 0x314);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    if ((ecx & ecx) == 0) goto L_005D6FF0;
    edx = (eax + 0x34c);
    L_005D6FF0:
    if ((int32_t)At<uint32_t>((edx + 4)) <= (int32_t)0) goto L_005D7090;
    if (!ZeroFlag()) goto L_005D7005;
    eax = (eax + 0x314);
    goto L_005D700A;
    L_005D7005:
    eax = (eax + 0x34c);
    L_005D700A:
    ecx = 1;
    if (!ZeroFlag()) goto L_005D703F;
    fp0 = 0.0;
    At<uint32_t>(g_EC2AF8) = (g_EC2AF8 | ecx);
    At<float>(g_EC2B00) = fp0;
    At<uint32_t>(g_EC2AFC) = ecx;
    At<float>(g_EC2B04) = fp0;
    fp1 = 1.0;
    At<float>(g_EC2B08) = fp1;
    At<float>(g_EC2B0C) = fp1;
    L_005D703F:
    if ((int32_t)At<uint32_t>((eax + 4)) <= (int32_t)0) goto L_005D704A;
    edx = At<uint32_t>((eax + 8));
    goto L_005D704F;
    L_005D704A:
    edx = g_EC2AFC;
    L_005D704F:
    eax = a0;
    fp0 = BitCastFloat(a4);
    ecx = a5;
    At<float>(eax) = fp0;
    fp1 = BitCastFloat(a1);
    At<float>((eax + 4)) = fp1;
    esi = (eax + (ecx * 2));
    At<float>((eax + (ecx * 1))) = fp0;
    fp2 = At<float>((edx + 0x10));
    fp2 = (fp2 + fp1);
    At<float>(((eax + (ecx * 1)) + 4)) = fp2;
    fp3 = fp0;
    fp3 = (fp3 + At<float>((edx + 0xc)));
    At<float>((eax + (ecx * 2))) = fp3;
    fp4 = At<float>((edx + 0x10));
    fp4 = (fp4 + fp1);
    At<float>(((eax + (ecx * 2)) + 4)) = fp4;
    fp0 = (fp0 + At<float>((edx + 0xc)));
    At<float>((esi + (ecx * 1))) = fp0;
    At<float>(((esi + (ecx * 1)) + 4)) = fp1;
    esi = Pop32();
    goto L_005D70D5;
    L_005D7090:
    eax = a0;
    fp0 = BitCastFloat(a4);
    ecx = a5;
    At<float>(eax) = fp0;
    fp1 = BitCastFloat(a1);
    edx = (eax + (ecx * 2));
    At<float>((eax + 4)) = fp1;
    At<float>((eax + (ecx * 1))) = fp0;
    fp2 = BitCastFloat(loc_m4);
    fp2 = (fp2 + fp1);
    At<float>((StackFrameBase() + 8)) = fp2;
    fp3 = BitCastFloat(a0);
    At<float>(((eax + (ecx * 1)) + 4)) = fp3;
    fp4 = BitCastFloat(loc_m8);
    fp0 = (fp0 + fp4);
    At<float>((StackFrameBase() + 8)) = fp0;
    fp5 = BitCastFloat(a0);
    At<float>((eax + (ecx * 2))) = fp5;
    At<float>(((eax + (ecx * 2)) + 4)) = fp3;
    At<float>((edx + (ecx * 1))) = fp5;
    At<float>(((edx + (ecx * 1)) + 4)) = fp1;
    L_005D70D5:
    fp0 = At<float>(eax);
    edx = (eax + (ecx * 4));
    At<float>((eax + (ecx * 4))) = fp0;
    fp1 = At<float>((eax + 4));
    At<float>(((eax + (ecx * 4)) + 4)) = fp1;
    fp2 = At<float>((eax + (ecx * 2)));
    At<float>((edx + (ecx * 1))) = fp2;
    fp3 = At<float>(((eax + (ecx * 2)) + 4));
    At<float>(((edx + (ecx * 1)) + 4)) = fp3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005D7100 branches=3 indirect=0 residual=0 args=6
uint32_t fnptr_vfx_matrix_batch_kernel_005b_005D7100(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;

    eax = a4;
    edx = a3;
    ecx = (edx + 0x314);
    if ((eax & eax) == 0) goto L_005D7119;
    ecx = (edx + 0x34c);
    L_005D7119:
    esi = a0;
    edi = a5;
    if ((int32_t)At<uint32_t>((ecx + 4)) <= (int32_t)0) goto L_005D718A;
    ecx = (edx + 0x314);
    if ((eax & eax) == 0) goto L_005D7137;
    ecx = (edx + 0x34c);
    L_005D7137:
    edx = a1;
    eax = (5 << 4);
    eax = At<uint32_t>(((eax + (edx * 1)) + 0xcc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    default_transform_init_004BEFC0(ecx);
    fp0 = At<float>((eax + 4));
    At<float>(esi) = fp0;
    ecx = (esi + (edi * 2));
    fp1 = At<float>((eax + 8));
    At<float>((esi + 4)) = fp1;
    fp2 = At<float>((eax + 4));
    At<float>((esi + (edi * 1))) = fp2;
    fp3 = At<float>((eax + 0x10));
    fp3 = (fp3 + At<float>((eax + 8)));
    At<float>(((esi + (edi * 1)) + 4)) = fp3;
    fp4 = At<float>((eax + 0xc));
    fp4 = (fp4 + At<float>((eax + 4)));
    At<float>((esi + (edi * 2))) = fp4;
    fp5 = At<float>((eax + 0x10));
    fp5 = (fp5 + At<float>((eax + 8)));
    At<float>(((esi + (edi * 2)) + 4)) = fp5;
    fp6 = At<float>((eax + 0xc));
    fp6 = (fp6 + At<float>((eax + 4)));
    At<float>((ecx + (edi * 1))) = fp6;
    fp7 = At<float>((eax + 8));
    At<float>(((ecx + (edi * 1)) + 4)) = fp7;
    L_005D718A:
    fp0 = At<float>(esi);
    edx = (esi + (edi * 4));
    At<float>((esi + (edi * 4))) = fp0;
    eax = (edi + (edx * 1));
    fp1 = At<float>((esi + 4));
    At<float>(((esi + (edi * 4)) + 4)) = fp1;
    fp2 = At<float>((esi + (edi * 2)));
    At<float>(eax) = fp2;
    fp3 = At<float>(((esi + (edi * 2)) + 4));
    edi = Pop32();
    At<float>((eax + 4)) = fp3;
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
// @lift 005D9E40 branches=1 indirect=0 residual=2 args=7
uint32_t fnptr_vfx_ribbon_emitter_update_005D9E40(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    uint32_t loc_m4;
    double fp6;
    double fp7;
    uint32_t loc_m8;

    ecx = a4;
    if (!ZeroFlag()) goto L_005D9E58;
    eax = a3;
    eax = At<uint32_t>((eax + 0x328));
    goto L_005D9E61;
    L_005D9E58:
    edx = a3;
    eax = At<uint32_t>((edx + 0x360));
    L_005D9E61:
    eax = At<uint32_t>(((eax * 4) + g_AA0C0C));
    edx = At<uint32_t>(eax);
    ecx = (5 << 4);
    esi = a1;
    ecx = At<uint32_t>(((ecx + (esi * 1)) + 0xdc));
    //? _r_edx = flags_dec_m(c, _r_edx, 4, 16u);
    ecx = (ecx & edx);
    edx = At<uint32_t>((eax + 0xc));
    fp0 = At<float>((edx + (ecx * 8)));
    ecx = (edx + (ecx * 8));
    At<float>((StackFrameBase() + 0x18)) = fp0;
    esi = Pop32();
    fp1 = At<float>((ecx + 4));
    ecx = a6;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = At<float>((eax + 4));
    At<float>((StackFrameBase() + 0xfffffff8)) = fp2;
    fp3 = At<float>((eax + 8));
    eax = a0;
    At<float>((StackFrameBase() + 0xc)) = fp3;
    fp4 = BitCastFloat(a4);
    At<float>(eax) = fp4;
    fp5 = BitCastFloat(a1);
    fp5 = (fp5 * BitCastFloat(a5));
    fp5 = (fp5 + BitCastFloat(loc_m4));
    At<float>((StackFrameBase() + 0x18)) = fp5;
    fp6 = BitCastFloat(a4);
    At<float>((eax + 4)) = fp6;
    fp7 = BitCastFloat(loc_m8);
    fp4 = (fp4 + fp7);
    At<float>((eax + (ecx * 1))) = fp4;
    At<float>(((eax + (ecx * 1)) + 4)) = fp6;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005D9ED0 branches=1 indirect=0 residual=1 args=7
uint32_t fnptr_vfx_ribbon_emitter_update_005D9ED0(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    uint32_t loc_m4;

    ecx = a4;
    edx = a1;
    eax = ecx;
    eax = (5 << 4);
    fp0 = At<float>(((eax + (edx * 1)) + 0xe4));
    At<float>((StackFrameBase() + 0x18)) = fp0;
    fp1 = At<float>(((eax + (edx * 1)) + 0xe8));
    At<float>((StackFrameBase() + 0xc)) = fp1;
    if (!ZeroFlag()) goto L_005D9F02;
    eax = a3;
    eax = At<uint32_t>((eax + 0x328));
    goto L_005D9F0B;
    L_005D9F02:
    ecx = a3;
    eax = At<uint32_t>((ecx + 0x360));
    L_005D9F0B:
    fp0 = At<float>(((eax * 8) + g_9B41B4));
    eax = a0;
    ecx = a6;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(a4);
    At<float>(eax) = fp1;
    fp2 = BitCastFloat(a1);
    fp2 = (fp2 + BitCastFloat(a5));
    At<float>((StackFrameBase() + 0x18)) = fp2;
    fp3 = BitCastFloat(a4);
    At<float>((eax + 4)) = fp3;
    fp4 = BitCastFloat(loc_m4);
    fp1 = (fp1 + fp4);
    At<float>((eax + (ecx * 1))) = fp1;
    At<float>(((eax + (ecx * 1)) + 4)) = fp3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D9F50 branches=1 indirect=0 residual=1 args=7
uint32_t fnptr_vfx_ribbon_emitter_update_005D9F50(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;

    eax = a4;
    ecx = a3;
    if (!ZeroFlag()) goto L_005D9F65;
    ecx = ecx + 0x33c;
    goto L_005D9F6B;
    L_005D9F65:
    ecx = ecx + 0x374;
    L_005D9F6B:
    edx = a1;
    eax = (5 << 4);
    eax = At<uint32_t>(((eax + (edx * 1)) + 0xdc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    default_transform_init_004BEFC0(ecx);
    fp0 = At<float>((eax + 4));
    ecx = a0;
    edx = a6;
    At<float>(ecx) = fp0;
    fp1 = BitCastFloat(a5);
    fp2 = fp1;
    fp2 = (fp2 * At<float>((eax + 0x10)));
    fp2 = (fp2 + At<float>((eax + 8)));
    At<float>((ecx + 4)) = fp2;
    fp3 = At<float>((eax + 0xc));
    fp3 = (fp3 + At<float>((eax + 4)));
    At<float>((ecx + (edx * 1))) = fp3;
    fp1 = (fp1 * At<float>((eax + 0x10)));
    fp1 = (fp1 + At<float>((eax + 8)));
    At<float>(((ecx + (edx * 1)) + 4)) = fp1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D9FB0 branches=0 indirect=0 residual=0 args=7
uint32_t fnptr_vfx_ribbon_emitter_update_005D9FB0(uint32_t a0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;

    eax = a0;
    fp0 = 0.0;
    ecx = a6;
    At<float>(eax) = fp0;
    fp1 = BitCastFloat(a5);
    fp1 = (fp1 + static_cast<double>(g_A176A0));
    At<float>((StackFrameBase() + 8)) = fp1;
    fp2 = BitCastFloat(a0);
    At<float>((eax + 4)) = fp2;
    fp3 = 1.0;
    At<float>((eax + (ecx * 1))) = fp3;
    At<float>(((eax + (ecx * 1)) + 4)) = fp2;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00601350 branches=1 indirect=0 residual=0 args=3
uint32_t fnptr_cltaskbase_member_00601550_00601350(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;

    eax = a2;
    if ((eax & eax) == 0) goto L_0060135D;
    At<uint8_t>(eax) = 0;
    L_0060135D:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0060B270 branches=2 indirect=0 residual=1
uint32_t fnptr_cltaskbase_vtable_init_0060a_0060B270()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC3834;
    if ((eax & eax) == 0) goto L_0060B289;
    if (At<uint32_t>((eax + 4)) == 0) goto L_0060B289;
    ecx = At<uint32_t>((eax + 4));
    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x10));
    L_0060B289:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 0060B460 branches=1 indirect=0 residual=0
uint32_t fnptr_static_init_0091d4e0_0060B460()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (g_EB8FE0 == 0) goto L_0060B475;
    At<uint32_t>(g_EB8FE0) = 0;
    L_0060B475:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0060B480 branches=0 indirect=1 residual=0 args=1
uint32_t fnptr_static_init_0091d4e0_0060B480(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x60b4bd, 0x60b4af, 0x60b490, esi, StackFrameBase());
    return {};
}
// @lift 0060B500 branches=0 indirect=1 residual=0 args=1
uint32_t fnptr_static_init_0091d4e0_0060B500(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x60b510, esi, StackFrameBase());
    return {};
}
// @lift 0060F310 branches=11 indirect=0 residual=1
uint32_t fnptr_game_demo_asset_bin_load_0060F310()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    esi = ecx;
    if (At<uint8_t>((esi + 0x29)) == 0) goto L_0060F3A1;
    edi = (edi ^ edi);
    if (At<uint32_t>((esi + 0x255c)) == edi) goto L_0060F3A0;
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((esi + 0xc78ec)) & 0xFFu);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_0060F352;
    if (!ZeroFlag()) goto L_0060F349;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    goto L_0060F352;
    L_0060F349:
    eax = (esi + 0xc7884);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_0060F352:
    if ((int32_t)At<uint32_t>((esi + 0x2558)) <= (int32_t)edi) goto L_0060F39F;
    ebx = ebx;
    L_0060F360:
    edx = At<uint32_t>((esi + 0x255c));
    eax = (edx + (edi * 4));
    if (At<uint32_t>((edx + (edi * 4))) == 0) goto L_0060F396;
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_0060F37D;
    edx = loc_m4;
    if (At<uint8_t>(((edi + (edx * 1)) + 4)) == 0) goto L_0060F396;
    L_0060F37D:
    eax = At<uint32_t>(eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    HitPlane__helper_00847E60(ebx, edi, esi, ecx);
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((esi + 0xc78ec)) & 0xFFu);
    ebx = (ebx + 1);
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_0060F396;
    eax = loc_m4;
    if (ebx == At<uint32_t>(eax)) goto L_0060F39F;
    L_0060F396:
    edi = (edi + 1);
    if ((int32_t)edi < (int32_t)At<uint32_t>((esi + 0x2558))) goto L_0060F360;
    L_0060F39F:
    ebx = Pop32();
    L_0060F3A0:
    edi = Pop32();
    L_0060F3A1:
    esi = Pop32();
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
// @lift 0060F3B0 branches=11 indirect=0 residual=0
uint32_t fnptr_game_demo_asset_bin_load_0060F3B0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = ecx;
    if (At<uint8_t>((ebx + 0x29)) == 0) goto L_0060F44C;
    if (At<uint8_t>((ebx + 0xc78ee)) == 0) goto L_0060F44C;
    eax = g_EAD0B0;
    ecx = eax;
    eax = At<uint32_t>((eax + 0x4468));
    edx = 0x10;
    if ((eax & eax) == 0) goto L_0060F3E6;
    At<uint32_t>((eax + 0x111fc)) = edx;
    L_0060F3E6:
    eax = At<uint32_t>((ecx + 0x447c));
    if ((eax & eax) == 0) goto L_0060F3F6;
    At<uint32_t>((eax + 0x10814)) = edx;
    L_0060F3F6:
    esi = (esi ^ esi);
    if ((int32_t)At<uint32_t>((ebx + 0x2558)) <= (int32_t)esi) goto L_0060F44B;
    L_0060F402:
    eax = At<uint32_t>((ebx + 0x2560));
    ecx = (eax + (esi * 4));
    if (At<uint32_t>((eax + (esi * 4))) == 0) goto L_0060F441;
    if (At<uint8_t>((ebx + 0xc78ec)) == 0) goto L_0060F438;
    if (At<uint32_t>((ebx + 0xc7880)) == 0) goto L_0060F438;
    eax = (ebx + 0xc7884);
    if ((eax & eax) == 0) goto L_0060F438;
    if (At<uint8_t>(((eax + (esi * 1)) + 4)) == 0) goto L_0060F441;
    L_0060F438:
    eax = At<uint32_t>(ecx);
    edi = (edi ^ edi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    sprite_draw_batch_mode0_00847D70(edi, esi, ebx);
    L_0060F441:
    esi = (esi + 1);
    if ((int32_t)esi < (int32_t)At<uint32_t>((ebx + 0x2558))) goto L_0060F402;
    edi = Pop32();
    L_0060F44B:
    esi = Pop32();
    L_0060F44C:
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
// @lift 006120A0 branches=3 indirect=0 residual=0 this=ecx
uint32_t fnptr_cltaskbase_member_00611ba0_006120A0(uint32_t self)
{
    if (At<uint8_t>((self + 0x44)) == 0) goto L_006120B9;
    if (At<uint32_t>((self + 0x38)) != 2) goto L_006120B9;
    self = At<uint32_t>((self + 0x4c));
    if ((self & self) == 0) goto L_006120B9;
    self = self;
    game_demo_task_helper_00613590(self);
    L_006120B9:
    self = self;
    return {};
    return {};
    return {};
}
// @lift 006123A0 branches=1 indirect=0 residual=0
uint32_t fnptr_clgamedemocar_vtable_init_00_006123A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    double fp0;

    fp0 = 0.0;
    esi = ecx;
    At<float>((esi + 0x44)) = fp0;
    At<float>((esi + 0x40)) = fp0;
    At<float>((esi + 0x3c)) = fp0;
    At<float>((esi + 0x38)) = fp0;
    At<float>((esi + 0x34)) = fp0;
    At<float>((esi + 0x30)) = fp0;
    At<float>((esi + 0x2c)) = fp0;
    At<float>((esi + 0x28)) = fp0;
    At<float>((esi + 0x24)) = fp0;
    At<float>((esi + 0x20)) = fp0;
    At<float>((esi + 0x1c)) = fp0;
    At<float>((esi + 0x18)) = fp0;
    At<float>((esi + 0x14)) = fp0;
    At<float>((esi + 0x10)) = fp0;
    At<float>((esi + 0xc)) = fp0;
    At<float>((esi + 8)) = fp0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    operator_new(0x14, esi);
    ecx = (ecx ^ ecx);
    if (eax == ecx) goto L_006123F7;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint8_t>((eax + 0x10)) = (ecx & 0xFFu);
    At<uint32_t>((esi + 0x48)) = eax;
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    L_006123F7:
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x48)) = eax;
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00613EF0 branches=0 indirect=0 residual=0
uint32_t fnptr_cltaskbase_vtable_init_00613_00613EF0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0064ED00 branches=3 indirect=0 residual=2 args=2
uint32_t fnptr_clmakecarbase_0064ee00_0064ED00(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    uint32_t loc_mAC;
    uint8_t loc_m7C;
    int ft0;
    uint32_t fpu_top;
    uint32_t loc_m9C;
    double st[8];
    double fp2;
    uint32_t loc_mA4;
    uint32_t loc_m4;

    (void)fp2; // written only
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    esi = a0;
    edi = a1;
    eax = esi;
    At<uint32_t>((StackFrameBase() + 0xffffff5c)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_0061CE60(edi, esi, ebx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(esi, 0, 0x94);
    ecx = g_EAEDF4;
    eax = (StackFrameBase() + 0xffffff50);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    single_call_00837AF0_0065E0F0();
    fp0 = At<float>((eax + 4));
    fp0 = (fp0 * static_cast<double>(g_A177E0));
    ebx = g_EAEF40;
    ecx = (ecx ^ ecx);
    fp0 = (fp0 + static_cast<double>(g_A17C60));
    At<uint32_t>(g_EAEF40) = 2;
    At<float>((StackFrameBase() + 0xffffff54)) = fp0;
    fp1 = BitCastFloat(loc_mAC);
    At<float>(StackPointer()) = fp1;
    edi = (StackFrameBase() + 0xffffff60);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clCarActItemKiller__hit_test(edi, ecx);
    if (static_cast<uint8_t>(loc_m7C) == 0) goto L_0064EDE5;
    ft0 = fpu_top;
    fp0 = BitCastFloat(loc_m9C);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_0064EDE3;
    ft0 = fpu_top;
    fp2 = st[(ft0 + 0) & 7];
    eax = loc_mA4;
    fp0 = At<float>((eax + 4));
    fp0 = (fp0 + BitCastFloat(loc_mAC));
    At<float>((StackFrameBase() + 0xffffff5c)) = fp0;
    fp1 = BitCastFloat(loc_mA4);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    eax = esi;
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_0064EDE7;
    edx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mem_copy_006383A0();
    fp0 = 0.0;
    At<float>((esi + 0x18)) = fp0;
    fp1 = static_cast<float>(g_992668);
    At<float>((esi + 0x1c)) = fp1;
    At<float>((esi + 0x20)) = fp0;
    goto L_0064EDE5;
    L_0064EDE3:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_0064EDE5:
    eax = esi;
    L_0064EDE7:
    ecx = loc_m4;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(g_EAEF40) = ebx;
    ecx = (ecx ^ StackFrameBase());
    ebx = Pop32();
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
// @lift 00660220 branches=0 indirect=0 residual=0
uint32_t fnptr_clcaractitemkiller_vslot6_00_00660220()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 00677290 branches=0 indirect=0 residual=0
uint32_t fnptr_cldrawdriverobj_vtable_init__00677290()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;

    fp0 = 1.0;
    eax = ecx;
    At<float>((eax + 0x14)) = fp0;
    ecx = (ecx ^ ecx);
    fp1 = 0.0;
    At<uint32_t>(eax) = ecx;
    At<float>((eax + 0x18)) = fp1;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint16_t>((eax + 8)) = (ecx & 0xFFFFu);
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint8_t>((eax + 0x10)) = (ecx & 0xFFu);
    At<float>((eax + 0x24)) = fp1;
    At<float>((eax + 0x20)) = fp1;
    At<float>((eax + 0x1c)) = fp1;
    At<float>((eax + 0x28)) = fp0;
    At<float>((eax + 0x2c)) = fp0;
    At<float>((eax + 0x30)) = fp0;
    At<uint32_t>((eax + 0x34)) = ecx;
    At<uint32_t>((eax + 0x38)) = ecx;
    At<uint32_t>((eax + 0x3c)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00681200 branches=0 indirect=0 residual=0
uint32_t fnptr_cldrawkartobj_vtable_init_00_00681200()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m4;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 0x14)) = fp0;
    At<float>((eax + 0x10)) = fp0;
    At<float>((eax + 0xc)) = fp0;
    At<float>(eax) = fp0;
    At<uint32_t>((eax + 4)) = 0xffffffff;
    At<float>((eax + 8)) = fp0;
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    ecx = loc_mC;
    At<float>((StackFrameBase() + 0xfffffff8)) = fp0;
    edx = loc_m8;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = loc_m4;
    At<uint32_t>((eax + 0x10)) = edx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = 0x21;
    At<uint32_t>((eax + 0x1c)) = 5;
    At<uint8_t>((eax + 0x20)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0068A3F0 branches=6 indirect=0 residual=0 args=1
uint32_t race__helper_0068A3F0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = a0;
    eax = At<uint32_t>((eax + 0x890));
    if ((eax & eax) == 0) goto L_0068A4E5;
    eax = At<uint32_t>((eax + 8));
    ebx = (ebx & ~0xFFu) | (1 & 0xFFu);
    if ((eax & eax) == 0) goto L_0068A42C;
    At<uint8_t>((eax + 0x21c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x220)) = esi;
    At<uint32_t>((eax + 0x224)) = edi;
    At<uint32_t>((eax + 0x228)) = edx;
    At<uint32_t>((eax + 0x22c)) = ecx;
    L_0068A42C:
    eax = a0;
    eax = At<uint32_t>((eax + 0x890));
    eax = At<uint32_t>((eax + 0x14));
    if ((eax & eax) == 0) goto L_0068A45A;
    At<uint8_t>((eax + 0x21c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x220)) = esi;
    At<uint32_t>((eax + 0x224)) = edi;
    At<uint32_t>((eax + 0x228)) = edx;
    At<uint32_t>((eax + 0x22c)) = ecx;
    L_0068A45A:
    eax = a0;
    eax = At<uint32_t>((eax + 0x890));
    eax = At<uint32_t>((eax + 0x20));
    if ((eax & eax) == 0) goto L_0068A488;
    At<uint8_t>((eax + 0x21c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x220)) = esi;
    At<uint32_t>((eax + 0x224)) = edi;
    At<uint32_t>((eax + 0x228)) = edx;
    At<uint32_t>((eax + 0x22c)) = ecx;
    L_0068A488:
    eax = a0;
    eax = At<uint32_t>((eax + 0x890));
    eax = At<uint32_t>((eax + 0x2c));
    if ((eax & eax) == 0) goto L_0068A4B6;
    At<uint8_t>((eax + 0x21c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x220)) = esi;
    At<uint32_t>((eax + 0x224)) = edi;
    At<uint32_t>((eax + 0x228)) = edx;
    At<uint32_t>((eax + 0x22c)) = ecx;
    L_0068A4B6:
    eax = a0;
    eax = At<uint32_t>((eax + 0x890));
    eax = At<uint32_t>((eax + 0x38));
    if ((eax & eax) == 0) goto L_0068A4E4;
    At<uint8_t>((eax + 0x21c)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x220)) = esi;
    At<uint32_t>((eax + 0x224)) = edi;
    At<uint32_t>((eax + 0x228)) = edx;
    At<uint32_t>((eax + 0x22c)) = ecx;
    L_0068A4E4:
    ebx = Pop32();
    L_0068A4E5:
    eax = eax;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 006A09C0 branches=0 indirect=0 residual=0
uint32_t fnptr_clsteereffect_vtable_init_00_006A09C0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = 0x5b8d7f;
    At<uint16_t>((eax + 0xc)) = (ecx & 0xFFFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 006AA340 branches=3 indirect=0 residual=0 this=ecx
uint32_t fnptr_cltaskbase_vtable_init_006a3_006AA340(uint32_t self)
{
    if (At<uint8_t>((self + 0x44)) == 0) goto L_006AA35C;
    if (At<uint8_t>((self + 0x46)) == 0) goto L_006AA35C;
    self = At<uint32_t>((self + 0xdf0));
    if ((self & self) == 0) goto L_006AA35C;
    self = self;
    clTaskBase__helper_006AD360(self);
    L_006AA35C:
    self = self;
    return {};
    return {};
    return {};
}
// @lift 006BFF70 branches=3 indirect=0 residual=0
uint32_t fnptr_cltaskbase_vtable_init_006bf_006BFF70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    int64_t _p;
    uint32_t sp_35C;

    eax = g_A57ABC;
    eax = (eax ^ StackPointer());
    At<uint32_t>((StackPointer() + 0x354)) = eax;
    edi = ecx;
    ecx = (StackPointer() + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clAppCameraBase__ctor(edi, esi);
    eax = (StackPointer() + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clGameDemoTask_C19__update();
    fp0 = At<float>((edi + 0x58));
    ecx = At<uint32_t>((edi + 0x44));
    fp0 = (fp0 * static_cast<double>(g_A17908));
    eax = At<uint32_t>((edi + 0x40));
    edx = At<uint32_t>((edi + 0x48));
    At<uint32_t>((StackPointer() + 0xc)) = ecx;
    At<float>((StackPointer() + 0x2c)) = fp0;
    ecx = At<uint32_t>((edi + 0x50));
    At<uint32_t>((StackPointer() + 8)) = eax;
    eax = At<uint32_t>((edi + 0x4c));
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    edx = At<uint32_t>((edi + 0x54));
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    ecx = (StackPointer() + 8);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    At<uint32_t>((StackPointer() + 0x1c)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    camera_build_projection_2d();
    eax = g_EAF4B0;
    edx = At<uint32_t>((eax + 0xeec));
    _p = ((int64_t)(int32_t)(edx) * 0x1a8);
    edx = (uint32_t)_p;
    edx = edx + eax;
    eax = (StackPointer() + 0x1b0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    mem_copy_00413270();
    ecx = g_EAF4B0;
    eax = At<uint32_t>((ecx + 0xeec));
    _p = ((int64_t)(int32_t)(eax) * 0x1a8);
    eax = (uint32_t)_p;
    eax = eax + ecx;
    edx = (StackPointer() + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    camera_effect_state_copy();
    eax = g_EAF4B0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clAppCameraManager__update(eax);
    esi = (edi + 0x5c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    task_schedule_00410280(6);
    esi = (edi + 0xc4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    task_schedule_00410280(7);
    esi = At<uint32_t>((edi + 0x1c));
    if ((esi & esi) == 0) goto L_006C0056;
    if (At<uint8_t>((edi + 0x28)) == 0) goto L_006C0056;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    shape__helper_007D4800();
    L_006C0056:
    edi = At<uint32_t>((edi + 0x30));
    if ((edi & edi) == 0) goto L_006C006D;
    eax = (edi + 0x74);
    edx = (StackPointer() + 8);
    At<uint8_t>((edi + 0x70)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    camera_effect_state_copy();
    L_006C006D:
    ecx = g_EAF4B0;
    eax = At<uint32_t>((ecx + 0xeec));
    _p = ((int64_t)(int32_t)(eax) * 0x1a8);
    eax = (uint32_t)_p;
    eax = eax + ecx;
    edx = (StackPointer() + 0x1b0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    camera_effect_state_copy();
    ecx = g_EAF4B0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clAppCameraManager__update(ecx);
    ecx = sp_35C;
    edi = Pop32();
    esi = Pop32();
    ecx = (ecx ^ StackPointer());
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006C00B0 branches=5 indirect=0 residual=0
uint32_t fnptr_cltaskbase_vtable_init_006bf_006C00B0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t sp_28;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackPointer());
    eax = (StackPointer() + 0x28);
    WriteFsDword(0, eax);
    edi = ecx;
    eax = (StackPointer() + 0x14);
    ecx = (edi + 0x20);
    At<uint32_t>((StackPointer() + 0x18)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clBackGroundLoadTask__helper_006C13E0(eax, eax, edi, esi, ebx, eax, g_910998, 0xffffffff);
    if (At<uint32_t>(eax) == 0) goto L_006C0102;
    if (At<uint8_t>((edi + 0x28)) == 0) goto L_006C0102;
    ebx = (ebx & ~0xFFu) | (1 & 0xFFu);
    goto L_006C0104;
    L_006C0102:
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ (ebx & 0xFFu)) & 0xFFu);
    L_006C0104:
    ecx = (StackPointer() + 0x14);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    refcount_release_object();
    if (((ebx & 0xFFu) & (ebx & 0xFFu)) == 0) goto L_006C0145;
    ecx = (StackPointer() + 0x1c);
    ecx = (edi + 0x20);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clBackGroundLoadTask__helper_006C13E0(ecx);
    At<uint32_t>((StackPointer() + 0x30)) = 0;
    eax = At<uint32_t>(eax);
    eax = At<uint32_t>((eax + 8));
    if ((eax & eax) == 0) goto L_006C0134;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clFrameRival__sync_animation();
    L_006C0134:
    ecx = (StackPointer() + 0x1c);
    At<uint32_t>((StackPointer() + 0x30)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    refcount_release_object();
    L_006C0145:
    ecx = At<uint32_t>((edi + 0x2c));
    if ((ecx & ecx) == 0) goto L_006C0151;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hud_sprite_draw_quad_00405E70();
    L_006C0151:
    ecx = sp_28;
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
// @lift 006C1E70 branches=5 indirect=0 residual=0
uint32_t fnptr_cltaskbase_vtable_init_006c1_006C1E70()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t sp_28;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackPointer());
    eax = (StackPointer() + 0x28);
    WriteFsDword(0, eax);
    edi = ecx;
    eax = (StackPointer() + 0x14);
    ecx = (edi + 0x28);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clBackGroundLoadTask__helper_006C13E0(eax, eax, edi, esi, ebx, eax, g_910998, 0xffffffff);
    ecx = (StackPointer() + 0x14);
    ebx = (ebx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    refcount_release_object();
    if (((ebx & 0xFFu) & (ebx & 0xFFu)) == 0) goto L_006C1EF2;
    ecx = (StackPointer() + 0x1c);
    ecx = (edi + 0x28);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clBackGroundLoadTask__helper_006C13E0(ecx);
    At<uint32_t>((StackPointer() + 0x30)) = 0;
    eax = At<uint32_t>(eax);
    eax = At<uint32_t>((eax + 8));
    if ((eax & eax) == 0) goto L_006C1EE1;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clFrameRival__sync_animation();
    L_006C1EE1:
    ecx = (StackPointer() + 0x1c);
    At<uint32_t>((StackPointer() + 0x30)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    refcount_release_object();
    L_006C1EF2:
    eax = At<uint32_t>((edi + 0x24));
    if ((eax & eax) == 0) goto L_006C1F0E;
    if (At<uint8_t>((edi + 0x31)) == 0) goto L_006C1F0E;
    eax = At<uint32_t>((eax + 0x3c));
    eax = At<uint32_t>((eax + 8));
    if ((eax & eax) == 0) goto L_006C1F0E;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clFrameRival__sync_animation();
    L_006C1F0E:
    ecx = sp_28;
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
// @lift 006D10B0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembananatrain_vtable_ini_006D10B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    uint32_t loc_mC;
    double fp1;
    uint32_t loc_m8;
    uint32_t loc_m4;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 0x10)) = fp0;
    At<float>((eax + 0xc)) = fp0;
    At<float>((eax + 8)) = fp0;
    At<float>((eax + 0x1c)) = fp0;
    At<float>((eax + 0x18)) = fp0;
    At<float>((eax + 0x14)) = fp0;
    At<float>((eax + 0x28)) = fp0;
    At<float>((eax + 0x24)) = fp0;
    At<float>((eax + 0x20)) = fp0;
    At<uint32_t>(eax) = 0;
    At<uint32_t>((eax + 4)) = 0;
    At<float>((eax + 0x10)) = fp0;
    At<float>((eax + 0xc)) = fp0;
    At<float>((eax + 8)) = fp0;
    At<float>((eax + 0x1c)) = fp0;
    At<float>((eax + 0x18)) = fp0;
    At<float>((eax + 0x14)) = fp0;
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    ecx = loc_mC;
    fp1 = 1.0;
    At<uint32_t>((eax + 0x20)) = ecx;
    At<float>((StackFrameBase() + 0xfffffff8)) = fp1;
    edx = loc_m8;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    At<uint32_t>((eax + 0x24)) = edx;
    ecx = loc_m4;
    At<uint32_t>((eax + 0x28)) = ecx;
    At<float>((eax + 0x2c)) = fp0;
    At<float>((eax + 0x30)) = fp1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006DAB00 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006da1b0_006DAB00()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAB10 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006da1b0_006DAB10()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAB30 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d3ff0_006DAB30()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAB50 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d3ff0_006DAB50()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAB60 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d8860_006DAB60()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAB90 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006da1b0_006DAB90()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DABA0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006da1b0_006DABA0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DABB0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemfireball_state_update_006DABB0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DABC0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d3ff0_006DABC0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DABE0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d3ff0_006DABE0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAC00 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembikkuribox_vslot44_009_006DAC00()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DAC20 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembananatrain_effect_spa_006DAC20()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DED40 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d6f10_006DED40()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DED50 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemfireball_state_update_006DED50()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DED60 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemdajaremic_vslot98_009e_006DED60()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DED80 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d8860_006DED80()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DEDA0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemdajaremic_vslot98_009e_006DEDA0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DEDC0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006d8860_006DEDC0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006DF660 branches=0 indirect=1 residual=0 args=1
uint32_t fnptr_clitemdossun_vslot102_009e23_006DF660(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0x6df70b, 3, 1, 1, ecx, StackFrameBase());
    return {};
}
// @lift 006DF780 branches=3 indirect=0 residual=2 args=1
uint32_t fnptr_clitemdossun_vslot102_009e23_006DF780(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double fp2;
    double st[8];

    (void)fp2; // written only
    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    esi = ecx;
    fp0 = (fp0 * At<float>((esi + 0x210)));
    fp0 = (fp0 + At<float>((esi + 0x20c)));
    At<float>((StackFrameBase() + 8)) = fp0;
    fp1 = BitCastFloat(a0);
    At<float>((esi + 0x20c)) = fp1;
    fp2 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    if (ParityFlag()) goto L_006DF7E5;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_006DF7E7;
    ecx = 4;
    eax = esi;
    At<uint32_t>((esi + 0x200)) = ecx;
    eax = eax;
    ecx = ecx;
    esi = esi;
    clItemDossun__helper_006DF940(esi);
    esi = At<uint32_t>((esi + 0xe4));
    if ((esi & esi) == 0) goto L_006DF7E7;
    At<uint16_t>((esi + 0x156)) += 1;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    L_006DF7E5:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_006DF7E7:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006E7D90 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemkouratoge_vslot101_009_006E7D90()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006E7DB0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemkouratoge_vslot101_009_006E7DB0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006E7DC0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemkouratoge_vslot101_009_006E7DC0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006EE9D0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006e52f0_006EE9D0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006EE9E0 branches=0 indirect=0 residual=0
uint32_t fnptr_table_dispatch_006e52f0_006EE9E0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006EE9F0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemkouratoge_vslot101_009_006EE9F0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006F0060 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemteresa_vslot116_009ead_006F0060()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006F0080 branches=0 indirect=0 residual=0
uint32_t fnptr_clitemteresa_vslot116_009ead_006F0080()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006F27F0 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembananatrain_effect_spa_006F27F0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006F2820 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembananatrain_effect_spa_006F2820()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006F2830 branches=0 indirect=0 residual=0
uint32_t fnptr_clitembananatrain_effect_spa_006F2830()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 00727DA0 branches=1 indirect=0 residual=0
uint32_t fnptr_cldrawcarobj_vtable_init_007_00727DA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c4)) == 0) goto L_00727E53;
    ecx = g_A9F364;
    edx = g_A9F368;
    eax = StackPointer();
    At<uint32_t>(eax) = ecx;
    ecx = g_A9F36C;
    At<uint32_t>((eax + 4)) = edx;
    edx = g_A9F370;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = edx;
    eax = g_EAF4A8;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    draw_quad_4v(eax, 0, 0x2bc, 0x550, 0x64, 1, edi, esi);
    edi = (esi + 0x9c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clFrameRival__helper_0072D950();
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clFrameRival__helper_0072D8D0();
    ecx = g_A9F364;
    edx = g_A9F368;
    eax = StackPointer();
    At<uint32_t>(eax) = ecx;
    ecx = g_A9F36C;
    At<uint32_t>((eax + 4)) = edx;
    edx = g_A9F370;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = edx;
    eax = g_EAF4A8;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    draw_quad_4v(eax, 0, 0x2bc, 0x550, 0x64, 1);
    L_00727E53:
    edi = Pop32();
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
// @lift 00727E60 branches=0 indirect=1 residual=0
uint32_t fnptr_cldrawcarobj_vtable_init_007_00727E60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x728121, eax, 0x728116, 0x7280df, 2, 0x7280d4, 1, 0x7280c5, eax, 0x72809f, eax, 0x728081, edi, esi, eax, ecx, 0x728042, 0x72802f, 0x728010, eax, 0x728005, 0x727fe8, 0x727f42, 0x727f39, 0x727ef2, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00728480 branches=0 indirect=1 residual=0
uint32_t fnptr_cldrawcarobj_vtable_init_007_00728480()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x728723, ecx, 0x728717, 0x7286e0, 2, 0x7286d5, 1, 0x7286c6, eax, 0x7286a0, eax, 0x728682, edi, esi, ecx, ecx, 0x728643, 0x728630, 0x728611, ecx, 0x728605, 0x7285e8, 0x728542, 0x728539, 0x728528, 0x728514, 0x7284e7, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 0072E290 branches=0 indirect=0 residual=0
uint32_t fnptr_clmapobj_fceventaliengroupa__0072E290()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;
    double fp2;

    fp0 = 0.0;
    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 0x18)) = 0xf;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint8_t>((eax + 4)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x20)) = ecx;
    At<float>((eax + 0x2c)) = fp0;
    At<float>((eax + 0x28)) = fp0;
    At<float>((eax + 0x24)) = fp0;
    At<uint32_t>((eax + 0x3c)) = ecx;
    fp1 = static_cast<float>(g_946780);
    At<uint8_t>((eax + 0x40)) = (ecx & 0xFFu);
    At<float>((eax + 0x30)) = fp1;
    At<uint8_t>((eax + 0x48)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x4c)) = ecx;
    At<float>((eax + 0x34)) = fp0;
    fp2 = 1.0;
    At<float>((eax + 0x38)) = fp2;
    At<float>((eax + 0x44)) = fp0;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007418F0 branches=7 indirect=0 residual=7 args=3
uint32_t fnptr_asset_tk_l_n_godray_bin_0074_007418F0(uint32_t a0, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    int ft0;
    uint32_t fpu_top;
    double st[8];

    eax = g_EAEF40;
    if (!ZeroFlag()) goto L_007419A8;
    ecx = 1;
    if (!ZeroFlag()) goto L_00741943;
    fp0 = static_cast<float>(g_A17828);
    At<uint32_t>(g_EC5128) = (g_EC5128 | ecx);
    At<float>(g_EC3848) = fp0;
    fp1 = static_cast<float>(g_A17824);
    At<float>(g_EC384C) = fp1;
    fp2 = static_cast<float>(g_996E80);
    At<float>(g_EC3850) = fp2;
    fp3 = static_cast<float>(g_A17820);
    At<float>(g_EC3854) = fp3;
    L_00741943:
    ft0 = fpu_top;
    fp0 = static_cast<float>(g_EC3848);
    fp1 = BitCastFloat(a0);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_007419A4;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = static_cast<float>(g_EC3850);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_007419A6;
    ft0 = fpu_top;
    fp0 = static_cast<float>(g_EC384C);
    fp1 = BitCastFloat(a2);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_007419A4;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = static_cast<float>(g_EC3854);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_007419A6;
    fp0 = static_cast<float>(g_990F6C);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_0074199D;
    eax = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    L_0074199D:
    eax = 2;
    eax = eax;
    ecx = ecx;
    return eax;
    L_007419A4:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_007419A6:
    eax = (eax ^ eax);
    L_007419A8:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007419B0 branches=4 indirect=0 residual=2 args=2
uint32_t fnptr_asset_tk_l_n_godray_bin_0074_007419B0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;

    (void)fp0; // written only
    eax = a0;
    if ((eax & eax) == 0) goto L_007419D2;
    if (eax != 1) goto L_007419D6;
    eax = a1;
    fp0 = static_cast<float>(g_990F6C);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_007419ED;
    L_007419D2:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_007419D6:
    ecx = a1;
    fp0 = At<float>((ecx + 0x24));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_007419ED;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_007419ED:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00741A00 branches=0 indirect=0 residual=0
uint32_t fnptr_asset_tk_l_n_godray_bin_0074_00741A00()
{
    uint32_t eax;

    eax = g_EAEF40;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00741A10 branches=4 indirect=0 residual=2 args=2
uint32_t fnptr_asset_tk_l_n_godray_bin_0074_00741A10(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;

    (void)fp0; // written only
    eax = a0;
    if ((eax & eax) == 0) goto L_00741A32;
    if (eax != 1) goto L_00741A36;
    eax = a1;
    fp0 = static_cast<float>(g_990F6C);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_00741A4D;
    L_00741A32:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_00741A36:
    ecx = a1;
    fp0 = At<float>((ecx + 0x14));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_00741A4D;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_00741A4D:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0076DF60 branches=0 indirect=1 residual=0
uint32_t fnptr_game_demo_asset_bin_load_0076DF60()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edi, 0x76df79, esi);
    return eax;
}
// @lift 0077FA30 branches=0 indirect=0 residual=0
uint32_t fnptr_static_init_00936270_0077FA30()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x2c)) = ecx;
    edx = 0xf;
    At<uint32_t>((eax + 0x30)) = edx;
    At<uint8_t>((eax + 0x1c)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x4c)) = edx;
    At<uint32_t>((eax + 0x48)) = ecx;
    At<uint8_t>((eax + 0x38)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x68)) = edx;
    At<uint32_t>((eax + 0x64)) = ecx;
    At<uint8_t>((eax + 0x54)) = (ecx & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0078CF10 branches=3 indirect=0 residual=0 this=ecx
uint32_t fnptr_cltaskbase_vtable_init_0078c_0078CF10(uint32_t self)
{
    uint32_t eax;

    if (At<uint32_t>((self + 0x3c)) == 4) goto L_0078CF30;
    eax = At<uint32_t>(g_sceneManager);
    if (At<uint8_t>((eax + 0x88)) != 0) goto L_0078CF30;
    eax = At<uint32_t>((self + 0x48));
    if ((eax & eax) == 0) goto L_0078CF30;
    eax = eax;
    clFrameRival__sync_animation();
    L_0078CF30:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007B69F0 branches=0 indirect=0 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007b6_007B69F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 0x98));
    edx = At<uint32_t>((eax + 0x10));
    ecx = ecx + 0x98;
    return eax;
}
// @lift 007C6D20 branches=0 indirect=0 residual=0
uint32_t fnptr_bad_alloc_vtable_init_007c6d_007C6D20()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;
    double fp2;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 0x18)) = fp0;
    ecx = (ecx | 0xffffffff);
    At<float>((eax + 0x14)) = fp0;
    At<float>((eax + 0x10)) = fp0;
    At<float>((eax + 0x24)) = fp0;
    At<float>((eax + 0x20)) = fp0;
    At<float>((eax + 0x1c)) = fp0;
    At<uint32_t>(eax) = 7;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<float>((eax + 0x18)) = fp0;
    At<float>((eax + 0x14)) = fp0;
    At<float>((eax + 0x10)) = fp0;
    At<float>((eax + 0x24)) = fp0;
    At<float>((eax + 0x20)) = fp0;
    At<float>((eax + 0x1c)) = fp0;
    At<uint32_t>((eax + 0x2c)) = 0;
    fp1 = 1.0;
    At<uint8_t>((eax + 0x34)) = 1;
    At<float>((eax + 0x28)) = fp1;
    fp2 = static_cast<float>(g_992668);
    At<float>((eax + 0x30)) = fp2;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007CE100 branches=2 indirect=0 residual=1
uint32_t fnptr_cltaskbase_vtable_init_007cd_007CE100()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 0x38));
    if ((eax & eax) == 0) goto L_007CE11D;
    if (At<uint8_t>((eax + 0x8a6)) != 0) goto L_007CE11D;
    ecx = (eax + 0x604);
    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x10));
    L_007CE11D:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 007CE120 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007cd_007CE120()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 007CE660 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007ce_007CE660()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7ce6f3, 0x7ce6df, edi, 0x7ce6ce, edi, 0x7ce6ba, edi, edi, 0x7ce69b, 0x7ce681, esi);
    return {};
}
// @lift 007CE710 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007ce_007CE710()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7ce7a3, 0x7ce78f, edi, 0x7ce77e, edi, 0x7ce76a, edi, edi, 0x7ce74b, 0x7ce731, esi);
    return {};
}
// @lift 007CFD40 branches=0 indirect=1 residual=0 this=ecx
uint32_t fnptr_cltaskbase_vtable_init_007ce_007CFD40(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 1);
    return {};
}
// @lift 007CFD60 branches=0 indirect=1 residual=0 this=ecx
uint32_t fnptr_cltaskbase_vtable_init_007ce_007CFD60(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 2);
    return {};
}
// @lift 007D1230 branches=0 indirect=1 residual=0 this=ecx
uint32_t fnptr_cltaskbase_vtable_init_007ce_007D1230(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 0);
    return {};
}
// @lift 007D1EF0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007d1_007D1EF0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7d1f86, 0x7d1f72, edi, 0x7d1f61, edi, 0x7d1f4d, edi, edi, 0x7d1f2b, 0x7d1f11, esi);
    return {};
}
// @lift 007D1FB0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007d1_007D1FB0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7d2046, 0x7d2032, edi, 0x7d2021, edi, 0x7d200d, edi, edi, 0x7d1feb, 0x7d1fd1, esi);
    return {};
}
// @lift 007E9400 branches=1 indirect=0 residual=1
uint32_t fnptr_menu_alloc_007E9400()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    if (At<uint8_t>((ecx + 0x30)) == 0) goto L_007E940D;
    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x50));
    L_007E940D:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 007E9410 branches=0 indirect=0 residual=0
uint32_t fnptr_menu_alloc_007E9410()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x4c));
    return eax;
}
// @lift 007E9420 branches=0 indirect=0 residual=0
uint32_t fnptr_menu_alloc_007E9420()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x58));
    return eax;
}
// @lift 007E9430 branches=0 indirect=0 residual=0
uint32_t fnptr_menu_alloc_007E9430()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x54));
    return eax;
}
// @lift 007EC300 branches=0 indirect=0 residual=0
uint32_t fnptr_clnamcamselectscene_vtable_i_007EC300()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;

    fp0 = 0.0;
    eax = ecx;
    At<float>((eax + 8)) = fp0;
    ecx = (ecx ^ ecx);
    At<float>((eax + 4)) = fp0;
    At<float>(eax) = fp0;
    At<uint32_t>((eax + 0x28)) = 0xf;
    At<uint32_t>((eax + 0x24)) = ecx;
    At<uint8_t>((eax + 0x14)) = (ecx & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008002A0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007fa_008002A0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x800351, 0x80030a, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 00800370 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007fa_00800370()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008003E0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007fa_008003E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, 0x80045e, esi, ecx, StackFrameBase());
    return eax;
}
// @lift 008004E0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007fa_008004E0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 00800570 branches=2 indirect=0 residual=1
uint32_t fnptr_cltaskbase_vtable_init_007fa_00800570()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    if (static_cast<uint8_t>(g_EAD0D0) != 1) goto L_0080058A;
    eax = At<uint32_t>(g_sceneManager);
    edx = At<uint32_t>((eax + 0x14));
    if (At<uint32_t>((edx + 0x10a0)) == 0x24) goto L_0080059B;
    L_0080058A:
    eax = At<uint32_t>((ecx + 0xd94));
    edx = At<uint32_t>((eax + 0x10));
    ecx = ecx + 0xd94;
    L_0080059B:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 008005A0 branches=0 indirect=1 residual=0
uint32_t fnptr_cltaskbase_vtable_init_007fa_008005A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8006a2, ecx, 0x800696, 0x800679, 0, 0x800654, eax, 0x800649, 0x80062d, 0x8005ff, 0x8005f7, edi, esi, StackFrameBase());
    return eax;
}
// @lift 008006C0 branches=3 indirect=0 residual=1
uint32_t fnptr_cltaskbase_vtable_init_007fa_008006C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 0x64));
    if ((eax & eax) == 0) goto L_008006E2;
    if (eax == 4) goto L_008006E2;
    if (eax == 3) goto L_008006E2;
    eax = At<uint32_t>((ecx + 0xe28));
    edx = At<uint32_t>((eax + 0x10));
    ecx = ecx + 0xe28;
    L_008006E2:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 00802040 branches=1 indirect=0 residual=1
uint32_t fnptr_cltaskbase_vtable_init_00801_00802040()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC3834;
    if (At<uint32_t>((eax + 4)) == 0) goto L_00802055;
    ecx = At<uint32_t>((eax + 4));
    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x10));
    L_00802055:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 00820E60 branches=0 indirect=0 residual=0
uint32_t fnptr_cltaskbase_member_008207d0_00820E60()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    edx = g_EC29C4;
    esi = ecx;
    eax = At<uint32_t>((esi + 0x20));
    eax = At<uint32_t>(eax);
    ecx = At<uint32_t>((eax + 4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    sprite_flush_instanced(eax, edx, 0, ecx, esi);
    eax = At<uint32_t>((esi + 0x20));
    eax = At<uint32_t>(eax);
    At<uint32_t>((eax + 4)) = 0;
    At<uint32_t>((eax + 8)) = 0;
    At<uint8_t>((eax + 0x29)) = 1;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0082DC00 branches=3 indirect=0 residual=0
uint32_t fnptr_cltestmodemenutop_dtor_delet_0082DC00()
{
    uint32_t eax;
    uint32_t edi;

    edi = edi;
    operator_new(0xc0);
    if ((eax & eax) == 0) goto L_0082DC2C;
    edi = edi;
    clTestModeMenuLicense__vtable_init_0081E180();
    if ((eax & eax) == 0) goto L_0082DC2C;
    edi = g_EAD0C8;
    if ((edi & edi) == 0) goto L_0082DC2B;
    edi = edi;
    clTestMenuMode__destroy(eax, edi);
    L_0082DC2B:
    edi = Pop32();
    L_0082DC2C:
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0084E130 branches=0 indirect=0 residual=0
uint32_t fnptr_clinputmanager_enumerate_dev_0084E130()
{
    uint32_t eax;

    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00852D40 branches=0 indirect=0 residual=0
uint32_t fnptr_stpimpl_vtable_init_008529d0_00852D40()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    edi = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edi;
    eax = (eax ^ eax);
    ecx = 0xf;
    At<uint32_t>((edi + 0x14)) = ecx;
    At<uint32_t>((edi + 0x10)) = eax;
    At<uint8_t>(edi) = (eax & 0xFFu);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    At<uint32_t>((edi + 0x30)) = ecx;
    At<uint32_t>((edi + 0x2c)) = eax;
    At<uint8_t>((edi + 0x1c)) = (eax & 0xFFu);
    esi = (edi + 0x40);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    clFileSaveSystem__vtable_init_008504D0(eax, edi, esi, ecx, eax, g_8FBC6E, 0xffffffff);
    eax = (edi + 0x140);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    mutex__vtable_init_0084BCC0();
    eax = edi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00853B20 branches=0 indirect=1 residual=0 args=3
uint32_t fnptr_serialcontrolerwindows_vslot_00853B20(uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943140, ecx, eax, esi, StackFrameBase());
    return eax;
}
// @lift 0085E2D0 branches=1 indirect=0 residual=0 args=2
uint32_t fnptr_cldataprocesser_vtable_init__0085E2D0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    if (static_cast<uint8_t>(a1) == 0) goto L_0085E2F1;
    esi = a0;
    At<uint32_t>((esi + 0x62c)) = 1;
    eax = eax;
    ecx = ecx;
    esi = esi;
    clSkinMeshTest__member_00864110(esi);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    L_0085E2F1:
    ecx = a0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    msg_kp_water_0085E550(1);
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0086AEA0 branches=7 indirect=0 residual=2 args=2
uint32_t fnptr_effect_member_00869e30_0086AEA0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = a0;
    ecx = a1;
    edx = At<uint32_t>(eax);
    esi = At<uint32_t>(ecx);
    if ((CarryFlag()||ZeroFlag())) goto L_0086AEBA;
    L_0086AEB2:
    eax = 1;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_0086AEBA:
    if (edx >= esi) goto L_0086AEC2;
    L_0086AEBC:
    eax = (eax | 0xffffffff);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_0086AEC2:
    edx = At<uint32_t>((eax + 4));
    esi = At<uint32_t>((ecx + 4));
    if (edx > esi) goto L_0086AEB2;
    if (edx < esi) goto L_0086AEBC;
    edx = At<uint32_t>((eax + 0xc));
    esi = At<uint32_t>((ecx + 0xc));
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_0086AEB2;
    if ((int32_t)edx < (int32_t)esi) goto L_0086AEBC;
    eax = At<uint32_t>((eax + 8));
    ecx = At<uint32_t>((ecx + 8));
    if (eax > ecx) goto L_0086AEB2;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008835D0 branches=0 indirect=0 residual=0
uint32_t fnptr_sprite_anime_drawer_release_008835D0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x1c)) = ecx;
    At<uint32_t>((eax + 0x20)) = ecx;
    At<uint32_t>((eax + 0x24)) = ecx;
    ecx = (ecx | 0xffffffff);
    At<uint32_t>((eax + 0x28)) = ecx;
    At<uint32_t>((eax + 0x2c)) = ecx;
    At<uint32_t>((eax + 0x30)) = ecx;
    At<uint8_t>((eax + 0x34)) = 2;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00885C60 branches=0 indirect=1 residual=0 args=1
uint32_t fnptr_d3d10_resource_member_00885b_00885C60(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, StackFrameBase());
    return eax;
}
// @lift 00889C90 branches=0 indirect=1 residual=0
uint32_t fnptr_namcamdatamanager_vtable_ini_00889C90()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 1, esi);
    return {};
}
// @lift 00892D20 branches=0 indirect=0 residual=0
uint32_t fnptr_fontlocal_vslot20_00a14704_00892D20()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>(eax) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CE050 branches=0 indirect=1 residual=0
uint32_t fnptr_xaudio2_mastering_voice_008CE050()
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_94367C, 0x8ce061, esi, eax, esi);
    return eax;
}
// @lift 008DA010 branches=0 indirect=0 residual=0 args=1
uint32_t fnptr_table_dispatch_008da650_008DA010(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t returnAddress;

    eax = a0;
    ecx = returnAddress;
    At<uint32_t>((eax + 0x58)) = ecx;
    At<uint32_t>((eax + 0x54)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAC20 branches=2 indirect=0 residual=1
uint32_t fnptr_table_dispatch_008eb010_008EAC20()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((StackPointer() + 4));
    if ((ecx & ecx) == 0) goto L_008EAC3E;
    eax = At<uint32_t>((ecx + 0x138));
    if ((eax & eax) == 0) goto L_008EAC3E;
    ecx = At<uint32_t>((ecx + 0x13c));
    At<uint32_t>((StackPointer() + 4)) = ecx;
    L_008EAC3E:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 008EBCA0 branches=2 indirect=0 residual=1
uint32_t fnptr_table_dispatch_008ebde0_008EBCA0()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((StackPointer() + 4));
    if ((ecx & ecx) == 0) goto L_008EBCB8;
    eax = At<uint32_t>((ecx + 0x78));
    if ((eax & eax) == 0) goto L_008EBCB8;
    ecx = At<uint32_t>((ecx + 0x7c));
    At<uint32_t>((StackPointer() + 4)) = ecx;
    L_008EBCB8:
    //? c->esp += 4;
    return eax;
    return eax;
}
// @lift 00942300 branches=0 indirect=1 residual=0
uint32_t fnptr_static_init_0092e960_00942300()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 1);
    return {};
}
// @lift 00942330 branches=0 indirect=1 residual=0
uint32_t fnptr_static_init_0092ec10_00942330()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 1);
    return {};
}
// @lift 00942600 branches=0 indirect=1 residual=0
uint32_t fnptr_clattractgamedemoloader_vslo_00942600()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ebx, 0x94265f, g_942600, eax, ebx, eax, g_919E4E, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00942D50 branches=1 indirect=0 residual=1
uint32_t fnptr_logwindowsdebugger_vslot4_00_00942D50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    eax = 1;
    if (!ZeroFlag()) goto L_00942D96;
    At<uint32_t>(g_EC5100) = (g_EC5100 | eax);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    DebuggerWindows__vtable_init_00866DF0(eax, eax, g_919DEE, 0xffffffff);
    At<uint8_t>(g_EC50FC) = (eax & 0xFFu);
    L_00942D96:
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00942E30 branches=0 indirect=1 residual=0
uint32_t fnptr_spriteanimedrawobjectprocess_00942E30()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 1);
    return {};
}
}
