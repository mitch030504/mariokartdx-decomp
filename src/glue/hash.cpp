// ---------------------------------------------------------------------------
// hash.cpp - B23-glue group "hash" (11 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/hash.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005E7770 branches=3 indirect=0 residual=0 args=1
uint32_t hash_map_bucket_grow_005E7770(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = At<uint32_t>((edi + 4));
    ebx = a0;
    edx = (edi + 0x10);
    esi = At<uint32_t>(edx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    eax = At<uint32_t>((edx + 4));
    if (esi == eax) goto L_005E77A5;
    ecx = eax;
    if (eax == eax) goto L_005E77A2;
    L_005E7791:
    ebx = At<uint32_t>(ecx);
    At<uint32_t>(esi) = ebx;
    ecx = (ecx + 4);
    esi = (esi + 4);
    if (ecx != eax) goto L_005E7791;
    ebx = a0;
    L_005E77A2:
    At<uint32_t>((edx + 4)) = esi;
    L_005E77A5:
    eax = At<uint32_t>(edx);
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = (ebx + (ebx * 1));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    std_vector_length_error_005E79D0(eax, ecx, esi, ebx, ecx);
    edx = (ebx + 0xffffffff);
    esi = Pop32();
    At<uint32_t>((edi + 0x24)) = ebx;
    At<uint32_t>((edi + 0x20)) = edx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E7E00 branches=12 indirect=0 residual=1 args=3
uint32_t hash_map_find_or_insert_005E7E00(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t sp_10;
    uint32_t sp_14;

    eax = a1;
    edi = ecx;
    esi = At<uint32_t>((edi + 0x20));
    At<uint32_t>((StackPointer() + 0x14)) = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    fnv1a_hash_005EA220(eax);
    ebx = eax;
    ebx = (ebx & esi);
    if (At<uint32_t>((edi + 0x24)) > ebx) goto L_005E7E30;
    esi = (1 >> 4);
    ecx = (ecx | 0xffffffff);
    ecx = (ecx - esi);
    ebx = (ebx + ecx);
    L_005E7E30:
    edx = At<uint32_t>((edi + 0x10));
    ecx = At<uint32_t>((edx + (ebx * 8)));
    esi = At<uint32_t>((edi + 4));
    edi = (edi + 4);
    eax = (edx + (ebx * 8));
    At<uint32_t>((StackPointer() + 0x14)) = edi;
    if (esi == 0) goto L_005E7E81;
    eax = At<uint32_t>((eax + 4));
    esi = At<uint32_t>(eax);
    if (esi == 0) goto L_005E7E81;
    L_005E7E50:
    esi = At<uint32_t>((esi + 4));
    edi = At<uint32_t>((esi + 0x18));
    eax = (esi + 8);
    if (At<uint32_t>((esi + 0x1c)) < 8) goto L_005E7E61;
    eax = At<uint32_t>(eax);
    L_005E7E61:
    ecx = a1;
    eax = At<uint32_t>((ecx + 0x10));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network_seen_in_caller_cluster_00469B00(eax);
    if ((eax & eax) == 0) goto L_005E7EC1;
    ecx = sp_10;
    edx = At<uint32_t>((ecx + 0x10));
    if (!ZeroFlag()) goto L_005E7E50;
    edi = sp_14;
    L_005E7E81:
    ecx = a2;
    eax = At<uint32_t>(ecx);
    if (esi == eax) goto L_005E7E99;
    ecx = edi;
    edx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_length_error_005E80B0(esi, ecx, eax);
    ecx = a2;
    L_005E7E99:
    edx = sp_10;
    eax = At<uint32_t>((edx + 0x10));
    edx = At<uint32_t>((eax + (ebx * 8)));
    eax = (eax + (ebx * 8));
    At<uint32_t>((StackPointer() + 0x14)) = ecx;
    if (edx != At<uint32_t>(edi)) goto L_005E7F07;
    At<uint32_t>(eax) = ecx;
    ecx = sp_10;
    edx = At<uint32_t>((ecx + 0x10));
    eax = sp_14;
    At<uint32_t>(((edx + (ebx * 8)) + 4)) = eax;
    goto L_005E7F31;
    L_005E7EC1:
    eax = a1;
    edi = At<uint32_t>((eax + 0x10));
    ecx = (esi + 8);
    if (At<uint32_t>((eax + 0x14)) < 8) goto L_005E7ED2;
    eax = At<uint32_t>(eax);
    L_005E7ED2:
    eax = At<uint32_t>((ecx + 0x10));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    network_seen_in_caller_cluster_00469B00(eax);
    edi = sp_14;
    if ((eax & eax) == 0) goto L_005E7EE7;
    esi = At<uint32_t>(esi);
    goto L_005E7E81;
    L_005E7EE7:
    eax = a2;
    ecx = (StackPointer() + 0x18);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    calls_only_get_field_0x4_005E7590_005E8020(ecx, eax);
    eax = a0;
    At<uint32_t>(eax) = esi;
    At<uint8_t>((eax + 4)) = 0;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_005E7F07:
    if (edx != esi) goto L_005E7F0F;
    At<uint32_t>(eax) = ecx;
    goto L_005E7F31;
    L_005E7F0F:
    ecx = At<uint32_t>((eax + 4));
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 4)) = ecx;
    if (ecx == sp_14) goto L_005E7F31;
    edx = sp_10;
    eax = At<uint32_t>((edx + 0x10));
    ecx = At<uint32_t>(((eax + (ebx * 8)) + 4));
    edx = At<uint32_t>((ecx + 4));
    ebx = ((eax + (ebx * 8)) + 4);
    At<uint32_t>(ebx) = edx;
    L_005E7F31:
    edi = sp_10;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_map_rehash_005E7F50();
    eax = a0;
    ecx = a2;
    edi = Pop32();
    esi = Pop32();
    At<uint32_t>(eax) = ecx;
    At<uint8_t>((eax + 4)) = 1;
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
// @lift 005E7F50 branches=6 indirect=0 residual=1
uint32_t hash_map_rehash_005E7F50()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    double fp3;
    double fp2;
    uint32_t loc_m4;

    (void)fp2; // written only
    (void)fp3; // written only
    ft0 = fpu_top;
    eax = At<uint32_t>((edi + 8));
    fp0 = At<float>((edi + 0x28));
    fp1 = At<uint32_t>((edi + 8));
    esi = At<uint32_t>((edi + 0x24));
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    ecx = esi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    fp0 = At<uint32_t>((StackFrameBase() + 0xfffffffc));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 1) & 7];
    fp1 = st[(ft0 + 0) & 7];
    fp3 = st[(ft0 + 2) & 7];
    fp0 = (fp0) / (fp1);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp2 = BitCastFloat(loc_m4);
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 3) & 7;
    if (!ZeroFlag()) goto L_005E800F;
    eax = (eax ^ eax);
    eax = (eax + 1);
    esi = (esi + esi);
    ebx = At<uint32_t>((edi + 0x10));
    ecx = At<uint32_t>((edi + 0x14));
    eax = At<uint32_t>((edi + 4));
    edx = (edi + 0x10);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    if (ebx == ecx) goto L_005E7FD4;
    eax = ecx;
    if (ecx == ecx) goto L_005E7FCE;
    L_005E7FC0:
    edx = At<uint32_t>(eax);
    At<uint32_t>(ebx) = edx;
    eax = (eax + 4);
    ebx = (ebx + 4);
    if (eax != ecx) goto L_005E7FC0;
    L_005E7FCE:
    edx = (edi + 0x10);
    At<uint32_t>((edx + 4)) = ebx;
    L_005E7FD4:
    eax = At<uint32_t>(edx);
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = (esi + (esi * 1));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    std_vector_length_error_005E79D0(eax, ecx, esi, ebx);
    eax = At<uint32_t>((edi + 4));
    edx = (esi + 0xffffffff);
    At<uint32_t>((edi + 0x20)) = edx;
    At<uint32_t>((edi + 0x24)) = esi;
    if (At<uint32_t>(eax) == eax) goto L_005E800F;
    ebx = At<uint32_t>((eax + 4));
    L_005E7FF6:
    eax = At<uint32_t>((edi + 4));
    esi = At<uint32_t>(eax);
    ecx = (esi + 8);
    edx = (StackFrameBase() + 0xfffffff8);
    ecx = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    hash_map_find_or_insert_005E7E00(edx, ecx, esi);
    if (esi != ebx) goto L_005E7FF6;
    L_005E800F:
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9310 branches=2 indirect=0 residual=1
uint32_t hash_expand4_005E9310()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    ecx = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((ecx + 0x80));
    eax = eax - 0;
    if (eax == 0) goto L_005E932A;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E9338;
    eax = At<uint32_t>((ecx + 0x84));
    goto L_005E9335;
    L_005E932A:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E9335:
    At<uint32_t>((edi + 0x68)) = eax;
    L_005E9338:
    eax = At<uint32_t>((edi + 0x68));
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0x54)) = edx;
    esi = esi + 3;
    At<uint32_t>((edi + 0x58)) = eax;
    At<uint32_t>((edi + 0x5c)) = ecx;
    At<uint32_t>((edi + 0x60)) = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9390 branches=2 indirect=0 residual=1
