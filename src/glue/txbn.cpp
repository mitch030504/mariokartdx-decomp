// ---------------------------------------------------------------------------
// txbn.cpp - B23-glue group "txbn" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/txbn.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B9E50 branches=5 indirect=0 residual=0 args=3
uint32_t txbn_header_parse_004B9E50(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = a2;
    if (At<uint8_t>((esi + 0x38)) != 0) goto L_004B9EAB;
    ecx = a0;
    eax = a1;
    edx = At<uint32_t>((esi + 0x2c));
    At<uint32_t>((esi + 0x34)) = eax;
    At<uint32_t>((esi + 0x30)) = ecx;
    At<uint32_t>((edx + 4)) = eax;
    At<uint32_t>(edx) = ecx;
    At<uint32_t>((edx + 0xc)) = ecx;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    if (At<uint8_t>(ecx) != 0x54) goto L_004B9EA5;
    if (At<uint8_t>((ecx + 1)) != 0x58) goto L_004B9EA5;
    if (At<uint8_t>((ecx + 2)) != 0x42) goto L_004B9EA5;
    if (At<uint8_t>((ecx + 3)) != 0x4e) goto L_004B9EA5;
    edi = (ecx + 0xc);
    At<uint32_t>((edx + 0x14)) = edi;
    edi = At<uint32_t>((ecx + 4));
    edi = (edi + (edi * 4));
    ecx = ((ecx + (edi * 8)) + 0xc);
    At<uint32_t>((edx + 0x10)) = ecx;
    At<uint8_t>((edx + 8)) = (eax & 0xFFu);
    edi = Pop32();
    L_004B9EA5:
    At<uint8_t>((esi + 0x38)) = (eax & 0xFFu);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_004B9EAB:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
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
}
