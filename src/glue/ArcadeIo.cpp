// ---------------------------------------------------------------------------
// ArcadeIo.cpp - B23-glue group "ArcadeIo" (16 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeIo.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005EE390 branches=0 indirect=0 residual=0 args=3
uint32_t ArcadeIo__member_005EE390(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = a0;
    fp0 = BitCastFloat(a2);
    esi = a1;
    edi = At<uint32_t>(esi);
    At<uint32_t>((eax + 0x12c)) = edi;
    edi = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + 0x130)) = edi;
    edi = At<uint32_t>((esi + 8));
    At<uint32_t>((eax + 0x134)) = edi;
    esi = At<uint32_t>((esi + 0xc));
    At<uint32_t>((eax + 0x138)) = esi;
    esi = At<uint32_t>(edx);
    At<uint32_t>((eax + 0x13c)) = esi;
    esi = At<uint32_t>((edx + 4));
    At<uint32_t>((eax + 0x140)) = esi;
    esi = At<uint32_t>((edx + 8));
    At<uint32_t>((eax + 0x144)) = esi;
    edx = At<uint32_t>((edx + 0xc));
    At<uint32_t>((eax + 0x148)) = edx;
    edx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x14c)) = edx;
    edx = At<uint32_t>((ecx + 4));
    At<uint32_t>((eax + 0x150)) = edx;
    edx = At<uint32_t>((ecx + 8));
    edi = Pop32();
    At<uint32_t>((eax + 0x154)) = edx;
    At<float>((eax + 0x158)) = fp0;
    esi = Pop32();
    eax = eax;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F5F40 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeIo__vtable_init_005F5F40(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943190, ecx, eax, ebx, 0x100, 0x5f5fc2, eax, 0x5f5fae, 0x80, 0x5f5f8c, eax, 0x5f5f71, eax, esi, ebx, eax, g_8F88B3, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 005F60C0 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeIo__dtor_009B4EC8(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, 0x5f60cb, esi, StackFrameBase());
    return {};
}
// @lift 005F60F0 branches=0 indirect=1 residual=0
uint32_t ArcadeIo__vtable_init_005F60F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, edx, 0x5f617c, ecx, 0x5f616a, 1, 0x5f6158, 0x5f6153, 0x5f614e, ecx, 0x5f6140, eax, 0xffffffff, eax, edi, esi, ecx, eax, g_8F40E8, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 005F61B0 branches=0 indirect=1 residual=0
uint32_t ArcadeIo__helper_005F61B0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9431C0, ecx, 0x5f61f5, ecx, 0x5f61d9, eax, 0xffffffff, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 006003F0 branches=4 indirect=0 residual=1 this=ecx args=1
uint32_t table_dispatch_006003F0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;

    eax = a0;
    if (!ZeroFlag()) goto L_0060041D;
    edx = At<uint32_t>((self + 4));
    if (At<uint8_t>(edx) != (eax & 0xFFu)) goto L_0060041D;
    if (At<uint32_t>(((edx + (eax * 4)) + 0xc)) == eax) goto L_0060041D;
    if (At<uint32_t>(((edx + (eax * 4)) + 0x10)) == eax) goto L_0060041D;
    self = edx;
    eax = At<uint32_t>(((self + (eax * 4)) + 0x1c));
    eax = (eax & ~0xFFu) | ((CarryFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_0060041D:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00600430 branches=0 indirect=1 residual=0 args=2
uint32_t table_dispatch_00600430(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x600580, 0x60054a, 0x600520, 0x6004f0, ebx, edi, esi, StackFrameBase());
    return eax;
}
// @lift 006005A0 branches=0 indirect=1 residual=0 args=2
uint32_t table_dispatch_006005A0(uint32_t, uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x600607, ebx, edi, esi, StackFrameBase());
    return {};
}
// @lift 00606800 branches=0 indirect=0 residual=0
uint32_t ArcadeIo__helper_00606800()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = (ecx ^ ecx);
    edx = 1;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x1c)) = ecx;
    At<uint32_t>((eax + 0x20)) = ecx;
    At<uint32_t>((eax + 0x24)) = ecx;
    At<uint32_t>((eax + 0x28)) = ecx;
    At<uint32_t>((eax + 0x30)) = 5;
    At<uint32_t>((eax + 0x34)) = ecx;
    At<uint32_t>((eax + 0x2c)) = ecx;
    At<uint32_t>((eax + 0x38)) = ecx;
    At<uint32_t>((eax + 0x3c)) = ecx;
    At<uint32_t>((eax + 0x40)) = ecx;
    At<uint32_t>((eax + 0x44)) = ecx;
    At<uint32_t>((eax + 0x48)) = ecx;
    At<uint8_t>((eax + 0x4c)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x50)) = ecx;
    At<uint32_t>((eax + 0x54)) = ecx;
    At<uint32_t>((eax + 0x58)) = 0x12;
    At<uint32_t>((eax + 0x5c)) = 0x38;
    At<uint32_t>((eax + 0x60)) = 0x29;
    At<uint8_t>((eax + 0x67)) = (edx & 0xFFu);
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006068A0 branches=0 indirect=0 residual=0
uint32_t ArcadeIo__member_006068A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = (eax ^ eax);
    At<uint16_t>((esi + 8)) = (eax & 0xFFFFu);
    At<uint32_t>((esi + 0xc)) = eax;
    At<uint32_t>((esi + 0x10)) = eax;
    At<uint32_t>((esi + 0x14)) = eax;
    ecx = (ecx ^ ecx);
    At<uint32_t>((esi + 0x1c)) = eax;
    eax = (esi + 0x20);
    At<uint16_t>((esi + 0x18)) = (ecx & 0xFFFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ArcadeIo__helper_00606800();
    edx = g_996FA0;
    At<uint32_t>((esi + 0x118)) = edx;
    eax = g_996FA4;
    At<uint32_t>((esi + 0x11c)) = eax;
    ecx = g_996FA8;
    At<uint32_t>((esi + 0x120)) = ecx;
    edx = g_996FAC;
    At<uint32_t>((esi + 0x124)) = edx;
    eax = g_996FB0;
    At<uint32_t>((esi + 0x128)) = eax;
    ecx = g_996FA0;
    At<uint32_t>((esi + 0x12c)) = ecx;
    edx = g_996FA4;
    At<uint32_t>((esi + 0x130)) = edx;
    eax = g_996FA8;
    At<uint32_t>((esi + 0x134)) = eax;
    ecx = g_996FAC;
    At<uint32_t>((esi + 0x138)) = ecx;
    edx = g_996FB0;
    At<uint32_t>((esi + 0x13c)) = edx;
    eax = g_996FA0;
    At<uint32_t>((esi + 0x140)) = eax;
    ecx = g_996FA4;
    At<uint32_t>((esi + 0x144)) = ecx;
    edx = g_996FA8;
    At<uint32_t>((esi + 0x148)) = edx;
    eax = g_996FAC;
    At<uint32_t>((esi + 0x14c)) = eax;
    ecx = g_996FB0;
    At<uint32_t>((esi + 0x150)) = ecx;
    edx = g_996FA0;
    At<uint32_t>((esi + 0x154)) = edx;
    eax = g_996FA4;
    At<uint32_t>((esi + 0x158)) = eax;
    ecx = g_996FA8;
    At<uint32_t>((esi + 0x15c)) = ecx;
    edx = g_996FAC;
    At<uint32_t>((esi + 0x160)) = edx;
    eax = g_996FB0;
    At<uint32_t>((esi + 0x164)) = eax;
    ecx = g_996FA0;
    At<uint32_t>((esi + 0x168)) = ecx;
    edx = g_996FA4;
    At<uint32_t>((esi + 0x16c)) = edx;
    eax = g_996FA8;
    At<uint32_t>((esi + 0x170)) = eax;
    ecx = g_996FAC;
    At<uint32_t>((esi + 0x174)) = ecx;
    edx = g_996FB0;
    At<uint32_t>((esi + 0x178)) = edx;
    eax = g_996FA0;
    At<uint32_t>((esi + 0x17c)) = eax;
    ecx = g_996FA4;
    At<uint32_t>((esi + 0x180)) = ecx;
    edx = g_996FA8;
    At<uint32_t>((esi + 0x184)) = edx;
    eax = g_996FAC;
    At<uint32_t>((esi + 0x188)) = eax;
    ecx = g_996FB0;
    At<uint32_t>((esi + 0x18c)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0061BFD0 branches=4 indirect=0 residual=1
uint32_t ArcadeIo__helper_0061BFD0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    edi = eax;
    if (At<uint32_t>((edi + 0x20)) != 1) goto L_0061C037;
    if (At<uint32_t>((edi + 0x24)) != 0) goto L_0061C037;
    esi = At<uint32_t>((edi + 0x1c));
    esi = esi + 8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    ArcadeIo__member_006068A0();
    eax = At<uint32_t>((edi + 0x1c));
    ecx = At<uint32_t>((edi + 0x2c));
    At<uint32_t>((eax + 0x24)) = ecx;
    eax = At<uint32_t>((edi + 0x1c));
    At<uint32_t>((edi + 0x24)) = 1;
    edi = At<uint32_t>((edi + 0x30));
    ecx = At<uint32_t>((eax + 0x1b4));
    _p = ((int64_t)(int32_t)(edi) * 0x3e8);
    edi = (uint32_t)_p;
    edx = At<uint32_t>((eax + 0x1b0));
    esi = Pop32();
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_0061C020;
    ecx = edx;
    if ((int32_t)edi < (int32_t)edx) goto L_0061C020;
    ecx = edi;
    L_0061C020:
    edx = g_EAD0AC;
    At<uint32_t>((eax + 0x1ac)) = ecx;
    At<uint8_t>((eax + 0x1b8)) = 0;
    At<uint8_t>((edx + 6)) = 1;
    L_0061C037:
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0067AF90 branches=6 indirect=0 residual=2
uint32_t ArcadeIo__member_0067AF90()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    esi = eax;
    if (At<uint32_t>((esi + 0x150)) != 7) goto L_0067AFE0;
    ebx = 1;
    if (At<uint32_t>((esi + 0x160)) != ebx) goto L_0067AFE0;
    if (!ZeroFlag()) goto L_0067AFBB;
    eax = At<uint32_t>((esi + 0x128));
    goto L_0067AFC1;
    L_0067AFBB:
    eax = At<uint32_t>((esi + 0x124));
    L_0067AFC1:
    if (eax != 0x3b) goto L_0067AFE0;
    esi = esi + 0x274;
    edi = (eax + 0xffffffc7);
    L_0067AFD0:
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ArcadeIo__helper_0067DE40();
    esi = (esi + 0x44);
    edi = edi - ebx;
    if (edi != ebx) goto L_0067AFD0;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0067AFE0:
    edi = (esi + 0xc4);
    eax = (esi + 0x230);
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    cldriverpendulum__0067C930(eax, edi);
    esi = esi + 0x274;
    ebx = 2;
    edi = edi;
    L_0067B000:
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    cldriverpendulum__0067C930(esi, edi);
    esi = esi + 0x44;
    ebx = ebx - 1;
    if (!ZeroFlag()) goto L_0067B000;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0067DE40 branches=0 indirect=1 residual=0
uint32_t ArcadeIo__helper_0067DE40()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, 0x67dec0, eax, eax, edi, ebx, StackFrameBase());
    return eax;
}
// @lift 00682DE0 branches=9 indirect=0 residual=6 args=1
uint32_t ArcadeIo__member_00682DE0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double st[8];

    if ((int32_t)(eax & eax) < 0) goto L_00682F5F;
    if ((int32_t)eax <= (int32_t)3) goto L_00682F1A;
    if (eax != 4) goto L_00682F5F;
    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x138));
    fp1 = BitCastFloat(a0);
    fp2 = fp1;
    fp0 = (fp0 + fp2);
    At<float>((StackFrameBase() + 8)) = fp0;
    fp3 = BitCastFloat(a0);
    At<float>((ecx + 0x138)) = fp3;
    fp4 = static_cast<double>(g_A17890);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp3 = fp4;
    fp5 = 0.0;
    fp6 = At<float>((ecx + 0x138));
    st[(ft0 + 4) & 7] = fp6;
    st[(ft0 + 5) & 7] = fp5;
    st[(ft0 + 6) & 7] = fp3;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 4) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 2) & 7];
    fp0 = (fp0 - fp1);
    st[(ft0 + 0) & 7] = fp0;
    goto L_00682E46;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ecx + 0x138));
    fp0 = (fp0 + fp1);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    L_00682E46:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ecx + 0x138)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 2) & 7];
    fp3 = st[(ft0 + 1) & 7];
    fp1 = fp0;
    fp1 = (fp1 + At<float>((ecx + 0x144)));
    At<float>((StackFrameBase() + 8)) = fp1;
    fp2 = BitCastFloat(a0);
    At<float>((ecx + 0x144)) = fp2;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp4 = At<float>((ecx + 0x144));
    st[(ft0 + 7) & 7] = fp4;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_00682E73;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 2) & 7];
    fp0 = (fp0 - fp1);
    st[(ft0 + 0) & 7] = fp0;
    goto L_00682E84;
    L_00682E73:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ecx + 0x144));
    fp0 = (fp0 + fp1);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    L_00682E84:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ecx + 0x144)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 2) & 7];
    fp3 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ecx + 0x150));
    fp0 = (fp0 + fp1);
    At<float>((StackFrameBase() + 8)) = fp0;
    fp2 = BitCastFloat(a0);
    At<float>((ecx + 0x150)) = fp2;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp4 = At<float>((ecx + 0x150));
    st[(ft0 + 7) & 7] = fp4;
    fpu_top = (ft0 + 7) & 7;
    if (!ZeroFlag()) goto L_00682EB1;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 2) & 7];
    fp0 = (fp0 - fp1);
    st[(ft0 + 0) & 7] = fp0;
    goto L_00682EC2;
    L_00682EB1:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ecx + 0x150));
    fp0 = (fp0 + fp1);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    L_00682EC2:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((ecx + 0x150)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 2) & 7];
    fp2 = st[(ft0 + 0) & 7];
    fp4 = st[(ft0 + 1) & 7];
    fp0 = At<float>((ecx + 0x15c));
    fp1 = (fp1 + fp0);
    At<float>((StackFrameBase() + 8)) = fp1;
    fp3 = BitCastFloat(a0);
    At<float>((ecx + 0x15c)) = fp3;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 2) & 7] = fp2;
    fpu_top = (ft0 + 1) & 7;
    if (!ZeroFlag()) goto L_00682EF9;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp1 = (At<float>((ecx + 0x15c)) - fp1);
    At<float>((ecx + 0x15c)) = fp1;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    L_00682EF9:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 1) & 7];
    fp2 = st[(ft0 + 0) & 7];
    fp0 = At<float>((ecx + 0x15c));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp1 = fp2;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_00682F5D;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + At<float>((ecx + 0x15c)));
    At<float>((ecx + 0x15c)) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    L_00682F1A:
    ft0 = fpu_top;
    eax = ((eax + (eax * 2)) + 0x4e);
    fp0 = At<float>((ecx + (eax * 4)));
    ecx = (ecx + (eax * 4));
    fp0 = (fp0 + BitCastFloat(a0));
    At<float>((StackFrameBase() + 8)) = fp0;
    fp1 = BitCastFloat(a0);
    At<float>(ecx) = fp1;
    fp2 = static_cast<double>(g_A17890);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp2;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    if (ParityFlag()) goto L_00682F46;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 1) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp0 = (fp0 - fp1);
    At<float>(ecx) = fp0;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    L_00682F46:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 1) & 7] = fp0;
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_00682F5D;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + At<float>(ecx));
    At<float>(ecx) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    L_00682F5D:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_00682F5F:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0084D5A0 branches=0 indirect=0 residual=0