uint32_t hash_expand4_005E9390()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    ecx = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((ecx + 0x6c));
    eax = eax - 0;
    if (eax == 0) goto L_005E93A4;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E93B5;
    eax = At<uint32_t>((ecx + 0x70));
    goto L_005E93AF;
    L_005E93A4:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E93AF:
    At<uint32_t>((edi + 0x100)) = eax;
    L_005E93B5:
    eax = At<uint32_t>((edi + 0x100));
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0xec)) = edx;
    esi = esi + 3;
    At<uint32_t>((edi + 0xf0)) = eax;
    At<uint32_t>((edi + 0xf4)) = ecx;
    At<uint32_t>((edi + 0xf8)) = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9410 branches=2 indirect=0 residual=1
uint32_t hash_expand4_005E9410()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    ecx = At<uint32_t>((edi + 8));
    eax = At<uint32_t>((ecx + 0x7c));
    eax = eax - 0;
    if (eax == 0) goto L_005E9427;
    eax = eax - 1;
    if (!ZeroFlag()) goto L_005E9435;
    eax = At<uint32_t>((ecx + 0x80));
    goto L_005E9432;
    L_005E9427:
    eax = g_A58C84;
    eax = eax + 1;
    At<uint32_t>(g_A58C84) = eax;
    L_005E9432:
    At<uint32_t>((edi + 0x78)) = eax;
    L_005E9435:
    eax = At<uint32_t>((edi + 0x78));
    edx = eax;
    edx = (0x1e >> 4);
    edx = (edx ^ eax);
    _p = ((int64_t)(int32_t)(edx) * 0x19770322);
    edx = (uint32_t)_p;
    eax = edx;
    eax = (0x1e >> 4);
    eax = (eax ^ edx);
    _p = ((int64_t)(int32_t)(eax) * 0x19770322);
    eax = (uint32_t)_p;
    eax = eax + 1;
    ecx = eax;
    ecx = (0x1e >> 4);
    ecx = (ecx ^ eax);
    _p = ((int64_t)(int32_t)(ecx) * 0x19770322);
    ecx = (uint32_t)_p;
    ecx = ecx + 2;
    esi = ecx;
    esi = (0x1e >> 4);
    esi = (esi ^ ecx);
    _p = ((int64_t)(int32_t)(esi) * 0x19770322);
    esi = (uint32_t)_p;
    At<uint32_t>((edi + 0x64)) = edx;
    esi = esi + 3;
    At<uint32_t>((edi + 0x68)) = eax;
    At<uint32_t>((edi + 0x6c)) = ecx;
    At<uint32_t>((edi + 0x70)) = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E9590 branches=1 indirect=0 residual=0 args=3
