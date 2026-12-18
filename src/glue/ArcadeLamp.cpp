// ---------------------------------------------------------------------------
// ArcadeLamp.cpp - B23-glue group "ArcadeLamp" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeLamp.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F70D0 branches=0 indirect=0 residual=0
uint32_t ArcadeLamp__vtable_init_005F70D0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = (esi + 0x74);
    At<uint32_t>(esi) = g_9B4EFC;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    mutex__vtable_init_0084BCC0(ebx);
    ebx = (ebx ^ ebx);
    eax = 0xa;
    At<uint32_t>((esi + 0xc)) = eax;
    At<uint32_t>((esi + 0x14)) = eax;
    eax = (esi + 0x24);
    At<uint8_t>((esi + 4)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 8)) = ebx;
    At<uint32_t>((esi + 0x10)) = ebx;
    At<uint32_t>((esi + 0x18)) = ebx;
    At<uint32_t>((esi + 0x1c)) = ebx;
    At<uint32_t>((esi + 0x20)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    memset(eax, ebx, 0x36);
    eax = (eax ^ eax);
    At<uint32_t>((esi + 0x5a)) = eax;
    At<uint32_t>((esi + 0x5e)) = eax;
    edx = (edx ^ edx);
    At<uint32_t>((esi + 0x62)) = edx;
    ecx = 0xf;
    At<uint16_t>((esi + 0x66)) = (ecx & 0xFFFFu);
    At<uint32_t>((esi + 0x68)) = ebx;
    At<uint32_t>((esi + 0x6c)) = ebx;
    At<uint32_t>((esi + 0x70)) = ebx;
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F7130 branches=0 indirect=1 residual=0 args=1
uint32_t ArcadeLamp__vtable_init_005F7130(uint32_t)
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_9431A4, esi, 0x5f714d, eax, esi, StackFrameBase());
    return eax;
}
// @lift 005F7170 branches=0 indirect=1 residual=0 this=ecx
uint32_t ArcadeLamp__vtable_init_005F7170(uint32_t)
{
    uint32_t eax;

    VCall(g_9431A4, eax);
    return eax;
}
}
