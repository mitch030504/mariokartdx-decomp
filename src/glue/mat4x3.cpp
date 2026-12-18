// ---------------------------------------------------------------------------
// mat4x3.cpp - B23-glue group "mat4x3" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/mat4x3.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BEAE0 branches=0 indirect=0 residual=0
uint32_t mat4x3_copy_004BEAE0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;
    uint32_t loc_m10;
    uint32_t loc_mC;
    uint32_t loc_m8;
    uint32_t loc_m4;

    fp0 = 1.0;
    At<float>(eax) = fp0;
    fp1 = 0.0;
    At<float>((eax + 4)) = fp1;
    At<float>((eax + 8)) = fp1;
    At<float>((eax + 0xc)) = fp1;
    At<float>((eax + 0x10)) = fp1;
    At<float>((eax + 0x18)) = fp1;
    At<float>((eax + 0x1c)) = fp1;
    At<float>((eax + 0x20)) = fp1;
    At<float>((eax + 0x24)) = fp1;
    At<float>((eax + 0x2c)) = fp1;
    At<float>((eax + 0x30)) = fp1;
    At<float>((eax + 0x34)) = fp1;
    At<float>((eax + 0x38)) = fp1;
    At<float>((eax + 0x14)) = fp0;
    At<float>((eax + 0x28)) = fp0;
    At<float>((eax + 0x3c)) = fp0;
    At<float>((eax + 0x40)) = fp0;
    At<float>((eax + 0x44)) = fp1;
    At<float>((eax + 0x48)) = fp1;
    At<float>((eax + 0x4c)) = fp1;
    At<float>((eax + 0x50)) = fp1;
    At<float>((eax + 0x58)) = fp1;
    At<float>((eax + 0x5c)) = fp1;
    At<float>((eax + 0x60)) = fp1;
    At<float>((eax + 0x64)) = fp1;
    At<float>((eax + 0x6c)) = fp1;
    At<float>((eax + 0x70)) = fp1;
    At<float>((eax + 0x74)) = fp1;
    At<float>((eax + 0x78)) = fp1;
    At<float>((eax + 0x54)) = fp0;
    At<float>((eax + 0x68)) = fp0;
    At<float>((eax + 0x7c)) = fp0;
    At<float>((eax + 0x80)) = fp1;
    At<float>((eax + 0x84)) = fp1;
    At<float>((eax + 0x88)) = fp1;
    At<float>((eax + 0x8c)) = fp0;
    At<float>((eax + 0x90)) = fp0;
    At<float>((eax + 0x94)) = fp1;
    At<float>((eax + 0x98)) = fp1;
    At<float>((eax + 0x9c)) = fp1;
    At<float>((eax + 0xa0)) = fp1;
    At<float>((eax + 0xa8)) = fp1;
    At<float>((eax + 0xac)) = fp1;
    At<float>((eax + 0xb0)) = fp1;
    At<float>((eax + 0xb4)) = fp1;
    At<float>((eax + 0xbc)) = fp1;
    At<float>((eax + 0xc0)) = fp1;
    At<float>((eax + 0xc4)) = fp1;
    At<float>((eax + 0xc8)) = fp1;
    At<float>((eax + 0xa4)) = fp0;
    At<float>((eax + 0xb8)) = fp0;
    At<float>((eax + 0xcc)) = fp0;
    At<float>((eax + 0xd0)) = fp1;
    At<float>((eax + 0xd4)) = fp1;
    At<float>((eax + 0xd8)) = fp1;
    At<float>((eax + 0xdc)) = fp0;
    At<uint32_t>((eax + 0xe0)) = 0;
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    ecx = loc_m10;
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    edx = loc_mC;
    At<uint32_t>((eax + 0xe8)) = ecx;
    At<float>((StackFrameBase() + 0xfffffff8)) = fp0;
    ecx = loc_m8;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    At<uint32_t>((eax + 0xec)) = edx;
    edx = loc_m4;
    At<uint32_t>((eax + 0xf0)) = ecx;
    At<uint8_t>((eax + 0xe4)) = 1;
    At<uint32_t>((eax + 0xf4)) = edx;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0089A530 branches=14 indirect=0 residual=7 args=6
