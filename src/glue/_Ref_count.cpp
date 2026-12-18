// ---------------------------------------------------------------------------
// _Ref_count.cpp - B23-glue group "_Ref_count" (10 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/_Ref_count.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00405C70 branches=1 indirect=0 residual=0 args=2
uint32_t Ref_count__vtable_init_00405C70(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = a1;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x10, eax, edi, esi, ebx, ecx, eax, g_8F3380, 0xffffffff);
    if ((eax & eax) == 0) goto L_00405CC7;
    ecx = 1;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>(eax) = g_99C9A4;
    At<uint32_t>((eax + 0xc)) = esi;
    goto L_00405CC9;
    L_00405CC7:
    eax = (eax ^ eax);
    L_00405CC9:
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Ref_count__helper_006AA5B0(esi, eax);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00405D00 branches=0 indirect=1 residual=0 this=ecx
uint32_t Ref_count__dtor_0099C9A4(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 1);
    return {};
}
// @lift 006AA430 branches=1 indirect=0 residual=0 args=2
uint32_t Ref_count__vtable_init_006AA430(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = a1;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x10, eax, edi, esi, ebx, ecx, eax, g_90F6E0, 0xffffffff);
    if ((eax & eax) == 0) goto L_006AA487;
    ecx = 1;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>(eax) = g_9DA334;
    At<uint32_t>((eax + 0xc)) = esi;
    goto L_006AA489;
    L_006AA487:
    eax = (eax ^ eax);
    L_006AA489:
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Ref_count__helper_006AA5B0(esi, eax);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006AA4C0 branches=1 indirect=0 residual=0 args=2
uint32_t Ref_count__vtable_init_006AA4C0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = a1;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x10, eax, edi, esi, ebx, ecx, eax, g_8F3ED0, 0xffffffff);
    if ((eax & eax) == 0) goto L_006AA517;
    ecx = 1;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>(eax) = g_9DA348;
    At<uint32_t>((eax + 0xc)) = esi;
    goto L_006AA519;
    L_006AA517:
    eax = (eax ^ eax);
    L_006AA519:
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Ref_count__helper_006AA5B0(esi, eax);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006AA560 branches=0 indirect=1 residual=0 this=ecx
uint32_t Ref_count__dtor_009DA334(uint32_t)
{
    uint32_t esi;

    VCall(g_943480, esi, 0x6aa56e, esi, esi);
    return {};
}
// @lift 006AA580 branches=0 indirect=1 residual=0 this=ecx
uint32_t Ref_count__dtor_009DA348(uint32_t self)
{
    uint32_t edx;

    VCall(edx, self, 1);
    return {};
}
// @lift 006AA5A0 branches=0 indirect=1 residual=0
uint32_t Ref_count__dtor_delete_0099C9A4()
{
    uint32_t edx;

    VCall(edx, 1);
    return {};
}
// @lift 006AA5B0 branches=0 indirect=1 residual=0 args=2
uint32_t Ref_count__helper_006AA5B0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edi;

    VCall(eax, ecx, 0x6aa5d3, edi, ebx, StackFrameBase());
    return eax;
}
// @lift 007F15F0 branches=1 indirect=0 residual=0 args=2
uint32_t Ref_count__vtable_init_007F15F0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = a1;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x10, eax, edi, esi, ebx, ecx, eax, g_8F4C30, 0xffffffff);
    if ((eax & eax) == 0) goto L_007F1647;
    ecx = 1;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>(eax) = g_A093D4;
    At<uint32_t>((eax + 0xc)) = esi;
    goto L_007F1649;
    L_007F1647:
    eax = (eax ^ eax);
    L_007F1649:
    esi = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Ref_count__helper_006AA5B0(esi, eax);
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 007F1720 branches=1 indirect=0 residual=0 this=ecx
uint32_t Ref_count__dtor_00A093D4(uint32_t self)
{
    uint32_t edi;

    edi = At<uint32_t>((self + 0xc));
    if ((edi & edi) == 0) goto L_007F172D;
    edi = edi;
    Ref_count__helper_007F16C0(edi);
    L_007F172D:
    edi = Pop32();
    edi = edi;
    return {};
    return {};
    return {};
}
}
