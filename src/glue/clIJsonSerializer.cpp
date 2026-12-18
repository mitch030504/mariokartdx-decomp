// ---------------------------------------------------------------------------
// clIJsonSerializer.cpp - B23-glue group "clIJsonSerializer" (19 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clIJsonSerializer.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00485700 branches=0 indirect=1 residual=0 args=1
uint32_t clIJsonSerializer__vslot2_009B36B8(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, esi, StackFrameBase());
    return {};
}
// @lift 00485730 branches=0 indirect=0 residual=0
uint32_t clIJsonSerializer__vtable_init_00485730()
{
    uint32_t ecx;

    At<uint32_t>(ecx) = g_9B36B8;
    return {};
    return {};
    return {};
}
// @lift 005FF400 branches=0 indirect=0 residual=0
uint32_t clIJsonSerializer__helper_005FF400()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 0x14)) = ecx;
    edx = 0xf;
    At<uint32_t>((eax + 0x18)) = edx;
    At<uint8_t>((eax + 4)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x34)) = edx;
    At<uint32_t>((eax + 0x30)) = ecx;
    At<uint8_t>((eax + 0x20)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x50)) = edx;
    At<uint32_t>((eax + 0x4c)) = ecx;
    At<uint8_t>((eax + 0x3c)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x6c)) = edx;
    At<uint32_t>((eax + 0x68)) = ecx;
    At<uint8_t>((eax + 0x58)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x88)) = edx;
    At<uint32_t>((eax + 0x84)) = ecx;
    At<uint8_t>((eax + 0x74)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0xa4)) = edx;
    At<uint32_t>((eax + 0xa0)) = ecx;
    At<uint8_t>((eax + 0x90)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0xc0)) = edx;
    At<uint32_t>((eax + 0xbc)) = ecx;
    At<uint8_t>((eax + 0xac)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0xdc)) = edx;
    At<uint32_t>((eax + 0xd8)) = ecx;
    At<uint8_t>((eax + 0xc8)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0xf8)) = edx;
    At<uint32_t>((eax + 0xf4)) = ecx;
    At<uint8_t>((eax + 0xe4)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x114)) = edx;
    At<uint32_t>((eax + 0x110)) = ecx;
    At<uint8_t>((eax + 0x100)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x138)) = edx;
    At<uint32_t>((eax + 0x134)) = ecx;
    At<uint8_t>((eax + 0x124)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x15c)) = edx;
    At<uint32_t>((eax + 0x158)) = ecx;
    At<uint8_t>((eax + 0x148)) = (ecx & 0xFFu);
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00605880 branches=0 indirect=0 residual=0
uint32_t clIJsonSerializer__vtable_init_00605880()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = eax;
    ecx = ecx;
    clHttpRequestBase__vtable_init_00483740(esi);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = 0xffffffff;
    eax = (esi + 0x1150);
    ecx = (ecx ^ ecx);
    At<uint32_t>(esi) = g_9B615C;
    At<uint32_t>((esi + 0x1148)) = g_9B6170;
    At<uint32_t>((eax + 0x3c)) = ecx;
    At<uint32_t>((eax + 0x40)) = ecx;
    At<uint32_t>((eax + 0x44)) = ecx;
    At<uint32_t>((eax + 0x48)) = ecx;
    At<uint32_t>((eax + 0x4c)) = ecx;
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
    At<uint32_t>((eax + 0x28)) = ecx;
    At<uint32_t>((eax + 0x2c)) = ecx;
    At<uint32_t>((eax + 0x30)) = ecx;
    At<uint32_t>((eax + 0x34)) = ecx;
    At<uint32_t>((eax + 0x38)) = ecx;
    At<uint32_t>((eax + 0x50)) = ecx;
    eax = eax;
    ecx = ecx;
    memset(eax, ecx, 0x54);
    eax = esi;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00609510 branches=4 indirect=0 residual=1
