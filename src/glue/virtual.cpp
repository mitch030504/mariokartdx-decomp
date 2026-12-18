// ---------------------------------------------------------------------------
// virtual.cpp - reconstructed glue sources, group "virtual" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/virtual.h"
namespace mkdx {
    namespace glue {
// 0x008A8F70 - virtual_object_destroy
// symbol-map: likely
// destroys an object with virtual members and strings (virtual calls plus 008A95A0)
// @lift 008A8F70
// @this ecx
// @branches 8
// @indirect 6
// @calls 008A95A0, 005F4BA0
uint32_t virtual_object_destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t36;
    uint32_t t35;
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r43;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    t35 = field<uint32_t>(a0, 0x4);
    t36 = gmem<uint32_t>(a0);
    v_m8 = field<uint32_t>(a0, 0x4);
    if (t36 != t35) {
        do {
            if (field<uint32_t>(field<uint32_t>(ebx_unk, 0x38), 0x4) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 8), eax_unk);
                field<uint32_t>(esi_unk, 0x4) = 0;
            }
            if (field<uint32_t>(esi_unk, 0x8) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(esi_unk, 0x8), 0x8), field<uint32_t>(esi_unk, 0x8));
                field<uint32_t>(esi_unk, 0x8) = 0;
            }
            if (field<uint32_t>(esi_unk, 0xc) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(esi_unk, 0xc), 0x8), field<uint32_t>(esi_unk, 0xc));
                field<uint32_t>(esi_unk, 0xc) = 0;
            }
            if (field<uint32_t>(esi_unk, 0x10) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(esi_unk, 0x10), 0x8), field<uint32_t>(esi_unk, 0x10));
                field<uint32_t>(esi_unk, 0x10) = 0;
            }
            if (field<uint32_t>(esi_unk, 0x14) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(esi_unk, 0x14), 0x8), field<uint32_t>(esi_unk, 0x14));
                field<uint32_t>(esi_unk, 0x14) = 0;
            }
            field<uint32_t>(esi_unk, 0x20) = 0;
            field<uint32_t>(esi_unk, 0x24) = 0;
            invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC3380) + 8), field<uint32_t>(ebx_unk, 0x38));
        } while (ebx_unk + 0x144 != field<uint32_t>(ebp_unk, 0xfffffffc));
    }
    if (gmem<uint32_t>(ecx_unk) != field<uint32_t>(ecx_unk, 0x4)) {
        r43 = sub_008A95A0(gmem<uint32_t>(ecx_unk), field<uint32_t>(ecx_unk, 0x4), field<uint32_t>(ebp_unk, 0x8));
        sub_005F4BA0(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4), field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4), field<uint32_t>(ebp_unk, 0x8));
        field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4) = r43;
    }
    return guest_undefined();
}
    }
}
