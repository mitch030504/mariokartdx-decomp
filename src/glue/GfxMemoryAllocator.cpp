// ---------------------------------------------------------------------------
// GfxMemoryAllocator.cpp - B23-glue group "GfxMemoryAllocator" (3 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/GfxMemoryAllocator.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F43A0 branches=0 indirect=0 residual=0 args=1
uint32_t GfxMemoryAllocator__dtor_delete_009B4E34(uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    eax = eax;
    operator_new(eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 005F43C0 branches=0 indirect=1 residual=0 args=1
uint32_t GfxMemoryAllocator__vslot2_009B4E34(uint32_t)
{
    uint32_t eax;

    VCall(g_943480, eax, StackFrameBase());
    return eax;
}
// @lift 005F44A0 branches=0 indirect=0 residual=0 args=1
uint32_t GfxMemoryAllocator__vtable_init_005F44A0(uint32_t a0)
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
    ebx = (ebx ^ ebx);
    At<uint32_t>(esi) = ebx;
    At<uint32_t>((esi + 4)) = ebx;
    At<uint32_t>((esi + 8)) = g_9B4E34;
    eax = (esi + 0xc);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    ArrayConstruct(eax, 0x10, 2, g_8A8890, g_8A8940, eax, esi, ebx, eax, g_8F8999, 0xffffffff);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    At<uint32_t>((esi + 0x2c)) = g_9B4D9C;
    At<uint32_t>((esi + 0x30)) = ebx;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    At<uint32_t>((esi + 0x34)) = g_A16954;
    ecx = (esi + 0x38);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 3;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    ArrayConstruct(ecx, 0x20, 5, g_8A6610, g_8A6710);
    eax = (esi + 0xd8);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    DrawInfo__vtable_init_005F4180();
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 5;
    At<uint32_t>((esi + 0x25c)) = ebx;
    At<uint32_t>((esi + 0x264)) = ebx;
    At<uint8_t>((esi + 0x268)) = (ebx & 0xFFu);
    At<uint32_t>((esi + 0x260)) = g_A16E9C;
    At<uint32_t>((esi + 0x26c)) = ebx;
    At<uint32_t>((esi + 0x270)) = ebx;
    At<uint32_t>((esi + 0x274)) = ebx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0xffffffff;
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
}
