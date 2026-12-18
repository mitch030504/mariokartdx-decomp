// ---------------------------------------------------------------------------
// utf16.cpp - B23-glue group "utf16" (14 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/utf16.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004686A0 branches=6 indirect=0 residual=2
uint32_t utf16_pair_copy_004686A0()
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
    L_004686B4:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_004686B4;
    ecx = ecx - esi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if (ecx == esi) goto L_00468725;
    ecx = g_9B2240;
    edx = g_9B2244;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    ecx = g_9B2248;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = ebx;
    ecx = (StackFrameBase() + 0xffffffec);
    L_004686E6:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_00468715;
    if ((edx & 0xFFFFu) == 0) goto L_00468708;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_00468715;
    eax = (eax + 4);
    ecx = (ecx + 4);
    if (!ZeroFlag()) goto L_004686E6;
    L_00468708:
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
    L_00468715:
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
    L_00468725:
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
// @lift 00468730 branches=6 indirect=0 residual=2
uint32_t utf16_pair_copy_00468730()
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
    L_00468744:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_00468744;
    ecx = ecx - esi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if (ecx == esi) goto L_004687B5;
    ecx = g_9B224C;
    edx = g_9B2250;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    ecx = g_9B2254;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = ebx;
    ecx = (StackFrameBase() + 0xffffffec);
    L_00468776:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_004687A5;
    if ((edx & 0xFFFFu) == 0) goto L_00468798;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_004687A5;
    eax = (eax + 4);
    ecx = (ecx + 4);
    if (!ZeroFlag()) goto L_00468776;
    L_00468798:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((SignFlag() == OverflowFlag())) ? 1 : 0 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_004687A5:
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = eax - 0xffffffff - (CarryFlag() ? 1 : 0);
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((SignFlag() == OverflowFlag())) ? 1 : 0 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_004687B5:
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
// @lift 007C1E70 branches=25 indirect=0 residual=15 args=1
uint32_t utf16_compare_mode_007C1E70(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;
    uint16_t loc_mC;
    uint32_t loc_m4;
    uint32_t loc_m8;
    uint32_t loc_m10;

    ebx = a0;
    esi = ecx;
    ecx = eax;
    edi = (ecx + 2);
    L_007C1E83:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C1E83;
    ecx = ecx - edi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    edi = ecx;
    if (ecx == edi) goto L_007C1F81;
    if (ebx > 3) goto L_007C1F81;
    _jt = At<uint32_t>(((ebx * 4) + g_7C1FC4));
    if (_jt==g_7C1EAA) goto L_007C1EAA;
    if (_jt==g_7C1ED1) goto L_007C1ED1;
    if (_jt==g_7C1F11) goto L_007C1F11;
    if (_jt==g_7C1F8D) goto L_007C1F8D;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_007C1EAA:
    esi = (esi - eax);
    L_007C1EB0:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>((esi + (eax * 1))) & 0xFFFFu);
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    edi = (edi - 1);
    eax = (eax + 2);
    if ((ecx & 0xFFFFu) != (edx & 0xFFFFu)) goto L_007C1F81;
    if (!ZeroFlag()) goto L_007C1EB0;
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
    L_007C1ED1:
    ecx = esi;
    ebx = (ecx + 2);
    L_007C1ED6:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C1ED6;
    ecx = ecx - ebx;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if ((int32_t)ecx < (int32_t)edi) goto L_007C1F81;
    ecx = (ecx - edi);
    ecx = (esi + (ecx * 2));
    L_007C1EF2:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    esi = (esi & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    edi = (edi - 1);
    eax = (eax + 2);
    ecx = (ecx + 2);
    if ((edx & 0xFFFFu) != (esi & 0xFFFFu)) goto L_007C1F81;
    if (!ZeroFlag()) goto L_007C1EF2;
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
    L_007C1F11:
    ecx = esi;
    ebx = (ecx + 2);
    L_007C1F16:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C1F16;
    ecx = ecx - ebx;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if ((int32_t)ecx < (int32_t)edi) goto L_007C1F81;
    if ((ecx & ecx) == 0) goto L_007C1F81;
    edx = At<uint16_t>(eax);
    eax = (eax - esi);
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_007C1F38:
    eax = (eax & ~0xFFFFu) | (static_cast<uint16_t>(loc_mC) & 0xFFFFu);
    ecx = (ecx - 1);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = ecx;
    if (!ZeroFlag()) goto L_007C1F76;
    eax = esi;
    edx = edi;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = 0;
    L_007C1F50:
    ebx = loc_m4;
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>((ebx + (eax * 1))) & 0xFFFFu);
    edx = (edx - 1);
    eax = (eax + 2);
    if ((ecx & 0xFFFFu) == 0) goto L_007C1F6A;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = 1;
    L_007C1F6A:
    if (!ZeroFlag()) goto L_007C1F50;
    if (loc_m8 == edx) goto L_007C1FBB;
    ecx = loc_m10;
    L_007C1F76:
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = (loc_m4 - 2);
    esi = esi + 2;
    if (!ZeroFlag()) goto L_007C1F38;
    L_007C1F81:
    edi = Pop32();
    esi = Pop32();
    eax = 1;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_007C1F8D:
    ecx = esi;
    ebx = (ecx + 2);
    L_007C1F92:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C1F92;
    ecx = ecx - ebx;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if (ecx != edi) goto L_007C1F81;
    L_007C1FA5:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(esi) & 0xFFFFu);
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    edi = (edi - 1);
    eax = (eax + 2);
    esi = (esi + 2);
    if ((edx & 0xFFFFu) != (ecx & 0xFFFFu)) goto L_007C1F81;
    if (!ZeroFlag()) goto L_007C1FA5;
    L_007C1FBB:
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
// @lift 007C1FE0 branches=2 indirect=0 residual=0
uint32_t utf16_is_table_char_007C1FE0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = g_98D278;
    L_007C1FE5:
    if ((ecx & 0xFFFFu) == At<uint16_t>(eax)) goto L_007C1FF7;
    eax = (eax + 2);
    if ((int32_t)eax < (int32_t)g_98D40A) goto L_007C1FE5;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_007C1FF7:
    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007C22A0 branches=4 indirect=0 residual=2 this=ecx
