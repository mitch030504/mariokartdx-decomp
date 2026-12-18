// ---------------------------------------------------------------------------
// median.cpp - B23-glue group "median" (4 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/median.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E1850 branches=3 indirect=0 residual=3 args=3
uint32_t heap_cmp_swap_468_005E1850(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    edx = a2;
    ebx = a0;
    esi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    edi = At<uint32_t>(ebx);
    fp0 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E188B;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E188B:
    eax = a1;
    esi = At<uint32_t>(eax);
    edi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E18C0;
    eax = a1;
    At<uint32_t>(eax) = edi;
    At<uint32_t>(ecx) = esi;
    L_005E18C0:
    esi = At<uint32_t>(ecx);
    edi = At<uint32_t>(ebx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x1d4);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x1d0));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E18EF;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E18EF:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E1980 branches=3 indirect=0 residual=3 args=3
uint32_t heap_cmp_swap_340_005E1980(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    edx = a2;
    ebx = a0;
    esi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    edi = At<uint32_t>(ebx);
    fp0 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E19BB;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E19BB:
    eax = a1;
    esi = At<uint32_t>(eax);
    edi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E19F0;
    eax = a1;
    At<uint32_t>(eax) = edi;
    At<uint32_t>(ecx) = esi;
    L_005E19F0:
    esi = At<uint32_t>(ecx);
    edi = At<uint32_t>(ebx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x154);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x150));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1A1F;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E1A1F:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E1AB0 branches=3 indirect=0 residual=3 args=3
uint32_t heap_cmp_swap_204_005E1AB0(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    edx = a2;
    ebx = a0;
    esi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    edi = At<uint32_t>(ebx);
    fp0 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1AEB;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E1AEB:
    eax = a1;
    esi = At<uint32_t>(eax);
    edi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1B20;
    eax = a1;
    At<uint32_t>(eax) = edi;
    At<uint32_t>(ecx) = esi;
    L_005E1B20:
    esi = At<uint32_t>(ecx);
    edi = At<uint32_t>(ebx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0xcc);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0xc8));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1B4F;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E1B4F:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E1BE0 branches=3 indirect=0 residual=3 args=3
uint32_t heap_cmp_swap_308_005E1BE0(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    edx = a2;
    ebx = a0;
    esi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    edi = At<uint32_t>(ebx);
    fp0 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1C1B;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E1C1B:
    eax = a1;
    esi = At<uint32_t>(eax);
    edi = At<uint32_t>(ecx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1C50;
    eax = a1;
    At<uint32_t>(eax) = edi;
    At<uint32_t>(ecx) = esi;
    L_005E1C50:
    esi = At<uint32_t>(ecx);
    edi = At<uint32_t>(ebx);
    eax = esi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    fp0 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = edi;
    _p = ((int64_t)(int32_t)(eax) * 0x134);
    eax = (uint32_t)_p;
    fp1 = At<float>(((eax + (edx * 1)) + 0x130));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (!ZeroFlag()) goto L_005E1C7F;
    At<uint32_t>(ecx) = edi;
    At<uint32_t>(ebx) = esi;
    L_005E1C7F:
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
