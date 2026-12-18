// ---------------------------------------------------------------------------
// record144.cpp - B23-glue group "record144" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record144.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00415010 branches=3 indirect=0 residual=0 args=1
uint32_t record144_copy_loop_00415010(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (edx == a0) goto L_004150EE;
    ecx = (edx + 0x10c);
    edx = edx - eax;
    edi = (edx + 0xfffffff8);
    ebx = ebx;
    L_00415030:
    edx = At<uint32_t>((ecx + 0xfffffef8));
    At<uint32_t>((eax + 4)) = edx;
    esi = (eax + 8);
    edx = 0x104;
    L_00415041:
    ebx = (ebx & ~0xFFu) | (At<uint8_t>(((esi + (edi * 1)) + 8)) & 0xFFu);
    At<uint8_t>(esi) = (ebx & 0xFFu);
    esi = (esi + 1);
    edx = edx - 1;
    if (edx != 1) goto L_00415041;
    edx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x10c)) = edx;
    edx = At<uint32_t>((ecx + 4));
    At<uint32_t>((eax + 0x110)) = edx;
    edx = At<uint32_t>((ecx + 8));
    At<uint32_t>((eax + 0x114)) = edx;
    edx = At<uint32_t>((ecx + 0xc));
    At<uint32_t>((eax + 0x118)) = edx;
    edx = At<uint32_t>((ecx + 0x10));
    At<uint32_t>((eax + 0x11c)) = edx;
    edx = At<uint32_t>((ecx + 0x14));
    At<uint32_t>((eax + 0x120)) = edx;
    edx = At<uint32_t>((ecx + 0x18));
    At<uint32_t>((eax + 0x124)) = edx;
    edx = At<uint32_t>((ecx + 0x1c));
    At<uint32_t>((eax + 0x128)) = edx;
    edx = At<uint32_t>((ecx + 0x20));
    At<uint32_t>((eax + 0x12c)) = edx;
    edx = At<uint32_t>((ecx + 0x24));
    At<uint32_t>((eax + 0x130)) = edx;
    edx = At<uint8_t>((ecx + 0x28));
    At<uint8_t>((eax + 0x134)) = (edx & 0xFFu);
    edx = At<uint8_t>((ecx + 0x29));
    At<uint8_t>((eax + 0x135)) = (edx & 0xFFu);
    edx = At<uint32_t>((ecx + 0x2c));
    At<uint32_t>((eax + 0x138)) = edx;
    edx = At<uint32_t>((ecx + 0x30));
    At<uint32_t>((eax + 0x13c)) = edx;
    edx = At<uint32_t>((ecx + 0x34));
    At<uint32_t>((eax + 0x140)) = edx;
    eax = (eax + 0x144);
    edx = ((edi + (eax * 1)) + 8);
    ecx = (ecx + 0x144);
    if (edx != a0) goto L_00415030;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    L_004150EE:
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
