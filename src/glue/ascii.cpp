// ---------------------------------------------------------------------------
// ascii.cpp - B23-glue group "ascii" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ascii.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004BAB10 branches=4 indirect=0 residual=2
uint32_t ascii_to_fullwidth_004BAB10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ecx = (ecx ^ ecx);
    if ((esi & esi) == 0) goto L_004BAB9F;
    goto L_004BAB20;
    L_004BAB20:
    eax = At<uint16_t>((edx + (ecx * 2)));
    edi = 0x30;
    edi = 0x39;
    eax = (eax + 0xfffffee0);
    goto L_004BAB95;
    edi = 0x61;
    edi = 0x7a;
    eax = (eax + 0xfffffee0);
    goto L_004BAB95;
    edi = 0x41;
    edi = 0x5a;
    eax = (eax + 0xfffffee0);
    goto L_004BAB95;
    edi = 0x20;
    if (!ZeroFlag()) goto L_004BAB86;
    eax = 0x3000;
    goto L_004BAB95;
    L_004BAB86:
    edi = 0x2e;
    if (!ZeroFlag()) goto L_004BAB99;
    eax = 0xff0e;
    L_004BAB95:
    At<uint16_t>((edx + (ecx * 2))) = (eax & 0xFFFFu);
    L_004BAB99:
    ecx = (ecx + 1);
    if (ecx < esi) goto L_004BAB20;
    edi = Pop32();
    L_004BAB9F:
    eax = eax;
    ecx = ecx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
