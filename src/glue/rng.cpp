// ---------------------------------------------------------------------------
// rng.cpp - B23-glue group "rng" (6 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/rng.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005D30B0 branches=11 indirect=0 residual=8 args=2
uint32_t rng_interval_advance_005D30B0(uint32_t a0, uint32_t a1)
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
    uint32_t loc_m4;
    double st[8];
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a1;
    if (!ZeroFlag()) goto L_005D30E9;
    eax = a0;
    if (At<uint32_t>((eax + 0x80)) != 0) goto L_005D30DE;
    if (At<uint8_t>((eax + 0x94)) != 0) goto L_005D30DE;
    ecx = At<uint32_t>((esi + 4));
    if ((SignFlag()==OverflowFlag())) goto L_005D30E9;
    L_005D30DE:
    eax = At<uint32_t>((esi + 0xc));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005D30F2;
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 16u);
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D30E9:
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D30F2:
    ft0 = fpu_top;
    fp0 = At<float>((edx + 0x18));
    fp0 = (fp0 * At<float>((esi + 0x10)));
    fp0 = (fp0 + At<float>(esi));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    At<float>(esi) = fp1;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2(ebx, ecx);
    ecx = a0;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    if (!ZeroFlag()) goto L_005D3129;
    eax = At<uint32_t>((esi + 8));
    eax = (eax - At<uint32_t>((esi + 4)));
    edx = ebx;
    edx = edx - eax;
    if ((int32_t)(edx - eax) < 0) goto L_005D3129;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_005D3129:
    if ((int32_t)ebx < (int32_t)1) goto L_005D30E9;
    fp0 = At<float>(esi);
    At<uint32_t>((esi + 4)) = (At<uint32_t>((esi + 4)) + ebx);
    fp0 = (fp0 - At<uint32_t>((StackFrameBase() + 0xfffffffc)));
    edx = a1;
    eax = At<uint32_t>((esi + 4));
    At<float>(esi) = fp0;
    if (At<uint8_t>((edx + 0x100)) != 1) goto L_005D31A6;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((ecx + 0x8c));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if (!ZeroFlag()) goto L_005D3165;
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA200();
    At<uint32_t>((esi + 0xc)) = eax;
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3165:
    At<uint32_t>((esi + 0xc)) = 0;
    if (At<uint8_t>((edi + 0x10)) == 0) goto L_005D31BB;
    ecx = At<uint32_t>(edi);
    edx = At<uint32_t>((edi + 8));
    eax = ecx;
    eax = (0xb << 4);
    eax = (eax ^ ecx);
    ecx = At<uint32_t>((edi + 4));
    At<uint32_t>((edi + 4)) = edx;
    At<uint32_t>(edi) = ecx;
    ecx = At<uint32_t>((edi + 0xc));
    edx = ecx;
    edx = (0xb >> 4);
    edx = (edx ^ eax);
    edx = (8 >> 4);
    edx = (edx ^ ecx);
    edx = (edx ^ eax);
    eax = ebx;
    At<uint32_t>((edi + 8)) = ecx;
    At<uint32_t>((edi + 0xc)) = edx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D31A6:
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA200();
    ft0 = fpu_top;
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    fp0 = At<uint32_t>((StackFrameBase() + 8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2();
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D31BB:
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D3410 branches=11 indirect=0 residual=8 args=2
uint32_t rng_interval_advance_b_005D3410(uint32_t a0, uint32_t a1)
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
    uint32_t loc_m4;
    double st[8];
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a1;
    if (!ZeroFlag()) goto L_005D3449;
    eax = a0;
    if (At<uint32_t>((eax + 0x98)) != 0) goto L_005D343E;
    if (At<uint8_t>((eax + 0xac)) != 0) goto L_005D343E;
    ecx = At<uint32_t>((esi + 4));
    if ((SignFlag()==OverflowFlag())) goto L_005D3449;
    L_005D343E:
    eax = At<uint32_t>((esi + 0xc));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005D3452;
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 16u);
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D3449:
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3452:
    ft0 = fpu_top;
    fp0 = At<float>((edx + 0x18));
    fp0 = (fp0 * At<float>((esi + 0x10)));
    fp0 = (fp0 + At<float>(esi));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    At<float>(esi) = fp1;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2(ebx, ecx);
    ecx = a0;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    if (!ZeroFlag()) goto L_005D3489;
    eax = At<uint32_t>((esi + 8));
    eax = (eax - At<uint32_t>((esi + 4)));
    edx = ebx;
    edx = edx - eax;
    if ((int32_t)(edx - eax) < 0) goto L_005D3489;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_005D3489:
    if ((int32_t)ebx < (int32_t)1) goto L_005D3449;
    fp0 = At<float>(esi);
    At<uint32_t>((esi + 4)) = (At<uint32_t>((esi + 4)) + ebx);
    fp0 = (fp0 - At<uint32_t>((StackFrameBase() + 0xfffffffc)));
    edx = a1;
    eax = At<uint32_t>((esi + 4));
    At<float>(esi) = fp0;
    if (At<uint8_t>((edx + 0x100)) != 1) goto L_005D3506;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((ecx + 0xa4));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if (!ZeroFlag()) goto L_005D34C5;
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA260();
    At<uint32_t>((esi + 0xc)) = eax;
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D34C5:
    At<uint32_t>((esi + 0xc)) = 0;
    if (At<uint8_t>((edi + 0x10)) == 0) goto L_005D351B;
    ecx = At<uint32_t>(edi);
    edx = At<uint32_t>((edi + 8));
    eax = ecx;
    eax = (0xb << 4);
    eax = (eax ^ ecx);
    ecx = At<uint32_t>((edi + 4));
    At<uint32_t>((edi + 4)) = edx;
    At<uint32_t>(edi) = ecx;
    ecx = At<uint32_t>((edi + 0xc));
    edx = ecx;
    edx = (0xb >> 4);
    edx = (edx ^ eax);
    edx = (8 >> 4);
    edx = (edx ^ ecx);
    edx = (edx ^ eax);
    eax = ebx;
    At<uint32_t>((edi + 8)) = ecx;
    At<uint32_t>((edi + 0xc)) = edx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3506:
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA260();
    ft0 = fpu_top;
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    fp0 = At<uint32_t>((StackFrameBase() + 8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2();
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D351B:
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 005D3D60 branches=11 indirect=0 residual=8 args=2
uint32_t rng_interval_advance_c_005D3D60(uint32_t a0, uint32_t a1)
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
    uint32_t loc_m4;
    double st[8];
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a1;
    if (!ZeroFlag()) goto L_005D3D96;
    eax = a0;
    if (At<uint32_t>((eax + 0x78)) != 0) goto L_005D3D8B;
    if (At<uint8_t>((eax + 0x8c)) != 0) goto L_005D3D8B;
    ecx = At<uint32_t>((esi + 4));
    if ((SignFlag()==OverflowFlag())) goto L_005D3D96;
    L_005D3D8B:
    eax = At<uint32_t>((esi + 0xc));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005D3D9F;
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 16u);
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D3D96:
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3D9F:
    ft0 = fpu_top;
    fp0 = At<float>((edx + 0x18));
    fp0 = (fp0 * At<float>((esi + 0x10)));
    fp0 = (fp0 + At<float>(esi));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    At<float>(esi) = fp1;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2(ebx, ecx);
    ecx = a0;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    if (!ZeroFlag()) goto L_005D3DD6;
    eax = At<uint32_t>((esi + 8));
    eax = (eax - At<uint32_t>((esi + 4)));
    edx = ebx;
    edx = edx - eax;
    if ((int32_t)(edx - eax) < 0) goto L_005D3DD6;
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_005D3DD6:
    if ((int32_t)ebx < (int32_t)1) goto L_005D3D96;
    fp0 = At<float>(esi);
    At<uint32_t>((esi + 4)) = (At<uint32_t>((esi + 4)) + ebx);
    fp0 = (fp0 - At<uint32_t>((StackFrameBase() + 0xfffffffc)));
    edx = a1;
    eax = At<uint32_t>((esi + 4));
    At<float>(esi) = fp0;
    if (At<uint8_t>((edx + 0x100)) != 1) goto L_005D3E53;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((ecx + 0x84));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    if (!ZeroFlag()) goto L_005D3E12;
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA380();
    At<uint32_t>((esi + 0xc)) = eax;
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3E12:
    At<uint32_t>((esi + 0xc)) = 0;
    if (At<uint8_t>((edi + 0x10)) == 0) goto L_005D3E68;
    ecx = At<uint32_t>(edi);
    edx = At<uint32_t>((edi + 8));
    eax = ecx;
    eax = (0xb << 4);
    eax = (eax ^ ecx);
    ecx = At<uint32_t>((edi + 4));
    At<uint32_t>((edi + 4)) = edx;
    At<uint32_t>(edi) = ecx;
    ecx = At<uint32_t>((edi + 0xc));
    edx = ecx;
    edx = (0xb >> 4);
    edx = (edx ^ eax);
    edx = (8 >> 4);
    edx = (edx ^ ecx);
    edx = (edx ^ eax);
    eax = ebx;
    At<uint32_t>((edi + 8)) = ecx;
    At<uint32_t>((edi + 0xc)) = edx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_005D3E53:
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    hash_table_bucket_index_005DA380();
    ft0 = fpu_top;
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    fp0 = At<uint32_t>((StackFrameBase() + 8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    ftol2();
    At<uint32_t>((esi + 0xc)) = eax;
    L_005D3E68:
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 005DA200 branches=2 indirect=0 residual=3
uint32_t hash_table_bucket_index_005DA200()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    esi = At<uint32_t>((ecx + 0x9c));
    edi = At<uint32_t>((ecx + 0xa0));
    if (At<uint8_t>((eax + 0x10)) == 0) goto L_005DA241;
    edx = At<uint32_t>(eax);
    ecx = edx;
    ecx = (0xb << 4);
    ecx = (ecx ^ edx);
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    ebx = edx;
    ebx = (0xb >> 4);
    ebx = (ebx ^ ecx);
    ebx = (8 >> 4);
    ebx = (ebx ^ edx);
    ebx = (ebx ^ ecx);
    At<uint32_t>((eax + 0xc)) = ebx;
    At<uint32_t>((eax + 8)) = edx;
    ebx = Pop32();
    L_005DA241:
    if (!ZeroFlag()) goto L_005DA24C;
    eax = (eax ^ eax);
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_005DA24C:
    eax = At<uint32_t>((eax + 0xc));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (edx + (esi * 1));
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
// @lift 005DA260 branches=2 indirect=0 residual=3
uint32_t hash_table_bucket_index_005DA260()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    esi = At<uint32_t>((ecx + 0xb4));
    edi = At<uint32_t>((ecx + 0xb8));
    if (At<uint8_t>((eax + 0x10)) == 0) goto L_005DA2A1;
    edx = At<uint32_t>(eax);
    ecx = edx;
    ecx = (0xb << 4);
    ecx = (ecx ^ edx);
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    ebx = edx;
    ebx = (0xb >> 4);
    ebx = (ebx ^ ecx);
    ebx = (8 >> 4);
    ebx = (ebx ^ edx);
    ebx = (ebx ^ ecx);
    At<uint32_t>((eax + 0xc)) = ebx;
    At<uint32_t>((eax + 8)) = edx;
    ebx = Pop32();
    L_005DA2A1:
    if (!ZeroFlag()) goto L_005DA2AC;
    eax = (eax ^ eax);
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_005DA2AC:
    eax = At<uint32_t>((eax + 0xc));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (edx + (esi * 1));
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
// @lift 005DA380 branches=2 indirect=0 residual=3
uint32_t hash_table_bucket_index_005DA380()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    esi = At<uint32_t>((ecx + 0x94));
    edi = At<uint32_t>((ecx + 0x98));
    if (At<uint8_t>((eax + 0x10)) == 0) goto L_005DA3C1;
    edx = At<uint32_t>(eax);
    ecx = edx;
    ecx = (0xb << 4);
    ecx = (ecx ^ edx);
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    ebx = edx;
    ebx = (0xb >> 4);
    ebx = (ebx ^ ecx);
    ebx = (8 >> 4);
    ebx = (ebx ^ edx);
    ebx = (ebx ^ ecx);
    At<uint32_t>((eax + 0xc)) = ebx;
    At<uint32_t>((eax + 8)) = edx;
    ebx = Pop32();
    L_005DA3C1:
    if (!ZeroFlag()) goto L_005DA3CC;
    eax = (eax ^ eax);
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_005DA3CC:
    eax = At<uint32_t>((eax + 0xc));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (edx + (esi * 1));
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
}
