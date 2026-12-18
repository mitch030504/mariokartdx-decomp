// ---------------------------------------------------------------------------
// filter.cpp - B23-glue group "filter" (15 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/filter.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E8120 branches=19 indirect=0 residual=16 args=3
uint32_t UpdateInfo__helper_005E8120(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    uint32_t loc_m4;
    uint32_t loc_mC;
    uint32_t _jt;
    uint32_t loc_m8;

    fp0 = 0.0;
    ebx = a1;
    edi = eax;
    eax = At<uint32_t>((ebx + 0x14));
    At<float>((edi + 0xd4)) = fp0;
    edx = (edx ^ edx);
    At<uint32_t>((edi + 8)) = eax;
    eax = a0;
    At<uint32_t>((edi + 0xa4)) = edx;
    At<uint32_t>((edi + 0xa0)) = edx;
    At<uint32_t>((edi + 0xb4)) = edx;
    At<uint32_t>((edi + 0xbc)) = edx;
    eax = At<uint32_t>((eax + 0x298));
    if (!ZeroFlag()) goto L_005E816D;
    eax = a2;
    if (eax == 0) goto L_005E816D;
    At<uint8_t>(eax) = 1;
    L_005E816D:
    if (At<uint32_t>((edi + 0xcc)) == edx) goto L_005E8280;
    ecx = At<uint32_t>((edi + 4));
    eax = At<uint32_t>((ecx + 0x10));
    esi = (eax + 0xffffffc0);
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x40;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    if (loc_m4 == edx) goto L_005E8280;
    esi = (edi + 0x18);
    At<uint32_t>((StackFrameBase() + 0xc)) = esi;
    goto L_005E81B5;
    L_005E81B0:
    ecx = loc_mC;
    edx = (edx ^ edx);
    L_005E81B5:
    ecx = At<uint32_t>((ecx + 0x14));
    esi = a1;
    eax = At<uint32_t>((ecx + (eax * 4)));
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(esi) );
    ecx = At<uint32_t>(eax);
    esi = esi + At<uint32_t>((edi + 0xcc));
    ecx = At<uint8_t>((ecx + g_5E82CB));
    _jt = At<uint32_t>(((ecx * 4) + g_5E8290));
    if (_jt==g_5E81D7) goto L_005E81D7;
    if (_jt==g_5E81F0) goto L_005E81F0;
    if (_jt==g_5E81FB) goto L_005E81FB;
    if (_jt==g_5E8206) goto L_005E8206;
    if (_jt==g_5E8211) goto L_005E8211;
    if (_jt==g_5E821B) goto L_005E821B;
    if (_jt==g_5E8226) goto L_005E8226;
    if (_jt==g_5E8231) goto L_005E8231;
    if (_jt==g_5E823A) goto L_005E823A;
    if (_jt==g_5E8242) goto L_005E8242;
    if (_jt==g_5E824A) goto L_005E824A;
    if (_jt==g_5E8252) goto L_005E8252;
    if (_jt==g_5E8260) goto L_005E8260;
    if (_jt==g_5E826C) goto L_005E826C;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005E81D7:
    edx = a0;
    ecx = At<uint32_t>((edx + 0x298));
    edx = a2;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init(eax, ebx, edx, ecx);
    goto L_005E826C;
    L_005E81F0:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8890();
    goto L_005E826C;
    L_005E81FB:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8930();
    goto L_005E826C;
    L_005E8206:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E89D0();
    goto L_005E826C;
    L_005E8211:
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8A30(ebx);
    goto L_005E826C;
    L_005E821B:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8AE0();
    goto L_005E826C;
    L_005E8226:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8B40();
    goto L_005E826C;
    L_005E8231:
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8BE0();
    goto L_005E826C;
    L_005E823A:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterDofElement__vtable_init_005E6620(eax);
    goto L_005E826C;
    L_005E8242:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterGlareElement__vtable_init_005E6800(eax);
    goto L_005E826C;
    L_005E824A:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterMotionBlurElement__vtable_init_005E69E0(eax);
    goto L_005E826C;
    L_005E8252:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init_b(eax, ebx, edx, 0xffffffff);
    goto L_005E826C;
    L_005E8260:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E90A0(eax, ebx);
    L_005E826C:
    eax = loc_m8;
    At<uint32_t>((StackFrameBase() + 0xc)) = (a1 + 2);
    eax = (eax + 1);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    if (eax != loc_m4) goto L_005E81B0;
    L_005E8280:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8620();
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
// @lift 005E8620 branches=2 indirect=0 residual=1
uint32_t filter__helper_005E8620()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    eax = At<uint32_t>((edi + 4));
    ecx = At<uint32_t>((eax + 0x6c));
    ecx = ecx - 0;
    if (ecx == 0) goto L_005E8634;
    ecx = ecx - 1;
    if (!ZeroFlag()) goto L_005E8692;
    eax = At<uint32_t>((eax + 0x70));
    goto L_005E863F;
    L_005E8634:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E863F:
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0xe4)) = edx;
    At<uint32_t>((edi + 0xe8)) = eax;
    esi = esi + 3;
    At<uint32_t>((edi + 0xec)) = ecx;
    At<uint32_t>((edi + 0xf0)) = esi;
    L_005E8692:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E86A0 branches=20 indirect=0 residual=17 args=4
