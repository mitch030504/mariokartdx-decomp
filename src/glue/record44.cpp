// ---------------------------------------------------------------------------
// record44.cpp - B23-glue group "record44" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record44.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004337F0 branches=3 indirect=0 residual=1 args=2
uint32_t record44_build_index_004337F0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    eax = (eax ^ eax);
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    if ((int32_t)At<uint32_t>((ebx + 0x2a8)) <= (int32_t)eax) goto L_00433867;
    edx = (ebx + 4);
    L_00433810:
    esi = (esi ^ esi);
    edi = (edi ^ edi);
    goto L_00433820;
    L_00433820:
    ecx = At<uint32_t>((edx + 0xfffffffc));
    ecx = At<uint16_t>(((ecx + (edi * 1)) + 0x24));
    if (!ZeroFlag()) goto L_00433842;
    At<uint8_t>((edx + 0x38)) = 1;
    goto L_00433842;
    ecx = (ecx + eax);
    At<uint32_t>(((ebx + (ecx * 4)) + 0xc)) = esi;
    L_00433842:
    esi = (esi + 1);
    edi = (edi + 0x28);
    ecx = a1;
    At<uint32_t>((edx + 0x3c)) = ecx;
    ecx = a0;
    ecx = (ecx + 1);
    eax = (eax + 0x11);
    edx = (edx + 0x44);
    At<uint32_t>((StackFrameBase() + 8)) = ecx;
    if ((int32_t)ecx < (int32_t)At<uint32_t>((ebx + 0x2a8))) goto L_00433810;
    edi = Pop32();
    esi = Pop32();
    L_00433867:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
