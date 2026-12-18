// ---------------------------------------------------------------------------
// pool.cpp - B23-glue group "pool" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/pool.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BF450 branches=0 indirect=1 residual=0 args=1
uint32_t pool_alloc_0x20_004BF450(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, esi, StackFrameBase());
    return eax;
}
// @lift 006A9DD0 branches=0 indirect=0 residual=0
uint32_t pool_helper_006A9DD0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = eax;
    esi = At<uint32_t>((edi + 0x13c));
    ecx = 9;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    pool_commit_range(edi, esi);
    eax = At<uint32_t>((edi + 0x13c));
    ecx = At<uint32_t>((eax + 0x10));
    edx = At<uint32_t>((ecx + 0x5c));
    ecx = At<uint32_t>(edx);
    eax = At<uint32_t>(eax);
    edx = (ecx * 8);
    edx = (edx - ecx);
    ecx = At<uint32_t>(((eax + (edx * 8)) + 8));
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    At<uint8_t>((ecx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x18));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x30));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x48));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x60));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x78));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0x90));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0xa8));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    ecx = At<uint32_t>((edi + 0x13c));
    edx = At<uint32_t>((ecx + 0x10));
    edx = At<uint32_t>((edx + 0x5c));
    edx = At<uint32_t>((edx + 0xc0));
    ecx = At<uint32_t>(ecx);
    esi = (edx * 8);
    esi = (esi - edx);
    edx = At<uint32_t>(((ecx + (esi * 8)) + 8));
    At<uint8_t>((edx + 0x40)) = (eax & 0xFFu);
    edi = At<uint32_t>((edi + 0x13c));
    eax = At<uint32_t>((edi + 0x10));
    ecx = At<uint32_t>((eax + 0x5c));
    eax = At<uint32_t>((ecx + 0xd8));
    edx = (eax * 8);
    edx = edx - eax;
    eax = At<uint32_t>(edi);
    ecx = At<uint32_t>(((eax + (edx * 8)) + 8));
    edi = Pop32();
    At<uint8_t>((ecx + 0x40)) = 1;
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
// @lift 0076E680 branches=0 indirect=1 residual=0
uint32_t pool_any_live_0076E680()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edi, esi);
    return eax;
}
}
