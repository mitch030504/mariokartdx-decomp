// ---------------------------------------------------------------------------
// wstring.cpp - B23-glue group "wstring" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/wstring.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00468520 branches=10 indirect=0 residual=3
uint32_t wstring_equals_two_constants_00468520()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = g_EC2A14;
    eax = edi;
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) ^ (edx & 0xFFu)) & 0xFFu);
    esi = (eax + 2);
    L_00468535:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_00468535;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    if (eax == esi) goto L_004685F8;
    eax = g_9B2228;
    ecx = g_9B222C;
    edx = g_9B2230;
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = eax;
    eax = g_9B2234;
    At<uint32_t>((StackFrameBase() + 0xffffffe0)) = ecx;
    ecx = g_9B2238;
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = edx;
    edx = g_9B223C;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = 0;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = 0;
    ecx = (StackFrameBase() + 0xffffffec);
    eax = edi;
    L_00468591:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_004685B7;
    if (((edx & 0xFFFFu) & (edx & 0xFFFFu)) == 0) goto L_004685B3;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_004685B7;
    eax = (eax + 4);
    ecx = (ecx + 4);
    if (!ZeroFlag()) goto L_00468591;
    L_004685B3:
    esi = (esi ^ esi);
    goto L_004685BC;
    L_004685B7:
    esi = esi - esi - (CarryFlag() ? 1 : 0);
    esi = esi - 0xffffffff - (CarryFlag() ? 1 : 0);
    L_004685BC:
    ecx = (StackFrameBase() + 0xffffffdc);
    eax = edi;
    L_004685C1:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_004685E7;
    if (((edx & 0xFFFFu) & (edx & 0xFFFFu)) == 0) goto L_004685E3;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_004685E7;
    eax = (eax + 4);
    ecx = ecx + 4;
    if (!ZeroFlag()) goto L_004685C1;
    L_004685E3:
    eax = (eax ^ eax);
    goto L_004685EC;
    L_004685E7:
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = eax - 0xffffffff - (CarryFlag() ? 1 : 0);
    L_004685EC:
    edx = (edx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) | (eax & 0xFFu)) & 0xFFu);
    L_004685F8:
    eax = (eax ^ eax);
    edi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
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
// @lift 00468610 branches=6 indirect=0 residual=2
uint32_t wstring_equals_constant_00468610()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = g_EC2A14;
    ecx = eax;
    ebx = (ebx ^ ebx);
    esi = (ecx + 2);
    L_00468624:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_00468624;
    ecx = ecx - esi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if (ecx == esi) goto L_00468695;
    ecx = g_9B2234;
    edx = g_9B2238;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    ecx = g_9B223C;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = ebx;
    ecx = (StackFrameBase() + 0xffffffec);
    L_00468656:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_00468685;
    if ((edx & 0xFFFFu) == 0) goto L_00468678;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_00468685;
    eax = (eax + 4);
    ecx = (ecx + 4);
    if (!ZeroFlag()) goto L_00468656;
    L_00468678:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_00468685:
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = eax - 0xffffffff - (CarryFlag() ? 1 : 0);
    esi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_00468695:
    esi = Pop32();
    eax = (eax & ~0xFFu) | ((ebx & 0xFFu) & 0xFFu);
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
// @lift 00469640 branches=1 indirect=0 residual=0
uint32_t wstring_triple_move_00469640()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = eax;
    if (esi == edi) goto L_00469668;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    std_vector_wstring_destroy_00469670(esi);
    eax = At<uint32_t>(edi);
    At<uint32_t>(esi) = eax;
    ecx = At<uint32_t>((edi + 4));
    At<uint32_t>((esi + 4)) = ecx;
    edx = At<uint32_t>((edi + 8));
    eax = (eax ^ eax);
    At<uint32_t>((esi + 8)) = edx;
    At<uint32_t>(edi) = eax;
    At<uint32_t>((edi + 4)) = eax;
    At<uint32_t>((edi + 8)) = eax;
    eax = esi;
    L_00469668:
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
