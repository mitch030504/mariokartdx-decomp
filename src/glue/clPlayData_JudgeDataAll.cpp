// ---------------------------------------------------------------------------
// clPlayData_JudgeDataAll.cpp - B23-glue group "clPlayData_JudgeDataAll" (4 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clPlayData_JudgeDataAll.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0047A0E0 branches=0 indirect=0 residual=0 args=1
uint32_t clPlayData_JudgeDataAll__vtable_init_0047A0E0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    esi = a0;
    eax = (eax | 0xffffffff);
    At<uint32_t>((esi + 4)) = eax;
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    At<uint32_t>(esi) = g_9B2AAC;
    At<uint32_t>((esi + 0x1c)) = ebx;
    At<uint32_t>((esi + 0x20)) = ebx;
    At<uint32_t>((esi + 0x24)) = ebx;
    At<uint32_t>((esi + 0x2c)) = ebx;
    At<uint32_t>((esi + 0x30)) = ebx;
    At<uint32_t>((esi + 0x34)) = ebx;
    At<uint32_t>((esi + 0x3c)) = ebx;
    At<uint32_t>((esi + 0x40)) = ebx;
    At<uint32_t>((esi + 0x44)) = ebx;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 3;
    ecx = (esi + 0x58);
    At<uint32_t>((esi + 0x4c)) = eax;
    At<uint32_t>((esi + 0x50)) = ebx;
    At<uint32_t>((esi + 0x54)) = ebx;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    std_string_assign(g_99CEA0, ebx, eax, esi, ebx, eax, g_8FCE64, 0xffffffff);
    ecx = (esi + 0x74);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    At<uint32_t>((ecx + 0x14)) = 0xf;
    At<uint32_t>((ecx + 0x10)) = ebx;
    At<uint8_t>(ecx) = (ebx & 0xFFu);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    std_string_assign(g_99CEA0, ebx);
    eax = esi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0047A190 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_JudgeDataAll__vslot2_009B2AAC(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, 0x47a19b, esi, StackFrameBase());
    return {};
}
// @lift 0047A1C0 branches=0 indirect=1 residual=0
uint32_t clPlayData_JudgeDataAll__vtable_init_0047A1C0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edi;

    VCall(edi, ecx, eax, 0x47a249, eax, 0x47a22d, eax, 0x47a20d, ecx, 0x47a1e3, eax, edi, ebx);
    return eax;
}
// @lift 0047AF00 branches=0 indirect=1 residual=0 args=1
uint32_t clPlayData_JudgeDataAll__dtor_delete_009B2AAC(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, 0x47b09c, 0x47b08b, 0x47b075, 0x47b069, eax, 0x47b033, 0x47b022, 0x47affe, ecx, 0x47afe6, eax, 0x47afd8, 0x47afc8, eax, 0x47afab, g_9B2A40, 0x47af9d, 0x47af8c, 0x47af7d, 0x47af71, edx, eax, edi, esi, ebx, eax, g_909B88, 0xffffffff, StackFrameBase());
    return eax;
}
}
