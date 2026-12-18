// ---------------------------------------------------------------------------
// FastWriter.cpp - B23-glue group "FastWriter" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/FastWriter.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004836A0 branches=0 indirect=1 residual=0
uint32_t FastWriter__vtable_init_004836A0()
{
    uint32_t eax;
    uint32_t esi;

    VCall(g_943480, eax, esi);
    return eax;
}
// @lift 004836E0 branches=0 indirect=1 residual=0 args=1
uint32_t FastWriter__dtor_009B36AC(uint32_t)
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    VCall(edi, esi, 0x483705, eax, edi, esi, StackFrameBase());
    return eax;
}
// @lift 00895640 branches=0 indirect=0 residual=0 args=2
uint32_t FastWriter__dtor_delete_009B36AC(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    edi = (esi + 4);
    ecx = edi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_string_assign(g_99CEA0, 0, edi, esi, ecx);
    eax = a1;
    ecx = esi;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    msg_null_008956B0(eax);
    ecx = edi;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    stl_string_runtime_00403860(g_9B0F50, 1);
    esi = a0;
    At<uint32_t>((esi + 0x14)) = 0xf;
    At<uint32_t>((esi + 0x10)) = 0;
    ecx = esi;
    At<uint8_t>(esi) = 0;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    msg_invalid_string_position_004047D0(edi, 0, 0xffffffff);
    edi = Pop32();
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
