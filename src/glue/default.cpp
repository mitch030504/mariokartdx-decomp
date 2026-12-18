// ---------------------------------------------------------------------------
// default.cpp - B23-glue group "default" (4 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/default.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004639B0 branches=0 indirect=0 residual=0
uint32_t default_ctor_zero_0x54_004639B0()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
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
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 004BEFC0 branches=3 indirect=0 residual=2 this=ecx
uint32_t default_transform_init_004BEFC0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    double fp0;
    double fp1;

    edx = 1;
    if (!ZeroFlag()) goto L_004BEFF5;
    fp0 = 0.0;
    At<uint32_t>(g_EC2AF8) = (g_EC2AF8 | edx);
    At<float>(g_EC2B00) = fp0;
    At<uint32_t>(g_EC2AFC) = edx;
    At<float>(g_EC2B04) = fp0;
    fp1 = 1.0;
    At<float>(g_EC2B08) = fp1;
    At<float>(g_EC2B0C) = fp1;
    L_004BEFF5:
    if ((int32_t)(eax & eax) < 0) goto L_004BF008;
    if ((SignFlag()==OverflowFlag())) goto L_004BF008;
    self = At<uint32_t>((self + 8));
    eax = (eax + (eax * 4));
    eax = (self + (eax * 4));
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_004BF008:
    eax = g_EC2AFC;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00893F40 branches=2 indirect=0 residual=0 args=2
uint32_t default_value_allocator_array_create_00893F40(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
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
    esi = (esi ^ esi);
    if (At<uint32_t>((edi + 0xc)) != esi) goto L_00893FA6;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    operator_new(0x10, eax, esi, ecx, eax, g_8F2F4B, 0xffffffff);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = eax;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = esi;
    if (eax == esi) goto L_00893F9C;
    esi = (eax + 4);
    At<uint32_t>(eax) = 3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    ArrayConstruct(esi, 4, 3, g_892D20, g_892D30);
    L_00893F9C:
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
    At<uint32_t>((edi + 0xc)) = esi;
    L_00893FA6:
    eax = a0;
    ecx = At<uint32_t>((edi + 0xc));
    edx = a1;
    esi = (ecx + (edx * 4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    DefaultValueAllocator__vtable_init_00892D80(eax);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008E38D0 branches=0 indirect=0 residual=0
uint32_t default_ctor_zero_008E38D0()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = g_A15C54;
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
    At<uint32_t>((eax + 0x3c)) = ecx;
    At<uint32_t>((eax + 0x40)) = ecx;
    At<uint32_t>((eax + 0x44)) = ecx;
    At<uint32_t>((eax + 0x48)) = ecx;
    At<uint32_t>((eax + 0x4c)) = ecx;
    At<uint32_t>((eax + 0x50)) = ecx;
    At<uint32_t>((eax + 0x54)) = ecx;
    At<uint16_t>((eax + 0x58)) = (ecx & 0xFFFFu);
    At<uint32_t>((eax + 0x5c)) = ecx;
    At<uint32_t>((eax + 0x60)) = ecx;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
}