uint32_t hash_map_insert_node_005E9590(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    ebx = a2;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    operator_new(0x58, eax, edi, esi, ebx, eax, g_8F9C79, 0xffffffff);
    edi = eax;
    eax = (eax ^ eax);
    At<uint32_t>((StackFrameBase() + 0x10)) = edi;
    bad_alloc__vtable_init_005E964E();
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    ecx = a0;
    edx = a1;
    esi = (edi + 8);
    At<uint32_t>(edi) = ecx;
    At<uint32_t>((edi + 4)) = edx;
    At<uint32_t>((StackFrameBase() + 8)) = esi;
    At<uint32_t>((StackFrameBase() + 0xc)) = esi;
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 1;
    if (esi == eax) goto L_005E961C;
    ecx = (ecx ^ ecx);
    At<uint32_t>((esi + 0x14)) = 7;
    At<uint32_t>((esi + 0x10)) = eax;
    At<uint16_t>(esi) = (ecx & 0xFFFFu);
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_invalid_string_position_0040FBB0(ebx, eax, 0xffffffff);
    esi = esi + 0x1c;
    ecx = (ebx + 0x1c);
    At<uint8_t>((StackFrameBase() + 0xfffffffc)) = 2;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    hash_key_copy_005E7870(esi);
    L_005E961C:
    eax = edi;
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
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
// @lift 008929A0 branches=5 indirect=0 residual=3
uint32_t hash_insert_1024_008929A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t returnAddress;

    edx = (edx & ~0xFFu) | (At<uint8_t>(edi) & 0xFFu);
    eax = (eax ^ eax);
    esi = edi;
    if (((edx & 0xFFu) & (edx & 0xFFu)) == 0) goto L_008929BF;
    goto L_008929B0;
    L_008929B0:
    edx = (uint32_t)(int32_t)(int8_t)((edx & 0xFFu));
    eax = (eax + (eax * 2));
    esi = (esi + 1);
    eax = (eax + edx);
    edx = (edx & ~0xFFu) | (At<uint8_t>(esi) & 0xFFu);
    if (!ZeroFlag()) goto L_008929B0;
    L_008929BF:
    esi = returnAddress;
    eax = (eax & 0x3ff);
    edx = eax;
    eax = At<uint32_t>(ecx);
    At<uint32_t>(eax) = edi;
    eax = At<uint32_t>(ecx);
    At<uint32_t>((eax + 4)) = esi;
    eax = At<uint32_t>(ecx);
    At<uint32_t>((eax + 8)) = 0;
    eax = At<uint32_t>(((ecx + (edx * 4)) + 8));
    esi = Pop32();
    if (!ZeroFlag()) goto L_008929F1;
    eax = At<uint32_t>(ecx);
    At<uint32_t>(((ecx + (edx * 4)) + 8)) = eax;
    At<uint32_t>(ecx) = At<uint32_t>(ecx) + 0xc;
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    L_008929F1:
    if (At<uint32_t>((eax + 8)) == 0) goto L_00892A00;
    L_008929F7:
    eax = At<uint32_t>((eax + 8));
    if (!ZeroFlag()) goto L_008929F7;
    L_00892A00:
    edx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 8)) = edx;
    At<uint32_t>(ecx) = At<uint32_t>(ecx) + 0xc;
    eax = eax;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008A65D0 branches=4 indirect=0 residual=1
