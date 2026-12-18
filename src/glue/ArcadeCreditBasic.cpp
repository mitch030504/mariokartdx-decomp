// ---------------------------------------------------------------------------
// ArcadeCreditBasic.cpp - B23-glue group "ArcadeCreditBasic" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeCreditBasic.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 006001F0 branches=2 indirect=0 residual=0
uint32_t ArcadeCreditBasic__vtable_init_006001F0()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    esi = eax;
    eax = eax;
    esi = esi;
    edi = edi;
    ArcadeCreditBasicBase__vtable_init_00600310(edi, esi);
    eax = (esi + 8);
    edi = (esi + 0x18);
    At<uint32_t>(esi) = g_9B53DC;
    if (eax == edi) goto L_0060021D;
    L_00600210:
    At<uint32_t>(eax) = 1;
    eax = (eax + 4);
    if (eax != edi) goto L_00600210;
    L_0060021D:
    At<uint32_t>(esi) = g_9B53B4;
    At<uint32_t>(edi) = 0;
    eax = eax;
    esi = esi;
    edi = edi;
    operator_new(1);
    At<uint32_t>(edi) = eax;
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
