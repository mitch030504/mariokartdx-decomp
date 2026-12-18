// ---------------------------------------------------------------------------
// table.cpp - B23-glue group "table" (666 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/table.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00421750 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_00421750(uint32_t a0)
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    uint32_t sp_4;

    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    thunk_ciexp_008F1BE8();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp1;
    return {};
    return {};
    return {};
}
// @lift 00430053 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00430053()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edi;

    edi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00430079 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00430079()
{
    uint32_t ebx;

    ebx = Pop32();
    ebx = ebx;
    return {};
    return {};
    return {};
}
// @lift 004C27C0 branches=6 indirect=0 residual=4 args=1
uint32_t table_parse_store_004C27C0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;
    uint32_t _jt;

    if (At<uint32_t>((edi + 0xcc)) == 0) goto L_004C282E;
    ebx = At<uint32_t>((edi + 4));
    eax = At<uint32_t>((ebx + 0x10));
    ecx = (eax + 0xffffffc0);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x40;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    ecx = (ecx ^ ecx);
    if (loc_m4 == ecx) goto L_004C282D;
    esi = (edi + 0x18);
    L_004C27F0:
    edx = At<uint32_t>((ebx + 0x14));
    edx = At<uint32_t>((edx + (ecx * 4)));
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(esi) );
    edx = At<uint32_t>(edx);
    eax = (eax + At<uint32_t>((edi + 0xcc)));
    edx = At<uint8_t>((edx + g_4C2843));
    _jt = At<uint32_t>(((edx * 4) + g_4C2834));
    if (_jt==g_4C280F) goto L_004C280F;
    if (_jt==g_4C2814) goto L_004C2814;
    if (_jt==g_4C2823) goto L_004C2823;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_004C280F:
    eax = At<uint32_t>((eax + 0x1c));
    goto L_004C2817;
    L_004C2814:
    eax = At<uint32_t>((eax + 0x14));
    L_004C2817:
    edx = a0;
    edx = At<uint32_t>((edx + 0x140));
    At<uint32_t>((edx + 0x10)) = eax;
    L_004C2823:
    ecx = (ecx + 1);
    esi = (esi + 2);
    if (ecx != loc_m4) goto L_004C27F0;
    esi = Pop32();
    L_004C282D:
    ebx = Pop32();
    L_004C282E:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7270 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7270(uint32_t self)
{
    uint32_t eax;

    eax = (eax ^ eax);
    At<uint32_t>((self + 0x60)) = eax;
    At<uint16_t>((self + 0x64)) = (eax & 0xFFFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7280 branches=0 indirect=0 residual=0
uint32_t table_dispatch_005F7280()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    edi = (edi ^ edi);
    eax = (esi + 0x24);
    At<uint32_t>((esi + 0x18)) = edi;
    At<uint32_t>((esi + 0x1c)) = edi;
    At<uint32_t>((esi + 0x20)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    memset(eax, edi, 0x36, edi, esi);
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x5a)) = eax;
    At<uint32_t>((esi + 0x5e)) = eax;
    edx = (edx ^ edx);
    At<uint32_t>((esi + 0x62)) = edx;
    ecx = 0xf;
    At<uint16_t>((esi + 0x66)) = (ecx & 0xFFFFu);
    At<uint32_t>((esi + 0x68)) = edi;
    At<uint32_t>((esi + 0x6c)) = edi;
    At<uint32_t>((esi + 0x70)) = edi;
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
// @lift 005F72C0 branches=2 indirect=0 residual=0
uint32_t table_dispatch_005F72C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    edx = (edx ^ edx);
    eax = (ecx + 0x24);
    L_005F72C9:
    if (edx >= 3) goto L_005F72E9;
    ecx = 0xfff;
    esi = (ecx & 0xFFFFu);
    ecx = esi;
    esi = (0x10 << 4);
    ecx = (ecx | esi);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint16_t>((eax + 0x10)) = (ecx & 0xFFFFu);
    L_005F72E9:
    edx = (edx + 1);
    eax = (eax + 0x12);
    if ((int32_t)edx < (int32_t)3) goto L_005F72C9;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F74A0 branches=4 indirect=0 residual=2 this=ecx
uint32_t table_dispatch_005F74A0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    eax = 0x80;
    if (At<uint16_t>((self + 0x64)) < (eax & 0xFFFFu)) goto L_005F74B1;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F74B1:
    eax = At<uint16_t>((self + 0x64));
    eax = (1 >> 4);
    eax = At<uint16_t>(((eax * 2) + g_99A680));
    if ((CarryFlag()||ZeroFlag())) goto L_005F74CB;
    eax = 0xe;
    goto L_005F74D5;
    L_005F74CB:
    if (eax >= 3) goto L_005F74D5;
    eax = 3;
    L_005F74D5:
    eax = (8 << 4);
    edx = (eax & 0xFFFFu);
    eax = (self + 0x36);
    esi = 9;
    L_005F74E4:
    At<uint16_t>((eax + 0xffffffee)) = (edx & 0xFFFFu);
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    eax = eax + 2;
    esi = esi - 1;
    if (!ZeroFlag()) goto L_005F74E4;
    eax = edx;
    eax = (0x10 << 4);
    eax = (eax | edx);
    At<uint32_t>((self + 0x48)) = eax;
    At<uint32_t>((self + 0x4c)) = eax;
    At<uint32_t>((self + 0x50)) = eax;
    At<uint32_t>((self + 0x54)) = eax;
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7510 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7510(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0x30;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_9990E8));
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_9990EC));
    eax = ((eax * 2) + g_9990E8);
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    esi = Pop32();
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x62)) = (edx & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_9990E8));
    eax = ((eax * 2) + g_9990E8);
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    if (At<uint16_t>((self + 0x64)) < 0x18) goto L_005F75A4;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F75A4:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999448));
    eax = ((eax * 2) + g_999448);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F75E0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F75E0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0x18;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_9995F8));
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_9995FC));
    eax = ((eax * 2) + g_9995F8);
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    esi = Pop32();
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x62)) = (edx & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_9995F8));
    eax = ((eax * 2) + g_9995F8);
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    if (At<uint16_t>((self + 0x64)) < 0xc) goto L_005F7674;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F7674:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_9997A8));
    eax = ((eax * 2) + g_9997A8);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F76B0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F76B0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0x10;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_999880));
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_999884));
    eax = ((eax * 2) + g_999880);
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    esi = Pop32();
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x62)) = (edx & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999880));
    eax = ((eax * 2) + g_999880);
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    if (At<uint16_t>((self + 0x64)) < 8) goto L_005F7744;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F7744:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_9999A0));
    eax = ((eax * 2) + g_9999A0);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7780 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7780(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0xc;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    eax = ((eax * 2) + g_999A30);
    esi = At<uint32_t>(eax);
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x62)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_999A30));
    At<uint32_t>((self + 0x36)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_999A34));
    eax = ((eax * 2) + g_999A30);
    At<uint32_t>((self + 0x3a)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    esi = Pop32();
    if (At<uint16_t>((self + 0x64)) < (edx & 0xFFFFu)) goto L_005F780E;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F780E:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999B08));
    eax = ((eax * 2) + g_999B08);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7850 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7850(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0xc;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    eax = ((eax * 2) + g_999BE0);
    esi = At<uint32_t>(eax);
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x62)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_999BE0));
    At<uint32_t>((self + 0x36)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_999BE4));
    eax = ((eax * 2) + g_999BE0);
    At<uint32_t>((self + 0x3a)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    esi = Pop32();
    if (At<uint16_t>((self + 0x64)) < (edx & 0xFFFFu)) goto L_005F78DE;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F78DE:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999CB8));
    eax = ((eax * 2) + g_999CB8);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7920 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7920(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    edx = 0xc;
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x60)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x60));
    eax = (eax + (eax * 8));
    eax = ((eax * 2) + g_999D90);
    esi = At<uint32_t>(eax);
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x30)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    eax = (eax ^ eax);
    At<uint16_t>((self + 0x62)) = (eax & 0xFFFFu);
    eax = At<uint16_t>((self + 0x62));
    eax = (eax + (eax * 8));
    esi = At<uint32_t>(((eax * 2) + g_999D90));
    At<uint32_t>((self + 0x36)) = esi;
    esi = At<uint32_t>(((eax * 2) + g_999D94));
    eax = ((eax * 2) + g_999D90);
    At<uint32_t>((self + 0x3a)) = esi;
    esi = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = esi;
    esi = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = esi;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    esi = Pop32();
    if (At<uint16_t>((self + 0x64)) < (edx & 0xFFFFu)) goto L_005F79AE;
    edx = (edx ^ edx);
    At<uint16_t>((self + 0x64)) = (edx & 0xFFFFu);
    L_005F79AE:
    eax = At<uint16_t>((self + 0x64));
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999E68));
    eax = ((eax * 2) + g_999E68);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F79F0 branches=2 indirect=0 residual=10
uint32_t table_dispatch_005F79F0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    double fp2;
    uint32_t loc_m4;
    double fp3;
    double fp4;
    double fp5;
    uint16_t loc_m2;
    double fp6;
    double fp7;
    uint16_t loc_m8;
    double fp8;
    double fp9;

    esi = At<uint16_t>((ecx + 0x64));
    eax = esi;
    eax = (1 >> 4);
    edx = At<uint16_t>(((eax * 2) + g_99A680));
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edx;
    ebx = 0x80;
    fp0 = At<uint32_t>((StackFrameBase() + 0xfffffffc));
    fp1 = static_cast<double>(g_A17A68);
    fp0 = (fp0) / (fp1);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp2 = BitCastFloat(loc_m4);
    fp3 = fp2;
    fp4 = 1.0;
    fp3 = (fp4 - fp3);
    At<uint16_t>((StackFrameBase() + 0xfffffffe)) = FpuControlWord();
    fp5 = fp2;
    eax = static_cast<uint16_t>(loc_m2);
    fp6 = static_cast<double>(g_A17A60);
    fp5 = (fp5 * fp6);
    eax = (eax | 0xc00);
    fp7 = fp3;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    fp1 = (fp1 * fp7);
    fp1 = (fp1 + fp5);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFF8u)));
    //? wri32(c, (_r_ebp + 0xFFFFFFF8u), _fp1);
    edx = static_cast<uint16_t>(loc_m8);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFFEu)));
    fp8 = fp2;
    fp8 = (fp8 + fp8);
    At<uint16_t>((StackFrameBase() + 0xfffffffe)) = FpuControlWord();
    fp9 = fp3;
    eax = static_cast<uint16_t>(loc_m2);
    fp6 = (fp6 * fp9);
    eax = (eax | 0xc00);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    fp6 = (fp6 + fp8);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFF8u)));
    //? wri32(c, (_r_ebp + 0xFFFFFFF8u), _fp6);
    edi = static_cast<uint16_t>(loc_m8);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFFEu)));
    fp2 = (fp2 * static_cast<double>(g_A176D8));
    At<uint16_t>((StackFrameBase() + 0xfffffffe)) = FpuControlWord();
    eax = static_cast<uint16_t>(loc_m2);
    fp3 = (fp3 * static_cast<double>(g_A17858));
    eax = (eax | 0xc00);
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = eax;
    fp2 = (fp2 + fp3);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFF8u)));
    //? wri32(c, (_r_ebp + 0xFFFFFFF8u), _fp2);
    eax = static_cast<uint16_t>(loc_m8);
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFFEu)));
    if ((esi & 0xFFFFu) < (ebx & 0xFFFFu)) goto L_005F7AB9;
    esi = (esi ^ esi);
    At<uint16_t>((ecx + 0x64)) = (esi & 0xFFFFu);
    L_005F7AB9:
    edx = (4 << 4);
    edx = (edx | edi);
    edx = (4 << 4);
    edi = Pop32();
    edx = (edx | eax);
    esi = Pop32();
    eax = (ecx + 0x36);
    edx = (edx & 0xFFFFu);
    ecx = 9;
    ebx = Pop32();
    L_005F7AD1:
    At<uint16_t>((eax + 0xffffffee)) = (edx & 0xFFFFu);
    At<uint16_t>(eax) = (edx & 0xFFFFu);
    At<uint16_t>((eax + 0x12)) = (edx & 0xFFFFu);
    eax = eax + 2;
    ecx = ecx - 1;
    if (!ZeroFlag()) goto L_005F7AD1;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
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
// @lift 005F7CD0 branches=19 indirect=0 residual=16
uint32_t table_dispatch_005F7CD0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m44;
    uint32_t _jt;
    uint32_t loc_m40;
    uint32_t loc_m48;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    esi = (ecx + 0x24);
    eax = (ecx + 0x68);
    At<uint32_t>((StackFrameBase() + 0xffffffc0)) = ecx;
    edi = (edi ^ edi);
    ebx = (StackFrameBase() + 0xffffffc4);
    At<uint32_t>((StackFrameBase() + 0xffffffb8)) = esi;
    At<uint32_t>((StackFrameBase() + 0xffffffbc)) = eax;
    L_005F7CF7:
    edx = loc_m44;
    eax = At<uint32_t>(edx);
    if (eax > 0xb) goto L_005F7D96;
    _jt = At<uint32_t>(((eax * 4) + g_5F7DEC));
    if (_jt==g_5F7D0C) goto L_005F7D0C;
    if (_jt==g_5F7D32) goto L_005F7D32;
    if (_jt==g_5F7D3E) goto L_005F7D3E;
    if (_jt==g_5F7D4A) goto L_005F7D4A;
    if (_jt==g_5F7D56) goto L_005F7D56;
    if (_jt==g_5F7D62) goto L_005F7D62;
    if (_jt==g_5F7D6B) goto L_005F7D6B;
    if (_jt==g_5F7D72) goto L_005F7D72;
    if (_jt==g_5F7D79) goto L_005F7D79;
    if (_jt==g_5F7D80) goto L_005F7D80;
    if (_jt==g_5F7D87) goto L_005F7D87;
    if (_jt==g_5F7D8E) goto L_005F7D8E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005F7D0C:
    if (edi >= 3) goto L_005F7D96;
    eax = (eax ^ eax);
    L_005F7D17:
    edx = (eax & 0xFFFFu);
    eax = edx;
    edx = (0x10 << 4);
    eax = (eax | edx);
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 4)) = eax;
    At<uint32_t>((esi + 8)) = eax;
    At<uint32_t>((esi + 0xc)) = eax;
    At<uint16_t>((esi + 0x10)) = (eax & 0xFFFFu);
    goto L_005F7D96;
    L_005F7D32:
    if (edi >= 3) goto L_005F7D96;
    eax = 0xf00;
    goto L_005F7D17;
    L_005F7D3E:
    if (edi >= 3) goto L_005F7D96;
    eax = 0xf0;
    goto L_005F7D17;
    L_005F7D4A:
    if (edi >= 3) goto L_005F7D96;
    eax = 0xf;
    goto L_005F7D17;
    L_005F7D56:
    if (edi >= 3) goto L_005F7D96;
    eax = 0xfff;
    goto L_005F7D17;
    L_005F7D62:
    eax = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network__helper_005F71B0(edi, esi, ebx);
    goto L_005F7D93;
    L_005F7D6B:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F7510(ecx);
    goto L_005F7D93;
    L_005F7D72:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F75E0(ecx);
    goto L_005F7D93;
    L_005F7D79:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F76B0(ecx);
    goto L_005F7D93;
    L_005F7D80:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F7780(ecx);
    goto L_005F7D93;
    L_005F7D87:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F7850(ecx);
    goto L_005F7D93;
    L_005F7D8E:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    table_dispatch_005F7920(ecx);
    L_005F7D93:
    ecx = loc_m40;
    L_005F7D96:
    eax = At<uint32_t>(esi);
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>((StackFrameBase() + 0xffffffbc)) = (loc_m44 + 4);
    At<uint32_t>(ebx) = eax;
    eax = At<uint32_t>((esi + 8));
    At<uint32_t>((ebx + 4)) = edx;
    edx = At<uint32_t>((esi + 0xc));
    At<uint32_t>((ebx + 8)) = eax;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((esi + 0x10)) & 0xFFFFu);
    At<uint32_t>((ebx + 0xc)) = edx;
    At<uint16_t>((ebx + 0x10)) = (eax & 0xFFFFu);
    edi = (edi + 1);
    esi = (esi + 0x12);
    ebx = (ebx + 0x12);
    if ((int32_t)edi < (int32_t)3) goto L_005F7CF7;
    edi = loc_m48;
    ecx = 0xd;
    esi = (StackFrameBase() + 0xffffffc4);
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    ecx = loc_m4;
    At<uint16_t>(edi) = At<uint16_t>(esi);
    //? _r_esi += (c->df ? -2 : 2);
    //? _r_edi += (c->df ? -2 : 2);
    edi = Pop32();
    esi = Pop32();
    ecx = (ecx ^ StackFrameBase());
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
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
// @lift 005F7E50 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7E50(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x20)) = 0x78;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7E60 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7E60(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x20)) = 0x3c;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7E70 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7E70(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x20)) = 0x14;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7E80 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7E80(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x20)) = 0x18;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7E90 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7E90(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x20)) = 0xa;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7EA0 branches=2 indirect=0 residual=2 this=ecx
uint32_t table_dispatch_005F7EA0(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 0x20));
    if ((SignFlag()==OverflowFlag())) goto L_005F7EAD;
    if ((SignFlag()==OverflowFlag())) goto L_005F7EE2;
    L_005F7EAD:
    eax = 0x44444444;
    At<uint32_t>((self + 0x24)) = eax;
    At<uint32_t>((self + 0x28)) = eax;
    At<uint32_t>((self + 0x2c)) = eax;
    At<uint32_t>((self + 0x30)) = eax;
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    At<uint32_t>((self + 0x36)) = eax;
    At<uint32_t>((self + 0x3a)) = eax;
    At<uint32_t>((self + 0x3e)) = eax;
    At<uint32_t>((self + 0x42)) = eax;
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    At<uint32_t>((self + 0x48)) = eax;
    At<uint32_t>((self + 0x4c)) = eax;
    At<uint32_t>((self + 0x50)) = eax;
    At<uint32_t>((self + 0x54)) = eax;
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    L_005F7EE2:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7EF0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7EF0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_99A5F0;
    At<uint32_t>((self + 0x24)) = eax;
    edx = g_99A5F4;
    At<uint32_t>((self + 0x28)) = edx;
    eax = g_99A5F8;
    At<uint32_t>((self + 0x2c)) = eax;
    edx = g_99A5FC;
    At<uint32_t>((self + 0x30)) = edx;
    eax = (eax & ~0xFFFFu) | (static_cast<uint16_t>(g_99A600) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    edx = g_99A5F0;
    At<uint32_t>((self + 0x36)) = edx;
    eax = g_99A5F4;
    At<uint32_t>((self + 0x3a)) = eax;
    edx = g_99A5F8;
    At<uint32_t>((self + 0x3e)) = edx;
    eax = g_99A5FC;
    At<uint32_t>((self + 0x42)) = eax;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(g_99A600) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7F50 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7F50(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_99A602;
    At<uint32_t>((self + 0x24)) = eax;
    edx = g_99A606;
    At<uint32_t>((self + 0x28)) = edx;
    eax = g_99A60A;
    At<uint32_t>((self + 0x2c)) = eax;
    edx = g_99A60E;
    At<uint32_t>((self + 0x30)) = edx;
    eax = (eax & ~0xFFFFu) | (static_cast<uint16_t>(g_99A612) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    edx = g_99A602;
    At<uint32_t>((self + 0x36)) = edx;
    eax = g_99A606;
    At<uint32_t>((self + 0x3a)) = eax;
    edx = g_99A60A;
    At<uint32_t>((self + 0x3e)) = edx;
    eax = g_99A60E;
    At<uint32_t>((self + 0x42)) = eax;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(g_99A612) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7FB0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F7FB0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_99A614;
    At<uint32_t>((self + 0x24)) = eax;
    edx = g_99A618;
    At<uint32_t>((self + 0x28)) = edx;
    eax = g_99A61C;
    At<uint32_t>((self + 0x2c)) = eax;
    edx = g_99A620;
    At<uint32_t>((self + 0x30)) = edx;
    eax = (eax & ~0xFFFFu) | (static_cast<uint16_t>(g_99A624) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    edx = g_99A614;
    At<uint32_t>((self + 0x36)) = edx;
    eax = g_99A618;
    At<uint32_t>((self + 0x3a)) = eax;
    edx = g_99A61C;
    At<uint32_t>((self + 0x3e)) = edx;
    eax = g_99A620;
    At<uint32_t>((self + 0x42)) = eax;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(g_99A624) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F8010 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F8010(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_99A626;
    At<uint32_t>((self + 0x24)) = eax;
    edx = g_99A62A;
    At<uint32_t>((self + 0x28)) = edx;
    eax = g_99A62E;
    At<uint32_t>((self + 0x2c)) = eax;
    edx = g_99A632;
    At<uint32_t>((self + 0x30)) = edx;
    eax = static_cast<uint16_t>(g_99A636);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    edx = g_99A626;
    At<uint32_t>((self + 0x36)) = edx;
    eax = g_99A62A;
    At<uint32_t>((self + 0x3a)) = eax;
    edx = g_99A62E;
    At<uint32_t>((self + 0x3e)) = edx;
    eax = g_99A632;
    At<uint32_t>((self + 0x42)) = eax;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(g_99A636) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    eax = g_99A66E;
    At<uint32_t>((self + 0x48)) = eax;
    edx = g_99A672;
    At<uint32_t>((self + 0x4c)) = edx;
    eax = g_99A676;
    At<uint32_t>((self + 0x50)) = eax;
    edx = g_99A67A;
    At<uint32_t>((self + 0x54)) = edx;
    eax = static_cast<uint16_t>(g_99A67E);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F80A0 branches=2 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_005F80A0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    eax = 0x3c;
    eax = (eax - At<uint32_t>((self + 0x20)));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    edx = eax;
    edx = (edx & 0x80000007);
    if ((int32_t)(edx & 0x80000007) >= 0) goto L_005F80BD;
    edx = (edx - 1);
    edx = (edx | 0xfffffff8);
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 16u);
    L_005F80BD:
    eax = (eax & 0x80000003);
    edx = (edx + (edx * 8));
    esi = At<uint32_t>(((edx * 2) + g_999F40));
    At<uint32_t>((self + 0x24)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F44));
    At<uint32_t>((self + 0x28)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F48));
    At<uint32_t>((self + 0x2c)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F4C));
    At<uint32_t>((self + 0x30)) = esi;
    esi = (esi & ~0xFFFFu) | (At<uint16_t>(((edx * 2) + g_999F50)) & 0xFFFFu);
    At<uint16_t>((self + 0x34)) = (esi & 0xFFFFu);
    esi = At<uint32_t>(((edx * 2) + g_999F40));
    At<uint32_t>((self + 0x36)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F44));
    At<uint32_t>((self + 0x3a)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F48));
    At<uint32_t>((self + 0x3e)) = esi;
    esi = At<uint32_t>(((edx * 2) + g_999F4C));
    At<uint32_t>((self + 0x42)) = esi;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(((edx * 2) + g_999F50)) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    if ((int32_t)(eax & 0x80000003) >= 0) goto L_005F8134;
    eax = (eax - 1);
    eax = (eax | 0xfffffffc);
    eax = eax + 1;
    L_005F8134:
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_999FD0));
    eax = ((eax * 2) + g_999FD0);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + 0x10)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F8170 branches=1 indirect=0 residual=2 this=ecx
uint32_t table_dispatch_005F8170(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    int64_t _p;

    (void)_p; // written only
    esi = At<uint32_t>((self + 0x20));
    eax = 0x88888889;
    _p = ((int64_t)(int32_t)eax * esi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + esi;
    edx = ((uint32_t)((int32_t)4 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = eax + edx;
    eax = (eax & 0x80000001);
    if ((int32_t)(eax & 0x80000001) >= 0) goto L_005F8193;
    eax = (eax - 1);
    eax = (eax | 0xfffffffe);
    eax = eax + 1;
    L_005F8193:
    eax = (eax + (eax * 8));
    edx = At<uint32_t>(((eax * 2) + g_998C44));
    At<uint32_t>((self + 0x24)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C48));
    At<uint32_t>((self + 0x28)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C4C));
    At<uint32_t>((self + 0x2c)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C50));
    At<uint32_t>((self + 0x30)) = edx;
    edx = At<uint16_t>(((eax * 2) + g_998C54));
    At<uint16_t>((self + 0x34)) = (edx & 0xFFFFu);
    edx = At<uint32_t>(((eax * 2) + g_998C44));
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C48));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C4C));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C50));
    At<uint32_t>((self + 0x42)) = edx;
    edx = At<uint16_t>(((eax * 2) + g_998C54));
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    edx = At<uint32_t>(((eax * 2) + g_998C44));
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C48));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C4C));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>(((eax * 2) + g_998C50));
    At<uint32_t>((self + 0x54)) = edx;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>(((eax * 2) + g_998C54)) & 0xFFFFu);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F8240 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_005F8240(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_99A234;
    At<uint32_t>((self + 0x24)) = eax;
    edx = g_99A238;
    At<uint32_t>((self + 0x28)) = edx;
    eax = g_99A23C;
    At<uint32_t>((self + 0x2c)) = eax;
    edx = g_99A240;
    At<uint32_t>((self + 0x30)) = edx;
    eax = static_cast<uint16_t>(g_99A244);
    At<uint16_t>((self + 0x34)) = (eax & 0xFFFFu);
    edx = g_99A234;
    At<uint32_t>((self + 0x36)) = edx;
    eax = g_99A238;
    At<uint32_t>((self + 0x3a)) = eax;
    edx = g_99A23C;
    At<uint32_t>((self + 0x3e)) = edx;
    eax = g_99A240;
    At<uint32_t>((self + 0x42)) = eax;
    edx = (edx & ~0xFFFFu) | (static_cast<uint16_t>(g_99A244) & 0xFFFFu);
    At<uint16_t>((self + 0x46)) = (edx & 0xFFFFu);
    eax = g_99A246;
    At<uint32_t>((self + 0x48)) = eax;
    edx = g_99A24A;
    At<uint32_t>((self + 0x4c)) = edx;
    eax = g_99A24E;
    At<uint32_t>((self + 0x50)) = eax;
    edx = g_99A252;
    At<uint32_t>((self + 0x54)) = edx;
    eax = static_cast<uint16_t>(g_99A256);
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F82D0 branches=0 indirect=0 residual=4 this=ecx
uint32_t table_dispatch_005F82D0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = 0x18;
    eax = (eax - At<uint32_t>((self + 0x20)));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    esi = eax;
    esi = ((uint32_t)((int32_t)1 >> 4));
    eax = esi;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 0xc;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (edx + (edx * 8));
    edx = At<uint32_t>(((eax + (eax * 1)) + g_99A018));
    At<uint32_t>((self + 0x24)) = edx;
    edx = At<uint32_t>(((eax + (eax * 1)) + g_99A01C));
    eax = eax + eax;
    At<uint32_t>((self + 0x28)) = edx;
    edx = At<uint32_t>((eax + g_99A020));
    At<uint32_t>((self + 0x2c)) = edx;
    edx = At<uint32_t>((eax + g_99A024));
    At<uint32_t>((self + 0x30)) = edx;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + g_99A028)) & 0xFFFFu);
    eax = (eax + g_99A0F0);
    At<uint16_t>((self + 0x34)) = (edx & 0xFFFFu);
    edx = At<uint32_t>(eax);
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = edx;
    eax = At<uint16_t>((eax + 0x10));
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    eax = esi;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    esi = 6;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    esi = Pop32();
    eax = (edx + (edx * 8));
    edx = At<uint32_t>(((eax * 2) + g_99A1C8));
    eax = ((eax * 2) + g_99A1C8);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = At<uint16_t>((eax + 0x10));
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F8390 branches=0 indirect=0 residual=4 this=ecx
uint32_t table_dispatch_005F8390(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    esi = At<uint32_t>((self + 0x20));
    eax = 0x78;
    eax = (eax - esi);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    edi = 0x14;
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (edx + (edx * 8));
    edx = At<uint32_t>(((eax + (eax * 1)) + g_99A258));
    eax = (eax + eax);
    At<uint32_t>((self + 0x24)) = edx;
    edx = At<uint32_t>((eax + g_99A25C));
    At<uint32_t>((self + 0x28)) = edx;
    edx = At<uint32_t>((eax + g_99A260));
    At<uint32_t>((self + 0x2c)) = edx;
    edx = At<uint32_t>((eax + g_99A264));
    At<uint32_t>((self + 0x30)) = edx;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + g_99A268)) & 0xFFFFu);
    eax = (eax + g_99A3C0);
    At<uint16_t>((self + 0x34)) = (edx & 0xFFFFu);
    edx = At<uint32_t>(eax);
    At<uint32_t>((self + 0x36)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x3a)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x3e)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x42)) = edx;
    eax = At<uint16_t>((eax + 0x10));
    At<uint16_t>((self + 0x46)) = (eax & 0xFFFFu);
    eax = 0x3c;
    eax = (eax - esi);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    eax = eax - edx;
    eax = ((uint32_t)((int32_t)1 >> 4));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    esi = 0xa;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    esi = Pop32();
    eax = (edx + (edx * 8));
    edx = At<uint32_t>(((eax * 2) + g_99A528));
    eax = ((eax * 2) + g_99A528);
    At<uint32_t>((self + 0x48)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x50)) = edx;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x54)) = edx;
    eax = At<uint16_t>((eax + 0x10));
    At<uint16_t>((self + 0x58)) = (eax & 0xFFFFu);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00602B20 branches=12 indirect=0 residual=3
uint32_t table_dispatch_00602B20()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = g_EC2A08;
    esi = ecx;
    edi = 2;
    if (!ZeroFlag()) goto L_00602B7A;
    edx = 0x1f4;
    eax = esi;
    if ((int32_t)At<uint32_t>((esi + 0xae0)) <= (int32_t)0) goto L_00602B5E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x11e, g_9B5874, 0x3e, 0xffffffff, edi, esi, ebx);
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602B5E:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x11e, g_9B5934, 0x42, 0xffff0000);
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602B7A:
    if (!ZeroFlag()) goto L_00602BC5;
    At<uint32_t>((esi + 0x48)) = edi;
    At<uint32_t>((esi + 0x4c)) = 1;
    if ((int32_t)At<uint32_t>((esi + 0xadc)) <= (int32_t)0) goto L_00602BB8;
    eax = At<uint32_t>((ebx + 0x188));
    if ((eax & eax) == 0) goto L_00602BA5;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    thread_object_init_005F56F0();
    L_00602BA5:
    eax = g_EC2A08;
    At<uint8_t>((eax + 0x1a2)) = 0;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSequenceBoot__member_005F6F10();
    L_00602BB8:
    edi = Pop32();
    At<uint32_t>((esi + 0x70)) = 0;
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602BC5:
    eax = g_EC29EC;
    if (At<uint8_t>((eax + 4)) != 0) goto L_00602BE0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clQRReadScene__helper_0084BF00();
    eax = g_EC29EC;
    if (At<uint8_t>((eax + 4)) == 0) goto L_00602C5A;
    L_00602BE0:
    if (At<uint32_t>((esi + 0x48)) == edi) goto L_00602C5A;
    At<uint32_t>((esi + 0x48)) = edi;
    edi = g_EC3730;
    ecx = (edi + 0xd58);
    At<uint8_t>((ebx + 0x197)) = 1;
    At<uint32_t>((esi + 0x4c)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ecx, 0, 0x50);
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0xda8)) = eax;
    At<uint32_t>((edi + 0xdac)) = eax;
    eax = At<uint32_t>((ebx + 0x188));
    if ((eax & eax) == 0) goto L_00602C2C;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    thread_object_init_005F56F0();
    L_00602C2C:
    edx = g_EC2A08;
    At<uint8_t>((edx + 0x1a2)) = 0;
    if ((int32_t)At<uint32_t>((esi + 0xadc)) <= (int32_t)0) goto L_00602BB8;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clSequenceBoot__member_005F6F10();
    edi = Pop32();
    At<uint32_t>((esi + 0x70)) = 0;
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602C5A:
    if ((CarryFlag()||ZeroFlag())) goto L_00602C7E;
    if (At<uint32_t>((esi + 0x48)) != 1) goto L_00602C77;
    eax = g_AAAC3C;
    edi = At<uint32_t>(eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    error_queue_emit(0x47);
    L_00602C77:
    At<uint32_t>((esi + 0x48)) = 3;
    L_00602C7E:
    edx = 0xb;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 00602F30 branches=14 indirect=0 residual=3
uint32_t table_dispatch_00602F30()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = ecx;
    eax = At<uint32_t>((ebx + 0x50));
    ecx = 2;
    edi = g_EC2A08;
    if (!ZeroFlag()) goto L_00602F89;
    edx = 0x1f4;
    eax = ebx;
    if ((int32_t)At<uint32_t>((ebx + 0xad4)) <= (int32_t)0) goto L_00602F6E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x152, g_9B5874, 0x3e, 0xffffffff, edi, ebx);
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602F6E:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x152, g_9B5934, 0x42, 0xffff0000);
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602F89:
    edx = (edx ^ edx);
    if (!ZeroFlag()) goto L_00602FD0;
    At<uint8_t>((edi + 0x1a2)) = 1;
    if (At<uint32_t>((ebx + 0x50)) == ecx) goto L_00602FCB;
    At<uint32_t>((ebx + 0x50)) = ecx;
    At<uint32_t>((ebx + 0x54)) = 1;
    if ((int32_t)At<uint32_t>((ebx + 0xad8)) <= (int32_t)edx) goto L_00602FC5;
    eax = g_EC3734;
    if (At<uint32_t>((eax + 4)) != 6) goto L_00602FC5;
    At<uint32_t>((eax + 4)) = edx;
    At<uint8_t>((eax + 0x117)) = (edx & 0xFFu);
    L_00602FC5:
    At<uint32_t>((ebx + 0x70)) = edx;
    At<uint32_t>((ebx + 0x78)) = edx;
    L_00602FCB:
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602FD0:
    if (eax != 3) goto L_00602FF7;
    edx = 0x1f4;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x152, g_9B5840, 0x3f, 0xffff0000);
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_00602FF7:
    eax = (eax & ~0xFFu) | (At<uint8_t>((edi + 0x198)) & 0xFFu);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_00603025;
    if (At<uint8_t>((edi + 0x194)) == (edx & 0xFFu)) goto L_00603023;
    edx = g_EC3738;
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (eax & 0xFFu);
    esi = (esi ^ esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    banapass_cmd_wrapper(edx, ecx, esi);
    goto L_0060303A;
    L_00603023:
    L_00603025:
    edx = g_EC3738;
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (eax & 0xFFu);
    esi = (esi ^ esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    banapass_cmd_wrapper(edx, ecx);
    L_0060303A:
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_0060309A;
    esi = 2;
    if (At<uint32_t>((ebx + 0x50)) == esi) goto L_0060309A;
    edx = 0x1f4;
    eax = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    message_queue_push(0x152, g_9B5874, 0x3e, 0xffffffff);
    eax = g_EC2A08;
    edx = g_EC3734;
    At<uint8_t>((eax + 0x1a2)) = 1;
    At<uint32_t>((ebx + 0x50)) = esi;
    At<uint8_t>((edi + 0x194)) = 1;
    ecx = (ecx ^ ecx);
    At<uint32_t>((ebx + 0x54)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x4_00601AD0();
    eax = (eax ^ eax);
    esi = Pop32();
    At<uint32_t>((ebx + 0x70)) = eax;
    At<uint32_t>((ebx + 0x78)) = eax;
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0060309A:
    if ((CarryFlag()||ZeroFlag())) goto L_006030D4;
    if (At<uint32_t>((ebx + 0x50)) != 1) goto L_006030D4;
    if (At<uint8_t>((edi + 0x198)) == 0) goto L_006030BE;
    ecx = g_AAAC3C;
    edi = At<uint32_t>(ecx);
    goto L_006030C8;
    L_006030BE:
    edx = g_AAAC3C;
    edi = At<uint32_t>(edx);
    L_006030C8:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    error_queue_emit(0x43, 0x44);
    At<uint32_t>((ebx + 0x50)) = 3;
    L_006030D4:
    edx = 0xd;
    ecx = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    esi = Pop32();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 00603720 branches=8 indirect=0 residual=1
uint32_t table_dispatch_00603720()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    eax = At<uint32_t>((edi + 0x60));
    if (!ZeroFlag()) goto L_00603799;
    if (g_EC2A00 == 0) goto L_0060377B;
    eax = g_EC29FC;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    net_state_active_3_8(eax, edi);
    edx = 0x1f4;
    eax = edi;
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_00603764;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    message_queue_push(0x1d4, g_9B599C, 0x3f, 0xffff0000);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00603764:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    message_queue_push(0x1d4, g_9B59A4, 0x45, 0xffffffff);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_0060377B:
    L_00603784:
    edx = 0x1f4;
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    message_queue_push(0x1d4, g_9B59B4, 0x45, 0xffffffff);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00603799:
    if (eax != 2) goto L_006037A9;
    goto L_00603784;
    L_006037A9:
    if (eax != 1) goto L_006037D8;
    esi = g_EC2A00;
    if ((esi & esi) == 0) goto L_00603812;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    msg_all_netcheck_timeout_auth__00461EE0(esi, g_9B5874, 0x3e, 0xffffffff);
    if (eax != 5) goto L_006037E9;
    At<uint32_t>((edi + 0x60)) = 2;
    At<uint32_t>((edi + 0x64)) = 1;
    At<uint32_t>((edi + 0x70)) = 0;
    L_006037D8:
    edx = 0x12;
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_006037E9:
    if (eax != 6) goto L_006037D8;
    At<uint32_t>((edi + 0x60)) = 3;
    At<uint32_t>((edi + 0x64)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clock_validator();
    edx = 0x12;
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00603812:
    esi = Pop32();
    At<uint32_t>((edi + 0x60)) = 2;
    At<uint32_t>((edi + 0x64)) = 1;
    At<uint32_t>((edi + 0x70)) = 0;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 00604230 branches=7 indirect=0 residual=1
uint32_t table_dispatch_00604230()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    eax = At<uint32_t>((esi + 0x68));
    edi = g_EC2A08;
    if (eax != 2) goto L_006042AB;
    At<uint32_t>((esi + 0xa7c)) += 1;
    eax = At<uint32_t>((esi + 0xa7c));
    eax = (eax + (eax * 4));
    At<uint32_t>(((esi + (eax * 4)) + 0x84)) = 0x1f4;
    eax = At<uint32_t>((esi + 0xa7c));
    ecx = (eax + (eax * 4));
    At<uint32_t>(((esi + (ecx * 4)) + 0x88)) = 0x256;
    eax = At<uint32_t>((esi + 0xa7c));
    edx = (eax + (eax * 4));
    At<uint32_t>(((esi + (edx * 4)) + 0x7c)) = g_9B5A78;
    eax = At<uint32_t>((esi + 0xa7c));
    eax = (eax + (eax * 4));
    At<uint32_t>(((esi + (eax * 4)) + 0x80)) = 0x4a;
    eax = At<uint32_t>((esi + 0xa7c));
    ecx = ((eax + (eax * 4)) + 0x23);
    edi = Pop32();
    At<uint32_t>((esi + (ecx * 4))) = 0xffffffff;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_006042AB:
    if (eax != 3) goto L_006042CF;
    edx = 0x1f4;
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    message_queue_push(0x256, g_9B59A4, 0x45, 0xffffffff, edi, esi);
    edi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_006042CF:
    if (eax != 1) goto L_0060438F;
    if (!ZeroFlag()) goto L_00604311;
    if (At<uint8_t>((edi + 0x198)) == 0) goto L_00604311;
    edx = (edx ^ edx);
    ecx = esi;
    edx = (edx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    At<uint32_t>((esi + 0x6c)) = eax;
    At<uint32_t>((esi + 0x70)) = 0;
    edx = edx + 2;
    At<uint32_t>((esi + 0x68)) = edx;
    edx = (eax + 0x16);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00604311:
    if (static_cast<uint8_t>(g_EAEED5) != 0) goto L_00604340;
    edx = 0x17;
    ecx = esi;
    At<uint32_t>((esi + 0x68)) = 3;
    At<uint32_t>((esi + 0x6c)) = 1;
    At<uint32_t>((esi + 0x70)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00604340:
    eax = g_EC2A0C;
    if (At<uint32_t>(eax) == 0xf) goto L_00604361;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    internetclient__004648D0(eax);
    edx = 0x17;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_00604361:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    alias_of_net_state_active_3_8_0071DAD0();
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = edi;
    At<uint32_t>((esi + 0x6c)) = 1;
    At<uint32_t>((esi + 0x70)) = 0;
    ecx = ecx + 2;
    At<uint32_t>((esi + 0x68)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    alias_of_network_seen_in_caller_cluster_00464670_005F9880();
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    gameserver_checkalive_start();
    L_0060438F:
    edx = 0x17;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    allnet_check_page_emit();
    edi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 006062D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_006062D0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x606366, g_9B0DE8, 1, 1, edx, 0x606336, 0x606329, ecx, 0x606319, eax, 0xffffffff, 0x606306, edx, 0x6062f6, ecx, 0xffffffff, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 00606390 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00606390()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x6063f8, 0x6063eb, eax, 0x6063db, edx, 0xffffffff, 0x6063cc, ecx, 0x6063bc, eax, 0xffffffff, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 00606410 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00606410()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x606478, 0x60646b, eax, 0x60645b, edx, 0xffffffff, 0x60644c, ecx, 0x60643c, eax, 0xffffffff, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 0060C390 branches=2 indirect=0 residual=0
uint32_t table_dispatch_0060C390()
{
    uint32_t eax;
    uint32_t ecx;

    eax = g_EC3748;
    if ((eax & eax) == 0) goto L_0060C3AE;
    if (At<uint32_t>((eax + 0x1c)) != 4) goto L_0060C3AE;
    eax = At<uint32_t>((ecx + 0x40));
    eax = eax;
    clGameDemoTask_C01__vtable_init_0060B7D0(ecx, eax);
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    L_0060C3AE:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0060C690 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0060C690()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x60c92b, 0x60c908, ecx, 0x60c8cb, ecx, 0x60c8bb, edi, g_995F68, 7, 1, 0x60c8a6, eax, 0, 0, 0x60c880, eax, 1, 0x60c836, 0x60c82d, ecx, 0x60c7f9, 0x60c7ee, g_995F68, 7, 0x60c7ba, 0x60c7b1, ecx, 0x60c77e, edx, 0x60c775, ecx, 0x60c744, 0x60c73b, ecx, 0x60c704, ecx, ebx, 0x60c6fa, 0x60c6ed, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 0060CD70 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060CD70(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0, 0x60ce38, eax, 0x60ce21, 0xc78f0, 0x60ce10, 1, 0x60cde8, ecx, 0x60cdb0, eax, eax, edi, esi, eax, g_90C22B, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 0060CE70 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060CE70(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 1, 0x60cf21, eax, 0x60cf0a, 0xc78f0, 0x60cef9, 1, 0x60cee1, ecx, 0x60ceb0, eax, eax, edi, esi, eax, g_90C22B, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 0060CF50 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060CF50(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 0x60cf92, ecx, 0x60cf6f, eax, esi, StackFrameBase());
    return eax;
}
// @lift 0060CFB0 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060CFB0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, esi, 0x60cfdc, eax, edi, StackFrameBase());
    return eax;
}
// @lift 0060D5B0 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060D5B0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x60d61f, eax, ecx, 0x60d60b, esi, edi, ebx, 0x60d5d0, eax, esi, ecx, StackFrameBase());
    return eax;
}
// @lift 0060D660 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_0060D660(uint32_t self)
{
    uint32_t eax;

    if (At<uint8_t>((self + 0x44)) == 0) goto L_0060D671;
    eax = At<uint32_t>(self);
    At<uint32_t>((self + 0x40)) = eax;
    At<uint32_t>(self) = 9;
    L_0060D671:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0060D680 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060D680(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, esi, StackFrameBase());
    return eax;
}
// @lift 0060D6D0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_0060D6D0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    VCall(edx, self, eax);
    return eax;
}
// @lift 0060D700 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0060D700(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x60d71f, ecx, edi, esi, StackFrameBase());
    return eax;
}
// @lift 006102D0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_006102D0(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x1c)) = 2;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 006102E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_006102E0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, ebx, 8, ebx, 1, ebx, 0x610387, 0x228, 0x610377, 0x610360, 0x61034d, ecx, 0x610338, ecx, 0x610325, ecx, ebx, edi, esi, ebx);
    return {};
}
// @lift 006103E0 branches=5 indirect=0 residual=3
uint32_t table_dispatch_006103E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    edi = ecx;
    eax = At<uint32_t>((edi + 0x20));
    eax = eax - 0;
    if (eax == 0) goto L_00610402;
    eax = eax - 1;
    if (eax == 0) goto L_006103F7;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_00610414;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_006103F7:
    eax = eax;
    edi = edi;
    clGameDemoMapLoader__member_006100E0(edi);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_00610414;
    goto L_00610408;
    L_00610402:
    eax = eax;
    edi = edi;
    asset_bin_0060FBB0(edi);
    L_00610408:
    eax = At<uint32_t>((edi + 0x20));
    if ((SignFlag()==OverflowFlag())) goto L_00610414;
    //? _r_eax = flags_inc_m(c, _r_eax, 4, 16u);
    At<uint32_t>((edi + 0x20)) = eax;
    L_00610414:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00610420 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00610420()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x61048b, 0x61045f, edi, esi, ebx);
    return eax;
}
// @lift 00610510 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00610510()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edi, esi, ebx);
    return eax;
}
// @lift 00610650 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_00610650(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, edi, 0x6106ca, 0x6106be, 0x3c, 0x6106b0, 0x6106a5, 0x610696, 0x61068b, ecx, esi, StackFrameBase());
    return {};
}
// @lift 006108B0 branches=7 indirect=0 residual=4
uint32_t table_dispatch_006108B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    eax = At<uint32_t>((esi + 0x20));
    eax = eax - 0;
    if (eax == 0) goto L_006108D8;
    //? _r_eax = flags_dec_m(c, _r_eax, 4, 18u);
    if (eax == 0) goto L_006108CB;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_00610948;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_006108CB:
    At<uint32_t>((esi + 0x20)) = 2;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_006108D8:
    if (At<uint32_t>((esi + 0x24e4)) == 0) goto L_0061093C;
    if (At<uint32_t>((esi + 0x2500)) == 0) goto L_0061093C;
    edi = 0x10;
    edx = At<uint32_t>((esi + 0x250c));
    goto L_00610906;
    edx = (esi + 0x250c);
    L_00610906:
    ecx = At<uint32_t>((esi + 0x24f0));
    goto L_0061091C;
    ecx = (esi + 0x24f0);
    L_0061091C:
    eax = (esi + 0x24d4);
    if (At<uint32_t>((esi + 0x24e8)) < edi) goto L_0061092C;
    eax = At<uint32_t>(eax);
    L_0061092C:
    edi = (esi + 0xc782c);
    edx = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clLineManager__helper_0068DFD0(ecx, edx, edi, esi);
    edi = Pop32();
    L_0061093C:
    eax = At<uint32_t>((esi + 0x20));
    if ((SignFlag()==OverflowFlag())) goto L_00610948;
    //? _r_eax = flags_inc_m(c, _r_eax, 4, 16u);
    At<uint32_t>((esi + 0x20)) = eax;
    L_00610948:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
// @lift 00611090 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00611090()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, 0x611143, eax, 0x611113, eax, edi, esi, StackFrameBase());
    return eax;
}
// @lift 00611960 branches=1 indirect=0 residual=1
uint32_t table_dispatch_00611960()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ebx = ecx;
    esi = (ebx + 8);
    edi = 3;
    ecx = ecx;
    L_00611970:
    eax = At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clKartBodyObj__helper_0068D010(edi, esi, ebx);
    esi = esi + 4;
    edi = edi - 1;
    if (!ZeroFlag()) goto L_00611970;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    draw_object_any_active_006118C0(ebx);
    edi = Pop32();
    ecx = (ecx ^ ecx);
    esi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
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
// @lift 00612100 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_00612100(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x61217a, eax, ecx, 0x61216a, ecx, 0x612116, esi, StackFrameBase());
    return eax;
}
// @lift 00613160 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_00613160(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, 0x613220, ecx, 0x6131e7, edi, 0x6131e1, edi, 0x6131d8, ecx, edi, ebx, 0x613190, edx, esi, ecx, StackFrameBase());
    return {};
}
// @lift 00613F00 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00613F00()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0061A630 branches=0 indirect=0 residual=0
uint32_t table_dispatch_0061A630()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0061A640 branches=0 indirect=0 residual=0
uint32_t table_dispatch_0061A640()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0061A660 branches=0 indirect=0 residual=0
uint32_t table_dispatch_0061A660()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0064A590 branches=2 indirect=0 residual=0
uint32_t table_lookup_0x996CF0_0064A590()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_996CF0;
    ecx = (ecx ^ ecx);
    L_0064A597:
    if (At<uint32_t>(eax) == edx) goto L_0064A5A6;
    ecx = (ecx + 1);
    eax = (eax + 0x14);
    if (ecx < 0xc) goto L_0064A597;
    eax = (eax ^ eax);
    L_0064A5A6:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00660230 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00660230()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0069E460 branches=3 indirect=0 residual=0
uint32_t table_search_0xA8F4A8_0069E460()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = (esi ^ esi);
    L_0069E463:
    edx = At<uint32_t>(((esi * 4) + g_A8F4A8));
    eax = (eax ^ eax);
    ecx = (edx + 4);
    if ((edx & edx) == 0) goto L_0069E478;
    if (At<uint32_t>(ecx) == edi) goto L_0069E48B;
    L_0069E478:
    eax = (eax + 1);
    ecx = (ecx + 4);
    esi = (esi + 1);
    if ((int32_t)esi < (int32_t)0x14) goto L_0069E463;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_0069E48B:
    eax = edx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006A0CD0 branches=8 indirect=0 residual=2
uint32_t win32_msg_category_006A0CD0()
{
    uint32_t eax;

    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_006A0CFD;
    if (eax == 0x102) goto L_006A0CF7;
    eax = eax - 0;
    if (eax == 0) goto L_006A0CF4;
    eax = eax - 0x100;
    if (eax == 0x100) goto L_006A0CEE;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_006A0D12;
    eax = 2;
    eax = eax;
    return eax;
    L_006A0CEE:
    eax = 1;
    eax = eax;
    return eax;
    L_006A0CF4:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_006A0CF7:
    eax = 3;
    eax = eax;
    return eax;
    L_006A0CFD:
    if (eax == 0x200) goto L_006A0D22;
    if (eax == 0x300) goto L_006A0D1C;
    if (eax == 0x800) goto L_006A0D16;
    L_006A0D12:
    eax = (eax | 0xffffffff);
    eax = eax;
    return eax;
    L_006A0D16:
    eax = 6;
    eax = eax;
    return eax;
    L_006A0D1C:
    eax = 5;
    eax = eax;
    return eax;
    L_006A0D22:
    eax = 4;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 006ABF90 branches=0 indirect=0 residual=0
uint32_t table_dispatch_006ABF90()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006ABFB0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_006ABFB0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006ABFC0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_006ABFC0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 00721A00 branches=2 indirect=0 residual=0
uint32_t table_dispatch_00721A00()
{
    uint32_t eax;

    eax = At<uint32_t>(g_sequenceManager);
    if ((eax & eax) == 0) goto L_00721A1C;
    if (At<uint32_t>((eax + 0x3c)) != 0x28) goto L_00721A1C;
    eax = (eax ^ eax);
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    return eax;
    L_00721A1C:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00721A30 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00721A30()
{
    uint32_t eax;

    eax = g_EAEF38;
    eax = ~(eax);
    eax = (eax & 1);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00757100 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00757100()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x7573d6, eax, 0, 0x75737e, g_9F4A08, 0x757331, 0x65, 0x7572d5, g_9D9F70, 0x7572b7, 0x757291, eax, 0x757255, edx, 0x757233, ebx, ecx, eax, 0x757216, ecx, eax, 0x7571d6, ecx, eax, eax, edi, esi, ebx, eax, g_9173A6, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00757540 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00757540()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x75767c, edx, 0, 0x757624, g_9F4A28, 0x7575f3, 0x65, 0x7575ce, 0x7575b2, 0x7575a8, 0x757598, 0x757582, eax, 0x757572, edx, 0xffffffff, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00757690 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00757690()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7576fa, 0x7576c4, esi, ebx, edi);
    return {};
}
// @lift 00758450 branches=3 indirect=0 residual=0
uint32_t table_dispatch_00758450()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = At<uint32_t>((esi + 0x1098));
    if (eax == 4) goto L_0075846D;
    if ((eax & eax) == 0) goto L_0075846D;
    ebx = (ebx ^ ebx);
    goto L_00758472;
    L_0075846D:
    ebx = 1;
    L_00758472:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    clScene__elapsed_frames(esi, ebx);
    ecx = (ecx & ~0xFFu) | (((ZeroFlag() || (SignFlag() != OverflowFlag()))) ? 1 : 0 & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) | (ebx & 0xFFu)) & 0xFFu);
    if ((eax & eax) == 0) goto L_00758492;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    scene_transition_flag_set();
    edx = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((edx + 0x40)) = 0x38;
    L_00758492:
    esi = Pop32();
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
// @lift 007584A0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007584A0()
{
    uint32_t eax;

    eax = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((eax + 0x40)) = 0x38;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00758720 branches=2 indirect=0 residual=1
uint32_t table_dispatch_00758720()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = At<uint32_t>((esi + 0x1098));
    if (eax == 4) goto L_00758738;
    if (!ZeroFlag()) goto L_0075874A;
    L_00758738:
    eax = eax;
    ecx = ecx;
    esi = esi;
    scene_transition_flag_set(esi);
    ecx = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((ecx + 0x40)) = 0x38;
    L_0075874A:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00758850 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_00758850(uint32_t self)
{
    if ((int32_t)At<uint32_t>((self + 0x2c)) <= (int32_t)0xa) goto L_00758864;
    At<uint32_t>((self + 0x2c)) = 0;
    At<uint32_t>((self + 0x44)) = 3;
    L_00758864:
    At<uint32_t>((self + 0x2c)) += 1;
    return {};
    return {};
    return {};
}
// @lift 007588E0 branches=3 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_007588E0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    eax = At<uint32_t>((self + 0x38));
    esi = At<uint32_t>((eax + 0xc4));
    if (At<uint32_t>((esi + 0x8c)) != 4) goto L_007588FC;
    At<uint32_t>((self + 0x44)) = 0x11;
    esi = Pop32();
    eax = eax;
    self = self;
    esi = esi;
    return eax;
    L_007588FC:
    self = At<uint32_t>(g_sceneManager);
    eax = At<uint32_t>((self + 0x14));
    eax = At<uint32_t>((eax + 0x1098));
    if (eax == 4) goto L_00758914;
    if (!ZeroFlag()) goto L_00758919;
    L_00758914:
    eax = eax;
    self = self;
    esi = esi;
    msg_popup_get_qr_swtex_panel_00790F40(esi);
    L_00758919:
    esi = Pop32();
    eax = eax;
    self = self;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00759970 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00759970()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, 0x759c3e, eax, 0, 0x759be6, g_9F4A08, 0x759b99, 0x65, 0x759b34, g_9D9F70, 0x759b16, 0x759af1, ecx, 0x759ab5, eax, 0x759a93, ebx, edx, ecx, 0x759a76, ecx, eax, 0x759a36, ecx, eax, eax, edi, esi, ebx, eax, g_9173A6, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00759C60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00759C60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x759d9c, edx, 0, 0x759d44, g_9F4A28, 0x759d13, 0x65, 0x759cee, 0x759cd2, 0x759cc8, 0x759cb8, 0x759ca2, eax, 0x759c92, edx, 0xffffffff, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00759DB0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00759DB0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x759ddf, esi, edi);
    return {};
}
// @lift 0075A030 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0075A030()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x75a2b9, eax, ebx, 0x75a262, g_9F4A40, 0x75a24c, 0x75a21e, 0x75a1ec, 0x75a1c6, 0x75a1a4, 0x75a17e, 0x75a179, eax, ebx, 0xffffffff, 0x75a14a, 0x75a130, eax, 0x616, 0x75a0fe, 0x75a0cc, 0x75a099, eax, 2, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 0075A2D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0075A2D0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x75a2eb, edi, esi, ebx);
    return {};
}
// @lift 0075A4A0 branches=2 indirect=0 residual=1
uint32_t table_dispatch_0075A4A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = At<uint32_t>((esi + 0x1098));
    if (eax == 4) goto L_0075A4B8;
    if (!ZeroFlag()) goto L_0075A4D7;
    L_0075A4B8:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    scene_transition_flag_set(esi);
    ecx = (ecx ^ ecx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    uses_crt_007C00F0();
    edx = At<uint32_t>(g_sequenceManager);
    ecx = (eax & 0xFFu);
    ecx = 0 - ecx;
    ecx = ecx - ecx - (CarryFlag() ? 1 : 0);
    ecx = ecx + 0x3b;
    At<uint32_t>((edx + 0x40)) = ecx;
    L_0075A4D7:
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0075A4E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_0075A4E0()
{
    uint32_t eax;

    eax = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((eax + 0x40)) = 0x3b;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0075A5F0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_0075A5F0(uint32_t self)
{
    uint32_t eax;

    if ((int32_t)At<uint32_t>((self + 0x2c)) <= (int32_t)0xa) goto L_0075A609;
    eax = 1;
    At<uint32_t>((self + 0x2c)) = 0;
    At<uint32_t>((self + 0x2c)) = At<uint32_t>((self + 0x2c)) + eax;
    At<uint32_t>((self + 0x3c)) = eax;
    eax = eax;
    return eax;
    L_0075A609:
    At<uint32_t>((self + 0x2c)) += 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0075A610 branches=5 indirect=0 residual=1
uint32_t table_dispatch_0075A610()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;
    uint32_t loc_m10;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = At<uint32_t>((esi + 0x1098));
    if (eax == 4) goto L_0075A651;
    if (!ZeroFlag()) goto L_0075A6B9;
    L_0075A651:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    scene_transition_flag_set(eax, edi, esi, eax, g_908188, 0xffffffff);
    ecx = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((ecx + 0x40)) = 0x3b;
    if (static_cast<uint8_t>(g_EB8FF3) != 1) goto L_0075A6B9;
    ecx = g_EC2A08;
    eax = At<uint32_t>((ecx + 0x190));
    edx = At<uint32_t>((eax + 0x34));
    if (At<uint8_t>((edx + 0x1a)) == 0) goto L_0075A6B9;
    if (At<uint8_t>((ecx + 0x1a8)) != 0) goto L_0075A6B9;
    eax = g_EC2A04;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    helper_clHttpReq_AMIDInfo_006088C0();
    edi = (StackFrameBase() + 0xffffffd4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    std_string_construct_004BA8F0(eax);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = g_EC2A28;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    http_getOneTimeAmid_006FDCC0(eax);
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    std_string_dtor();
    L_0075A6B9:
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ecx = loc_m10;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0075ADE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0075ADE0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x75b59a, 0x75b571, 0x75b565, 0x75b559, 0x75b530, 0x75b505, 3, g_9F4BCC, 0x14, 0x75b4ee, g_942600, 0x75b489, 0x75b460, 0x75b454, 0x75b448, 0x75b41f, 0x75b3f3, 3, g_9F4BB0, 0x1a, 0x75b3dc, g_942600, 0x75b364, 0x75b346, 0x75b338, eax, ecx, 0x75b30f, 0x75b2e4, eax, 0x75b296, ecx, 0x75b265, eax, 0x75b243, ebx, edx, ecx, 0x75b226, ecx, eax, 0x75b1e6, esi, eax, 0x75b1a7, g_9F4B74, esi, 0x75b194, eax, 0x619, 0x75b17b, 0x75b171, 0x75b15b, 0x75b103, eax, 0x75b0fd, 0x75b0ad, 3, 0x75b078, 0, 0x75b038, g_9B0F98, ecx, 0x75b014, eax, 0, 0x75afd6, 0x75afc5, g_9B0F98, g_9F4B94, 0x75af99, 0x75af8a, 0x75af6c, 0x75af42, eax, edx, 0x75af15, 0x75aeee, 0x75aecf, 0x75ae5f, ecx, eax, 0x75ae38, eax, edi, esi, ebx, eax, g_917366, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 0075C580 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0075C580()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 2, 0x75c5d2, 0x75c59b, edi, esi, ebx);
    return eax;
}
// @lift 0075D1A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0075D1A0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x75d4b5, 0x64, 0xaa, g_9F4CB0, 0x75d4a4, 0x75d47f, 0x75d475, 0x75d466, 0, 0x75d444, 0x75d42d, 0x75d426, eax, 0x75d411, eax, 0x75d408, 0x75d3d0, 0, 0x75d3b2, 0x75d3a8, 0x75d38d, eax, 0, 0xd0, 0x75d377, 0x75d36a, 0x75d35f, 0x75d335, ecx, 0x75d30a, 0x75d305, edi, 0, 0xffffffff, 0x75d2e2, 0x75d2dd, 0x75d2d8, 0x75d2d3, 0x75d2ce, 0x75d2c9, 0x75d261, 0x75d22b, 0x75d210, eax, 0x75d1fd, ecx, 0xffffffff, eax, edi, esi, ebx, eax, g_914128, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 0075E0D0 branches=2 indirect=0 residual=1
uint32_t table_dispatch_0075E0D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = At<uint32_t>((esi + 0x1098));
    edi = g_EC3738;
    if (eax == 4) goto L_0075E0EF;
    if (!ZeroFlag()) goto L_0075E138;
    L_0075E0EF:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    scene_transition_flag_set(edi, esi);
    ecx = (edi + 0x20);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    memset(ecx, 0, 0xd0);
    At<uint32_t>((edi + 0xf0)) = 0xa;
    edx = (edx & ~0xFFu) | (static_cast<uint8_t>(g_EAD0D0) & 0xFFu);
    ecx = At<uint32_t>(g_sequenceManager);
    edx = (edx & ~0xFFu) | (((edx & 0xFFu) - 1) & 0xFFu);
    eax = (edx & 0xFFu);
    eax = 0 - eax;
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = (eax & 0xffffffda);
    eax = eax + 0x32;
    At<uint32_t>((ecx + 0x40)) = eax;
    L_0075E138:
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
// @lift 0075E140 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_0075E140(uint32_t self)
{
    uint32_t eax;

    if ((int32_t)At<uint32_t>((self + 0x34)) <= (int32_t)0xa) goto L_0075E15C;
    eax = 1;
    At<uint32_t>((self + 0x34)) = 0;
    At<uint32_t>((self + 0x34)) = At<uint32_t>((self + 0x34)) + eax;
    At<uint32_t>((self + 0xc4)) = eax;
    eax = eax;
    return eax;
    L_0075E15C:
    At<uint32_t>((self + 0x34)) += 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00760230 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00760230()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, ecx, 0x7602bb, eax, 0x760298, 0x760274, eax, edi, esi, ebx, eax, g_8FC258, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 007608C0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007608C0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = At<uint32_t>((self + 0x28));
    if (At<uint32_t>((eax + 0xd0)) != 6) goto L_007608E0;
    edx = At<uint32_t>(g_sequenceManager);
    At<uint32_t>((edx + 0x40)) = 0x20;
    At<uint32_t>((self + 0x34)) = 0;
    L_007608E0:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 007608F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007608F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, g_9F5148, 0x76093f, eax, 0x760932, 0x76090d, edi, esi);
    return eax;
}
// @lift 00760980 branches=3 indirect=0 residual=0
uint32_t table_dispatch_00760980()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    alias_of_screen_label_append_00854E70(0x14, 0x64, g_9F5190, edi, esi);
    eax = g_EAEEA4;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    race_setting_slots_reset_006731F0();
    eax = g_EAEE5C;
    ecx = At<uint32_t>((eax + 0x9c));
    edx = At<uint32_t>((eax + 0xd4));
    edi = (edi ^ edi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    get_field_0x4_00674B30(edx, ecx, edi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clonekart_log_write();
    ecx = 1;
    At<uint32_t>((esi + 0x28)) = (At<uint32_t>((esi + 0x28)) + ecx);
    if ((int32_t)At<uint32_t>((esi + 0x28)) <= (int32_t)0x64) goto L_00760A2C;
    eax = g_EAEE5C;
    At<uint32_t>((eax + 0xa4)) = (At<uint32_t>((eax + 0xa4)) + ecx);
    At<uint32_t>((eax + 0x9c)) = edi;
    if (At<uint32_t>((eax + 0xa4)) != 0x1e) goto L_00760A02;
    At<uint32_t>((eax + 0xd4)) = (At<uint32_t>((eax + 0xd4)) + ecx);
    At<uint32_t>((eax + 0xa4)) = edi;
    if (At<uint32_t>((eax + 0xd4)) != 0x3c) goto L_00760A02;
    At<uint32_t>((eax + 0xd4)) = edi;
    L_00760A02:
    At<uint32_t>((esi + 0x28)) = edi;
    ecx = At<uint32_t>((eax + 0xd4));
    edx = At<uint32_t>((eax + 0xa4));
    eax = At<uint32_t>((eax + 0x9c));
    eax = 3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    log_printf_va(g_9F51E8, eax, edx, ecx);
    L_00760A2C:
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
// @lift 00763630 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00763630()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x76372f, 0x7636f2, 0x62, 0x7636b9, 0x76368f, edi, esi, ebx);
    return {};
}
// @lift 00763810 branches=4 indirect=0 residual=0
uint32_t table_dispatch_00763810()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = g_EC3734;
    esi = g_EC2A08;
    ebx = ecx;
    if ((int32_t)At<uint32_t>((ebx + 0x38)) <= (int32_t)0xb4) goto L_007638CB;
    if (At<uint8_t>((eax + 0x11a)) == 0) goto L_007638CB;
    if (At<uint8_t>((eax + 0x116)) != 0x31) goto L_007638CB;
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((eax + 0x115)) & 0xFFu);
    ecx = (ecx & ~0xFFu) | ((3 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (~((ecx & 0xFFu)) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 1) & 0xFFu);
    At<uint8_t>((esi + 0x1a8)) = (ecx & 0xFFu);
    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 4)) = 6;
    At<uint8_t>((eax + 0x108)) = 0;
    At<uint8_t>((eax + 0x110)) = 0;
    At<uint16_t>((eax + 0x115)) = 0;
    At<uint32_t>((eax + 0x117)) = ecx;
    At<uint16_t>((eax + 0x11b)) = (ecx & 0xFFFFu);
    At<uint32_t>((eax + 0x120)) = ecx;
    edi = g_EAEE5C;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clEvent__member_0069EDC0(edi, esi, ebx);
    edx = g_EAEE5C;
    At<uint8_t>((edx + 0x26f4)) = 0;
    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_id_restore_007FC3E0();
    eax = 0xa;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_id_save_007FC190();
    At<uint32_t>((ebx + 0x40)) = 5;
    At<uint32_t>((ebx + 0x38)) = 0;
    L_007638CB:
    if ((int32_t)At<uint32_t>((ebx + 0x38)) <= (int32_t)0x258) goto L_007638F0;
    ecx = g_AAAC3C;
    edi = At<uint32_t>(ecx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    error_queue_emit(0x62);
    edx = g_EC2A08;
    At<uint8_t>((edx + 0x195)) = 0;
    L_007638F0:
    At<uint32_t>((ebx + 0x38)) += 1;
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
// @lift 00763B20 branches=5 indirect=0 residual=0
uint32_t table_dispatch_00763B20()
{
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;

    edi = ecx;
    if (At<uint8_t>((edi + 0x3c)) != 0) goto L_00763B32;
    At<uint32_t>((edi + 0x40)) = 6;
    edi = Pop32();
    ecx = ecx;
    esi = esi;
    edi = edi;
    return {};
    L_00763B32:
    esi = g_EBBB78;
    if ((esi & esi) == 0) goto L_00763B7F;
    if (At<uint8_t>((esi + 0x44)) == 0) goto L_00763B7F;
    ecx = g_EAF4BC;
    if (At<uint8_t>((ecx + 0x18)) == 0) goto L_00763B68;
    fp0 = 0.0;
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = 1.0;
    At<float>(StackPointer()) = fp1;
    ecx = ecx;
    esi = esi;
    edi = edi;
    race_setting_flag_init(esi, edi);
    esi = g_EBBB78;
    L_00763B68:
    if ((esi & esi) == 0) goto L_00763B71;
    ecx = ecx;
    esi = esi;
    edi = edi;
    msg_tips_swtex_tips_007224C0();
    L_00763B71:
    At<uint8_t>(g_EBBB7D) = 1;
    At<uint32_t>((edi + 0x40)) = 8;
    L_00763B7F:
    esi = Pop32();
    edi = Pop32();
    ecx = ecx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 00763B90 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_00763B90(uint32_t self)
{
    uint32_t edx;
    uint32_t esi;

    VCall(edx, self, 1, esi);
    return {};
}
// @lift 0076A680 branches=2 indirect=0 residual=4 args=1
uint32_t set_field_0x136_0076A680(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    double fp2;
    uint16_t loc_mA;
    uint16_t loc_m4;

    ft0 = fpu_top;
    fp0 = 1.0;
    fp1 = BitCastFloat(a0);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    if ((((eax >> 8) & 0xFFu) & 0x41) == 0) goto L_0076A6A7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    fp2 = static_cast<float>(g_992668);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    st[(ft0 + 0) & 7] = fp2;
    st[(ft0 + 1) & 7] = fp1;
    if (!ZeroFlag()) goto L_0076A6A7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = fp0;
    st[(ft0 + 1) & 7] = fp1;
    fpu_top = (ft0 + 1) & 7;
    goto L_0076A6A9;
    L_0076A6A7:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    L_0076A6A9:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = g_EC2A08;
    At<float>((StackFrameBase() + 8)) = fp0;
    fp1 = BitCastFloat(a0);
    fp1 = (fp1 * static_cast<double>(g_A17A00));
    At<uint16_t>((StackFrameBase() + 0xa)) = FpuControlWord();
    eax = static_cast<uint16_t>(loc_mA);
    fp1 = (fp1 * static_cast<double>(g_A177D8));
    eax = (eax | 0xc00);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFFCu)));
    //? wri32(c, (_r_ebp + 0xFFFFFFFCu), _fp1);
    eax = (eax & ~0xFFFFu) | (static_cast<uint16_t>(loc_m4) & 0xFFFFu);
    At<uint16_t>((ecx + 0x136)) = (eax & 0xFFFFu);
    //? fpu_set_cw(c, rd16((_r_ebp + 0x0000000Au)));
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0076ACF0 branches=0 indirect=0 residual=3 args=1
uint32_t table_dispatch_0076ACF0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint16_t loc_mA;
    double fp0;
    double fp1;
    uint32_t loc_m8;
    double fp2;

    (void)fp1; // written only
    eax = g_EC2A08;
    esi = a0;
    At<uint16_t>((StackFrameBase() + 0xa)) = FpuControlWord();
    edx = At<uint8_t>((esi + 1));
    edx = edx + 0x47;
    edx = (4 << 4);
    edx = edx + g_EAEF50;
    At<uint32_t>((eax + 0x138)) = 0x1e0028;
    At<uint8_t>((eax + 0x13c)) = 0;
    edi = (edi ^ edi);
    At<uint16_t>((eax + 0x136)) = (edi & 0xFFFFu);
    eax = static_cast<uint16_t>(loc_mA);
    fp0 = At<float>((ecx + 0xa0));
    fp0 = (fp0 * At<float>((edx + 4)));
    eax = (eax | 0xc00);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    At<float>((esi + 4)) = fp0;
    edi = Pop32();
    fp1 = At<float>((edx + 8));
    //? fpu_set_cw(c, rd16((_r_ebp + 0xFFFFFFFCu)));
    //? wri64(c, (_r_ebp + 0xFFFFFFF8u), _fp1);
    eax = loc_m8;
    At<uint32_t>((esi + 8)) = eax;
    ecx = eax;
    //? fpu_set_cw(c, rd16((_r_ebp + 0x0000000Au)));
    fp2 = At<float>((edx + 0xc));
    At<float>((esi + 0xc)) = fp2;
    At<uint32_t>((esi + 0x20)) = ecx;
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
// @lift 0076ADE0 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_0076ADE0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    esi = g_EC2A08;
    eax = (eax ^ eax);
    ecx = (ecx ^ ecx);
    At<uint16_t>((esi + 0x136)) = (ecx & 0xFFFFu);
    At<uint8_t>((esi + 0x13c)) = (eax & 0xFFu);
    At<uint32_t>((esi + 0x138)) = 0x1e0028;
    ecx = g_EAEF50;
    edi = a0;
    edx = At<uint8_t>((edi + 1));
    ecx = ((ecx + (edx * 8)) + 0x768);
    At<uint32_t>((edi + 8)) = eax;
    At<uint32_t>((edi + 0xc)) = eax;
    fp0 = At<float>((ecx + 4));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    ftol2(edi, esi);
    At<uint32_t>((edi + 4)) = eax;
    edi = Pop32();
    At<uint8_t>((esi + 0x138)) = 0x4c;
    At<uint8_t>((esi + 0x13a)) = 0x32;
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
// @lift 0076AF20 branches=4 indirect=0 residual=3 args=1
uint32_t table_dispatch_0076AF20(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    int ft0;
    uint32_t fpu_top;
    double st[8];
    double fp2;
    uint32_t loc_m4;

    esi = a0;
    fp0 = At<float>((esi + 4));
    At<float>((StackFrameBase() + 8)) = fp0;
    edi = ecx;
    fp1 = BitCastFloat(a0);
    At<float>((edi + 0x98)) = fp1;
    At<float>(StackPointer()) = fp1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    UpdateInfo__member_0076A6F0(ecx, edi, esi, ebx, ecx);
    fp0 = At<float>((edi + 0xb8));
    fp0 = (fp0 + At<float>((esi + 4)));
    At<float>((StackFrameBase() + 8)) = fp0;
    fp1 = BitCastFloat(a0);
    At<float>(StackPointer()) = fp1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x136_0076A680(0);
    ft0 = fpu_top;
    fp0 = At<float>((esi + 8));
    fp1 = static_cast<double>(g_A17A08);
    fp0 = (fp0 * fp1);
    st[(ft0 + 6) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 6) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ftol2();
    ebx = g_EC2A08;
    At<uint8_t>((ebx + 0x139)) = (eax & 0xFFu);
    fp0 = At<float>((esi + 0xc));
    ecx = At<uint32_t>((esi + 0x10));
    At<float>((StackFrameBase() + 8)) = fp0;
    eax = ecx;
    eax = eax - At<uint32_t>((esi + 0x14));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_0076B003;
    edx = At<uint32_t>((edi + 0xac));
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_0076B003;
    ft0 = fpu_top;
    eax = At<uint32_t>((esi + 0x14));
    edi = edx;
    edi = (edi - eax);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    fp0 = At<uint32_t>((StackFrameBase() + 0xfffffffc));
    edi = ecx;
    edi = edi - eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    fp0 = (fp0) / At<uint32_t>((StackFrameBase() + 0xfffffffc));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp0 = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((((eax >> 8) & 0xFFu) & 0x41) == 0) goto L_0076AFF7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = At<uint32_t>((esi + 0x14));
    fp0 = fp0;
    edi = edx;
    edi = (edi - eax);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    fp1 = At<uint32_t>((StackFrameBase() + 0xfffffffc));
    edi = ecx;
    edi = edi - eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    fp1 = (fp1) / At<uint32_t>((StackFrameBase() + 0xfffffffc));
    fp2 = 1.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fp1 = fp2;
    st[(ft0 + 0) & 7] = fp1;
    if (!ParityFlag()) goto L_0076AFF7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    esi = At<uint32_t>((esi + 0x14));
    fp0 = fp0;
    edx = (edx - esi);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edx;
    fp1 = At<uint32_t>((StackFrameBase() + 0xfffffffc));
    ecx = ecx - esi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    fp1 = (fp1) / At<uint32_t>((StackFrameBase() + 0xfffffffc));
    st[(ft0 + 0) & 7] = fp1;
    L_0076AFF7:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    fp1 = (fp1 * BitCastFloat(a0));
    At<float>((StackFrameBase() + 8)) = fp1;
    fpu_top = (ft0 + 1) & 7;
    L_0076B003:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * BitCastFloat(a0));
    st[(ft0 + 0) & 7] = fp0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ftol2();
    edi = Pop32();
    esi = Pop32();
    At<uint8_t>((ebx + 0x13b)) = (eax & 0xFFu);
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
// @lift 0076B220 branches=0 indirect=1 residual=0 args=1
uint32_t table_dispatch_0076B220(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x76b287, 0x76b279, ecx, 0x76b264, edi, esi, StackFrameBase());
    return eax;
}
// @lift 00773C40 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00773C40()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, edx, 0x773fdd, eax, ecx, 0x773fc1, eax, ecx, 0x773fa9, eax, ecx, 0x773f8d, eax, 0, 0x773f7c, eax, ecx, 0x773f5e, eax, ecx, 0x773f45, eax, ecx, 0x773f27, eax, ecx, 0x773f05, eax, 0, 0x773ef4, eax, ecx, 0x773ed7, eax, ecx, 0x773ebf, eax, ecx, 0x773ea2, eax, 0, 0x773e7b, 0x773e70, eax, edx, 0x773e50, eax, 0, 0x773e3d, eax, 1, 0x773e2a, eax, 0, 0x773e0b, eax, 1, 0x773df8, eax, 0, 0x773de5, eax, 0, 0x773dc6, eax, 1, 0x773db3, eax, 0, 0x773d99, eax, 1, 0x773d86, eax, 0, 0x773d73, eax, 1, 0x773d54, eax, 0, 0x773d41, eax, 1, 0x773d2e, eax, 2, 0x773d0f, eax, 0, 0x773cfc, eax, 1, 0x773ce2, 0x773cc2, 0x773c7e, edi, esi, ebx);
    return eax;
}
// @lift 00774030 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774030()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x774197, eax, 0, 0x774186, eax, 0, 0x774175, eax, 0, 0x774164, eax, 0, 0x774153, eax, 0, 0x774142, eax, 0, 0x774131, eax, 0, 0x774120, eax, 0, 0x77410f, eax, 0, 0x7740fe, eax, 0, 0x7740ed, eax, 1, 0x7740dc, eax, 0, 0x7740cb, eax, 1, 0x7740ba, eax, 0, 0x7740a9, eax, 0, 0x77408d, eax, 9, 0x77407c, eax, 8, 0x77406b, eax, 7, 0x77405a, ecx, 2, edi, esi);
    return eax;
}
// @lift 007741B0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007741B0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 2, esi);
    return {};
}
// @lift 007741E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007741E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x77428c, eax, 0, 0x77427b, eax, 0, 0x77426a, eax, 0, 0x774259, eax, 0, 0x774248, eax, 0, 0x774237, eax, 0, 0x77421b, eax, 1, 0x77420a, ecx, 0, edi, esi);
    return eax;
}
// @lift 007742A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007742A0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 0, esi);
    return {};
}
// @lift 007742D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007742D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 1, 0x7742f3, eax, 1, esi);
    return eax;
}
// @lift 00774310 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774310()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 1, 0x774333, eax, 0, esi);
    return eax;
}
// @lift 00774350 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774350()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 1, 0x774375, eax, 2, esi);
    return eax;
}
// @lift 00774390 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_00774390(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax, 2);
    return eax;
}
// @lift 00774480 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774480()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 2, 0x774499, edx, 2, esi);
    return eax;
}
// @lift 007744C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007744C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x7744f6, eax, ecx, 0x7744dc, ecx, 0, edi, esi);
    return eax;
}
// @lift 00774510 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_00774510(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax, 0);
    return eax;
}
// @lift 00774530 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774530()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 2, 0x774549, edx, 0, esi);
    return eax;
}
// @lift 00774570 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00774570()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x7745b7, eax, ecx, 0x77459d, eax, 7, 0x77458c, ecx, 0, edi, esi);
    return eax;
}
// @lift 007766C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007766C0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 2, 0x77670e, edx, 1, 0x7766f5, edx, 1, 0x7766dc, edx, 2, esi);
    return {};
}
// @lift 00776870 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776870()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 1, 0x77688c, edx, 1, esi);
    return {};
}
// @lift 00776AB0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776AB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edx, 2, 0x776b36, eax, edx, 0x776ad1, edx, edi, esi);
    return eax;
}
// @lift 00776B60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776B60()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, esi);
    return {};
}
// @lift 00776B90 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776B90()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 0x61d, 0x776c07, edx, 4, 0x776be5, edx, 4, 0x776bcc, edx, 2, 0x776bb3, edx, 0, esi);
    return eax;
}
// @lift 00776C30 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776C30()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 0x776c70, edx, 0x776c4b, edx, esi, ebx);
    return {};
}
// @lift 00776CC0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776CC0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 3, 0x776ce2, edx, 1, esi, StackFrameBase());
    return {};
}
// @lift 00776D50 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00776D50()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, esi);
    return {};
}
// @lift 0077B950 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077B950()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77bbb0, eax, 0, 0x77bb85, eax, 0, 0x77bb59, eax, 0, 0x77bb27, 0x77bb19, eax, 2, 0x77bac3, eax, 0x77baaf, eax, 0x77baa6, ecx, eax, 0x77ba84, ecx, eax, 0x77ba53, ecx, eax, 0x77ba20, 0x77ba06, eax, 0x74a, 0x77b9ee, eax, 1, 0x77b9d5, eax, esi, edi);
    return eax;
}
// @lift 0077BFF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077BFF0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77c1ba, eax, 0, 0x77c181, eax, 0x77c178, eax, 2, 0x77c160, eax, 0x77c12a, eax, ecx, 0x77c105, eax, 0, 0x77c0dd, edx, 0x77c0c3, edi, 0x77c0bd, eax, 0, 0x77c0aa, ecx, 1, 0x77c08e, eax, 0x77c071, eax, 0x77c05b, eax, 0x77c040, eax, 1, 0x77c02d, 0x77c022, eax, 0x15, edi, esi);
    return eax;
}
// @lift 0077C1F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077C1F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77c2fb, eax, 0x77c2f2, eax, 2, 0x77c2da, eax, 0x77c2af, eax, 0x77c2a1, edi, 0x77c29b, eax, 0, 0x77c288, ecx, 1, 0x77c26c, eax, 0x77c24f, eax, 0x77c239, eax, 0x77c22b, eax, 1, 0x77c214, eax, edi, esi);
    return eax;
}
// @lift 0077C330 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077C330()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77c486, eax, 0, 0x77c464, eax, 0x77c44b, eax, 0x77c435, eax, 0x77c418, eax, 2, 0x77c405, eax, 2, 0x77c3bb, eax, 0x77c39e, eax, 1, 0x77c38b, eax, 1, 0x77c377, eax, 5, 0xffffffff, edi, 0x77c35a, eax, 0x77c345, eax, esi, ebx);
    return eax;
}
// @lift 0077C4C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077C4C0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77c5e8, eax, 0, 0x77c5cb, eax, 0x77c5b5, eax, 0x77c59f, eax, 0x77c581, eax, 2, 0x77c56e, eax, 2, 0x77c52d, eax, 0x77c515, eax, 1, 0x77c502, eax, 1, 0x77c4eb, eax, 0x77c4d6, eax, edi, esi, ebx);
    return eax;
}
// @lift 0077C7F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077C7F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x77ca2d, eax, 0, 0x77ca1a, eax, 0, 0x77c9f5, eax, 0x77c9dc, eax, 0x77c9c1, 0x77c999, eax, 2, 0x77c981, eax, 0x77c970, eax, 2, 0x77c958, eax, 0x77c947, eax, 2, 0x77c92f, eax, 0x77c91e, eax, 2, 0x77c906, eax, 0x77c8f5, eax, 2, 0x77c8dd, eax, 0x77c8cc, eax, 2, 0x77c8b4, eax, 0x77c8a3, eax, 2, 0x77c88b, eax, 0x77c87a, eax, 2, 0x77c862, eax, 0x77c851, eax, 2, 0x77c839, eax, 0x77c81f, eax, 0x77c805, eax, edi, esi);
    return eax;
}
// @lift 0077CA50 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077CA50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 1, esi);
    return eax;
}
// @lift 0077CA80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077CA80()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 0x746, 0x77caa6, eax, 2, esi);
    return eax;
}
// @lift 0077CAF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077CAF0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, esi);
    return eax;
}
// @lift 0077CB20 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_0077CB20(uint32_t self)
{
    uint32_t eax;
    double fp0;

    (void)fp0; // written only
    fp0 = At<float>((self + 4));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_0077CB3A;
    At<uint32_t>((self + 0x8c)) = 0x14;
    L_0077CB3A:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0077CB90 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077CB90()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 1, 0x77cba5, eax, edi, esi);
    return eax;
}
// @lift 0077CC60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_0077CC60()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, esi);
    return eax;
}
// @lift 00782CC0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00782CC0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x782d5c, 0x782d4e, eax, 2, 0x782d14, eax, 0x782cfe, eax, 0x782cec, eax, 1, 0x782cd5, eax, edi, esi);
    return eax;
}
// @lift 00782D90 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00782D90()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, edi, edi, esi);
    return eax;
}
// @lift 00782DE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00782DE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x782ea4, eax, 0x782e96, eax, 2, 0x782e83, eax, ecx, 0x782e6b, eax, 0, 0x782e53, eax, 0x782e20, eax, 0x782e17, eax, 1, 0x782e00, eax, edi, esi);
    return eax;
}
// @lift 00782ED0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00782ED0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 1, 0x782f4f, eax, 0x782f36, eax, 0, 0x782f11, eax, 0x782f08, eax, 2, 0x782ef0, eax, edi, esi);
    return eax;
}
// @lift 00782F70 branches=0 indirect=1 residual=0
uint32_t table_dispatch_00782F70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x783005, eax, 0, 0x782fe0, eax, 0x782fc7, eax, 0x782fb3, eax, 2, 0x782f9b, eax, 0x782f85, eax, edi, esi);
    return eax;
}
// @lift 00783470 branches=0 indirect=1 residual=0 this=ecx
uint32_t msg_state_is_2_or_4_00783470(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax);
    return eax;
}
// @lift 007834A0 branches=0 indirect=1 residual=0
uint32_t param_state_set_007834A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 1, 0x7834eb, edx, 1, 0x7834d7, eax, 1, 0x7834c6, ecx, 1, esi);
    return eax;
}
// @lift 00783500 branches=0 indirect=1 residual=0 this=ecx
uint32_t msg_state_dispatch_00783500(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax, 2, 0x783524, eax, 2);
    return eax;
}
// @lift 00794080 branches=0 indirect=1 residual=0
uint32_t subinterface_param_check_00794080()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;

    VCall(eax, ecx, eax, 0x7940c2, eax, ebx, 0x794091, eax);
    return eax;
}
// @lift 007A41F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007A41F0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, edx, 0x7a4238, eax, 0x7a421b, eax, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 007A58A0 branches=16 indirect=0 residual=9
uint32_t table_dispatch_007A58A0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    uint8_t loc_m29;
    double fp0;
    uint32_t loc_m4;

    (void)_p; // written only
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    eax = At<uint32_t>(g_sceneManager);
    edx = (edx & ~0xFFu) | (At<uint8_t>((eax + 0x6b)) & 0xFFu);
    ebx = g_EC2A08;
    edi = ecx;
    eax = At<uint32_t>((edi + 0xb8));
    ecx = At<uint32_t>((edi + 0xc0));
    At<uint8_t>((StackFrameBase() + 0xffffffd7)) = (edx & 0xFFu);
    if (!ZeroFlag()) goto L_007A58E7;
    At<uint32_t>((edi + 0xd0)) = 1;
    L_007A58E7:
    eax = (eax - ecx);
    esi = eax;
    At<uint32_t>((edi + 0xd0)) = esi;
    eax = At<uint32_t>((edi + 0xd0));
    At<uint32_t>((edi + 0xc0)) = (At<uint32_t>((edi + 0xc0)) + eax);
    At<uint32_t>((edi + 0x98)) = (At<uint32_t>((edi + 0x98)) + eax);
    eax = At<uint32_t>((edi + 0xd4));
    edx = At<uint32_t>((edi + 0xc0));
    if ((int32_t)At<uint32_t>((edi + 0x98)) <= (int32_t)eax) goto L_007A5926;
    At<uint32_t>((edi + 0x98)) = eax;
    L_007A5926:
    edx = (edx & 0x80000001);
    At<uint8_t>((edi + 0xc4)) = 1;
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_007A593A;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 18u);
    L_007A593A:
    ecx = g_EC2A34;
    if (!ZeroFlag()) goto L_007A5958;
    if ((ecx & ecx) == 0) goto L_007A5958;
    ecx = (ecx ^ ecx);
    edx = (edx ^ edx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    CHandle__vtable_init_004B75D0(ecx, 0x6e, esi, edi, ebx);
    ecx = g_EC2A34;
    L_007A5958:
    if (!ZeroFlag()) goto L_007A597F;
    eax = 0x88888889;
    _p = ((int64_t)(int32_t)eax * esi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = edx + esi;
    edx = ((uint32_t)((int32_t)4 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = (eax + edx);
    At<uint32_t>((edi + 0xd0)) = eax;
    L_007A597F:
    At<uint8_t>((ebx + 0x165)) = 1;
    esi = Pop32();
    if (static_cast<uint8_t>(loc_m29) == 0) goto L_007A59C8;
    At<uint8_t>((ebx + 0x165)) = 0;
    edx = At<uint32_t>((edi + 0xd4));
    eax = At<uint32_t>((edi + 0xb8));
    At<uint32_t>((edi + 0x98)) = edx;
    At<uint32_t>((edi + 0xc0)) = eax;
    if ((ecx & ecx) == 0) goto L_007A59C8;
    edx = g_EAEE70;
    eax = At<uint32_t>((edx + 0x98));
    ecx = (ecx ^ ecx);
    edx = (ecx + 3);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    CHandle__vtable_init_004B75D0(ecx, eax);
    L_007A59C8:
    fp0 = 0.0;
    At<uint8_t>((edi + 8)) = 1;
    At<float>((edi + 4)) = fp0;
    edi = Pop32();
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
    eax = g_EAEF64;
    At<uint8_t>((ebx + 0x165)) = 1;
    At<uint32_t>((StackFrameBase() + 0xffffffac)) = eax;
    At<uint32_t>((StackFrameBase() + 0xffffffb0)) = g_EAEF6C;
    At<uint32_t>((StackFrameBase() + 0xffffffb4)) = g_EAEF68;
    At<uint32_t>((StackFrameBase() + 0xffffffb8)) = g_EAEF70;
    At<uint32_t>((StackFrameBase() + 0xffffffbc)) = g_EAEF74;
    At<uint32_t>((StackFrameBase() + 0xffffffc0)) = g_EAEF78;
    At<uint32_t>((StackFrameBase() + 0xffffffc4)) = g_EAEF7C;
    At<uint32_t>((StackFrameBase() + 0xffffffc8)) = g_EAEF80;
    At<uint32_t>((StackFrameBase() + 0xffffffcc)) = g_EAEF84;
    At<uint32_t>((StackFrameBase() + 0xffffffd0)) = 0;
    At<uint32_t>((StackFrameBase() + 0xffffffd8)) = 0xa;
    At<uint32_t>((StackFrameBase() + 0xffffffdc)) = 0xc;
    At<uint32_t>((StackFrameBase() + 0xffffffe0)) = 0xe;
    At<uint32_t>((StackFrameBase() + 0xffffffe4)) = 0x10;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = 0x12;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = 0x14;
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = 0x16;
    At<uint32_t>((StackFrameBase() + 0xfffffff4)) = 0x18;
    At<uint32_t>((StackFrameBase() + 0xfffffff8)) = 0x1a;
    ecx = (ecx ^ ecx);
    L_007A5A70:
    if (At<uint32_t>(eax) != 0) goto L_007A5AEF;
    eax = At<uint32_t>(((StackFrameBase() + (ecx * 4)) + 0xffffffb0));
    //? _r_ecx = flags_inc_m(c, _r_ecx, 4, 16u);
    if (!ZeroFlag()) goto L_007A5A70;
    fp0 = static_cast<float>(g_996E80);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ParityFlag()) goto L_007A5A92;
    if (((edx & 0xFFu) & (edx & 0xFFu)) == 0) goto L_007A5ADF;
    L_007A5A92:
    At<uint8_t>((ebx + 0x165)) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_cleanup_007A4050();
    At<uint32_t>((edi + 0x8c)) = 0x1c;
    L_007A5AAC:
    fp0 = 0.0;
    At<uint8_t>((edi + 0xcc)) = 0;
    At<float>((edi + 4)) = fp0;
    At<uint8_t>((edi + 8)) = 1;
    if (static_cast<uint8_t>(loc_m29) == 0) goto L_007A5ADF;
    eax = g_EC2A34;
    if ((eax & eax) == 0) goto L_007A5ADF;
    edx = g_EAEE70;
    ecx = At<uint32_t>((edx + 0x98));
    ecx = (ecx ^ ecx);
    edx = (ecx + 3);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    CHandle__vtable_init_004B75D0(eax, ecx);
    L_007A5ADF:
    ecx = loc_m4;
    edi = Pop32();
    ecx = (ecx ^ StackFrameBase());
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
    L_007A5AEF:
    fp0 = At<float>((edi + 4));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if ((((eax >> 8) & 0xFFu) & 1) == 0) goto L_007A5B03;
    if (((edx & 0xFFu) & (edx & 0xFFu)) == 0) goto L_007A5ADF;
    L_007A5B03:
    ecx = At<uint32_t>(((StackFrameBase() + (ecx * 4)) + 0xffffffd8));
    At<uint8_t>((ebx + 0x165)) = 0;
    At<uint32_t>((edi + 0x8c)) = ecx;
    goto L_007A5AAC;
    return eax;
    return eax;
}
// @lift 007A5B20 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007A5B20()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x7a5b35, eax, edi, esi);
    return eax;
}
// @lift 007A5B70 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007A5B70(uint32_t self)
{
    At<uint8_t>((self + 0xbe)) = 1;
    At<uint32_t>((self + 0x8c)) = 0;
    return {};
    return {};
    return {};
}
// @lift 007AC850 branches=0 indirect=1 residual=0 this=ecx
uint32_t msg_state_is_2_or_4_007AC850(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax);
    return eax;
}
// @lift 007B6AF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007B6AF0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, eax, ebx, 0xd0, 0x7b6b0e, 1, 0x7b6b05, 0, edi, esi, ebx);
    return eax;
}
// @lift 007B6B70 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007B6B70()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(esi, ecx, 0x7b6d9b, 0x7b6d51, 0x7b6d41, 0x7b6d1d, 0x7b6d10, 3, 0x7b6cc4, 0x7b6cb4, 3, 0x7b6c65, 3, 0x7b6c41, 0x7b6c01, 1, 0x7b6bf8, ebx, edi, 0x7b6bc5, 1, 0x7b6bbc, ebx, esi, ebx, ecx, StackFrameBase());
    return {};
}
// @lift 007B6F10 branches=4 indirect=0 residual=2
uint32_t table_dispatch_007B6F10()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    ebx = ecx;
    if ((esi & esi) == 0) goto L_007B6F2A;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clScene__elapsed_frames(edi, esi, ebx);
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007B6F41;
    L_007B6F2A:
    edi = g_EAEE60;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    player_input_locked();
    if (!ZeroFlag()) goto L_007B6F41;
    if (At<uint8_t>((ebx + 0x17e)) == (eax & 0xFFu)) goto L_007B6F48;
    L_007B6F41:
    edi = ebx;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    boot_record_clear();
    L_007B6F48:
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
// @lift 007B7790 branches=4 indirect=0 residual=1
uint32_t table_dispatch_007B7790()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = g_EC3738;
    eax = (esi + 0x10c);
    ebx = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, 0x64, edi, esi, ebx);
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x10)) = eax;
    At<uint32_t>((esi + 0x14)) = eax;
    edi = g_EAEE60;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    player_input_locked();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_007B780D;
    ecx = (esi + 0x20);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ecx, 0, 0xd0);
    At<uint32_t>((esi + 0xfc)) = 0;
    At<uint32_t>((esi + 0xf0)) = 2;
    At<uint32_t>((esi + 0x108)) = 0x1008080;
    eax = (ebx + 0x38);
    ecx = 4;
    At<uint32_t>((ebx + 0x130)) = 8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_machine_set_00773940();
    L_007B780D:
    edx = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((edx + 0x14));
    if ((esi & esi) == 0) goto L_007B7823;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clScene__elapsed_frames();
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007B782C;
    L_007B7823:
    if (At<uint8_t>((ebx + 0x17e)) == 0) goto L_007B783D;
    L_007B782C:
    edi = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    boot_record_clear();
    At<uint32_t>((ebx + 0x130)) = 0;
    L_007B783D:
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
// @lift 007B7B60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007B7B60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 3, g_9FC5A4, 0x19, 0x7b7d3d, g_942600, 0x7b7d03, eax, edi, 0x7b7cdf, eax, 4, 0x7b7cc6, eax, edi, 0x7b7c95, edx, edi, 0x7b7c2b, 0x7b7bf9, ecx, edi, 0xd0, 0x7b7be2, eax, edi, 0x64, 0x7b7bce, 3, 0x7b7bba, 0x7b7ba1, 0x7b7b8e, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 007B7D80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007B7D80()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 3, 0x7b7ea3, eax, 2, 0x7b7e67, ebx, eax, 0xd0, 0x7b7e50, eax, 0, 0x64, 0x7b7e36, 0x7b7e1f, 0x7b7e0d, 0x7b7dda, edx, 0, 0x64, 0x7b7dca, ecx, 0, 0xd0, 0x7b7db0, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 007B7EF0 branches=8 indirect=0 residual=6
uint32_t table_dispatch_007B7EF0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    edi = g_EC3738;
    ebx = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    if ((esi & esi) == 0) goto L_007B7F1B;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clScene__elapsed_frames(edi, esi, ebx, ecx);
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007B7FE5;
    L_007B7F1B:
    edi = g_EAEE60;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    input_helper_006CAFE0();
    if (!ZeroFlag()) goto L_007B7FE2;
    edi = g_EAEE60;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    player_input_locked();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_007B7F56;
    eax = g_9FC5E8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    log_enabled(3);
    At<uint32_t>((ebx + 0x180)) = 1;
    L_007B7F56:
    edi = loc_m4;
    L_007B7F59:
    eax = At<uint32_t>((ebx + 0x180));
    eax = eax - 1;
    if (!ZeroFlag()) goto L_007B7FDB;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_007B7FDB;
    eax = (ebx + 0x38);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clAttractBNPass__helper_007739B0();
    ecx = (edi + 0x20);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ecx, 0, 0xd0);
    edx = (edi + 0x10c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(edx, 0, 0x64);
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0x10)) = eax;
    At<uint32_t>((edi + 0x14)) = eax;
    if ((SignFlag()==OverflowFlag())) goto L_007B7FAE;
    At<uint32_t>((edi + 0xf0)) = 0xa;
    L_007B7FAE:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clAttractBNPass__helper_007B8620();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clResultChallengeClearAnimation__tick_007B85B0();
    edi = (edi ^ edi);
    ecx = (edi + 4);
    eax = (ebx + 0x38);
    At<uint32_t>((ebx + 0x178)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_machine_set_00773940();
    At<uint32_t>((ebx + 0x130)) = 8;
    At<uint32_t>((ebx + 0x180)) = edi;
    L_007B7FDB:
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
    L_007B7FE2:
    edi = loc_m4;
    L_007B7FE5:
    if (!ZeroFlag()) goto L_007B800C;
    At<uint32_t>(g_EC3858) = (g_EC3858 | 1);
    At<uint32_t>(g_EC3860) = 0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    atexit(g_942600);
    L_007B800C:
    esi = g_EC3860;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network_log_write(3, g_9FC5E8, 0x1c);
    At<uint32_t>((ebx + 0x180)) = 0;
    goto L_007B7F59;
    return eax;
    return eax;
}
// @lift 007B8030 branches=4 indirect=0 residual=1
uint32_t table_dispatch_007B8030()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = g_EC3738;
    edi = g_EAEE60;
    ebx = ecx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    player_input_locked(edi, esi, ebx);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_007B8092;
    eax = (esi + 0x20);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, 0xd0);
    At<uint32_t>((esi + 0xfc)) = 0;
    At<uint32_t>((esi + 0xf0)) = 2;
    At<uint32_t>((esi + 0x108)) = 0x1008080;
    eax = (ebx + 0x38);
    ecx = 4;
    At<uint32_t>((ebx + 0x130)) = 8;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    state_machine_set_00773940();
    L_007B8092:
    ecx = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((ecx + 0x14));
    if ((esi & esi) == 0) goto L_007B80A8;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clScene__elapsed_frames();
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_007B80B1;
    L_007B80A8:
    if (At<uint8_t>((ebx + 0x17e)) == 0) goto L_007B80B8;
    L_007B80B1:
    edi = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    boot_record_clear();
    L_007B80B8:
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
// @lift 007B80C0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007B80C0(uint32_t self)
{
    At<uint32_t>((self + 0x130)) = 2;
    return {};
    return {};
    return {};
}
// @lift 007B8480 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007B8480()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 2, 0x7b84fd, eax, 1, 0x7b84d7, eax, 4, 0x7b84be, eax, 1, 0x7b84a5, edi, esi);
    return eax;
}
// @lift 007B8560 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007B8560(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax, 2);
    return eax;
}
// @lift 007B8780 branches=2 indirect=0 residual=1 args=1
uint32_t table_entry_lookup_007B8780(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint32_t>(eax);
    if (At<uint8_t>((eax + 0x38)) != 0) goto L_007B8794;
    eax = g_9B0EB4;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_007B8794:
    ecx = At<uint32_t>((eax + 0x2c));
    eax = a0;
    edx = (edx + (eax * 4));
    eax = At<uint32_t>(((edx * 4) + g_98EBE8));
    if (!ZeroFlag()) goto L_007B87AB;
    eax = (eax ^ eax);
    L_007B87AB:
    ecx = At<uint32_t>(ecx);
    edx = At<uint32_t>((ecx + 4));
    esi = At<uint32_t>((ecx + 8));
    eax = (eax + (eax * 4));
    eax = At<uint32_t>(((ecx + (eax * 8)) + 0x30));
    edx = (edx + (edx * 4));
    edx = (esi + (edx * 2));
    eax = ((eax + (edx * 4)) + 0xc);
    eax = eax + ecx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007BEE60 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007BEE60(uint32_t self)
{
    At<uint32_t>((self + 0xd4)) = 0;
    return {};
    return {};
    return {};
}
// @lift 007C41A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007C41A0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, esi, ebx);
    return {};
}
// @lift 007C41E0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007C41E0(uint32_t self)
{
    At<uint8_t>((self + 0x88)) = 1;
    return {};
    return {};
    return {};
}
// @lift 007D6440 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007D6440()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    esi = ecx;
    eax = (esi + 0xc4);
    eax = eax;
    esi = esi;
    counter_slot_assign_00776180(eax, esi);
    At<uint32_t>((esi + 0xc0)) = 2;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D6460 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007D6460()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    esi = ecx;
    eax = (esi + 0xc4);
    eax = eax;
    esi = esi;
    param_block_reset_00776440(esi);
    At<uint32_t>((esi + 0xc0)) = 3;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D6480 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007D6480()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    esi = ecx;
    eax = (esi + 0xc4);
    eax = eax;
    esi = esi;
    param_flags_export_007764F0(eax, esi);
    At<uint32_t>((esi + 0xc0)) = 4;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D64A0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007D64A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    esi = ecx;
    eax = (esi + 0xc4);
    eax = eax;
    esi = esi;
    param_state_export_007765E0(esi);
    At<uint32_t>((esi + 0xc0)) = 5;
    At<uint8_t>((esi + 0x388)) = 1;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D64D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007D64D0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7d6500, edx, 2, edi, esi);
    return {};
}
// @lift 007D6510 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007D6510(uint32_t self)
{
    uint32_t eax;
    double fp0;

    eax = 8;
    if (At<uint32_t>((self + 0x150)) != eax) goto L_007D6532;
    fp0 = 0.0;
    At<uint8_t>((self + 0xcc)) = 1;
    At<float>((self + 0xc8)) = fp0;
    At<uint32_t>((self + 0xc0)) = eax;
    L_007D6532:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007D6540 branches=2 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_007D6540(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    double fp0;

    (void)fp0; // written only
    fp0 = static_cast<float>(g_996E80);
    edx = g_EC2A08;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ParityFlag()) goto L_007D6562;
    eax = At<uint32_t>((self + 0x3c));
    if (At<uint8_t>((eax + 0x6b)) == 0) goto L_007D6573;
    L_007D6562:
    At<uint32_t>((self + 0xc0)) = 9;
    At<uint8_t>((edx + 0x165)) = 0;
    L_007D6573:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 007D6580 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007D6580(uint32_t self)
{
    At<uint32_t>((self + 0x150)) = 9;
    At<uint32_t>((self + 0xc0)) = 0xa;
    return {};
    return {};
    return {};
}
// @lift 007D65A0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007D65A0(uint32_t self)
{
    if (At<uint32_t>((self + 0x150)) != 0xd) goto L_007D65B3;
    At<uint32_t>((self + 0xc0)) = 0xb;
    L_007D65B3:
    return {};
    return {};
    return {};
}
// @lift 007D6600 branches=0 indirect=0 residual=0
uint32_t table_dispatch_007D6600()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    esi = (edi + 0x17c);
    eax = eax;
    esi = esi;
    edi = edi;
    race__helper_00773050(edi, esi);
    At<uint32_t>((edi + 0xc0)) = 0xd;
    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    edi = (esi + 0x484);
    At<uint32_t>((esi + 0x514)) = 0x1d;
    eax = eax;
    esi = esi;
    edi = edi;
    clCCSelectScene__update();
    eax = 2;
    eax = eax;
    esi = esi;
    edi = edi;
    clResultChallengeClearAnimation__update(1);
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 007D66D0 branches=3 indirect=0 residual=1
uint32_t table_dispatch_007D66D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = At<uint32_t>(g_sceneManager);
    esi = At<uint32_t>((eax + 0x14));
    edi = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clScene__elapsed_frames(edi, esi);
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_007D66F0;
    eax = (edi + 0x17c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clBlockSelectScene__helper_007731B0();
    L_007D66F0:
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) ^ (ecx & 0xFFu)) & 0xFFu);
    if (At<uint8_t>((edi + 0x215)) == (ecx & 0xFFu)) goto L_007D6758;
    fp0 = 0.0;
    At<uint8_t>((edi + 0x184)) = 1;
    At<float>((edi + 0x180)) = fp0;
    eax = At<uint32_t>((edi + 0x38));
    if (At<uint8_t>((eax + 0xebd)) == 0) goto L_007D6722;
    At<uint8_t>((eax + 0x480)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0x481)) = (ecx & 0xFFu);
    goto L_007D6728;
    L_007D6722:
    At<uint8_t>((eax + 0xebc)) = (ecx & 0xFFu);
    L_007D6728:
    At<uint32_t>((edi + 0xc0)) = 0xf;
    eax = At<uint32_t>((edi + 0x210));
    ecx = (eax + (eax * 8));
    ecx = ecx + At<uint32_t>((edi + 0x208));
    eax = g_EAEEC4;
    edx = At<uint32_t>(((edi + (ecx * 4)) + 0x218));
    ecx = At<uint32_t>(eax);
    edx = At<uint32_t>(((edx * 4) + g_9909B0));
    At<uint32_t>(ecx) = edx;
    L_007D6758:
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
// @lift 007D67A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007D67A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, esi);
    return eax;
}
// @lift 007D67E0 branches=2 indirect=0 residual=0
uint32_t table_dispatch_007D67E0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(g_sequenceManager);
    if (At<uint32_t>((eax + 0x3c)) != 0x3c) goto L_007D6802;
    eax = At<uint32_t>((ecx + 0x3c));
    ecx = At<uint32_t>((eax + 0x10));
    if (ecx != 6) goto L_007D67FE;
    At<uint32_t>((eax + 0x10)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    return eax;
    L_007D67FE:
    ecx = ecx + 1;
    At<uint32_t>((eax + 0x10)) = ecx;
    L_007D6802:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007D9F50 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007D9F50()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7d9f71, edi, esi, StackFrameBase());
    return {};
}
// @lift 007DC640 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DC640()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 1, 0x7dc6a7, eax, 1, 0x7dc694, eax, 1, 0x7dc681, eax, 1, 0x7dc66e, eax, 0, 0x7dc65b, eax, 1, edi, esi);
    return eax;
}
// @lift 007DCD10 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DCD10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7dcdc1, eax, 0, 0x7dcda3, ecx, 0, 0x7dcd92, eax, 0x7dcd81, 0x7dcd59, 0x7dcd4a, 0x7dcd35, edi, esi, StackFrameBase());
    return eax;
}
// @lift 007DCDE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DCDE0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, esi);
    return {};
}
// @lift 007DCE10 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DCE10()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, edx, 0x7dcf59, edx, 3, 0x7dcf2e, 0x7dcf13, 0x7dce32, edx, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 007DCF90 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DCF90()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, esi);
    return {};
}
// @lift 007DCFF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DCFF0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, 0x7dd00a, edx, esi);
    return {};
}
// @lift 007DD040 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DD040()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, esi);
    return {};
}
// @lift 007DD070 branches=1 indirect=0 residual=0
uint32_t table_dispatch_007DD070()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>((ecx + 0x3c));
    ecx = At<uint32_t>((eax + 0x10));
    if (ecx != 6) goto L_007DD083;
    At<uint32_t>((eax + 0x10)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    return eax;
    L_007DD083:
    ecx = ecx + 1;
    At<uint32_t>((eax + 0x10)) = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 007DD260 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DD260()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x7dd32f, 0x7dd2e7, 0x7dd2d0, eax, 0x746, 0x7dd2b7, 0x7dd2ac, eax, 0, edi, 0x7dd26e, esi);
    return eax;
}
// @lift 007DD5A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DD5A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7dd6aa, 0x7dd64f, 0x7dd637, 0x7dd62a, edx, 3, 0x7dd60e, eax, 0, 3, 0x7dd5f9, 0x7dd5f2, edi, 0x7dd5b3, esi);
    return eax;
}
// @lift 007DDFDD branches=0 indirect=1 residual=0
uint32_t table_dispatch_007DDFDD()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, 0x7de007, eax, 2, 0x7ddfe2);
    return eax;
}
// @lift 007E1D50 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007E1D50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x62, 0xffffffff, 0x7e1dbf, edx, 1, 0x7e1d9f, eax, 1, 0x7e1d86, edi, 0x7e1d6a, edx, esi);
    return eax;
}
// @lift 007E1E10 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007E1E10(uint32_t self)
{
    uint32_t eax;
    uint32_t ebx;

    VCall(eax, self, 0x320, 0x7e1e96, eax, 1, ebx);
    return eax;
}
// @lift 007E1F80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007E1F80()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edx, 2, 0x7e1fad, edi, esi);
    return {};
}
// @lift 007E1FF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007E1FF0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x7e2048, 0x7e200a, edx, esi);
    return {};
}
// @lift 007E2090 branches=1 indirect=0 residual=0
uint32_t table_dispatch_007E2090()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    eax = g_EC2A34;
    esi = ecx;
    At<uint32_t>((esi + 0xd8)) = 7;
    if ((eax & eax) == 0) goto L_007E20B4;
    edi = (edi ^ edi);
    eax = eax;
    esi = esi;
    edi = edi;
    clGameDemoTask_C02__update(eax, 4, 0xffffffff, edi, esi);
    edi = Pop32();
    L_007E20B4:
    fp0 = 0.0;
    At<uint8_t>((esi + 0xe0)) = 1;
    At<float>((esi + 0xdc)) = fp0;
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 007E20D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007E20D0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, 2, esi);
    return {};
}
// @lift 007E2120 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_007E2120(uint32_t self)
{
    uint32_t eax;
    double fp0;

    (void)fp0; // written only
    fp0 = At<float>((self + 0xdc));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_007E213D;
    At<uint32_t>((self + 0xd8)) = 0xa;
    L_007E213D:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007E2140 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_007E2140(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_EAF4BC;
    if (At<uint8_t>((eax + 0x1a)) == 0) goto L_007E2170;
    At<uint32_t>((self + 0xd8)) = 0xa;
    edx = At<uint32_t>(g_sceneManager);
    eax = At<uint32_t>((edx + 0x1c));
    At<uint32_t>((eax + 0x3c)) = 0;
    self = At<uint32_t>((self + 0x3c));
    eax = At<uint32_t>((self + 0x20));
    eax = eax;
    self = self;
    edx = edx;
    task_subobject_start_once_0078BEC0();
    L_007E2170:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 007E2680 branches=3 indirect=0 residual=0
uint32_t table_dispatch_007E2680()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    double fp1;
    double fp2;
    uint32_t loc_m4;

    (void)fp2; // written only
    esi = ecx;
    edi = g_EC2A08;
    At<uint8_t>((edi + 0x165)) = 1;
    eax = At<uint32_t>((esi + 0x3c));
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((eax + 0x6b)) & 0xFFu);
    edx = At<uint32_t>((esi + 0xc0));
    eax = At<uint32_t>((esi + 0xc8));
    fp0 = At<float>((edx + 4));
    fp1 = At<float>(((eax * 4) + g_98C6DC));
    fp1 = (fp1 * static_cast<double>(g_A17738));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = BitCastFloat(loc_m4);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_007E271C;
    goto L_007E26D0;
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_007E26F1;
    L_007E26D0:
    eax = g_EC2A34;
    if ((eax & eax) == 0) goto L_007E26F1;
    ecx = g_EAEE70;
    edx = At<uint32_t>((ecx + 0x98));
    ecx = (ecx ^ ecx);
    edx = (ecx + 3);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    CHandle__vtable_init_004B75D0(eax, edx, edi, esi, ecx);
    L_007E26F1:
    eax = At<uint32_t>((esi + 0xc0));
    fp0 = 0.0;
    At<float>((eax + 4)) = fp0;
    At<uint8_t>((eax + 8)) = 0;
    eax = At<uint32_t>((esi + 0xc0));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    subinterface_param_apply_00794000();
    At<uint8_t>((edi + 0x165)) = 0;
    At<uint32_t>((esi + 0xc4)) = 3;
    L_007E271C:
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
// @lift 007E2730 branches=4 indirect=0 residual=1
uint32_t table_dispatch_007E2730()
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
    edi = ecx;
    esi = At<uint32_t>((edi + 0xc0));
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    subinterface_param_check_00794080();
    if (!ZeroFlag()) goto L_007E27E3;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    clEventNoticeInGameScene__helper_007E28E0();
    At<uint32_t>((edi + 0xc8)) = eax;
    if (eax == 0xc) goto L_007E27D9;
    esi = (esi ^ esi);
    if (At<uint32_t>((edi + 0xc0)) != esi) goto L_007E27C2;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    operator_new(0x1a8);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = esi;
    if (eax == esi) goto L_007E27BA;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    clMenuAnimationBase__vtable_init_00793330(eax);
    At<uint32_t>((edi + 0xc0)) = eax;
    At<uint32_t>((edi + 0xc4)) = esi;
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
    L_007E27BA:
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0xc0)) = eax;
    L_007E27C2:
    At<uint32_t>((edi + 0xc4)) = esi;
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
    L_007E27D9:
    At<uint32_t>((edi + 0xc4)) = 4;
    L_007E27E3:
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
// @lift 007E2800 branches=2 indirect=0 residual=0
uint32_t table_dispatch_007E2800()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    esi = ecx;
    eax = At<uint32_t>((esi + 0x38));
    eax = eax + 0x51c;
    eax = eax;
    ecx = ecx;
    esi = esi;
    notify_state_end(esi);
    eax = At<uint32_t>((esi + 0x3c));
    esi = Pop32();
    if (At<uint32_t>((eax + 0x10)) != 3) goto L_007E282E;
    ecx = At<uint32_t>((eax + 0x10));
    if (ecx != 6) goto L_007E282A;
    At<uint32_t>((eax + 0x10)) = 0xffffffff;
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    L_007E282A:
    ecx = ecx + 1;
    At<uint32_t>((eax + 0x10)) = ecx;
    L_007E282E:
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 007F3180 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007F3180()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x7f3254, 0x7f3206, eax, 7, 0x7f31da, 0x7f31bd, edx, 3, edi, esi);
    return eax;
}
// @lift 007F35E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007F35E0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 007F9400 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007F9400()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 1, 0x7f9460, eax, 1, 0x7f944f, eax, 1, 0x7f943e, eax, 1, 0x7f942d, eax, 0, 0x7f941c, eax, 1, esi);
    return eax;
}
// @lift 007FCBD0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007FCBD0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0, 0x7fcc64, 0x7fcc59, 0x7fcc15, 0x7fcbfc, 0, 0x7fcbf5, eax, 1, 0x7fcbe2, edi, esi, ebx);
    return eax;
}
// @lift 007FF010 branches=0 indirect=1 residual=0
uint32_t table_dispatch_007FF010()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x7ff02d, eax, 2, edi, esi);
    return eax;
}
// @lift 007FF050 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF050(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff08b, eax, 2, 0x7ff06f, eax, 2, esi);
    return eax;
}
// @lift 007FF0B0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF0B0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff107, eax, 2, 0x7ff0eb, eax, 2, 0x7ff0cf, eax, 0, esi);
    return eax;
}
// @lift 007FF130 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF130(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff1a3, eax, 0, 0x7ff187, eax, 0, 0x7ff16b, eax, 2, 0x7ff14f, eax, 2, esi);
    return eax;
}
// @lift 007FF1D0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF1D0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff1ef, eax, 2, esi);
    return eax;
}
// @lift 007FF210 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF210(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff283, eax, 0, 0x7ff267, eax, 2, 0x7ff24b, eax, 2, 0x7ff22f, eax, 0, esi);
    return eax;
}
// @lift 007FF2B0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF2B0(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self, eax, 2);
    return eax;
}
// @lift 007FF360 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF360(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, 0x7ff3bb, eax, 2, 0x7ff39f, eax, 2, 0x7ff383, eax, 2, esi, self, StackFrameBase());
    return eax;
}
// @lift 007FF3F0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF3F0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff42b, eax, 2, 0x7ff40f, eax, 0, esi);
    return eax;
}
// @lift 007FF450 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF450(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff48b, eax, 2, 0x7ff46f, eax, 2, esi);
    return eax;
}
// @lift 007FF4B0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF4B0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff507, eax, 2, 0x7ff4eb, eax, 0, 0x7ff4cf, eax, 0, esi);
    return eax;
}
// @lift 007FF530 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_007FF530(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(eax, self, eax, 2, 0x7ff54f, eax, 2, esi);
    return eax;
}
// @lift 0086FFC1 branches=0 indirect=0 residual=0
uint32_t table_dispatch_0086FFC1()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    At<uint8_t>(0x301f301e) = (At<uint8_t>(0x301f301e) ^ (ebx & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) & ((edx >> 8) & 0xFFu));
    At<uint32_t>(eax) = (At<uint32_t>(eax) & esi);
    eax = (eax & ~0xFF00u) | (((((eax >> 8) & 0xFFu) & At<uint8_t>(ebx)) & 0xFFu) << 8);
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) & 0x30) & 0xFFu);
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(0x30302726) = (At<uint8_t>(0x30302726) ^ ((eax >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((edx >> 8) & 0xFFu));
    At<uint8_t>(eax) = (At<uint8_t>(eax) ^ ((ecx >> 8) & 0xFFu));
    At<uint32_t>(edx) = (At<uint32_t>(edx) - StackFrameBase());
    return eax;
}
// @lift 00870E20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00870E20()
{
    uint32_t eax;

    eax = 0x80004001;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00870E30 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00870E30()
{
    uint32_t eax;

    eax = 0x80004001;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00870E40 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00870E40()
{
    uint32_t eax;

    eax = 0x80004001;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00892750 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00892750()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x78);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008927F0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008927F0()
{
    uint32_t eax;

    eax = (eax | 0xffffffff);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00892920 branches=9 indirect=0 residual=3
uint32_t hash_lookup_1024_00892920()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;

    ecx = (ecx & ~0xFFu) | (At<uint8_t>(esi) & 0xFFu);
    eax = (eax ^ eax);
    edx = esi;
    if (((ecx & 0xFFu) & (ecx & 0xFFu)) == 0) goto L_0089293F;
    ebx = ebx;
    L_00892930:
    ecx = (uint32_t)(int32_t)(int8_t)((ecx & 0xFFu));
    eax = (eax + (eax * 2));
    edx = (edx + 1);
    eax = eax + ecx;
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(edx) & 0xFFu);
    if (!ZeroFlag()) goto L_00892930;
    L_0089293F:
    edx = returnAddress;
    eax = (eax & 0x3ff);
    eax = At<uint32_t>(((edx + (eax * 4)) + 8));
    if ((eax & eax) == 0) goto L_00892985;
    L_00892951:
    edx = At<uint32_t>(eax);
    ecx = esi;
    L_00892955:
    ebx = (ebx & ~0xFFu) | (At<uint8_t>(ecx) & 0xFFu);
    if ((ebx & 0xFFu) != At<uint8_t>(edx)) goto L_00892975;
    if (((ebx & 0xFFu) & (ebx & 0xFFu)) == 0) goto L_00892971;
    ebx = (ebx & ~0xFFu) | (At<uint8_t>((ecx + 1)) & 0xFFu);
    if ((ebx & 0xFFu) != At<uint8_t>((edx + 1))) goto L_00892975;
    ecx = (ecx + 2);
    edx = edx + 2;
    if (!ZeroFlag()) goto L_00892955;
    L_00892971:
    ecx = (ecx ^ ecx);
    goto L_0089297A;
    L_00892975:
    ecx = ecx - ecx - (CarryFlag() ? 1 : 0);
    ecx = ecx - 0xffffffff - (CarryFlag() ? 1 : 0);
    L_0089297A:
    if ((ecx & ecx) == 0) goto L_0089298C;
    eax = At<uint32_t>((eax + 8));
    if (!ZeroFlag()) goto L_00892951;
    L_00892985:
    eax = (eax | 0xffffffff);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_0089298C:
    eax = At<uint32_t>((eax + 4));
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008AB1CA branches=0 indirect=0 residual=0 args=4
uint32_t table_dispatch_008AB1CA(uint32_t, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    uint32_t loc_m4;

    eax = a2;
    ecx = a3;
    At<uint32_t>((edi + 0xc)) = eax;
    eax = a1;
    At<uint32_t>((edi + 0x10)) = ebx;
    _p = ((int64_t)(int32_t)(ebx) * eax);
    ebx = (uint32_t)_p;
    At<uint32_t>((edi + 0x14)) = eax;
    At<uint32_t>((edi + 0x18)) = ecx;
    At<uint32_t>(g_EC38A8) = (g_EC38A8 + ebx);
    ecx = loc_m4;
    eax = (eax ^ eax);
    edi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    esi = Pop32();
    ecx = (ecx ^ StackFrameBase());
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B1A60 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008B1A60()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    uint32_t returnAddress;
    double fp1;
    double st[8];

    ft0 = fpu_top;
    fp0 = BitCastFloat(returnAddress);
    fp1 = 0.693147180559945309417232121458176568;
    fp1 = (fp1 * std::log2(fp0));
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008CC200 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC200()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC210 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC210()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC230 branches=1 indirect=0 residual=3 args=2
uint32_t nusc_block_size_008CC230(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    uint16_t loc_mA;

    ft0 = fpu_top;
    At<uint32_t>((StackPointer() + 4)) = eax;
    fp0 = At<uint32_t>((StackPointer() + 4));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(eax & eax) >= 0) goto L_008CC245;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008CC245:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * At<float>(ecx));
    fp0 = (fp0 * static_cast<float>(g_9926E4));
    At<float>(StackPointer()) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ceilf_0042A3B0(ecx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<uint16_t>((StackPointer() + 6)) = FpuControlWord();
    eax = static_cast<uint16_t>(loc_mA);
    eax = (eax | 0xc00);
    At<uint32_t>((StackPointer() + 8)) = eax;
    //? fpu_set_cw(c, rd16((_r_esp + 0x00000008u)));
    //? wri64(c, (_r_esp + 0x00000008u), _fp0);
    eax = a1;
    eax = eax + 0xf;
    eax = (4 >> 4);
    //? fpu_set_cw(c, rd16((_r_esp + 0x00000006u)));
    eax = (eax + (eax * 2));
    eax = (5 << 4);
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC290 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CC290()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8cc2a8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008CC2D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CC2D0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8cc2e9, eax, 0xffffffff, edi, esi, ebx);
    return eax;
}
// @lift 008CC380 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CC380()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008CC3A0 branches=1 indirect=0 residual=1 args=4
uint32_t table_dispatch_008CC3A0(uint32_t a0, uint32_t, uint32_t a2, uint32_t a3)
{
    uint32_t eax;
    uint32_t ecx;

    ecx = a0;
    eax = a2;
    if (!ZeroFlag()) goto L_008CC3B1;
    ecx = g_947D18;
    L_008CC3B1:
    eax = eax;
    ecx = ecx;
    nusc_block_size_008CC230(0, 0);
    ecx = a3;
    eax = eax + 0x4a8;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC3D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CC3D0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9430C0, ecx, 0x8cc419, 0x8cc3fd, 0, 0, 0, 0x8cc3e5, ebx, 0, 0x4a8, edi, esi, StackFrameBase(), ebx);
    return {};
}
// @lift 008CC490 branches=1 indirect=0 residual=2 this=ecx args=1
uint32_t table_dispatch_008CC490(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    At<uint32_t>((self + 0x54)) = (At<uint32_t>((self + 0x54)) + eax);
    esi = At<uint32_t>((self + 0x38));
    if (At<uint32_t>((self + 0x54)) < esi) goto L_008CC4BC;
    edx = At<uint32_t>((self + 0x30));
    eax = At<uint32_t>((self + 0x58));
    At<uint32_t>((self + 0x5c)) = (At<uint32_t>((self + 0x5c)) + 1);
    eax = (eax - edx);
    At<uint32_t>((self + 0x54)) = edx;
    eax = eax + esi;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x50));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x58)) = edx;
    L_008CC4BC:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC4C0 branches=4 indirect=0 residual=4 this=ecx args=5
uint32_t table_dispatch_008CC4C0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0x38));
    if (At<uint32_t>((self + 0x5c)) != 0) goto L_008CC4FB;
    edx = At<uint32_t>((self + 0x54));
    edx = (edx + At<uint32_t>(self));
    eax = a0;
    edx = (edx + At<uint32_t>((self + 8)));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x54));
    edx = (edx + At<uint32_t>((self + 8)));
    eax = a2;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x38));
    edx = edx - At<uint32_t>((self + 0x54));
    eax = a1;
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008CC4FB:
    self = a0;
    edx = a2;
    eax = a1;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    edx = At<uint32_t>((self + 0x4c));
    if (edx == 0) goto L_008CC54B;
    if (At<uint32_t>((self + 0x1c)) > 0) goto L_008CC54B;
    eax = a0;
    self = a2;
    edx = a1;
    At<uint32_t>(eax) = 0;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008CC54B:
    eax = At<uint32_t>((self + 0x48));
    eax = eax + At<uint32_t>((self + 0x28));
    edx = (edx ^ edx);
    edi = At<uint32_t>((self + 0x50));
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 8));
    eax = At<uint32_t>((self + 0x58));
    eax = eax + At<uint32_t>((self + 0x54));
    esi = (ebx + (edx * 1));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>(self);
    edi = a0;
    edx = (edx + ebx);
    eax = (eax + edx);
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x54));
    eax = (eax + At<uint32_t>((self + 8)));
    edi = a2;
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x28));
    if (eax == 0) goto L_008CC59D;
    self = a1;
    esi = esi - edx;
    edi = Pop32();
    At<uint32_t>(self) = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008CC59D:
    eax = At<uint32_t>((self + 8));
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 0x50));
    self = a4;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(self) = eax;
    ebx = Pop32();
    eax = (eax ^ eax);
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
// @lift 008CC5C0 branches=2 indirect=0 residual=1
uint32_t table_dispatch_008CC5C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;
    int64_t _p;

    eax = returnAddress;
    ecx = At<uint32_t>((eax + 0x4c));
    if (ecx != At<uint32_t>((eax + 0x5c))) goto L_008CC5DE;
    edx = At<uint32_t>((eax + 0x6c));
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((eax + 0x64)));
    edx = (uint32_t)_p;
    edx = (edx + At<uint32_t>((eax + 0x28)));
    if ((CarryFlag()||ZeroFlag())) goto L_008CC5DE;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008CC5DE:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC5F0 branches=1 indirect=0 residual=5 this=ecx args=1
uint32_t table_dispatch_008CC5F0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;
    int64_t _p;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    edx = (edx ^ edx);
    At<uint32_t>((self + 0x14)) = eax;
    esi = 0xe;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 0x64));
    esi = At<uint32_t>((self + 0x6c));
    _p = ((int64_t)(int32_t)(esi) * ebx);
    esi = (uint32_t)_p;
    edi = (eax * 8);
    edx = (edx ^ edx);
    eax = edi;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x2c)) = edi;
    _p = ((int64_t)(int32_t)(esi) * eax);
    esi = (uint32_t)_p;
    At<uint32_t>((self + 0x68)) = edx;
    edx = At<uint32_t>((self + 0x38));
    eax = (eax ^ eax);
    At<uint32_t>((self + 0x28)) = esi;
    At<uint32_t>((self + 0x4c)) = eax;
    At<uint32_t>((self + 0x48)) = eax;
    if ((CarryFlag()||ZeroFlag())) goto L_008CC645;
    At<uint32_t>((self + 0x54)) = esi;
    At<uint32_t>((self + 0x5c)) = eax;
    At<uint32_t>((self + 0x58)) = eax;
    L_008CC645:
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>((self + 0x24)) = StackFrameBase();
    At<uint32_t>((self + 0x60)) = eax;
    eax = (eax ^ eax);
    ebx = Pop32();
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
// @lift 008CC660 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC660()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC670 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC670()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC7E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC7E0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC7F0 branches=0 indirect=0 residual=0 args=4
uint32_t table_dispatch_008CC7F0(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;

    eax = a3;
    At<uint32_t>(eax) = 0x270;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC800 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC800()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC810 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CC810()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCA10 branches=7 indirect=0 residual=8 args=5
uint32_t table_dispatch_008CCA10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    int64_t _p;
    uint64_t _n;
    uint32_t _d;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m4;

    (void)_d; // written only
    (void)_n; // written only
    eax = a0;
    esi = returnAddress;
    edi = (edi ^ edi);
    At<uint32_t>((StackPointer() + 8)) = eax;
    At<uint32_t>((StackPointer() + 0xc)) = edi;
    At<uint8_t>((StackPointer() + 0x1c)) = 0;
    goto L_008CCA40;
    L_008CCA40:
    if (!ZeroFlag()) goto L_008CCC05;
    if (!ZeroFlag()) goto L_008CCB5C;
    L_008CCA54:
    eax = At<uint32_t>((esi + 0x38));
    ecx = At<uint32_t>((esi + 0x4c));
    if (!ZeroFlag()) goto L_008CCA77;
    edx = At<uint32_t>((esi + 0x6c));
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((esi + 0x64)));
    edx = (uint32_t)_p;
    edx = (edx + At<uint32_t>((esi + 0x28)));
    L_008CCA77:
    eax = (esi + 0x170);
    ebx = (esi + 0x70);
    At<uint32_t>((StackPointer() + 0x20)) = eax;
    eax = At<uint32_t>((esi + 0x64));
    _p = ((int64_t)(int32_t)(eax) * edi);
    eax = (uint32_t)_p;
    eax = (eax + At<uint32_t>((esi + 0x68)));
    edx = (edx ^ edx);
    eax = (eax + At<uint32_t>((esi + 0x48)));
    ecx = a0;
    eax = eax + At<uint32_t>((esi + 0x28));
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x50));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = edx;
    eax = (eax + At<uint32_t>((esi + 8)));
    edx = StackFrameBase();
    eax = eax + At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    idct_8x8_q11_008CC680(ebx, ecx, ebx, edi, esi);
    At<uint32_t>((StackPointer() + 0x28)) = (returnAddress + 0x20);
    edi = (edi + 1);
    ebx = (ebx + 0x1c);
    edi = (edi ^ edi);
    eax = 8;
    At<uint32_t>((esi + 0x2c)) = (At<uint32_t>((esi + 0x2c)) + eax);
    At<uint32_t>((esi + 0x68)) = (At<uint32_t>((esi + 0x68)) + eax);
    eax = At<uint32_t>((esi + 0x64));
    edx = At<uint32_t>((esi + 0x2c));
    ecx = At<uint32_t>((esi + 0x6c));
    _p = ((int64_t)(int32_t)(ecx) * eax);
    ecx = (uint32_t)_p;
    At<uint32_t>((esi + 0x28)) = (At<uint32_t>((esi + 0x28)) + ecx);
    At<uint32_t>((esi + 0x68)) = edi;
    eax = At<uint32_t>((esi + 0x24));
    At<uint32_t>((esi + 0x60)) = 0xe;
    ecx = 0xe;
    ecx = (ecx - eax);
    At<uint32_t>((esi + 0x60)) = ecx;
    At<uint32_t>((esi + 0x24)) = edi;
    if (!ZeroFlag()) goto L_008CCB1D;
    At<uint32_t>((esi + 0x28)) = edi;
    At<uint32_t>((esi + 0x2c)) = edi;
    goto L_008CCB48;
    L_008CCB1D:
    eax = At<uint32_t>((esi + 0x34));
    ebx = At<uint32_t>((esi + 0x50));
    At<uint32_t>((esi + 0x4c)) = (At<uint32_t>((esi + 0x4c)) + 1);
    ecx = At<uint32_t>((esi + 0x30));
    edx = At<uint32_t>((esi + 0x40));
    At<uint32_t>((esi + 0x68)) = eax;
    eax = At<uint32_t>((esi + 0x38));
    At<uint32_t>((esi + 0x28)) = ecx;
    At<uint32_t>((esi + 0x2c)) = edx;
    eax = (eax - ecx);
    eax = eax + At<uint32_t>((esi + 0x48));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x48)) = edx;
    L_008CCB48:
    if (At<uint32_t>((esi + 0x60)) == 0) goto L_008CCA54;
    goto L_008CCB5C;
    At<uint8_t>((StackPointer() + 0x24)) = 1;
    At<uint32_t>((StackPointer() + 0x10)) = edi;
    L_008CCB5C:
    ecx = loc_mC;
    eax = At<uint32_t>((esi + 0x60));
    edx = ecx;
    if (ecx > eax) {
    edx = eax;
    }
    At<uint32_t>((StackPointer() + 0x18)) = edi;
    ecx = a1;
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    ebx = 0x46;
    eax = (eax ^ eax);
    ecx = loc_m8;
    ecx = (ecx + ecx);
    edi = ebx;
    edi = (edi - At<uint32_t>((esi + 0x60)));
    ecx = (ecx + 2);
    edi = (edi + eax);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>((esi + (edi * 2))) & 0xFFFFu);
    At<uint16_t>(((ecx + (StackFrameBase() * 1)) + 0xfffffffe)) = (edi & 0xFFFFu);
    eax = (eax + 1);
    edi = (edi ^ edi);
    eax = loc_m4;
    At<uint32_t>((StackPointer() + 0x20)) = (returnAddress + 4);
    eax = (eax + 1);
    ebx = (ebx + 0xe);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    ecx = loc_mC;
    At<uint32_t>((esi + 0x14)) = (At<uint32_t>((esi + 0x14)) + edx);
    eax = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackPointer() + 0x14)) = (loc_m8 + edx);
    At<uint32_t>((esi + 0x60)) = (At<uint32_t>((esi + 0x60)) - edx);
    ecx = (ecx - edx);
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    eax = a4;
    if (At<uint32_t>((esi + 0x1c)) == 0) goto L_008CCBFF;
    edx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((esi + 0x14)) = edx;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 2);
    goto L_008CCC05;
    L_008CCBFF:
    At<uint32_t>((esi + 0x14)) = edi;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 1);
    L_008CCC05:
    ebx = Pop32();
    eax = a2;
    ecx = loc_m8;
    At<uint32_t>(eax) = ecx;
    edx = At<uint32_t>((esi + 0x14));
    eax = a3;
    edi = Pop32();
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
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
// @lift 008CCC30 branches=8 indirect=0 residual=22 args=6
uint32_t table_dispatch_008CCC30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a2;
    ecx = a1;
    ebx = a0;
    esi = returnAddress;
    eax = ebx;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network__member_008CC860(ecx, eax, esi, ebx);
    if (!ZeroFlag()) goto L_008CCE94;
    edx = At<uint32_t>((esi + 0x6c));
    eax = a3;
    At<uint32_t>((eax + 4)) = edx;
    ecx = At<uint32_t>((esi + 0x10));
    At<uint32_t>(eax) = ecx;
    edx = At<uint32_t>((esi + 0xc));
    At<uint32_t>((eax + 8)) = edx;
    ecx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((eax + 0xc)) = ecx;
    edx = At<uint32_t>((esi + 0x1c));
    ecx = a5;
    At<uint32_t>((eax + 0x10)) = edx;
    eax = a4;
    At<uint32_t>(eax) = 0x270;
    At<uint32_t>(ecx) = 0x270;
    edx = (esi + 0x150);
    eax = (esi + 0x70);
    edi = 8;
    ecx = ecx;
    L_008CCCA0:
    ecx = (ecx ^ ecx);
    ecx = StackFrameBase();
    ecx = (ecx | StackFrameBase());
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    ecx = (ecx ^ ecx);
    At<uint16_t>((edx + 2)) = (ecx & 0xFFFFu);
    At<uint16_t>(edx) = (ecx & 0xFFFFu);
    eax = (eax + 0x1c);
    edx = edx + 4;
    edi = edi - 1;
    if (!ZeroFlag()) goto L_008CCCA0;
    ecx = At<uint32_t>((ebx + 0x20));
    edx = At<uint8_t>((ebx + 0x23));
    eax = ecx;
    eax = (8 >> 4);
    eax = (eax & 0xff00);
    eax = (eax | edx);
    edx = ecx;
    edx = (0x10 << 4);
    ecx = (ecx & 0xff00);
    edx = (edx | ecx);
    edx = (8 << 4);
    eax = (eax | edx);
    eax = (eax + ebx);
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackPointer() + 0x14)) = ebx;
    if ((CarryFlag()||ZeroFlag())) goto L_008CCD8E;
    ebx = (eax + 0x1e);
    eax = (esi + 0x172);
    L_008CCD11:
    ecx = ebx;
    edi = 4;
    goto L_008CCD20;
    L_008CCD20:
    edx = At<uint16_t>((ecx + 0xfffffffe));
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((edx & 0xFFFFu) & 0xFFFFu);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((8 >> 2) & 0xFFFFu);
    edx = (8 << 4);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | (((StackFrameBase() & 0xFFFFu) | (edx & 0xFFFFu)) & 0xFFFFu);
    At<uint16_t>((eax + 0xfffffffe)) = (StackFrameBase() & 0xFFFFu);
    edx = At<uint16_t>(ecx);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((edx & 0xFFFFu) & 0xFFFFu);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((8 >> 2) & 0xFFFFu);
    edx = (8 << 4);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | (((StackFrameBase() & 0xFFFFu) | (edx & 0xFFFFu)) & 0xFFFFu);
    At<uint16_t>(eax) = (StackFrameBase() & 0xFFFFu);
    edx = At<uint16_t>((ecx + 2));
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((edx & 0xFFFFu) & 0xFFFFu);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((8 >> 2) & 0xFFFFu);
    edx = (8 << 4);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | (((StackFrameBase() & 0xFFFFu) | (edx & 0xFFFFu)) & 0xFFFFu);
    At<uint16_t>((eax + 2)) = (StackFrameBase() & 0xFFFFu);
    edx = At<uint16_t>((ecx + 4));
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((edx & 0xFFFFu) & 0xFFFFu);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | ((8 >> 2) & 0xFFFFu);
    edx = (8 << 4);
    StackFrameBase() = (StackFrameBase() & ~0xFFFFu) | (((StackFrameBase() & 0xFFFFu) | (edx & 0xFFFFu)) & 0xFFFFu);
    At<uint16_t>((eax + 4)) = (StackFrameBase() & 0xFFFFu);
    ecx = (ecx + 8);
    eax = eax + 8;
    edi = edi - 1;
    if (!ZeroFlag()) goto L_008CCD20;
    ecx = returnAddress;
    ecx = (ecx + 1);
    ebx = (ebx + 0x60);
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    if (ecx < At<uint32_t>((esi + 0x6c))) goto L_008CCD11;
    ebx = (ebx ^ ebx);
    L_008CCD8E:
    edi = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((esi + 0x60)) = ebx;
    At<uint32_t>((esi + 0x14)) = ebx;
    if (!ZeroFlag()) goto L_008CCDA3;
    eax = At<uint32_t>((esi + 0x10));
    At<uint32_t>((esi + 0x20)) = eax;
    goto L_008CCDA6;
    L_008CCDA3:
    At<uint32_t>((esi + 0x20)) = edi;
    L_008CCDA6:
    ecx = At<uint32_t>((esi + 0x18));
    eax = 0x24924925;
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ecx = ecx - edx;
    ecx = (1 >> 4);
    ecx = ecx + edx;
    ecx = (3 >> 4);
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    At<uint32_t>((esi + 0x28)) = ebx;
    At<uint32_t>((esi + 0x2c)) = ebx;
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    eax = 0x24924925;
    if (!ZeroFlag()) goto L_008CCDEC;
    ecx = At<uint32_t>((esi + 0x10));
    ecx = (ecx + 0xd);
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ecx = ecx - edx;
    ecx = (1 >> 4);
    ecx = ecx + edx;
    ecx = (3 >> 4);
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    ebx = (ecx + (ecx * 1));
    goto L_008CCE00;
    L_008CCDEC:
    ebx = (edi + 0xd);
    _p = ((uint64_t)eax * ebx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ebx = ebx - edx;
    ebx = (1 >> 4);
    ebx = ebx + edx;
    ebx = (3 >> 4);
    ebx = (ebx + ebx);
    ebx = (ebx + ebx);
    ebx = ebx + ebx;
    L_008CCE00:
    ecx = At<uint32_t>((esi + 0x64));
    edx = (edx ^ edx);
    eax = ((ecx + (ebx * 1)) + 0xffffffff);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edx = (edx ^ edx);
    At<uint32_t>((esi + 0x44)) = ebx;
    edi = eax;
    eax = ebx;
    _p = ((int64_t)(int32_t)(edi) * ecx);
    edi = (uint32_t)_p;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    _p = ((int64_t)(int32_t)(edi) * StackFrameBase());
    edi = (uint32_t)_p;
    eax = returnAddress;
    ebx = ecx;
    At<uint32_t>((esi + 0x38)) = edi;
    At<uint32_t>((esi + 0x3c)) = edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x34)) = edx;
    _p = ((int64_t)(int32_t)(ebx) * eax);
    ebx = (uint32_t)_p;
    edx = returnAddress;
    _p = ((int64_t)(int32_t)(ebx) * StackFrameBase());
    ebx = (uint32_t)_p;
    At<uint32_t>((esi + 0x40)) = edx;
    eax = (eax ^ eax);
    edx = ecx;
    _p = ((int64_t)(int32_t)(edx) * StackFrameBase());
    edx = (uint32_t)_p;
    At<uint32_t>((esi + 0x24)) = eax;
    At<uint32_t>((esi + 0x68)) = eax;
    At<uint32_t>((esi + 0x48)) = eax;
    At<uint32_t>((esi + 0x58)) = eax;
    eax = At<uint32_t>((esi + 4));
    eax = eax - At<uint32_t>((esi + 8));
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = returnAddress;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x30)) = ebx;
    eax = a2;
    _p = ((int64_t)(int32_t)(StackFrameBase()) * ecx);
    _p = ((int64_t)(int32_t)(StackFrameBase()) * At<uint32_t>((esi + 0x6c)));
    eax = (eax - At<uint32_t>((esi + 8)));
    At<uint32_t>((esi + 0x50)) = StackFrameBase();
    At<uint32_t>((esi + 0x54)) = eax;
    if (eax < edi) goto L_008CCE90;
    At<uint32_t>((esi + 0x5c)) = (At<uint32_t>((esi + 0x5c)) + 1);
    eax = edi;
    eax = eax - ebx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = StackFrameBase();
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x54)) = ebx;
    At<uint32_t>((esi + 0x58)) = edx;
    L_008CCE90:
    edi = Pop32();
    eax = (eax ^ eax);
    L_008CCE94:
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
// @lift 008CCEC0 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008CCEC0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0x44f68;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCED0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CCED0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCEE0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CCEE0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCF00 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CCF00()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8ccf18, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008CCF40 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CCF40()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8ccf59, eax, 0xffffffff, edi, esi, ebx);
    return eax;
}
// @lift 008CD440 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CD440()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008CE0F7 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008CE0F7()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    ecx = loc_m10;
    WriteFsDword(0, ecx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 008CE130 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008CE130()
{
    uint32_t eax;

    VCall(g_9430D0, eax, 1, 0);
    return eax;
}
// @lift 008D0DB0 branches=3 indirect=0 residual=1 this=xmm0 args=2
uint32_t table_dispatch_008D0DB0(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;

    ecx = a0;
    esi = a1;
    edx = (edx ^ edx);
    L_008D0DC0:
    eax = At<uint32_t>((esi + (edx * 4)));
    xmm0.f32[0] = At<float>(((esi + (edx * 4)) + 0x10));
    if ((eax & eax) == 0) goto L_008D0E85;
    xmm1.f32[0] = At<float>(eax);
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    if (!ZeroFlag()) goto L_008D0E27;
    At<float>(ecx) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 0x10)) = xmm1.f32[0];
    edi = At<uint32_t>((eax + 0x14));
    At<uint32_t>((ecx + 0x14)) = edi;
    eax = At<uint32_t>((eax + 0x18));
    At<uint32_t>((ecx + 0x18)) = eax;
    goto L_008D0E7B;
    L_008D0E27:
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(ecx));
    At<float>(ecx) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 4)));
    At<float>((ecx + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 8)));
    At<float>((ecx + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 0xc)));
    At<float>((ecx + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 0x10)));
    At<float>((ecx + 0x10)) = xmm1.f32[0];
    L_008D0E7B:
    edx = (edx + 1);
    if (edx < 4) goto L_008D0DC0;
    L_008D0E85:
    edi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D0E90 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D0E90(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0x6c;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D0EA0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D0EA0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D0EB0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D0EB0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D0ED0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D0ED0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d0ee8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D0F20 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D0F20(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d0f38, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D1280 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D1280()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D12A0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D12A0(uint32_t)
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8d12af, esi, 0, 0x6c, esi);
    return {};
}
// @lift 008D1370 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1370()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1380 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1380()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1390 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1390()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D13A0 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008D13A0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t returnAddress;

    eax = returnAddress;
    ecx = a0;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>((eax + 0x4c)) = ecx;
    At<uint32_t>((eax + 0x48)) = ecx;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D13C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D13C0()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D13D0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D13D0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D13E0 branches=13 indirect=0 residual=8 args=6
uint32_t table_dispatch_008D13E0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;
    uint32_t loc_m14;
    uint32_t loc_m1C;
    int64_t _p;
    uint32_t loc_m10;
    uint32_t loc_m24;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m34;
    uint32_t loc_m30;
    uint32_t loc_m2C;
    uint32_t loc_m4;
    uint32_t loc_m20;
    uint32_t loc_m0;
    uint32_t loc_m28;
    uint32_t loc_m18;

    (void)_d; // written only
    (void)_n; // written only
    ebx = returnAddress;
    ecx = At<uint32_t>((ebx + 0x18));
    esi = a0;
    edi = (edi ^ edi);
    edx = ((ebx + (ecx * 4)) + 0x50);
    At<uint32_t>((StackPointer() + 0x2c)) = edx;
    At<uint32_t>((StackPointer() + 0x28)) = esi;
    At<uint32_t>((StackPointer() + 0x10)) = edi;
    if ((CarryFlag()||ZeroFlag())) goto L_008D1614;
    L_008D1410:
    ecx = At<uint32_t>((ebx + 0x2c));
    eax = At<uint32_t>((ebx + 0xc));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((StackPointer() + 0x34)) = eax;
    eax = esi;
    At<uint32_t>((StackPointer() + 0x38)) = edx;
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    ecx = (ecx - edx);
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    eax = ecx;
    ecx = edx;
    ecx = (ecx & 1);
    At<uint32_t>((StackPointer() + 0x40)) = ecx;
    At<uint32_t>((StackPointer() + 0x20)) = edi;
    eax = a2;
    esi = (ebx + 0x50);
    eax = eax - esi;
    edx = (1 >> 4);
    At<uint32_t>((StackPointer() + 0x44)) = eax;
    eax = loc_m14;
    edx = (edx + 2);
    eax = eax - esi;
    At<uint32_t>((StackPointer() + 0x3c)) = edx;
    At<uint32_t>((StackPointer() + 0x24)) = esi;
    At<uint32_t>((StackPointer() + 0x28)) = eax;
    goto L_008D1477;
    L_008D1473:
    eax = loc_m1C;
    L_008D1477:
    ecx = At<uint32_t>((ebx + 0x10));
    eax = ecx;
    _p = ((int64_t)(int32_t)(ecx) * loc_m10);
    ecx = (uint32_t)_p;
    _p = ((int64_t)(int32_t)(eax) * loc_m24);
    eax = (uint32_t)_p;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((ebx + 0x18));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = At<uint32_t>(esi);
    eax = (eax + ecx);
    eax = (eax + At<uint32_t>((ebx + 8)));
    eax = (eax + At<uint32_t>(ebx));
    if (loc_mC != 0) goto L_008D14C9;
    ecx = At<uint8_t>(eax);
    ecx = (ecx & ~0xFFFFu) | ((8 << 2) & 0xFFFFu);
    edx = StackFrameBase();
    edi = (uint32_t)(int32_t)(int16_t)((ecx & 0xFFFFu));
    edx = (edx & 0x80);
    edi = (edi | edx);
    if ((SignFlag()==OverflowFlag())) goto L_008D14BF;
    goto L_008D14C9;
    L_008D14BF:
    L_008D14C9:
    eax = (eax + loc_m8);
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(eax) & 0xFFu);
    At<uint8_t>((StackPointer() + 0x50)) = (ecx & 0xFFu);
    At<uint32_t>((StackPointer() + 0x18)) = 0;
    if ((CarryFlag()||ZeroFlag())) goto L_008D15B0;
    edx = loc_m30;
    ecx = (edx + (edx * 1));
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    ecx = loc_m2C;
    ecx = ecx + loc_m4;
    if (((ecx & 0xFFu) & 1) == 0) goto L_008D1506;
    At<uint8_t>((StackPointer() + 0x50)) = (4 >> 1);
    //? _r_eax = flags_inc_m(c, _r_eax, 4, 16u);
    goto L_008D150C;
    L_008D1506:
    edx = (edx & ~0xFFu) | (At<uint8_t>(eax) & 0xFFu);
    At<uint8_t>((StackPointer() + 0x50)) = (edx & 0xFFu);
    L_008D150C:
    esi = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((StackFrameBase() * 2) + g_948038)) );
    ecx = (ecx & ~0xFFu) | (static_cast<uint8_t>(a1) & 0xFFu);
    edx = esi;
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 0xf) & 0xFFu);
    edx = ((uint32_t)((int32_t)3 >> 4));
    if (((ecx & 0xFFu) & 4) == 0) goto L_008D1527;
    edx = edx + esi;
    L_008D1527:
    if (((ecx & 0xFFu) & 2) == 0) goto L_008D1536;
    ebx = esi;
    ebx = ((uint32_t)((int32_t)1 >> 4));
    edx = edx + ebx;
    ebx = a0;
    L_008D1536:
    if (((ecx & 0xFFu) & 1) == 0) goto L_008D1540;
    esi = ((uint32_t)((int32_t)2 >> 4));
    edx = (edx + esi);
    L_008D1540:
    if (((ecx & 0xFFu) & 8) == 0) goto L_008D1556;
    edi = (edi - edx);
    edi = 0xffff8000;
    goto L_008D1565;
    L_008D1556:
    edi = (edi + edx);
    edi = 0x7fff;
    L_008D1565:
    esi = loc_m20;
    edx = loc_m0;
    edx = At<uint32_t>((edx + (esi * 1)));
    esi = loc_m28;
    ecx = (ecx & 0xFFu);
    At<uint16_t>((esi + (edx * 1))) = (edi & 0xFFFFu);
    edx = (uint32_t)(int32_t)(int8_t)( At<uint8_t>((ecx + g_948024)) );
    if ((int32_t)((ecx & 0xFFu) & 8) >= 0) goto L_008D158A;
    goto L_008D1594;
    L_008D158A:
    L_008D1594:
    ecx = loc_m2C;
    At<uint32_t>((StackPointer() + 0x1c)) = (loc_m28 + 2);
    ecx = (ecx + 1);
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    esi = loc_m20;
    L_008D15B0:
    eax = loc_m1C;
    At<uint32_t>(esi) = edi;
    At<uint32_t>((eax + (esi * 1))) = StackFrameBase();
    eax = loc_m24;
    eax = (eax + 1);
    esi = (esi + 4);
    At<uint32_t>((StackPointer() + 0x20)) = eax;
    At<uint32_t>((StackPointer() + 0x24)) = esi;
    if (eax < At<uint32_t>((ebx + 0x18))) goto L_008D1473;
    esi = loc_m18;
    eax = loc_m34;
    edi = (edi ^ edi);
    At<uint32_t>((ebx + 0xc)) = (At<uint32_t>((ebx + 0xc)) + eax);
    ecx = At<uint32_t>((ebx + 0xc));
    At<uint32_t>((StackPointer() + 0x14)) = (loc_m30 + eax);
    esi = (esi - eax);
    At<uint32_t>((StackPointer() + 0x2c)) = esi;
    eax = a5;
    if (At<uint32_t>((ebx + 0x24)) == 0) goto L_008D160D;
    ecx = At<uint32_t>((ebx + 0x20));
    At<uint32_t>((ebx + 0xc)) = ecx;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 2);
    if (esi > edi) goto L_008D1410;
    goto L_008D1613;
    L_008D160D:
    At<uint32_t>((ebx + 0xc)) = edi;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 1);
    L_008D1613:
    L_008D1614:
    edx = a3;
    eax = loc_m30;
    At<uint32_t>(edx) = eax;
    ecx = At<uint32_t>((ebx + 0xc));
    edx = a4;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(edx) = ecx;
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
// @lift 008D1630 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1630()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1640 branches=1 indirect=0 residual=0 this=ecx args=4
uint32_t table_dispatch_008D1640(uint32_t self, uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;

    self = returnAddress;
    if (At<uint32_t>((self + 0x1c)) == 0x34616d69) goto L_008D1653;
    eax = 0x80000009;
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    L_008D1653:
    eax = At<uint32_t>((self + 0x2c));
    edx = eax;
    esi = eax;
    edx = (0x10 << 4);
    esi = (esi & 0xff00);
    edx = (edx | esi);
    eax = (8 >> 4);
    edx = (8 << 4);
    eax = (eax & 0xff00);
    edx = (edx | eax);
    eax = At<uint8_t>((self + 0x2f));
    edx = (edx | eax);
    self = ((edx * 8) + 0x50);
    edx = a3;
    At<uint32_t>(edx) = self;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1690 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1690()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D16A0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D16A0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1890 branches=5 indirect=0 residual=2 args=7
uint32_t table_dispatch_008D1890(uint32_t a0, uint32_t, uint32_t a2, uint32_t, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = a0;
    if (At<uint32_t>(eax) == 0x66666163) goto L_008D18A4;
    eax = 0x80000009;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D18A4:
    edi = a2;
    edx = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clNBGPGNAppInfo__member_008D16C0(eax, edi);
    if (!ZeroFlag()) goto L_008D1939;
    ecx = At<uint32_t>((edx + 0x1c));
    eax = a4;
    At<uint32_t>(eax) = ecx;
    ecx = At<uint32_t>((edx + 0x18));
    At<uint32_t>((eax + 4)) = ecx;
    ecx = At<uint32_t>((edx + 0x14));
    At<uint32_t>((eax + 8)) = ecx;
    ecx = At<uint32_t>((edx + 0x20));
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = At<uint32_t>((edx + 0x24));
    At<uint32_t>((eax + 0x10)) = ecx;
    eax = a5;
    ecx = a6;
    At<uint32_t>(eax) = 0x50;
    At<uint32_t>(ecx) = 0x50;
    eax = At<uint32_t>((edx + 0x24));
    At<uint32_t>((edx + 0xc)) = 0;
    At<uint32_t>((edx + 0x34)) = 0;
    if (!ZeroFlag()) goto L_008D190A;
    eax = At<uint32_t>((edx + 0x1c));
    L_008D190A:
    edi = At<uint32_t>((edx + 0x18));
    esi = (edx + 0x50);
    ecx = (ecx ^ ecx);
    At<uint32_t>((edx + 0x28)) = eax;
    eax = (esi + (edi * 4));
    if ((edi & edi) == 0) goto L_008D1936;
    esi = (esi - eax);
    L_008D1920:
    At<uint32_t>((esi + (eax * 1))) = 0;
    At<uint32_t>(eax) = 0;
    ecx = (ecx + 1);
    eax = (eax + 4);
    if (ecx < At<uint32_t>((edx + 0x18))) goto L_008D1920;
    L_008D1936:
    eax = (eax ^ eax);
    esi = Pop32();
    L_008D1939:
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
// @lift 008D1940 branches=5 indirect=0 residual=1 this=ecx args=2
uint32_t table_dispatch_008D1940(uint32_t self, uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;

    edi = a1;
    ebx = (ebx ^ ebx);
    edi = edi;
    L_008D1950:
    edx = At<uint32_t>((StackFrameBase() + (ebx * 4)));
    xmm0.f32[0] = At<float>(((StackFrameBase() + (ebx * 4)) + 0x10));
    if ((edx & edx) == 0) goto L_008D1B7A;
    esi = 8;
    if (!ZeroFlag()) goto L_008D1A7A;
    self = (edx + 0xc);
    eax = (edi + 4);
    edx = (edx - edi);
    L_008D1977:
    At<uint32_t>((eax + 0xfffffffc)) = StackFrameBase();
    At<uint32_t>(eax) = StackFrameBase();
    At<uint32_t>((eax + 4)) = StackFrameBase();
    xmm1.f32[0] = xmm0.f32[0];
    xmm1.f32[0] = (xmm1.f32[0] * At<float>(self));
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x10)) = xmm1.f32[0];
    At<uint32_t>((eax + 0x14)) = StackFrameBase();
    At<uint32_t>((eax + 0x18)) = StackFrameBase();
    At<uint32_t>((eax + 0x1c)) = StackFrameBase();
    xmm1.f32[0] = At<float>((self + 0x18));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x20)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x1c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x24)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x20));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x28)) = xmm1.f32[0];
    At<uint32_t>((eax + 0x2c)) = StackFrameBase();
    At<uint32_t>((eax + 0x30)) = StackFrameBase();
    At<uint32_t>((eax + 0x34)) = StackFrameBase();
    xmm1.f32[0] = At<float>((self + 0x30));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x38)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x34));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x3c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x38));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x40)) = xmm1.f32[0];
    At<uint32_t>((eax + 0x44)) = StackFrameBase();
    At<uint32_t>((eax + 0x48)) = StackFrameBase();
    At<uint32_t>((eax + 0x4c)) = StackFrameBase();
    xmm1.f32[0] = At<float>((self + 0x48));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x50)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x4c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x54)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x50));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x58)) = xmm1.f32[0];
    self = (self + 0x60);
    eax = (eax + 0x60);
    esi = esi - 1;
    if (esi != 1) goto L_008D1977;
    goto L_008D1B70;
    L_008D1A7A:
    self = (edx + 0x14);
    eax = (edi + 0xc);
    edx = (edx - edi);
    L_008D1A82:
    xmm1.f32[0] = At<float>((edx + (eax * 1)));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(eax));
    At<float>(eax) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0xfffffffc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 4)));
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>(self);
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 8)));
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x18)));
    At<float>((eax + 0x18)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x1c)));
    At<float>((eax + 0x1c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x18));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x20)));
    At<float>((eax + 0x20)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x28));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x30)));
    At<float>((eax + 0x30)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x2c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x34)));
    At<float>((eax + 0x34)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x30));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x38)));
    At<float>((eax + 0x38)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x40));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x48)));
    At<float>((eax + 0x48)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x44));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x4c)));
    At<float>((eax + 0x4c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x48));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x50)));
    At<float>((eax + 0x50)) = xmm1.f32[0];
    self = (self + 0x60);
    eax = (eax + 0x60);
    esi = esi - 1;
    if (esi != 1) goto L_008D1A82;
    L_008D1B70:
    ebx = (ebx + 1);
    if (ebx < 4) goto L_008D1950;
    L_008D1B7A:
    edi = Pop32();
    esi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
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
// @lift 008D1B90 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D1B90(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0x5b38;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1BA0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1BA0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1BB0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D1BB0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1BD0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D1BD0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, edx, edi, 0x1800, 0x8d1bf1, ecx, 0x8d1be8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D1C10 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D1C10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, eax, edx, 0x1800, 0x8d1c31, ecx, 0x8d1c28, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D1C60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D1C60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, eax, ecx, ecx, ecx, esi, 0x8d1cb3, edi, eax, esi, 0x8d1c92, eax, 0x8d1c89, edx, 0xffffffff, edi, esi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008D1D70 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D1D70()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D1E20 branches=3 indirect=0 residual=1 this=ecx args=2
uint32_t table_dispatch_008D1E20(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = a0;
    esi = a1;
    edx = (edx ^ edx);
    L_008D1E30:
    self = At<uint32_t>((esi + (edx * 4)));
    xmm0.f32[0] = At<float>(((esi + (edx * 4)) + 0x10));
    if ((self & self) == 0) goto L_008D2025;
    if (!ZeroFlag()) goto L_008D1F37;
    edi = At<uint32_t>(self);
    At<uint32_t>(eax) = edi;
    edi = At<uint32_t>((self + 4));
    At<uint32_t>((eax + 4)) = edi;
    edi = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 8)) = edi;
    xmm1.f32[0] = At<float>((self + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x14)) = xmm1.f32[0];
    edi = At<uint32_t>((self + 0x18));
    At<uint32_t>((eax + 0x18)) = edi;
    edi = At<uint32_t>((self + 0x1c));
    At<uint32_t>((eax + 0x1c)) = edi;
    edi = At<uint32_t>((self + 0x20));
    At<uint32_t>((eax + 0x20)) = edi;
    xmm1.f32[0] = At<float>((self + 0x24));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x24)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x28));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x28)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x2c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x2c)) = xmm1.f32[0];
    edi = At<uint32_t>((self + 0x30));
    At<uint32_t>((eax + 0x30)) = edi;
    edi = At<uint32_t>((self + 0x34));
    At<uint32_t>((eax + 0x34)) = edi;
    edi = At<uint32_t>((self + 0x38));
    At<uint32_t>((eax + 0x38)) = edi;
    xmm1.f32[0] = At<float>((self + 0x3c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x3c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x40));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x40)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x44));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x44)) = xmm1.f32[0];
    edi = At<uint32_t>((self + 0x48));
    At<uint32_t>((eax + 0x48)) = edi;
    edi = At<uint32_t>((self + 0x4c));
    At<uint32_t>((eax + 0x4c)) = edi;
    edi = At<uint32_t>((self + 0x50));
    At<uint32_t>((eax + 0x50)) = edi;
    xmm1.f32[0] = At<float>((self + 0x54));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x54)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x58));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x58)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x5c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    goto L_008D2016;
    L_008D1F37:
    xmm1.f32[0] = At<float>((self + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0xc)));
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x10)));
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x14)));
    At<float>((eax + 0x14)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x24));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x24)));
    At<float>((eax + 0x24)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x28));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x28)));
    At<float>((eax + 0x28)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x2c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x2c)));
    At<float>((eax + 0x2c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x3c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x3c)));
    At<float>((eax + 0x3c)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x40));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x40)));
    At<float>((eax + 0x40)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x44));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x44)));
    At<float>((eax + 0x44)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x54));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x54)));
    At<float>((eax + 0x54)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x58));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x58)));
    At<float>((eax + 0x58)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((self + 0x5c));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x5c)));
    L_008D2016:
    edx = (edx + 1);
    At<float>((eax + 0x5c)) = xmm1.f32[0];
    if (edx < 4) goto L_008D1E30;
    L_008D2025:
    edi = Pop32();
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2030 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D2030(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0xb7c;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2040 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2040()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2050 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2050()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2070 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D2070()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d2088, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D20B0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D20B0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d20c9, eax, 0xffffffff, edi, esi, ebx);
    return eax;
}
// @lift 008D20F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D20F0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, eax, edx, ecx, ecx, edx, edi, StackFrameBase(), 0x8d2134, eax, edx, ecx, 0x8d2120, eax, 0x8d2117, edx, 0xffffffff, esi, ebx);
    return eax;
}
// @lift 008D21D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D21D0()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D21F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D21F0()
{
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8d2203, esi, 0, 0xb7c, edi, esi);
    return {};
}
// @lift 008D2270 branches=1 indirect=0 residual=2 this=ecx args=1
uint32_t table_dispatch_008D2270(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    At<uint32_t>((self + 0x44)) = (At<uint32_t>((self + 0x44)) + eax);
    esi = At<uint32_t>((self + 0x34));
    if (At<uint32_t>((self + 0x44)) < esi) goto L_008D229C;
    edx = At<uint32_t>((self + 0x2c));
    eax = At<uint32_t>((self + 0x48));
    At<uint32_t>((self + 0x4c)) = (At<uint32_t>((self + 0x4c)) + 1);
    eax = (eax - edx);
    At<uint32_t>((self + 0x44)) = edx;
    eax = eax + esi;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x40));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x48)) = edx;
    L_008D229C:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D22A0 branches=4 indirect=0 residual=4 this=ecx args=5
uint32_t table_dispatch_008D22A0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0x34));
    if (At<uint32_t>((self + 0x4c)) != 0) goto L_008D22DB;
    edx = At<uint32_t>((self + 0x44));
    edx = (edx + At<uint32_t>(self));
    eax = a0;
    edx = (edx + At<uint32_t>((self + 8)));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x44));
    edx = (edx + At<uint32_t>((self + 8)));
    eax = a2;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x34));
    edx = edx - At<uint32_t>((self + 0x44));
    eax = a1;
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D22DB:
    self = a0;
    edx = a2;
    eax = a1;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    edx = At<uint32_t>((self + 0x3c));
    if (edx == 0) goto L_008D232B;
    if (At<uint32_t>((self + 0x1c)) > 0) goto L_008D232B;
    eax = a0;
    self = a2;
    edx = a1;
    At<uint32_t>(eax) = 0;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D232B:
    eax = At<uint32_t>((self + 0x38));
    eax = eax + At<uint32_t>((self + 0x28));
    edx = (edx ^ edx);
    edi = At<uint32_t>((self + 0x40));
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 8));
    eax = At<uint32_t>((self + 0x48));
    eax = eax + At<uint32_t>((self + 0x44));
    esi = (ebx + (edx * 1));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>(self);
    edi = a0;
    edx = (edx + ebx);
    eax = (eax + edx);
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x44));
    eax = (eax + At<uint32_t>((self + 8)));
    edi = a2;
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x28));
    if (eax == 0) goto L_008D237D;
    self = a1;
    esi = esi - edx;
    edi = Pop32();
    At<uint32_t>(self) = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D237D:
    eax = At<uint32_t>((self + 8));
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 0x40));
    self = a4;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(self) = eax;
    ebx = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D23A0 branches=2 indirect=0 residual=1
uint32_t table_dispatch_008D23A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = returnAddress;
    ecx = At<uint32_t>((eax + 0x3c));
    if (ecx != At<uint32_t>((eax + 0x4c))) goto L_008D23BA;
    edx = At<uint32_t>((eax + 0x28));
    edx = (edx + 0x10);
    if ((CarryFlag()||ZeroFlag())) goto L_008D23BA;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008D23BA:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D23C0 branches=1 indirect=0 residual=3 this=ecx args=1
uint32_t table_dispatch_008D23C0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    edx = (edx ^ edx);
    esi = 0x1c;
    At<uint32_t>((self + 0x14)) = eax;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = At<uint32_t>((self + 0x34));
    esi = (esi ^ esi);
    At<uint32_t>((self + 0x3c)) = esi;
    At<uint32_t>((self + 0x38)) = esi;
    eax = (4 << 4);
    At<uint32_t>((self + 0x28)) = eax;
    if ((CarryFlag()||ZeroFlag())) goto L_008D23F5;
    At<uint32_t>((self + 0x44)) = eax;
    At<uint32_t>((self + 0x4c)) = esi;
    At<uint32_t>((self + 0x48)) = esi;
    L_008D23F5:
    edi = Pop32();
    At<uint32_t>((self + 0x50)) = esi;
    At<uint32_t>((self + 0x24)) = edx;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2400 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2400()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2410 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2410()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2420 branches=16 indirect=0 residual=9 this=xmm0 args=6
uint32_t table_dispatch_008D2420(uint32_t, uint32_t a0, uint32_t, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;
    XmmReg _s;
    uint32_t loc_m74;
    uint32_t loc_m70;

    (void)_d; // written only
    (void)_n; // written only
    eax = a0;
    esi = returnAddress;
    At<uint32_t>((StackPointer() + 8)) = eax;
    At<uint32_t>((StackPointer() + 0xc)) = 0;
    At<uint8_t>((StackPointer() + 7)) = 0;
    if ((eax & eax) == 0) goto L_008D269C;
    xmm1.f32[0] = static_cast<float>(g_A17694);
    xmm2.f32[0] = static_cast<float>(g_A17690);
    edi = edi;
    if (!ZeroFlag()) goto L_008D2699;
    if (!ZeroFlag()) goto L_008D25EC;
    L_008D2475:
    ecx = At<uint32_t>((esi + 0x40));
    eax = At<uint32_t>((esi + 0x3c));
    if (!ZeroFlag()) goto L_008D2494;
    edx = At<uint32_t>((esi + 0x28));
    edx = (edx + 0x10);
    L_008D2494:
    eax = At<uint32_t>((esi + 0x38));
    eax = eax + At<uint32_t>((esi + 0x28));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edx = (edx + At<uint32_t>((esi + 8)));
    edx = edx + At<uint32_t>(esi);
    ebx = At<uint8_t>(edx);
    eax = (eax & ~0xFFu) | (At<uint8_t>((edx + 1)) & 0xFFu);
    ecx = ebx;
    ecx = (ecx & 0xf);
    ebx = (4 >> 4);
    edx = (edx + 2);
    if ((eax & 0xFFu) == 7) goto L_008D2677;
    edi = edi;
    L_008D24C0:
    edi = At<uint8_t>(edx);
    eax = edi;
    eax = (eax & 0xf);
    eax = (0xc << 4);
    //? _r_edx = flags_inc_m(c, _r_edx, 4, 16u);
    if ((eax & 0x8000) == 0) goto L_008D24D8;
    eax = (eax | 0xffff0000);
    L_008D24D8:
    eax = ((uint32_t)((int32_t)(ecx & 0xFFu) >> 4));
    edi = (edi & 0xf0);
    edi = (8 << 4);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm0.f32[0] = eax;
    At<float>(((StackPointer() + (StackFrameBase() * 4)) + 0x1c)) = xmm0.f32[0];
    if ((edi & 0x8000) == 0) goto L_008D24FE;
    edi = (edi | 0xffff0000);
    L_008D24FE:
    edi = ((uint32_t)((int32_t)(ecx & 0xFFu) >> 4));
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm0.f32[0] = edi;
    At<float>(((StackPointer() + (StackFrameBase() * 4)) + 0x18)) = xmm0.f32[0];
    if (StackFrameBase() < 0x1c) goto L_008D24C0;
    edx = ((ebx * 8) + g_94845C);
    eax = (eax ^ eax);
    ebx = ((ebx * 8) + g_948458);
    ecx = (esi + 0x54);
    ebx = ebx;
    L_008D2530:
    xmm0.f32[0] = At<float>((esi + 0x8c));
    xmm3.f32[0] = At<float>(edx);
    xmm3.f32[0] = (xmm3.f32[0] * At<float>((esi + 0x90)));
    xmm4.f32[0] = xmm0.f32[0];
    xmm4.f32[0] = (xmm4.f32[0] * At<float>(ebx));
    xmm3.f32[0] = (xmm3.f32[0] + xmm4.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] + At<float>(((StackPointer() + (eax * 4)) + 0x1c)));
    At<float>((esi + 0x90)) = xmm0.f32[0];
    xmm0.f32[0] = xmm3.f32[0];
    At<float>(((StackPointer() + (eax * 4)) + 0x1c)) = xmm3.f32[0];
    At<float>((esi + 0x8c)) = xmm0.f32[0];
    if (xmm0.f32[0] < xmm1.f32[0]) goto L_008D257A;
    edi = 0x7fff;
    goto L_008D2588;
    L_008D257A:
    edi = 0xffff8000;
    if (xmm2.f32[0] >= xmm0.f32[0]) goto L_008D2588;
    edi = static_cast<uint32_t>(static_cast<int32_t>(xmm0.f32[0]));
    L_008D2588:
    At<uint16_t>(ecx) = (edi & 0xFFFFu);
    eax = (eax + 1);
    ecx = (ecx + 2);
    if (eax < 0x1c) goto L_008D2530;
    At<uint32_t>((esi + 0x28)) = (At<uint32_t>((esi + 0x28)) + 0x10);
    eax = At<uint32_t>((esi + 0x24));
    ecx = At<uint32_t>((esi + 0x28));
    At<uint32_t>((esi + 0x50)) = 0x1c;
    edx = 0x1c;
    edx = (edx - eax);
    At<uint32_t>((esi + 0x50)) = edx;
    At<uint32_t>((esi + 0x24)) = StackFrameBase();
    eax = At<uint32_t>((esi + 0x34));
    if (!ZeroFlag()) goto L_008D25C7;
    At<uint32_t>((esi + 0x28)) = StackFrameBase();
    goto L_008D25E3;
    L_008D25C7:
    edi = At<uint32_t>((esi + 0x40));
    At<uint32_t>((esi + 0x3c)) = (At<uint32_t>((esi + 0x3c)) + 1);
    ecx = At<uint32_t>((esi + 0x2c));
    At<uint32_t>((esi + 0x28)) = ecx;
    eax = (eax - ecx);
    eax = eax + At<uint32_t>((esi + 0x38));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x38)) = edx;
    L_008D25E3:
    if (At<uint32_t>((esi + 0x50)) == 0) goto L_008D2475;
    L_008D25EC:
    edi = a5;
    L_008D25F3:
    eax = At<uint32_t>((esi + 0x50));
    ecx = loc_m74;
    if (ecx > eax) {
    ecx = eax;
    }
    eax = (eax ^ eax);
    if ((ecx & ecx) == 0) goto L_008D2633;
    edx = loc_m70;
    edx = (edx + edx);
    goto L_008D2610;
    L_008D2610:
    ebx = eax;
    ebx = (ebx - At<uint32_t>((esi + 0x50)));
    eax = (eax + 1);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>(((esi + (ebx * 2)) + 0x8c)) & 0xFFFFu);
    At<uint16_t>((edx + (StackFrameBase() * 1))) = (ebx & 0xFFFFu);
    edx = (edx + 2);
    L_008D2633:
    At<uint32_t>((esi + 0x14)) = (At<uint32_t>((esi + 0x14)) + ecx);
    eax = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackPointer() + 0x14)) = (loc_m74 - ecx);
    At<uint32_t>((StackPointer() + 0x18)) = (loc_m70 + ecx);
    At<uint32_t>((esi + 0x50)) = (At<uint32_t>((esi + 0x50)) - ecx);
    if (At<uint32_t>((esi + 0x1c)) == 0) goto L_008D268F;
    eax = At<uint32_t>((esi + 0x18));
    At<uint32_t>((esi + 0x14)) = eax;
    At<uint32_t>(edi) = (At<uint32_t>(edi) | 2);
    goto L_008D2699;
    At<uint8_t>((StackPointer() + 0x13)) = 1;
    At<uint32_t>((StackPointer() + 0x14)) = 0;
    goto L_008D25EC;
    L_008D2677:
    edi = a5;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x14)) = eax;
    At<uint32_t>(edi) = (At<uint32_t>(edi) | 1);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    goto L_008D25F3;
    L_008D268F:
    At<uint32_t>((esi + 0x14)) = 0;
    At<uint32_t>(edi) = (At<uint32_t>(edi) | 1);
    L_008D2699:
    edi = Pop32();
    ebx = Pop32();
    L_008D269C:
    ecx = a3;
    edx = loc_m70;
    At<uint32_t>(ecx) = edx;
    eax = At<uint32_t>((esi + 0x14));
    ecx = a4;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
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
// @lift 008D26C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D26C0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D26D0 branches=0 indirect=0 residual=0 args=4
uint32_t table_dispatch_008D26D0(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;

    eax = a3;
    At<uint32_t>(eax) = 0x94;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D26E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D26E0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D26F0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D26F0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2820 branches=4 indirect=0 residual=10 this=xmm0 args=7
uint32_t table_dispatch_008D2820(uint32_t, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg _s;
    uint64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    (void)_p; // written only
    eax = a2;
    ecx = a1;
    edx = a0;
    esi = a0;
    eax = a4;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network__member_008D2710(ecx, eax, esi);
    if (eax != StackFrameBase()) goto L_008D2972;
    edx = At<uint32_t>((esi + 0x10));
    eax = a4;
    At<uint32_t>(eax) = edx;
    At<uint32_t>((eax + 4)) = 1;
    ecx = At<uint32_t>((esi + 0xc));
    At<uint32_t>((eax + 8)) = ecx;
    edx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((eax + 0xc)) = edx;
    ecx = At<uint32_t>((esi + 0x1c));
    edx = a5;
    At<uint32_t>((eax + 0x10)) = ecx;
    eax = a6;
    At<uint32_t>(edx) = 0x94;
    At<uint32_t>(eax) = 0x94;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    ecx = (ecx ^ ecx);
    eax = (eax & ~0xFFFFu) | ((ecx & 0xFFFFu) & 0xFFFFu);
    edx = (eax & 0xFFFFu);
    eax = edx;
    edx = (0x10 << 4);
    eax = (eax | edx);
    At<uint32_t>((esi + 0x54)) = eax;
    At<uint32_t>((esi + 0x58)) = eax;
    At<uint32_t>((esi + 0x5c)) = eax;
    At<uint32_t>((esi + 0x60)) = eax;
    At<uint32_t>((esi + 0x64)) = eax;
    At<uint32_t>((esi + 0x68)) = eax;
    At<uint32_t>((esi + 0x6c)) = eax;
    At<uint32_t>((esi + 0x70)) = eax;
    At<uint32_t>((esi + 0x74)) = eax;
    At<uint32_t>((esi + 0x78)) = eax;
    At<uint32_t>((esi + 0x7c)) = eax;
    At<uint32_t>((esi + 0x80)) = eax;
    At<uint32_t>((esi + 0x84)) = eax;
    At<uint32_t>((esi + 0x88)) = eax;
    ebx = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((esi + 0x50)) = StackFrameBase();
    At<float>((esi + 0x90)) = xmm0.f32[0];
    At<float>((esi + 0x8c)) = xmm0.f32[0];
    At<uint32_t>((esi + 0x14)) = StackFrameBase();
    if (!ZeroFlag()) goto L_008D28EC;
    eax = At<uint32_t>((esi + 0x10));
    At<uint32_t>((esi + 0x20)) = eax;
    goto L_008D28EF;
    L_008D28EC:
    At<uint32_t>((esi + 0x20)) = ebx;
    L_008D28EF:
    ecx = At<uint32_t>((esi + 0x18));
    eax = 0x24924925;
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ecx = ecx - edx;
    ecx = (1 >> 4);
    ecx = (ecx + edx);
    edi = (ebx + 0x1b);
    eax = 0x24924925;
    _p = ((uint64_t)eax * edi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edi = edi - edx;
    edi = (1 >> 4);
    edi = (edi + edx);
    ecx = (ecx & 0xfffffff0);
    edi = (edi & 0xfffffff0);
    At<uint32_t>((esi + 0x28)) = StackFrameBase();
    At<uint32_t>((esi + 0x2c)) = ecx;
    At<uint32_t>((esi + 0x30)) = edi;
    if (!ZeroFlag()) goto L_008D2938;
    edi = At<uint32_t>((esi + 0x10));
    edi = (edi + 0x1b);
    eax = 0x24924925;
    _p = ((uint64_t)eax * edi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    edi = edi - edx;
    edi = (1 >> 4);
    edi = (edi + edx);
    edi = (edi & 0xfffffff0);
    L_008D2938:
    eax = At<uint32_t>((esi + 8));
    edx = a2;
    At<uint32_t>((esi + 0x34)) = edi;
    edi = At<uint32_t>((esi + 4));
    edi = (edi - eax);
    edx = (edx - eax);
    eax = At<uint32_t>((esi + 0x34));
    edi = (edi & 0xfffffff0);
    At<uint32_t>((esi + 0x24)) = StackFrameBase();
    At<uint32_t>((esi + 0x40)) = edi;
    At<uint32_t>((esi + 0x44)) = edx;
    if (edx < eax) goto L_008D296E;
    At<uint32_t>((esi + 0x4c)) = (At<uint32_t>((esi + 0x4c)) + 1);
    eax = (eax - ecx);
    eax = eax + At<uint32_t>((esi + 0x48));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x44)) = ecx;
    At<uint32_t>((esi + 0x48)) = edx;
    L_008D296E:
    edi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    L_008D2972:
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
// @lift 008D2980 branches=3 indirect=0 residual=1 this=xmm0 args=2
uint32_t table_dispatch_008D2980(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;

    ecx = a0;
    esi = a1;
    edx = (edx ^ edx);
    L_008D2990:
    eax = At<uint32_t>((esi + (edx * 4)));
    xmm0.f32[0] = At<float>(((esi + (edx * 4)) + 0x10));
    if ((eax & eax) == 0) goto L_008D2A0B;
    if (!ZeroFlag()) goto L_008D29CC;
    edi = At<uint32_t>(eax);
    At<uint32_t>(ecx) = edi;
    xmm1.f32[0] = At<float>((eax + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((ecx + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    goto L_008D2A00;
    L_008D29CC:
    xmm1.f32[0] = At<float>((eax + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 4)));
    At<float>((ecx + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 8)));
    At<float>((ecx + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((eax + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((ecx + 0xc)));
    L_008D2A00:
    edx = (edx + 1);
    At<float>((ecx + 0xc)) = xmm1.f32[0];
    if (edx < 4) goto L_008D2990;
    L_008D2A0B:
    edi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D2A10 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D2A10(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0x30;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2A20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2A20()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2A30 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D2A30()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2A50 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D2A50(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d2a68, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D2A90 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D2A90(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d2aa8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D2AE0 branches=0 indirect=1 residual=0 this=xmm0 args=4
uint32_t table_dispatch_008D2AE0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, 0x8d2ea9, 0x8d2e93, 0x8d2e7b, ecx, 0x8d2db6, 0x8d2da7, 0x8d2cfe, 0x8d2cd8, 0x8d2c3b, 0x8d2c1e, 0x8d2b4e, 0x8d2b1a, eax, 0x8d2b11, edx, 0xffffffff, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008D2F30 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D2F30()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D2F50 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D2F50(uint32_t)
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8d2f5f, esi, 0, 0x30, esi);
    return {};
}
// @lift 008D2FD0 branches=1 indirect=0 residual=2 this=ecx args=1
uint32_t table_dispatch_008D2FD0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    At<uint32_t>((self + 0x54)) = (At<uint32_t>((self + 0x54)) + eax);
    esi = At<uint32_t>((self + 0x38));
    if (At<uint32_t>((self + 0x54)) < esi) goto L_008D2FFC;
    edx = At<uint32_t>((self + 0x30));
    eax = At<uint32_t>((self + 0x58));
    At<uint32_t>((self + 0x5c)) = (At<uint32_t>((self + 0x5c)) + 1);
    eax = (eax - edx);
    At<uint32_t>((self + 0x54)) = edx;
    eax = eax + esi;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x50));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x58)) = edx;
    L_008D2FFC:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3000 branches=4 indirect=0 residual=4 this=ecx args=5
uint32_t table_dispatch_008D3000(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0x38));
    if (At<uint32_t>((self + 0x5c)) != 0) goto L_008D303B;
    edx = At<uint32_t>((self + 0x54));
    edx = (edx + At<uint32_t>(self));
    eax = a0;
    edx = (edx + At<uint32_t>((self + 8)));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x54));
    edx = (edx + At<uint32_t>((self + 8)));
    eax = a2;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x38));
    edx = edx - At<uint32_t>((self + 0x54));
    eax = a1;
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D303B:
    self = a0;
    edx = a2;
    eax = a1;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    edx = At<uint32_t>((self + 0x4c));
    if (edx == 0) goto L_008D308B;
    if (At<uint32_t>((self + 0x1c)) > 0) goto L_008D308B;
    eax = a0;
    self = a2;
    edx = a1;
    At<uint32_t>(eax) = 0;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D308B:
    eax = At<uint32_t>((self + 0x48));
    eax = eax + At<uint32_t>((self + 0x28));
    edx = (edx ^ edx);
    edi = At<uint32_t>((self + 0x50));
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 8));
    eax = At<uint32_t>((self + 0x58));
    eax = eax + At<uint32_t>((self + 0x54));
    esi = (ebx + (edx * 1));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>(self);
    edi = a0;
    edx = (edx + ebx);
    eax = (eax + edx);
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x54));
    eax = (eax + At<uint32_t>((self + 8)));
    edi = a2;
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 0x28));
    if (eax == 0) goto L_008D30DD;
    self = a1;
    esi = esi - edx;
    edi = Pop32();
    At<uint32_t>(self) = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D30DD:
    eax = At<uint32_t>((self + 8));
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 0x50));
    self = a4;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(self) = eax;
    ebx = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D3100 branches=2 indirect=0 residual=1
uint32_t table_dispatch_008D3100()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;
    int64_t _p;

    eax = returnAddress;
    ecx = At<uint32_t>((eax + 0x4c));
    if (ecx != At<uint32_t>((eax + 0x5c))) goto L_008D311E;
    edx = At<uint32_t>((eax + 0x6c));
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((eax + 0x64)));
    edx = (uint32_t)_p;
    edx = (edx + At<uint32_t>((eax + 0x28)));
    if ((CarryFlag()||ZeroFlag())) goto L_008D311E;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008D311E:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3130 branches=1 indirect=0 residual=5 this=ecx args=1
uint32_t table_dispatch_008D3130(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;
    int64_t _p;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    edx = (edx ^ edx);
    At<uint32_t>((self + 0x14)) = eax;
    esi = 0x1c;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 0x64));
    esi = At<uint32_t>((self + 0x6c));
    _p = ((int64_t)(int32_t)(esi) * ebx);
    esi = (uint32_t)_p;
    eax = (4 << 4);
    edx = (edx ^ edx);
    edi = eax;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x2c)) = edi;
    _p = ((int64_t)(int32_t)(esi) * eax);
    esi = (uint32_t)_p;
    At<uint32_t>((self + 0x68)) = edx;
    edx = At<uint32_t>((self + 0x38));
    eax = (eax ^ eax);
    At<uint32_t>((self + 0x28)) = esi;
    At<uint32_t>((self + 0x4c)) = eax;
    At<uint32_t>((self + 0x48)) = eax;
    if ((CarryFlag()||ZeroFlag())) goto L_008D3181;
    At<uint32_t>((self + 0x54)) = esi;
    At<uint32_t>((self + 0x5c)) = eax;
    At<uint32_t>((self + 0x58)) = eax;
    L_008D3181:
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>((self + 0x24)) = StackFrameBase();
    At<uint32_t>((self + 0x60)) = eax;
    eax = (eax ^ eax);
    ebx = Pop32();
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
// @lift 008D3190 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3190()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D31A0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D31A0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D32D0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D32D0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D32E0 branches=0 indirect=0 residual=0 args=4
uint32_t table_dispatch_008D32E0(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;

    eax = a3;
    At<uint32_t>(eax) = 0x270;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D32F0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D32F0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3300 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3300()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D34D0 branches=8 indirect=0 residual=8 args=6
uint32_t table_dispatch_008D34D0(uint32_t a0, uint32_t, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    int64_t _p;
    uint64_t _n;
    uint32_t _d;
    uint32_t loc_m8;
    uint32_t loc_m4;
    uint32_t loc_m0;

    (void)_d; // written only
    (void)_n; // written only
    eax = a0;
    esi = returnAddress;
    edi = (edi ^ edi);
    At<uint32_t>((StackPointer() + 8)) = eax;
    At<uint32_t>((StackPointer() + 0xc)) = edi;
    At<uint8_t>((StackPointer() + 0x1c)) = 0;
    goto L_008D3500;
    L_008D3500:
    if (!ZeroFlag()) goto L_008D36C9;
    if (!ZeroFlag()) goto L_008D3624;
    L_008D3514:
    eax = At<uint32_t>((esi + 0x38));
    ecx = At<uint32_t>((esi + 0x4c));
    if (!ZeroFlag()) goto L_008D3537;
    edx = At<uint32_t>((esi + 0x6c));
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((esi + 0x64)));
    edx = (uint32_t)_p;
    edx = (edx + At<uint32_t>((esi + 0x28)));
    L_008D3537:
    ebx = (esi + 0x70);
    eax = At<uint32_t>((esi + 0x64));
    _p = ((int64_t)(int32_t)(eax) * edi);
    eax = (uint32_t)_p;
    eax = (eax + At<uint32_t>((esi + 0x68)));
    edx = (edx ^ edx);
    eax = (eax + At<uint32_t>((esi + 0x48)));
    eax = eax + At<uint32_t>((esi + 0x28));
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x50));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = edx;
    eax = (eax + At<uint32_t>((esi + 8)));
    eax = eax + At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    adpcm_decode_block_008D31B0(ebx, ebx, edi, esi);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008D3607;
    edi = (edi + 1);
    ebx = (ebx + 0x38);
    edi = (edi ^ edi);
    eax = 0x10;
    At<uint32_t>((esi + 0x2c)) = (At<uint32_t>((esi + 0x2c)) + eax);
    At<uint32_t>((esi + 0x68)) = (At<uint32_t>((esi + 0x68)) + eax);
    eax = At<uint32_t>((esi + 0x64));
    edx = At<uint32_t>((esi + 0x2c));
    ecx = At<uint32_t>((esi + 0x6c));
    _p = ((int64_t)(int32_t)(ecx) * eax);
    ecx = (uint32_t)_p;
    At<uint32_t>((esi + 0x28)) = (At<uint32_t>((esi + 0x28)) + ecx);
    At<uint32_t>((esi + 0x68)) = edi;
    eax = At<uint32_t>((esi + 0x24));
    At<uint32_t>((esi + 0x60)) = 0x1c;
    ecx = 0x1c;
    ecx = (ecx - eax);
    At<uint32_t>((esi + 0x60)) = ecx;
    At<uint32_t>((esi + 0x24)) = edi;
    if (!ZeroFlag()) goto L_008D35CF;
    At<uint32_t>((esi + 0x28)) = edi;
    At<uint32_t>((esi + 0x2c)) = edi;
    goto L_008D35FC;
    L_008D35CF:
    eax = At<uint32_t>((esi + 0x34));
    ebx = At<uint32_t>((esi + 0x50));
    At<uint32_t>((esi + 0x4c)) = (At<uint32_t>((esi + 0x4c)) + 1);
    ecx = At<uint32_t>((esi + 0x30));
    edx = At<uint32_t>((esi + 0x40));
    At<uint32_t>((esi + 0x68)) = eax;
    eax = At<uint32_t>((esi + 0x38));
    At<uint32_t>((esi + 0x28)) = ecx;
    At<uint32_t>((esi + 0x2c)) = edx;
    eax = (eax - ecx);
    eax = eax + At<uint32_t>((esi + 0x48));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = (edi ^ edi);
    At<uint32_t>((esi + 0x48)) = edx;
    L_008D35FC:
    if (At<uint32_t>((esi + 0x60)) == 0) goto L_008D3514;
    goto L_008D3624;
    L_008D3607:
    ecx = a5;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x14)) = eax;
    At<uint32_t>(ecx) = (At<uint32_t>(ecx) | 1);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    edi = (edi ^ edi);
    goto L_008D3624;
    At<uint8_t>((StackPointer() + 0x24)) = 1;
    At<uint32_t>((StackPointer() + 0x10)) = edi;
    L_008D3624:
    ecx = loc_m8;
    eax = At<uint32_t>((esi + 0x60));
    edx = ecx;
    if (ecx > eax) {
    edx = eax;
    }
    At<uint32_t>((StackPointer() + 0x18)) = edi;
    ecx = a2;
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    ebx = 0x54;
    eax = (eax ^ eax);
    ecx = loc_m4;
    ecx = (ecx + ecx);
    edi = ebx;
    edi = (edi - At<uint32_t>((esi + 0x60)));
    ecx = (ecx + 2);
    edi = (edi + eax);
    edi = (edi & ~0xFFFFu) | (At<uint16_t>((esi + (edi * 2))) & 0xFFFFu);
    At<uint16_t>(((ecx + (StackFrameBase() * 1)) + 0xfffffffe)) = (edi & 0xFFFFu);
    eax = (eax + 1);
    edi = (edi ^ edi);
    eax = loc_m0;
    At<uint32_t>((StackPointer() + 0x20)) = (a0 + 4);
    eax = (eax + 1);
    ebx = (ebx + 0x1c);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    ecx = loc_m8;
    At<uint32_t>((esi + 0x14)) = (At<uint32_t>((esi + 0x14)) + edx);
    eax = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackPointer() + 0x14)) = (loc_m4 + edx);
    At<uint32_t>((esi + 0x60)) = (At<uint32_t>((esi + 0x60)) - edx);
    ecx = (ecx - edx);
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    eax = a5;
    if (At<uint32_t>((esi + 0x1c)) == 0) goto L_008D36C3;
    edx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((esi + 0x14)) = edx;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 2);
    goto L_008D36C9;
    L_008D36C3:
    At<uint32_t>((esi + 0x14)) = edi;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 1);
    L_008D36C9:
    ebx = Pop32();
    eax = a3;
    ecx = loc_m4;
    At<uint32_t>(eax) = ecx;
    edx = At<uint32_t>((esi + 0x14));
    eax = a4;
    edi = Pop32();
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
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
// @lift 008D36F0 branches=5 indirect=0 residual=18 this=xmm0 args=6
uint32_t table_dispatch_008D36F0(uint32_t, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t returnAddress;
    XmmReg _s;
    uint64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a2;
    ecx = a1;
    esi = returnAddress;
    eax = a0;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network__member_008D3320(ecx, eax, esi, ebx);
    ebx = (ebx ^ ebx);
    if (eax != ebx) goto L_008D388F;
    edx = At<uint32_t>((esi + 0x6c));
    eax = a3;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    At<uint32_t>((eax + 4)) = edx;
    ecx = At<uint32_t>((esi + 0x10));
    At<uint32_t>(eax) = ecx;
    edx = At<uint32_t>((esi + 0xc));
    At<uint32_t>((eax + 8)) = edx;
    ecx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((eax + 0xc)) = ecx;
    edx = At<uint32_t>((esi + 0x1c));
    ecx = a5;
    At<uint32_t>((eax + 0x10)) = edx;
    eax = a4;
    At<uint32_t>(eax) = 0x270;
    At<uint32_t>(ecx) = 0x270;
    edx = (esi + 0x230);
    eax = (esi + 0x70);
    edi = (ebx + 8);
    edi = edi;
    L_008D3760:
    ecx = (ecx ^ ecx);
    ecx = StackFrameBase();
    ecx = (ecx | StackFrameBase());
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
    At<float>((edx + 4)) = xmm0.f32[0];
    At<float>(edx) = xmm0.f32[0];
    eax = (eax + 0x38);
    edx = (edx + 8);
    //? _r_edi = flags_dec_m(c, _r_edi, 4, 18u);
    if (!ZeroFlag()) goto L_008D3760;
    edi = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((esi + 0x60)) = ebx;
    At<uint32_t>((esi + 0x14)) = ebx;
    if (!ZeroFlag()) goto L_008D37BC;
    edx = At<uint32_t>((esi + 0x10));
    At<uint32_t>((esi + 0x20)) = edx;
    goto L_008D37BF;
    L_008D37BC:
    At<uint32_t>((esi + 0x20)) = edi;
    L_008D37BF:
    ecx = At<uint32_t>((esi + 0x18));
    eax = 0x24924925;
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ecx = ecx - edx;
    ecx = (1 >> 4);
    ecx = (ecx + edx);
    ecx = (ecx & 0xfffffff0);
    At<uint32_t>((esi + 0x28)) = ebx;
    At<uint32_t>((esi + 0x2c)) = ebx;
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    eax = 0x24924925;
    if (!ZeroFlag()) goto L_008D37ED;
    ebx = At<uint32_t>((esi + 0x10));
    ebx = (ebx + 0x1b);
    goto L_008D37F0;
    L_008D37ED:
    ebx = (edi + 0x1b);
    L_008D37F0:
    _p = ((uint64_t)eax * ebx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    ecx = At<uint32_t>((esi + 0x64));
    ebx = ebx - edx;
    ebx = (1 >> 4);
    ebx = ebx + edx;
    edx = (edx ^ edx);
    ebx = (ebx & 0xfffffff0);
    eax = ((ecx + (ebx * 1)) + 0xffffffff);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edx = (edx ^ edx);
    At<uint32_t>((esi + 0x44)) = ebx;
    edi = eax;
    eax = ebx;
    _p = ((int64_t)(int32_t)(edi) * ecx);
    edi = (uint32_t)_p;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    _p = ((int64_t)(int32_t)(edi) * StackFrameBase());
    edi = (uint32_t)_p;
    eax = returnAddress;
    ebx = ecx;
    _p = ((int64_t)(int32_t)(ebx) * StackFrameBase());
    ebx = (uint32_t)_p;
    At<uint32_t>((esi + 0x38)) = edi;
    At<uint32_t>((esi + 0x3c)) = edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    _p = ((int64_t)(int32_t)(ebx) * eax);
    ebx = (uint32_t)_p;
    eax = returnAddress;
    At<uint32_t>((esi + 0x34)) = edx;
    edx = ecx;
    _p = ((int64_t)(int32_t)(edx) * StackFrameBase());
    edx = (uint32_t)_p;
    At<uint32_t>((esi + 0x40)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x24)) = eax;
    At<uint32_t>((esi + 0x68)) = eax;
    At<uint32_t>((esi + 0x48)) = eax;
    At<uint32_t>((esi + 0x58)) = eax;
    eax = At<uint32_t>((esi + 4));
    eax = eax - At<uint32_t>((esi + 8));
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = returnAddress;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x30)) = ebx;
    eax = a2;
    _p = ((int64_t)(int32_t)(StackFrameBase()) * ecx);
    _p = ((int64_t)(int32_t)(StackFrameBase()) * At<uint32_t>((esi + 0x6c)));
    eax = (eax - At<uint32_t>((esi + 8)));
    At<uint32_t>((esi + 0x50)) = StackFrameBase();
    At<uint32_t>((esi + 0x54)) = eax;
    if (eax < edi) goto L_008D388B;
    At<uint32_t>((esi + 0x5c)) = (At<uint32_t>((esi + 0x5c)) + 1);
    eax = edi;
    eax = eax - ebx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = StackFrameBase();
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x54)) = ebx;
    At<uint32_t>((esi + 0x58)) = edx;
    L_008D388B:
    edi = Pop32();
    eax = (eax ^ eax);
    L_008D388F:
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
// @lift 008D38A0 branches=1 indirect=0 residual=2 this=ecx args=1
uint32_t table_dispatch_008D38A0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    int64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    At<uint32_t>((self + 0x4c)) = (At<uint32_t>((self + 0x4c)) + eax);
    eax = At<uint32_t>((self + 0x30));
    esi = At<uint32_t>((self + 0x14));
    _p = ((int64_t)(int32_t)(eax) * esi);
    eax = (uint32_t)_p;
    if (At<uint32_t>((self + 0x4c)) < eax) goto L_008D38D3;
    edx = At<uint32_t>((self + 0x28));
    At<uint32_t>((self + 0x54)) = (At<uint32_t>((self + 0x54)) + 1);
    _p = ((int64_t)(int32_t)(edx) * esi);
    edx = (uint32_t)_p;
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 0x50));
    At<uint32_t>((self + 0x4c)) = edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x48));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x50)) = edx;
    L_008D38D3:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D38E0 branches=4 indirect=0 residual=4 this=ecx args=11
uint32_t table_dispatch_008D38E0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    int64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    edx = At<uint32_t>((self + 0x14));
    eax = At<uint32_t>((self + 0x30));
    _p = ((int64_t)(int32_t)(eax) * edx);
    eax = (uint32_t)_p;
    edi = At<uint32_t>((self + 0xc));
    _p = ((int64_t)(int32_t)(edi) * edx);
    edi = (uint32_t)_p;
    if (At<uint32_t>((self + 0x54)) != 0) goto L_008D3928;
    edx = At<uint32_t>((self + 0x4c));
    edx = (edx + At<uint32_t>(self));
    esi = a0;
    edx = (edx + At<uint32_t>((self + 8)));
    edi = Pop32();
    At<uint32_t>(esi) = edx;
    edx = At<uint32_t>((self + 0x4c));
    edx = (edx + At<uint32_t>((self + 8)));
    esi = a2;
    At<uint32_t>(esi) = edx;
    eax = eax - At<uint32_t>((self + 0x4c));
    self = a1;
    At<uint32_t>(self) = eax;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D3928:
    edx = a2;
    eax = a4;
    self = a3;
    At<uint32_t>(edx) = 0;
    At<uint32_t>(eax) = 0;
    edi = Pop32();
    At<uint32_t>(self) = 0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    edx = At<uint32_t>((self + 0x44));
    if (edx == 0) goto L_008D397C;
    if (At<uint32_t>((self + 0x2c)) > 0) goto L_008D397C;
    eax = a4;
    self = a6;
    edx = a5;
    At<uint32_t>(eax) = 0;
    edi = Pop32();
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D397C:
    eax = At<uint32_t>((self + 0x40));
    eax = eax + edi;
    ebx = At<uint32_t>((self + 0x48));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>((self + 0x50));
    eax = eax + At<uint32_t>((self + 0x4c));
    esi = (StackFrameBase() + (edx * 1));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>(self);
    ebx = a7;
    edx = (edx + StackFrameBase());
    eax = (eax + edx);
    At<uint32_t>(ebx) = eax;
    eax = At<uint32_t>((self + 0x4c));
    eax = (eax + At<uint32_t>((self + 8)));
    ebx = a9;
    At<uint32_t>(ebx) = eax;
    ebx = Pop32();
    if (edi == 0) goto L_008D39CB;
    self = a8;
    esi = esi - edx;
    edi = Pop32();
    At<uint32_t>(self) = esi;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D39CB:
    eax = At<uint32_t>((self + 0x48));
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 8));
    self = a10;
    edi = Pop32();
    At<uint32_t>(self) = eax;
    eax = (eax ^ eax);
    esi = Pop32();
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
// @lift 008D39E0 branches=2 indirect=0 residual=3 this=ecx args=1
uint32_t table_dispatch_008D39E0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0x44));
    if (eax != At<uint32_t>((self + 0x54))) goto L_008D3A02;
    eax = At<uint32_t>((self + 0x4c));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x14));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    self = At<uint32_t>((self + 0xc));
    self = (self + a0);
    if ((CarryFlag()||ZeroFlag())) goto L_008D3A02;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008D3A02:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3A10 branches=1 indirect=0 residual=1 args=1
uint32_t table_dispatch_008D3A10(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    int64_t _p;

    eax = returnAddress;
    ecx = At<uint32_t>((eax + 0x14));
    edx = a0;
    esi = At<uint32_t>((eax + 0x30));
    _p = ((int64_t)(int32_t)(esi) * ecx);
    esi = (uint32_t)_p;
    At<uint32_t>((eax + 0xc)) = edx;
    if ((CarryFlag()||ZeroFlag())) goto L_008D3A38;
    esi = (esi ^ esi);
    _p = ((int64_t)(int32_t)(ecx) * edx);
    ecx = (uint32_t)_p;
    At<uint32_t>((eax + 0x50)) = esi;
    At<uint32_t>((eax + 0x54)) = esi;
    At<uint32_t>((eax + 0x4c)) = ecx;
    L_008D3A38:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3A40 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3A40()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3A50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3A50()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3A60 branches=8 indirect=0 residual=9 this=ecx args=6
uint32_t table_dispatch_008D3A60(uint32_t self, uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    int64_t _p;
    uint64_t _n;
    uint32_t _d;
    uint32_t loc_m8;
    uint32_t loc_m4;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0xc));
    At<uint32_t>((self + 0x10)) = eax;
    eax = a0;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    At<uint32_t>(StackPointer()) = 0;
    At<uint8_t>((StackPointer() + 0x10)) = 0;
    if ((eax & eax) == 0) goto L_008D3C33;
    self = self;
    if (!ZeroFlag()) goto L_008D3C2F;
    esi = At<uint32_t>((self + 0x14));
    ebx = At<uint32_t>((self + 0x30));
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * ebx);
    eax = (uint32_t)_p;
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    eax = At<uint32_t>((self + 0xc));
    _p = ((int64_t)(int32_t)(eax) * esi);
    eax = (uint32_t)_p;
    eax = eax + At<uint32_t>((self + 0x40));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x48));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = a1;
    eax = At<uint32_t>((self + 0xc));
    At<uint32_t>((StackPointer() + 0x14)) = edi;
    edx = edi;
    edx = (edx + eax);
    ebx = (ebx - eax);
    edi = ebx;
    At<uint32_t>((StackPointer() + 0x14)) = ebx;
    ebx = At<uint32_t>((self + 0x48));
    eax = At<uint32_t>((self + 8));
    edx = esi;
    _p = ((int64_t)(int32_t)(edx) * edi);
    edx = (uint32_t)_p;
    eax = (eax + ebx);
    edx = (edx + StackFrameBase());
    eax = eax - StackFrameBase();
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = eax;
    At<uint32_t>((StackPointer() + 0x14)) = edi;
    eax = At<uint32_t>((self + 0x44));
    if (eax != At<uint32_t>((self + 0x54))) goto L_008D3B23;
    eax = At<uint32_t>((self + 0x4c));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edx = At<uint32_t>((self + 0xc));
    esi = (edx + (edi * 1));
    eax = (eax - edx);
    edi = eax;
    At<uint8_t>((StackPointer() + 0x20)) = 1;
    At<uint32_t>((StackPointer() + 0x14)) = edi;
    L_008D3B23:
    edx = At<uint32_t>(self);
    eax = At<uint32_t>((self + 0x24));
    edx = (edx + StackFrameBase());
    eax = eax - 1;
    if (eax == 1) goto L_008D3B82;
    eax = eax - 1;
    if (eax != 1) goto L_008D3BD2;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    if ((edi & edi) == 0) goto L_008D3BD2;
    esi = loc_m8;
    esi = (esi + esi);
    eax = (eax ^ eax);
    self = self;
    ebx = At<uint32_t>((self + 0x1c));
    _p = ((int64_t)(int32_t)(ebx) * loc_m4);
    ebx = (uint32_t)_p;
    ebx = (ebx + eax);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>((edx + (ebx * 2))) & 0xFFFFu);
    eax = (eax + 1);
    At<uint16_t>((esi + (StackFrameBase() * 1))) = (ebx & 0xFFFFu);
    eax = loc_m4;
    eax = (eax + 1);
    esi = (esi + 2);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    goto L_008D3BD2;
    L_008D3B82:
    esi = (esi ^ esi);
    if ((edi & edi) == 0) goto L_008D3BD2;
    ebx = loc_m8;
    ebx = (ebx + ebx);
    edi = edi;
    eax = (eax ^ eax);
    edi = At<uint32_t>((self + 0x1c));
    _p = ((int64_t)(int32_t)(edi) * esi);
    edi = (uint32_t)_p;
    edi = (edi + eax);
    edi = At<uint8_t>((edi + (edx * 1)));
    edi = (edi & ~0xFFFFu) | (((edi & 0xFFFFu) - (StackFrameBase() & 0xFFFFu)) & 0xFFFFu);
    _p = ((int64_t)(int16_t)((edi & 0xFFFFu)) * (int16_t)((StackFrameBase() & 0xFFFFu)));
    edi = (edi & ~0xFFFFu) | ((uint32_t)_p & 0xFFFFu);
    eax = (eax + 1);
    At<uint16_t>((ebx + (StackFrameBase() * 1))) = (edi & 0xFFFFu);
    edi = loc_m4;
    esi = (esi + 1);
    ebx = (ebx + 2);
    L_008D3BD2:
    eax = At<uint32_t>((self + 0x30));
    At<uint32_t>((self + 0xc)) = (At<uint32_t>((self + 0xc)) + edi);
    At<uint32_t>((StackPointer() + 0x24)) = (a1 - edi);
    At<uint32_t>((StackPointer() + 0x10)) = (loc_m8 + edi);
    if (At<uint32_t>((self + 0x2c)) == 0) goto L_008D3C21;
    esi = At<uint32_t>((self + 0x48));
    At<uint32_t>((self + 0x44)) = (At<uint32_t>((self + 0x44)) + 1);
    edx = At<uint32_t>((self + 0x28));
    At<uint32_t>((self + 0xc)) = edx;
    eax = (eax - edx);
    _p = ((int64_t)(int32_t)(eax) * At<uint32_t>((self + 0x14)));
    eax = (uint32_t)_p;
    eax = eax + At<uint32_t>((self + 0x40));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x40)) = edx;
    eax = a5;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 2);
    goto L_008D3C2F;
    L_008D3C21:
    eax = a5;
    At<uint32_t>((self + 0xc)) = 0;
    At<uint32_t>(eax) = (At<uint32_t>(eax) | 1);
    L_008D3C2F:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    L_008D3C33:
    edx = a3;
    eax = At<uint32_t>(StackPointer());
    At<uint32_t>(edx) = eax;
    self = At<uint32_t>((self + 0xc));
    edx = a4;
    At<uint32_t>(edx) = self;
    eax = (eax ^ eax);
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
// @lift 008D3C50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3C50()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3C60 branches=0 indirect=0 residual=0 args=4
uint32_t table_dispatch_008D3C60(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;

    eax = a3;
    At<uint32_t>(eax) = 0x58;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3C70 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3C70()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3C80 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D3C80()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3EA0 branches=3 indirect=0 residual=5 args=7
uint32_t table_dispatch_008D3EA0(uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;
    int64_t _p;

    (void)_d; // written only
    (void)_n; // written only
    eax = a3;
    ecx = a1;
    edx = a0;
    esi = a0;
    ecx = StackFrameBase();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network__member_008D3CA0(esi, edx, ecx, eax, esi);
    ecx = (ecx ^ ecx);
    if (eax != ecx) goto L_008D3F69;
    edx = At<uint32_t>((esi + 0x20));
    eax = a4;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((esi + 0x1c));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((esi + 0x18));
    At<uint32_t>((eax + 8)) = edx;
    edx = At<uint32_t>((esi + 0x28));
    At<uint32_t>((eax + 0xc)) = edx;
    edx = At<uint32_t>((esi + 0x2c));
    At<uint32_t>((eax + 0x10)) = edx;
    eax = a5;
    edx = a6;
    At<uint32_t>(eax) = 0x58;
    At<uint32_t>(edx) = 0x58;
    eax = At<uint32_t>((esi + 0x2c));
    At<uint32_t>((esi + 0x10)) = ecx;
    At<uint32_t>((esi + 0xc)) = ecx;
    At<uint32_t>((esi + 0x44)) = ecx;
    if (!ZeroFlag()) goto L_008D3F18;
    eax = At<uint32_t>((esi + 0x20));
    goto L_008D3F19;
    L_008D3F18:
    eax = (eax + 1);
    L_008D3F19:
    At<uint32_t>((esi + 0x30)) = eax;
    eax = At<uint32_t>((esi + 4));
    ebx = At<uint32_t>((esi + 8));
    eax = eax - ebx;
    edx = (edx ^ edx);
    At<uint32_t>((esi + 0x54)) = ecx;
    At<uint32_t>((esi + 0x50)) = ecx;
    ecx = At<uint32_t>((esi + 0x14));
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edx = StackFrameBase();
    edx = (edx - ebx);
    At<uint32_t>((esi + 0x4c)) = edx;
    edi = eax;
    eax = At<uint32_t>((esi + 0x30));
    _p = ((int64_t)(int32_t)(edi) * ecx);
    edi = (uint32_t)_p;
    _p = ((int64_t)(int32_t)(eax) * ecx);
    eax = (uint32_t)_p;
    At<uint32_t>((esi + 0x48)) = edi;
    if (edx < eax) goto L_008D3F65;
    edx = At<uint32_t>((esi + 0x28));
    _p = ((int64_t)(int32_t)(edx) * ecx);
    edx = (uint32_t)_p;
    At<uint32_t>((esi + 0x4c)) = edx;
    eax = eax - edx;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((esi + 0x54)) = 1;
    At<uint32_t>((esi + 0x50)) = edx;
    L_008D3F65:
    edi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    L_008D3F69:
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
// @lift 008D3F70 branches=3 indirect=0 residual=1 this=xmm0 args=2
uint32_t table_dispatch_008D3F70(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = a0;
    esi = a1;
    edx = (edx ^ edx);
    goto L_008D3F80;
    L_008D3F80:
    ecx = At<uint32_t>((esi + (edx * 4)));
    xmm0.f32[0] = At<float>(((esi + (edx * 4)) + 0x10));
    if ((ecx & ecx) == 0) goto L_008D4055;
    xmm1.f32[0] = At<float>(ecx);
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    if (!ZeroFlag()) goto L_008D3FE4;
    At<float>(eax) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    goto L_008D4046;
    L_008D3FE4:
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(eax));
    At<float>(eax) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 4)));
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 8)));
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0xc)));
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x10)));
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x14)));
    L_008D4046:
    edx = (edx + 1);
    At<float>((eax + 0x14)) = xmm1.f32[0];
    if (edx < 4) goto L_008D3F80;
    L_008D4055:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4060 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D4060(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0x226d4;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4070 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4070()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4080 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4080()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D40A0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D40A0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d40b8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D40F0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D40F0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d4108, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D4220 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D4220()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D4240 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D4240(uint32_t)
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8d4266, 0x8d4252, esi, 0, 0x226d4, esi);
    return {};
}
// @lift 008D42E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D42E0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D42F0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D42F0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4300 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4300()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4310 branches=0 indirect=0 residual=2 args=1
uint32_t table_dispatch_008D4310(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint64_t _p;
    uint32_t returnAddress;

    (void)_p; // written only
    ecx = a0;
    eax = 0x24924925;
    _p = ((uint64_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    esi = returnAddress;
    At<uint32_t>((esi + 8)) = ecx;
    ecx = ecx - edx;
    ecx = (1 >> 4);
    ecx = ecx + edx;
    ecx = (3 >> 4);
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    At<uint32_t>((esi + 0xc)) = ecx;
    At<uint32_t>((esi + 0x5c)) = 0;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4340 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4340()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4350 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4350()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4360 branches=10 indirect=0 residual=3 args=6
uint32_t table_dispatch_008D4360(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    int64_t _p;
    uint32_t loc_m1C;

    eax = a0;
    esi = (esi ^ esi);
    At<uint32_t>((StackPointer() + 0x2c)) = eax;
    eax = returnAddress;
    At<uint32_t>((StackPointer() + 4)) = esi;
    if ((eax & eax) == 0) goto L_008D4557;
    edi = a1;
    goto L_008D4390;
    L_008D4390:
    ecx = At<uint32_t>((eax + 8));
    if (At<uint32_t>((eax + 0x5c)) != 0) goto L_008D450C;
    edx = At<uint32_t>((eax + 0xc));
    ecx = At<uint32_t>(eax);
    edi = ((edx + (ecx * 1)) + 0x60);
    edx = (edx & ~0xFFu) | (At<uint8_t>(edi) & 0xFFu);
    ecx = (edx & 0xFFu);
    ecx = (ecx & 0xf);
    esi = 1;
    esi = (esi & ~0xFFFFu) | (((ecx & 0xFFu) << 2) & 0xFFFFu);
    edx = (edx & ~0xFFu) | ((4 >> 1) & 0xFFu);
    edx = (edx & 0xFFu);
    //? _r_edi = flags_inc_m(c, _r_edi, 4, 16u);
    ebx = edx;
    esi = (esi ^ esi);
    ecx = ecx;
    L_008D43D0:
    ecx = (ecx & ~0xFFu) | (At<uint8_t>(edi) & 0xFFu);
    edx = (edx & ~0xFFu) | ((ecx & 0xFFu) & 0xFFu);
    edx = (edx & ~0xFFu) | ((4 >> 1) & 0xFFu);
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) & 0xf) & 0xFFu);
    edx = (edx & 0xFFu);
    ecx = (ecx & 0xFFu);
    At<uint16_t>(((StackPointer() + (esi * 2)) + 0x14)) = (edx & 0xFFFFu);
    At<uint16_t>(((StackPointer() + (esi * 2)) + 0x16)) = (ecx & 0xFFFFu);
    esi = (esi + 2);
    edi = (edi + 1);
    if (esi < 0xe) goto L_008D43D0;
    ecx = (ecx ^ ecx);
    L_008D43F5:
    edx = At<uint16_t>(((StackPointer() + (ecx * 2)) + 0x14));
    edx = (edx + 0xfffffff0);
    At<uint16_t>(((StackPointer() + (ecx * 2)) + 0x14)) = (edx & 0xFFFFu);
    edx = At<uint16_t>(((StackPointer() + (ecx * 2)) + 0x16));
    edx = (edx + 0xfffffff0);
    At<uint16_t>(((StackPointer() + (ecx * 2)) + 0x16)) = (edx & 0xFFFFu);
    ecx = (ecx + 2);
    if (ecx < 0xe) goto L_008D43F5;
    ecx = (uint32_t)(int32_t)(int16_t)((StackFrameBase() & 0xFFFFu));
    edx = (edx ^ edx);
    esi = (uint32_t)(int32_t)(int16_t)((ebx & 0xFFFFu));
    At<uint32_t>((StackPointer() + 0x34)) = ecx;
    edi = (eax + 0x42);
    L_008D4432:
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((StackPointer() + (edx * 2)) + 0x14)) );
    _p = ((int64_t)(int32_t)(ecx) * a0);
    ecx = (uint32_t)_p;
    ebx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((eax + (esi * 4)) + 0x1c)) );
    _p = ((int64_t)(int32_t)(ebx) * StackFrameBase());
    ebx = (uint32_t)_p;
    ecx = (0xb << 4);
    ecx = ecx + ebx;
    ebx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((eax + (esi * 4)) + 0x1e)) );
    _p = ((int64_t)(int32_t)(ebx) * StackFrameBase());
    ebx = (uint32_t)_p;
    ecx = ((ecx + (ebx * 1)) + 0x400);
    ecx = ((uint32_t)((int32_t)0xb >> 4));
    if ((int32_t)ecx <= (int32_t)0x7fff) goto L_008D4472;
    ecx = 0x7fff;
    goto L_008D447F;
    L_008D4472:
    if ((SignFlag()==OverflowFlag())) goto L_008D447F;
    ecx = 0xffff8000;
    L_008D447F:
    At<uint16_t>((edi + 0xfffffffe)) = (ecx & 0xFFFFu);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>((eax + 0x3c)) & 0xFFFFu);
    At<uint16_t>((eax + 0x3e)) = (ebx & 0xFFFFu);
    ebx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((StackPointer() + (edx * 2)) + 0x16)) );
    _p = ((int64_t)(int32_t)(ebx) * a0);
    ebx = (uint32_t)_p;
    At<uint16_t>((eax + 0x3c)) = (ecx & 0xFFFFu);
    ecx = (uint32_t)(int32_t)(int16_t)((ecx & 0xFFFFu));
    _p = ((int64_t)(int32_t)(StackFrameBase()) * ecx);
    ecx = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(((eax + (esi * 4)) + 0x1e)) );
    ebx = (0xb << 4);
    ebx = ebx + StackFrameBase();
    _p = ((int64_t)(int32_t)(ecx) * StackFrameBase());
    ecx = (uint32_t)_p;
    ecx = ((ebx + (ecx * 1)) + 0x400);
    ecx = ((uint32_t)((int32_t)0xb >> 4));
    ecx = 0x7fff;
    goto L_008D44DB;
    ecx = 0xffff8000;
    L_008D44DB:
    At<uint16_t>(edi) = (ecx & 0xFFFFu);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>((eax + 0x3c)) & 0xFFFFu);
    edx = (edx + 2);
    edi = (edi + 4);
    At<uint16_t>((eax + 0x3e)) = (ebx & 0xFFFFu);
    At<uint16_t>((eax + 0x3c)) = (ecx & 0xFFFFu);
    if (edx < 0xe) goto L_008D4432;
    At<uint32_t>((eax + 0xc)) = (At<uint32_t>((eax + 0xc)) + 8);
    edi = a2;
    esi = loc_m1C;
    At<uint32_t>((eax + 0x5c)) = 0xe;
    L_008D450C:
    ecx = a1;
    edx = At<uint32_t>((eax + 0x5c));
    if (edx > ecx) {
    edx = ecx;
    }
    ecx = (ecx ^ ecx);
    if ((edx & edx) == 0) goto L_008D453B;
    edi = edi;
    ebx = ecx;
    ebx = (ebx - At<uint32_t>((eax + 0x5c)));
    ecx = (ecx + 1);
    ebx = (ebx & ~0xFFFFu) | (At<uint16_t>(((eax + (ebx * 2)) + 0x5c)) & 0xFFFFu);
    At<uint16_t>((StackFrameBase() + (esi * 2))) = (ebx & 0xFFFFu);
    esi = (esi + 1);
    At<uint32_t>((StackPointer() + 0x10)) = esi;
    L_008D453B:
    At<uint32_t>((eax + 0x5c)) = (At<uint32_t>((eax + 0x5c)) - edx);
    At<uint32_t>((eax + 8)) = (At<uint32_t>((eax + 8)) + edx);
    At<uint32_t>((StackPointer() + 0x38)) = (a1 - edx);
    if (!ZeroFlag()) goto L_008D4390;
    goto L_008D4554;
    ecx = a5;
    At<uint32_t>(ecx) = (At<uint32_t>(ecx) | 1);
    L_008D4554:
    ebx = Pop32();
    edi = Pop32();
    L_008D4557:
    edx = a3;
    ecx = a4;
    At<uint32_t>(edx) = esi;
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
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
// @lift 008D4570 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4570()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D47C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D47C0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D47D0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D47D0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D47F0 branches=1 indirect=0 residual=2 this=ecx args=1
uint32_t table_dispatch_008D47F0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = a0;
    At<uint32_t>((self + 0x54)) = (At<uint32_t>((self + 0x54)) + eax);
    esi = At<uint32_t>((self + 0x44));
    if (At<uint32_t>((self + 0x54)) < esi) goto L_008D481C;
    edx = At<uint32_t>((self + 0x3c));
    eax = At<uint32_t>((self + 0x58));
    At<uint32_t>((self + 0x5c)) = (At<uint32_t>((self + 0x5c)) + 1);
    eax = (eax - edx);
    At<uint32_t>((self + 0x54)) = edx;
    eax = eax + esi;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((self + 0x50));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((self + 0x58)) = edx;
    L_008D481C:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4820 branches=6 indirect=0 residual=6 this=ecx args=8
uint32_t table_dispatch_008D4820(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    eax = At<uint32_t>((self + 0x44));
    if (At<uint32_t>((self + 0x5c)) != 0) goto L_008D485B;
    edx = At<uint32_t>((self + 8));
    edx = (edx + At<uint32_t>(self));
    eax = a0;
    edx = (edx + At<uint32_t>((self + 0x54)));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 8));
    edx = (edx + At<uint32_t>((self + 0x54)));
    eax = a2;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x44));
    edx = edx - At<uint32_t>((self + 0x54));
    eax = a1;
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D485B:
    self = a0;
    edx = a2;
    eax = a1;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    edx = At<uint32_t>((self + 0x4c));
    if (edx == 0) goto L_008D48AB;
    if (At<uint32_t>((self + 0x30)) > 0) goto L_008D48AB;
    eax = a0;
    self = a2;
    edx = a1;
    At<uint32_t>(eax) = 0;
    At<uint32_t>(self) = 0;
    At<uint32_t>(edx) = 0;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D48AB:
    eax = At<uint32_t>((self + 0x48));
    eax = eax + At<uint32_t>((self + 0x38));
    edx = (edx ^ edx);
    edi = At<uint32_t>((self + 0x50));
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ebx = At<uint32_t>((self + 8));
    eax = At<uint32_t>((self + 0x58));
    eax = eax + At<uint32_t>((self + 0x54));
    esi = (ebx + (edx * 1));
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = edi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = At<uint32_t>(self);
    edi = a0;
    edx = (edx + ebx);
    eax = (eax + edx);
    At<uint32_t>(edi) = eax;
    eax = At<uint32_t>((self + 8));
    eax = (eax + At<uint32_t>((self + 0x54)));
    edi = a2;
    At<uint32_t>(edi) = eax;
    if (esi < edx) goto L_008D490B;
    if ((CarryFlag()||ZeroFlag())) goto L_008D48F7;
    esi = esi - edx;
    edx = a1;
    edi = Pop32();
    At<uint32_t>(edx) = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D48F7:
    eax = At<uint32_t>((self + 0x5c));
    if ((CarryFlag()||ZeroFlag())) goto L_008D490B;
    self = a4;
    edi = Pop32();
    eax = (eax ^ eax);
    esi = Pop32();
    At<uint32_t>(self) = eax;
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D490B:
    eax = At<uint32_t>((self + 8));
    eax = (eax - edx);
    eax = eax + At<uint32_t>((self + 0x50));
    self = a7;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(self) = eax;
    ebx = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D4920 branches=2 indirect=0 residual=1
uint32_t table_dispatch_008D4920()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = returnAddress;
    ecx = At<uint32_t>((eax + 0x4c));
    if (ecx != At<uint32_t>((eax + 0x5c))) goto L_008D493A;
    edx = At<uint32_t>((eax + 0x38));
    edx = (edx + At<uint32_t>((eax + 0xc)));
    if ((CarryFlag()||ZeroFlag())) goto L_008D493A;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008D493A:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4940 branches=0 indirect=0 residual=4 this=ecx args=1
uint32_t table_dispatch_008D4940(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint64_t _p;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    self = returnAddress;
    esi = a0;
    eax = 0xcccccccd;
    _p = ((uint64_t)eax * esi);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    eax = At<uint32_t>((self + 0x44));
    edx = (9 >> 4);
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((self + 0xc)));
    edx = (uint32_t)_p;
    ebx = (ebx ^ ebx);
    At<uint32_t>((self + 0x28)) = esi;
    At<uint32_t>((self + 0x38)) = edx;
    At<uint32_t>((self + 0x4c)) = ebx;
    At<uint32_t>((self + 0x48)) = ebx;
    At<uint32_t>((self + 0x54)) = edx;
    At<uint32_t>((self + 0x5c)) = ebx;
    At<uint32_t>((self + 0x58)) = ebx;
    eax = At<uint32_t>((self + 0x20));
    eax = eax + esi;
    esi = 0x280;
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    esi = Pop32();
    At<uint32_t>((self + 0x68)) = ebx;
    At<uint16_t>((self + 0x71)) = (ebx & 0xFFFFu);
    At<uint8_t>((self + 0x70)) = 1;
    eax = (eax ^ eax);
    ebx = Pop32();
    At<uint32_t>((self + 0x6c)) = edx;
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D49A0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D49A0()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D49B0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D49B0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D49C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D49C0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D49D0 branches=2 indirect=0 residual=0 this=ecx args=4
uint32_t table_dispatch_008D49D0(uint32_t self, uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;
    int64_t _p;

    self = returnAddress;
    if (At<uint32_t>(self) != 0x46534e42) goto L_008D4A08;
    if (At<uint32_t>((self + 8)) != 0x34315349) goto L_008D4A08;
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((self + 0x16)) & 0xFFFFu);
    self = At<uint8_t>((self + 0x17));
    edx = a3;
    eax = (eax & ~0xFFFFu) | ((8 << 2) & 0xFFFFu);
    eax = (eax & 0xFFFFu);
    eax = (eax | self);
    _p = ((int64_t)(int32_t)(eax) * 0x780);
    eax = (uint32_t)_p;
    eax = eax + 0x74;
    At<uint32_t>(edx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008D4A08:
    eax = 0x80000009;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4A10 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4A10()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4A20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D4A20()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D5160 branches=3 indirect=0 residual=1 this=xmm0 args=2
uint32_t table_dispatch_008D5160(uint32_t, uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = a0;
    esi = a1;
    edx = (edx ^ edx);
    L_008D5170:
    ecx = At<uint32_t>((esi + (edx * 4)));
    xmm0.f32[0] = At<float>(((esi + (edx * 4)) + 0x10));
    if ((ecx & ecx) == 0) goto L_008D5256;
    xmm1.f32[0] = At<float>(ecx);
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    if (!ZeroFlag()) goto L_008D51E5;
    At<float>(eax) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    At<float>((eax + 0x14)) = xmm1.f32[0];
    edi = At<uint32_t>((ecx + 0x18));
    At<uint32_t>((eax + 0x18)) = edi;
    ecx = At<uint32_t>((ecx + 0x1c));
    At<uint32_t>((eax + 0x1c)) = ecx;
    goto L_008D524C;
    L_008D51E5:
    xmm1.f32[0] = (xmm1.f32[0] + At<float>(eax));
    At<float>(eax) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 4));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 4)));
    At<float>((eax + 4)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 8));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 8)));
    At<float>((eax + 8)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0xc));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0xc)));
    At<float>((eax + 0xc)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x10));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x10)));
    At<float>((eax + 0x10)) = xmm1.f32[0];
    xmm1.f32[0] = At<float>((ecx + 0x14));
    xmm1.f32[0] = (xmm1.f32[0] * xmm0.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] + At<float>((eax + 0x14)));
    At<float>((eax + 0x14)) = xmm1.f32[0];
    L_008D524C:
    edx = (edx + 1);
    if (edx < 4) goto L_008D5170;
    L_008D5256:
    edi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008D5260 branches=0 indirect=0 residual=0 args=5
uint32_t table_dispatch_008D5260(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;

    eax = a4;
    At<uint32_t>(eax) = 0xac;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D5270 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D5270()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D5280 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D5280()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D52A0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D52A0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d52b8, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D5300 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D5300(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d5318, eax, 0xffffffff, edi, esi);
    return eax;
}
// @lift 008D5360 branches=0 indirect=1 residual=0 this=xmm0 args=4
uint32_t table_dispatch_008D5360(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x8d55ce, ecx, 0x8d5569, ecx, 0x8d5544, ecx, 0x8d54ee, 0x8d54c6, 0x8d5449, ecx, 0x8d53f8, ecx, 0x8d53a2, eax, 0x8d5399, edx, 0xffffffff, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008D56B0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008D56B0()
{
    uint32_t ecx;

    VCall(g_9431A4, ecx, ecx);
    return {};
}
// @lift 008D56D0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008D56D0(uint32_t)
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9430C0, ecx, 0, 0, 0, 0x8d56e2, esi, 0, 0xac, esi);
    return {};
}
// @lift 008D60A4 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D60A4()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m10;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    ecx = loc_m10;
    WriteFsDword(0, ecx);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 008D6D00 branches=0 indirect=1 residual=0
uint32_t nus3_nsvo_is_ready_008D6D00()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx);
    return {};
}
// @lift 008D94E0 branches=0 indirect=1 residual=0
uint32_t audio_resource_count_by_id_008D94E0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9431C0, ecx, eax, StackFrameBase(), 0x8d9502, eax, 0xffffffff, edi, esi, ebx, ecx);
    return eax;
}
// @lift 008D96C0 branches=0 indirect=1 residual=0 this=ecx
uint32_t async_file_request_submit_op3_008D96C0(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_9431C0, self, self, 0x8d975d, eax, 0x8d96db, eax, 0xffffffff, esi);
    return eax;
}
// @lift 008D9780 branches=0 indirect=1 residual=0
uint32_t async_file_request_submit_op2_008D9780()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9431C0, ecx, ecx, 0x8d981b, eax, 0x8d979a, eax, 0xffffffff, esi);
    return eax;
}
// @lift 008D9830 branches=0 indirect=1 residual=0
uint32_t async_file_request_submit_op1_008D9830()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9431C0, ecx, ecx, 0x8d98af, eax, 0x8d984a, eax, 0xffffffff, esi);
    return eax;
}
// @lift 008D98D0 branches=0 indirect=1 residual=0
uint32_t async_file_request_submit_op0_008D98D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_9431C0, ecx, ecx, 0x8d995d, eax, 0x8d98ea, eax, 0xffffffff, esi);
    return eax;
}
// @lift 008D9FE0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D9FE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 4));
    edx = At<uint32_t>((eax + 0x8c));
    ecx = ecx + 4;
    return eax;
}
// @lift 008D9FF0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008D9FF0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 4));
    edx = At<uint32_t>((eax + 0x88));
    ecx = ecx + 4;
    return eax;
}
// @lift 008DA030 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DA030()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 4));
    edx = At<uint32_t>((eax + 0x84));
    ecx = ecx + 4;
    return eax;
}
// @lift 008DA040 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA040(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, ecx, 0x8da04e, esi);
    return {};
}
// @lift 008DA080 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA080()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da08e, esi);
    return {};
}
// @lift 008DA0B0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA0B0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da0be, esi);
    return {};
}
// @lift 008DA0E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA0E0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da0ee, esi);
    return {};
}
// @lift 008DA110 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA110()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, ecx, 0x8da11e, esi);
    return {};
}
// @lift 008DA150 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA150()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da15e, esi);
    return {};
}
// @lift 008DA180 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DA180(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>((self + 0x74)) = eax;
    eax = 1;
    At<uint32_t>((self + 0x78)) = eax;
    At<uint8_t>((self + 0x7c)) = (eax & 0xFFu);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA1A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA1A0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da1ae, esi);
    return {};
}
// @lift 008DA1D0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DA1D0(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>((self + 0x74)) = eax;
    At<uint32_t>((self + 0x78)) = 0;
    At<uint8_t>((self + 0x7c)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA1F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA1F0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, edx, ecx, 0x8da1fe, esi);
    return {};
}
// @lift 008DA230 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA230()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, edx, ecx, 0x8da23e, esi);
    return {};
}
// @lift 008DA270 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA270(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, ecx, 0x8da27e, esi);
    return {};
}
// @lift 008DA2B0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA2B0(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da2be, esi);
    return {};
}
// @lift 008DA2F0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA2F0(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da2fe, esi);
    return {};
}
// @lift 008DA330 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA330(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da33e, esi);
    return {};
}
// @lift 008DA370 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DA370(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da37e, esi);
    return {};
}
// @lift 008DA3B0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA3B0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, 0x8da3be, esi);
    return {};
}
// @lift 008DA3E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA3E0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA400 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA400()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA420 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA420()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA440 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA440()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA480 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DA480(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x7e)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA490 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA490()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA4C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA4C0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA4F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA4F0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DA530 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DA530(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x7f)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA540 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DA540()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((ecx + 4));
    edx = At<uint32_t>((eax + 0x10));
    ecx = ecx + 4;
    return eax;
}
// @lift 008DA560 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DA560()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA570 branches=1 indirect=0 residual=0 this=ecx args=5
uint32_t table_dispatch_008DA570(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    uint32_t returnAddress;

    eax = returnAddress;
    edx = a0;
    At<uint32_t>((self + 0x50)) = eax;
    eax = a3;
    At<uint32_t>((self + 0x40)) = eax;
    eax = a2;
    At<uint32_t>((self + 0x48)) = eax;
    eax = a4;
    At<uint32_t>((self + 0x3c)) = edx;
    edx = a1;
    At<uint32_t>((self + 0x38)) = 0;
    At<uint32_t>((self + 0x44)) = edx;
    if ((eax & eax) == 0) goto L_008DA5CF;
    xmm0.u64[0] = At<uint64_t>(eax);
    xmm0.u64[1] = 0;
    At<double>((self + 0x84)) = xmm0.f64[0];
    xmm0.u64[0] = At<uint64_t>((eax + 8));
    xmm0.u64[1] = 0;
    At<double>((self + 0x8c)) = xmm0.f64[0];
    xmm0.u64[0] = At<uint64_t>((eax + 0x10));
    xmm0.u64[1] = 0;
    At<double>((self + 0x94)) = xmm0.f64[0];
    At<uint8_t>((self + 0x80)) = 1;
    L_008DA5CF:
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA5E0 branches=1 indirect=0 residual=0 this=ecx args=5
uint32_t table_dispatch_008DA5E0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    uint32_t returnAddress;

    eax = returnAddress;
    edx = a0;
    At<uint32_t>((self + 0x38)) = eax;
    eax = a3;
    At<uint32_t>((self + 0x40)) = eax;
    eax = a2;
    At<uint32_t>((self + 0x48)) = eax;
    eax = a4;
    At<uint32_t>((self + 0x3c)) = edx;
    edx = a1;
    At<uint32_t>((self + 0x50)) = 0xffffffff;
    At<uint32_t>((self + 0x44)) = edx;
    if ((eax & eax) == 0) goto L_008DA63F;
    xmm0.u64[0] = At<uint64_t>(eax);
    xmm0.u64[1] = 0;
    At<double>((self + 0x84)) = xmm0.f64[0];
    xmm0.u64[0] = At<uint64_t>((eax + 8));
    xmm0.u64[1] = 0;
    At<double>((self + 0x8c)) = xmm0.f64[0];
    xmm0.u64[0] = At<uint64_t>((eax + 0x10));
    xmm0.u64[1] = 0;
    At<double>((self + 0x94)) = xmm0.f64[0];
    At<uint8_t>((self + 0x80)) = 1;
    L_008DA63F:
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DA650 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DA650()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8da9a1, 0x8da98f, 0x8da955, eax, g_8DA010, esi, 0x8da8f9, edx, edx, edx, 0x8da8d9, eax, 0x8da8cc, edx, 0x8da8a4, 0x8da894, 0x8da881, ecx, eax, 0x8da850, 0x8da839, edx, ecx, edx, ecx, 0x8da81c, ecx, edx, ecx, ebx, 0x8da7f7, eax, 0x8da7e1, 0x8da7ba, 0x8da763, eax, edx, ecx, ebx, eax, g_8DA010, esi, 0x8da720, edx, ecx, ebx, g_8DA010, esi, 0x8da6cf, eax, ebx, edx, g_8DA010, esi, edi, StackFrameBase(), esi, ebx);
    return eax;
}
// @lift 008DAAA0 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008DAAA0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    edx = At<uint32_t>((self + 0x90));
    if (!ZeroFlag()) goto L_008DAAB2;
    eax = 0x80000000;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008DAAB2:
    eax = returnAddress;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x94));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0x98));
    At<uint32_t>((eax + 8)) = edx;
    self = At<uint32_t>((self + 0x9c));
    At<uint32_t>((eax + 0xc)) = self;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DAED0 branches=0 indirect=0 residual=0 args=2
uint32_t table_dispatch_008DAED0(uint32_t, uint32_t a1)
{
    uint32_t eax;

    eax = a1;
    At<uint32_t>(eax) = 0;
    eax = 0x80000011;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DAEF0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DAEF0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, ecx, eax, 0x8dafdd, edx, ecx, 0x8dafc6, ecx, eax, 0x8dafaf, edx, ecx, 0x8daf98, ecx, eax, 0x8daf81, edx, ecx, 0x8daf6a, ecx, eax, 0x8daf53, edx, ecx, 0x8daf3c, ecx, eax, 0x8daf25, 0x8daf1a, edx, ecx, esi);
    return eax;
}
// @lift 008DB030 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DB030()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8db0b1, 0x8db0a6, 0x8db09b, 0x8db090, 0x8db085, 0x8db07a, 0x8db06f, 0x8db066, 0x8db059, 0x8db04e, esi);
    return {};
}
// @lift 008DB100 branches=24 indirect=0 residual=18 this=ecx
uint32_t table_dispatch_008DB100(uint32_t self)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint32_t _jt;
    double fp0;

    if (At<uint32_t>((self + 0x60)) != 0) goto L_008DB10E;
    eax = 0x80000011;
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_008DB10E:
    edx = At<uint32_t>((self + 0x60));
    ebx = At<uint32_t>((edx + 0xc));
    esi = (esi ^ esi);
    eax = (edx + 0x10);
    edx = returnAddress;
    if ((ebx & ebx) == 0) goto L_008DB15C;
    L_008DB123:
    if (((ebx & 0xFFu) & 1) == 0) goto L_008DB157;
    if (esi > 5) goto L_008DB157;
    _jt = At<uint32_t>(((esi * 4) + g_8DB1AC));
    if (_jt==g_8DB134) goto L_008DB134;
    if (_jt==g_8DB13A) goto L_008DB13A;
    if (_jt==g_8DB141) goto L_008DB141;
    if (_jt==g_8DB148) goto L_008DB148;
    if (_jt==g_8DB14F) goto L_008DB14F;
    if (_jt==g_8DB154) goto L_008DB154;
    if (_jt==g_8DB182) goto L_008DB182;
    if (_jt==g_8DB189) goto L_008DB189;
    if (_jt==g_8DB190) goto L_008DB190;
    if (_jt==g_8DB197) goto L_008DB197;
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008DB134:
    fp0 = At<float>(eax);
    At<float>(edx) = fp0;
    goto L_008DB154;
    L_008DB13A:
    fp0 = At<float>(eax);
    At<float>((edx + 4)) = fp0;
    goto L_008DB154;
    L_008DB141:
    fp0 = At<float>(eax);
    At<float>((edx + 0xc)) = fp0;
    goto L_008DB154;
    L_008DB148:
    fp0 = At<float>(eax);
    At<float>((edx + 8)) = fp0;
    goto L_008DB154;
    L_008DB14F:
    fp0 = At<float>(eax);
    At<float>((edx + 0x10)) = fp0;
    L_008DB154:
    eax = eax + 4;
    L_008DB157:
    esi = esi + 1;
    ebx = (1 >> 4);
    if (!ZeroFlag()) goto L_008DB123;
    L_008DB15C:
    if (At<uint32_t>((self + 0x64)) == 0) goto L_008DB1A4;
    esi = At<uint32_t>((self + 0x64));
    self = At<uint32_t>((esi + 0xc));
    eax = (esi + 0x10);
    esi = (esi ^ esi);
    if ((self & self) == 0) goto L_008DB1A4;
    L_008DB171:
    if (((self & 0xFFu) & 1) == 0) goto L_008DB19F;
    if (esi > 3) goto L_008DB19F;
    _jt = At<uint32_t>(((esi * 4) + g_8DB1C4));
    if (_jt==g_8DB182) goto L_008DB182;
    if (_jt==g_8DB189) goto L_008DB189;
    if (_jt==g_8DB190) goto L_008DB190;
    if (_jt==g_8DB197) goto L_008DB197;
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008DB182:
    fp0 = At<float>(eax);
    At<float>((edx + 0x14)) = fp0;
    goto L_008DB19C;
    L_008DB189:
    fp0 = At<float>(eax);
    At<float>((edx + 0x18)) = fp0;
    goto L_008DB19C;
    L_008DB190:
    fp0 = At<float>(eax);
    At<float>((edx + 0x1c)) = fp0;
    goto L_008DB19C;
    L_008DB197:
    fp0 = At<float>(eax);
    At<float>((edx + 0x20)) = fp0;
    L_008DB19C:
    eax = eax + 4;
    L_008DB19F:
    esi = esi + 1;
    self = (1 >> 4);
    if (!ZeroFlag()) goto L_008DB171;
    L_008DB1A4:
    esi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008DB1E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DB1E0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DB200 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DB200()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DBC00 branches=4 indirect=0 residual=1 args=6
uint32_t table_dispatch_008DBC00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint32_t loc_m0;
    uint32_t loc_m4;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;
    double fp8;
    double fp9;
    double fp10;
    double fp11;
    double fp12;
    double fp13;
    double fp14;
    double fp15;
    double fp16;
    double fp17;
    double fp18;
    double fp19;
    double fp20;
    double fp21;
    double fp22;
    double fp23;

    edx = returnAddress;
    At<uint32_t>((StackPointer() + 4)) = ecx;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    eax = At<uint32_t>((ecx + 0x58));
    if (!ZeroFlag()) goto L_008DBE4A;
    eax = At<uint32_t>((ecx + 0x8c));
    ecx = (edx + (edx * 2));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (edx + (ecx * 4));
    ebx = At<uint32_t>(((ecx + (eax * 1)) + 0xc));
    edi = a0;
    eax = (ebx + (ebx * 2));
    eax = ((eax * 8) + 0x14);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    edi = edi + StackFrameBase();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, edi, esi, ebx);
    edx = loc_m0;
    esi = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(esi, 0, edx);
    eax = At<uint32_t>(StackFrameBase());
    ecx = a4;
    edx = loc_m4;
    eax = (eax + StackFrameBase());
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 4)) = ecx;
    eax = (esi + 0x14);
    ecx = (ecx ^ ecx);
    At<uint32_t>((esi + 8)) = edx;
    At<uint32_t>((esi + 0xc)) = ebx;
    At<uint32_t>((esi + 0x10)) = eax;
    if ((int32_t)ebx < (int32_t)4) goto L_008DBDDF;
    edx = (ebx + 0xfffffffc);
    edx = (2 >> 4);
    ecx = 0x40;
    ecx = (ecx - edi);
    edx = (edx + 1);
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    ecx = 0xfffffff8;
    ecx = (ecx - edi);
    edx = (edx + edx);
    edx = (edx + edx);
    eax = (edi + 8);
    At<uint32_t>((StackPointer() + 0x1c)) = StackFrameBase();
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    At<uint32_t>((StackPointer() + 0x24)) = edx;
    goto L_008DBCD8;
    L_008DBCD0:
    ecx = returnAddress;
    L_008DBCD8:
    edx = At<uint32_t>((esi + 0x10));
    fp0 = At<float>((eax + 0xfffffff8));
    ecx = (ecx + eax);
    At<float>((ecx + (edx * 1))) = fp0;
    edx = At<uint32_t>((esi + 0x10));
    fp1 = At<float>((eax + 0xfffffffc));
    At<float>(((ecx + (edx * 1)) + 4)) = fp1;
    edx = At<uint32_t>((esi + 0x10));
    fp2 = At<float>(eax);
    At<float>(((ecx + (edx * 1)) + 8)) = fp2;
    edx = At<uint32_t>((esi + 0x10));
    fp3 = At<float>((eax + 4));
    At<float>(((ecx + (edx * 1)) + 0xc)) = fp3;
    edx = At<uint32_t>((esi + 0x10));
    fp4 = At<float>((eax + 8));
    At<float>(((ecx + (edx * 1)) + 0x10)) = fp4;
    edx = At<uint32_t>((esi + 0x10));
    fp5 = At<float>((eax + 0xc));
    At<float>(((ecx + (edx * 1)) + 0x14)) = fp5;
    edx = At<uint32_t>((esi + 0x10));
    fp6 = At<float>((eax + 0x10));
    At<float>(((ecx + (edx * 1)) + 0x18)) = fp6;
    edx = At<uint32_t>((esi + 0x10));
    fp7 = At<float>((eax + 0x14));
    At<float>(((ecx + (edx * 1)) + 0x1c)) = fp7;
    edx = At<uint32_t>((esi + 0x10));
    fp8 = At<float>((eax + 0x18));
    At<float>(((ecx + (edx * 1)) + 0x20)) = fp8;
    edx = At<uint32_t>((esi + 0x10));
    fp9 = At<float>((eax + 0x1c));
    At<float>(((ecx + (edx * 1)) + 0x24)) = fp9;
    edx = At<uint32_t>((esi + 0x10));
    fp10 = At<float>((eax + 0x20));
    At<float>(((ecx + (edx * 1)) + 0x28)) = fp10;
    edx = At<uint32_t>((esi + 0x10));
    fp11 = At<float>((eax + 0x24));
    At<float>(((ecx + (edx * 1)) + 0x2c)) = fp11;
    edx = At<uint32_t>((esi + 0x10));
    fp12 = At<float>((eax + 0x28));
    At<float>((edx + (StackFrameBase() * 1))) = fp12;
    edx = At<uint32_t>((esi + 0x10));
    fp13 = At<float>((eax + 0x2c));
    At<float>(((ecx + (edx * 1)) + 0x34)) = fp13;
    edx = At<uint32_t>((esi + 0x10));
    fp14 = At<float>((eax + 0x30));
    At<float>(((ecx + (edx * 1)) + 0x38)) = fp14;
    edx = At<uint32_t>((esi + 0x10));
    fp15 = At<float>((eax + 0x34));
    At<float>(((ecx + (edx * 1)) + 0x3c)) = fp15;
    edx = At<uint32_t>((esi + 0x10));
    fp16 = At<float>((eax + 0x38));
    At<float>(((ecx + (edx * 1)) + 0x40)) = fp16;
    edx = At<uint32_t>((esi + 0x10));
    fp17 = At<float>((eax + 0x3c));
    At<float>(((ecx + (edx * 1)) + 0x44)) = fp17;
    fp18 = At<float>((eax + 0x40));
    edx = a1;
    edx = (edx + eax);
    At<float>((edx + (StackFrameBase() * 1))) = fp18;
    edx = At<uint32_t>((esi + 0x10));
    fp19 = At<float>((eax + 0x44));
    eax = (eax + 0x60);
    At<uint32_t>((StackPointer() + 0x10)) = (loc_m4 - 1);
    At<float>(((ecx + (edx * 1)) + 0x4c)) = fp19;
    edx = At<uint32_t>((esi + 0x10));
    fp20 = At<float>((eax + 0xffffffe8));
    At<float>(((ecx + (edx * 1)) + 0x50)) = fp20;
    edx = At<uint32_t>((esi + 0x10));
    fp21 = At<float>((eax + 0xffffffec));
    At<float>(((ecx + (edx * 1)) + 0x54)) = fp21;
    edx = At<uint32_t>((esi + 0x10));
    fp22 = At<float>((eax + 0xfffffff0));
    At<float>(((ecx + (edx * 1)) + 0x58)) = fp22;
    edx = At<uint32_t>((esi + 0x10));
    fp23 = At<float>((eax + 0xfffffff4));
    At<float>(((ecx + (edx * 1)) + 0x5c)) = fp23;
    if (ebx != 4) goto L_008DBCD0;
    ecx = a2;
    L_008DBDDF:
    eax = (ecx + (ecx * 2));
    eax = (eax + eax);
    eax = (eax + eax);
    eax = (eax + eax);
    ebx = (ebx - ecx);
    edi = edi;
    L_008DBDF0:
    ecx = At<uint32_t>((esi + 0x10));
    fp0 = At<float>((eax + (edi * 1)));
    At<float>((eax + (ecx * 1))) = fp0;
    edx = At<uint32_t>((esi + 0x10));
    fp1 = At<float>(((eax + (edi * 1)) + 4));
    eax = (eax + 0x18);
    ebx = ebx - 1;
    At<float>(((edx + (eax * 1)) + 0xffffffec)) = fp1;
    ecx = At<uint32_t>((esi + 0x10));
    fp2 = At<float>(((eax + (edi * 1)) + 0xfffffff0));
    At<float>(((ecx + (eax * 1)) + 0xfffffff0)) = fp2;
    edx = At<uint32_t>((esi + 0x10));
    fp3 = At<float>(((eax + (edi * 1)) + 0xfffffff4));
    At<float>(((edx + (eax * 1)) + 0xfffffff4)) = fp3;
    ecx = At<uint32_t>((esi + 0x10));
    fp4 = At<float>(((eax + (edi * 1)) + 0xfffffff8));
    At<float>(((ecx + (eax * 1)) + 0xfffffff8)) = fp4;
    edx = At<uint32_t>((esi + 0x10));
    fp5 = At<float>(((eax + (edi * 1)) + 0xfffffffc));
    At<float>(((edx + (eax * 1)) + 0xfffffffc)) = fp5;
    if (ebx != 1) goto L_008DBDF0;
    eax = loc_m0;
    ecx = At<uint32_t>((eax + 0x58));
    edx = a4;
    edi = Pop32();
    At<uint32_t>((ecx + (edx * 4))) = esi;
    esi = Pop32();
    ecx = eax;
    ebx = Pop32();
    L_008DBE4A:
    eax = At<uint32_t>((ecx + 0x58));
    ecx = At<uint32_t>((eax + (edx * 4)));
    edx = a5;
    At<uint32_t>(edx) = ecx;
    eax = (eax ^ eax);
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
// @lift 008DBEF0 branches=7 indirect=0 residual=1 this=xmm0 args=8
uint32_t table_dispatch_008DBEF0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg _s;
    double fp0;

    At<uint32_t>((StackPointer() + 4)) = ecx;
    if (StackFrameBase() < At<uint32_t>((ecx + 0x44))) goto L_008DBF09;
    eax = 0x80000011;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DBF09:
    eax = At<uint32_t>((ecx + 0x48));
    if (At<uint32_t>((eax + (StackFrameBase() * 4))) != 0) goto L_008DBFB7;
    eax = At<uint32_t>((ecx + 0x80));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (StackFrameBase() + (StackFrameBase() * 2));
    ecx = (edx + (ecx * 4));
    ebx = At<uint32_t>(((ecx + (eax * 1)) + 0xc));
    esi = ((ecx + (eax * 1)) + 8);
    edi = ((ebx * 8) + 0x14);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edi, edi, esi, ebx, ecx);
    if (!ZeroFlag()) goto L_008DBF52;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = 0x80000004;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DBF52:
    edx = At<uint32_t>(esi);
    edx = (edx + esi);
    ecx = (eax + 0x14);
    At<uint32_t>(eax) = edx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 4)) = StackFrameBase();
    At<uint32_t>((eax + 8)) = edi;
    At<uint32_t>((eax + 0xc)) = ebx;
    edx = At<uint32_t>((esi + 8));
    edx = edx + esi;
    ecx = (ecx ^ ecx);
    if ((ebx & ebx) == 0) goto L_008DBFAB;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    L_008DBF75:
    esi = At<uint32_t>((eax + 0x10));
    edi = At<uint32_t>((edx + (ecx * 8)));
    At<uint32_t>((esi + (ecx * 8))) = edi;
    esi = At<uint32_t>((eax + 0x10));
    edi = At<uint32_t>((esi + (ecx * 8)));
    edi = edi - 0;
    esi = (esi + (ecx * 8));
    if (edi == 0) goto L_008DBF9F;
    edi = edi - 1;
    if (edi == 1) goto L_008DBF96;
    At<float>((esi + 4)) = xmm0.f32[0];
    goto L_008DBFA6;
    L_008DBF96:
    fp0 = At<float>(((edx + (ecx * 8)) + 4));
    At<float>((esi + 4)) = fp0;
    goto L_008DBFA6;
    L_008DBF9F:
    edi = At<uint32_t>(((edx + (ecx * 8)) + 4));
    At<uint32_t>((esi + 4)) = edi;
    L_008DBFA6:
    ecx = (ecx + 1);
    if (ecx < ebx) goto L_008DBF75;
    L_008DBFAB:
    edx = a4;
    ecx = At<uint32_t>((edx + 0x48));
    At<uint32_t>((ecx + (StackFrameBase() * 4))) = eax;
    ecx = edx;
    L_008DBFB7:
    edx = At<uint32_t>((ecx + 0x48));
    eax = At<uint32_t>((edx + (StackFrameBase() * 4)));
    ecx = a7;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    ecx = Pop32();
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
// @lift 008DBFD0 branches=15 indirect=0 residual=14 this=xmm0 args=8
uint32_t table_dispatch_008DBFD0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t _jt;
    double fp0;

    At<uint32_t>((StackPointer() + 4)) = ecx;
    if (StackFrameBase() < At<uint32_t>((ecx + 0x3c))) goto L_008DBFE9;
    eax = 0x80000011;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DBFE9:
    eax = At<uint32_t>((ecx + 0x40));
    if (At<uint32_t>((eax + (StackFrameBase() * 4))) != 0) goto L_008DC10B;
    eax = At<uint32_t>((ecx + 0x7c));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (StackFrameBase() + (StackFrameBase() * 2));
    ecx = (edx + (ecx * 4));
    ebx = At<uint32_t>(((ecx + (eax * 1)) + 0xc));
    edi = ((ecx + (eax * 1)) + 8);
    esi = ebx;
    esi = (4 << 4);
    esi = esi + 0x14;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(esi, edi, esi, ebx, ecx);
    if (!ZeroFlag()) goto L_008DC030;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = 0x80000004;
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC030:
    xmm0.u64[0] = static_cast<uint64_t>(g_948C6C);
    xmm0.u64[1] = 0;
    edx = g_948C7C;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C74);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    At<uint32_t>((eax + 0x10)) = edx;
    ecx = At<uint32_t>(edi);
    ecx = (ecx + edi);
    edx = (eax + 0x14);
    At<uint32_t>((eax + 8)) = esi;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = StackFrameBase();
    At<uint32_t>((eax + 0xc)) = ebx;
    At<uint32_t>((eax + 0x10)) = edx;
    esi = At<uint32_t>((edi + 8));
    esi = esi + edi;
    if ((ebx & ebx) == 0) goto L_008DC101;
    ecx = (ecx ^ ecx);
    L_008DC076:
    edx = At<uint32_t>((esi + (ecx * 1)));
    edx = (edx + 0xfffffffe);
    edx = At<uint8_t>((edx + g_8DC150));
    _jt = At<uint32_t>(((edx * 4) + g_8DC124));
    if (_jt==g_8DC08F) goto L_008DC08F;
    if (_jt==g_8DC093) goto L_008DC093;
    if (_jt==g_8DC09A) goto L_008DC09A;
    if (_jt==g_8DC0A1) goto L_008DC0A1;
    if (_jt==g_8DC0A8) goto L_008DC0A8;
    if (_jt==g_8DC0AF) goto L_008DC0AF;
    if (_jt==g_8DC0B6) goto L_008DC0B6;
    if (_jt==g_8DC0BD) goto L_008DC0BD;
    if (_jt==g_8DC0C4) goto L_008DC0C4;
    if (_jt==g_8DC0CB) goto L_008DC0CB;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008DC08F:
    edx = (edx ^ edx);
    goto L_008DC0D0;
    L_008DC093:
    edx = 1;
    goto L_008DC0D0;
    L_008DC09A:
    edx = 2;
    goto L_008DC0D0;
    L_008DC0A1:
    edx = 3;
    goto L_008DC0D0;
    L_008DC0A8:
    edx = 4;
    goto L_008DC0D0;
    L_008DC0AF:
    edx = 5;
    goto L_008DC0D0;
    L_008DC0B6:
    edx = 6;
    goto L_008DC0D0;
    L_008DC0BD:
    edx = 7;
    goto L_008DC0D0;
    L_008DC0C4:
    edx = 9;
    goto L_008DC0D0;
    L_008DC0CB:
    edx = 8;
    L_008DC0D0:
    edi = At<uint32_t>((eax + 0x10));
    At<uint32_t>((ecx + (edi * 1))) = edx;
    edx = At<uint32_t>((eax + 0x10));
    At<uint32_t>(((ecx + (edx * 1)) + 4)) = 0;
    fp0 = At<float>(((esi + (ecx * 1)) + 8));
    edx = At<uint32_t>((eax + 0x10));
    At<float>(((ecx + (edx * 1)) + 8)) = fp0;
    edi = At<uint32_t>(((esi + (ecx * 1)) + 0xc));
    edx = At<uint32_t>((eax + 0x10));
    At<uint32_t>(((ecx + (edx * 1)) + 0xc)) = edi;
    ecx = (ecx + 0x10);
    //? _r_ebx = flags_dec_m(c, _r_ebx, 4, 18u);
    if (!ZeroFlag()) goto L_008DC076;
    L_008DC101:
    ecx = a4;
    edx = At<uint32_t>((ecx + 0x40));
    At<uint32_t>((edx + (StackFrameBase() * 4))) = eax;
    L_008DC10B:
    eax = At<uint32_t>((ecx + 0x40));
    ecx = At<uint32_t>((eax + (StackFrameBase() * 4)));
    edx = a7;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    At<uint32_t>(edx) = ecx;
    eax = (eax ^ eax);
    ecx = Pop32();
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
// @lift 008DC180 branches=4 indirect=0 residual=1 args=2
uint32_t table_dispatch_008DC180(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;

    edi = returnAddress;
    esi = ecx;
    if (edi < At<uint32_t>((esi + 0x1c))) goto L_008DC197;
    edi = Pop32();
    eax = 0x80000011;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC197:
    ecx = At<uint32_t>((esi + 0x20));
    eax = (eax ^ eax);
    if (At<uint32_t>((ecx + (edi * 4))) != eax) goto L_008DC1D3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(0x38, edi, esi);
    edx = At<uint32_t>((esi + 0x20));
    At<uint32_t>((edx + (edi * 4))) = eax;
    eax = At<uint32_t>((esi + 0x20));
    if (At<uint32_t>((eax + (edi * 4))) != 0) goto L_008DC1C4;
    edi = Pop32();
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC1C4:
    edx = At<uint32_t>((eax + (edi * 4)));
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    sound_ducking_desc_decode_008DB210(edi);
    if (!ZeroFlag()) goto L_008DC1DF;
    L_008DC1D3:
    edx = At<uint32_t>((esi + 0x20));
    ecx = At<uint32_t>((edx + (edi * 4)));
    edx = a1;
    At<uint32_t>(edx) = ecx;
    L_008DC1DF:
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
// @lift 008DC1F0 branches=9 indirect=0 residual=4 args=27
uint32_t table_dispatch_008DC1F0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t, uint32_t a5, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a13, uint32_t a14, uint32_t a15, uint32_t a16, uint32_t a17, uint32_t a18, uint32_t a19, uint32_t, uint32_t a21, uint32_t a22, uint32_t a23, uint32_t, uint32_t a25, uint32_t a26)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;
    double fp8;
    double fp9;
    double fp10;
    double fp11;

    edx = returnAddress;
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    esi = At<uint32_t>((ecx + 0x30));
    eax = (eax ^ eax);
    if (!ZeroFlag()) goto L_008DC5D3;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    eax = At<uint32_t>((ecx + 0x74));
    ecx = (edx + (edx * 2));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (edx + (ecx * 8));
    ebx = At<uint32_t>(((ecx + (eax * 1)) + 0xc));
    esi = At<uint32_t>(((ecx + (eax * 1)) + 0x10));
    edx = At<uint32_t>(((ecx + (eax * 1)) + 0x18));
    edi = ((ecx + (eax * 1)) + 8);
    eax = (StackFrameBase() + (StackFrameBase() * 2));
    eax = (eax + eax);
    eax = (eax + eax);
    eax = (eax + eax);
    ecx = (ebx + (ebx * 4));
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    At<uint32_t>((StackPointer() + 0x38)) = eax;
    eax = ((ecx + (eax * 1)) + 0x1c);
    edx = (edx + edi);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    esi = (esi + edi);
    eax = (eax ^ eax);
    At<uint32_t>((StackPointer() + 0x1c)) = edx;
    At<uint32_t>((StackPointer() + 0x30)) = ebx;
    At<uint32_t>((StackPointer() + 0x2c)) = StackFrameBase();
    At<uint32_t>((StackPointer() + 0x34)) = ecx;
    if ((int32_t)StackFrameBase() < (int32_t)2) goto L_008DC2C2;
    ecx = (StackFrameBase() + 0xfffffffe);
    ecx = (1 >> 4);
    ecx = (ecx + 1);
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    ecx = (ecx + ecx);
    eax = (edx + 0x20);
    At<uint32_t>((StackPointer() + 0x28)) = ecx;
    L_008DC290:
    ecx = At<uint32_t>((eax + 0xffffffec));
    edx = (ecx + (ecx * 2));
    ecx = a0;
    edx = (ecx + (edx * 4));
    ecx = At<uint32_t>(eax);
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = a1;
    ecx = (ecx + (ecx * 2));
    ecx = (edx + (ecx * 4));
    eax = (eax + 0x28);
    At<uint32_t>((StackPointer() + 0x20)) = (a3 - 1);
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    if (StackFrameBase() != 2) goto L_008DC290;
    edx = a2;
    eax = a5;
    L_008DC2C2:
    eax = (eax + (eax * 4));
    edx = At<uint32_t>(((edx + (eax * 4)) + 0xc));
    ecx = (edx + (edx * 2));
    edx = returnAddress;
    eax = (edx + (ecx * 4));
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    ecx = a0;
    ecx = (ecx + a1);
    eax = returnAddress;
    eax = eax + ecx;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, edi, esi, ebx);
    if (!ZeroFlag()) goto L_008DC309;
    edi = Pop32();
    esi = Pop32();
    eax = 0x80000004;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC309:
    ecx = At<uint32_t>(edi);
    edx = a25;
    ecx = (ecx + edi);
    At<uint32_t>((eax + 4)) = edx;
    edx = (eax + 0x1c);
    At<uint32_t>(eax) = ecx;
    ecx = a13;
    At<uint32_t>((eax + 0x10)) = edx;
    edx = (edx ^ edx);
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ebx;
    ebx = ebx + 0xfffffffc;
    ebx = (2 >> 4);
    edx = 0x2c;
    edx = (edx - esi);
    ebx = (ebx + 1);
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    At<uint32_t>((StackPointer() + 0x20)) = ebx;
    edi = 0x18;
    edx = 0xfffffff0;
    edi = (edi - esi);
    edx = (edx - esi);
    ebx = (ebx + ebx);
    ebx = (ebx + ebx);
    ecx = (esi + 0x10);
    At<uint32_t>((StackPointer() + 0x18)) = edi;
    At<uint32_t>((StackPointer() + 0x28)) = edx;
    At<uint32_t>((StackPointer() + 0x10)) = ebx;
    goto L_008DC378;
    L_008DC370:
    edx = a19;
    edi = a15;
    L_008DC378:
    ebx = At<uint32_t>((ecx + 0xfffffff0));
    edx = (edx + ecx);
    ebx = (ebx + edx);
    ebx = (ebx + esi);
    At<uint32_t>((edx + (StackFrameBase() * 1))) = ebx;
    ebx = At<uint32_t>((eax + 0x10));
    At<uint32_t>(((edx + (ebx * 1)) + 4)) = StackFrameBase();
    fp0 = At<float>(ecx);
    ebx = At<uint32_t>((eax + 0x10));
    At<float>(((edx + (ebx * 1)) + 0x10)) = fp0;
    ebx = At<uint32_t>((eax + 0x10));
    fp1 = At<float>((ecx + 0xfffffff8));
    edi = (edi + ecx);
    At<float>(((edx + (ebx * 1)) + 8)) = fp1;
    ebx = At<uint32_t>((eax + 0x10));
    fp2 = At<float>((ecx + 0xfffffffc));
    At<float>(((edx + (ebx * 1)) + 0xc)) = fp2;
    ebx = At<uint32_t>((ecx + 4));
    ebx = (ebx + edx);
    ebx = ((ebx + (esi * 1)) + 0x14);
    At<uint32_t>(((edx + (StackFrameBase() * 1)) + 0x14)) = ebx;
    ebx = At<uint32_t>((eax + 0x10));
    At<uint32_t>(((edx + (ebx * 1)) + 0x18)) = StackFrameBase();
    fp3 = At<float>((ecx + 0x14));
    ebx = At<uint32_t>((eax + 0x10));
    At<float>(((edx + (ebx * 1)) + 0x24)) = fp3;
    ebx = At<uint32_t>((eax + 0x10));
    fp4 = At<float>((ecx + 0xc));
    At<float>(((edx + (ebx * 1)) + 0x1c)) = fp4;
    ebx = At<uint32_t>((eax + 0x10));
    fp5 = At<float>((ecx + 0x10));
    At<float>(((edx + (ebx * 1)) + 0x20)) = fp5;
    ebx = At<uint32_t>((ecx + 0x18));
    ebx = (ebx + edi);
    ebx = (ebx + esi);
    At<uint32_t>((edi + (StackFrameBase() * 1))) = ebx;
    ebx = At<uint32_t>((ecx + 0x1c));
    edi = At<uint32_t>((eax + 0x10));
    At<uint32_t>(((edx + (edi * 1)) + 0x2c)) = ebx;
    fp6 = At<float>((ecx + 0x28));
    edi = At<uint32_t>((eax + 0x10));
    At<float>(((edx + (edi * 1)) + 0x38)) = fp6;
    edi = At<uint32_t>((eax + 0x10));
    fp7 = At<float>((ecx + 0x20));
    At<float>(((edx + (edi * 1)) + 0x30)) = fp7;
    edi = At<uint32_t>((eax + 0x10));
    fp8 = At<float>((ecx + 0x24));
    At<float>(((edx + (edi * 1)) + 0x34)) = fp8;
    ebx = At<uint32_t>((ecx + 0x2c));
    edi = a14;
    edi = (edi + ecx);
    ebx = (ebx + edi);
    ebx = (ebx + esi);
    At<uint32_t>((edi + (StackFrameBase() * 1))) = ebx;
    edi = At<uint32_t>((eax + 0x10));
    ebx = At<uint32_t>((ecx + 0x30));
    At<uint32_t>(((edx + (edi * 1)) + 0x40)) = ebx;
    fp9 = At<float>((ecx + 0x3c));
    edi = At<uint32_t>((eax + 0x10));
    At<float>(((edx + (edi * 1)) + 0x4c)) = fp9;
    edi = At<uint32_t>((eax + 0x10));
    fp10 = At<float>((ecx + 0x34));
    ecx = (ecx + 0x50);
    At<uint32_t>((StackPointer() + 0x20)) = (a17 - 1);
    At<float>(((edx + (edi * 1)) + 0x44)) = fp10;
    fp11 = At<float>((ecx + 0xffffffe8));
    edi = At<uint32_t>((eax + 0x10));
    At<float>(((edx + (edi * 1)) + 0x48)) = fp11;
    if (!ZeroFlag()) goto L_008DC370;
    edx = a13;
    ebx = a21;
    ecx = (edx + (edx * 4));
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    ebx = (ebx - edx);
    edi = edi;
    L_008DC480:
    edx = At<uint32_t>((esi + (ecx * 1)));
    edi = At<uint32_t>((eax + 0x10));
    edx = (edx + ecx);
    edx = (edx + esi);
    At<uint32_t>((ecx + (edi * 1))) = edx;
    edx = At<uint32_t>((eax + 0x10));
    edi = At<uint32_t>(((esi + (ecx * 1)) + 4));
    At<uint32_t>(((ecx + (edx * 1)) + 4)) = edi;
    fp0 = At<float>(((esi + (ecx * 1)) + 0x10));
    edx = At<uint32_t>((eax + 0x10));
    At<float>(((ecx + (edx * 1)) + 0x10)) = fp0;
    edx = At<uint32_t>((eax + 0x10));
    fp1 = At<float>(((esi + (ecx * 1)) + 8));
    ecx = (ecx + 0x14);
    ebx = ebx - 1;
    At<float>(((ecx + (edx * 1)) + 0xfffffff4)) = fp1;
    fp2 = At<float>(((esi + (ecx * 1)) + 0xfffffff8));
    edx = At<uint32_t>((eax + 0x10));
    At<float>(((ecx + (edx * 1)) + 0xfffffff8)) = fp2;
    if (ebx != 1) goto L_008DC480;
    ecx = At<uint32_t>((eax + 0x10));
    ecx = (ecx + a22);
    edx = a23;
    edx = (edx + ecx);
    At<uint32_t>((eax + 0x14)) = StackFrameBase();
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((StackPointer() + 0x18)) = edx;
    if ((StackFrameBase() & StackFrameBase()) == 0) goto L_008DC5BD;
    ebx = a16;
    edx = 0xfffffff8;
    ecx = (ecx ^ ecx);
    edx = (edx - ebx);
    edi = (ebx + 8);
    At<uint32_t>((StackPointer() + 0x38)) = edx;
    At<uint32_t>((StackPointer() + 0x14)) = StackFrameBase();
    goto L_008DC504;
    L_008DC500:
    ebx = a16;
    L_008DC504:
    esi = At<uint32_t>((eax + 0x18));
    At<uint32_t>((ecx + (esi * 1))) = StackFrameBase();
    esi = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((esi + (ecx * 1)) + 4)) = StackFrameBase();
    esi = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((esi + (ecx * 1)) + 8)) = StackFrameBase();
    esi = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((esi + (ecx * 1)) + 0xc)) = 0;
    esi = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((esi + (ecx * 1)) + 0x10)) = StackFrameBase();
    esi = At<uint32_t>((edi + 8));
    esi = (esi + edx);
    esi = (esi + edi);
    esi = (esi + ebx);
    ebx = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((ebx + (ecx * 1)) + 0x14)) = StackFrameBase();
    ebx = At<uint32_t>((eax + 0x18));
    At<uint32_t>((StackPointer() + 0x20)) = 0;
    if ((CarryFlag()||ZeroFlag())) goto L_008DC5AD;
    edx = (edx ^ edx);
    ecx = ecx;
    ebx = At<uint32_t>((eax + 0x18));
    ebx = At<uint32_t>(((ebx + (ecx * 1)) + 0x14));
    At<uint32_t>((StackPointer() + 0x18)) = (a15 + 0xc);
    At<uint32_t>((edx + (ebx * 1))) = StackFrameBase();
    ebx = At<uint32_t>((eax + 0x18));
    ebx = At<uint32_t>(((ebx + (ecx * 1)) + 0x14));
    At<uint32_t>(((ebx + (edx * 1)) + 4)) = StackFrameBase();
    ebx = At<uint32_t>((eax + 0x18));
    ebx = At<uint32_t>(((ebx + (ecx * 1)) + 0x14));
    At<uint32_t>(((ebx + (edx * 1)) + 8)) = StackFrameBase();
    ebx = a17;
    ebx = (ebx + 1);
    edx = (edx + 0xc);
    At<uint32_t>((StackPointer() + 0x20)) = ebx;
    edx = a23;
    L_008DC5AD:
    edi = (edi + 0x14);
    ecx = (ecx + 0x18);
    At<uint32_t>((StackPointer() + 0x14)) = (a14 - 1);
    if (At<uint32_t>(((ebx + (ecx * 1)) + 0x10)) != 0) goto L_008DC500;
    L_008DC5BD:
    ecx = a18;
    edx = At<uint32_t>((ecx + 0x30));
    ecx = a25;
    At<uint32_t>((edx + (ecx * 4))) = eax;
    ecx = a18;
    edx = a25;
    L_008DC5D3:
    eax = At<uint32_t>((ecx + 0x30));
    ecx = At<uint32_t>((eax + (edx * 4)));
    edx = a26;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(edx) = ecx;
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
// @lift 008DC5F0 branches=6 indirect=0 residual=3 this=xmm0 args=18
uint32_t table_dispatch_008DC5F0(uint32_t, uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a10, uint32_t a11, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a16, uint32_t a17)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t returnAddress;
    double fp0;
    double fp1;

    esi = returnAddress;
    At<uint32_t>((StackPointer() + 0xc)) = ecx;
    eax = 0x80000011;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    eax = At<uint32_t>((ecx + 0x28));
    edx = (edx ^ edx);
    if (!ZeroFlag()) goto L_008DC7BC;
    eax = At<uint32_t>((ecx + 0x88));
    ecx = (esi + (esi * 4));
    esi = At<uint32_t>((eax + 0xc));
    ecx = (esi + (ecx * 4));
    esi = ((ecx + (eax * 1)) + 8);
    eax = At<uint32_t>((esi + 0x10));
    ebx = (StackFrameBase() + (StackFrameBase() * 4));
    ebx = (ebx + ebx);
    ebx = (ebx + ebx);
    eax = (eax + esi);
    edi = (ebx + 0x1c);
    ecx = (ecx ^ ecx);
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    At<uint32_t>((StackPointer() + 0x1c)) = edi;
    At<uint32_t>((StackPointer() + 0x24)) = eax;
    if ((int32_t)StackFrameBase() < (int32_t)2) goto L_008DC69D;
    ecx = (StackFrameBase() + 0xfffffffe);
    ecx = (1 >> 4);
    eax = (eax + 0x20);
    ecx = (ecx + 1);
    edi = (ecx + (ecx * 1));
    At<uint32_t>((StackPointer() + 0x20)) = edi;
    goto L_008DC670;
    L_008DC670:
    edi = At<uint32_t>((eax + 0xffffffec));
    edx = (edx + (edi * 8));
    edi = a0;
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = At<uint32_t>(eax);
    edx = (edi + (edx * 8));
    eax = (eax + 0x28);
    ecx = ecx - 1;
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    edx = a1;
    if (ecx != 1) goto L_008DC670;
    edi = a3;
    ecx = a4;
    eax = a5;
    L_008DC69D:
    ecx = (ecx + (ecx * 4));
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0xc));
    edi = (edi + (eax * 8));
    edx = (edx + a0);
    edi = edi + edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edi, edi, ebx, esi);
    if (!ZeroFlag()) goto L_008DC6CD;
    edi = Pop32();
    ebx = Pop32();
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC6CD:
    xmm0.u64[0] = static_cast<uint64_t>(g_948C14);
    xmm0.u64[1] = 0;
    edx = g_948C2C;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C1C);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C24);
    xmm0.u64[1] = 0;
    At<double>((eax + 0x10)) = xmm0.f64[0];
    At<uint32_t>((eax + 0x18)) = edx;
    ecx = At<uint32_t>(esi);
    edx = a16;
    At<uint32_t>((eax + 8)) = edi;
    ecx = (ecx + esi);
    edx = (edx + 0x10000000);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = edx;
    fp0 = At<float>((esi + 4));
    At<float>((eax + 0xc)) = fp0;
    edi = (eax + 0x1c);
    fp1 = At<float>((esi + 8));
    At<uint32_t>((eax + 0x18)) = edi;
    edi = (edi + ebx);
    At<float>((eax + 0x10)) = fp1;
    At<uint32_t>((eax + 0x14)) = StackFrameBase();
    ebx = At<uint32_t>((esi + 0x10));
    ebx = (ebx + esi);
    if ((StackFrameBase() & StackFrameBase()) == 0) goto L_008DC7A6;
    ecx = (ecx ^ ecx);
    At<uint32_t>((StackPointer() + 0x14)) = StackFrameBase();
    goto L_008DC740;
    L_008DC740:
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 0xc));
    At<uint32_t>(((edx + (ecx * 1)) + 0xc)) = esi;
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>((ebx + (ecx * 1)));
    At<uint32_t>((ecx + (edx * 1))) = esi;
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 4));
    At<uint32_t>(((edx + (ecx * 1)) + 4)) = esi;
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 8));
    At<uint32_t>(((edx + (ecx * 1)) + 8)) = esi;
    edx = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((edx + (ecx * 1)) + 0x10)) = edi;
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 0x10));
    esi = (esi + ecx);
    edx = (edx ^ edx);
    esi = (esi + ebx);
    fp0 = At<float>((esi + (edx * 8)));
    edx = (edx + 1);
    At<float>(edi) = fp0;
    edi = (edi + 8);
    fp1 = At<float>(((esi + (edx * 8)) + 0xfffffffc));
    At<float>((edi + 0xfffffffc)) = fp1;
    ecx = (ecx + 0x14);
    At<uint32_t>((StackPointer() + 0x14)) = (a10 - 1);
    if (!ZeroFlag()) goto L_008DC740;
    L_008DC7A6:
    ecx = a11;
    edx = At<uint32_t>((ecx + 0x28));
    ecx = a16;
    esi = a16;
    At<uint32_t>((edx + (ecx * 4))) = eax;
    ecx = a11;
    L_008DC7BC:
    edx = At<uint32_t>((ecx + 0x28));
    eax = At<uint32_t>((edx + (esi * 4)));
    ecx = a17;
    edi = Pop32();
    ebx = Pop32();
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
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
// @lift 008DC7E0 branches=4 indirect=0 residual=0 args=2
uint32_t table_dispatch_008DC7E0(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;

    edi = returnAddress;
    esi = ecx;
    if (edi < At<uint32_t>((esi + 0x14))) goto L_008DC7F7;
    edi = Pop32();
    eax = 0x80000011;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC7F7:
    eax = At<uint32_t>((esi + 0x18));
    if (At<uint32_t>((eax + (edi * 4))) != 0) goto L_008DC81E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    sound_group_desc_decode_008DBE60(esi, edi, edi, esi);
    if ((eax & eax) == 0) goto L_008DC81E;
    ecx = returnAddress;
    if ((ecx & ecx) == 0) goto L_008DC82C;
    edi = Pop32();
    At<uint32_t>(ecx) = 0;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DC81E:
    ecx = At<uint32_t>((esi + 0x18));
    eax = a1;
    edx = At<uint32_t>((ecx + (edi * 4)));
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    L_008DC82C:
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
// @lift 008DC840 branches=0 indirect=1 residual=0 this=xmm0 args=1
uint32_t table_dispatch_008DC840(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, eax, 0x8dc8ab, eax, edi, esi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008DCA80 branches=6 indirect=0 residual=2 this=xmm0 args=19
uint32_t table_dispatch_008DCA80(uint32_t, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a9, uint32_t a10, uint32_t, uint32_t a12, uint32_t a13, uint32_t a14, uint32_t a15, uint32_t, uint32_t a17, uint32_t a18)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t returnAddress;
    XmmReg _s;

    edx = returnAddress;
    eax = ecx;
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    esi = At<uint32_t>((eax + 0x38));
    ecx = (ecx ^ ecx);
    if (At<uint32_t>((esi + (edx * 4))) != ecx) goto L_008DCC72;
    eax = At<uint32_t>((eax + 0x78));
    esi = At<uint32_t>((eax + 0xc));
    edx = (4 << 4);
    esi = (esi + edx);
    ebx = At<uint32_t>(((esi + (eax * 1)) + 0x10));
    esi = returnAddress;
    edi = (esi * 8);
    edi = (edi - esi);
    edi = (edi + edi);
    edi = (edi + edi);
    eax = (edi + 0x18);
    ebx = (ebx + StackFrameBase());
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    At<uint32_t>((StackPointer() + 0x28)) = ebx;
    if ((int32_t)esi < (int32_t)2) goto L_008DCB29;
    ecx = (esi + 0xfffffffe);
    ecx = (1 >> 4);
    ecx = (ecx + 1);
    At<uint32_t>((StackPointer() + 0x1c)) = ecx;
    ecx = (ecx + ecx);
    eax = (ebx + 0x10);
    At<uint32_t>((StackPointer() + 0x24)) = ecx;
    L_008DCB01:
    ecx = a0;
    edx = At<uint32_t>((eax + 0xfffffff4));
    edx = (ecx + (edx * 4));
    ecx = At<uint32_t>(eax);
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = a1;
    ecx = (edx + (ecx * 4));
    eax = (eax + 0x18);
    At<uint32_t>((StackPointer() + 0x1c)) = (a2 - 1);
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    if (esi != 2) goto L_008DCB01;
    eax = a4;
    L_008DCB29:
    eax = (eax + (eax * 2));
    edx = At<uint32_t>(((ebx + (eax * 4)) + 4));
    eax = returnAddress;
    edx = (eax + (edx * 4));
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    ecx = (ecx + a0);
    eax = returnAddress;
    eax = eax + ecx;
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, edi, esi, ebx);
    if (!ZeroFlag()) goto L_008DCB69;
    edi = Pop32();
    esi = Pop32();
    eax = 0x80000004;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCB69:
    xmm0.u64[0] = static_cast<uint64_t>(g_948B94);
    xmm0.u64[1] = 0;
    ecx = a17;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948B9C);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948BA4);
    xmm0.u64[1] = 0;
    At<double>((eax + 0x10)) = xmm0.f64[0];
    edx = At<uint32_t>(StackFrameBase());
    edx = (edx + StackFrameBase());
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>(eax) = edx;
    ecx = At<uint32_t>(eax);
    edx = a9;
    At<uint32_t>((eax + 0xc)) = ecx;
    ecx = (eax + 0x18);
    At<uint32_t>((eax + 0x14)) = ecx;
    ecx = (ecx + edi);
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>((eax + 0x10)) = esi;
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    if ((esi & esi) == 0) goto L_008DCC5E;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    edx = 0xfffffff8;
    ecx = (ecx ^ ecx);
    edx = (edx - ebx);
    edi = (ebx + 8);
    At<uint32_t>((StackPointer() + 0x24)) = edx;
    At<uint32_t>((StackPointer() + 0x1c)) = esi;
    goto L_008DCBE4;
    L_008DCBE0:
    edx = a14;
    L_008DCBE4:
    esi = At<uint32_t>((edi + 0xfffffff8));
    edx = (edx + edi);
    esi = (esi + edx);
    esi = (esi + ebx);
    At<uint32_t>((ecx + (StackFrameBase() * 1))) = esi;
    esi = At<uint32_t>((eax + 0x14));
    At<uint32_t>(((esi + (ecx * 1)) + 4)) = StackFrameBase();
    esi = At<uint32_t>(edi);
    esi = (esi + edx);
    edx = At<uint32_t>((eax + 0x14));
    At<uint32_t>(((edx + (ecx * 1)) + 8)) = StackFrameBase();
    edx = (edx ^ edx);
    esi = (esi + ebx);
    ebx = At<uint32_t>((eax + 0x14));
    ebx = At<uint32_t>(((ebx + (ecx * 1)) + 8));
    At<uint32_t>((StackPointer() + 0x14)) = (a10 + 4);
    At<uint32_t>((ebx + (edx * 4))) = StackFrameBase();
    ebx = At<uint32_t>((eax + 0x14));
    edx = (edx + 1);
    ebx = a15;
    edx = At<uint32_t>((eax + 0x14));
    At<float>(((edx + (ecx * 1)) + 0x18)) = xmm0.f32[0];
    edx = At<uint32_t>((eax + 0x14));
    At<float>(((edx + (ecx * 1)) + 0x14)) = xmm0.f32[0];
    edi = (edi + 0xc);
    ecx = (ecx + 0x1c);
    At<uint32_t>((StackPointer() + 0x1c)) = (a12 - 1);
    if (!ZeroFlag()) goto L_008DCBE0;
    L_008DCC5E:
    ecx = a13;
    edx = At<uint32_t>((ecx + 0x38));
    ecx = a17;
    At<uint32_t>((edx + (ecx * 4))) = eax;
    eax = a13;
    edx = ecx;
    L_008DCC72:
    eax = At<uint32_t>((eax + 0x38));
    ecx = At<uint32_t>((eax + (edx * 4)));
    edx = a18;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(edx) = ecx;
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
// @lift 008DCC90 branches=5 indirect=0 residual=3 args=4
uint32_t table_dispatch_008DCC90(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    XmmReg xmm0;
    double fp0;
    double fp1;

    edi = returnAddress;
    ebx = ecx;
    if (edi < At<uint32_t>((ebx + 0xc))) goto L_008DCCA7;
    edi = Pop32();
    eax = 0x80000011;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCCA7:
    eax = At<uint32_t>((ebx + 0x10));
    if (At<uint32_t>((eax + (edi * 4))) != 0) goto L_008DCD2C;
    eax = At<uint32_t>((ebx + 0x68));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (edi + (edi * 2));
    ecx = (edx + (ecx * 8));
    esi = ((ecx + (eax * 1)) + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(0x24, esi, edi, ebx);
    edx = eax;
    if (!ZeroFlag()) goto L_008DCCDC;
    esi = Pop32();
    edi = Pop32();
    eax = 0x80000004;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCCDC:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    set_field_0x20_008ECB70(xmm0.u32[0]);
    eax = At<uint32_t>(esi);
    eax = (eax + esi);
    At<uint32_t>(edx) = eax;
    At<uint32_t>((edx + 4)) = edi;
    At<uint32_t>((edx + 8)) = 0x24;
    fp0 = At<float>((esi + 8));
    At<float>((edx + 0x10)) = fp0;
    fp1 = At<float>((esi + 0xc));
    At<float>((edx + 0x14)) = fp1;
    eax = At<uint32_t>((esi + 4));
    if (!ZeroFlag()) goto L_008DCD0D;
    At<uint32_t>((edx + 0xc)) = 0xffffffff;
    goto L_008DCD10;
    L_008DCD0D:
    At<uint32_t>((edx + 0xc)) = eax;
    L_008DCD10:
    if ((CarryFlag()||ZeroFlag())) goto L_008DCD26;
    eax = At<uint32_t>((esi + 0x14));
    ecx = At<uint32_t>((eax + (esi * 1)));
    At<uint32_t>((edx + 0x18)) = ecx;
    eax = At<uint32_t>(((eax + (esi * 1)) + 4));
    At<uint32_t>((edx + 0x1c)) = eax;
    L_008DCD26:
    ecx = At<uint32_t>((ebx + 0x10));
    At<uint32_t>((ecx + (edi * 4))) = edx;
    L_008DCD2C:
    edx = At<uint32_t>((ebx + 0x10));
    eax = At<uint32_t>((edx + (edi * 4)));
    ecx = a3;
    esi = Pop32();
    edi = Pop32();
    At<uint32_t>(ecx) = eax;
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
// @lift 008DCD40 branches=52 indirect=0 residual=14 args=3
uint32_t table_dispatch_008DCD40(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint32_t _jt;

    edi = returnAddress;
    esi = ecx;
    if (At<uint32_t>(edi) == 0x3353554e) goto L_008DCD5A;
    L_008DCD50:
    edi = Pop32();
    eax = 0x80000015;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCD5A:
    if (At<uint32_t>((edi + 8)) != 0x20464e43) goto L_008DCD50;
    eax = a2;
    At<uint32_t>((esi + 4)) = edi;
    At<uint32_t>((esi + 8)) = eax;
    if (At<uint32_t>((edi + 0xc)) != 0x20434f54) goto L_008DCD50;
    edx = At<uint32_t>((edi + 0x10));
    edx = (edx + 0x14);
    if ((CarryFlag()||ZeroFlag())) goto L_008DCE5D;
    ebx = (edi + 0x18);
    L_008DCD90:
    eax = At<uint32_t>(ebx);
    ecx = (edx + (edi * 1));
    if (eax > 0x43494d52) goto L_008DCDFA;
    if (eax == 0x43494d52) goto L_008DCDF2;
    if (eax > 0x32535542) goto L_008DCDDA;
    if (eax == 0x32535542) goto L_008DCDD5;
    if (eax == 0) goto L_008DCDCD;
    if (eax == 0) goto L_008DCDC8;
    if (!ZeroFlag()) goto L_008DCE48;
    At<uint32_t>((esi + 0x6c)) = ecx;
    goto L_008DCE48;
    L_008DCDC8:
    At<uint32_t>((esi + 0x60)) = ecx;
    goto L_008DCE48;
    L_008DCDCD:
    At<uint32_t>((esi + 0x84)) = ecx;
    goto L_008DCE48;
    L_008DCDD5:
    At<uint32_t>((esi + 0x68)) = ecx;
    goto L_008DCE48;
    L_008DCDDA:
    if (eax == 0) goto L_008DCDED;
    if (!ZeroFlag()) goto L_008DCE48;
    At<uint32_t>((esi + 0x64)) = ecx;
    goto L_008DCE48;
    L_008DCDED:
    At<uint32_t>((esi + 0x78)) = ecx;
    goto L_008DCE48;
    L_008DCDF2:
    At<uint32_t>((esi + 0x8c)) = ecx;
    goto L_008DCE48;
    L_008DCDFA:
    if (eax > 0x504d4843) goto L_008DCE32;
    if (eax == 0x504d4843) goto L_008DCE2A;
    if (eax == 0) goto L_008DCE25;
    if (eax == 0) goto L_008DCE20;
    if (!ZeroFlag()) goto L_008DCE48;
    At<uint32_t>((esi + 0x88)) = ecx;
    goto L_008DCE48;
    L_008DCE20:
    At<uint32_t>((esi + 0x70)) = ecx;
    goto L_008DCE48;
    L_008DCE25:
    At<uint32_t>((esi + 0x7c)) = ecx;
    goto L_008DCE48;
    L_008DCE2A:
    At<uint32_t>((esi + 0x80)) = ecx;
    goto L_008DCE48;
    L_008DCE32:
    if (eax == 0) goto L_008DCE45;
    if (!ZeroFlag()) goto L_008DCE48;
    At<uint32_t>((esi + 0x74)) = ecx;
    goto L_008DCE48;
    L_008DCE45:
    At<uint32_t>((esi + 0x5c)) = ecx;
    L_008DCE48:
    ecx = At<uint32_t>((ebx + 4));
    ebx = (ebx + 8);
    edx = ((edx + (ecx * 1)) + 8);
    if (StackFrameBase() < At<uint32_t>((edi + 0x14))) goto L_008DCD90;
    ebx = Pop32();
    L_008DCE5D:
    ecx = At<uint32_t>((esi + 0x5c));
    eax = (ecx + 0x10);
    ecx = At<uint32_t>((ecx + 0xc));
    edi = (edi ^ edi);
    if ((ecx & ecx) == 0) goto L_008DCED5;
    ecx = ecx;
    L_008DCE70:
    if (((ecx & 0xFFu) & 1) == 0) goto L_008DCED0;
    if (edi > 7) goto L_008DCED0;
    _jt = At<uint32_t>(((edi * 4) + g_8DD140));
    if (_jt==g_8DCE81) goto L_008DCE81;
    if (_jt==g_8DCE96) goto L_008DCE96;
    if (_jt==g_8DCEA1) goto L_008DCEA1;
    if (_jt==g_8DCEAE) goto L_008DCEAE;
    if (_jt==g_8DCEBB) goto L_008DCEBB;
    if (_jt==g_8DCED0) goto L_008DCED0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008DCE81:
    edx = At<uint32_t>(eax);
    edx = (edx & 0xffff0000);
    if (edx != 0x30000) goto L_008DCF00;
    eax = eax + 4;
    goto L_008DCED0;
    L_008DCE96:
    edx = (eax + 1);
    At<uint32_t>((esi + 0x90)) = edx;
    goto L_008DCEC4;
    L_008DCEA1:
    edx = At<uint32_t>(eax);
    eax = eax + 4;
    At<uint32_t>((esi + 0x94)) = edx;
    goto L_008DCED0;
    L_008DCEAE:
    edx = At<uint32_t>(eax);
    eax = eax + 4;
    At<uint32_t>((esi + 0x98)) = edx;
    goto L_008DCED0;
    L_008DCEBB:
    edx = (eax + 1);
    At<uint32_t>((esi + 0x9c)) = edx;
    L_008DCEC4:
    edx = At<uint8_t>(eax);
    edx = edx + 4;
    edx = (2 >> 4);
    eax = (eax + (edx * 4));
    L_008DCED0:
    edi = edi + 1;
    ecx = (1 >> 4);
    if (!ZeroFlag()) goto L_008DCE70;
    L_008DCED5:
    eax = At<uint32_t>((esi + 0x68));
    if ((eax & eax) == 0) goto L_008DCF1D;
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>((esi + 0xc)) = eax;
    eax = (eax + eax);
    eax = eax + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, ebx, edi, esi);
    At<uint32_t>((esi + 0x10)) = eax;
    if (!ZeroFlag()) goto L_008DCF0A;
    L_008DCEF6:
    edi = Pop32();
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCF00:
    edi = Pop32();
    eax = 0x80000018;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DCF0A:
    ecx = At<uint32_t>((esi + 0xc));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DCF1D:
    eax = At<uint32_t>((esi + 0x6c));
    if ((eax & eax) == 0) goto L_008DCF54;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x14)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x18)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x14));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DCF54:
    eax = At<uint32_t>((esi + 0x74));
    if ((eax & eax) == 0) goto L_008DCF8F;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x2c)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x30)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x2c));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DCF8F:
    eax = At<uint32_t>((esi + 0x70));
    if ((eax & eax) == 0) goto L_008DCFCA;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x1c)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x20)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x1c));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DCFCA:
    eax = At<uint32_t>((esi + 0x78));
    if ((eax & eax) == 0) goto L_008DD005;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x34)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x38)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x34));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD005:
    eax = At<uint32_t>((esi + 0x7c));
    if ((eax & eax) == 0) goto L_008DD040;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x3c)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x40)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x3c));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD040:
    eax = At<uint32_t>((esi + 0x80));
    if ((eax & eax) == 0) goto L_008DD07E;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x44)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x48)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x44));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD07E:
    eax = At<uint32_t>((esi + 0x84));
    if ((eax & eax) == 0) goto L_008DD0BC;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x4c)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x50)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x4c));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD0BC:
    eax = At<uint32_t>((esi + 0x88));
    if ((eax & eax) == 0) goto L_008DD0FA;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x24)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x28)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x24));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD0FA:
    eax = At<uint32_t>((esi + 0x8c));
    if ((eax & eax) == 0) goto L_008DD138;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x54)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x58)) = eax;
    if ((eax & eax) == 0) goto L_008DCEF6;
    ecx = At<uint32_t>((esi + 0x54));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008DD138:
    edi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008DD1A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD1A0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DD240 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD240()
{
    uint32_t edx;
    uint32_t esi;

    VCall(edx, edx, esi, esi, 0x8dd29e, 0x8dd27d, edx, 0x8dd26e, 0x8dd264);
    return {};
}
// @lift 008DD380 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DD380(uint32_t)
{
    uint32_t eax;

    VCall(eax, 0x8dd4a2, 0x8dd475, 0x8dd427, eax, 0x8dd419, 0x8dd3ec, 0x8dd3bf, eax);
    return eax;
}
// @lift 008DD720 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD720()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DD780 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD780()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DD7E0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD7E0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DD800 branches=2 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DD800(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DD816;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DD816;
    eax = At<uint32_t>((eax + 0xbc));
    eax = eax;
    return eax;
    L_008DD816:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DD820 branches=2 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DD820(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DD83C;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DD836;
    eax = At<uint32_t>((eax + 0xb8));
    eax = eax;
    return eax;
    L_008DD836:
    eax = 0x8000001a;
    eax = eax;
    return eax;
    L_008DD83C:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DD850 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008DD850(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 008DD890 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD890()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 008DD8F0 branches=3 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DD8F0(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DD90C;
    self = returnAddress;
    if ((self & self) == 0) goto L_008DD90C;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DD90C;
    eax = At<uint32_t>((eax + 0x40));
    At<uint32_t>(self) = eax;
    L_008DD90C:
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 008DD920 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD920()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, esi);
    return {};
}
// @lift 008DD9A0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DD9A0()
{
    uint32_t eax;
    uint32_t edx;

    VCall(edx, eax);
    return eax;
}
// @lift 008DDA40 branches=2 indirect=0 residual=0 this=xmm0
uint32_t table_dispatch_008DDA40(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    XmmReg xmm0;
    XmmReg _s;

    eax = At<uint32_t>((ecx + 4));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    At<float>((eax + 0x24)) = xmm0.f32[0];
    if (At<uint8_t>((eax + 0x1d)) != 0) goto L_008DDA65;
    if (At<uint32_t>((eax + 0xb0)) == 0) goto L_008DDA60;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    L_008DDA60:
    At<float>((eax + 0x28)) = xmm0.f32[0];
    L_008DDA65:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDA70 branches=8 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DDA70(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    edx = (edx ^ edx);
    if (static_cast<uint8_t>(returnAddress) == 0) goto L_008DDA98;
    if (At<uint8_t>((self + 0x19)) != (edx & 0xFFu)) goto L_008DDAB8;
    if (At<uint8_t>((self + 0x18)) == (edx & 0xFFu)) goto L_008DDA8F;
    eax = At<uint32_t>((self + 4));
    if (eax == edx) goto L_008DDA8F;
    At<uint8_t>((eax + 0x22)) = (edx & 0xFFu);
    At<uint8_t>((eax + 0x1c)) = (edx & 0xFFu);
    L_008DDA8F:
    At<uint8_t>((self + 0x19)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    L_008DDA98:
    if (At<uint8_t>((self + 0x19)) == (edx & 0xFFu)) goto L_008DDAB8;
    if (At<uint8_t>((self + 0x18)) == (edx & 0xFFu)) goto L_008DDAB5;
    eax = At<uint32_t>((self + 4));
    if (eax == edx) goto L_008DDAB5;
    At<uint8_t>((eax + 0x1c)) = 1;
    if (At<uint8_t>((eax + 0x20)) == (edx & 0xFFu)) goto L_008DDAB5;
    At<uint8_t>((eax + 0x20)) = (edx & 0xFFu);
    L_008DDAB5:
    At<uint8_t>((self + 0x19)) = (edx & 0xFFu);
    L_008DDAB8:
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDAC0 branches=2 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008DDAC0(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 4));
    if (!ZeroFlag()) goto L_008DDACA;
    L_008DDAC7:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    L_008DDACA:
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DDAC7;
    eax = (eax & ~0xFFu) | (At<uint8_t>((eax + 0x20)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDB00 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DDB00(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DDB0B;
    At<uint8_t>((eax + 0x22)) = 1;
    L_008DDB0B:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDB10 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DDB10(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = At<uint32_t>((self + 4));
    edx = (edx ^ edx);
    if (eax == edx) goto L_008DDB1F;
    At<uint8_t>((eax + 0x22)) = (edx & 0xFFu);
    At<uint8_t>((eax + 0x1c)) = (edx & 0xFFu);
    L_008DDB1F:
    eax = (eax ^ eax);
    At<uint8_t>((self + 0x19)) = (edx & 0xFFu);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDB70 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DDB70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0xc));
    return eax;
}
// @lift 008DDB90 branches=1 indirect=0 residual=0 this=ecx args=3
uint32_t table_dispatch_008DDB90(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    eax = returnAddress;
    edx = a0;
    At<uint32_t>((self + 8)) = eax;
    eax = a1;
    At<uint32_t>((self + 0x10)) = eax;
    eax = a2;
    At<uint32_t>((self + 0xc)) = edx;
    if ((eax & eax) == 0) goto L_008DDBCF;
    edx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((self + 0x28)) = edx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((self + 0x24)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 0x20)) = edx;
    edx = At<uint32_t>((eax + 0x10));
    At<uint32_t>((self + 0x2c)) = edx;
    eax = At<uint32_t>((eax + 0x14));
    At<uint32_t>((self + 0x30)) = eax;
    At<uint8_t>((self + 0x1b)) = 1;
    L_008DDBCF:
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDBE0 branches=2 indirect=0 residual=0 args=1
uint32_t table_dispatch_008DDBE0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t sp_24;
    uint32_t sp_20;
    uint32_t sp_1C;
    uint32_t sp_18;
    uint32_t sp_10;
    uint32_t sp_14;

    eax = At<uint32_t>((ecx + 4));
    if ((eax & eax) == 0) goto L_008DDC18;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DDC18;
    eax = At<uint32_t>((eax + 0x10));
    edx = At<uint32_t>((eax + 0x1c));
    ecx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>((eax + 0x20));
    edi = At<uint32_t>((eax + 0x24));
    ebx = At<uint32_t>((eax + 0x28));
    eax = At<uint32_t>((eax + 0x2c));
    At<uint32_t>((StackPointer() + 0x14)) = edx;
    edx = eax;
    goto L_008DDC2C;
    L_008DDC18:
    edx = sp_24;
    ebx = sp_20;
    edi = sp_1C;
    esi = sp_18;
    ecx = sp_10;
    L_008DDC2C:
    eax = a0;
    At<uint32_t>((eax + 0xc)) = edi;
    At<uint32_t>(eax) = ecx;
    ecx = sp_14;
    edi = Pop32();
    At<uint32_t>((eax + 8)) = esi;
    At<uint32_t>((eax + 0x10)) = ebx;
    esi = Pop32();
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 0x14)) = edx;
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
// @lift 008DDC50 branches=3 indirect=0 residual=0 this=ecx args=1
uint32_t table_dispatch_008DDC50(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    int64_t _p;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DDC87;
    edx = a0;
    if ((edx & edx) == 0) goto L_008DDC87;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DDC87;
    self = At<uint32_t>((eax + 0x10));
    self = At<uint32_t>((self + 0x20));
    esi = (self + 1);
    _p = ((int64_t)(int32_t)(esi) * At<uint32_t>((eax + 0x38)));
    esi = (uint32_t)_p;
    esi = esi + self;
    self = returnAddress;
    self = ((self + (esi * 4)) + 0x60);
    eax = (eax & ~0xFFFFu) | (At<uint16_t>((eax + (self * 2))) & 0xFFFFu);
    At<uint16_t>(edx) = (eax & 0xFFFFu);
    esi = Pop32();
    L_008DDC87:
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDCF0 branches=2 indirect=0 residual=1 this=xmm0
uint32_t table_dispatch_008DDCF0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    XmmReg xmm0;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    xmm0.f32[0] = At<float>((StackPointer() + 4));
    esi = At<uint32_t>((ecx + 4));
    eax = At<uint32_t>((esi + 0x10));
    eax = At<uint32_t>((eax + 0x24));
    if ((CarryFlag()||ZeroFlag())) goto L_008DDD0E;
    At<float>((esi + 0x2c)) = xmm0.f32[0];
    L_008DDD0E:
    ft0 = fpu_top;
    At<uint32_t>((StackPointer() + 8)) = eax;
    fp0 = At<uint32_t>((StackPointer() + 8));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(eax & eax) >= 0) goto L_008DDD20;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008DDD20:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 * At<float>((esi + 0x2c)));
    st[(ft0 + 0) & 7] = fp0;
    eax = eax;
    esi = esi;
    ftol2(esi);
    At<uint32_t>((esi + 0x4c)) = eax;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDD90 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DDD90()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, ecx, edx, ecx);
    return eax;
}
// @lift 008DDDB0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DDDB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, ecx, edx, ecx, edx, ecx);
    return eax;
}
// @lift 008DDDE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DDDE0()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx, edx);
    return {};
}
// @lift 008DDE30 branches=3 indirect=0 residual=0
uint32_t table_dispatch_008DDE30()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    esi = At<uint32_t>((edi + 4));
    At<uint8_t>((edi + 0x18)) = 1;
    if ((esi & esi) == 0) goto L_008DDE44;
    eax = eax;
    esi = esi;
    edi = edi;
    nus3_voice_start_008CDD60();
    L_008DDE44:
    eax = (eax ^ eax);
    if (At<uint8_t>((edi + 0x19)) == (eax & 0xFFu)) goto L_008DDE58;
    edi = At<uint32_t>((edi + 4));
    if ((edi & edi) == 0) goto L_008DDE58;
    At<uint8_t>((edi + 0x22)) = (eax & 0xFFu);
    At<uint8_t>((edi + 0x1c)) = (eax & 0xFFu);
    L_008DDE58:
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDE60 branches=2 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008DDE60(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    if (At<uint8_t>((self + 0x1a)) != 0) goto L_008DDE69;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    esi = esi;
    return eax;
    L_008DDE69:
    esi = At<uint32_t>((self + 4));
    if (!ZeroFlag()) goto L_008DDE75;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    L_008DDE75:
    eax = eax;
    esi = esi;
    nus3_nsvo_is_ready_008D6D00();
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDE80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DDE80()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx);
    return {};
}
// @lift 008DDEB0 branches=9 indirect=0 residual=0
uint32_t table_dispatch_008DDEB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    if (At<uint8_t>((edi + 0x1a)) == 0) goto L_008DDEDE;
    esi = At<uint32_t>((edi + 4));
    if ((esi & esi) == 0) goto L_008DDED9;
    eax = eax;
    esi = esi;
    edi = edi;
    nus3_nsvo_is_ready_008D6D00();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008DDED9;
    eax = At<uint32_t>((edi + 4));
    eax = eax;
    esi = esi;
    edi = edi;
    audio__helper_008D6F70();
    At<uint32_t>((edi + 4)) = 0;
    L_008DDED9:
    esi = Pop32();
    eax = (eax ^ eax);
    edi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDEDE:
    if (At<uint8_t>((edi + 0x18)) == 0) goto L_008DDF09;
    if (At<uint8_t>((edi + 0x19)) != 0) goto L_008DDF09;
    eax = At<uint32_t>((edi + 4));
    if ((eax & eax) == 0) goto L_008DDF05;
    if (At<uint32_t>(eax) != 0x4f56534e) goto L_008DDF05;
    if (At<uint8_t>((eax + 0x1d)) != 0) goto L_008DDF09;
    if (At<uint8_t>((eax + 0x1c)) != 0) goto L_008DDF09;
    L_008DDF05:
    At<uint8_t>((edi + 0x18)) = 0;
    L_008DDF09:
    eax = (eax ^ eax);
    edi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE0D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE0D0()
{
    uint32_t eax;

    VCall(eax, eax, 0x8de0fa, eax);
    return eax;
}
// @lift 008DE120 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE120()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE130 branches=2 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DE130(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 4));
    if ((eax & eax) == 0) goto L_008DE146;
    if (At<uint32_t>(eax) != 0x5846534e) goto L_008DE146;
    self = (self & ~0xFFu) | (static_cast<uint8_t>(returnAddress) & 0xFFu);
    At<uint8_t>((eax + 0x2c)) = (self & 0xFFu);
    L_008DE146:
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE150 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE150()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE160 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_008DE160(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, self, self);
    return {};
}
// @lift 008DE190 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE190()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx, ecx, edx);
    return {};
}
// @lift 008DE1C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE1C0()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx, ecx, edx);
    return {};
}
// @lift 008DE400 branches=5 indirect=0 residual=2 args=1
uint32_t table_dispatch_008DE400(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008DE40F;
    eax = 0x80000005;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE40F:
    ecx = returnAddress;
    if (ecx > 3) goto L_008DE427;
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0x7c));
    ecx = a0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE427:
    edx = (ecx + 0xffffff00);
    if (edx > 1) goto L_008DE442;
    ecx = ecx - 0x100;
    if (ecx == 0x100) goto L_008DE442;
    ecx = ecx - 1;
    eax = 0x80000014;
    if (!ZeroFlag()) goto L_008DE447;
    L_008DE442:
    eax = 0x80000006;
    L_008DE447:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE450 branches=5 indirect=0 residual=2 args=1
uint32_t table_dispatch_008DE450(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008DE45F;
    eax = 0x80000005;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE45F:
    ecx = returnAddress;
    if (ecx > 3) goto L_008DE477;
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0x7c));
    ecx = a0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE477:
    edx = (ecx + 0xffffff00);
    if (edx > 1) goto L_008DE492;
    ecx = ecx - 0x100;
    if (ecx == 0x100) goto L_008DE492;
    ecx = ecx - 1;
    eax = 0x80000014;
    if (!ZeroFlag()) goto L_008DE497;
    L_008DE492:
    eax = 0x80000006;
    L_008DE497:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE4A0 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008DE4A0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = a0;
    edx = returnAddress;
    At<uint32_t>((ecx + 0x184)) = eax;
    At<uint32_t>((ecx + 0x180)) = edx;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE500 branches=2 indirect=0 residual=0
uint32_t table_dispatch_008DE500()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if ((eax & eax) == 0) goto L_008DE51C;
    eax = At<uint32_t>((eax + 0x9c));
    if ((eax & eax) == 0) goto L_008DE51C;
    ecx = returnAddress;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE51C:
    edx = returnAddress;
    At<uint32_t>(edx) = 0;
    eax = 0x80000000;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE530 branches=2 indirect=0 residual=0
uint32_t table_dispatch_008DE530()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if ((eax & eax) == 0) goto L_008DE54C;
    eax = At<uint32_t>((eax + 0xa0));
    if ((eax & eax) == 0) goto L_008DE54C;
    ecx = returnAddress;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE54C:
    edx = returnAddress;
    At<uint32_t>(edx) = 0;
    eax = 0x80000000;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE560 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE560()
{
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x54));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008DE570 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE570()
{
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x58));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008DE580 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE580()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE590 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE590()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, eax, edx, esi);
    return eax;
}
// @lift 008DE5C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE5C0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi, 0, 0x8de5eb, esi, 0, esi);
    return {};
}
// @lift 008DE650 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE650()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((ecx + 0x34));
    eax = At<uint32_t>(ecx);
    eax = At<uint32_t>((eax + 0x6c));
    return eax;
}
// @lift 008DE660 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE660()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((ecx + 0x34));
    eax = At<uint32_t>(ecx);
    eax = At<uint32_t>((eax + 0x70));
    return eax;
}
// @lift 008DE670 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE670()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((ecx + 0x34));
    eax = At<uint32_t>(ecx);
    eax = At<uint32_t>((eax + 0x68));
    return eax;
}
// @lift 008DE6B0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE6B0()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = At<uint32_t>((ecx + 0x34));
    eax = At<uint32_t>(ecx);
    eax = At<uint32_t>((eax + 0x60));
    return eax;
}
// @lift 008DE710 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE710()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8de72b, 0x8de71d, esi);
    return {};
}
// @lift 008DE750 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE750()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008DE780 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE780()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8de78d, esi);
    return {};
}
// @lift 008DE7B0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008DE7B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = At<uint32_t>((ecx + 0x34));
    eax = At<uint32_t>(ecx);
    edx = At<uint32_t>((eax + 0x34));
    return eax;
}
// @lift 008DE7C0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_008DE7C0(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self);
    return {};
}
// @lift 008DE7E0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DE7E0(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x49)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE7F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008DE7F0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, esi);
    return {};
}
// @lift 008DE810 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DE810(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x3c)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DE820 branches=2 indirect=0 residual=2
uint32_t table_dispatch_008DE820()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008DE830;
    ecx = returnAddress;
    At<uint32_t>(ecx) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE830:
    eax = At<uint32_t>((eax + 0x68));
    if (!ZeroFlag()) goto L_008DE840;
    edx = returnAddress;
    At<uint32_t>(edx) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008DE840:
    eax = At<uint32_t>((eax + 4));
    edx = returnAddress;
    At<uint32_t>(edx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DEA30 branches=6 indirect=0 residual=2 this=ecx
uint32_t table_dispatch_008DEA30(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    double fp0;
    uint32_t returnAddress;
    XmmReg _s;

    fp0 = At<float>((self + 0x54));
    eax = returnAddress;
    At<float>(eax) = fp0;
    edx = At<uint32_t>((self + 0x7c));
    xmm0.f32[0] = At<float>((edx + 4));
    At<float>((eax + 4)) = xmm0.f32[0];
    edx = At<uint32_t>((self + 0x30));
    if ((edx & edx) == 0) goto L_008DEA5B;
    xmm1.f32[0] = At<float>((edx + 0x18));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 4)) = xmm1.f32[0];
    L_008DEA5B:
    edx = At<uint32_t>((self + 0x7c));
    fp0 = At<float>((edx + 8));
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    At<float>((eax + 8)) = fp0;
    edx = At<uint32_t>((self + 0x7c));
    xmm0.f32[0] = At<float>((edx + 0xc));
    if ((CarryFlag()||ZeroFlag())) goto L_008DEA77;
    xmm0.f32[0] = xmm1.f32[0];
    L_008DEA77:
    At<float>((eax + 0xc)) = xmm0.f32[0];
    edx = At<uint32_t>((self + 0x30));
    if ((edx & edx) == 0) goto L_008DEA91;
    xmm2.f32[0] = At<float>((edx + 0x20));
    xmm2.f32[0] = (xmm2.f32[0] + xmm0.f32[0]);
    At<float>((eax + 0xc)) = xmm2.f32[0];
    L_008DEA91:
    edx = At<uint32_t>((self + 0x7c));
    xmm0.f32[0] = At<float>((edx + 0x10));
    if ((CarryFlag()||ZeroFlag())) goto L_008DEAA1;
    xmm0.f32[0] = xmm1.f32[0];
    L_008DEAA1:
    At<float>((eax + 0x10)) = xmm0.f32[0];
    edx = At<uint32_t>((self + 0x30));
    if ((edx & edx) == 0) goto L_008DEABB;
    xmm1.f32[0] = At<float>((edx + 0x24));
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    At<float>((eax + 0x10)) = xmm1.f32[0];
    L_008DEABB:
    edx = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 0x18)) = edx;
    edx = At<uint32_t>((self + 0x68));
    if ((edx & edx) == 0) goto L_008DEAD0;
    edx = At<uint32_t>((edx + 8));
    At<uint32_t>((eax + 0x14)) = edx;
    goto L_008DEAD7;
    L_008DEAD0:
    At<uint32_t>((eax + 0x14)) = 0xffffffff;
    L_008DEAD7:
    edx = (edx ^ edx);
    edx = (edx & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    At<uint32_t>((eax + 0x1c)) = edx;
    edx = At<uint32_t>((self + 0x154));
    At<uint32_t>((eax + 0x24)) = edx;
    At<uint8_t>((self + 0x50)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DEB00 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DEB00(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((StackPointer() + 4));
    eax = eax + eax;
    xmm0.f32[0] = At<float>((edx + (eax * 8)));
    At<float>((self + 0x198)) = xmm1.f32[0];
    At<float>((self + 0x19c)) = xmm0.f32[0];
    At<uint8_t>((self + 0x194)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DEB30 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DEB30(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((StackPointer() + 4));
    eax = (eax + (eax * 2));
    xmm0.f32[0] = At<float>((edx + (eax * 4)));
    At<float>((self + 0x18c)) = xmm1.f32[0];
    At<float>((self + 0x190)) = xmm0.f32[0];
    At<uint8_t>((self + 0x188)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DEB60 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DEB60(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((edx + (eax * 8)));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    edx = (edx + (eax * 8));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 4);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DEB90 branches=2 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DEB90(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x30));
    if ((eax & eax) == 0) goto L_008DEBA0;
    if (At<uint32_t>((eax + 0xb4)) != 0) goto L_008DEBC8;
    L_008DEBA0:
    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((edx + (eax * 4)));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    edx = (edx + (eax * 4));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 2);
    L_008DEBC8:
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008DECE0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DECE0(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x80));
    if (static_cast<uint8_t>(returnAddress) == 0) goto L_008DED00;
    At<uint32_t>((eax + 0x14)) = (At<uint32_t>((eax + 0x14)) | 1);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x400);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_008DED00:
    At<uint32_t>((eax + 0x14)) = (At<uint32_t>((eax + 0x14)) & 0xfffffffe);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x400);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DED20 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008DED20(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x80));
    if (static_cast<uint8_t>(returnAddress) == 0) goto L_008DED40;
    At<uint32_t>((eax + 0x10)) = (At<uint32_t>((eax + 0x10)) | 1);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x200);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_008DED40:
    At<uint32_t>((eax + 0x10)) = (At<uint32_t>((eax + 0x10)) & 0xfffffffe);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x200);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008DED80 branches=3 indirect=0 residual=4 this=xmm0
uint32_t table_dispatch_008DED80(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    XmmReg xmm0;
    uint32_t returnAddress;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    uint32_t loc_m8;
    XmmReg _s;

    eax = returnAddress;
    ebx = (ebx ^ ebx);
    if (eax == 0) goto L_008DEE4E;
    ft0 = fpu_top;
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    fp0 = At<uint32_t>((StackPointer() + 0x10));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = g_A58E30;
    fp0 = (fp0 * static_cast<float>(g_A176EC));
    fp1 = g_A58E30;
    st[(ft0 + 0) & 7] = fp0;
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 1) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp0 = (fp0) / (fp1);
    At<uint16_t>((StackPointer() + 0x10)) = FpuControlWord();
    eax = static_cast<uint16_t>(returnAddress);
    eax = (eax | 0xc00);
    At<uint32_t>((StackPointer() + 4)) = eax;
    //? fpu_set_cw(c, rd16((_r_esp + 0x00000004u)));
    //? wri64(c, (_r_esp + 0x00000004u), _fp0);
    eax = loc_m8;
    //? fpu_set_cw(c, rd16((_r_esp + 0x00000010u)));
    fpu_top = (ft0 + 2) & 7;
    edx = At<uint32_t>((ecx + 0x164));
    if (edx == 0) goto L_008DEDF6;
    if (!ZeroFlag()) goto L_008DEE06;
    L_008DEDF6:
    xmm0.f32[0] = static_cast<float>(g_94679C);
    At<float>((ecx + 0x16c)) = xmm0.f32[0];
    L_008DEE06:
    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x16c));
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    edx = eax;
    fp0 = -fp0;
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    fp1 = At<uint32_t>((StackPointer() + 0x10));
    At<float>((ecx + 0x170)) = xmm0.f32[0];
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 1) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp0 = (fp0) / (fp1);
    At<uint32_t>((ecx + 0x168)) = eax;
    At<uint32_t>((ecx + 0x164)) = 2;
    eax = (eax ^ eax);
    ebx = Pop32();
    At<float>((ecx + 0x174)) = fp0;
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    edx = edx;
    ebx = ebx;
    return eax;
    L_008DEE4E:
    At<uint8_t>((ecx + 0x3e)) = (ebx & 0xFFu);
    At<uint8_t>((ecx + 0x49)) = (ebx & 0xFFu);
    eax = (eax ^ eax);
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0AB0 branches=9 indirect=0 residual=2 this=ecx
uint32_t render__helper_008E0AB0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg _s;
    int64_t _p;

    if (At<uint32_t>((self + 0x14)) == 0) goto L_008E0B3A;
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    xmm3.f32[0] = static_cast<float>(g_94679C);
    esi = (esi ^ esi);
    edi = 1;
    edi = edi;
    L_008E0AD0:
    if ((At<uint32_t>((self + 0x14)) & edi) == 0) goto L_008E0B30;
    eax = At<uint32_t>((self + 4));
    if (esi > 2) goto L_008E0B03;
    xmm0.f32[0] = xmm2.f32[0];
    if ((eax & eax) == 0) goto L_008E0B28;
    edx = At<uint32_t>((self + 8));
    _p = ((int64_t)(int32_t)(eax) * esi);
    eax = (uint32_t)_p;
    eax = (edx + (eax * 4));
    edx = At<uint32_t>((self + 4));
    L_008E0AF0:
    xmm1.f32[0] = At<float>(eax);
    eax = eax + 4;
    edx = edx - 1;
    xmm1.f32[0] = (xmm1.f32[0] + xmm0.f32[0]);
    xmm0.f32[0] = xmm1.f32[0];
    if (edx != 1) goto L_008E0AF0;
    goto L_008E0B28;
    L_008E0B03:
    xmm0.f32[0] = xmm3.f32[0];
    if ((eax & eax) == 0) goto L_008E0B28;
    edx = At<uint32_t>((self + 8));
    _p = ((int64_t)(int32_t)(eax) * esi);
    eax = (uint32_t)_p;
    eax = (edx + (eax * 4));
    edx = At<uint32_t>((self + 4));
    L_008E0B16:
    xmm1.f32[0] = At<float>(eax);
    if ((CarryFlag()||ZeroFlag())) goto L_008E0B22;
    xmm0.f32[0] = xmm1.f32[0];
    L_008E0B22:
    eax = eax + 4;
    edx = edx - 1;
    if (!ZeroFlag()) goto L_008E0B16;
    L_008E0B28:
    eax = At<uint32_t>((self + 0xc));
    At<float>((eax + (esi * 4))) = xmm0.f32[0];
    L_008E0B30:
    esi = esi + 1;
    edi = RotateLeft<uint32_t>(1, 4);
    if (esi < 5) goto L_008E0AD0;
    edi = Pop32();
    esi = Pop32();
    L_008E0B3A:
    edx = At<uint32_t>((self + 0x14));
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x14)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0DF0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0DF0()
{
    uint32_t eax;

    eax = 2;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0E20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E20()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0E30 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E30()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0E40 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E40()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008E0E50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E50()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008E0E70 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E70()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0E80 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E80()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0E90 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0E90()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E0FA0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E0FA0()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E1070 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E1070(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 0x8e1265, ecx, ecx, 0x8e1249, eax, 0, 0x8e1233, eax, ecx, 0x8e120a, eax, 0x8e11f8, eax, 0x8e11e7, eax, 0x8e11d3, eax, 0x8e11a0, eax, 0x8e118f, eax, 0x8e117e, ecx, 0x8e1166, ecx, 0x8e1135, eax, 0x8e1123, 0x8e111a, 0, 0x8e10ff, ecx, 0x8e10e7, ecx, 0x8e10cf, eax, ecx, esi);
    return eax;
}
// @lift 008E1280 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E1280()
{
    uint32_t eax;

    eax = 0x80000013;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E12D0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E12D0()
{
    uint32_t eax;
    uint32_t edx;

    VCall(eax, edx, edx, edx, edx, 0);
    return eax;
}
// @lift 008E1300 branches=2 indirect=0 residual=0
uint32_t table_dispatch_008E1300()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint32_t loc_m0;

    if (At<uint32_t>((ecx + 0xc)) == 0) goto L_008E1337;
    esi = returnAddress;
    ecx = ecx + 0x34;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    hash_lookup_1024_00892920();
    esi = Pop32();
    if (eax == 0xffffffff) goto L_008E1325;
    ecx = loc_m0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008E1325:
    edx = loc_m0;
    At<uint32_t>(edx) = 0xffffffff;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008E1337:
    eax = loc_m0;
    At<uint32_t>(eax) = 0xffffffff;
    eax = 0x80000013;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E1820 branches=4 indirect=0 residual=0 args=1
uint32_t table_dispatch_008E1820(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint32_t loc_m0;

    esi = ecx;
    eax = At<uint32_t>((esi + 0x2c));
    if ((eax & eax) == 0) goto L_008E186C;
    ecx = At<uint32_t>((esi + 0x28));
    edi = returnAddress;
    ecx = (ecx + ecx);
    if (edi >= ecx) goto L_008E186C;
    if (At<uint32_t>((eax + (edi * 4))) != 0) goto L_008E1859;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    msg_masterbus_008E1350(edi, edi, esi);
    if ((eax & eax) == 0) goto L_008E1859;
    edx = loc_m0;
    edi = Pop32();
    At<uint32_t>(edx) = 0;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E1859:
    eax = At<uint32_t>((esi + 0x2c));
    ecx = At<uint32_t>((eax + (edi * 4)));
    edx = a0;
    edi = Pop32();
    At<uint32_t>(edx) = ecx;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E186C:
    edi = Pop32();
    eax = 0x80000011;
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
// @lift 008E1E50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E1E50()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E1E60 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E1E60()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 008E1E80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E1E80()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8e1e8e, esi);
    return {};
}
// @lift 008E1EA0 branches=0 indirect=0 residual=0 this=xmm0
uint32_t table_dispatch_008E1EA0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    XmmReg xmm0;
    int64_t _p;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 4));
    ecx = At<uint32_t>((eax + 0x14));
    xmm0.f32[0] = At<float>((StackPointer() + 8));
    ecx = (ecx + 2);
    _p = ((int64_t)(int32_t)(ecx) * At<uint32_t>((eax + 0x18)));
    ecx = (uint32_t)_p;
    ecx = ecx + returnAddress;
    At<float>(((eax + (ecx * 4)) + 0x40)) = xmm0.f32[0];
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E1F10 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E1F10(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2050 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E2050(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, eax, ecx, 0x8e2104, ecx, 0x8e20ee, eax, esi, 0x8e20b9, ecx, 0x8e20a3, eax, esi, 0x8e2090, 0x8e2085, eax, esi);
    return eax;
}
// @lift 008E2310 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E2310(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, eax, esi, 0x8e248e, eax, 0x8e2464, eax, 0x8e2455, 0x8e2427, eax, 0x8e23fe, eax, ecx, 0x8e23e4, 0x8e23d9, eax, 0x8e23b6, eax, esi, 0x8e23a3, 0x8e2375, esi);
    return eax;
}
// @lift 008E24F0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E24F0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008E2510 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008E2510(uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    At<uint32_t>(eax) = 0;
    eax = 0x80000011;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2530 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E2530()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2550 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E2550()
{
    uint32_t eax;

    eax = 0x80000013;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2590 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E2590()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E25B0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E25B0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E26D0 branches=0 indirect=1 residual=0 this=xmm0 args=6
uint32_t table_dispatch_008E26D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edx, 0x8e2a84, edx, 0xffffffff, 0x8e2791, ecx, 0x8e2779, 0, 0x8e276a, edx, 0xffffffff, 0x8e274a, esi, edi, esi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008E2BF0 branches=6 indirect=0 residual=1 args=1
uint32_t table_dispatch_008E2BF0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;

    eax = returnAddress;
    esi = ecx;
    if (At<uint32_t>(eax) != 0) goto L_008E2C66;
    if (At<uint8_t>((eax + 4)) != 1) goto L_008E2C66;
    if (At<uint8_t>((eax + 5)) != 2) goto L_008E2C66;
    if (At<uint8_t>((eax + 6)) != 3) goto L_008E2C66;
    if (At<uint8_t>((eax + 7)) != 0) goto L_008E2C66;
    ecx = a0;
    At<uint32_t>((esi + 4)) = eax;
    At<uint32_t>((esi + 8)) = ecx;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x10)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    global_hook_dispatch(edx, esi);
    At<uint32_t>((esi + 0x14)) = eax;
    if (!ZeroFlag()) goto L_008E2C44;
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008E2C44:
    ecx = At<uint32_t>((esi + 0x10));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    memset(eax, 0, ecx);
    edx = At<uint32_t>((esi + 4));
    edx = (edx + 0x20);
    At<uint32_t>((esi + 0xc)) = edx;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008E2C66:
    eax = 0x80000015;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2C70 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008E2C70(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    edx = At<uint32_t>((self + 0x48));
    if (!ZeroFlag()) goto L_008E2C7F;
    eax = 0x80000000;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008E2C7F:
    eax = returnAddress;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x4c));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0x50));
    At<uint32_t>((eax + 8)) = edx;
    self = At<uint32_t>((self + 0x54));
    At<uint32_t>((eax + 0xc)) = self;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2CE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E2CE0()
{
    uint32_t eax;
    uint32_t edx;

    VCall(eax, edx, edx, edx, edx, 0);
    return eax;
}
// @lift 008E33D0 branches=1 indirect=0 residual=0
uint32_t table_dispatch_008E33D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint32_t loc_m0;

    esi = returnAddress;
    ecx = ecx + 0x5c;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    hash_lookup_1024_00892920();
    esi = Pop32();
    if (eax == 0xffffffff) goto L_008E33EF;
    ecx = loc_m0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008E33EF:
    edx = loc_m0;
    At<uint32_t>(edx) = 0xffffffff;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E3540 branches=3 indirect=0 residual=0 args=2
uint32_t table_dispatch_008E3540(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;

    edi = returnAddress;
    esi = ecx;
    if (edi < At<uint32_t>((esi + 0x1c))) goto L_008E3557;
    edi = Pop32();
    eax = 0x80000011;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E3557:
    eax = At<uint32_t>((esi + 0x20));
    if (At<uint32_t>((eax + (edi * 4))) != 0) goto L_008E357A;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_dton_record_apply_008E3410(esi, edi);
    if ((eax & eax) == 0) goto L_008E357A;
    ecx = returnAddress;
    edi = Pop32();
    At<uint32_t>(ecx) = 0;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E357A:
    edx = At<uint32_t>((esi + 0x20));
    eax = At<uint32_t>((edx + (edi * 4)));
    ecx = a1;
    edi = Pop32();
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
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
// @lift 008E3930 branches=0 indirect=1 residual=0 args=5
uint32_t table_dispatch_008E3930(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943470, ecx, esi, 0x8e3d21, ecx, 0, 0x1000, 0x8e3d03, eax, 0x8e3cf0, eax, 0, edx, 0x8e3cd2, ecx, 0x8e3c9f, ebx, 0, 0x8e3c74, eax, 0x8e3c6a, ebx, edx, 0x8e3c31, eax, 0, ecx, 0x8e3c13, edx, 0x8e3bc3, 8, edx, 0x8e3b7d, eax, 0, ecx, 0x8e3b55, eax, 0x8e3b07, eax, edx, ecx, 0x8e3af1, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008E4BE0 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008E4BE0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    edx = At<uint32_t>((self + 0x2c));
    if (!ZeroFlag()) goto L_008E4BEF;
    eax = 0x80000000;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008E4BEF:
    eax = returnAddress;
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0x30));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0x34));
    At<uint32_t>((eax + 8)) = edx;
    self = At<uint32_t>((self + 0x38));
    At<uint32_t>((eax + 0xc)) = self;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E4C30 branches=8 indirect=0 residual=6 this=ecx
uint32_t table_dispatch_008E4C30(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    uint32_t returnAddress;
    uint32_t _jt;
    double fp0;

    self = At<uint32_t>((self + 0x20));
    eax = (self + 0x10);
    self = At<uint32_t>((self + 0xc));
    esi = (esi ^ esi);
    if ((self & self) == 0) goto L_008E4C77;
    edx = returnAddress;
    L_008E4C44:
    if (((self & 0xFFu) & 1) == 0) goto L_008E4C72;
    if (esi > 3) goto L_008E4C72;
    _jt = At<uint32_t>(((esi * 4) + g_8E4C80));
    if (_jt==g_8E4C55) goto L_008E4C55;
    if (_jt==g_8E4C5C) goto L_008E4C5C;
    if (_jt==g_8E4C63) goto L_008E4C63;
    if (_jt==g_8E4C6A) goto L_008E4C6A;
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008E4C55:
    fp0 = At<float>(eax);
    At<float>((edx + 0x14)) = fp0;
    goto L_008E4C6F;
    L_008E4C5C:
    fp0 = At<float>(eax);
    At<float>((edx + 0x18)) = fp0;
    goto L_008E4C6F;
    L_008E4C63:
    fp0 = At<float>(eax);
    At<float>((edx + 0x1c)) = fp0;
    goto L_008E4C6F;
    L_008E4C6A:
    fp0 = At<float>(eax);
    At<float>((edx + 0x20)) = fp0;
    L_008E4C6F:
    eax = eax + 4;
    L_008E4C72:
    esi = esi + 1;
    self = (1 >> 4);
    if (!ZeroFlag()) goto L_008E4C44;
    L_008E4C77:
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E4C90 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E4C90()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E4CB0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E4CB0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E4EB0 branches=4 indirect=0 residual=1 args=6
uint32_t table_dispatch_008E4EB0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint32_t loc_m0;
    uint32_t loc_m4;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;
    double fp8;
    double fp9;
    double fp10;
    double fp11;
    double fp12;
    double fp13;
    double fp14;
    double fp15;
    double fp16;
    double fp17;
    double fp18;
    double fp19;
    double fp20;
    double fp21;
    double fp22;
    double fp23;

    edx = returnAddress;
    At<uint32_t>((StackPointer() + 4)) = ecx;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    eax = At<uint32_t>((ecx + 0x18));
    if (!ZeroFlag()) goto L_008E50FA;
    eax = At<uint32_t>((ecx + 0x28));
    ecx = (edx + (edx * 2));
    edx = At<uint32_t>((eax + 0xc));
    ecx = (edx + (ecx * 4));
    ebx = At<uint32_t>(((ecx + (eax * 1)) + 0xc));
    edi = a0;
    eax = (ebx + (ebx * 2));
    eax = ((eax * 8) + 0x14);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    edi = edi + StackFrameBase();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, edi, esi, ebx);
    edx = loc_m0;
    esi = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(esi, 0, edx);
    eax = At<uint32_t>(StackFrameBase());
    ecx = a4;
    edx = loc_m4;
    eax = (eax + StackFrameBase());
    At<uint32_t>(esi) = eax;
    At<uint32_t>((esi + 4)) = ecx;
    eax = (esi + 0x14);
    ecx = (ecx ^ ecx);
    At<uint32_t>((esi + 8)) = edx;
    At<uint32_t>((esi + 0xc)) = ebx;
    At<uint32_t>((esi + 0x10)) = eax;
    if ((int32_t)ebx < (int32_t)4) goto L_008E508F;
    edx = (ebx + 0xfffffffc);
    edx = (2 >> 4);
    ecx = 0x40;
    ecx = (ecx - edi);
    edx = (edx + 1);
    At<uint32_t>((StackPointer() + 0x20)) = ecx;
    At<uint32_t>((StackPointer() + 0x10)) = edx;
    ecx = 0xfffffff8;
    ecx = (ecx - edi);
    edx = (edx + edx);
    edx = (edx + edx);
    eax = (edi + 8);
    At<uint32_t>((StackPointer() + 0x1c)) = StackFrameBase();
    At<uint32_t>((StackPointer() + 0x18)) = ecx;
    At<uint32_t>((StackPointer() + 0x24)) = edx;
    goto L_008E4F88;
    L_008E4F80:
    ecx = returnAddress;
    L_008E4F88:
    edx = At<uint32_t>((esi + 0x10));
    fp0 = At<float>((eax + 0xfffffff8));
    ecx = (ecx + eax);
    At<float>((ecx + (edx * 1))) = fp0;
    edx = At<uint32_t>((esi + 0x10));
    fp1 = At<float>((eax + 0xfffffffc));
    At<float>(((ecx + (edx * 1)) + 4)) = fp1;
    edx = At<uint32_t>((esi + 0x10));
    fp2 = At<float>(eax);
    At<float>(((ecx + (edx * 1)) + 8)) = fp2;
    edx = At<uint32_t>((esi + 0x10));
    fp3 = At<float>((eax + 4));
    At<float>(((ecx + (edx * 1)) + 0xc)) = fp3;
    edx = At<uint32_t>((esi + 0x10));
    fp4 = At<float>((eax + 8));
    At<float>(((ecx + (edx * 1)) + 0x10)) = fp4;
    edx = At<uint32_t>((esi + 0x10));
    fp5 = At<float>((eax + 0xc));
    At<float>(((ecx + (edx * 1)) + 0x14)) = fp5;
    edx = At<uint32_t>((esi + 0x10));
    fp6 = At<float>((eax + 0x10));
    At<float>(((ecx + (edx * 1)) + 0x18)) = fp6;
    edx = At<uint32_t>((esi + 0x10));
    fp7 = At<float>((eax + 0x14));
    At<float>(((ecx + (edx * 1)) + 0x1c)) = fp7;
    edx = At<uint32_t>((esi + 0x10));
    fp8 = At<float>((eax + 0x18));
    At<float>(((ecx + (edx * 1)) + 0x20)) = fp8;
    edx = At<uint32_t>((esi + 0x10));
    fp9 = At<float>((eax + 0x1c));
    At<float>(((ecx + (edx * 1)) + 0x24)) = fp9;
    edx = At<uint32_t>((esi + 0x10));
    fp10 = At<float>((eax + 0x20));
    At<float>(((ecx + (edx * 1)) + 0x28)) = fp10;
    edx = At<uint32_t>((esi + 0x10));
    fp11 = At<float>((eax + 0x24));
    At<float>(((ecx + (edx * 1)) + 0x2c)) = fp11;
    edx = At<uint32_t>((esi + 0x10));
    fp12 = At<float>((eax + 0x28));
    At<float>((edx + (StackFrameBase() * 1))) = fp12;
    edx = At<uint32_t>((esi + 0x10));
    fp13 = At<float>((eax + 0x2c));
    At<float>(((ecx + (edx * 1)) + 0x34)) = fp13;
    edx = At<uint32_t>((esi + 0x10));
    fp14 = At<float>((eax + 0x30));
    At<float>(((ecx + (edx * 1)) + 0x38)) = fp14;
    edx = At<uint32_t>((esi + 0x10));
    fp15 = At<float>((eax + 0x34));
    At<float>(((ecx + (edx * 1)) + 0x3c)) = fp15;
    edx = At<uint32_t>((esi + 0x10));
    fp16 = At<float>((eax + 0x38));
    At<float>(((ecx + (edx * 1)) + 0x40)) = fp16;
    edx = At<uint32_t>((esi + 0x10));
    fp17 = At<float>((eax + 0x3c));
    At<float>(((ecx + (edx * 1)) + 0x44)) = fp17;
    fp18 = At<float>((eax + 0x40));
    edx = a1;
    edx = (edx + eax);
    At<float>((edx + (StackFrameBase() * 1))) = fp18;
    edx = At<uint32_t>((esi + 0x10));
    fp19 = At<float>((eax + 0x44));
    eax = (eax + 0x60);
    At<uint32_t>((StackPointer() + 0x10)) = (loc_m4 - 1);
    At<float>(((ecx + (edx * 1)) + 0x4c)) = fp19;
    edx = At<uint32_t>((esi + 0x10));
    fp20 = At<float>((eax + 0xffffffe8));
    At<float>(((ecx + (edx * 1)) + 0x50)) = fp20;
    edx = At<uint32_t>((esi + 0x10));
    fp21 = At<float>((eax + 0xffffffec));
    At<float>(((ecx + (edx * 1)) + 0x54)) = fp21;
    edx = At<uint32_t>((esi + 0x10));
    fp22 = At<float>((eax + 0xfffffff0));
    At<float>(((ecx + (edx * 1)) + 0x58)) = fp22;
    edx = At<uint32_t>((esi + 0x10));
    fp23 = At<float>((eax + 0xfffffff4));
    At<float>(((ecx + (edx * 1)) + 0x5c)) = fp23;
    if (ebx != 4) goto L_008E4F80;
    ecx = a2;
    L_008E508F:
    eax = (ecx + (ecx * 2));
    eax = (eax + eax);
    eax = (eax + eax);
    eax = (eax + eax);
    ebx = (ebx - ecx);
    edi = edi;
    L_008E50A0:
    ecx = At<uint32_t>((esi + 0x10));
    fp0 = At<float>((eax + (edi * 1)));
    At<float>((eax + (ecx * 1))) = fp0;
    edx = At<uint32_t>((esi + 0x10));
    fp1 = At<float>(((eax + (edi * 1)) + 4));
    eax = (eax + 0x18);
    ebx = ebx - 1;
    At<float>(((edx + (eax * 1)) + 0xffffffec)) = fp1;
    ecx = At<uint32_t>((esi + 0x10));
    fp2 = At<float>(((eax + (edi * 1)) + 0xfffffff0));
    At<float>(((ecx + (eax * 1)) + 0xfffffff0)) = fp2;
    edx = At<uint32_t>((esi + 0x10));
    fp3 = At<float>(((eax + (edi * 1)) + 0xfffffff4));
    At<float>(((edx + (eax * 1)) + 0xfffffff4)) = fp3;
    ecx = At<uint32_t>((esi + 0x10));
    fp4 = At<float>(((eax + (edi * 1)) + 0xfffffff8));
    At<float>(((ecx + (eax * 1)) + 0xfffffff8)) = fp4;
    edx = At<uint32_t>((esi + 0x10));
    fp5 = At<float>(((eax + (edi * 1)) + 0xfffffffc));
    At<float>(((edx + (eax * 1)) + 0xfffffffc)) = fp5;
    if (ebx != 1) goto L_008E50A0;
    eax = loc_m0;
    ecx = At<uint32_t>((eax + 0x18));
    edx = a4;
    edi = Pop32();
    At<uint32_t>((ecx + (edx * 4))) = esi;
    esi = Pop32();
    ecx = eax;
    ebx = Pop32();
    L_008E50FA:
    eax = At<uint32_t>((ecx + 0x18));
    ecx = At<uint32_t>((eax + (edx * 4)));
    edx = a5;
    At<uint32_t>(edx) = ecx;
    eax = (eax ^ eax);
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
// @lift 008E5110 branches=5 indirect=0 residual=2 this=xmm0 args=7
uint32_t table_dispatch_008E5110(uint32_t, uint32_t a0, uint32_t a1, uint32_t, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t returnAddress;
    double fp0;
    double fp1;

    edx = returnAddress;
    At<uint32_t>((StackPointer() + 0xc)) = ecx;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    esi = At<uint32_t>((ecx + 0x14));
    eax = (eax ^ eax);
    if (!ZeroFlag()) goto L_008E52BB;
    ecx = At<uint32_t>((ecx + 0x24));
    esi = At<uint32_t>((ecx + 0xc));
    edx = (edx + (edx * 4));
    edx = (esi + (edx * 4));
    esi = ((edx + (ecx * 1)) + 8);
    ecx = At<uint32_t>((esi + 0x10));
    ebx = (StackFrameBase() + (StackFrameBase() * 4));
    ebx = (ebx + ebx);
    ebx = (ebx + ebx);
    ecx = (ecx + esi);
    edx = (edx ^ edx);
    At<uint32_t>((StackPointer() + 0x10)) = eax;
    edi = (ebx + 0x1c);
    At<uint32_t>((StackPointer() + 0x24)) = ecx;
    if ((int32_t)StackFrameBase() < (int32_t)2) goto L_008E51B2;
    edx = (StackFrameBase() + 0xfffffffe);
    edx = (1 >> 4);
    edx = (edx + 1);
    ecx = (ecx + 0x20);
    At<uint32_t>((StackPointer() + 0x18)) = edx;
    edx = (edx + edx);
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    At<uint32_t>((StackPointer() + 0x20)) = edx;
    L_008E5186:
    edx = At<uint32_t>((ecx + 0xffffffec));
    ecx = At<uint32_t>(ecx);
    eax = (eax + (edx * 8));
    edx = returnAddress;
    ecx = (edx + (ecx * 8));
    At<uint32_t>((StackPointer() + 0x10)) = ecx;
    ecx = a0;
    ecx = (ecx + 0x28);
    At<uint32_t>((StackPointer() + 0x18)) = (a1 - 1);
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    if (StackFrameBase() != 2) goto L_008E5186;
    edx = a3;
    ecx = a4;
    L_008E51B2:
    edx = (edx + (edx * 4));
    ecx = At<uint32_t>(((ecx + (edx * 4)) + 0xc));
    edi = (edi + (ecx * 8));
    eax = (eax + returnAddress);
    edi = edi + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edi, edi, ebx, esi);
    xmm0.u64[0] = static_cast<uint64_t>(g_948C14);
    xmm0.u64[1] = 0;
    ecx = g_948C2C;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C1C);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C24);
    xmm0.u64[1] = 0;
    At<double>((eax + 0x10)) = xmm0.f64[0];
    At<uint32_t>((eax + 0x18)) = ecx;
    edx = At<uint32_t>(esi);
    ecx = a5;
    At<uint32_t>((eax + 8)) = edi;
    edx = (edx + esi);
    ecx = (ecx + 0x10000000);
    At<uint32_t>(eax) = edx;
    At<uint32_t>((eax + 4)) = ecx;
    fp0 = At<float>((esi + 4));
    At<float>((eax + 0xc)) = fp0;
    edi = (eax + 0x1c);
    fp1 = At<float>((esi + 8));
    At<uint32_t>((eax + 0x18)) = edi;
    edi = (edi + ebx);
    At<float>((eax + 0x10)) = fp1;
    At<uint32_t>((eax + 0x14)) = StackFrameBase();
    ebx = At<uint32_t>((esi + 0x10));
    ebx = (ebx + esi);
    if ((StackFrameBase() & StackFrameBase()) == 0) goto L_008E52A2;
    ecx = (ecx ^ ecx);
    At<uint32_t>((StackPointer() + 0x18)) = StackFrameBase();
    ebx = ebx;
    L_008E5240:
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 0xc));
    At<uint32_t>(((ecx + (edx * 1)) + 0xc)) = esi;
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>((ebx + (ecx * 1)));
    At<uint32_t>((ecx + (edx * 1))) = esi;
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 4));
    At<uint32_t>(((ecx + (edx * 1)) + 4)) = esi;
    edx = At<uint32_t>((eax + 0x18));
    At<uint32_t>(((ecx + (edx * 1)) + 0x10)) = edi;
    esi = At<uint32_t>(((ebx + (ecx * 1)) + 0x10));
    esi = (esi + ecx);
    edx = (edx ^ edx);
    esi = (esi + ebx);
    fp0 = At<float>((esi + (edx * 8)));
    edx = (edx + 1);
    At<float>(edi) = fp0;
    edi = (edi + 8);
    fp1 = At<float>(((esi + (edx * 8)) + 0xfffffffc));
    At<float>((edi + 0xfffffffc)) = fp1;
    ecx = (ecx + 0x14);
    At<uint32_t>((StackPointer() + 0x18)) = (a0 - 1);
    if (!ZeroFlag()) goto L_008E5240;
    L_008E52A2:
    ecx = a1;
    edx = At<uint32_t>((ecx + 0x14));
    ecx = a5;
    edi = Pop32();
    At<uint32_t>((edx + (ecx * 4))) = eax;
    ecx = a1;
    edx = a5;
    ebx = Pop32();
    L_008E52BB:
    eax = At<uint32_t>((ecx + 0x14));
    ecx = At<uint32_t>((eax + (edx * 4)));
    edx = a6;
    At<uint32_t>(edx) = ecx;
    eax = (eax ^ eax);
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
// @lift 008E52D0 branches=25 indirect=0 residual=12 args=2
uint32_t table_dispatch_008E52D0(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;
    uint32_t _jt;

    edx = returnAddress;
    esi = ecx;
    if (At<uint32_t>(edx) == 0x3353554e) goto L_008E52E8;
    L_008E52DF:
    eax = 0x80000015;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E52E8:
    if (At<uint32_t>((edx + 8)) != 0x33464e43) goto L_008E52DF;
    eax = a1;
    At<uint32_t>((esi + 4)) = edx;
    At<uint32_t>((esi + 8)) = eax;
    if (At<uint32_t>((edx + 0xc)) != 0x20434f54) goto L_008E52DF;
    ecx = At<uint32_t>((edx + 0x10));
    ecx = (ecx + 0x14);
    if ((CarryFlag()||ZeroFlag())) goto L_008E5366;
    ebx = (edx + 0x18);
    goto L_008E5320;
    L_008E5320:
    eax = At<uint32_t>(ebx);
    edi = (ecx + (edx * 1));
    if (eax > 0x4e545441) goto L_008E534B;
    if (eax == 0x4e545441) goto L_008E5346;
    if (eax == 0) goto L_008E5341;
    if (!ZeroFlag()) goto L_008E5355;
    At<uint32_t>((esi + 0x28)) = edi;
    goto L_008E5355;
    L_008E5341:
    At<uint32_t>((esi + 0x20)) = edi;
    goto L_008E5355;
    L_008E5346:
    At<uint32_t>((esi + 0x24)) = edi;
    goto L_008E5355;
    L_008E534B:
    if (!ZeroFlag()) goto L_008E5355;
    At<uint32_t>((esi + 0x1c)) = edi;
    L_008E5355:
    eax = At<uint32_t>((ebx + 4));
    ebx = (ebx + 8);
    ecx = ((ecx + (eax * 1)) + 8);
    if (StackFrameBase() < At<uint32_t>((edx + 0x14))) goto L_008E5320;
    ebx = Pop32();
    L_008E5366:
    ecx = At<uint32_t>((esi + 0x1c));
    eax = (ecx + 0x10);
    ecx = At<uint32_t>((ecx + 0xc));
    edi = (edi ^ edi);
    if ((ecx & ecx) == 0) goto L_008E53D2;
    L_008E5375:
    if (((ecx & 0xFFu) & 1) == 0) goto L_008E53CD;
    if (edi > 7) goto L_008E53CD;
    _jt = At<uint32_t>(((edi * 4) + g_8E545C));
    if (_jt==g_8E5386) goto L_008E5386;
    if (_jt==g_8E539F) goto L_008E539F;
    if (_jt==g_8E53A7) goto L_008E53A7;
    if (_jt==g_8E53B1) goto L_008E53B1;
    if (_jt==g_8E53BB) goto L_008E53BB;
    if (_jt==g_8E53CD) goto L_008E53CD;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008E5386:
    edx = At<uint32_t>(eax);
    edx = (edx & 0xffff0000);
    if (edx != 0x30000) goto L_008E5435;
    eax = eax + 4;
    goto L_008E53CD;
    L_008E539F:
    edx = (eax + 1);
    At<uint32_t>((esi + 0x2c)) = edx;
    goto L_008E53C1;
    L_008E53A7:
    edx = At<uint32_t>(eax);
    eax = eax + 4;
    At<uint32_t>((esi + 0x30)) = edx;
    goto L_008E53CD;
    L_008E53B1:
    edx = At<uint32_t>(eax);
    eax = eax + 4;
    At<uint32_t>((esi + 0x34)) = edx;
    goto L_008E53CD;
    L_008E53BB:
    edx = (eax + 1);
    At<uint32_t>((esi + 0x38)) = edx;
    L_008E53C1:
    edx = At<uint8_t>(eax);
    edx = edx + 4;
    edx = (2 >> 4);
    eax = (eax + (edx * 4));
    L_008E53CD:
    edi = edi + 1;
    ecx = (1 >> 4);
    if (!ZeroFlag()) goto L_008E5375;
    L_008E53D2:
    eax = At<uint32_t>((esi + 0x24));
    if ((eax & eax) == 0) goto L_008E5406;
    eax = At<uint32_t>((eax + 8));
    At<uint32_t>((esi + 0xc)) = eax;
    eax = (eax + eax);
    eax = eax + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(eax, ebx, edi, esi);
    At<uint32_t>((esi + 0x14)) = eax;
    if ((eax & eax) == 0) goto L_008E542A;
    ecx = At<uint32_t>((esi + 0xc));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008E5406:
    eax = At<uint32_t>((esi + 0x28));
    if ((eax & eax) == 0) goto L_008E5453;
    eax = At<uint32_t>((eax + 8));
    edx = (eax * 4);
    At<uint32_t>((esi + 0x10)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    At<uint32_t>((esi + 0x18)) = eax;
    if (!ZeroFlag()) goto L_008E5440;
    L_008E542A:
    edi = Pop32();
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E5435:
    edi = Pop32();
    eax = 0x80000018;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E5440:
    ecx = At<uint32_t>((esi + 0x10));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, 0, ecx);
    L_008E5453:
    edi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008E5480 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E5480()
{
    uint32_t eax;

    eax = 0x80000013;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E54C0 branches=1 indirect=0 residual=0 args=1
uint32_t table_dispatch_008E54C0(uint32_t a0)
{
    uint32_t eax;
    uint32_t returnAddress;

    if (returnAddress == 0) goto L_008E54CF;
    eax = 0x80000011;
    eax = eax;
    return eax;
    L_008E54CF:
    eax = a0;
    At<uint32_t>(eax) = g_AA9450;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E54E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E54E0()
{
    uint32_t eax;

    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E54F0 branches=2 indirect=0 residual=0 args=1
uint32_t table_dispatch_008E54F0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = returnAddress;
    eax = eax - 0;
    if (eax == 0) goto L_008E551D;
    eax = eax - 1;
    if (eax == 0) goto L_008E550E;
    eax = a0;
    At<uint32_t>(eax) = 0;
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008E550E:
    ecx = a0;
    At<uint32_t>(ecx) = g_AA942C;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008E551D:
    edx = a0;
    At<uint32_t>(edx) = g_AA9408;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E5530 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E5530()
{
    uint32_t eax;

    eax = 2;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E5540 branches=0 indirect=0 residual=0 args=2
uint32_t table_dispatch_008E5540(uint32_t, uint32_t a1)
{
    uint32_t eax;

    eax = a1;
    At<uint32_t>(eax) = 0;
    eax = 0x80000011;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E5560 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E5560()
{
    uint32_t eax;
    uint32_t edx;

    VCall(edx, eax, eax, 0x8e55c4, edx, edx, 0x8e55b0, eax, eax, 0x8e559c, edx, edx, 0x8e5588, eax, eax);
    return eax;
}
// @lift 008E5610 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E5610()
{
    uint32_t eax;

    VCall(eax, 0x8e564c, 0x8e5642, 0x8e5638, 0x8e562e);
    return eax;
}
// @lift 008E56C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E56C0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E56E0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E56E0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E5A40 branches=14 indirect=0 residual=10 this=xmm0 args=12
uint32_t table_dispatch_008E5A40(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a6, uint32_t, uint32_t, uint32_t, uint32_t a10, uint32_t a11)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg _s;
    int64_t _p;

    esi = ecx;
    At<uint32_t>((StackPointer() + 8)) = esi;
    esi = Pop32();
    eax = 0x80000011;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    eax = At<uint32_t>((esi + 0x30));
    edi = (edi ^ edi);
    if (At<uint32_t>((eax + (StackFrameBase() * 4))) != edi) goto L_008E5BB5;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(0x74, edi, esi);
    if (!ZeroFlag()) goto L_008E5A8C;
    edi = Pop32();
    esi = Pop32();
    eax = 0x80000004;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E5A8C:
    xmm0.u64[0] = static_cast<uint64_t>(g_948C44);
    xmm0.u64[1] = 0;
    ecx = g_948C54;
    xmm4.f32[0] = static_cast<float>(g_A1797C);
    xmm1.f32[0] = static_cast<float>(g_A1796C);
    _s = xmm2;
    xmm2.u64[0] ^= _s.u64[0];
    xmm2.u64[1] ^= _s.u64[1];
    xmm3.f32[0] = static_cast<float>(g_99239C);
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948C4C);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    At<uint32_t>((eax + 0x10)) = ecx;
    ecx = At<uint32_t>((esi + 4));
    edx = At<uint32_t>((ecx + 0x34));
    esi = StackFrameBase();
    edx = edx + ecx;
    esi = (5 << 4);
    ebx = (ebx & ~0xFFu) | (((ebx & 0xFFu) ^ (ebx & 0xFFu)) & 0xFFu);
    At<uint32_t>((StackPointer() + 0x20)) = edi;
    At<uint16_t>((StackPointer() + 0x14)) = (edi & 0xFFFFu);
    At<uint8_t>((StackPointer() + 0x18)) = 0;
    ecx = (eax + 0x18);
    esi = esi + edx;
    L_008E5AF0:
    xmm0.u64[0] = At<uint32_t>(esi);
    xmm0.u64[1] = 0;
    _s = xmm0;
    xmm0.f32[0] = (float)_s.i32[0];
    xmm0.f32[1] = (float)_s.i32[1];
    xmm0.f32[2] = (float)_s.i32[2];
    xmm0.f32[3] = (float)_s.i32[3];
    if ((CarryFlag()||ZeroFlag())) goto L_008E5B75;
    At<uint32_t>((ecx + 0xfffffffc)) = edi;
    if ((CarryFlag()||ZeroFlag())) goto L_008E5B18;
    if (!ZeroFlag()) goto L_008E5B69;
    L_008E5B0B:
    At<uint32_t>(ecx) = 4;
    At<uint8_t>((StackPointer() + 0x18)) = 1;
    goto L_008E5B69;
    L_008E5B18:
    if ((CarryFlag()||ZeroFlag())) goto L_008E5B36;
    if (xmm0.f32[0] < xmm1.f32[0]) goto L_008E5B36;
    if (!ZeroFlag()) goto L_008E5B0B;
    At<uint32_t>(ecx) = 0;
    At<uint8_t>((StackPointer() + 0x14)) = 1;
    goto L_008E5B69;
    L_008E5B36:
    if ((CarryFlag()||ZeroFlag())) goto L_008E5B54;
    if (xmm3.f32[0] < xmm0.f32[0]) goto L_008E5B54;
    if (!ZeroFlag()) goto L_008E5B5D;
    At<uint32_t>(ecx) = 1;
    At<uint8_t>((StackPointer() + 0x15)) = 1;
    goto L_008E5B69;
    L_008E5B54:
    if ((CarryFlag()||ZeroFlag())) goto L_008E5B67;
    if (!ZeroFlag()) goto L_008E5B69;
    L_008E5B5D:
    At<uint32_t>(ecx) = 5;
    ebx = (ebx & ~0xFFu) | (1 & 0xFFu);
    goto L_008E5B69;
    L_008E5B67:
    At<uint32_t>(ecx) = edi;
    L_008E5B69:
    At<uint32_t>((StackPointer() + 0x20)) = (a10 + 1);
    At<float>((ecx + 4)) = xmm0.f32[0];
    ecx = (ecx + 0xc);
    L_008E5B75:
    edi = (edi + 1);
    esi = (esi + 4);
    if (edi < 6) goto L_008E5AF0;
    edx = a10;
    esi = a6;
    At<uint32_t>((eax + 0xc)) = edx;
    edx = StackFrameBase();
    _p = ((int64_t)(int32_t)(edx) * 0xd);
    edx = (uint32_t)_p;
    ecx = (eax + 0x14);
    At<uint32_t>((eax + 0x10)) = ecx;
    ecx = (StackFrameBase() + 1);
    At<uint32_t>((eax + 4)) = ecx;
    ecx = a6;
    edx = (edx + At<uint32_t>((ecx + 0x34)));
    At<uint32_t>((eax + 8)) = 0x38;
    At<uint32_t>(eax) = edx;
    ecx = At<uint32_t>((ecx + 0x30));
    At<uint32_t>((ecx + (StackFrameBase() * 4))) = eax;
    ebx = Pop32();
    L_008E5BB5:
    edx = At<uint32_t>((esi + 0x30));
    eax = At<uint32_t>((edx + (StackFrameBase() * 4)));
    ecx = a11;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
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
// @lift 008E6CA0 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_008E6CA0(uint32_t self)
{
    uint32_t eax;

    VCall(eax, self);
    return eax;
}
// @lift 008E6CD0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E6CD0()
{
    uint32_t eax;

    eax = 4;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E6D80 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008E6D80()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, ecx, esi);
    return {};
}
// @lift 008E6DE0 branches=0 indirect=1 residual=0 this=xmm0 args=14
uint32_t table_dispatch_008E6DE0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8e74e6, edx, 0x8e74cb, ecx, 0x8e74bf, esi, 0x8e7490, eax, 0x8e7457, edx, g_8E6D00, StackFrameBase(), 0x8e7434, ecx, 0x8e7420, 0x8e73f3, 0x8e73d4, 0x8e73bd, edx, ecx, edx, ecx, 0x10000, 0, 0x8e737e, eax, ecx, eax, ecx, 0x10000, eax, 0x8e7312, 1, esi, 0x8e728f, 0, 0x8e726c, 3, 7, 0x8e7237, eax, eax, 0x8e71ef, 0x8e7180, eax, eax, esi, 0x8e7157, eax, edi, 0x8e712a, eax, eax, esi, esi, 0x8e70e2, 0x8e70d6, 0x103c, 0x8e70b3, 0x8e70a7, 0x1064, 0x8e7033, 0, 0x8e6fd6, ecx, eax, edx, 0, ecx, g_8E6D00, StackFrameBase(), 0x8e6f8e, 0, 0x8e6f48, edx, ecx, 0, g_8E6D00, StackFrameBase(), 0x8e6f0c, 0, 0x8e6ea3, ecx, eax, edx, g_8E6D00, StackFrameBase(), edi, esi, StackFrameBase(), ebx, StackFrameBase());
    return eax;
}
// @lift 008E7BC0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E7BC0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7BD0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E7BD0(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_9434D0, ecx, 0x8e7bfb, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 008E7D00 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E7D00(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7DB0 branches=0 indirect=0 residual=0 this=xmm0
uint32_t table_dispatch_008E7DB0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    XmmReg xmm0;
    uint32_t returnAddress;

    eax = returnAddress;
    xmm0.u64[0] = At<uint64_t>((ecx + 0x5c));
    xmm0.u64[1] = 0;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = At<uint64_t>((ecx + 0x64));
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7DE0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E7DE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t returnAddress;

    eax = (eax & ~0xFFu) | (static_cast<uint8_t>(returnAddress) & 0xFFu);
    At<uint8_t>((ecx + 0x59)) = (eax & 0xFFu);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7DF0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E7DF0(uint32_t self)
{
    uint32_t eax;

    At<uint16_t>((self + 0x55)) = 0x100;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7E00 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E7E00(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x55)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7E10 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E7E10(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E7E20 branches=2 indirect=0 residual=12 this=xmm0
uint32_t table_dispatch_008E7E20(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    XmmReg xmm0;
    uint32_t returnAddress;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp2;

    edx = returnAddress;
    if ((edx & edx) == 0) goto L_008E7F5C;
    ft0 = fpu_top;
    eax = g_A58E30;
    fp0 = g_A58E30;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = At<uint32_t>((ecx + 0x50));
    fp0 = (fp0 * static_cast<float>(g_A17698));
    At<uint32_t>(edx) = eax;
    eax = At<uint32_t>((ecx + 0x30));
    fp1 = At<float>((eax + 0x14));
    At<float>((edx + 0x14)) = fp1;
    st[(ft0 + 0) & 7] = fp0;
    if (At<uint8_t>((ecx + 0x68)) == 0) goto L_008E7E65;
    xmm0.f32[0] = At<float>((ecx + 0x5c));
    goto L_008E7E6D;
    L_008E7E65:
    eax = At<uint32_t>((ecx + 0x30));
    xmm0.f32[0] = At<float>((eax + 0x18));
    L_008E7E6D:
    ft0 = fpu_top;
    At<float>((edx + 0x18)) = xmm0.f32[0];
    eax = At<uint32_t>((ecx + 0x30));
    fp0 = At<float>((eax + 0x1c));
    At<float>((edx + 0x1c)) = fp0;
    eax = At<uint32_t>((ecx + 0x30));
    fp1 = At<float>((eax + 0x20));
    At<float>((edx + 0x20)) = fp1;
    eax = At<uint32_t>((ecx + 0x40));
    fp2 = At<uint32_t>((ecx + 0x40));
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<uint16_t>((StackPointer() + 0xc)) = FpuControlWord();
    eax = static_cast<uint16_t>(returnAddress);
    fp0 = (fp0 * fp1);
    eax = (eax | 0xc00);
    At<uint32_t>(StackPointer()) = eax;
    //? fpu_set_cw(c, rd16((_r_esp)));
    //? wri64(c, (_r_esp), _fp0);
    eax = At<uint32_t>(StackPointer());
    At<uint32_t>((edx + 4)) = eax;
    eax = At<uint32_t>((ecx + 0x44));
    //? fpu_set_cw(c, rd16((_r_esp + 0x0000000Cu)));
    fp2 = At<uint32_t>((ecx + 0x44));
    st[(ft0 + 0) & 7] = fp2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<uint16_t>((StackPointer() + 0xc)) = FpuControlWord();
    eax = static_cast<uint16_t>(returnAddress);
    fp0 = (fp0 * fp1);
    eax = (eax | 0xc00);
    At<uint32_t>(StackPointer()) = eax;
    //? fpu_set_cw(c, rd16((_r_esp)));
    //? wri64(c, (_r_esp), _fp0);
    eax = At<uint32_t>(StackPointer());
    At<uint32_t>((edx + 8)) = eax;
    eax = At<uint32_t>((ecx + 0x48));
    //? fpu_set_cw(c, rd16((_r_esp + 0x0000000Cu)));
    fp2 = At<uint32_t>((ecx + 0x48));
    st[(ft0 + 0) & 7] = fp2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    At<uint16_t>((StackPointer() + 0xc)) = FpuControlWord();
    eax = static_cast<uint16_t>(returnAddress);
    fp0 = (fp0 * fp1);
    eax = (eax | 0xc00);
    At<uint32_t>(StackPointer()) = eax;
    //? fpu_set_cw(c, rd16((_r_esp)));
    //? wri64(c, (_r_esp), _fp0);
    eax = At<uint32_t>(StackPointer());
    At<uint32_t>((edx + 0xc)) = eax;
    eax = At<uint32_t>((ecx + 0x4c));
    //? fpu_set_cw(c, rd16((_r_esp + 0x0000000Cu)));
    fp2 = At<uint32_t>((ecx + 0x4c));
    st[(ft0 + 0) & 7] = fp2;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 1) & 7];
    fp1 = st[(ft0 + 0) & 7];
    At<uint16_t>((StackPointer() + 0xc)) = FpuControlWord();
    eax = static_cast<uint16_t>(returnAddress);
    fp0 = (fp0 * fp1);
    eax = (eax | 0xc00);
    At<uint32_t>(StackPointer()) = eax;
    //? fpu_set_cw(c, rd16((_r_esp)));
    //? wri64(c, (_r_esp), _fp0);
    eax = At<uint32_t>(StackPointer());
    At<uint32_t>((edx + 0x10)) = eax;
    At<uint8_t>((ecx + 0x58)) = 0;
    //? fpu_set_cw(c, rd16((_r_esp + 0x0000000Cu)));
    eax = (eax ^ eax);
    fpu_top = (ft0 + 2) & 7;
    eax = eax;
    edx = edx;
    return eax;
    L_008E7F5C:
    eax = 0x80000005;
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E8150 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E8150(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8e81cc, eax, edi, ebx, 0x8e81ae, esi, 0, esi, ecx);
    return eax;
}
// @lift 008E8550 branches=3 indirect=0 residual=3 this=ecx
uint32_t table_dispatch_008E8550(uint32_t self)
{
    uint32_t eax;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg _s;

    xmm1.f32[0] = At<float>((StackPointer() + 8));
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    xmm2.f32[0] = At<float>((StackPointer() + 0xc));
    xmm3.f32[0] = At<float>((StackPointer() + 4));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    if (ParityFlag()) goto L_008E8588;
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    if (ParityFlag()) goto L_008E8588;
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    if (ParityFlag()) goto L_008E8588;
    eax = 0x80000006;
    eax = eax;
    return eax;
    L_008E8588:
    At<float>((self + 0x68)) = xmm3.f32[0];
    At<float>((self + 0x6c)) = xmm1.f32[0];
    At<float>((self + 0x70)) = xmm2.f32[0];
    At<uint8_t>((self + 0x35)) = 1;
    At<uint8_t>((self + 0x37)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E85B0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E85B0(uint32_t self)
{
    uint32_t eax;
    XmmReg xmm0;

    xmm0.f32[0] = At<float>((StackPointer() + 4));
    At<float>((self + 0x58)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 8));
    At<float>((self + 0x5c)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    At<float>((self + 0x60)) = xmm0.f32[0];
    At<uint8_t>((self + 0x35)) = 1;
    At<uint8_t>((self + 0x37)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E8690 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E8690(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E8790 branches=0 indirect=1 residual=0 this=xmm0 args=2
uint32_t table_dispatch_008E8790(uint32_t, uint32_t, uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x8e89ce, ecx, 0x8e897f, 0x8e8965, ecx, 0x8e8903, 0x8e88f2, ecx, 0x8e88b9, 0x8e8898, 0x8e8877, 0x8e87b8, edi, esi, ebx, StackFrameBase());
    return {};
}
// @lift 008E9360 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E9360(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8e94f7, eax, 0x8e9452, 0x8e943e, 0, 0x8e93fa, 0x8e93ec, edi, esi, StackFrameBase(), ebx, StackFrameBase());
    return eax;
}
// @lift 008E97F0 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008E97F0(uint32_t self)
{
    uint32_t eax;
    double fp0;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x30));
    if (!ZeroFlag()) goto L_008E97FF;
    eax = 0x80000019;
    eax = eax;
    return eax;
    L_008E97FF:
    fp0 = At<float>((eax + 0xc));
    eax = returnAddress;
    At<float>(eax) = fp0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9810 branches=1 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008E9810(uint32_t self)
{
    uint32_t eax;
    double fp0;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x30));
    if (!ZeroFlag()) goto L_008E981F;
    eax = 0x80000019;
    eax = eax;
    return eax;
    L_008E981F:
    fp0 = At<float>((eax + 0x10));
    eax = returnAddress;
    At<float>(eax) = fp0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9840 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E9840()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E98A0 branches=9 indirect=0 residual=5 this=xmm0 args=3
uint32_t table_dispatch_008E98A0(uint32_t, uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    XmmReg xmm4;
    XmmReg xmm5;
    XmmReg _s;
    uint32_t loc_m0;

    eax = At<uint32_t>((ecx + 0x30));
    At<uint32_t>((StackPointer() + 4)) = ecx;
    if ((CarryFlag()||ZeroFlag())) goto L_008E998F;
    xmm3.f32[0] = At<float>((StackPointer() + 0xc));
    _s = xmm4;
    xmm4.u64[0] ^= _s.u64[0];
    xmm4.u64[1] ^= _s.u64[1];
    xmm5.f32[0] = static_cast<float>(g_94679C);
    esi = a2;
    ecx = (ecx ^ ecx);
    esi = (esi + 8);
    L_008E98D1:
    eax = At<uint32_t>((eax + 0x18));
    edi = At<uint32_t>(((eax + (ecx * 1)) + 0x10));
    xmm1.f32[0] = At<float>(edi);
    eax = eax + ecx;
    xmm0.f32[0] = xmm4.f32[0];
    if ((CarryFlag()||ZeroFlag())) goto L_008E98F3;
    if (!ZeroFlag()) goto L_008E990B;
    xmm0.f32[0] = At<float>((edi + 4));
    goto L_008E9966;
    L_008E98F3:
    ebx = At<uint32_t>((eax + 0xc));
    if (xmm3.f32[0] < At<float>(((edi + (ebx * 8)) + 0xfffffff8))) goto L_008E9910;
    if (!ZeroFlag()) goto L_008E990B;
    xmm0.f32[0] = At<float>(((edi + (ebx * 8)) + 0xfffffffc));
    goto L_008E9966;
    L_008E990B:
    xmm0.f32[0] = xmm4.f32[0];
    goto L_008E9966;
    L_008E9910:
    edx = 1;
    if ((CarryFlag()||ZeroFlag())) goto L_008E9966;
    L_008E9920:
    xmm1.f32[0] = At<float>((edi + (edx * 8)));
    if (xmm1.f32[0] > xmm3.f32[0]) goto L_008E9931;
    edx = (edx + 1);
    if (edx < ebx) goto L_008E9920;
    goto L_008E9966;
    L_008E9931:
    xmm0.f32[0] = xmm1.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] - At<float>(((edi + (edx * 8)) + 0xfffffff8)));
    xmm2.f32[0] = xmm3.f32[0];
    xmm2.f32[0] = (xmm2.f32[0] - At<float>(((edi + (edx * 8)) + 0xfffffff8)));
    xmm1.f32[0] = xmm5.f32[0];
    xmm1.f32[0] = xmm1.f32[0] / xmm0.f32[0];
    xmm0.f32[0] = (xmm0.f32[0] - xmm2.f32[0]);
    xmm0.f32[0] = (xmm0.f32[0] * At<float>(((edi + (edx * 8)) + 0xfffffffc)));
    xmm0.f32[0] = (xmm0.f32[0] * xmm1.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] * xmm2.f32[0]);
    xmm1.f32[0] = (xmm1.f32[0] * At<float>(((edi + (edx * 8)) + 4)));
    xmm0.f32[0] = (xmm0.f32[0] + xmm1.f32[0]);
    L_008E9966:
    edx = At<uint32_t>(eax);
    At<uint32_t>((esi + 0xfffffff8)) = edx;
    eax = At<uint32_t>((eax + 4));
    edx = loc_m0;
    At<uint32_t>((esi + 0xfffffffc)) = eax;
    At<float>(esi) = xmm0.f32[0];
    eax = At<uint32_t>((edx + 0x30));
    ecx = (ecx + 0x14);
    esi = (esi + 0xc);
    if (StackFrameBase() < At<uint32_t>((eax + 0x14))) goto L_008E98D1;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    L_008E998F:
    eax = (eax ^ eax);
    ecx = Pop32();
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
// @lift 008E99A0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E99A0(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9A40 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008E9A40()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9A50 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E9A50(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9A60 branches=10 indirect=0 residual=2 this=ecx args=14
uint32_t table_dispatch_008E9A60(uint32_t self, uint32_t, uint32_t a1, uint32_t a2, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a9, uint32_t, uint32_t, uint32_t, uint32_t a13)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;

    if ((StackFrameBase() & StackFrameBase()) == 0) goto L_008E9AFA;
    ebx = a1;
    if (ebx != 1) goto L_008E9ABC;
    edx = a2;
    fp0 = At<float>((edx + 4));
    eax = a1;
    At<float>(eax) = fp0;
    edx = At<uint32_t>((self + 0x30));
    edx = At<uint32_t>((edx + 0x10));
    fp1 = At<float>((edx + 8));
    edi = Pop32();
    At<float>((eax + 4)) = fp1;
    edx = At<uint32_t>((self + 0x30));
    edx = At<uint32_t>((edx + 0x10));
    fp2 = At<float>((edx + 0xc));
    esi = Pop32();
    At<float>((eax + 8)) = fp2;
    edx = At<uint32_t>((self + 0x30));
    edx = At<uint32_t>((edx + 0x10));
    fp3 = At<float>((edx + 0x10));
    At<float>((eax + 0xc)) = fp3;
    self = At<uint32_t>((self + 0x30));
    edx = At<uint32_t>((self + 0x10));
    fp4 = At<float>((edx + 0x14));
    At<float>((eax + 0x10)) = fp4;
    eax = (eax & ~0xFFu) | ((ebx & 0xFFu) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E9ABC:
    if ((CarryFlag()||ZeroFlag())) goto L_008E9AFA;
    eax = (eax ^ eax);
    xmm0.f32[0] = At<float>((StackPointer() + 0x14));
    edx = (eax + 0x18);
    self = self;
    L_008E9AD0:
    esi = (ebx + 0xffffffff);
    if (eax == esi) goto L_008E9B03;
    edi = a2;
    xmm1.f32[0] = At<float>((edx + (edi * 1)));
    esi = (eax + 1);
    if (xmm0.f32[0] < At<float>(((edx + (edi * 1)) + 0xffffffe8))) goto L_008E9AF1;
    xmm2.f32[0] = xmm1.f32[0];
    if (xmm2.f32[0] >= xmm0.f32[0]) goto L_008E9B29;
    L_008E9AF1:
    eax = esi;
    edx = (edx + 0x18);
    if ((int32_t)eax < (int32_t)ebx) goto L_008E9AD0;
    L_008E9AFA:
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E9B03:
    edx = a2;
    xmm1.f32[0] = At<float>(edx);
    xmm2.f32[0] = static_cast<float>(g_948708);
    edi = (eax + (eax * 2));
    xmm3.f32[0] = At<float>((edx + (edi * 8)));
    esi = (esi ^ esi);
    xmm1.f32[0] = (xmm1.f32[0] + xmm2.f32[0]);
    if ((CarryFlag()||ZeroFlag())) goto L_008E9B29;
    xmm0.f32[0] = (xmm0.f32[0] + xmm2.f32[0]);
    L_008E9B29:
    xmm3.f32[0] = static_cast<float>(g_A17714);
    edx = (eax + (eax * 2));
    eax = a2;
    edx = (edx + edx);
    edx = (edx + edx);
    edx = edx + edx;
    xmm2.f32[0] = At<float>((edx + (eax * 1)));
    xmm1.f32[0] = (xmm1.f32[0] - xmm2.f32[0]);
    if (xmm3.f32[0] >= xmm1.f32[0]) goto L_008E9B54;
    xmm0.f32[0] = (xmm0.f32[0] - xmm2.f32[0]);
    if (xmm3.f32[0] < xmm0.f32[0]) goto L_008E9B9B;
    L_008E9B54:
    fp0 = At<float>(((eax + (edx * 1)) + 4));
    eax = a9;
    At<float>(eax) = fp0;
    esi = At<uint32_t>((self + 0x30));
    esi = At<uint32_t>((esi + 0x10));
    fp1 = At<float>(((esi + (edx * 1)) + 8));
    edi = Pop32();
    At<float>((eax + 4)) = fp1;
    esi = At<uint32_t>((self + 0x30));
    esi = At<uint32_t>((esi + 0x10));
    fp2 = At<float>(((esi + (edx * 1)) + 0xc));
    At<float>((eax + 8)) = fp2;
    esi = At<uint32_t>((self + 0x30));
    esi = At<uint32_t>((esi + 0x10));
    fp3 = At<float>(((esi + (edx * 1)) + 0x10));
    esi = Pop32();
    At<float>((eax + 0xc)) = fp3;
    self = At<uint32_t>((self + 0x30));
    self = At<uint32_t>((self + 0x10));
    fp4 = At<float>(((self + (edx * 1)) + 0x14));
    At<float>((eax + 0x10)) = fp4;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008E9B9B:
    eax = (esi + (esi * 2));
    esi = a2;
    xmm2.f32[0] = At<float>(((esi + (edx * 1)) + 4));
    eax = (eax + eax);
    xmm0.f32[0] = xmm0.f32[0] / xmm1.f32[0];
    xmm1.f32[0] = xmm0.f32[0];
    xmm0.f32[0] = static_cast<float>(g_94679C);
    xmm0.f32[0] = (xmm0.f32[0] - xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    eax = (eax + eax);
    eax = eax + eax;
    xmm3.f32[0] = At<float>(((esi + (eax * 1)) + 4));
    esi = a13;
    xmm3.f32[0] = (xmm3.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>(esi) = xmm2.f32[0];
    edi = At<uint32_t>((self + 0x30));
    edi = At<uint32_t>((edi + 0x10));
    xmm3.f32[0] = At<float>(((edi + (eax * 1)) + 8));
    xmm2.f32[0] = At<float>(((edi + (edx * 1)) + 8));
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>((esi + 4)) = xmm2.f32[0];
    edi = At<uint32_t>((self + 0x30));
    edi = At<uint32_t>((edi + 0x10));
    xmm3.f32[0] = At<float>(((edi + (eax * 1)) + 0xc));
    xmm2.f32[0] = At<float>(((edi + (edx * 1)) + 0xc));
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>((esi + 8)) = xmm2.f32[0];
    edi = At<uint32_t>((self + 0x30));
    edi = At<uint32_t>((edi + 0x10));
    xmm3.f32[0] = At<float>(((edi + (eax * 1)) + 0x10));
    xmm2.f32[0] = At<float>(((edi + (edx * 1)) + 0x10));
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    xmm3.f32[0] = (xmm3.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm3.f32[0]);
    At<float>((esi + 0xc)) = xmm2.f32[0];
    self = At<uint32_t>((self + 0x30));
    self = At<uint32_t>((self + 0x10));
    xmm2.f32[0] = At<float>(((self + (edx * 1)) + 0x14));
    xmm2.f32[0] = (xmm2.f32[0] * xmm0.f32[0]);
    xmm0.f32[0] = At<float>(((self + (eax * 1)) + 0x14));
    edi = Pop32();
    xmm0.f32[0] = (xmm0.f32[0] * xmm1.f32[0]);
    xmm2.f32[0] = (xmm2.f32[0] + xmm0.f32[0]);
    At<float>((esi + 0x10)) = xmm2.f32[0];
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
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
// @lift 008E9D00 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008E9D00(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008E9D10 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008E9D10(uint32_t)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_A58AC0, ecx, ecx, 0x8e9d6a, edi, esi, ebx);
    return {};
}
// @lift 008EA490 branches=3 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008EA490(uint32_t self)
{
    uint32_t eax;
    uint32_t esi;

    eax = (eax & ~0xFFu) | (At<uint8_t>((self + 0x2c)) & 0xFFu);
    At<uint8_t>((self + 0x2c)) = 0;
    if (!ZeroFlag()) goto L_008EA4A9;
    if (g_EAFA7C != 2) goto L_008EA4B2;
    if (At<uint8_t>((self + 0x35)) != (eax & 0xFFu)) goto L_008EA4B2;
    L_008EA4A9:
    esi = self;
    eax = eax;
    esi = esi;
    network__member_008EA110(esi);
    esi = Pop32();
    L_008EA4B2:
    eax = (eax ^ eax);
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008EA560 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EA560(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    edx = At<uint32_t>((self + 0x30));
    if ((edx & edx) == 0) goto L_008EA57A;
    eax = At<uint32_t>((self + 0x40));
    edx = At<uint32_t>((edx + 0x14));
    self = (eax * 8);
    self = self - eax;
    eax = At<uint32_t>((edx + (self * 4)));
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008EA57A:
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EA5C0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EA5C0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x34);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EA5D0 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008EA5D0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = returnAddress;
    edx = a0;
    At<uint32_t>((ecx + 0x78)) = eax;
    At<uint32_t>((ecx + 0x7c)) = edx;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EA650 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EA650(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = (eax & ~0xFFu) | (At<uint8_t>((self + 0x3d)) & 0xFFu);
    self = returnAddress;
    At<uint8_t>(self) = (eax & 0xFFu);
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 008EA660 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EA660()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((StackPointer() + 4));
    edx = At<uint32_t>((ecx + 0x34));
    At<uint8_t>((ecx + 0x3d)) = (eax & 0xFFu);
    ecx = ecx + 0x34;
    At<uint32_t>((StackPointer() + 4)) = eax;
    eax = At<uint32_t>((edx + 0x10));
    return eax;
}
// @lift 008EA680 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EA680(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, StackFrameBase(), 0x8ea769, edx, ecx, edi, 0x8ea6f4, edx, StackFrameBase(), StackFrameBase(), 0x8ea6a5, ecx, esi, ebx);
    return eax;
}
// @lift 008EAB60 branches=5 indirect=0 residual=2 args=1
uint32_t table_dispatch_008EAB60(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008EAB6F;
    eax = 0x80000005;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EAB6F:
    ecx = returnAddress;
    if (ecx > 3) goto L_008EAB87;
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0x7c));
    ecx = a0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EAB87:
    edx = (ecx + 0xffffff00);
    if (edx > 1) goto L_008EABA2;
    ecx = ecx - 0x100;
    if (ecx == 0x100) goto L_008EABA2;
    ecx = ecx - 1;
    eax = 0x80000014;
    if (!ZeroFlag()) goto L_008EABA7;
    L_008EABA2:
    eax = 0x80000006;
    L_008EABA7:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EABB0 branches=5 indirect=0 residual=2 args=1
uint32_t table_dispatch_008EABB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008EABBF;
    eax = 0x80000005;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EABBF:
    ecx = returnAddress;
    if (ecx > 3) goto L_008EABD7;
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0x7c));
    ecx = a0;
    At<uint32_t>(ecx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EABD7:
    edx = (ecx + 0xffffff00);
    if (edx > 1) goto L_008EABF2;
    ecx = ecx - 0x100;
    if (ecx == 0x100) goto L_008EABF2;
    ecx = ecx - 1;
    eax = 0x80000014;
    if (!ZeroFlag()) goto L_008EABF7;
    L_008EABF2:
    eax = 0x80000006;
    L_008EABF7:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAC00 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008EAC00(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = a0;
    edx = returnAddress;
    At<uint32_t>((ecx + 0x13c)) = eax;
    At<uint32_t>((ecx + 0x138)) = edx;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAC50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EAC50()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = 0.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008EAC60 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EAC60()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAC70 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EAC70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, eax, edx, esi);
    return eax;
}
// @lift 008EAC90 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAC90(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x130));
    edx = returnAddress;
    At<uint32_t>(((self + (eax * 4)) + 0x120)) = edx;
    At<uint32_t>((self + 0x130)) += 1;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EACC0 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008EACC0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;

    ecx = a0;
    eax = (eax ^ eax);
    At<uint16_t>(ecx) = (eax & 0xFFFFu);
    eax = 0x80000013;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EACE0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EACE0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = 0x80000013;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAD00 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAD00(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>((self + 0x110)) = eax;
    eax = 1;
    At<uint32_t>((self + 0x114)) = eax;
    At<uint8_t>((self + 0x118)) = (eax & 0xFFu);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAD20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EAD20()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = 0x80000013;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAD40 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAD40(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>((self + 0x110)) = eax;
    At<uint32_t>((self + 0x114)) = 0;
    At<uint8_t>((self + 0x118)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAD60 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAD60(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    eax = (4 << 4);
    xmm1.f32[0] = At<float>((edx + (eax * 1)));
    edx = edx + eax;
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x10);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAD90 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAD90(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    eax = (eax + (eax * 2));
    xmm1.f32[0] = At<float>((edx + (eax * 4)));
    edx = (edx + (eax * 4));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 8);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EADC0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EADC0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((edx + (eax * 8)));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    edx = (edx + (eax * 8));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 4);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EADF0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EADF0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    eax = At<uint32_t>((self + 0x74));
    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>((edx + (eax * 4)));
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    edx = (edx + (eax * 4));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 2);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAE20 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAE20(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    XmmReg xmm1;

    edx = At<uint32_t>((self + 0x78));
    xmm1.f32[0] = At<float>(edx);
    xmm0.f32[0] = At<float>((StackPointer() + 4));
    eax = (eax & ~0xFF00u) | (((((((SignFlag()<<7 | ZeroFlag()<<6) | AuxFlag()<<4) | ParityFlag()<<2) | 2) | CarryFlag()) & 0xFFu) << 8);
    At<float>(edx) = xmm0.f32[0];
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 1);
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAE50 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAE50(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x80));
    if (static_cast<uint8_t>(returnAddress) == 0) goto L_008EAE70;
    At<uint32_t>((eax + 0x14)) = (At<uint32_t>((eax + 0x14)) | 1);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x400);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_008EAE70:
    At<uint32_t>((eax + 0x14)) = (At<uint32_t>((eax + 0x14)) & 0xfffffffe);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x400);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAE90 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAE90(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = At<uint32_t>((self + 0x80));
    if (static_cast<uint8_t>(returnAddress) == 0) goto L_008EAEB0;
    At<uint32_t>((eax + 0x10)) = (At<uint32_t>((eax + 0x10)) | 1);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x200);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_008EAEB0:
    At<uint32_t>((eax + 0x10)) = (At<uint32_t>((eax + 0x10)) & 0xfffffffe);
    At<uint32_t>((self + 0x84)) = (At<uint32_t>((self + 0x84)) | 0x200);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAED0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EAED0()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 008EAF60 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAF60(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x61)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAF70 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAF70(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    At<uint8_t>((self + 0x61)) = (eax & 0xFFu);
    At<uint8_t>((self + 0x5e)) = (eax & 0xFFu);
    eax = returnAddress;
    At<uint32_t>((self + 0x134)) = eax;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAF90 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAF90(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    At<uint8_t>((self + 0x61)) = (eax & 0xFFu);
    At<uint8_t>((self + 0x5e)) = (eax & 0xFFu);
    eax = returnAddress;
    At<uint32_t>((self + 0x134)) = eax;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAFB0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAFB0(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x5e)) = 1;
    At<uint32_t>((self + 0x10c)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAFD0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EAFD0(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x5c)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EAFE0 branches=2 indirect=0 residual=2
uint32_t table_dispatch_008EAFE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = At<uint32_t>((ecx + 0x30));
    if (!ZeroFlag()) goto L_008EAFF0;
    ecx = returnAddress;
    At<uint32_t>(ecx) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EAFF0:
    eax = At<uint32_t>((eax + 0x68));
    if (!ZeroFlag()) goto L_008EB000;
    edx = returnAddress;
    At<uint32_t>(edx) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008EB000:
    eax = At<uint32_t>((eax + 4));
    edx = returnAddress;
    At<uint32_t>(edx) = eax;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EB010 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB010(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, esi, eax, 0x8eb5bf, esi, 0, 0x8eb56e, 0x8eb561, 0x8eb53d, 0x8eb517, edx, 0x8eb4df, edx, 0x8eb49f, edx, 0x8eb45c, ecx, 0x8eb40d, ecx, 0x8eb3a4, ecx, 0x8eb359, ecx, 0x8eb315, ecx, 0, 0x8eb2ac, eax, 0x8eb291, edx, 0x8eb276, ecx, 0x8eb24d, ecx, 0x8eb207, ecx, 0x8eb1e6, ecx, 0x8eb1c5, ecx, ebx, 0x8eb1a4, g_8EAC20, esi, 0x8eb190, eax, edi, 0x8eb165, edx, 0x8eb134, eax, eax, 0x8eb0fa, edi, StackFrameBase(), 0x8eb053, ecx, 0x8eb03e, 0x8eb032, esi, ebx, esi, ebx);
    return eax;
}
// @lift 008EB5F0 branches=0 indirect=0 residual=2 this=ecx
uint32_t table_dispatch_008EB5F0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    int64_t _p;
    uint32_t returnAddress;

    self = At<uint32_t>((self + 0x11c));
    _p = ((int64_t)(int32_t)(self) * g_A58E30);
    self = (uint32_t)_p;
    eax = 0x10624dd3;
    _p = ((uint64_t)eax * self);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)(_p>>32);
    eax = returnAddress;
    edx = (6 >> 4);
    At<uint32_t>(eax) = edx;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EB740 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EB740()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EB750 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EB750()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x8eb7d5, 0x8eb7c8, ebx, 0x8eb767, edx, edi, esi);
    return eax;
}
// @lift 008EB810 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EB810()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x34);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EB820 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB820(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx);
    return {};
}
// @lift 008EB850 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB850(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx);
    return {};
}
// @lift 008EB890 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EB890()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x8eb8ae, edi, esi);
    return eax;
}
// @lift 008EB8C0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EB8C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x8eb8de, edi, esi);
    return eax;
}
// @lift 008EB8F0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EB8F0(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x3c)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EB900 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB900(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(g_A58ABC, ecx, edx, 0x8eb925, ecx, esi);
    return {};
}
// @lift 008EB950 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB950(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8eb99e, ecx, 0x8eb972, ecx, esi);
    return {};
}
// @lift 008EB9C0 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EB9C0(uint32_t)
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_A58ABC, ecx, 0x8eb9f3, ecx, esi);
    return {};
}
// @lift 008EBA20 branches=0 indirect=1 residual=0 this=xmm0
uint32_t table_dispatch_008EBA20(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x8eba73, ecx, 0x8eba48, ecx, esi);
    return {};
}
// @lift 008EBAF0 branches=0 indirect=1 residual=0 this=xmm0 args=5
uint32_t table_dispatch_008EBAF0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x8ebbcd, 0x8ebbc1, eax, 0x8ebb74, esi, ebx, 0x8ebb65, edx, edi, 0x8ebb3b, eax, 0x8ebb32, 0x8ebb1f, edi, esi, StackFrameBase(), ebx, StackFrameBase());
    return eax;
}
// @lift 008EBC80 branches=0 indirect=0 residual=0 args=1
uint32_t table_dispatch_008EBC80(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t returnAddress;

    eax = a0;
    edx = returnAddress;
    At<uint32_t>((ecx + 0x7c)) = eax;
    At<uint32_t>((ecx + 0x78)) = edx;
    eax = (eax ^ eax);
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBD20 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD20()
{
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x88));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008EBD30 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD30()
{
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x84));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008EBD40 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD40()
{
    uint32_t ecx;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    ft0 = fpu_top;
    fp0 = At<float>((ecx + 0x80));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    return {};
    return {};
    return {};
}
// @lift 008EBD50 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD50()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x5c);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBD60 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD60()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x4c);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBD70 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD70()
{
    uint32_t eax;
    uint32_t ecx;

    eax = (ecx + 0x3c);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBD80 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBD80()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBD90 branches=0 indirect=1 residual=0 this=ecx
uint32_t table_dispatch_008EBD90(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 0);
    return {};
}
// @lift 008EBDB0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBDB0(uint32_t self)
{
    uint32_t eax;

    At<uint32_t>((self + 0x38)) -= 1;
    At<uint8_t>((self + 0x37)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBDC0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBDC0(uint32_t self)
{
    uint32_t eax;

    eax = 1;
    At<uint32_t>((self + 0x38)) = At<uint32_t>((self + 0x38)) + eax;
    At<uint8_t>((self + 0x37)) = (eax & 0xFFu);
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBDD0 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBDD0()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBDE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EBDE0()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, g_8EBCA0, ecx);
    return eax;
}
// @lift 008EBE00 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBE00()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBE10 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBE10()
{
    uint32_t eax;

    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBE50 branches=2 indirect=0 residual=1 this=ecx
uint32_t table_dispatch_008EBE50(uint32_t self)
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = (eax & ~0xFFu) | (static_cast<uint8_t>(returnAddress) & 0xFFu);
    At<uint8_t>((self + 0x8c)) = (eax & 0xFFu);
    if (At<uint8_t>((self + 0x8c)) == 0) goto L_008EBE6B;
    if (!ZeroFlag()) goto L_008EBE6B;
    At<uint8_t>((self + 0x6c)) = 1;
    L_008EBE6B:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBE70 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBE70(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x35)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBE80 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBE80(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x35)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBEA0 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBEA0(uint32_t self)
{
    uint32_t eax;
    XmmReg xmm0;

    xmm0.f32[0] = At<float>((StackPointer() + 4));
    At<float>((self + 0x5c)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 8));
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    At<float>((self + 0x60)) = xmm0.f32[0];
    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    At<uint8_t>((self + 0x37)) = (eax & 0xFFu);
    At<uint8_t>((self + 0x6c)) = (eax & 0xFFu);
    At<float>((self + 0x64)) = xmm0.f32[0];
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBF10 branches=2 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBF10(uint32_t self)
{
    uint32_t eax;
    XmmReg xmm0;
    XmmReg xmm1;
    XmmReg xmm2;
    XmmReg xmm3;

    xmm0.f32[0] = At<float>((StackPointer() + 0xc));
    xmm1.f32[0] = At<float>((StackPointer() + 8));
    xmm2.f32[0] = At<float>((StackPointer() + 4));
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    if (At<uint8_t>((self + 0x6f)) != 0) goto L_008EBF5C;
    if (At<uint8_t>((self + 0x6e)) == 0) goto L_008EBF59;
    xmm3.f32[0] = xmm2.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] - At<float>((self + 0x3c)));
    At<float>((self + 0x4c)) = xmm3.f32[0];
    xmm3.f32[0] = xmm1.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] - At<float>((self + 0x40)));
    At<float>((self + 0x50)) = xmm3.f32[0];
    xmm3.f32[0] = xmm0.f32[0];
    xmm3.f32[0] = (xmm3.f32[0] - At<float>((self + 0x44)));
    At<float>((self + 0x54)) = xmm3.f32[0];
    goto L_008EBF5C;
    L_008EBF59:
    At<uint8_t>((self + 0x6e)) = (eax & 0xFFu);
    L_008EBF5C:
    At<uint8_t>((self + 0x37)) = (eax & 0xFFu);
    At<uint8_t>((self + 0x6c)) = (eax & 0xFFu);
    At<float>((self + 0x3c)) = xmm2.f32[0];
    At<float>((self + 0x40)) = xmm1.f32[0];
    At<float>((self + 0x44)) = xmm0.f32[0];
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBF80 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EBF80()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBF90 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBF90(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    XmmReg xmm0;
    uint32_t returnAddress;

    edx = At<uint32_t>((self + 0x30));
    eax = returnAddress;
    if (eax < At<uint32_t>((edx + 0xc))) goto L_008EBFA4;
    eax = 0x80000011;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008EBFA4:
    edx = At<uint32_t>((self + 0x70));
    xmm0.f32[0] = At<float>((StackPointer() + 8));
    At<float>(((edx + (eax * 8)) + 4)) = xmm0.f32[0];
    self = At<uint32_t>((self + 0x70));
    At<uint8_t>((self + (eax * 8))) = 1;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBFC0 branches=1 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EBFC0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t returnAddress;

    edx = At<uint32_t>((self + 0x30));
    eax = returnAddress;
    if (eax < At<uint32_t>((edx + 0xc))) goto L_008EBFD4;
    eax = 0x80000011;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_008EBFD4:
    self = At<uint32_t>((self + 0x70));
    At<uint8_t>((self + (eax * 8))) = 1;
    eax = (eax ^ eax);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EBFE0 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008EBFE0()
{
    uint32_t edx;
    uint32_t esi;

    VCall(edx, 0, esi);
    return {};
}
// @lift 008EC470 branches=0 indirect=0 residual=0
uint32_t table_dispatch_008EC470()
{
    uint32_t eax;

    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008EC480 branches=2 indirect=0 residual=2 this=xmm0 args=6
uint32_t table_dispatch_008EC480(uint32_t, uint32_t, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    XmmReg xmm0;
    uint32_t returnAddress;
    XmmReg _s;
    uint32_t loc_m4;

    edx = At<uint32_t>((ecx + 0x30));
    ecx = At<uint32_t>((edx + 0xc));
    if (!ZeroFlag()) goto L_008EC4DC;
    edx = returnAddress;
    if (!ZeroFlag()) goto L_008EC4B6;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    eax = edx;
    edx = a1;
    At<float>((StackPointer() + 4)) = xmm0.f32[0];
    ecx = loc_m4;
    At<uint32_t>(edx) = eax;
    At<uint32_t>((edx + 4)) = ecx;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008EC4B6:
    ecx = a2;
    ecx = (ecx ^ ecx);
    ecx = (ecx + (edx * 8));
    ecx = At<uint32_t>(((ecx * 4) + g_948930));
    edx = a3;
    eax = (eax ^ eax);
    At<uint32_t>(edx) = eax;
    At<uint32_t>((edx + 4)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008EC4DC:
    eax = a4;
    eax = (eax ^ eax);
    ecx = At<uint32_t>((edx + 0x10));
    edx = a5;
    esi = At<uint32_t>((ecx + (eax * 8)));
    At<uint32_t>(edx) = esi;
    eax = At<uint32_t>(((ecx + (eax * 8)) + 4));
    At<uint32_t>((edx + 4)) = eax;
    esi = Pop32();
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008EC510 branches=0 indirect=0 residual=0 this=ecx
uint32_t table_dispatch_008EC510(uint32_t self)
{
    uint32_t eax;

    At<uint8_t>((self + 0x34)) = 1;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008F1CD8 branches=0 indirect=1 residual=0
uint32_t table_dispatch_008F1CD8()
{
    VCall(g_9430C4, 0xa);
    return {};
}
// @lift 00920090 branches=0 indirect=0 residual=0
uint32_t table_dispatch_00920090()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;
    double fp8;
    double fp9;
    double fp10;
    double fp11;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 1) & 7];
    fp0 = (fp1 - fp0);
    At<float>(g_EB6828) = fp0;
    fp2 = static_cast<double>(g_A17C80);
    fp2 = (fp1 - fp2);
    At<float>(g_EB682C) = fp2;
    fp3 = static_cast<double>(g_A18818);
    fp3 = (fp1 - fp3);
    At<float>(g_EB6830) = fp3;
    fp4 = static_cast<double>(g_A178D8);
    fp4 = (fp1 - fp4);
    At<float>(g_EB6834) = fp4;
    fp5 = static_cast<double>(g_A17E60);
    fp5 = (fp1 - fp5);
    At<float>(g_EB6838) = fp5;
    fp6 = static_cast<double>(g_A17C60);
    fp6 = (fp1 - fp6);
    At<float>(g_EB683C) = fp6;
    fp7 = fp1;
    fp8 = static_cast<double>(g_A176D8);
    fp7 = (fp7 - fp8);
    At<float>(g_EB6840) = fp7;
    fp9 = fp1;
    fp10 = static_cast<double>(g_A17AC8);
    fp9 = (fp9 - fp10);
    At<float>(g_EB6844) = fp9;
    fp11 = fp1;
    fp11 = (fp11 + fp1);
    At<float>(g_EB6848) = fp11;
    fp10 = (fp10 + fp1);
    At<float>(g_EB684C) = fp10;
    fp8 = (fp8 + fp1);
    At<float>(g_EB6850) = fp8;
    fp1 = (fp1 + static_cast<double>(g_A18810));
    At<float>(g_EB6854) = fp1;
    fpu_top = (ft0 + 2) & 7;
    return {};
    return {};
    return {};
}
// @lift 009232D2 branches=0 indirect=0 residual=0
uint32_t table_dispatch_009232D2()
{
    int ft0;
    uint32_t fpu_top;
    double fp1;
    double st[8];
    double fp0;
    double fp2;
    double fp3;
    double fp4;
    double fp5;
    double fp6;
    double fp7;

    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = static_cast<double>(g_A17E60);
    fp0 = (fp1 - fp0);
    At<float>(g_EB7688) = fp0;
    fp2 = static_cast<double>(g_A17C60);
    fp2 = (fp1 - fp2);
    At<float>(g_EB768C) = fp2;
    fp3 = fp1;
    fp4 = static_cast<double>(g_A176D8);
    fp3 = (fp3 - fp4);
    At<float>(g_EB7690) = fp3;
    fp5 = fp1;
    fp6 = static_cast<double>(g_A17AC8);
    fp5 = (fp5 - fp6);
    At<float>(g_EB7694) = fp5;
    fp7 = fp1;
    fp7 = (fp7 + fp1);
    At<float>(g_EB7698) = fp7;
    fp6 = (fp6 + fp1);
    At<float>(g_EB769C) = fp6;
    fp4 = (fp4 + fp1);
    At<float>(g_EB76A0) = fp4;
    fp1 = (fp1 + static_cast<double>(g_A18810));
    At<float>(g_EB76A4) = fp1;
    fpu_top = (ft0 + 1) & 7;
    return {};
    return {};
    return {};
}
}