uint32_t utf16_dedupe_choon_007C22A0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint16_t>(self);
    if (((eax & 0xFFFFu) & (eax & 0xFFFFu)) == 0) goto L_007C22D9;
    L_007C22B0:
    esi = 0x30fc;
    if (!ZeroFlag()) goto L_007C22C0;
    if (At<uint16_t>((self + 2)) == 0) goto L_007C22C6;
    L_007C22C0:
    At<uint16_t>(edx) = (eax & 0xFFFFu);
    edx = (edx + 2);
    L_007C22C6:
    eax = At<uint16_t>((self + 2));
    self = self + 2;
    if (!ZeroFlag()) goto L_007C22B0;
    eax = (eax ^ eax);
    At<uint16_t>(edx) = (eax & 0xFFFFu);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    L_007C22D9:
    self = (self ^ self);
    At<uint16_t>(edx) = (self & 0xFFFFu);
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007C22E0 branches=7 indirect=0 residual=6
uint32_t utf16_filter_forbidden_007C22E0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    edi = ecx;
    ecx = At<uint16_t>(edi);
    ebx = (StackFrameBase() + 0xfffffdfc);
    if (((ecx & 0xFFFFu) & (ecx & 0xFFFFu)) == 0) goto L_007C2358;
    goto L_007C2310;
    L_007C2310:
    esi = (esi ^ esi);
    eax = g_98D27A;
    if (!ZeroFlag()) goto L_007C2322;
    esi = 1;
    L_007C2322:
    if (!ZeroFlag()) goto L_007C232C;
    esi = 1;
    L_007C232C:
    if (!ZeroFlag()) goto L_007C2337;
    esi = 1;
    L_007C2337:
    eax = (eax + 6);
    if (!ZeroFlag()) goto L_007C234B;
    At<uint16_t>(ebx) = (ecx & 0xFFFFu);
    ebx = (ebx + 2);
    L_007C234B:
    ecx = At<uint16_t>((edi + 2));
    edi = (edi + 2);
    if (!ZeroFlag()) goto L_007C2310;
    esi = Pop32();
    L_007C2358:
    eax = (eax ^ eax);
    At<uint16_t>(ebx) = (eax & 0xFFFFu);
    eax = (StackFrameBase() + 0xfffffdfc);
    ecx = eax;
    edi = Pop32();
    edx = (edx - ecx);
    ebx = Pop32();
    L_007C2370:
    ecx = At<uint16_t>(eax);
    At<uint16_t>((edx + (eax * 1))) = (ecx & 0xFFFFu);
    eax = eax + 2;
    if (!ZeroFlag()) goto L_007C2370;
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie(esi, edi, ebx);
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
// @lift 007C2410 branches=5 indirect=0 residual=3
uint32_t utf16_filter_allowed_007C2410()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    edi = ecx;
    ecx = At<uint16_t>(edi);
    ebx = (StackFrameBase() + 0xfffffdfc);
    if (((ecx & 0xFFFFu) & (ecx & 0xFFFFu)) == 0) goto L_007C246D;
    goto L_007C2440;
    L_007C2440:
    esi = (ecx & 0xFFFFu);
    eax = (eax ^ eax);
    if ((esi & 0xFFFFu) == 0) goto L_007C2457;
    eax = (eax + 1);
    goto L_007C2460;
    L_007C2457:
    eax = eax + 1;
    if (ZeroFlag()) goto L_007C2460;
    At<uint16_t>(ebx) = (ecx & 0xFFFFu);
    ebx = (ebx + 2);
    L_007C2460:
    ecx = At<uint16_t>((edi + 2));
    edi = (edi + 2);
    if (!ZeroFlag()) goto L_007C2440;
    esi = Pop32();
    L_007C246D:
    eax = (eax ^ eax);
    At<uint16_t>(ebx) = (eax & 0xFFFFu);
    eax = (StackFrameBase() + 0xfffffdfc);
    ecx = eax;
    edi = Pop32();
    edx = (edx - ecx);
    ebx = Pop32();
    edi = edi;
    L_007C2480:
    ecx = At<uint16_t>(eax);
    At<uint16_t>((edx + (eax * 1))) = (ecx & 0xFFFFu);
    eax = eax + 2;
    if (!ZeroFlag()) goto L_007C2480;
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie(esi, edi, ebx);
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
// @lift 007C2850 branches=3 indirect=0 residual=3
uint32_t utf16_map_chars_007C2850()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = eax;
    esi = (eax + 2);
    L_007C2857:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2857;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    edx = edi;
    edx = (edx - ecx);
    edi = eax;
    L_007C2870:
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((edx + (ecx * 1))) & 0xFFFFu);
    At<uint16_t>(ecx) = (eax & 0xFFFFu);
    esi = At<uint16_t>((edx + (ecx * 1)));
    eax = (eax ^ eax);
    ecx = ecx;
    if ((esi & 0xFFFFu) == 0) goto L_007C2892;
    eax = (eax + 1);
    goto L_007C289D;
    L_007C2892:
    eax = (eax & ~0xFFFFu) | (At<uint16_t>(((eax * 2) + g_98D220)) & 0xFFFFu);
    At<uint16_t>(ecx) = (eax & 0xFFFFu);
    L_007C289D:
    ecx = (ecx + 2);
    //? _r_edi = flags_dec_m(c, _r_edi, 4, 18u);
    if (!ZeroFlag()) goto L_007C2870;
    edx = (edx ^ edx);
    edi = Pop32();
    At<uint16_t>(ecx) = (edx & 0xFFFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    eax = (eax ^ eax);
    edi = Pop32();
    At<uint16_t>(ecx) = (eax & 0xFFFFu);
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
// @lift 007C2BB0 branches=8 indirect=0 residual=6 args=1
uint32_t utf16_canonicalize_chars_007C2BB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;
    uint32_t loc_m4;
    uint32_t loc_m8;
    uint32_t loc_m10;

    esi = eax;
    edx = (eax + 2);
    L_007C2BC0:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2BC0;
    eax = eax - edx;
    edx = a0;
    eax = ((uint32_t)((int32_t)1 >> 4));
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = eax;
    eax = esi;
    edx = (edx - esi);
    L_007C2BE0:
    ecx = At<uint16_t>(eax);
    At<uint16_t>((edx + (eax * 1))) = (ecx & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2BE0;
    eax = g_98E750;
    edx = (eax + 2);
    L_007C2BF7:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2BF7;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    esi = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = esi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007C2C98;
    ebx = g_98E790;
    L_007C2C21:
    edi = a0;
    eax = ebx;
    edx = (eax + 2);
    L_007C2C30:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2C30;
    ecx = loc_mC;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = ecx;
    L_007C2C50:
    ecx = (ecx ^ ecx);
    esi = At<uint16_t>(edi);
    edx = ebx;
    goto L_007C2C60;
    L_007C2C60:
    if ((esi & 0xFFFFu) == 0) goto L_007C2C6F;
    ecx = (ecx + 1);
    edx = (edx + 2);
    goto L_007C2C7D;
    L_007C2C6F:
    ecx = loc_m4;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(((ecx * 2) + g_98E750)) & 0xFFFFu);
    At<uint16_t>(edi) = (edx & 0xFFFFu);
    L_007C2C7D:
    edi = (edi + 2);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = (loc_m8 - 1);
    if (!ZeroFlag()) goto L_007C2C50;
    esi = loc_m10;
    eax = loc_m4;
    eax = (eax + 1);
    ebx = (ebx + 0x40);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    if ((int32_t)eax < (int32_t)esi) goto L_007C2C21;
    edi = Pop32();
    ebx = Pop32();
    L_007C2C98:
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
// @lift 007C2CA0 branches=5 indirect=0 residual=4
uint32_t utf16_count_markers_007C2CA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = eax;
    ecx = esi;
    eax = (eax ^ eax);
    edi = (ecx + 2);
    goto L_007C2CB0;
    L_007C2CB0:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C2CB0;
    ecx = ecx - edi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007C2CE3;
    edx = ecx;
    L_007C2CC5:
    ecx = At<uint16_t>(esi);
    edi = 0xff29;
    if ((ecx & 0xFFFFu) == 0) goto L_007C2CDC;
    edi = 0xff2c;
    if (!ZeroFlag()) goto L_007C2CDD;
    L_007C2CDC:
    eax = (eax + 1);
    L_007C2CDD:
    esi = esi + 2;
    edx = edx - 1;
    if (!ZeroFlag()) goto L_007C2CC5;
    L_007C2CE3:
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
// @lift 007C2CF0 branches=7 indirect=0 residual=6 args=2
uint32_t utf16_copy_markers_007C2CF0(uint32_t a0, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    edi = eax;
    eax = ebx;
    edx = (eax + 2);
    L_007C2D00:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2D00;
    eax = eax - edx;
    esi = edi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    ecx = ebx;
    esi = (esi - ebx);
    L_007C2D15:
    edx = At<uint16_t>(ecx);
    At<uint16_t>((esi + (ecx * 1))) = (edx & 0xFFFFu);
    ecx = ecx + 2;
    if (!ZeroFlag()) goto L_007C2D15;
    edx = 1;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007C2D63;
    ebx = (ebx - edi);
    ecx = eax;
    L_007C2D31:
    eax = At<uint16_t>((ebx + (edi * 1)));
    esi = 0xff29;
    if ((eax & 0xFFFFu) == 0) goto L_007C2D49;
    esi = 0xff2c;
    if (!ZeroFlag()) goto L_007C2D5D;
    L_007C2D49:
    eax = 0xff29;
    if (!ZeroFlag()) goto L_007C2D58;
    eax = 0xff2c;
    L_007C2D58:
    At<uint16_t>(edi) = (eax & 0xFFFFu);
    edx = (edx + edx);
    L_007C2D5D:
    edi = edi + 2;
    ecx = ecx - 1;
    if (!ZeroFlag()) goto L_007C2D31;
    L_007C2D63:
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
// @lift 007C2D70 branches=5 indirect=0 residual=1
uint32_t utf16_check_length_007C2D70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = edx;
    esi = (eax + 2);
    L_007C2D76:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2D76;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    ecx = eax;
    if ((int32_t)ecx < (int32_t)3) goto L_007C2DB2;
    eax = 1;
    ecx = (ecx - 1);
    edx = (edx + 2);
    if ((int32_t)ecx <= (int32_t)eax) goto L_007C2DB2;
    L_007C2DA0:
    esi = 0xff20;
    if (At<uint16_t>(edx) == (esi & 0xFFFFu)) goto L_007C2DB4;
    eax = (eax + 1);
    edx = (edx + 2);
    if ((int32_t)eax < (int32_t)ecx) goto L_007C2DA0;
    L_007C2DB2:
    eax = (eax ^ eax);
    L_007C2DB4:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007C2DC0 branches=24 indirect=0 residual=12 args=1
uint32_t utf16_compare_007C2DC0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    ebx = a0;
    edx = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clNameEntryAnimation__helper_007C24A0(edi, esi, ebx);
    eax = ebx;
    edx = ebx;
    esi = (eax + 2);
    goto L_007C2DF0;
    L_007C2DF0:
    ecx = (ecx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2DF0;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    if (eax == esi) goto L_007C2E5A;
    ecx = (StackFrameBase() + 0xfffffbfc);
    edi = (ecx + 2);
    ebx = ebx;
    L_007C2E10:
    esi = (esi & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    ecx = (ecx + 2);
    if (!ZeroFlag()) goto L_007C2E10;
    ecx = ecx - edi;
    ecx = ((uint32_t)((int32_t)1 >> 4));
    if (ecx != eax) goto L_007C2E5A;
    ecx = (StackFrameBase() + 0xfffffbfc);
    ecx = (ecx - ebx);
    goto L_007C2E30;
    L_007C2E30:
    esi = (esi & ~0xFFFFu) | (At<uint16_t>((ecx + (edx * 1))) & 0xFFFFu);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>(edx) & 0xFFFFu);
    eax = (eax - 1);
    edx = (edx + 2);
    if ((esi & 0xFFFFu) != (edi & 0xFFFFu)) goto L_007C2E5A;
    if (!ZeroFlag()) goto L_007C2E30;
    edi = Pop32();
    esi = Pop32();
    eax = 1;
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
    L_007C2E5A:
    edx = (StackFrameBase() + 0xfffffdfc);
    ecx = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_filter_forbidden_007C22E0();
    eax = ebx;
    ecx = ebx;
    esi = (eax + 2);
    L_007C2E72:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2E72;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    esi = eax;
    if (eax == esi) goto L_007C2ED8;
    eax = (StackFrameBase() + 0xfffffdfc);
    edi = (eax + 2);
    edi = edi;
    L_007C2E90:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2E90;
    eax = eax - edi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    if (eax != esi) goto L_007C2ED8;
    eax = (StackFrameBase() + 0xfffffdfc);
    eax = (eax - ebx);
    goto L_007C2EB0;
    L_007C2EB0:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + (ecx * 1))) & 0xFFFFu);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    esi = (esi - 1);
    ecx = (ecx + 2);
    if ((edx & 0xFFFFu) != (edi & 0xFFFFu)) goto L_007C2ED8;
    if (!ZeroFlag()) goto L_007C2EB0;
    edi = Pop32();
    eax = (esi + 1);
    esi = Pop32();
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
    L_007C2ED8:
    edi = (StackFrameBase() + 0xfffffdfc);
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    menu_ui_routine_007C2B10();
    eax = ebx;
    ecx = ebx;
    esi = (eax + 2);
    L_007C2EF0:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2EF0;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    esi = eax;
    if (eax == esi) goto L_007C2F58;
    eax = (StackFrameBase() + 0xfffffdfc);
    edi = (eax + 2);
    L_007C2F10:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2F10;
    eax = eax - edi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    if (eax != esi) goto L_007C2F58;
    eax = (StackFrameBase() + 0xfffffdfc);
    eax = (eax - ebx);
    goto L_007C2F30;
    L_007C2F30:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + (ecx * 1))) & 0xFFFFu);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    esi = (esi - 1);
    ecx = (ecx + 2);
    if ((edx & 0xFFFFu) != (edi & 0xFFFFu)) goto L_007C2F58;
    if (!ZeroFlag()) goto L_007C2F30;
    edi = Pop32();
    eax = (esi + 1);
    esi = Pop32();
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
    L_007C2F58:
    edi = (StackFrameBase() + 0xfffffdfc);
    ecx = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    menu_ui_routine_007C2B10();
    eax = ebx;
    ecx = ebx;
    esi = (eax + 2);
    L_007C2F70:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2F70;
    eax = eax - esi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    esi = eax;
    if (eax == esi) goto L_007C2FD8;
    eax = (StackFrameBase() + 0xfffffdfc);
    edi = (eax + 2);
    L_007C2F90:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    eax = (eax + 2);
    if (!ZeroFlag()) goto L_007C2F90;
    eax = eax - edi;
    eax = ((uint32_t)((int32_t)1 >> 4));
    if (eax != esi) goto L_007C2FD8;
    eax = (StackFrameBase() + 0xfffffdfc);
    eax = (eax - ebx);
    goto L_007C2FB0;
    L_007C2FB0:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + (ecx * 1))) & 0xFFFFu);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>(ecx) & 0xFFFFu);
    esi = (esi - 1);
    ecx = (ecx + 2);
    if ((edx & 0xFFFFu) != (edi & 0xFFFFu)) goto L_007C2FD8;
    if (!ZeroFlag()) goto L_007C2FB0;
    edi = Pop32();
    eax = (esi + 1);
    esi = Pop32();
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
    L_007C2FD8:
    ecx = loc_m4;
    edi = Pop32();
    esi = Pop32();
    ecx = (ecx ^ StackFrameBase());
    eax = (eax ^ eax);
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
// @lift 007C2FF0 branches=10 indirect=0 residual=4
uint32_t utf16_name_validate_007C2FF0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m408;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    edx = (StackFrameBase() + 0xfffffdfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clNameEntryAnimation__get_field_0x2_007C2390(edi, esi, ebx);
    eax = (StackFrameBase() + 0xfffffdfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_canonicalize_chars_007C2BB0(eax);
    edx = (StackFrameBase() + 0xfffffdfc);
    ecx = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_dedupe_choon_007C22A0(ecx);
    At<uint32_t>((StackFrameBase() + 0xfffffbf8)) = 0;
    if (g_A75760 == 0) goto L_007C3113;
    ebx = g_A75760;
    L_007C3050:
    ecx = At<uint32_t>(ebx);
    ecx = (StackFrameBase() + 0xfffffdfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_compare_007C2DC0(ecx);
    if (!ZeroFlag()) goto L_007C3126;
    eax = (StackFrameBase() + 0xfffffdfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_count_markers_007C2CA0();
    edi = eax;
    if ((edi & edi) == 0) goto L_007C30F1;
    eax = At<uint32_t>(ebx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_count_markers_007C2CA0();
    if ((eax & eax) == 0) goto L_007C30F1;
    if ((int32_t)edi <= (int32_t)6) goto L_007C308F;
    edi = 6;
    L_007C308F:
    ecx = edi;
    esi = 1;
    esi = ((ecx & 0xFFu) << 4);
    edi = (edi ^ edi);
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007C30F1;
    edi = edi;
    L_007C30A0:
    edx = (StackFrameBase() + 0xfffffdfc);
    eax = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_copy_markers_007C2CF0(edx, edi);
    eax = At<uint32_t>(ebx);
    ecx = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_compare_007C2DC0(eax);
    if (!ZeroFlag()) goto L_007C3126;
    ecx = (StackFrameBase() + 0xfffffbfc);
    edx = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_008C68A1_007C28C0(edx, ecx);
    eax = At<uint32_t>(ebx);
    ecx = (StackFrameBase() + 0xfffffbfc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    utf16_compare_007C2DC0(eax);
    if (!ZeroFlag()) goto L_007C3126;
    edi = (edi + 1);
    if ((int32_t)edi < (int32_t)esi) goto L_007C30A0;
    L_007C30F1:
    eax = loc_m408;
    eax = (eax + 1);
    ebx = ((eax * 4) + g_A75760);
    At<uint32_t>((StackFrameBase() + 0xfffffbf8)) = eax;
    if (At<uint32_t>(((eax * 4) + g_A75760)) != 0) goto L_007C3050;
    L_007C3113:
    edi = Pop32();
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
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
    L_007C3126:
    ecx = loc_m4;
    edi = Pop32();
    esi = Pop32();
    ecx = (ecx ^ StackFrameBase());
    eax = 1;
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
}
