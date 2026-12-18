// ---------------------------------------------------------------------------
// ArcadeSys.cpp - B23-glue group "ArcadeSys" (16 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeSys.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B7CC0 branches=0 indirect=1 residual=0 args=1
uint32_t helper_ArcadeSys_004B7CC0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, ecx, 0x4b7ceb, 0x4b7ce2, esi, StackFrameBase());
    return eax;
}
// @lift 005F8960 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeSys__vtable_init_005F8960(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943190, ecx, 0x5f8a3c, 0x5f8a2e, 0x5f8a0e, eax, 0x5f89c0, eax, 0x5f89ac, 0xd8, 0x5f8991, esi, eax, edi, esi, ebx, eax, g_90C503, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 005F8B00 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeSys__dtor_009B52F4(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, 0x5f8b0c, esi, esi, StackFrameBase());
    return {};
}
// @lift 005F8B30 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeSys__vtable_init_005F8B30(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x5f8c06, 1, 0x5f8bf4, 0x5f8bed, eax, 0x5f8bdf, edx, 0xffffffff, 0x5f8bc6, ecx, 0x5f8bb7, 0x5f8ba9, 0x5f8b9b, 0x5f8b8e, 0x5f8b89, eax, edi, esi, ebx, ecx, eax, g_9097D8, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 005F8C30 branches=0 indirect=1 residual=0
uint32_t ArcadeSys__helper_005F8C30()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9431C0, ecx, 0x5f8c75, ecx, 0x5f8c59, eax, 0xffffffff, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 005F9310 branches=0 indirect=1 residual=0 args=2
uint32_t ArcadeSys__vslot7_009B52F4(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x5f93df, esi, 0, 0x5f93d5, edx, 0x5f93b8, 0x5f93a7, edi, esi, StackFrameBase());
    return eax;
}
// @lift 005F9440 branches=5 indirect=0 residual=1 args=1
uint32_t ArcadeSys__vslot6_009B52F4(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC372C;
    if (At<uint32_t>((eax + 8)) != 4) goto L_005F9454;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005F9454:
    edx = a0;
    if (!ZeroFlag()) goto L_005F947C;
    eax = At<uint32_t>((ecx + 4));
    if (At<uint8_t>(eax) != (edx & 0xFFu)) goto L_005F947C;
    if (At<uint32_t>(((eax + (edx * 4)) + 0xc)) == edx) goto L_005F947C;
    if (At<uint32_t>(((eax + (edx * 4)) + 0x10)) == edx) goto L_005F947C;
    ecx = At<uint32_t>(((eax + (edx * 4)) + 0x1c));
    eax = (eax & ~0xFFu) | ((CarryFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005F947C:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9490 branches=4 indirect=0 residual=1 args=2
uint32_t ArcadeSys__vslot8_009B52F4(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = g_EC372C;
    ebx = ecx;
    if (At<uint32_t>((eax + 8)) == 4) goto L_005F9541;
    eax = g_AAAC3C;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    error_selector_should_display_00608E00(eax, ebx);
    if (!ZeroFlag()) goto L_005F9541;
    if (At<uint8_t>((ebx + 0x172)) == (eax & 0xFFu)) goto L_005F9541;
    ecx = At<uint32_t>((ebx + 4));
    if (At<uint8_t>(ecx) != (eax & 0xFFu)) goto L_005F9541;
    edx = a1;
    eax = a0;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_006005A0(eax, edx);
    ecx = At<uint32_t>((ebx + 0x190));
    ecx = At<uint32_t>((ecx + 0x3c));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ArcadeSys__helper_005FFDD0(ecx);
    edx = At<uint32_t>((ebx + 4));
    eax = At<uint32_t>((edx + 0x2c));
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    eax = (eax ^ eax);
    edi = (StackFrameBase() + 0xfffffffc);
    esi = (StackFrameBase() + 0xc);
    edx = (StackFrameBase() + 0xfffffff8);
    At<uint32_t>((StackFrameBase() + 0xc)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ArcadeSys__helper_00600620(ecx, ebx);
    edx = At<uint32_t>((ebx + 0x190));
    eax = a0;
    edx = At<uint32_t>((edx + 0x3c));
    ecx = a1;
    ecx = (ecx - eax);
    At<uint32_t>((edx + 0x79c)) = ecx;
    ecx = At<uint32_t>((ebx + 0x190));
    edx = At<uint32_t>((ecx + 0x3c));
    At<uint32_t>((edx + 0x7a0)) = eax;
    eax = At<uint32_t>((ebx + 0x190));
    eax = eax + 0x38;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    asset_bookkeeping_bin_005FD3A0(eax);
    edi = Pop32();
    esi = Pop32();
    L_005F9541:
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
// @lift 005F9550 branches=5 indirect=0 residual=3
uint32_t ArcadeSys__dtor_delete_009B52F4()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];

    esi = ecx;
    ecx = At<uint32_t>((esi + 0x1c4));
    ft0 = fpu_top;
    fp0 = At<float>((esi + 0x1cc));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_005F95DF;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005F95DF;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = At<float>((esi + 0x1d0));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    eax = At<uint32_t>((esi + 0x1d4));
    if ((int32_t)(eax & eax) < 0) goto L_005F95A3;
    ecx = g_EC2A34;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    helper_ArcadeSys_004B7CC0(0);
    L_005F95A3:
    eax = At<uint32_t>((esi + 0x1d8));
    if ((int32_t)(eax & eax) < 0) goto L_005F95BA;
    ecx = g_EC2A34;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    helper_ArcadeSys_004B7CC0(0);
    L_005F95BA:
    eax = g_EC2A34;
    ecx = (ecx ^ ecx);
    edx = (edx ^ edx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    CHandle__vtable_init_004B75D0(eax, 0);
    fp0 = static_cast<float>(g_992264);
    At<float>((esi + 0x1cc)) = fp0;
    At<uint32_t>((esi + 0x1d4)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_005F95DF:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = (ecx + 1);
    At<uint32_t>((esi + 0x1c4)) = eax;
    if ((int32_t)eax <= (int32_t)0xff) goto L_005F95FE;
    eax = 0xff;
    At<uint32_t>((esi + 0x1c4)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_005F95FE:
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | ((SignFlag()) ? 1 : 0 & 0xFFu);
    //? _r_ecx = flags_dec_m(c, _r_ecx, 4, 16u);
    eax = (eax & ecx);
    At<uint32_t>((esi + 0x1c4)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9610 branches=5 indirect=0 residual=3
uint32_t ArcadeSys__vslot4_009B52F4()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];

    esi = ecx;
    ft0 = fpu_top;
    fp0 = At<float>((esi + 0x1cc));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_005F96A1;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005F96A1;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = At<float>((esi + 0x1d0));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    eax = At<uint32_t>((esi + 0x1d4));
    if ((int32_t)(eax & eax) < 0) goto L_005F9662;
    ecx = g_EC2A34;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    helper_ArcadeSys_004B7CC0(0);
    L_005F9662:
    eax = At<uint32_t>((esi + 0x1d8));
    if ((int32_t)(eax & eax) < 0) goto L_005F9679;
    ecx = g_EC2A34;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    helper_ArcadeSys_004B7CC0(0);
    L_005F9679:
    eax = g_EC2A34;
    ecx = (ecx ^ ecx);
    edx = (edx ^ edx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    CHandle__vtable_init_004B75D0(eax, 0x6e8);
    fp0 = static_cast<float>(g_992264);
    At<float>((esi + 0x1d0)) = fp0;
    At<uint32_t>((esi + 0x1d8)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_005F96A1:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    At<uint32_t>((esi + 0x1c8)) = (At<uint32_t>((esi + 0x1c8)) + 1);
    eax = At<uint32_t>((esi + 0x1c8));
    if ((int32_t)eax <= (int32_t)0xff) goto L_005F96C3;
    eax = 0xff;
    At<uint32_t>((esi + 0x1c8)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_005F96C3:
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | ((SignFlag()) ? 1 : 0 & 0xFFu);
    //? _r_ecx = flags_dec_m(c, _r_ecx, 4, 16u);
    eax = (eax & ecx);
    At<uint32_t>((esi + 0x1c8)) = eax;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9D60 branches=0 indirect=0 residual=0 this=ecx
uint32_t ArcadeSys__member_005F9D60(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = At<uint32_t>((self + 4));
    eax = At<uint32_t>((edx + 0x1c));
    edx = At<uint32_t>((edx + 0x2c));
    esi = At<uint32_t>((self + 0x190));
    esi = At<uint32_t>((esi + 0x3c));
    eax = eax - edx;
    At<uint32_t>((esi + 0x79c)) = eax;
    eax = At<uint32_t>((self + 0x190));
    self = At<uint32_t>((eax + 0x3c));
    At<uint32_t>((self + 0x7a0)) = edx;
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005FFBF0 branches=2 indirect=0 residual=1 this=ecx
uint32_t ArcadeSys__helper_005FFBF0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    At<uint32_t>((self + 0x374)) = (At<uint32_t>((self + 0x374)) + esi);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x157529ff;
    edx = (StackFrameBase() + 0xfffffffc);
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005FFC16;
    edx = (self + 0x374);
    L_005FFC16:
    edx = At<uint32_t>(edx);
    At<uint32_t>((self + 0xc)) = (At<uint32_t>((self + 0xc)) + esi);
    At<uint32_t>((self + 0x374)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x157529ff;
    if ((int32_t)At<uint32_t>((self + 0xc)) <= (int32_t)0x157529ff) goto L_005FFC3D;
    eax = (StackFrameBase() + 0xfffffffc);
    eax = At<uint32_t>(eax);
    At<uint32_t>((self + 0xc)) = eax;
    eax = eax;
    edx = edx;
    return eax;
    L_005FFC3D:
    edx = At<uint32_t>((self + 0xc));
    At<uint32_t>((self + 0xc)) = edx;
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005FFD70 branches=2 indirect=0 residual=1 this=ecx
uint32_t helper_ArcadeSys_005FFD70(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    At<uint32_t>((self + 0x39c)) = (At<uint32_t>((self + 0x39c)) + esi);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x5f5e0ff;
    edx = (StackFrameBase() + 0xfffffffc);
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005FFD96;
    edx = (self + 0x39c);
    L_005FFD96:
    edx = At<uint32_t>(edx);
    At<uint32_t>((self + 0x24)) = (At<uint32_t>((self + 0x24)) + esi);
    At<uint32_t>((self + 0x39c)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x5f5e0ff;
    if ((int32_t)At<uint32_t>((self + 0x24)) <= (int32_t)0x5f5e0ff) goto L_005FFDBD;
    eax = (StackFrameBase() + 0xfffffffc);
    eax = At<uint32_t>(eax);
    At<uint32_t>((self + 0x24)) = eax;
    eax = eax;
    edx = edx;
    return eax;
    L_005FFDBD:
    edx = At<uint32_t>((self + 0x24));
    At<uint32_t>((self + 0x24)) = edx;
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005FFDD0 branches=2 indirect=0 residual=1 this=ecx
uint32_t ArcadeSys__helper_005FFDD0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    At<uint32_t>((self + 0x3a4)) = (At<uint32_t>((self + 0x3a4)) + 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x5f5e0ff;
    edx = (StackFrameBase() + 0xfffffffc);
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_005FFDF6;
    edx = (self + 0x3a4);
    L_005FFDF6:
    edx = At<uint32_t>(edx);
    At<uint32_t>((self + 0x2c)) = (At<uint32_t>((self + 0x2c)) + 1);
    At<uint32_t>((self + 0x3a4)) = edx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x5f5e0ff;
    if ((int32_t)At<uint32_t>((self + 0x2c)) <= (int32_t)0x5f5e0ff) goto L_005FFE1D;
    eax = (StackFrameBase() + 0xfffffffc);
    eax = At<uint32_t>(eax);
    At<uint32_t>((self + 0x2c)) = eax;
    eax = eax;
    edx = edx;
    return eax;
    L_005FFE1D:
    edx = At<uint32_t>((self + 0x2c));
    At<uint32_t>((self + 0x2c)) = edx;
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00600620 branches=4 indirect=0 residual=1 this=ecx args=1
uint32_t ArcadeSys__helper_00600620(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    self = a0;
    if ((SignFlag()==OverflowFlag())) goto L_00600654;
    if ((edx & edx) == 0) goto L_0060063A;
    ebx = At<uint32_t>((self + 4));
    ebx = At<uint32_t>(((ebx + (eax * 4)) + 0x20));
    At<uint32_t>(edx) = ebx;
    ebx = Pop32();
    L_0060063A:
    if ((esi & esi) == 0) goto L_00600647;
    edx = At<uint32_t>((self + 4));
    edx = At<uint32_t>(((edx + (eax * 4)) + 0x1c));
    At<uint32_t>(esi) = edx;
    L_00600647:
    if ((edi & edi) == 0) goto L_00600654;
    self = At<uint32_t>((self + 4));
    edx = At<uint32_t>(((self + (eax * 4)) + 0x24));
    At<uint32_t>(edi) = edx;
    L_00600654:
    self = self;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 0061C390 branches=3 indirect=0 residual=1
uint32_t ArcadeSys__member_0061C390()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    if (At<uint32_t>((esi + 0x20)) != 2) goto L_0061C3F5;
    if (At<uint32_t>((esi + 0x24)) != 0) goto L_0061C3F5;
    eax = At<uint32_t>((esi + 0x1c));
    eax = At<uint32_t>((eax + 0x24));
    At<uint32_t>((esi + 0x2c)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    clPlayDemoManager__helper_00832F60(ecx);
    eax = At<uint32_t>((esi + 0x1c));
    ecx = At<uint32_t>((eax + 0x198));
    At<uint32_t>((eax + 0x1a8)) = ecx;
    eax = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((esi + 0x24)) = 1;
    ecx = At<uint32_t>((eax + 0x1b4));
    edx = At<uint32_t>((eax + 0x1b0));
    if ((int32_t)(ecx & ecx) < 0) goto L_0061C3DE;
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | (((ZeroFlag() || (SignFlag() != OverflowFlag()))) ? 1 : 0 & 0xFFu);
    //? _r_ecx = flags_dec_m(c, _r_ecx, 4, 16u);
    ecx = (ecx & edx);
    L_0061C3DE:
    edx = g_EAD0AC;
    At<uint32_t>((eax + 0x1ac)) = ecx;
    At<uint8_t>((eax + 0x1b8)) = 0;
    At<uint8_t>((edx + 6)) = 1;
    L_0061C3F5:
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
}
