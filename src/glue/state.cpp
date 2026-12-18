// ---------------------------------------------------------------------------
// state.cpp - B23-glue group "state" (9 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/state.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E39D0 branches=3 indirect=0 residual=2 args=1
uint32_t state_predicate_005E39D0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = a0;
    ebx = At<uint32_t>(eax);
    if (ebx == At<uint32_t>((eax + 4))) goto L_005E3A29;
    L_005E39E0:
    eax = At<uint32_t>(ebx);
    edi = At<uint32_t>(eax);
    esi = At<uint32_t>(edi);
    edx = (edx ^ edx);
    eax = 3;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 0x4c));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = edx;
    edx = At<uint32_t>((esi + 0x48));
    eax = (edx + (eax * 4));
    edx = 1;
    edx = ((ecx & 0xFFu) << 4);
    At<uint32_t>(eax) = (At<uint32_t>(eax) | edx);
    if (At<uint8_t>((edi + 8)) == 0) goto L_005E3A18;
    eax = At<uint32_t>(edi);
    ecx = At<uint32_t>(eax);
    eax = At<uint32_t>((ecx + 0xc0));
    At<uint32_t>((eax + 0x130)) = (At<uint32_t>((eax + 0x130)) | 1);
    L_005E3A18:
    edx = a0;
    ebx = (ebx + 4);
    At<uint8_t>((edi + 9)) = 0;
    if (ebx != At<uint32_t>((edx + 4))) goto L_005E39E0;
    edi = Pop32();
    esi = Pop32();
    L_005E3A29:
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
// @lift 007295F0 branches=2 indirect=0 residual=0
uint32_t state_id_to_mode_007295F0()
{
    uint32_t eax;
    uint32_t ecx;

    if (eax != 0xffffffff) goto L_007295F8;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    L_007295F8:
    if (eax != 0xa) goto L_00729603;
    eax = 2;
    eax = eax;
    ecx = ecx;
    return eax;
    L_00729603:
    ecx = (ecx ^ ecx);
    ecx = (ecx & ~0xFFu) | (((SignFlag() == OverflowFlag())) ? 1 : 0 & 0xFFu);
    eax = ecx;
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0072D870 branches=0 indirect=1 residual=0
uint32_t state_id_query_0072D870()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, eax, 0x72d89a, eax, esi);
    return eax;
}
// @lift 00773940 branches=0 indirect=1 residual=0
uint32_t state_machine_set_00773940()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, edx, 1);
    return {};
}
// @lift 007A4050 branches=0 indirect=1 residual=0
uint32_t state_cleanup_007A4050()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(eax, ecx, 0x7a4093, eax, 2, 0x7a4077, eax, 2, 0x7a4064, eax, 2, esi);
    return eax;
}
// @lift 007D58F0 branches=0 indirect=1 residual=0
uint32_t state_id_save_007D58F0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 007D5930 branches=0 indirect=1 residual=0
uint32_t state_id_restore_007D5930()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 007FC190 branches=0 indirect=1 residual=0
uint32_t state_id_save_007FC190()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
// @lift 007FC3E0 branches=0 indirect=1 residual=0
uint32_t state_id_restore_007FC3E0()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
}
