// ---------------------------------------------------------------------------
// prng.cpp - B23-glue group "prng" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/prng.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00433518 branches=11 indirect=0 residual=21
uint32_t prng_mod1000_record_shuffle_00433518()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;
    uint32_t loc_m8;
    int64_t _n;
    int32_t _d;
    uint32_t loc_mC;
    uint32_t loc_m10;
    uint32_t loc_m14;

    (void)_d; // written only
    (void)_n; // written only
    goto L_00433520;
    L_00433520:
    esi = loc_m4;
    edi = loc_m8;
    eax = g_A9F294;
    edx = g_A9F29C;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F298;
    At<uint32_t>(g_A9F294) = eax;
    At<uint32_t>(g_A9F298) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433588;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433588:
    eax = (edi + (ebx * 1));
    ecx = 0x11;
    edi = (ebx + 0xffffffbc);
    if (!ZeroFlag()) goto L_00433599;
    esi = At<uint32_t>(esi);
    goto L_0043359C;
    L_00433599:
    esi = At<uint32_t>((esi + 4));
    L_0043359C:
    esi = esi + eax;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433602;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433602:
    edi = ebx;
    if (!ZeroFlag()) goto L_00433616;
    edx = loc_m4;
    eax = loc_m8;
    ecx = At<uint32_t>(edx);
    eax = eax + ebx;
    esi = ((eax + (ecx * 1)) + 0x44);
    goto L_00433625;
    L_00433616:
    eax = loc_m4;
    ecx = At<uint32_t>((eax + 4));
    eax = loc_m8;
    eax = eax + ebx;
    esi = ((ecx + (eax * 1)) + 0x44);
    L_00433625:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F29C;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F298;
    At<uint32_t>(g_A9F294) = eax;
    At<uint32_t>(g_A9F298) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_0043368E;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_0043368E:
    edi = (ebx + 0x44);
    if (!ZeroFlag()) goto L_0043369F;
    esi = loc_mC;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = esi + At<uint32_t>(eax);
    goto L_004336AA;
    L_0043369F:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_mC);
    esi = esi + ebx;
    L_004336AA:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_00433713;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_00433713:
    edi = (ebx + 0x88);
    if (!ZeroFlag()) goto L_00433727;
    esi = loc_m10;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = esi + At<uint32_t>(eax);
    goto L_00433732;
    L_00433727:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_m10);
    esi = esi + ebx;
    L_00433732:
    ecx = 0x11;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    eax = g_A9F294;
    edx = g_A9F298;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F29C;
    At<uint32_t>(g_A9F298) = eax;
    At<uint32_t>(g_A9F294) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    At<uint32_t>(g_A9F29C) = edx;
    eax = (eax & 0x7fffffff);
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    ecx = 0x3e8;
    _n = ((uint64_t)edx<<32 | eax);
    _d = ecx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    At<uint32_t>(g_EAF480) = (g_EAF480 + 1);
    edx = (edx + 1);
    edx = (edx & 0x80000001);
    if ((int32_t)(edx & 0x80000001) >= 0) goto L_0043379B;
    edx = (edx - 1);
    edx = (edx | 0xfffffffe);
    edx = edx + 1;
    L_0043379B:
    edi = (ebx + 0xcc);
    if (!ZeroFlag()) goto L_004337AF;
    esi = loc_m14;
    eax = loc_m4;
    esi = (esi + ebx);
    esi = (esi + At<uint32_t>(eax));
    goto L_004337BA;
    L_004337AF:
    ecx = loc_m4;
    esi = At<uint32_t>((ecx + 4));
    esi = (esi + loc_m14);
    esi = (esi + ebx);
    L_004337BA:
    ecx = 0x11;
    ebx = ebx + 0x154;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) -= 1;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    if (!ZeroFlag()) goto L_00433520;
    ebx = loc_m4;
    edi = Pop32();
    At<uint32_t>((ebx + 0x2b4)) = 2;
    esi = Pop32();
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
