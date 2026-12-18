// ---------------------------------------------------------------------------
// operator.cpp - B23-glue group "operator" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/operator.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F43E0 branches=0 indirect=1 residual=0
uint32_t operator_delete_wrapper_005F43E0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edi, ecx, eax, 0x5f4423, edx, ecx, 0x5f43fe, eax, edi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 005F4B40 branches=2 indirect=0 residual=0
uint32_t operator_new_wrapper_005F4B40()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;

    ebx = (ebx ^ ebx);
    if (g_EC2B60 != ebx) goto L_005F4B8F;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    operator_new(0x58, ebx);
    if (eax == ebx) goto L_005F4B88;
    At<uint32_t>(eax) = ebx;
    At<uint32_t>((eax + 4)) = ebx;
    At<uint32_t>((eax + 8)) = ebx;
    At<uint32_t>((eax + 0x20)) = ebx;
    ecx = 0xf;
    At<uint32_t>((eax + 0x24)) = ecx;
    At<uint8_t>((eax + 0x10)) = (ebx & 0xFFu);
    At<uint32_t>((eax + 0x2c)) = ebx;
    At<uint32_t>((eax + 0x30)) = ebx;
    At<uint32_t>((eax + 0x34)) = ebx;
    At<uint32_t>((eax + 0x4c)) = ebx;
    At<uint32_t>((eax + 0x50)) = ecx;
    At<uint8_t>((eax + 0x3c)) = (ebx & 0xFFu);
    At<uint32_t>(g_EC2B60) = eax;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    return eax;
    L_005F4B88:
    eax = (eax ^ eax);
    At<uint32_t>(g_EC2B60) = eax;
    L_005F4B8F:
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 00746EA0 branches=0 indirect=1 residual=0 args=1
uint32_t operator_delete_00746EA0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, ecx, 0x746ec8, eax, edi, ebx, esi, StackFrameBase());
    return eax;
}
}
