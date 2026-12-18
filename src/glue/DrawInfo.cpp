// ---------------------------------------------------------------------------
// DrawInfo.cpp - B23-glue group "DrawInfo" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/DrawInfo.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F4180 branches=0 indirect=0 residual=0
uint32_t DrawInfo__vtable_init_005F4180()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;

    fp0 = 1.0;
    ecx = (ecx ^ ecx);
    At<uint8_t>((eax + 4)) = (ecx & 0xFFu);
    At<uint32_t>(eax) = g_9B4E04;
    At<float>((eax + 8)) = fp0;
    fp1 = 0.0;
    At<float>((eax + 0xc)) = fp1;
    At<float>((eax + 0x10)) = fp1;
    At<float>((eax + 0x14)) = fp1;
    At<float>((eax + 0x18)) = fp1;
    At<float>((eax + 0x20)) = fp1;
    At<float>((eax + 0x24)) = fp1;
    At<float>((eax + 0x28)) = fp1;
    At<float>((eax + 0x2c)) = fp1;
    At<float>((eax + 0x34)) = fp1;
    At<float>((eax + 0x38)) = fp1;
    At<float>((eax + 0x3c)) = fp1;
    At<float>((eax + 0x40)) = fp1;
    At<float>((eax + 0x1c)) = fp0;
    At<float>((eax + 0x30)) = fp0;
    At<float>((eax + 0x44)) = fp0;
    At<float>((eax + 0x48)) = fp0;
    At<float>((eax + 0x4c)) = fp1;
    At<float>((eax + 0x50)) = fp1;
    At<float>((eax + 0x54)) = fp1;
    At<float>((eax + 0x58)) = fp1;
    At<float>((eax + 0x60)) = fp1;
    At<float>((eax + 0x64)) = fp1;
    At<float>((eax + 0x68)) = fp1;
    At<float>((eax + 0x6c)) = fp1;
    At<float>((eax + 0x74)) = fp1;
    At<float>((eax + 0x78)) = fp1;
    At<float>((eax + 0x7c)) = fp1;
    At<float>((eax + 0x80)) = fp1;
    At<float>((eax + 0x5c)) = fp0;
    At<float>((eax + 0x70)) = fp0;
    At<float>((eax + 0x84)) = fp0;
    At<float>((eax + 0x88)) = fp0;
    At<float>((eax + 0x8c)) = fp1;
    At<float>((eax + 0x90)) = fp1;
    At<float>((eax + 0x94)) = fp1;
    At<float>((eax + 0x98)) = fp1;
    At<float>((eax + 0xa0)) = fp1;
    At<float>((eax + 0xa4)) = fp1;
    At<float>((eax + 0xa8)) = fp1;
    At<float>((eax + 0xac)) = fp1;
    At<float>((eax + 0xb4)) = fp1;
    At<float>((eax + 0xb8)) = fp1;
    At<float>((eax + 0xbc)) = fp1;
    At<float>((eax + 0xc0)) = fp1;
    At<float>((eax + 0x9c)) = fp0;
    At<float>((eax + 0xb0)) = fp0;
    At<float>((eax + 0xc4)) = fp0;
    At<float>((eax + 0xcc)) = fp1;
    At<float>((eax + 0xd0)) = fp1;
    At<float>((eax + 0xd4)) = fp1;
    At<float>((eax + 0xd8)) = fp0;
    At<uint32_t>((eax + 0xdc)) = ecx;
    At<uint32_t>((eax + 0xe0)) = ecx;
    At<float>((eax + 0x108)) = fp1;
    At<uint32_t>((eax + 0xe4)) = ecx;
    At<uint32_t>((eax + 0xe8)) = ecx;
    At<uint32_t>((eax + 0xec)) = ecx;
    At<uint32_t>((eax + 0xf0)) = ecx;
    At<uint32_t>((eax + 0xf4)) = ecx;
    At<uint32_t>((eax + 0xf8)) = ecx;
    At<uint32_t>((eax + 0xfc)) = ecx;
    At<uint32_t>((eax + 0x100)) = ecx;
    At<uint32_t>((eax + 0x104)) = ecx;
    At<uint32_t>((eax + 0x10c)) = ecx;
    At<uint32_t>((eax + 0x110)) = ecx;
    At<uint32_t>((eax + 0x114)) = ecx;
    At<uint32_t>((eax + 0x118)) = ecx;
    At<uint8_t>((eax + 0x11c)) = (ecx & 0xFFu);
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F42F0 branches=0 indirect=0 residual=0
uint32_t DrawInfo__vtable_init_005F42F0()
{
    uint32_t ecx;

    At<uint32_t>(ecx) = g_9B4E04;
    return {};
    return {};
    return {};
}
// @lift 005F4300 branches=0 indirect=1 residual=0 args=1
uint32_t DrawInfo__dtor_009B4E04(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, esi, StackFrameBase());
    return {};
}
}
