// ---------------------------------------------------------------------------
// object.cpp - B23-glue group "object" (14 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/object.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004011B0 branches=0 indirect=1 residual=0
uint32_t object_query_and_reset_004011B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x4011f6, esi, 0, 0x4011e2, eax, edx, esi, StackFrameBase());
    return eax;
}
// @lift 005E7240 branches=0 indirect=1 residual=0
uint32_t object_member_dtor_005E7240()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, eax, 0x5e727b, esi, 0x5e725a, eax, edi, esi);
    return eax;
}
// @lift 005E77D0 branches=0 indirect=1 residual=0
uint32_t object_delete_005E77D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, eax, 0x5e77d6, esi);
    return eax;
}
// @lift 005E77F0 branches=0 indirect=1 residual=0 args=1
uint32_t calls_only_get_field_0x4_005E7590_005E77F0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, esi, 0x5e7831, ecx, 0x5e781b, eax, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 005E7D70 branches=0 indirect=1 residual=0 args=1
uint32_t object_delete_005E7D70(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, ecx, esi, 0x5e7dd9, eax, 0x5e7dce, edi, 0x5e7db9, eax, 0x5e7da3, esi, eax, edi, esi, ebx, eax, g_8FB368, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00608F50 branches=0 indirect=1 residual=0 args=1
uint32_t object_member_release_00608F50(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, ecx, esi, 0x609013, edi, 0x60900a, 0x608fec, edi, 0x608fe3, 0x608fc5, edi, 0x608fbc, 0x608f9e, edi, 0x608f95, edi, eax, edi, esi, ebx, eax, g_90E7D4, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 006904E0 branches=0 indirect=1 residual=0 args=1
uint32_t object_release_006904E0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 0x69051f, 1, eax, esi, eax, g_8F3F5E, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 007673A0 branches=0 indirect=1 residual=0
uint32_t object_delete_007673A0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, esi, 0x7673d3, edi, 0x7673c0, 1, edi, ebx);
    return {};
}
// @lift 007720C0 branches=0 indirect=1 residual=0 args=1
uint32_t object_delete_007720C0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, esi, 0x772117, eax, 0x7720fc, 1, eax, edi, esi, ebx, eax, g_8F38AB, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00774910 branches=0 indirect=1 residual=0
uint32_t object_delete_00774910()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi, 0x77491e, 1);
    return {};
}
// @lift 0085A6B0 branches=0 indirect=0 residual=0
uint32_t object_state_init_0085A6B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;

    fp0 = 0.0;
    At<uint32_t>((eax + 4)) = 3;
    At<float>((eax + 0x10)) = fp0;
    At<uint32_t>((eax + 0xc)) = 8;
    fp1 = 1.0;
    At<uint32_t>((eax + 0x18)) = 2;
    At<uint16_t>((eax + 0x24)) = 0x101;
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) ^ (ecx & 0xFFu)) & 0xFFu);
    At<uint8_t>((eax + 8)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0x14)) = (ecx & 0xFFu);
    edx = 1;
    At<uint8_t>(eax) = (edx & 0xFFu);
    At<uint32_t>((eax + 0x1c)) = edx;
    At<uint32_t>((eax + 0x20)) = edx;
    At<float>((eax + 0x28)) = fp1;
    At<float>((eax + 0x2c)) = fp1;
    At<float>((eax + 0x30)) = fp1;
    esi = (esi | 0xffffffff);
    At<float>((eax + 0x34)) = fp1;
    At<float>((eax + 0x38)) = fp1;
    At<float>((eax + 0x3c)) = fp1;
    At<float>((eax + 0x40)) = fp1;
    At<float>((eax + 0x44)) = fp1;
    At<float>((eax + 0x48)) = fp1;
    At<float>((eax + 0x4c)) = fp1;
    At<float>((eax + 0x50)) = fp1;
    At<float>((eax + 0x54)) = fp1;
    At<float>((eax + 0x58)) = fp1;
    At<float>((eax + 0x5c)) = fp1;
    At<float>((eax + 0x60)) = fp1;
    At<float>((eax + 0x64)) = fp1;
    At<float>((eax + 0x68)) = fp1;
    At<uint16_t>((eax + 0x8c)) = (esi & 0xFFFFu);
    esi = (esi | esi);
    At<uint16_t>((eax + 0x8e)) = (esi & 0xFFFFu);
    At<float>((eax + 0xb0)) = fp0;
    esi = (esi | 0xffffffff);
    At<float>((eax + 0xb8)) = fp0;
    At<uint16_t>((eax + 0x90)) = (esi & 0xFFFFu);
    At<float>((eax + 0xbc)) = fp0;
    esi = (esi | esi);
    At<float>((eax + 0xc0)) = fp0;
    At<uint16_t>((eax + 0x92)) = (esi & 0xFFFFu);
    At<float>((eax + 0xc4)) = fp0;
    esi = (esi | 0xffffffff);
    At<float>((eax + 0xcc)) = fp0;
    At<uint16_t>((eax + 0x94)) = (esi & 0xFFFFu);
    At<float>((eax + 0xd0)) = fp0;
    esi = (esi | esi);
    At<uint16_t>((eax + 0x96)) = (esi & 0xFFFFu);
    esi = (esi | 0xffffffff);
    At<uint16_t>((eax + 0x98)) = (esi & 0xFFFFu);
    esi = (esi | esi);
    At<uint16_t>((eax + 0x9a)) = (esi & 0xFFFFu);
    esi = (esi | 0xffffffff);
    At<uint16_t>((eax + 0x9c)) = (esi & 0xFFFFu);
    esi = (esi | esi);
    At<uint16_t>((eax + 0x9e)) = (esi & 0xFFFFu);
    esi = (esi | 0xffffffff);
    At<uint16_t>((eax + 0xa0)) = (esi & 0xFFFFu);
    esi = (esi | esi);
    At<uint16_t>((eax + 0xa2)) = (esi & 0xFFFFu);
    At<uint8_t>((eax + 0x6c)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0x78)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0xa4)) = 0x100;
    At<uint32_t>((eax + 0xa8)) = 0;
    At<uint16_t>((eax + 0xac)) = 0;
    At<uint8_t>((eax + 0xae)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0xb4)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0xc8)) = (ecx & 0xFFu);
    esi = Pop32();
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00867330 branches=0 indirect=1 residual=0 args=1
uint32_t object_delete_00867330(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(esi, ecx, edi, 0x867378, eax, 0x867362, eax, edi, esi, ebx, eax, g_90844B, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 008673B0 branches=0 indirect=1 residual=0 args=1
uint32_t object_delete_008673B0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, ecx, esi, 0x8673ed, eax, eax, edi, esi, eax, g_90A0AB, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00888720 branches=0 indirect=1 residual=0 args=1
uint32_t object_assign_00888720(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943480, ecx, esi, 0x888786, esi, 0x888770, eax, 0x88875c, 0x2c, eax, esi, ebx, ecx, eax, g_8F47C3, 0xffffffff, StackFrameBase());
    return eax;
}
}
