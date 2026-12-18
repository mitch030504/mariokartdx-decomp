// ---------------------------------------------------------------------------
// clPlayData_Bookkeep.cpp - B23-glue group "clPlayData_Bookkeep" (8 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clPlayData_Bookkeep.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00471700 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_Bookkeep__vslot2_009B2A8C(uint32_t)
{
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, edi, 0x471715, edi, esi, StackFrameBase());
    return {};
}
// @lift 00471740 branches=0 indirect=0 residual=0
uint32_t clPlayData_Bookkeep__vtable_init_00471740()
{
    uint32_t esi;
    uint32_t edi;

    esi = (edi + 8);
    At<uint32_t>(edi) = g_9B2A8C;
    esi = esi;
    clPlayData_PlayerAmid__destroy(esi);
    At<uint32_t>(edi) = g_9B36B8;
    esi = Pop32();
    esi = esi;
    return {};
    return {};
    return {};
}
// @lift 00471E50 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_Bookkeep__dtor_009B2A8C(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x473c95, ecx, 0x473c5e, eax, 0x473c3f, 0x473c2e, 0x473bca, edx, 0x473bba, ecx, 0xe, 0x473ba2, esi, 0xffffffff, 0x473b8f, g_942E90, 0x473b2e, edx, eax, 0x473aff, ecx, ebx, g_9B2488, eax, 0x473adf, eax, eax, 0x473ab4, edx, ebx, g_9B2488, eax, 0x473a94, ecx, eax, 0x473a69, eax, ebx, g_9B2488, eax, 0x473a2f, ecx, ebx, g_9B2488, eax, 0x473a0f, eax, eax, 0x4739e4, edx, ebx, g_9B2488, eax, 0x4739c4, ecx, eax, 0x473999, eax, ebx, g_9B2488, 0x12, 0x473951, g_99CEA0, 0, 0x473920, 0x47390f, 0x473904, edx, 0xd, 0x4738f0, eax, 0x4738d4, ecx, eax, 0x4738a9, eax, 0x10, edx, eax, 0x47387f, ecx, eax, 0x473854, eax, 0x10, edx, eax, 0x47382e, ecx, eax, 0x473802, eax, 0x10, edx, eax, 0x4737de, ecx, eax, 0x4737b2, eax, 0x10, g_9B2488, eax, 0x47378e, edx, eax, 0x47375f, ecx, 0x10, eax, eax, 0x47373e, edx, eax, 0x47370c, ecx, 0x10, eax, eax, 0x4736ef, g_9B2A48, 0x4736ca, eax, 0x4736a4, eax, 0x47367e, eax, eax, 0x473653, edx, 0x10, ecx, eax, 0x47362f, eax, eax, 0x473604, edx, 0x10, ecx, eax, 0x4735de, eax, eax, 0x4735b2, edx, 0x10, g_9B2488, eax, 0x47358e, ecx, eax, 0x473562, eax, 0x10, g_9B2488, eax, 0x47353e, edx, eax, 0x473513, ecx, 0x10, g_9B2488, eax, 0x4734ef, eax, eax, 0x4734c4, edx, 0x10, ecx, eax, 0x47349e, eax, eax, 0x473472, edx, 0x10, g_9B2488, eax, 0x47344e, ecx, eax, 0x473422, eax, 0x10, g_9B2488, eax, 0x4733fe, edx, eax, 0x4733d2, ecx, 0x10, g_9B2488, eax, 0x4733ae, eax, eax, 0x473383, edx, 0x10, g_9B2488, eax, 0x47335f, ecx, eax, 0x473334, eax, 0x10, edx, eax, 0x47330e, ecx, eax, 0x4732dc, eax, 0x10, edx, eax, 0x4732b6, ecx, eax, 0x47328b, eax, 0x10, g_9B2488, eax, 0x473238, 0x47321e, edx, eax, 0x4731f3, ecx, 0x10, g_9B2488, eax, 0x4731a0, 0x473186, eax, eax, 0x47315b, edx, 0x10, g_9B2488, eax, 0x473108, 0x4730ee, ecx, eax, 0x4730c3, eax, 0x10, g_9B2488, eax, 0x473070, 0x473056, edx, eax, 0x47302b, ecx, 0x10, g_9B2488, eax, 0x472fd8, 0x472fbe, eax, eax, 0x472f8c, edx, 0x10, g_9B2488, eax, 0x472f39, 0x472f1f, ecx, eax, 0x472ef4, eax, 0x10, edx, eax, 0x472ed2, ecx, eax, 0x472ea7, eax, 0x10, edx, eax, 0x472e83, ecx, eax, 0x472e58, eax, 0x10, g_9B2488, eax, 0x472e34, edx, eax, 0x472e09, ecx, 0x10, g_9B2A3C, eax, 0x472df1, edx, eax, 0x472dc6, ecx, 0x10, g_9B2488, eax, 0x472da2, eax, eax, 0x472d77, edx, 0x10, ecx, eax, 0x472d53, eax, eax, 0x472d28, edx, 0x10, g_9B2488, eax, 0x472d07, g_9B2A48, 0x472ced, ecx, 0x472cd9, eax, 0x472cc3, edx, 0x472cab, ecx, 0x472c91, eax, 0x472c7e, edx, eax, 0x472c53, ecx, 0x10, eax, eax, 0x472c2e, edx, eax, 0x472bfc, ecx, 0x10, eax, eax, 0x472bdf, g_9B2A48, 0x472bba, eax, 0x472b94, eax, 0x472b6e, eax, eax, 0x472b42, edx, 0x10, ecx, eax, 0x472b1e, eax, eax, 0x472af2, edx, 0x10, g_9B2488, eax, 0x472ace, ecx, eax, 0x472aa2, eax, 0x10, g_9B2488, eax, 0x472a7e, edx, eax, 0x472a52, ecx, 0x10, g_9B2488, eax, 0x472a2e, eax, eax, 0x472a02, edx, 0x10, g_9B2488, eax, 0x4729de, ecx, eax, 0x4729b2, eax, 0x10, g_9B2488, eax, 0x47298e, edx, eax, 0x472962, ecx, 0x10, g_9B2488, eax, 0x47293e, eax, eax, 0x472912, edx, 0x10, g_9B2488, eax, 0x4728ee, ecx, eax, 0x4728c2, eax, 0x10, g_9B2488, eax, 0x47289e, edx, eax, 0x472871, ecx, 0x10, eax, eax, 0x47284e, edx, eax, 0x472821, ecx, 0x10, eax, eax, 0x4727fe, edx, eax, 0x4727d2, ecx, 0x10, g_9B2488, eax, 0x4727ae, eax, eax, 0x472782, edx, 0x10, ecx, eax, 0x47275e, eax, eax, 0x472732, edx, 0x10, g_9B2488, eax, 0x47270e, ecx, eax, 0x4726e3, eax, 0x10, edx, eax, 0x4726bf, ecx, eax, 0x472694, eax, 0x10, edx, eax, 0x47266e, ecx, eax, 0x472642, eax, 0x10, edx, eax, 0x47261e, ecx, eax, 0x4725f2, eax, 0x10, edx, eax, 0x4725ce, ecx, eax, 0x4725a2, eax, 0x10, g_9B2488, eax, 0x47257e, edx, eax, 0x472551, ecx, 0x10, eax, eax, 0x47252e, edx, eax, 0x472501, ecx, 0x10, eax, eax, 0x4724de, edx, eax, 0x4724ae, ecx, 0x10, eax, eax, 0x47244c, g_99CEA0, 0, 0x47241b, 0x472407, 0x4723fc, edx, 0xc, 0x4723c2, 0x4723ae, 0x4723a3, eax, 0xb, 0x472369, 0x472355, 0x47234a, ecx, 0xa, 0x472311, 0x4722fd, 0x4722f2, edx, 9, 0x4722b8, 0x4722a4, 0x472299, edx, 8, 0x47225f, 0x47224b, 0x472240, eax, 7, 0x472229, eax, 0x472214, 0x472200, 0x4721f5, edx, 6, 0x4721bb, 0x4721a7, 0x47219c, edx, 5, 0x472185, eax, 0x47216d, 0x472159, 0x47214e, ecx, 4, 0x472137, eax, 0x472122, 0x47210e, 0x472103, eax, 3, 0x4720ec, eax, 0x4720d1, 0x4720bd, 0x4720b2, edx, 2, 0x472078, 0x472064, 0x472059, eax, 1, 0x472042, eax, 0x47202d, 0x472019, 0x47200e, edx, 0, 0x471ff7, eax, 0x471fde, ecx, 4, 0x471fd2, 0x471fbe, 0x471fb3, eax, 3, 0x471f9c, g_99C714, 0x471f8e, 0x471f7a, 0x471f6f, edx, 2, 0x471f35, 0x471f21, 0x471f16, eax, 1, 0x471eff, eax, 0x471ee4, 0x471ed0, 0x471ec5, ecx, edx, eax, edi, esi, ebx, eax, g_90D094, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00473CC0 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_Bookkeep__dtor_delete_009B2A8C(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, 0x473e6a, 0x473e59, 0x473e3d, 0x473e31, eax, 0x473df7, 0x473de7, 0x473dc1, ecx, 0x473da9, eax, 0x473d98, 0x473d88, eax, 0x473d6b, g_9B2A40, 0x473d5d, 0x473d4c, 0x473d3d, 0x473d31, edx, eax, edi, esi, ebx, eax, g_909B88, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00893120 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_Bookkeep__create(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x893209, ebx, 4, 3, g_892D20, g_892D30, 0x8931db, 0x10, 0x8931c1, ebx, eax, 0x8931a5, 0x10, 0x89318b, edx, 0xffffffff, 0x89317d, eax, edi, esi, ebx, ecx, eax, g_90DC66, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00893320 branches=0 indirect=0 residual=0
uint32_t clPlayData_Bookkeep__record()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m8;
    uint32_t loc_m10;
    uint32_t loc_mC;

    ecx = (StackFrameBase() + 0xfffffff0);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    clPlayData_Bookkeep__create(eax);
    eax = (uint32_t)(int32_t)(int8_t)( At<uint8_t>((esi + 8)) );
    ecx = loc_m8;
    edi = loc_m10;
    edx = At<uint32_t>((esi + 4));
    eax = (eax ^ ecx);
    eax = (eax & 0xff);
    At<uint8_t>((esi + 8)) = (ecx & 0xFFu);
    ecx = (ecx ^ eax);
    eax = At<uint32_t>(esi);
    At<uint32_t>(esi) = edi;
    edi = loc_mC;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = edx;
    edx = At<uint32_t>((esi + 8));
    At<uint32_t>((esi + 4)) = edi;
    eax = edx;
    eax = (0x17 << 4);
    eax = ((uint32_t)((int32_t)0x1f >> 4));
    edi = edx;
    edi = (edi ^ ecx);
    eax = (8 << 4);
    edi = (edi & 0x100);
    eax = (eax ^ ecx);
    edi = (edi ^ edx);
    eax = (eax & 0x100);
    At<uint32_t>((esi + 8)) = edi;
    ecx = (ecx ^ eax);
    edi = (StackFrameBase() + 0xfffffff0);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    DefaultValueAllocator__vtable_init_00893280();
    eax = esi;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008943D0 branches=0 indirect=0 residual=0 args=2
