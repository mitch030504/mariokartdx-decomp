// ---------------------------------------------------------------------------
// clGetRouterIP.cpp - B23-glue group "clGetRouterIP" (7 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clGetRouterIP.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F7C80 branches=3 indirect=0 residual=1 this=ecx
uint32_t clGetRouterIP__member_005F7C80(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    At<uint32_t>((self + 0x1c)) = (At<uint32_t>((self + 0x1c)) + 1);
    eax = At<uint32_t>((self + 0x1c));
    edx = (edx ^ edx);
    if ((int32_t)eax <= (int32_t)0x1e) goto L_005F7C9E;
    edx = 0xf;
    if ((int32_t)eax <= (int32_t)0x3c) goto L_005F7C9E;
    At<uint32_t>((self + 0x1c)) = 0;
    L_005F7C9E:
    edx = (edx | 0xf0);
    eax = (self + 0x36);
    edx = (4 << 4);
    self = 9;
    L_005F7CB0:
    esi = 0xf00;
    At<uint16_t>((eax + 0xffffffee)) = (edx & 0xFFFFu);
    At<uint16_t>(eax) = (esi & 0xFFFFu);
    At<uint16_t>((eax + 0x12)) = (edx & 0xFFFFu);
    eax = eax + 2;
    self = self - 1;
    if (!ZeroFlag()) goto L_005F7CB0;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D5B80 branches=0 indirect=0 residual=0
uint32_t clGetRouterIP__member_007D5B80()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    eax = (eax ^ eax);
    edi = (StackFrameBase() + 0xffffffe8);
    At<uint16_t>((StackFrameBase() + 0xffffffe8)) = (eax & 0xFFFFu);
    At<uint32_t>((StackFrameBase() + 0xffffffea)) = eax;
    At<uint32_t>((StackFrameBase() + 0xffffffee)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff2)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff6)) = eax;
    At<uint16_t>((StackFrameBase() + 0xfffffffa)) = (eax & 0xFFFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    clGetRouterIP__helper_00800240();
    edx = At<uint32_t>(g_sceneManager);
    eax = At<uint32_t>((edx + 0x14));
    ecx = edi;
    eax = eax + 0x1046;
    edx = 0x20;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    vswprintf_c_l_wrapper_0081EA60(eax, g_A09ED0, ecx);
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00800240 branches=4 indirect=0 residual=7
uint32_t clGetRouterIP__helper_00800240()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _p;

    (void)_p; // written only
    esi = (esi ^ esi);
    edx = ecx;
    if (!ZeroFlag()) goto L_00800250;
    esi = (ecx + 1);
    goto L_0080025F;
    L_00800250:
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * edx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    //? _r_esi = flags_inc_m(c, _r_esi, 4, 16u);
    if (!ZeroFlag()) goto L_00800250;
    L_0080025F:
    esi = esi - 1;
    At<uint32_t>(edi) = 0;
    if ((int32_t)esi < 0) goto L_00800291;
    goto L_00800270;
    L_00800270:
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edx = (3 >> 4);
    eax = (edx + (edx * 4));
    eax = (eax + eax);
    ecx = (ecx - eax);
    ecx = ecx - 0xf0;
    esi = esi - 1;
    At<uint16_t>(((edi + (esi * 2)) + 2)) = (ecx & 0xFFFFu);
    ecx = edx;
    if ((int32_t)esi >= 0) goto L_00800270;
    L_00800291:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00803A10 branches=2 indirect=0 residual=0
uint32_t clGetRouterIP__helper_00803A10()
{
    uint32_t eax;

    eax = At<uint32_t>(g_sequenceManager);
    if ((eax & eax) == 0) goto L_00803A27;
    eax = At<uint32_t>((eax + 0x3c));
    eax = (eax + 0xfffffffc);
    if (eax > 4) goto L_00803A27;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    L_00803A27:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00803E10 branches=0 indirect=1 residual=0 args=1
uint32_t clGetRouterIP__dtor_00A0DFB4(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, edi, 0x803e5a, 0x803e53, edx, 0x803e42, 0x803e3a, ecx, 0x803e2c, eax, 0xffffffff, edi, esi, StackFrameBase());
    return eax;
}
// @lift 00803E80 branches=0 indirect=1 residual=0
uint32_t clGetRouterIP__dtor_delete_00A0DFB4()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_94313C, ecx, 0x804108, edx, 0x8040fb, ecx, 0xffffffff, 0x8040ec, 0x2710, 1, 0x8040df, eax, 0x8040a5, eax, 0x804098, edi, 0x804084, g_9EE74C, eax, 0x804074, 0x80403e, ecx, eax, 0x804037, edx, eax, eax, 0, edi, esi, 0x64, 0x803ff7, ebx, eax, 0x803fed, g_9B0800, ecx, eax, 0, edi, esi, 0x64, 0x803fbe, edi, 0, esi, 0x803fb5, edi, g_EAB8A0, g_A10168, 0x51000, 0x803f9c, g_EAB8A0, g_A10178, esi, eax, 0x803f85, eax, eax, 0x803f74, esi, 0x803f4a, 0x803f00, edx, 0xffffffff, 0x803ee6, 0x803ed9, ecx, 0x803ecc, eax, 0xffffffff, 0x803ebd, 0x2710, 1, eax, edi, esi, ebx, eax, g_8F68D8, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00804130 branches=4 indirect=0 residual=1 args=1
uint32_t clGetRouterIP__vtable_init_00804130(uint32_t a0)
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
    ebx = (ebx ^ ebx);
    eax = (esi + 8);
    At<uint32_t>(esi) = ebx;
    At<uint8_t>((esi + 4)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x14)) = 0xf;
    At<uint8_t>(eax) = (ebx & 0xFFu);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    At<uint32_t>((esi + 0x24)) = ebx;
    At<uint32_t>((esi + 0x28)) = ebx;
    At<uint32_t>((eax + 0x10)) = ebx;
    if (At<uint32_t>((eax + 0x14)) < 0x10) goto L_00804180;
    eax = At<uint32_t>(eax);
    L_00804180:
    At<uint8_t>(eax) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x20, eax, edi, esi, ebx, ecx, eax, g_8F7EFE, 0xffffffff);
    edi = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edi;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    if (edi == ebx) goto L_008041B6;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    thread__vtable_init_00853610();
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    eax = (edi + 0x14);
    At<uint32_t>(edi) = g_A0DFB4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mutex__vtable_init_0084BCC0();
    At<uint16_t>((edi + 0x1c)) = (ebx & 0xFFFFu);
    goto L_008041B8;
    L_008041B6:
    edi = (edi ^ edi);
    L_008041B8:
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x28)) = edi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    PlaceHolder__vtable_init_00853730(edi);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008041D3;
    eax = edi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    thread_priority_init_008536B0();
    if (!ZeroFlag()) goto L_008041E5;
    L_008041D3:
    eax = 3;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    log_printf_va(g_A0DFA0);
    L_008041E5:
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
}
