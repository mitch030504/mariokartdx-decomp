// ---------------------------------------------------------------------------
// record.cpp - B23-glue group "record" (8 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00403340 branches=0 indirect=1 residual=0 args=1
uint32_t record_array_store_00403340(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, eax, edi, StackFrameBase());
    return eax;
}
// @lift 00433870 branches=0 indirect=1 residual=0
uint32_t record_array2_destroy_00433870()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, eax, 0x4338ab, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 0071F380 branches=0 indirect=1 residual=0
uint32_t record_ranking_parse_0071F380()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, esi, 0x71f445, g_9EE860, eax, edx, ecx, 0x71f42a, eax, edi, edx, eax, 0x71f3d1, eax, 0x71f3b7, g_9EE83C, eax, edi, esi, ebx, eax, g_8FC1F8, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00834440 branches=10 indirect=0 residual=8 args=3
uint32_t record_vector_search_00834440(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    uint32_t loc_m10;
    uint32_t loc_m4;
    uint32_t loc_m14;
    uint32_t loc_m8;
    uint32_t loc_mC;
    uint32_t loc_m18;

    (void)_p; // written only
    ecx = a2;
    ebx = a0;
    esi = At<uint32_t>((ebx + 4));
    eax = At<uint32_t>((esi + 0x24));
    eax = eax - At<uint32_t>((esi + 0x20));
    eax = ((uint32_t)((int32_t)4 >> 4));
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = eax;
    eax = At<uint32_t>((esi + 0x24));
    eax = eax - At<uint32_t>((esi + 0x20));
    eax = ((uint32_t)((int32_t)4 >> 4));
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    if (ecx != At<uint32_t>((esi + 0x38))) goto L_008344CD;
    if ((CarryFlag()||ZeroFlag())) goto L_008344CD;
    ecx = esi;
    eax = At<uint32_t>((ecx + 0x34));
    eax = (4 << 4);
    eax = (eax + At<uint32_t>((ecx + 0x20)));
    esi = At<uint32_t>((esi + 0x30));
    edi = At<uint32_t>(eax);
    ecx = At<uint32_t>((eax + 4));
    ecx = (ecx - edi);
    eax = 0x92492493;
    _p = ((int64_t)(int32_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + ecx;
    edx = ((uint32_t)((int32_t)4 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = (eax + edx);
    if ((CarryFlag()||ZeroFlag())) goto L_008344CD;
    edx = (esi * 8);
    edx = edx - esi;
    eax = (edi + (edx * 4));
    edx = a1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSequenceCharacterSelect__helper_00607600(edi, esi, ebx);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008344CD;
    ebx = At<uint32_t>((ebx + 4));
    eax = At<uint32_t>((ebx + 0x34));
    edi = Pop32();
    ecx = (eax + 1);
    esi = Pop32();
    At<uint32_t>((ebx + 0x34)) = ecx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008344CD:
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    record_vector_max_008345E0(ecx);
    edi = (edi ^ edi);
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = edi;
    if ((CarryFlag()||ZeroFlag())) goto L_0083459C;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    L_008344E7:
    ebx = a2;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ebx;
    if (ebx >= loc_m10) goto L_0083458C;
    edx = a0;
    eax = At<uint32_t>((edx + 4));
    ebx = (4 << 4);
    ebx = (ebx + At<uint32_t>((eax + 0x20)));
    esi = At<uint32_t>(ebx);
    ecx = At<uint32_t>((ebx + 4));
    ecx = (ecx - esi);
    eax = 0x92492493;
    _p = ((int64_t)(int32_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + ecx;
    edx = ((uint32_t)((int32_t)4 >> 4));
    ecx = edx;
    ecx = (0x1f >> 4);
    ecx = (ecx + edx);
    eax = loc_m4;
    edi = At<uint32_t>(((eax + (esi * 1)) + 0x10));
    eax = (eax + esi);
    ecx = 0x10;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = edi;
    eax = At<uint32_t>(eax);
    edx = a1;
    esi = At<uint32_t>((edx + 0x10));
    edx = esi;
    edi = esi;
    edx = a1;
    if (At<uint32_t>((edx + 0x14)) < ecx) goto L_00834550;
    edx = At<uint32_t>(edx);
    L_00834550:
    ecx = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_runtime_00429D30(edi);
    if (!ZeroFlag()) goto L_00834573;
    eax = loc_m14;
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = ecx;
    if ((eax & eax) == 0) goto L_008345A8;
    L_00834573:
    edi = loc_m8;
    eax = loc_mC;
    eax = (eax + 1);
    ebx = (ebx + 0x10);
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = eax;
    eax = loc_m18;
    L_0083458C:
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = (loc_m4 + 0x1c);
    edi = (edi + 1);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = edi;
    if (edi < eax) goto L_008344E7;
    L_0083459C:
    edi = Pop32();
    esi = Pop32();
    eax = (eax | 0xffffffff);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008345A8:
    ecx = a0;
    edx = At<uint32_t>((ecx + 4));
    eax = loc_m8;
    At<uint32_t>((edx + 0x30)) = eax;
    esi = At<uint32_t>((ecx + 4));
    eax = loc_mC;
    edx = (eax + 1);
    At<uint32_t>((esi + 0x34)) = edx;
    ecx = At<uint32_t>((ecx + 4));
    edx = a2;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>((ecx + 0x38)) = edx;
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
// @lift 008345E0 branches=2 indirect=0 residual=4 this=ecx
uint32_t record_vector_max_008345E0(uint32_t self)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    (void)_p; // written only
    self = At<uint32_t>((eax + 4));
    eax = At<uint32_t>((self + 0x24));
    eax = eax - At<uint32_t>((self + 0x20));
    eax = ((uint32_t)((int32_t)4 >> 4));
    edi = (edi ^ edi);
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_00834626;
    esi = At<uint32_t>((self + 0x20));
    ebx = eax;
    ebx = ebx;
    L_00834600:
    self = At<uint32_t>((esi + 4));
    self = (self - At<uint32_t>(esi));
    eax = 0x92492493;
    _p = ((int64_t)(int32_t)eax * self);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + self;
    edx = ((uint32_t)((int32_t)4 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = (eax + edx);
    edi = eax;
    esi = esi + 0x10;
    ebx = ebx - 1;
    if (!ZeroFlag()) goto L_00834600;
    esi = Pop32();
    ebx = Pop32();
    L_00834626:
    eax = edi;
    edi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0086AD10 branches=4 indirect=0 residual=0 this=ecx args=1
uint32_t record_find_by_id_0086AD10(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    esi = At<uint32_t>((self + 0x5c));
    eax = (eax ^ eax);
    self = At<uint32_t>((self + 0x58));
    L_0086AD24:
    edx = At<uint32_t>(self);
    if (At<uint32_t>(edx) == edi) goto L_0086AD3A;
    eax = (eax + 1);
    self = (self + 4);
    if ((int32_t)eax < (int32_t)esi) goto L_0086AD24;
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_0086AD3A:
    esi = At<uint32_t>((edx + 0x660));
    self = (self ^ self);
    edx = At<uint32_t>((edx + 0x65c));
    L_0086AD50:
    eax = At<uint32_t>(edx);
    if (At<uint32_t>((eax + 4)) == ebx) goto L_0086AD61;
    self = (self + 1);
    edx = (edx + 4);
    if ((int32_t)self < (int32_t)esi) goto L_0086AD50;
    eax = (eax ^ eax);
    L_0086AD61:
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0086AD70 branches=5 indirect=0 residual=2 args=4
uint32_t record_find_by_triple_0086AD70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a1;
    edi = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    record_find_by_id_0086AD10(ecx, eax);
    if ((eax & eax) == 0) goto L_0086ADB7;
    esi = At<uint32_t>((eax + 0x13c));
    ecx = (ecx ^ ecx);
    edx = At<uint32_t>((eax + 0x138));
    L_0086AD98:
    eax = At<uint32_t>(edx);
    if (!ZeroFlag()) goto L_0086ADAF;
    edi = a2;
    if (!ZeroFlag()) goto L_0086ADAF;
    edi = a3;
    if (At<uint32_t>((eax + 0x10)) == edi) goto L_0086ADB9;
    L_0086ADAF:
    ecx = (ecx + 1);
    edx = (edx + 4);
    if ((int32_t)ecx < (int32_t)esi) goto L_0086AD98;
    L_0086ADB7:
    eax = (eax ^ eax);
    L_0086ADB9:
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
// @lift 0086E010 branches=5 indirect=0 residual=1 args=2
uint32_t record_find_by_pair_0086E010(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ecx = At<uint32_t>((edx + 0x3c));
    ebx = a0;
    edi = eax;
    eax = (eax ^ eax);
    esi = At<uint32_t>((edx + 0x38));
    L_0086E027:
    edx = At<uint32_t>(esi);
    if (At<uint32_t>(edx) == edi) goto L_0086E03E;
    eax = (eax + 1);
    esi = (esi + 4);
    if ((int32_t)eax < (int32_t)ecx) goto L_0086E027;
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
    L_0086E03E:
    esi = At<uint32_t>((edx + 0x248));
    ecx = (ecx ^ ecx);
    edx = At<uint32_t>((edx + 0x244));
    L_0086E050:
    eax = At<uint32_t>(edx);
    if (!ZeroFlag()) goto L_0086E05F;
    edi = a1;
    if (At<uint32_t>((eax + 0xc)) == edi) goto L_0086E069;
    L_0086E05F:
    ecx = (ecx + 1);
    edx = (edx + 4);
    if ((int32_t)ecx < (int32_t)esi) goto L_0086E050;
    eax = (eax ^ eax);
    L_0086E069:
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
}
