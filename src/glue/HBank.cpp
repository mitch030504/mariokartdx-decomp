// ---------------------------------------------------------------------------
// HBank.cpp - B23-glue group "HBank" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/HBank.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B6210 branches=0 indirect=0 residual=0
uint32_t HBank__vtable_init_004B6210()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = ecx;
    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint8_t>((eax + 0x14)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 4)) = g_9B3AF8;
    edx = 0x876500;
    At<uint32_t>((eax + 0x10)) = edx;
    At<uint32_t>((eax + 0x1c)) = ecx;
    At<uint32_t>((eax + 0x20)) = ecx;
    At<uint32_t>((eax + 0x24)) = edx;
    At<uint8_t>((eax + 0x28)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x18)) = g_9B3708;
    At<uint32_t>((eax + 0x2c)) = ecx;
    At<uint32_t>((eax + 0x44)) = 0xf;
    At<uint32_t>((eax + 0x40)) = ecx;
    At<uint8_t>((eax + 0x30)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x4c)) = ecx;
    At<uint32_t>((eax + 0x50)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
}