uint32_t mat4x3_identity_fill(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    double fp5;
    double fp2;
    double fp3;
    double fp4;
    uint32_t loc_m4;

    ecx = a5;
    ebx = a0;
    if (!ZeroFlag()) goto L_0089A550;
    if (!ZeroFlag()) goto L_0089A566;
    if (edx != eax) goto L_0089A566;
    eax = a1;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0089A550:
    if (!ZeroFlag()) goto L_0089A566;
    if (!ZeroFlag()) goto L_0089A566;
    if (edx != eax) goto L_0089A566;
    eax = a3;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0089A566:
    ft0 = fpu_top;
    eax = eax - 1;
    fp0 = 1.0;
    At<float>(ebx) = fp0;
    fp1 = 0.0;
    At<float>((ebx + 4)) = fp1;
    At<float>((ebx + 8)) = fp1;
    At<float>((ebx + 0xc)) = fp1;
    At<float>((ebx + 0x10)) = fp1;
    At<float>((ebx + 0x18)) = fp1;
    At<float>((ebx + 0x1c)) = fp1;
    At<float>((ebx + 0x20)) = fp1;
    At<float>((ebx + 0x24)) = fp1;
    At<float>((ebx + 0x2c)) = fp1;
    At<float>((ebx + 0x30)) = fp1;
    At<float>((ebx + 0x34)) = fp1;
    At<float>((ebx + 0x38)) = fp1;
    At<float>((ebx + 0x14)) = fp0;
    At<float>((ebx + 0x28)) = fp0;
    At<float>((ebx + 0x3c)) = fp0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (eax == 1) goto L_0089A5A6;
    eax = eax - 1;
    if (eax != 1) goto L_0089A5B2;
    esi = a3;
    goto L_0089A5A9;
    L_0089A5A6:
    esi = a1;
    L_0089A5A9:
    ecx = 0x10;
    edi = ebx;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    L_0089A5B2:
    eax = edx;
    eax = eax - 0;
    if (eax == 0) goto L_0089A5FA;
    eax = eax - 1;
    if (eax == 0) goto L_0089A5F5;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_0089A64A;
    edi = a4;
    L_0089A5C6:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = fp0;
    fp1 = At<float>(edi);
    esi = ebx;
    At<float>(StackPointer()) = fp1;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize_copy(ecx, edi, esi, ebx, ecx);
    fp0 = At<float>((edi + 4));
    esi = (ebx + 0x10);
    At<float>(StackPointer()) = fp0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize_copy(ecx);
    fp0 = At<float>((edi + 8));
    esi = (ebx + 0x20);
    At<float>(StackPointer()) = fp0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize_copy(ecx);
    goto L_0089A648;
    L_0089A5F5:
    edi = a2;
    goto L_0089A5C6;
    L_0089A5FA:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    ecx = a2;
    fp0 = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fpu_leaf_004BEA30();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_0089A631;
    ft0 = fpu_top;
    fp0 = 1.0;
    At<float>(ebx) = fp0;
    fp1 = 0.0;
    At<float>((ebx + 4)) = fp1;
    At<float>((ebx + 8)) = fp1;
    At<float>((ebx + 0xc)) = fp1;
    At<float>((ebx + 0x10)) = fp1;
    At<float>((ebx + 0x18)) = fp1;
    At<float>((ebx + 0x1c)) = fp1;
    At<float>((ebx + 0x20)) = fp1;
    At<float>((ebx + 0x24)) = fp1;
    At<float>((ebx + 0x2c)) = fp1;
    At<float>((ebx + 0x14)) = fp0;
    At<float>((ebx + 0x28)) = fp0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    goto L_0089A64A;
    L_0089A631:
    esi = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize();
    esi = (ebx + 0x10);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize();
    esi = (ebx + 0x20);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    vec3_normalize();
    L_0089A648:
    ft0 = fpu_top;
    fp0 = 1.0;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    L_0089A64A:
    eax = a5;
    eax = eax - 0;
    edi = Pop32();
    esi = Pop32();
    if (eax == 0) goto L_0089A682;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_0089A687;
    eax = a3;
    L_0089A65A:
    ft0 = fpu_top;
    fp5 = st[(ft0 + 0) & 7];
    fp0 = At<float>((eax + 0x34));
    At<float>((StackFrameBase() + 0x1c)) = fp0;
    fp1 = At<float>((eax + 0x38));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = At<float>((eax + 0x30));
    eax = ebx;
    At<float>((ebx + 0x30)) = fp2;
    fp3 = BitCastFloat(a5);
    At<float>((ebx + 0x34)) = fp3;
    fp4 = BitCastFloat(loc_m4);
    At<float>((ebx + 0x38)) = fp4;
    At<float>((ebx + 0x3c)) = fp5;
    ebx = Pop32();
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0089A682:
    eax = a1;
    goto L_0089A65A;
    L_0089A687:
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    eax = ebx;
    fp0 = fp0;
    ebx = Pop32();
    fpu_top = (ft0 + 1) & 7;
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
