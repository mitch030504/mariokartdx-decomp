// ---------------------------------------------------------------------------
// format.cpp - reconstructed glue sources, group "format" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/format.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00830E00 - format_wide_string
// symbol-map: likely
// formats a wide string with _vsnwprintf into a 0x800-byte stack buffer and passes it to
//   0x868E10
// @lift 00830E00
// @branches 1
// @indirect 1
// @calls 008C6AED, 00868E10, 008C68A1
uint32_t format_wide_string(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    if ((g_00EC3858 & 1) == 0) {
        g_00EC3858 |= 1;
        g_00EC3860 = 0;
        sub_008C6AED(0x942600);
    }
    r14 = _vsnwprintf(ebp_unk - 0x804, 0x3FF, edi_unk, a1);
    gmem<uint16_t>(ebp_unk + r14 * 2 - 0x804) = 0;
    sub_00868E10(0, field<uint32_t>(ebp_unk, 0x8), ebp_unk - 0x804, r14);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
}
    }
}