uint32_t clIJsonSerializer__member_00609510()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ecx = ecx;
    edx = edx;
    esi = esi;
    operator_new(0x1c, esi);
    esi = (esi ^ esi);
    if (eax == esi) goto L_00609579;
    ecx = g_EAF4B4;
    At<uint32_t>(eax) = 0x24;
    At<uint32_t>((eax + 4)) = esi;
    At<uint32_t>((eax + 8)) = esi;
    At<uint32_t>((eax + 0xc)) = esi;
    At<uint32_t>((eax + 0x10)) = edi;
    At<uint32_t>((eax + 0x14)) = g_609580;
    At<uint32_t>((eax + 0x18)) = esi;
    if (ecx == esi) goto L_00609574;
    ecx = At<uint32_t>((ecx + 4));
    if (!ZeroFlag()) goto L_00609558;
    At<uint32_t>((ecx + 0x1200)) = eax;
    L_00609558:
    edx = At<uint32_t>((ecx + 0x1204));
    if (edx == esi) goto L_0060956E;
    At<uint32_t>((edx + 0xc)) = eax;
    edx = At<uint32_t>((ecx + 0x1204));
    At<uint32_t>((eax + 8)) = edx;
    L_0060956E:
    At<uint32_t>((ecx + 0x1204)) = eax;
    L_00609574:
    At<uint32_t>((edi + 0x50)) = eax;
    esi = Pop32();
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_00609579:
    At<uint32_t>((edi + 0x50)) = esi;
    esi = Pop32();
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006FC7B0 branches=0 indirect=1 residual=0 args=20
uint32_t clIJsonSerializer__member_006FC7B0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, eax, 0x6fc884, edx, 0x6fc86a, g_9B07B4, 1, 1, ebx, 0x6fc846, 0x6fc815, edx, ebx, 0xffffffff, 0x6fc803, ecx, ebx, 0xffffffff, 0x6fc7e6, edi, eax, edi, esi, ebx, eax, g_910410, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 006FC8C0 branches=0 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_006FC8C0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clHttpRequestBase__vtable_init_00483740(esi, eax, esi, ebx, eax, g_914A10, 0xffffffff);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    eax = (eax | 0xffffffff);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = eax;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    ecx = (esi + 0x1158);
    At<uint32_t>(esi) = g_9ED80C;
    At<uint32_t>((esi + 0x1148)) = g_9ED820;
    At<uint32_t>((esi + 0x1150)) = eax;
    At<uint32_t>((esi + 0x1154)) = eax;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (esi + 0x1174);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    std_string_assign(g_99CEA0, ebx);
    At<uint32_t>((esi + 0x1190)) = ebx;
    At<uint32_t>((esi + 0x1194)) = ebx;
    At<uint32_t>((esi + 0x1198)) = ebx;
    At<uint32_t>((esi + 0x119c)) = ebx;
    At<uint32_t>((esi + 0x11a0)) = ebx;
    At<uint32_t>((esi + 0x11a4)) = ebx;
    At<uint32_t>((esi + 0x11a8)) = ebx;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    mem_copy_006FCA70(esi);
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006FD1F0 branches=23 indirect=0 residual=0
uint32_t clIJsonSerializer__vtable_init_006FD1F0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8, eax, esi, ebx, ecx, eax, g_91753D, 0xffffffff);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    if ((eax & eax) == 0) goto L_006FD238;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD23A;
    L_006FD238:
    eax = (eax ^ eax);
    L_006FD23A:
    At<uint32_t>(edi) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    if ((eax & eax) == 0) goto L_006FD25F;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD261;
    L_006FD25F:
    eax = (eax ^ eax);
    L_006FD261:
    At<uint32_t>((edi + 4)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 2;
    if ((eax & eax) == 0) goto L_006FD287;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD289;
    L_006FD287:
    eax = (eax ^ eax);
    L_006FD289:
    At<uint32_t>((edi + 8)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 3;
    if ((eax & eax) == 0) goto L_006FD2AF;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD2B1;
    L_006FD2AF:
    eax = (eax ^ eax);
    L_006FD2B1:
    At<uint32_t>((edi + 0xc)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 4;
    if ((eax & eax) == 0) goto L_006FD2D7;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD2D9;
    L_006FD2D7:
    eax = (eax ^ eax);
    L_006FD2D9:
    At<uint32_t>((edi + 0x10)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 5;
    if ((eax & eax) == 0) goto L_006FD2FF;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD301;
    L_006FD2FF:
    eax = (eax ^ eax);
    L_006FD301:
    At<uint32_t>((edi + 0x14)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x18c0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 6;
    if ((eax & eax) == 0) goto L_006FD327;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00706BA0(eax);
    goto L_006FD329;
    L_006FD327:
    eax = (eax ^ eax);
    L_006FD329:
    At<uint32_t>((edi + 0x18)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x18c0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 7;
    if ((eax & eax) == 0) goto L_006FD34F;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00706BA0(eax);
    goto L_006FD351;
    L_006FD34F:
    eax = (eax ^ eax);
    L_006FD351:
    At<uint32_t>((edi + 0x1c)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1290);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 8;
    if ((eax & eax) == 0) goto L_006FD377;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00705130(eax);
    goto L_006FD379;
    L_006FD377:
    eax = (eax ^ eax);
    L_006FD379:
    At<uint32_t>((edi + 0x20)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1180);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 9;
    if ((eax & eax) == 0) goto L_006FD39F;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_007118B0(eax);
    goto L_006FD3A1;
    L_006FD39F:
    eax = (eax ^ eax);
    L_006FD3A1:
    At<uint32_t>((edi + 0x24)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1400);
    ebx = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = ebx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xa;
    if ((ebx & ebx) == 0) goto L_006FD3F8;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clHttpRequestBase__vtable_init_00483740(ebx);
    At<uint32_t>((ebx + 0x1148)) = g_9B36B8;
    At<uint32_t>((ebx + 0x114c)) = 0xffffffff;
    esi = (ebx + 0x1150);
    At<uint32_t>(ebx) = g_9EDCA4;
    At<uint32_t>((ebx + 0x1148)) = g_9EDCB8;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    update_record_ctor();
    goto L_006FD3FA;
    L_006FD3F8:
    ebx = (ebx ^ ebx);
    L_006FD3FA:
    At<uint32_t>((edi + 0x28)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1160);
    esi = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = esi;
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xb;
    if (esi == ebx) goto L_006FD45A;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clHttpRequestBase__vtable_init_00483740(esi);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = 0xffffffff;
    At<uint32_t>(esi) = g_9EDD30;
    At<uint32_t>((esi + 0x1148)) = g_9EDD44;
    At<uint32_t>((esi + 0x1150)) = ebx;
    At<uint32_t>((esi + 0x1154)) = ebx;
    At<uint32_t>((esi + 0x1158)) = ebx;
    goto L_006FD45C;
    L_006FD45A:
    esi = (esi ^ esi);
    L_006FD45C:
    At<uint32_t>((edi + 0x2c)) = esi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xc;
    if (eax == ebx) goto L_006FD482;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD484;
    L_006FD482:
    eax = (eax ^ eax);
    L_006FD484:
    At<uint32_t>((edi + 0x30)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1440);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xd;
    if (eax == ebx) goto L_006FD4AA;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00713470(eax);
    goto L_006FD4AC;
    L_006FD4AA:
    eax = (eax ^ eax);
    L_006FD4AC:
    At<uint32_t>((edi + 0x34)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1290);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xe;
    if (eax == ebx) goto L_006FD4D2;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00705130(eax);
    goto L_006FD4D4;
    L_006FD4D2:
    eax = (eax ^ eax);
    L_006FD4D4:
    At<uint32_t>((edi + 0x38)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x11b0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xf;
    if (eax == ebx) goto L_006FD4FA;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FC8C0(eax);
    goto L_006FD4FC;
    L_006FD4FA:
    eax = (eax ^ eax);
    L_006FD4FC:
    At<uint32_t>((edi + 0x3c)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x11a8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x10;
    if (eax == ebx) goto L_006FD523;
    esi = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00605880();
    goto L_006FD525;
    L_006FD523:
    eax = (eax ^ eax);
    L_006FD525:
    At<uint32_t>((edi + 0x40)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x18c0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x11;
    if (eax == ebx) goto L_006FD54B;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00706BA0(eax);
    goto L_006FD54D;
    L_006FD54B:
    eax = (eax ^ eax);
    L_006FD54D:
    At<uint32_t>((edi + 0x44)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x18c0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x12;
    if (eax == ebx) goto L_006FD573;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00706BA0(eax);
    goto L_006FD575;
    L_006FD573:
    eax = (eax ^ eax);
    L_006FD575:
    At<uint32_t>((edi + 0x48)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x14b0);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x13;
    if (eax == ebx) goto L_006FD59C;
    esi = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_00701B00();
    goto L_006FD59E;
    L_006FD59C:
    eax = (eax ^ eax);
    L_006FD59E:
    At<uint32_t>((edi + 0x4c)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x14;
    if (eax == ebx) goto L_006FD5C4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD5C6;
    L_006FD5C4:
    eax = (eax ^ eax);
    L_006FD5C6:
    At<uint32_t>((edi + 0x50)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x13b8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x15;
    if (eax == ebx) goto L_006FD5EC;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clIJsonSerializer__vtable_init_006FE720(eax);
    goto L_006FD5EE;
    L_006FD5EC:
    eax = (eax ^ eax);
    L_006FD5EE:
    At<uint32_t>((edi + 0x54)) = eax;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    operator_new(0x1158);
    esi = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = esi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x16;
    if (esi == ebx) goto L_006FD64E;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clHttpRequestBase__vtable_init_00483740(esi);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = 0xffffffff;
    At<uint32_t>(esi) = g_9B6180;
    At<uint32_t>((esi + 0x1148)) = g_9B6194;
    At<uint32_t>((edi + 0x58)) = esi;
    eax = edi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_006FD64E:
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0x58)) = eax;
    eax = edi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006FE520 branches=0 indirect=1 residual=0
uint32_t clIJsonSerializer__helper_006FE520()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, ecx, esi, 0x6fe5db, 0x6fe5cb, eax, 0x6fe5ab, esi, ecx, 0x6fe599, ebx, 0x6fe566, edx, 0x6fe547, edi, ebx, edi, esi, ecx, StackFrameBase());
    return eax;
}
// @lift 006FE720 branches=1 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_006FE720(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    edi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpRequestBase__vtable_init_00483740(edi, eax, edi, esi, ebx, eax, g_914984, 0xffffffff);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    At<uint32_t>((edi + 0x1148)) = g_9B36B8;
    At<uint32_t>((edi + 0x114c)) = 0xffffffff;
    At<uint32_t>(edi) = g_9EDBA0;
    At<uint32_t>((edi + 0x1148)) = g_9EDBB4;
    eax = 0xf;
    At<uint32_t>((edi + 0x1170)) = eax;
    At<uint32_t>((edi + 0x116c)) = ebx;
    At<uint8_t>((edi + 0x115c)) = (ebx & 0xFFu);
    At<uint32_t>((edi + 0x1194)) = eax;
    At<uint32_t>((edi + 0x1190)) = ebx;
    At<uint8_t>((edi + 0x1180)) = (ebx & 0xFFu);
    At<uint32_t>((edi + 0x11c4)) = eax;
    At<uint32_t>((edi + 0x11c0)) = ebx;
    At<uint8_t>((edi + 0x11b0)) = (ebx & 0xFFu);
    At<uint32_t>((edi + 0x11ec)) = eax;
    At<uint32_t>((edi + 0x11e8)) = ebx;
    At<uint8_t>((edi + 0x11d8)) = (ebx & 0xFFu);
    esi = (edi + 0x1200);
    At<uint32_t>((esi + 0x14)) = eax;
    At<uint32_t>((esi + 0x10)) = ebx;
    At<uint8_t>(esi) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x30)) = eax;
    At<uint32_t>((esi + 0x2c)) = ebx;
    At<uint8_t>((esi + 0x1c)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x4c)) = eax;
    At<uint32_t>((esi + 0x48)) = ebx;
    At<uint8_t>((esi + 0x38)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x68)) = eax;
    At<uint32_t>((esi + 0x64)) = ebx;
    At<uint8_t>((esi + 0x54)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x84)) = eax;
    At<uint32_t>((esi + 0x80)) = ebx;
    At<uint8_t>((esi + 0x70)) = (ebx & 0xFFu);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 5;
    ecx = (edi + 0x1328);
    At<uint32_t>((edi + 0x1310)) = ebx;
    At<uint32_t>((edi + 0x1314)) = ebx;
    At<uint32_t>((edi + 0x1318)) = 3;
    At<uint32_t>((edi + 0x1320)) = ebx;
    At<uint32_t>((edi + 0x1324)) = ebx;
    At<uint32_t>((ecx + 0x14)) = eax;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (edi + 0x1344);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 6;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (edi + 0x1360);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 7;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    eax = 0xf;
    At<uint32_t>((edi + 0x1390)) = eax;
    At<uint32_t>((edi + 0x138c)) = ebx;
    At<uint8_t>((edi + 0x137c)) = (ebx & 0xFFu);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 9;
    ecx = (edi + 0x1398);
    At<uint32_t>((ecx + 0x14)) = eax;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 0xa;
    ecx = (edi + 0x11d8);
    At<uint16_t>((edi + 0x13b4)) = (ebx & 0xFFFFu);
    At<uint8_t>((edi + 0x13b6)) = (ebx & 0xFFu);
    At<uint32_t>((ecx + 0x10)) = ebx;
    if (At<uint32_t>((ecx + 0x14)) < 0x10) goto L_006FE8D5;
    eax = At<uint32_t>(ecx);
    goto L_006FE8D7;
    L_006FE8D5:
    eax = ecx;
    L_006FE8D7:
    At<uint8_t>(eax) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    At<uint32_t>((edi + 0x11f4)) = ebx;
    At<uint32_t>((edi + 0x11f8)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_00000000000000000000_00605750();
    eax = edi;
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
// @lift 00701B00 branches=0 indirect=0 residual=0
uint32_t clIJsonSerializer__vtable_init_00701B00()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = eax;
    ecx = ecx;
    clHttpRequestBase__vtable_init_00483740(esi);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = 0xffffffff;
    At<uint32_t>(esi) = g_9EDC38;
    At<uint32_t>((esi + 0x1148)) = g_9EDC4C;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x1160)) = eax;
    ecx = 0xf;
    At<uint32_t>((esi + 0x1164)) = ecx;
    At<uint8_t>((esi + 0x1150)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x117c)) = eax;
    At<uint32_t>((esi + 0x1180)) = ecx;
    At<uint8_t>((esi + 0x116c)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x119c)) = eax;
    At<uint32_t>((esi + 0x11a0)) = ecx;
    At<uint8_t>((esi + 0x118c)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x11b8)) = eax;
    At<uint32_t>((esi + 0x11bc)) = ecx;
    At<uint8_t>((esi + 0x11a8)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x11d4)) = eax;
    At<uint32_t>((esi + 0x11d8)) = ecx;
    At<uint8_t>((esi + 0x11c4)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x1204)) = eax;
    At<uint32_t>((esi + 0x1208)) = ecx;
    At<uint8_t>((esi + 0x11f4)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x1220)) = eax;
    At<uint32_t>((esi + 0x1224)) = ecx;
    At<uint8_t>((esi + 0x1210)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x1324)) = eax;
    At<uint32_t>((esi + 0x1328)) = eax;
    At<uint32_t>((esi + 0x132c)) = eax;
    eax = (esi + 0x1334);
    eax = eax;
    ecx = ecx;
    clIJsonSerializer__helper_005FF400();
    eax = esi;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00705130 branches=0 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_00705130(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    edi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpRequestBase__vtable_init_00483740(edi, eax, edi, esi, ebx, ecx, eax, g_9148CF, 0xffffffff);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    At<uint32_t>((edi + 0x1148)) = g_9B36B8;
    At<uint32_t>((edi + 0x114c)) = 0xffffffff;
    esi = (edi + 0x1150);
    At<uint32_t>(edi) = g_9EDC5C;
    At<uint32_t>((edi + 0x1148)) = g_9EDC70;
    eax = 0xf;
    At<uint32_t>((esi + 0x34)) = eax;
    At<uint32_t>((esi + 0x30)) = ebx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = esi;
    At<uint8_t>((esi + 0x20)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x50)) = eax;
    At<uint32_t>((esi + 0x4c)) = ebx;
    At<uint8_t>((esi + 0x3c)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x6c)) = eax;
    At<uint32_t>((esi + 0x68)) = ebx;
    At<uint8_t>((esi + 0x58)) = (ebx & 0xFFu);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_std_string_assign_007050E0();
    At<uint32_t>((edi + 0x11c8)) = ebx;
    At<uint32_t>((edi + 0x11cc)) = ebx;
    At<uint32_t>((edi + 0x11d0)) = ebx;
    eax = 0xf;
    At<uint32_t>((edi + 0x11ec)) = eax;
    At<uint32_t>((edi + 0x11e8)) = ebx;
    At<uint8_t>((edi + 0x11d8)) = (ebx & 0xFFu);
    At<uint32_t>((edi + 0x1208)) = eax;
    At<uint32_t>((edi + 0x1204)) = ebx;
    At<uint8_t>((edi + 0x11f4)) = (ebx & 0xFFu);
    At<uint32_t>((edi + 0x1280)) = ebx;
    At<uint32_t>((edi + 0x1284)) = ebx;
    At<uint32_t>((edi + 0x1288)) = ebx;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 8;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clIJsonSerializer__helper_007053A0(edi);
    eax = edi;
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
// @lift 007053A0 branches=0 indirect=1 residual=0 args=1
uint32_t clIJsonSerializer__helper_007053A0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9434BC, ecx, eax, 0x70540b, eax, edx, 0x7053f1, 0x7053db, esi, ecx, edi, 0x7053b4, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00705430 branches=0 indirect=0 residual=0
uint32_t clIJsonSerializer__member_00705430()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    clIJsonSerializer__helper_007053A0(edi);
    eax = At<uint32_t>((esi + 8));
    At<uint32_t>((edi + 0x1158)) = eax;
    ecx = At<uint32_t>((esi + 0xc));
    edx = (esi + 0x20);
    At<uint32_t>((edi + 0x115c)) = ecx;
    ecx = (edi + 0x1170);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    msg_invalid_string_position_004047D0(edx, 0, 0xffffffff);
    eax = At<uint32_t>((esi + 0x10));
    ecx = (esi + 0x3c);
    ecx = (edi + 0x118c);
    At<uint32_t>((edi + 0x1160)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    msg_invalid_string_position_004047D0(ecx, 0, 0xffffffff);
    edx = At<uint32_t>(esi);
    ecx = (esi + 0x58);
    At<uint32_t>((edi + 0x1150)) = edx;
    eax = At<uint32_t>((esi + 4));
    ecx = (edi + 0x11a8);
    At<uint32_t>((edi + 0x1154)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    msg_invalid_string_position_004047D0(ecx, 0, 0xffffffff);
    edx = At<uint32_t>((esi + 0x14));
    At<uint32_t>((edi + 0x1164)) = edx;
    eax = At<uint32_t>((esi + 0x18));
    At<uint32_t>((edi + 0x1168)) = eax;
    ecx = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((edi + 0x116c)) = ecx;
    ecx = (edi + 0x1148);
    At<uint32_t>((edi + 0x18)) = 0;
    At<uint32_t>((edi + 0x14)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    msg_1812_00484360(g_9ED8C0, 1, 1, 0);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00706AB0 branches=2 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__append_record_00706AB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    ebx = a0;
    edi = ecx;
    if (eax == ebx) goto L_00706B08;
    esi = (eax + 0x20);
    L_00706AC2:
    eax = (esi + 0xffffffe0);
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_invalid_string_position_004047D0(eax, 0, 0xffffffff, esi, edi, ebx);
    ecx = At<uint32_t>((esi + 0xfffffffc));
    At<uint32_t>((edi + 0x1c)) = ecx;
    edx = At<uint32_t>(esi);
    At<uint32_t>((edi + 0x20)) = edx;
    eax = At<uint32_t>((esi + 4));
    At<uint32_t>((edi + 0x24)) = eax;
    ecx = At<uint32_t>((esi + 8));
    At<uint32_t>((edi + 0x28)) = ecx;
    edx = At<uint32_t>((esi + 0x10));
    At<uint32_t>((edi + 0x30)) = edx;
    eax = At<uint32_t>((esi + 0x14));
    At<uint32_t>((edi + 0x34)) = eax;
    fp0 = At<double>((esi + 0x18));
    esi = (esi + 0x40);
    At<double>((edi + 0x38)) = fp0;
    ecx = (esi + 0xffffffe0);
    edi = (edi + 0x40);
    if (ecx != ebx) goto L_00706AC2;
    esi = Pop32();
    L_00706B08:
    eax = edi;
    edi = Pop32();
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
// @lift 00706BA0 branches=0 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_00706BA0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpRequestBase__vtable_init_00483740(esi, eax, edi, esi, ebx, ecx, eax, g_91483B, 0xffffffff);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    eax = (eax | 0xffffffff);
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = eax;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    ecx = (esi + 0x1160);
    At<uint32_t>(esi) = g_9EDC80;
    At<uint32_t>((esi + 0x1148)) = g_9EDC94;
    At<uint32_t>((esi + 0x1150)) = eax;
    At<uint32_t>((esi + 0x1154)) = ebx;
    At<uint32_t>((esi + 0x1158)) = ebx;
    At<uint32_t>((esi + 0x115c)) = ebx;
    edi = 0xf;
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (esi + 0x117c);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (esi + 0x1198);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 3;
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (esi + 0x11b4);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    ecx = (esi + 0x11d0);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 5;
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    At<uint32_t>((esi + 0x1288)) = edi;
    At<uint32_t>((esi + 0x1284)) = ebx;
    At<uint8_t>((esi + 0x1274)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x12a4)) = edi;
    At<uint32_t>((esi + 0x12a0)) = ebx;
    At<uint8_t>((esi + 0x1290)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x12c0)) = edi;
    At<uint32_t>((esi + 0x12bc)) = ebx;
    At<uint8_t>((esi + 0x12ac)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x12dc)) = edi;
    At<uint32_t>((esi + 0x12d8)) = ebx;
    At<uint8_t>((esi + 0x12c8)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x131c)) = edi;
    At<uint32_t>((esi + 0x1318)) = ebx;
    At<uint8_t>((esi + 0x1308)) = (ebx & 0xFFu);
    eax = (esi + 0x1328);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    string_array9_default_init_0046ED10();
    At<uint32_t>((esi + 0x1618)) = ebx;
    At<uint32_t>((esi + 0x161c)) = ebx;
    At<uint32_t>((esi + 0x1620)) = ebx;
    At<uint32_t>((esi + 0x1628)) = ebx;
    At<uint32_t>((esi + 0x162c)) = ebx;
    At<uint32_t>((esi + 0x1630)) = ebx;
    At<uint32_t>((esi + 0x1638)) = ebx;
    At<uint32_t>((esi + 0x163c)) = ebx;
    At<uint32_t>((esi + 0x1640)) = ebx;
    At<uint32_t>((esi + 0x1648)) = ebx;
    At<uint32_t>((esi + 0x164c)) = ebx;
    At<uint32_t>((esi + 0x1650)) = ebx;
    At<uint32_t>((esi + 0x1658)) = ebx;
    At<uint32_t>((esi + 0x165c)) = ebx;
    At<uint32_t>((esi + 0x1660)) = ebx;
    At<uint32_t>((esi + 0x168c)) = ebx;
    At<uint32_t>((esi + 0x1690)) = ebx;
    At<uint32_t>((esi + 0x1694)) = ebx;
    At<uint32_t>((esi + 0x169c)) = ebx;
    At<uint32_t>((esi + 0x16a0)) = ebx;
    At<uint32_t>((esi + 0x16a4)) = ebx;
    At<uint32_t>((esi + 0x16ac)) = ebx;
    At<uint32_t>((esi + 0x16b0)) = ebx;
    At<uint32_t>((esi + 0x16b4)) = ebx;
    At<uint32_t>((esi + 0x16bc)) = ebx;
    At<uint32_t>((esi + 0x16c0)) = ebx;
    At<uint32_t>((esi + 0x16c4)) = ebx;
    At<uint32_t>((esi + 0x16cc)) = ebx;
    At<uint32_t>((esi + 0x16d0)) = ebx;
    At<uint32_t>((esi + 0x16d4)) = ebx;
    At<uint32_t>((esi + 0x16dc)) = ebx;
    At<uint32_t>((esi + 0x16e0)) = ebx;
    At<uint32_t>((esi + 0x16e4)) = ebx;
    eax = (esi + 0x16f0);
    ecx = (eax + 0x10);
    At<uint32_t>((ecx + 0x14)) = edi;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 0x15;
    At<uint32_t>(eax) = ebx;
    At<uint32_t>((eax + 4)) = ebx;
    At<uint32_t>((eax + 8)) = ebx;
    At<uint32_t>((eax + 0xc)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, ebx);
    At<uint32_t>((esi + 0x1734)) = edi;
    At<uint32_t>((esi + 0x1730)) = ebx;
    At<uint8_t>((esi + 0x1720)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x1750)) = edi;
    At<uint32_t>((esi + 0x174c)) = ebx;
    At<uint8_t>((esi + 0x173c)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x17dc)) = edi;
    At<uint32_t>((esi + 0x17d8)) = ebx;
    At<uint8_t>((esi + 0x17c8)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x17f8)) = edi;
    At<uint32_t>((esi + 0x17f4)) = ebx;
    At<uint8_t>((esi + 0x17e4)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x1870)) = ebx;
    At<uint32_t>((esi + 0x1874)) = ebx;
    At<uint32_t>((esi + 0x1878)) = ebx;
    At<uint32_t>((esi + 0x1880)) = ebx;
    At<uint32_t>((esi + 0x1884)) = ebx;
    At<uint32_t>((esi + 0x1888)) = ebx;
    At<uint32_t>((esi + 0x1890)) = ebx;
    At<uint32_t>((esi + 0x1894)) = ebx;
    At<uint32_t>((esi + 0x1898)) = ebx;
    At<uint32_t>((esi + 0x18a0)) = ebx;
    At<uint32_t>((esi + 0x18a4)) = ebx;
    At<uint32_t>((esi + 0x18a8)) = ebx;
    At<uint32_t>((esi + 0x18b0)) = ebx;
    At<uint32_t>((esi + 0x18b4)) = ebx;
    At<uint32_t>((esi + 0x18b8)) = ebx;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 0x1d;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    json_serializer_strings_init(esi);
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
// @lift 00707380 branches=0 indirect=1 residual=0 args=1
uint32_t json_serializer_strings_init(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9434BC, ecx, 0x707776, 0x70776b, g_99CEA0, edi, 0x7076f5, eax, 0x7076e2, eax, edx, 0x7075a5, eax, 0x707592, eax, edx, 0x70748e, 0x707483, g_99CEA0, edi, 0x707442, 0x70742a, esi, ecx, edi, 0x707403, g_99CEA0, edi, 0x7073f2, g_99CEA0, edi, 0x7073e1, g_99CEA0, edi, 0x7073d0, g_99CEA0, edi, 0x7073bf, g_99CEA0, edi, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 007118B0 branches=0 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_007118B0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = a0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    clHttpRequestBase__vtable_init_00483740(esi, eax, esi, eax, g_914684, 0xffffffff);
    eax = (eax ^ eax);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    At<uint32_t>((esi + 0x1148)) = g_9B36B8;
    At<uint32_t>((esi + 0x114c)) = 0xffffffff;
    At<uint32_t>(esi) = g_9EDCE8;
    At<uint32_t>((esi + 0x1148)) = g_9EDCFC;
    At<uint32_t>((esi + 0x1150)) = eax;
    At<uint32_t>((esi + 0x1154)) = eax;
    At<uint32_t>((esi + 0x1158)) = eax;
    ecx = (esi + 0x1160);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = eax;
    At<uint8_t>(ecx) = (eax & 0xFFu);
    eax = eax;
    ecx = ecx;
    esi = esi;
    std_string_assign(g_99CEA0, eax);
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00713470 branches=0 indirect=0 residual=0 args=1
uint32_t clIJsonSerializer__vtable_init_00713470(uint32_t a0)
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
    edi = a0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    clHttpRequestBase__vtable_init_00483740(edi, eax, edi, esi, eax, g_914644, 0xffffffff);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    At<uint32_t>((edi + 0x1148)) = g_9B36B8;
    At<uint32_t>((edi + 0x114c)) = 0xffffffff;
    esi = (edi + 0x1150);
    eax = esi;
    At<uint32_t>(edi) = g_9EDD54;
    At<uint32_t>((edi + 0x1148)) = g_9EDD68;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    string_array9_default_init_0046ED10();
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((edi + 0x14)) = 1;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    playdata_json_member_copy();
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
}
