// ---------------------------------------------------------------------------
// DeviceContextPlatformDependency.cpp - B23-glue group "DeviceContextPlatformDependency" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/DeviceContextPlatformDependency.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F4360 branches=0 indirect=1 residual=0 args=1
uint32_t DeviceContextPlatformDependency__vtable_init_005F4360(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, esi, StackFrameBase());
    return {};
}
// @lift 008A74B0 branches=0 indirect=0 residual=1
uint32_t DeviceContextPlatformDependency__vtable_init_008A74B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    At<uint32_t>(edx) = g_A169CC;
    eax = (eax ^ eax);
    esi = (esi ^ esi);
    At<uint32_t>((edx + 4)) = esi;
    At<uint32_t>((edx + 8)) = esi;
    At<uint32_t>((edx + 0xc)) = esi;
    At<uint32_t>((edx + 0x10)) = esi;
    At<uint32_t>((edx + 0x14)) = esi;
    At<uint32_t>((edx + 0x18)) = esi;
    At<uint32_t>((edx + 0x1c)) = esi;
    At<uint32_t>((edx + 0x20)) = esi;
    At<uint32_t>((edx + 0x24)) = esi;
    At<uint32_t>((edx + 0x28)) = esi;
    At<uint32_t>((edx + 0x2c)) = eax;
    At<uint32_t>((edx + 0x30)) = eax;
    At<uint32_t>((edx + 0x34)) = eax;
    At<uint32_t>((edx + 0x38)) = eax;
    At<uint32_t>((edx + 0x3c)) = eax;
    At<uint32_t>((edx + 0x40)) = eax;
    At<uint32_t>((edx + 0x44)) = eax;
    At<uint32_t>((edx + 0x48)) = eax;
    At<uint32_t>((edx + 0x4c)) = eax;
    At<uint32_t>((edx + 0x50)) = eax;
    At<uint32_t>((edx + 0x54)) = eax;
    At<uint32_t>((edx + 0x58)) = eax;
    At<uint32_t>((edx + 0x5c)) = eax;
    At<uint32_t>((edx + 0x60)) = eax;
    At<uint32_t>((edx + 0x64)) = eax;
    At<uint32_t>((edx + 0x68)) = eax;
    At<uint32_t>((edx + 0x6c)) = eax;
    At<uint32_t>((edx + 0x70)) = eax;
    At<uint32_t>((edx + 0x74)) = eax;
    At<uint32_t>((edx + 0x78)) = eax;
    At<uint32_t>((edx + 0x7c)) = eax;
    At<uint32_t>((edx + 0x80)) = eax;
    At<uint32_t>((edx + 0x84)) = eax;
    At<uint32_t>((edx + 0x88)) = eax;
    At<uint32_t>((edx + 0x8c)) = eax;
    At<uint32_t>((edx + 0x90)) = eax;
    At<uint32_t>((edx + 0x94)) = eax;
    At<uint32_t>((edx + 0x98)) = eax;
    At<uint32_t>((edx + 0x9c)) = eax;
    At<uint32_t>((edx + 0xa0)) = eax;
    At<uint32_t>((edx + 0xa4)) = eax;
    At<uint32_t>((edx + 0xa8)) = eax;
    edi = (edx + 0xac);
    ecx = 0x48;
    RepStos<uint32_t>(edi, eax, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, _r_eax); _r_edi += (c->df ? -4 : 4); _r_ecx--; } }
    edi = Pop32();
    At<uint32_t>((edx + 0x1cc)) = esi;
    At<uint32_t>((edx + 0x1d0)) = esi;
    At<uint32_t>((edx + 0x1d4)) = esi;
    At<uint32_t>((edx + 0x1d8)) = esi;
    At<uint32_t>((edx + 0x1dc)) = esi;
    At<uint32_t>((edx + 0x1e0)) = esi;
    At<uint32_t>((edx + 0x1e4)) = esi;
    At<uint32_t>((edx + 0x1e8)) = esi;
    eax = edx;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008A75A0 branches=0 indirect=1 residual=0 args=1
uint32_t DeviceContextPlatformDependency__vtable_init_008A75A0(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, esi, StackFrameBase());
    return {};
}
}
