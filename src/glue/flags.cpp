// ---------------------------------------------------------------------------
// flags.cpp - B23-glue group "flags" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/flags.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004C29A0 branches=10 indirect=0 residual=7
uint32_t flags_table_parse_004C29A0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;
    uint32_t _jt;

    ecx = At<uint32_t>((eax + 0x8c));
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((ecx & ecx) == 0) goto L_004C2A19;
    ebx = At<uint32_t>((eax + 0x98));
    edi = (edi ^ edi);
    if ((ebx & ebx) == 0) goto L_004C2A19;
    edx = At<uint32_t>((eax + 0x94));
    esi = At<uint32_t>((edx + 4));
    edx = (eax + 0xc);
    goto L_004C29D3;
    L_004C29D0:
    ecx = loc_m4;
    L_004C29D3:
    eax = (uint32_t)(int32_t)(int16_t)( At<uint16_t>(edx) );
    eax = (eax + ecx);
    ecx = At<uint32_t>(esi);
    ecx = At<uint32_t>(ecx);
    ecx = At<uint8_t>((ecx + g_4C2A45));
    _jt = At<uint32_t>(((ecx * 4) + g_4C2A2C));
    if (_jt==g_4C29EA) goto L_004C29EA;
    if (_jt==g_4C29F3) goto L_004C29F3;
    if (_jt==g_4C29F9) goto L_004C29F9;
    if (_jt==g_4C29FF) goto L_004C29FF;
    if (_jt==g_4C2A08) goto L_004C2A08;
    if (_jt==g_4C2A0E) goto L_004C2A0E;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_004C29EA:
    goto L_004C2A0C;
    L_004C29F3:
    goto L_004C2A0C;
    L_004C29F9:
    goto L_004C2A0C;
    L_004C29FF:
    goto L_004C2A0C;
    L_004C2A08:
    L_004C2A0C:
    if (At<uint8_t>((eax + 0x28)) == 0) goto L_004C2A22;
    L_004C2A0E:
    edi = (edi + 1);
    edx = (edx + 2);
    esi = (esi + 4);
    if (edi != ebx) goto L_004C29D0;
    L_004C2A19:
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_004C2A22:
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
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