uint32_t filter_element_chain_init(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    uint32_t sp_14;
    uint32_t sp_1C;
    uint32_t sp_10;
    uint32_t _jt;
    uint32_t sp_18;

    fp0 = 0.0;
    ebx = a1;
    eax = At<uint32_t>((ebx + 0x14));
    edx = (edx ^ edx);
    edi = ecx;
    At<uint32_t>((edi + 8)) = eax;
    At<float>((edi + 0xd4)) = fp0;
    eax = a0;
    At<uint32_t>((edi + 0xa4)) = edx;
    At<uint32_t>((edi + 0xa0)) = edx;
    At<uint32_t>((edi + 0xb4)) = edx;
    At<uint32_t>((edi + 0xbc)) = edx;
    eax = At<uint32_t>((eax + 0x298));
    if (!ZeroFlag()) goto L_005E86F0;
    eax = a2;
    if (eax == 0) goto L_005E86F0;
    At<uint8_t>(eax) = 1;
    L_005E86F0:
    if (!ZeroFlag()) goto L_005E86FB;
    At<uint32_t>((edi + 0xe0)) = edx;
    L_005E86FB:
    if (At<uint32_t>((edi + 0xcc)) == edx) goto L_005E8816;
    ecx = At<uint32_t>((edi + 4));
    eax = At<uint32_t>((ecx + 0x10));
    esi = (eax + 0xffffffc0);
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    At<uint32_t>((StackPointer() + 0x14)) = 0x40;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    if (sp_14 == edx) goto L_005E8816;
    esi = (edi + 0x18);
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    goto L_005E8746;
    L_005E8740:
    ecx = sp_1C;
    edx = (edx ^ edx);
    L_005E8746:
    ecx = At<uint32_t>((ecx + 0x14));
    esi = sp_10;
    eax = At<uint32_t>((ecx + (eax * 4)));
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(esi) );
    ecx = At<uint32_t>(eax);
    esi = esi + At<uint32_t>((edi + 0xcc));
    ecx = At<uint8_t>((ecx + g_5E885F));
    _jt = At<uint32_t>(((ecx * 4) + g_5E8824));
    if (_jt==g_5E8769) goto L_005E8769;
    if (_jt==g_5E8782) goto L_005E8782;
    if (_jt==g_5E878D) goto L_005E878D;
    if (_jt==g_5E8798) goto L_005E8798;
    if (_jt==g_5E87A3) goto L_005E87A3;
    if (_jt==g_5E87AD) goto L_005E87AD;
    if (_jt==g_5E87B8) goto L_005E87B8;
    if (_jt==g_5E87C3) goto L_005E87C3;
    if (_jt==g_5E87CC) goto L_005E87CC;
    if (_jt==g_5E87D4) goto L_005E87D4;
    if (_jt==g_5E87DC) goto L_005E87DC;
    if (_jt==g_5E87E4) goto L_005E87E4;
    if (_jt==g_5E87F2) goto L_005E87F2;
    if (_jt==g_5E87FE) goto L_005E87FE;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005E8769:
    edx = a0;
    ecx = At<uint32_t>((edx + 0x298));
    edx = a2;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init(eax, ebx, edx, ecx);
    goto L_005E87FE;
    L_005E8782:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8890();
    goto L_005E87FE;
    L_005E878D:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8930();
    goto L_005E87FE;
    L_005E8798:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E89D0();
    goto L_005E87FE;
    L_005E87A3:
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8A30(ebx);
    goto L_005E87FE;
    L_005E87AD:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8AE0();
    goto L_005E87FE;
    L_005E87B8:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8B40();
    goto L_005E87FE;
    L_005E87C3:
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8BE0();
    goto L_005E87FE;
    L_005E87CC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterDofElement__vtable_init_005E6620(eax);
    goto L_005E87FE;
    L_005E87D4:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterGlareElement__vtable_init_005E6800(eax);
    goto L_005E87FE;
    L_005E87DC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterMotionBlurElement__vtable_init_005E69E0(eax);
    goto L_005E87FE;
    L_005E87E4:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init_b(eax, ebx, edx, 0xffffffff);
    goto L_005E87FE;
    L_005E87F2:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E90A0(eax, ebx);
    L_005E87FE:
    eax = sp_18;
    At<uint32_t>((StackPointer() + 0x10)) = (sp_10 + 2);
    eax = (eax + 1);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    if (eax != sp_14) goto L_005E8740;
    L_005E8816:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8620();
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
// @lift 005E8890 branches=6 indirect=0 residual=1
uint32_t hash_table_find_005E8890()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    edi = ecx;
    ecx = At<uint32_t>((eax + 0x14));
    At<uint32_t>((edi + 4)) = ecx;
    edx = At<uint32_t>((ecx + 0x104));
    ebx = (ebx ^ ebx);
    eax = (eax ^ eax);
    if ((int32_t)edx <= (int32_t)ebx) goto L_005E88C1;
    ecx = At<uint32_t>((ecx + 0x108));
    esi = At<uint32_t>((edi + 8));
    ecx = (ecx + 8);
    L_005E88B5:
    if (At<uint32_t>(ecx) == esi) goto L_005E88C1;
    eax = (eax + 1);
    ecx = (ecx + 0xc);
    if ((int32_t)eax < (int32_t)edx) goto L_005E88B5;
    L_005E88C1:
    fp0 = 0.0;
    At<uint32_t>((edi + 0x14)) = eax;
    At<float>((edi + 0x54)) = fp0;
    At<uint32_t>((edi + 0x40)) = ebx;
    At<uint32_t>((edi + 0x44)) = ebx;
    At<uint32_t>((edi + 0x3c)) = ebx;
    At<uint32_t>((edi + 0x28)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9290();
    eax = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((eax + 0x358));
    if (eax != 5) goto L_005E88FA;
    At<uint32_t>((edi + 0xc)) = 0x3c;
    At<uint32_t>((edi + 0x10)) = 0xdb;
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
    L_005E88FA:
    eax = At<uint32_t>(((eax * 4) + g_9B3E48));
    ecx = ((eax * 8) + 0x10);
    eax = eax - 1;
    At<uint32_t>((edi + 0xc)) = ecx;
    if (eax == 0) goto L_005E891C;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E8923;
    At<uint32_t>((edi + 0x10)) = 0x39;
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
    L_005E891C:
    At<uint32_t>((edi + 0x10)) = 0x19;
    L_005E8923:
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
// @lift 005E8930 branches=6 indirect=0 residual=1
uint32_t hash_table_find_005E8930()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    edi = ecx;
    ecx = At<uint32_t>((eax + 0x14));
    At<uint32_t>((edi + 4)) = ecx;
    edx = At<uint32_t>((ecx + 0x104));
    ebx = (ebx ^ ebx);
    eax = (eax ^ eax);
    if ((int32_t)edx <= (int32_t)ebx) goto L_005E8961;
    ecx = At<uint32_t>((ecx + 0x108));
    esi = At<uint32_t>((edi + 8));
    ecx = (ecx + 8);
    L_005E8955:
    if (At<uint32_t>(ecx) == esi) goto L_005E8961;
    eax = (eax + 1);
    ecx = (ecx + 0xc);
    if ((int32_t)eax < (int32_t)edx) goto L_005E8955;
    L_005E8961:
    fp0 = 0.0;
    At<uint32_t>((edi + 0x14)) = eax;
    At<float>((edi + 0x54)) = fp0;
    At<uint32_t>((edi + 0x40)) = ebx;
    At<uint32_t>((edi + 0x44)) = ebx;
    At<uint32_t>((edi + 0x3c)) = ebx;
    At<uint32_t>((edi + 0x28)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9290();
    eax = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((eax + 0x2d0));
    if (eax != 5) goto L_005E899A;
    At<uint32_t>((edi + 0xc)) = 0x3c;
    At<uint32_t>((edi + 0x10)) = 0xdb;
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
    L_005E899A:
    eax = At<uint32_t>(((eax * 4) + g_9B3E48));
    ecx = ((eax * 8) + 0x10);
    eax = eax - 1;
    At<uint32_t>((edi + 0xc)) = ecx;
    if (eax == 0) goto L_005E89BC;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E89C3;
    At<uint32_t>((edi + 0x10)) = 0x39;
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
    L_005E89BC:
    At<uint32_t>((edi + 0x10)) = 0x19;
    L_005E89C3:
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
// @lift 005E89D0 branches=3 indirect=0 residual=0
uint32_t hash_table_find_005E89D0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = At<uint32_t>((eax + 0x14));
    edi = ecx;
    At<uint32_t>((edi + 4)) = eax;
    edx = At<uint32_t>((eax + 0x104));
    ebx = (ebx ^ ebx);
    ecx = (ecx ^ ecx);
    if ((int32_t)edx <= (int32_t)ebx) goto L_005E8A01;
    eax = At<uint32_t>((eax + 0x108));
    esi = At<uint32_t>((edi + 8));
    eax = (eax + 8);
    L_005E89F5:
    if (At<uint32_t>(eax) == esi) goto L_005E8A01;
    ecx = (ecx + 1);
    eax = (eax + 0xc);
    if ((int32_t)ecx < (int32_t)edx) goto L_005E89F5;
    L_005E8A01:
    fp0 = 0.0;
    At<uint32_t>((edi + 0x10)) = ecx;
    At<float>((edi + 0x50)) = fp0;
    At<uint32_t>((edi + 0x3c)) = ebx;
    At<uint32_t>((edi + 0x40)) = ebx;
    At<uint32_t>((edi + 0x38)) = ebx;
    At<uint32_t>((edi + 0x24)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9310();
    At<uint32_t>((edi + 0xc)) = 0x1d;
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
// @lift 005E8A30 branches=4 indirect=0 residual=0 args=1
uint32_t filter__helper_005E8A30(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    edi = eax;
    eax = a0;
    ecx = At<uint32_t>((eax + 0x14));
    At<uint32_t>((edi + 4)) = ecx;
    edx = At<uint32_t>((ecx + 0x104));
    esi = (esi ^ esi);
    eax = (eax ^ eax);
    if ((int32_t)edx <= (int32_t)esi) goto L_005E8A6C;
    ecx = At<uint32_t>((ecx + 0x108));
    ebx = At<uint32_t>((edi + 8));
    ecx = (ecx + 8);
    goto L_005E8A60;
    L_005E8A60:
    if (At<uint32_t>(ecx) == ebx) goto L_005E8A6C;
    eax = (eax + 1);
    ecx = (ecx + 0xc);
    if ((int32_t)eax < (int32_t)edx) goto L_005E8A60;
    L_005E8A6C:
    fp0 = 0.0;
    At<uint32_t>((edi + 0xa8)) = eax;
    At<float>((edi + 0xe8)) = fp0;
    At<uint32_t>((edi + 0xd4)) = esi;
    At<uint32_t>((edi + 0xd8)) = esi;
    At<uint32_t>((edi + 0xd0)) = esi;
    At<uint32_t>((edi + 0xbc)) = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9390();
    ebx = At<uint32_t>((edi + 8));
    esi = (edi + 0xc);
    if (At<uint8_t>((edi + 0xc)) != 0) goto L_005E8AD4;
    ecx = At<uint32_t>((ebx + 0x74));
    edx = a0;
    edi = (esi + 4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_math_helper_005E6580(edx, ecx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    MassParticle__helper_005E9680(esi, ebx, 0);
    eax = g_EC2AF4;
    edx = (esi + 0x74);
    At<uint32_t>((esi + 0x78)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    RenderTexture__vtable_init_005E9B10(edx, eax);
    At<uint8_t>(esi) = 1;
    L_005E8AD4:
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
// @lift 005E8AE0 branches=3 indirect=0 residual=0
uint32_t hash_table_find_005E8AE0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = At<uint32_t>((eax + 0x14));
    edi = ecx;
    At<uint32_t>((edi + 4)) = eax;
    edx = At<uint32_t>((eax + 0x104));
    ebx = (ebx ^ ebx);
    ecx = (ecx ^ ecx);
    if ((int32_t)edx <= (int32_t)ebx) goto L_005E8B11;
    eax = At<uint32_t>((eax + 0x108));
    esi = At<uint32_t>((edi + 8));
    eax = (eax + 8);
    L_005E8B05:
    if (At<uint32_t>(eax) == esi) goto L_005E8B11;
    ecx = (ecx + 1);
    eax = (eax + 0xc);
    if ((int32_t)ecx < (int32_t)edx) goto L_005E8B05;
    L_005E8B11:
    fp0 = 0.0;
    At<uint32_t>((edi + 0x14)) = ecx;
    At<float>((edi + 0x54)) = fp0;
    At<uint32_t>((edi + 0x40)) = ebx;
    At<uint32_t>((edi + 0x44)) = ebx;
    At<uint32_t>((edi + 0x3c)) = ebx;
    At<uint32_t>((edi + 0x28)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9290();
    At<uint32_t>((edi + 0xc)) = 0x64;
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
// @lift 005E8B40 branches=4 indirect=0 residual=1
uint32_t hash_table_find_005E8B40()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    edi = ecx;
    ecx = At<uint32_t>((eax + 0x14));
    At<uint32_t>((edi + 4)) = ecx;
    edx = At<uint32_t>((ecx + 0x104));
    ebx = (ebx ^ ebx);
    eax = (eax ^ eax);
    if ((int32_t)edx <= (int32_t)ebx) goto L_005E8B71;
    ecx = At<uint32_t>((ecx + 0x108));
    esi = At<uint32_t>((edi + 8));
    ecx = (ecx + 8);
    L_005E8B65:
    if (At<uint32_t>(ecx) == esi) goto L_005E8B71;
    eax = (eax + 1);
    ecx = (ecx + 0xc);
    if ((int32_t)eax < (int32_t)edx) goto L_005E8B65;
    L_005E8B71:
    fp0 = 0.0;
    At<uint32_t>((edi + 0x20)) = eax;
    At<float>((edi + 0x60)) = fp0;
    At<uint32_t>((edi + 0x4c)) = ebx;
    At<uint32_t>((edi + 0x50)) = ebx;
    At<uint32_t>((edi + 0x48)) = ebx;
    At<uint32_t>((edi + 0x34)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_expand4_005E9410();
    eax = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((eax + 0x2f8));
    if (eax != 5) goto L_005E8BAA;
    At<uint32_t>((edi + 0x18)) = 0x3c;
    At<uint32_t>((edi + 0x1c)) = 0xdb;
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
    L_005E8BAA:
    eax = At<uint32_t>(((eax * 4) + g_9B3E48));
    edx = (edx ^ edx);
    edx = (edx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = ((eax * 8) + 0x10);
    At<uint32_t>((edi + 0x18)) = ecx;
    //? _r_edx = flags_dec_m(c, _r_edx, 4, 16u);
    edx = (edx & 0x20);
    edx = (edx | 0x19);
    At<uint32_t>((edi + 0x1c)) = edx;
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
// @lift 005E8BE0 branches=11 indirect=0 residual=9
uint32_t filter__helper_005E8BE0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    uint32_t loc_m10;
    uint32_t _jt;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    eax = At<uint32_t>((ecx + 0x14));
    edi = (edi ^ edi);
    At<uint32_t>((esi + 4)) = eax;
    if (At<uint32_t>((esi + 0x8c)) == edi) goto L_005E8CDF;
    fp0 = At<float>((ecx + 0x18));
    ecx = (StackFrameBase() + 0xffffffe0);
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    edx = (StackFrameBase() + 0xffffffd8);
    fp1 = BitCastFloat(loc_m10);
    At<uint32_t>((StackFrameBase() + 0xffffffd8)) = edi;
    At<float>((StackFrameBase() + 0xffffffec)) = fp1;
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xffffffe0)) = edx;
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = edi;
    At<uint32_t>((StackFrameBase() + 0xffffffd4)) = edi;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    if (At<uint32_t>((esi + 0x98)) == edi) goto L_005E8CCF;
    ebx = (esi + 0xc);
    L_005E8C51:
    eax = At<uint32_t>((esi + 0x94));
    edx = At<uint32_t>((eax + 4));
    eax = At<uint32_t>((edx + (edi * 4)));
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(ebx) );
    edx = At<uint32_t>(eax);
    ecx = ecx + At<uint32_t>((esi + 0x8c));
    edx = At<uint8_t>((edx + g_5E8D11));
    _jt = At<uint32_t>(((edx * 4) + g_5E8CF0));
    if (_jt==g_5E8C76) goto L_005E8C76;
    if (_jt==g_5E8C86) goto L_005E8C86;
    if (_jt==g_5E8C90) goto L_005E8C90;
    if (_jt==g_5E8C9A) goto L_005E8C9A;
    if (_jt==g_5E8CA4) goto L_005E8CA4;
    if (_jt==g_5E8CB1) goto L_005E8CB1;
    if (_jt==g_5E8CBB) goto L_005E8CBB;
    if (_jt==g_5E8CC3) goto L_005E8CC3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005E8C76:
    edx = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    filter_element_chain_init(eax, edx, 0, 0xffffffff);
    goto L_005E8CC3;
    L_005E8C86:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_find_005E8890();
    goto L_005E8CC3;
    L_005E8C90:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_find_005E8930();
    goto L_005E8CC3;
    L_005E8C9A:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_find_005E89D0();
    goto L_005E8CC3;
    L_005E8CA4:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    filter__helper_005E8A30(eax);
    goto L_005E8CC3;
    L_005E8CB1:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_find_005E8AE0();
    goto L_005E8CC3;
    L_005E8CBB:
    eax = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_find_005E8B40();
    L_005E8CC3:
    edi = (edi + 1);
    ebx = (ebx + 2);
    if (edi != At<uint32_t>((esi + 0x98))) goto L_005E8C51;
    L_005E8CCF:
    ecx = (StackFrameBase() + 0xffffffd4);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    clVfx__free_draw_nodes(ecx);
    L_005E8CDF:
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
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
// @lift 005E8DC0 branches=20 indirect=0 residual=17 args=4
uint32_t filter_element_chain_init_b(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    uint32_t sp_14;
    uint32_t sp_1C;
    uint32_t sp_10;
    uint32_t _jt;
    uint32_t sp_18;

    fp0 = 0.0;
    ebx = a1;
    eax = At<uint32_t>((ebx + 0x14));
    edx = (edx ^ edx);
    edi = ecx;
    At<uint32_t>((edi + 8)) = eax;
    At<float>((edi + 0xd4)) = fp0;
    eax = a0;
    At<uint32_t>((edi + 0xa4)) = edx;
    At<uint32_t>((edi + 0xa0)) = edx;
    At<uint32_t>((edi + 0xb4)) = edx;
    At<uint32_t>((edi + 0xbc)) = edx;
    eax = At<uint32_t>((eax + 0x2c8));
    if (!ZeroFlag()) goto L_005E8E10;
    eax = a2;
    if (eax == 0) goto L_005E8E10;
    At<uint8_t>(eax) = 1;
    L_005E8E10:
    if (!ZeroFlag()) goto L_005E8E1B;
    At<uint32_t>((edi + 0xe0)) = edx;
    L_005E8E1B:
    if (At<uint32_t>((edi + 0xcc)) == edx) goto L_005E8F36;
    ecx = At<uint32_t>((edi + 4));
    eax = At<uint32_t>((ecx + 0x10));
    esi = (eax + 0xffffffc0);
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    At<uint32_t>((StackPointer() + 0x14)) = 0x40;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    if (sp_14 == edx) goto L_005E8F36;
    esi = (edi + 0x18);
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    goto L_005E8E66;
    L_005E8E60:
    ecx = sp_1C;
    edx = (edx ^ edx);
    L_005E8E66:
    ecx = At<uint32_t>((ecx + 0x14));
    esi = sp_10;
    eax = At<uint32_t>((ecx + (eax * 4)));
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(esi) );
    ecx = At<uint32_t>(eax);
    esi = esi + At<uint32_t>((edi + 0xcc));
    ecx = At<uint8_t>((ecx + g_5E8F7F));
    _jt = At<uint32_t>(((ecx * 4) + g_5E8F44));
    if (_jt==g_5E8E89) goto L_005E8E89;
    if (_jt==g_5E8EA2) goto L_005E8EA2;
    if (_jt==g_5E8EAD) goto L_005E8EAD;
    if (_jt==g_5E8EB8) goto L_005E8EB8;
    if (_jt==g_5E8EC3) goto L_005E8EC3;
    if (_jt==g_5E8ECD) goto L_005E8ECD;
    if (_jt==g_5E8ED8) goto L_005E8ED8;
    if (_jt==g_5E8EE3) goto L_005E8EE3;
    if (_jt==g_5E8EEC) goto L_005E8EEC;
    if (_jt==g_5E8EF4) goto L_005E8EF4;
    if (_jt==g_5E8EFC) goto L_005E8EFC;
    if (_jt==g_5E8F04) goto L_005E8F04;
    if (_jt==g_5E8F12) goto L_005E8F12;
    if (_jt==g_5E8F1E) goto L_005E8F1E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005E8E89:
    edx = a0;
    ecx = At<uint32_t>((edx + 0x2c8));
    edx = a2;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init(eax, ebx, edx, ecx);
    goto L_005E8F1E;
    L_005E8EA2:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8890();
    goto L_005E8F1E;
    L_005E8EAD:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8930();
    goto L_005E8F1E;
    L_005E8EB8:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E89D0();
    goto L_005E8F1E;
    L_005E8EC3:
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8A30(ebx);
    goto L_005E8F1E;
    L_005E8ECD:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8AE0();
    goto L_005E8F1E;
    L_005E8ED8:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8B40();
    goto L_005E8F1E;
    L_005E8EE3:
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8BE0();
    goto L_005E8F1E;
    L_005E8EEC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterDofElement__vtable_init_005E6620(eax);
    goto L_005E8F1E;
    L_005E8EF4:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterGlareElement__vtable_init_005E6800(eax);
    goto L_005E8F1E;
    L_005E8EFC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterMotionBlurElement__vtable_init_005E69E0(eax);
    goto L_005E8F1E;
    L_005E8F04:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init_b(eax, ebx, edx, 0xffffffff);
    goto L_005E8F1E;
    L_005E8F12:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E90A0(eax, ebx);
    L_005E8F1E:
    eax = sp_18;
    At<uint32_t>((StackPointer() + 0x10)) = (sp_10 + 2);
    eax = (eax + 1);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    if (eax != sp_14) goto L_005E8E60;
    L_005E8F36:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E9490();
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
// @lift 005E90A0 branches=17 indirect=0 residual=15 args=2
uint32_t filter__helper_005E90A0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    uint32_t loc_m4;
    uint32_t loc_mC;
    uint32_t _jt;
    uint32_t loc_m8;

    fp0 = 0.0;
    ebx = a1;
    eax = At<uint32_t>((ebx + 0x14));
    edx = (edx ^ edx);
    edi = ecx;
    At<float>((edi + 0xd4)) = fp0;
    At<uint32_t>((edi + 8)) = eax;
    At<uint32_t>((edi + 0xa4)) = edx;
    At<uint32_t>((edi + 0xa0)) = edx;
    At<uint32_t>((edi + 0xb4)) = edx;
    At<uint32_t>((edi + 0xbc)) = edx;
    if (At<uint32_t>((edi + 0xcc)) == edx) goto L_005E91E2;
    ecx = At<uint32_t>((edi + 4));
    eax = At<uint32_t>((ecx + 0x10));
    esi = (eax + 0xffffffc0);
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x40;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    if (loc_m4 == edx) goto L_005E91E2;
    esi = (edi + 0x18);
    At<uint32_t>((StackFrameBase() + 0xc)) = esi;
    goto L_005E9117;
    L_005E9112:
    ecx = loc_mC;
    edx = (edx ^ edx);
    L_005E9117:
    ecx = At<uint32_t>((ecx + 0x14));
    esi = a1;
    eax = At<uint32_t>((ecx + (eax * 4)));
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(esi) );
    ecx = At<uint32_t>(eax);
    esi = esi + At<uint32_t>((edi + 0xcc));
    ecx = At<uint8_t>((ecx + g_5E922B));
    _jt = At<uint32_t>(((ecx * 4) + g_5E91F0));
    if (_jt==g_5E9139) goto L_005E9139;
    if (_jt==g_5E9152) goto L_005E9152;
    if (_jt==g_5E915D) goto L_005E915D;
    if (_jt==g_5E9168) goto L_005E9168;
    if (_jt==g_5E9173) goto L_005E9173;
    if (_jt==g_5E917D) goto L_005E917D;
    if (_jt==g_5E9188) goto L_005E9188;
    if (_jt==g_5E9193) goto L_005E9193;
    if (_jt==g_5E919C) goto L_005E919C;
    if (_jt==g_5E91A4) goto L_005E91A4;
    if (_jt==g_5E91AC) goto L_005E91AC;
    if (_jt==g_5E91B4) goto L_005E91B4;
    if (_jt==g_5E91C2) goto L_005E91C2;
    if (_jt==g_5E91CE) goto L_005E91CE;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005E9139:
    ecx = a0;
    ecx = At<uint32_t>((ecx + 0x524));
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init(eax, ebx, edx, ecx);
    goto L_005E91CE;
    L_005E9152:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8890();
    goto L_005E91CE;
    L_005E915D:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8930();
    goto L_005E91CE;
    L_005E9168:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E89D0();
    goto L_005E91CE;
    L_005E9173:
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8A30(ebx);
    goto L_005E91CE;
    L_005E917D:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8AE0();
    goto L_005E91CE;
    L_005E9188:
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_table_find_005E8B40();
    goto L_005E91CE;
    L_005E9193:
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E8BE0();
    goto L_005E91CE;
    L_005E919C:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterDofElement__vtable_init_005E6620(eax);
    goto L_005E91CE;
    L_005E91A4:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterGlareElement__vtable_init_005E6800(eax);
    goto L_005E91CE;
    L_005E91AC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    FilterMotionBlurElement__vtable_init_005E69E0(eax);
    goto L_005E91CE;
    L_005E91B4:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter_element_chain_init_b(eax, ebx, edx, 0xffffffff);
    goto L_005E91CE;
    L_005E91C2:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E90A0(eax, ebx);
    L_005E91CE:
    eax = loc_m8;
    At<uint32_t>((StackFrameBase() + 0xc)) = (a1 + 2);
    eax = (eax + 1);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    if (eax != loc_m4) goto L_005E9112;
    L_005E91E2:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    filter__helper_005E9510();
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
// @lift 005E9290 branches=2 indirect=0 residual=1
uint32_t hash_expand4_005E9290()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    ecx = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((ecx + 0x80));
    eax = eax - 0;
    if (eax == 0) goto L_005E92AA;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E92B8;
    eax = At<uint32_t>((ecx + 0x84));
    goto L_005E92B5;
    L_005E92AA:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E92B5:
    At<uint32_t>((edi + 0x6c)) = eax;
    L_005E92B8:
    eax = At<uint32_t>((edi + 0x6c));
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0x58)) = edx;
    esi = esi + 3;
    At<uint32_t>((edi + 0x5c)) = eax;
    At<uint32_t>((edi + 0x60)) = ecx;
    At<uint32_t>((edi + 0x64)) = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9490 branches=2 indirect=0 residual=1
uint32_t filter__helper_005E9490()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    eax = At<uint32_t>((edi + 4));
    ecx = At<uint32_t>((eax + 0x9c));
    ecx = ecx - 0;
    if (ecx == 0) goto L_005E94AA;
    ecx = ecx - 1;
    if (!ZeroFlag()) goto L_005E9508;
    eax = At<uint32_t>((eax + 0xa0));
    goto L_005E94B5;
    L_005E94AA:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E94B5:
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0xe4)) = edx;
    At<uint32_t>((edi + 0xe8)) = eax;
    esi = esi + 3;
    At<uint32_t>((edi + 0xec)) = ecx;
    At<uint32_t>((edi + 0xf0)) = esi;
    L_005E9508:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9510 branches=2 indirect=0 residual=1
uint32_t filter__helper_005E9510()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    eax = At<uint32_t>((edi + 4));
    ecx = At<uint32_t>((eax + 0xec));
    ecx = ecx - 0;
    if (ecx == 0) goto L_005E952A;
    ecx = ecx - 1;
    if (!ZeroFlag()) goto L_005E9588;
    eax = At<uint32_t>((eax + 0xf0));
    goto L_005E9535;
    L_005E952A:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E9535:
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0xe4)) = edx;
    At<uint32_t>((edi + 0xe8)) = eax;
    esi = esi + 3;
    At<uint32_t>((edi + 0xec)) = ecx;
    At<uint32_t>((edi + 0xf0)) = esi;
    L_005E9588:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
}
