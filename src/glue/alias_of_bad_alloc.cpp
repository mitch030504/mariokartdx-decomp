// ---------------------------------------------------------------------------
// alias_of_bad_alloc.cpp - reconstructed glue sources, group "alias_of_bad_alloc" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_bad_alloc.h"
namespace mkdx {
    namespace glue {
// 0x00886490 - alias_of_bad_alloc__vtable_init_008905C0_00886490
// symbol-map: confirmed, stdcall, 8 args
// single-call wrapper around bad_alloc__vtable_init_008905C0
// @lift 00886490
// @branches 1
// @indirect 0
// @calls 008905C0
uint32_t sub_00886490(uint32_t in_eax, uint32_t d0, uint32_t a4, uint32_t a0, uint32_t a1)
{
    (void)a4;
    if (field<uint32_t>(in_eax, 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(in_eax, 0xd4), a0, a1, d0);
    }
    return guest_undefined();
}
// 0x0088CA00 - alias_of_bad_alloc__vtable_init_004291B0_0088CA00
// symbol-map: confirmed, cdecl
// single-call wrapper around bad_alloc__vtable_init_004291B0
// @lift 0088CA00
// @branches 1
// @indirect 0
// @calls 004291B0
uint32_t sub_0088CA00(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r22;
    uint32_t ecx_unk = guest_undefined();
    r22 = sub_004291B0();
    gmem<uint32_t>(r22) = field<uint32_t>(in_esi, 0x4);
    field<uint32_t>(r22, 0x4) = field<uint32_t>(in_esi, 0x4);
    field<uint32_t>(r22, 0x8) = field<uint32_t>(in_esi, 0x4);
    field<uint16_t>(r22, 0x18) = 0;
    if (r22 + 12 != 0) {
        gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(in_edi);
        field<uint32_t>(ecx_unk, 0x4) = field<uint32_t>(in_edi, 0x4);
        field<uint32_t>(ecx_unk, 0x8) = field<uint32_t>(in_edi, 0x8);
    }
    return guest_undefined();
}
// 0x0088FB10 - alias_of_bad_alloc__vtable_init_004291B0_0088FB10
// symbol-map: confirmed, cdecl
// single-call wrapper around bad_alloc__vtable_init_004291B0
// @lift 0088FB10
// @branches 2
// @indirect 0
// @calls 004291B0
uint32_t sub_0088FB10(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r22;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t28;
    uint32_t edx_unk = guest_undefined();
    r22 = sub_004291B0();
    gmem<uint32_t>(r22) = field<uint32_t>(in_esi, 0x4);
    field<uint32_t>(r22, 0x4) = field<uint32_t>(in_esi, 0x4);
    field<uint32_t>(r22, 0x8) = field<uint32_t>(in_esi, 0x4);
    field<uint16_t>(r22, 0x18) = 0;
    if (r22 + 12 != 0) {
        gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(in_edi);
        field<uint32_t>(ecx_unk, 0x4) = field<uint32_t>(in_edi, 0x4);
        t28 = field<uint32_t>(in_edi, 0x8);
        field<uint32_t>(ecx_unk, 0x8) = field<uint32_t>(in_edi, 0x8);
        if (t28 == 0) goto L_0088FB4E;
        ++gmem<uint32_t>(edx_unk);
    }
    return guest_undefined();
    L_0088FB4E:;
}
    }
}