uint32_t clPlayData_Bookkeep__helper_008943D0(uint32_t a0, uint32_t a1)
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
    At<uint32_t>((esi + 8)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x30, eax, edi, esi, ebx, eax, g_8FD2E8, 0xffffffff);
    bad_alloc__vtable_init_00894472();
    At<uint32_t>((esi + 4)) = eax;
    At<uint32_t>(eax) = eax;
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 4)) = eax;
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 8)) = eax;
    ecx = At<uint32_t>((esi + 4));
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    At<uint8_t>((ecx + 0x28)) = (eax & 0xFFu);
    edx = At<uint32_t>((esi + 4));
    At<uint8_t>((edx + 0x29)) = (eax & 0xFFu);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = (eax & 0xFFu);
    eax = a1;
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clPlayData_Bookkeep__helper_008948A0(eax);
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
// @lift 008948A0 branches=5 indirect=0 residual=1 args=1
uint32_t clPlayData_Bookkeep__helper_008948A0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    esi = eax;
    eax = At<uint32_t>((ebx + 4));
    eax = At<uint32_t>((eax + 4));
    edi = At<uint32_t>((esi + 4));
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_map_insert_00894930(eax, edi, edi, esi, ebx);
    At<uint32_t>((edi + 4)) = eax;
    ecx = At<uint32_t>((ebx + 8));
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((esi + 8)) = ecx;
    eax = At<uint32_t>((edx + 4));
    if (At<uint8_t>((eax + 0x29)) != 0) goto L_00894915;
    ecx = At<uint32_t>(eax);
    if (!ZeroFlag()) goto L_008948EA;
    ebx = ebx;
    L_008948E0:
    eax = ecx;
    ecx = At<uint32_t>(eax);
    if (At<uint8_t>((ecx + 0x29)) == 0) goto L_008948E0;
    L_008948EA:
    At<uint32_t>(edx) = eax;
    esi = At<uint32_t>((esi + 4));
    ecx = At<uint32_t>((esi + 4));
    eax = At<uint32_t>((ecx + 8));
    if (At<uint8_t>((eax + 0x29)) != 0) goto L_0089490B;
    goto L_00894900;
    L_00894900:
    ecx = eax;
    eax = At<uint32_t>((ecx + 8));
    if (At<uint8_t>((eax + 0x29)) == 0) goto L_00894900;
    L_0089490B:
    edi = Pop32();
    At<uint32_t>((esi + 8)) = ecx;
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00894915:
    At<uint32_t>(edx) = edx;
    esi = At<uint32_t>((esi + 4));
    edi = Pop32();
    At<uint32_t>((esi + 8)) = esi;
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