uint32_t wstring_compare_008A65D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    L_008A65D0:
    edx = (edx & ~0xFFFFu) | (At<uint16_t>(eax) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>(ecx)) goto L_008A65FC;
    if (((edx & 0xFFFFu) & (edx & 0xFFFFu)) == 0) goto L_008A65F2;
    edx = (edx & ~0xFFFFu) | (At<uint16_t>((eax + 2)) & 0xFFFFu);
    if ((edx & 0xFFFFu) != At<uint16_t>((ecx + 2))) goto L_008A65FC;
    eax = (eax + 4);
    ecx = ecx + 4;
    if (!ZeroFlag()) goto L_008A65D0;
    L_008A65F2:
    eax = (eax ^ eax);
    ecx = (ecx ^ ecx);
    eax = (eax & ~0xFFu) | ((SignFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008A65FC:
    eax = eax - eax - (CarryFlag() ? 1 : 0);
    eax = eax - 0xffffffff - (CarryFlag() ? 1 : 0);
    ecx = (ecx ^ ecx);
    eax = (eax & ~0xFFu) | ((SignFlag()) ? 1 : 0 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 008A6D90 branches=12 indirect=0 residual=0 args=2
uint32_t hash_table_rehash_insert(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    ebx = a1;
    edi = eax;
    eax = At<uint32_t>((edi + 4));
    if (At<uint32_t>((edi + 8)) != 0) goto L_008A6DB9;
    L_008A6DA7:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    msg_map_set_t_too_long_008919C0(esi, 1, ebx, edi, ebx);
    edi = Pop32();
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008A6DB9:
    ecx = a0;
    if (ecx != At<uint32_t>(eax)) goto L_008A6DE9;
    ecx = At<uint32_t>((ecx + 0xc));
    eax = At<uint32_t>((ebx + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6ECD;
    L_008A6DD4:
    eax = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    msg_map_set_t_too_long_008919C0(esi, 1, ebx);
    edi = Pop32();
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008A6DE9:
    if (ecx != eax) goto L_008A6E1C;
    eax = At<uint32_t>((eax + 8));
    ecx = At<uint32_t>((ebx + 0xc));
    At<uint32_t>((StackFrameBase() + 0xc)) = eax;
    eax = At<uint32_t>((eax + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6ECD;
    eax = a1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    msg_map_set_t_too_long_008919C0(esi, 0, ebx);
    edi = Pop32();
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008A6E1C:
    ecx = At<uint32_t>((ecx + 0xc));
    eax = At<uint32_t>((ebx + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6E6E;
    eax = a0;
    At<uint32_t>((StackFrameBase() + 0xc)) = eax;
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    clEventLayerSwitch__helper_0088DD80();
    edx = a1;
    ecx = At<uint32_t>((ebx + 0xc));
    eax = At<uint32_t>((edx + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6E6E;
    eax = a1;
    ecx = At<uint32_t>((eax + 8));
    if (At<uint8_t>((ecx + 0x15)) == 0) goto L_008A6DD4;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    msg_map_set_t_too_long_008919C0(esi, 0, ebx);
    edi = Pop32();
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008A6E6E:
    edx = a0;
    ecx = At<uint32_t>((ebx + 0xc));
    eax = At<uint32_t>((edx + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6ECD;
    eax = a0;
    At<uint32_t>((StackFrameBase() + 0xc)) = eax;
    eax = (StackFrameBase() + 0xc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    stl_tree_lbound_00485CC0();
    eax = a1;
    if (eax == At<uint32_t>((edi + 4))) goto L_008A6EA8;
    ecx = At<uint32_t>((eax + 0xc));
    eax = At<uint32_t>((ebx + 0xc));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    wstring_compare_008A65D0();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_008A6ECD;
    eax = a1;
    L_008A6EA8:
    ecx = a0;
    edx = At<uint32_t>((ecx + 8));
    if (At<uint8_t>((edx + 0x15)) == 0) goto L_008A6DA7;
    eax = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    msg_map_set_t_too_long_008919C0(esi, 0, ebx);
    edi = Pop32();
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008A6ECD:
    eax = (StackFrameBase() + 0xfffffff8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    hash_table_rehash_release(edi, eax, ebx);
    ecx = At<uint32_t>(eax);
    edi = Pop32();
    At<uint32_t>(esi) = ecx;
    eax = esi;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008A6EF0 branches=0 indirect=1 residual=0 args=3
uint32_t hash_table_rehash_release(uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, eax, 0x8a7005, ecx, eax, edx, 0x8a6fad, 0x8a6f92, edx, 1, eax, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
}
