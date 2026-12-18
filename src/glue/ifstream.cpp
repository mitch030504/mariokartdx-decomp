// ---------------------------------------------------------------------------
// ifstream.cpp - reconstructed glue sources, group "ifstream" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ifstream.h"
namespace mkdx {
    namespace glue {
// 0x00834A30 - ifstream_open
// symbol-map: likely
// opens a file stream: constructs the filebuf, calls _Fiopen and runs the failure path
// @lift 00834A30
// @branches 6
// @indirect 1
// @calls 004295A0, 00834B1D, 004BDB60, 00834B1A
uint32_t ifstream_open(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t38;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t42;
    uint32_t eax_unk = guest_undefined();
    uint32_t t44;
    uint32_t r47;
    uint32_t t46;
    uint32_t edx_clobber = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m20;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m14 = frame - 52;
    t38 = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 4) + a0 * 1 + 0x38);
    v_m18 = 0;
    v_m20 = a0;
    if (t38 != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 4));
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 4) + a0 * 1 + 12) == 0) {
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 4) + a0 * 1 + 0x3C) == 0) goto L_00834A97;
        sub_004295A0(gmem<uint32_t>(a0));
    }
    t42 = ecx_unk & 0xFFFFFF00 | gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 4) + a0 * 1 + 12) == 0 & 0xFF;
    field<uint8_t>(ebp_unk, 0xffffffe8) = (uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 4) + a0 * 1 + 12) == 0 & 0xFF);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
    if ((uint8_t)t42 == 0) {
    return sub_00834B1D();
    }
    t44 = field<uint32_t>(ebp_unk, 0xc);
    t46 = field<uint32_t>(ebp_unk, 0x10);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    r47 = sub_004BDB60(gmem<uint32_t>(eax_unk + a0 * 1 + 0x38), t44, field<uint32_t>(ebp_unk, 0x10), field<uint32_t>(ebp_unk, 0x14));
    if (r47 == t46) {
        if (edx_clobber == ebx_unk) goto L_00834AE0;
    }
    field<uint32_t>(ebp_unk, 0xffffffec) = 4;
    L_00834AE0:;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
    return sub_00834B1A();
    L_00834A97:;
}
    }
}
