// ---------------------------------------------------------------------------
// msg_japanese.cpp - reconstructed glue sources, group "msg_japanese" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_japanese.h"
namespace mkdx {
    namespace glue {
// 0x006A0BE0 - msg_japanese__helper_006A0BE0
// symbol-map: likely
// Japanese message helper over fields +0xFFFFFFDC..+0xE4.
// @lift 006A0BE0
// @branches 2
// @indirect 0
uint32_t sub_006A0BE0(uint32_t in_eax)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)in_eax;
    do {
        if (eax_unk - 0x24 != 0) {
            field<uint32_t>(eax_unk, 0xfffffffc) = 0;
            gmem<uint32_t>(eax_unk) = 0;
            field<uint32_t>(eax_unk, 0x4) = 0xFFFFFFFF;
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint8_t>(eax_unk, 0xc) = 0x100000001;
            field<uint32_t>(eax_unk, 0xffffffdc) = 0;
            field<uint32_t>(eax_unk, 0xffffffe0) = 0;
            field<uint32_t>(eax_unk, 0xffffffe4) = 0;
            field<uint32_t>(eax_unk, 0xffffffe8) = 0;
            field<uint32_t>(eax_unk, 0xffffffec) = 0;
            field<uint32_t>(eax_unk, 0xfffffff0) = 0;
            field<uint32_t>(eax_unk, 0xfffffff4) = 0;
            field<uint32_t>(eax_unk, 0xfffffff8) = 0;
        }
    } while (esi_unk != 0x100000001);
    return guest_undefined();
}
    }
}