uint32_t ArcadeIo__member_0084D5A0()
{
    uint32_t eax;
    uint32_t esi;
    double fp0;

    eax = (esi + 0x88);
    eax = eax;
    collision_record_init();
    fp0 = 0.0;
    At<uint8_t>((esi + 0x138)) = 0;
    At<float>((esi + 0x144)) = fp0;
    At<float>((esi + 0x140)) = fp0;
    At<float>((esi + 0x13c)) = fp0;
    At<float>((esi + 0x150)) = fp0;
    At<float>((esi + 0x14c)) = fp0;
    At<float>((esi + 0x148)) = fp0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008F0500 branches=0 indirect=0 residual=0
uint32_t ArcadeIo__member_008F0500()
{
    uint32_t eax;
    uint32_t edi;

    edi = eax;
    eax = eax;
    edi = edi;
    msg_null_008E9690(edi);
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0x138)) = eax;
    At<uint32_t>(edi) = g_A14FF0;
    At<uint32_t>((edi + 0x140)) = eax;
    At<uint32_t>((edi + 0x144)) = eax;
    At<uint32_t>((edi + 0x148)) = eax;
    At<uint32_t>((edi + 0x14c)) = eax;
    At<uint32_t>((edi + 0x150)) = eax;
    At<uint32_t>((edi + 0x13c)) = g_A15C80;
    eax = edi;
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
