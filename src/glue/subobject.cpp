// ---------------------------------------------------------------------------
// subobject.cpp - reconstructed glue sources, group "subobject" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/subobject.h"
namespace mkdx {
    namespace glue {
// 0x007D49A0 - subobject_backptr_134_set_007D49A0
// symbol-map: likely
// Stores edi into +0x134 of every entry of the pointer list at this+4 (count +0x118) and of two
//   chained sub-objects at +0x58/+0x5C.
// @lift 007D49A0
// @branches 11
// @indirect 0
uint32_t subobject_backptr_134_set_007D49A0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)in_edi;
    if ((int32_t)field<uint32_t>(in_esi, 0x118) > 0) {
        do {
            if (gmem<uint32_t>(edx_unk) != 0) {
                if (gmem<uint32_t>(eax_unk) == 0) goto L_007D49C2;
                field<uint32_t>(eax_unk, 0x134) = edi_unk;
            }
        } while ((int32_t)(ecx_unk + 1) < (int32_t)field<uint32_t>(in_esi, 0x118));
    }
    if (field<uint32_t>(in_esi, 0x58) != 0) {
        if (gmem<uint32_t>(field<uint32_t>(in_esi, 0x58) + field<uint32_t>(field<uint32_t>(in_esi, 0x58), 0x8a4) * 4 + 0x894) == 0) goto L_007D4A07;
        if (gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0x58) + field<uint32_t>(field<uint32_t>(in_esi, 0x58), 0x8a4) * 4 + 0x894) + 0x108) == 0) goto L_007D4A07;
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0x58) + field<uint32_t>(field<uint32_t>(in_esi, 0x58), 0x8a4) * 4 + 0x894) + 0x108)) == 0) goto L_007D4A07;
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_esi, 0x58) + field<uint32_t>(field<uint32_t>(in_esi, 0x58), 0x8a4) * 4 + 0x894) + 0x108)) + 0x134) = edi_unk;
    }
    if (field<uint32_t>(in_esi, 0x5c) != 0) {
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x5c), 0x108) == 0) goto L_007D4A24;
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x5c), 0x108) == 0) goto L_007D4A24;
        field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x5c), 0x108), 0x134) = edi_unk;
    }
    return guest_undefined();
    L_007D49C2:;
    L_007D4A07:;
    L_007D4A24:;
}
    }
}
