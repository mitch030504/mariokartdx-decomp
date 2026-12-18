// ---------------------------------------------------------------------------
// bookkeeping.cpp - B23-glue group "bookkeeping" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/bookkeeping.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F9D90 branches=7 indirect=0 residual=13 args=1
uint32_t bookkeeping_body_copy(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;
    uint32_t loc_m4;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    ebx = a0;
    At<uint32_t>(ebx) = 0x12;
    ecx = At<uint32_t>((eax + 4));
    At<uint32_t>((ebx + 4)) = ecx;
    edx = At<uint32_t>((eax + 8));
    At<uint32_t>((ebx + 8)) = edx;
    ecx = At<uint32_t>((eax + 0xc));
    At<uint32_t>((ebx + 0xc)) = ecx;
    edx = At<uint32_t>((eax + 0x10));
    At<uint32_t>((ebx + 0x10)) = edx;
    fp0 = At<float>((eax + 0x14));
    At<float>((ebx + 0x14)) = fp0;
    ecx = At<uint32_t>((eax + 0x18));
    At<uint32_t>((ebx + 0x18)) = ecx;
    edx = At<uint32_t>((eax + 0x1c));
    At<uint32_t>((ebx + 0x1c)) = edx;
    ecx = At<uint32_t>((eax + 0x20));
    At<uint32_t>((ebx + 0x20)) = ecx;
    edx = At<uint32_t>((eax + 0x24));
    At<uint32_t>((ebx + 0x24)) = edx;
    At<uint32_t>((ebx + 0x28)) = 0;
    ecx = At<uint32_t>((eax + 0x28));
    At<uint32_t>((ebx + 0x2c)) = ecx;
    edx = At<uint32_t>((eax + 0x2c));
    At<uint32_t>((ebx + 0x30)) = edx;
    ecx = At<uint32_t>((eax + 0x30));
    At<uint32_t>((ebx + 0x34)) = ecx;
    edx = At<uint32_t>((eax + 0x34));
    At<uint32_t>((ebx + 0x38)) = edx;
    ecx = At<uint32_t>((eax + 0x38));
    At<uint32_t>((ebx + 0x3c)) = ecx;
    edx = At<uint32_t>((eax + 0x3c));
    At<uint32_t>((ebx + 0x40)) = edx;
    ecx = At<uint32_t>((eax + 0x40));
    At<uint32_t>((ebx + 0x44)) = ecx;
    edx = At<uint32_t>((eax + 0xa28));
    ecx = (ebx + 0x50);
    At<uint32_t>((ebx + 0x48)) = edx;
    At<uint32_t>((StackFrameBase() + 8)) = ecx;
    edx = (eax + 0x48);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x14;
    L_005F9E20:
    edi = a0;
    At<uint32_t>((StackFrameBase() + 8)) = (a0 + 0x28);
    esi = edx;
    ecx = 0xa;
    edx = (edx + 0x28);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = (loc_m4 - 1);
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    if (!ZeroFlag()) goto L_005F9E20;
    edx = At<uint32_t>((eax + 0x368));
    At<uint32_t>((ebx + 0x370)) = edx;
    ecx = At<uint32_t>((eax + 0x36c));
    At<uint32_t>((ebx + 0x374)) = ecx;
    edx = At<uint32_t>((eax + 0x370));
    At<uint32_t>((ebx + 0x378)) = edx;
    fp0 = At<float>((eax + 0x374));
    At<float>((ebx + 0x37c)) = fp0;
    ecx = At<uint32_t>((eax + 0x378));
    At<uint32_t>((ebx + 0x380)) = ecx;
    edx = At<uint32_t>((eax + 0x37c));
    At<uint32_t>((ebx + 0x384)) = edx;
    ecx = At<uint32_t>((eax + 0x380));
    At<uint32_t>((ebx + 0x388)) = ecx;
    edx = At<uint32_t>((eax + 0x384));
    At<uint32_t>((ebx + 0x38c)) = edx;
    ecx = At<uint32_t>((eax + 0x388));
    At<uint32_t>((ebx + 0x390)) = ecx;
    edx = At<uint32_t>((eax + 0x38c));
    At<uint32_t>((ebx + 0x394)) = edx;
    ecx = At<uint32_t>((eax + 0x390));
    At<uint32_t>((ebx + 0x398)) = ecx;
    edx = At<uint32_t>((eax + 0x394));
    At<uint32_t>((ebx + 0x39c)) = edx;
    At<uint32_t>((ebx + 0x3a0)) = 0;
    ecx = At<uint32_t>((eax + 0x398));
    At<uint32_t>((ebx + 0x3a4)) = ecx;
    edx = At<uint32_t>((eax + 0x39c));
    At<uint32_t>((ebx + 0x3a8)) = edx;
    ecx = At<uint32_t>((eax + 0x3a0));
    At<uint32_t>((ebx + 0x3ac)) = ecx;
    edx = At<uint32_t>((eax + 0x3a4));
    At<uint32_t>((ebx + 0x3b0)) = edx;
    ecx = At<uint32_t>((eax + 0x3a8));
    At<uint32_t>((ebx + 0x3b4)) = ecx;
    edx = At<uint32_t>((eax + 0x3ac));
    At<uint32_t>((ebx + 0x3b8)) = edx;
    edx = (ebx + 0x3bc);
    ecx = (eax + 0x3b0);
    esi = 0x18;
    goto L_005F9F30;
    L_005F9F30:
    edi = At<uint32_t>(ecx);
    At<uint32_t>(edx) = edi;
    ecx = (ecx + 4);
    edx = (edx + 4);
    esi = esi - 1;
    if (esi != 1) goto L_005F9F30;
    ecx = At<uint32_t>((eax + 0x4e0));
    At<uint32_t>((ebx + 0x41c)) = ecx;
    edx = At<uint32_t>((eax + 0x4e4));
    At<uint32_t>((ebx + 0x420)) = edx;
    ecx = At<uint32_t>((eax + 0x5b4));
    At<uint32_t>((ebx + 0x424)) = ecx;
    fp0 = At<float>((eax + 0x5b8));
    At<float>((ebx + 0x428)) = fp0;
    edx = At<uint32_t>((eax + 0x714));
    At<uint32_t>((ebx + 0x42c)) = edx;
    fp1 = At<float>((eax + 0x718));
    At<float>((ebx + 0x430)) = fp1;
    ecx = At<uint32_t>((eax + 0x78c));
    At<uint32_t>((ebx + 0x434)) = ecx;
    fp2 = At<float>((eax + 0x790));
    At<float>((ebx + 0x438)) = fp2;
    edx = At<uint32_t>((eax + 0x9bc));
    At<uint32_t>((ebx + 0x43c)) = edx;
    fp3 = At<float>((eax + 0x9c0));
    At<float>((ebx + 0x440)) = fp3;
    ecx = At<uint32_t>((eax + 0xa28));
    At<uint32_t>((ebx + 0x444)) = ecx;
    fp4 = At<float>((eax + 0xa2c));
    At<float>((ebx + 0x448)) = fp4;
    edx = At<uint32_t>((eax + 0xa90));
    At<uint32_t>((ebx + 0x44c)) = edx;
    ecx = At<uint32_t>((eax + 0xb00));
    At<uint32_t>((ebx + 0x450)) = ecx;
    edx = At<uint32_t>((eax + 0xb04));
    ecx = (ebx + 0x458);
    At<uint32_t>((ebx + 0x454)) = edx;
    At<uint32_t>((StackFrameBase() + 8)) = ecx;
    edx = (eax + 0xb10);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x14;
    L_005FA007:
    edi = a0;
    At<uint32_t>((StackFrameBase() + 8)) = (a0 + 0x28);
    esi = edx;
    ecx = 0xa;
    edx = edx + 0x28;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) -= 1;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    if (!ZeroFlag()) goto L_005FA007;
    esi = (eax + 0xe30);
    edi = (ebx + 0x778);
    ecx = 8;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    edx = At<uint32_t>((eax + 0xe50));
    At<uint32_t>((ebx + 0x798)) = edx;
    ecx = At<uint32_t>((eax + 0xe54));
    At<uint32_t>((ebx + 0x79c)) = ecx;
    edx = At<uint32_t>((eax + 0xe58));
    At<uint32_t>((ebx + 0x7a0)) = edx;
    ecx = At<uint32_t>((eax + 0xe5c));
    At<uint32_t>((ebx + 0x7a4)) = ecx;
    edx = At<uint32_t>((eax + 0xe60));
    At<uint32_t>((ebx + 0x7a8)) = edx;
    eax = At<uint32_t>((eax + 0xe64));
    ecx = (ebx + 0x7b8);
    At<uint32_t>((ebx + 0x7ac)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ecx, 0, 0x1f8, edi, esi, ebx, ecx);
    esi = At<uint32_t>((ebx + 0x380));
    At<uint32_t>((StackFrameBase() + 8)) = esi;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005FA0AC;
    eax = At<uint32_t>((ebx + 0x374));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = esi;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((ebx + 0x378)) = eax;
    L_005FA0AC:
    ecx = At<uint32_t>((ebx + 0x18));
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005FA0BC;
    eax = At<uint32_t>((ebx + 0xc));
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>((ebx + 0x10)) = eax;
    L_005FA0BC:
    eax = At<uint32_t>((ebx + 0x370));
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    fp0 = At<uint32_t>((ebx + 0x374));
    fp0 = (fp0) / At<uint32_t>((StackFrameBase() + 0xfffffffc));
    At<float>((ebx + 0x37c)) = fp0;
    eax = At<uint32_t>((ebx + 8));
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    fp0 = At<uint32_t>((ebx + 0xc));
    fp0 = (fp0) / At<uint32_t>((StackFrameBase() + 0xfffffffc));
    At<float>((ebx + 0x14)) = fp0;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005FA12B;
    fp0 = At<uint32_t>((ebx + 0x424));
    fp0 = (fp0) / At<uint32_t>((StackFrameBase() + 8));
    At<float>((ebx + 0x428)) = fp0;
    fp1 = At<uint32_t>((ebx + 0x42c));
    fp1 = (fp1) / At<uint32_t>((StackFrameBase() + 8));
    At<float>((ebx + 0x430)) = fp1;
    fp2 = At<uint32_t>((ebx + 0x434));
    fp2 = (fp2) / At<uint32_t>((StackFrameBase() + 8));
    At<float>((ebx + 0x438)) = fp2;
    fp3 = At<uint32_t>((ebx + 0x43c));
    fp3 = (fp3) / At<uint32_t>((StackFrameBase() + 8));
    At<float>((ebx + 0x440)) = fp3;
    L_005FA12B:
    edi = Pop32();
    esi = Pop32();
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_005FA13E;
    fp0 = At<uint32_t>((ebx + 0x444));
    fp0 = (fp0) / At<uint32_t>((StackFrameBase() + 8));
    At<float>((ebx + 0x448)) = fp0;
    L_005FA13E:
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
