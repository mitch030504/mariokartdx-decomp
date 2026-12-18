// ---------------------------------------------------------------------------
// record20.cpp - reconstructed glue sources, group "record20" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record20.h"
namespace mkdx {
    namespace glue {
// 0x00712670 - record20_copy_00712670
// symbol-map: likely
// copies one 0x20-byte record (8 dwords)
// @lift 00712670
// @this ecx
// @branches 0
// @indirect 0
// @calls 004047D0
uint32_t record20_copy_00712670(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t15;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = gmem<uint32_t>(self);
    field<uint32_t>(a0, 0x4) = field<uint32_t>(self, 0x4);
    field<uint32_t>(a0, 0x8) = field<uint32_t>(self, 0x8);
    field<uint32_t>(a0, 0xc) = field<uint32_t>(self, 0xc);
    t15 = field<uint32_t>(self, 0x10);
    field<uint32_t>(a0, 0x10) = field<uint32_t>(self, 0x10);
    field<uint32_t>(a0, 0x14) = field<uint32_t>(self, 0x14);
    field<uint32_t>(a0, 0x18) = field<uint32_t>(self, 0x18);
    field<uint8_t>(a0, 0x1c) = (uint8_t)(t15 & 0xFFFFFF00 | field<uint8_t>(self, 0x1c) & 0xFF);
    gmem<uint32_t>(a0 + 0x20 + 0x14) = 15;
    gmem<uint32_t>(a0 + 0x20 + 0x10) = 0;
    field<uint8_t>(a0, 0x20) = 0;
    sub_004047D0(a0 + 0x20, self + 0x20, 0, 0xFFFFFFFF, g_00A57ABC ^ frame, in_edi, in_esi, g_exceptionList, 0x8F9A1B, 0xFFFFFFFF, a2);
    v_m8 = 0;
    gmem<uint32_t>(a0 + 0x3C + 0x14) = 15;
    gmem<uint32_t>(a0 + 0x3C + 0x10) = 0;
    field<uint8_t>(a0, 0x3c) = 0;
    sub_004047D0(a0 + 0x3C, self + 0x3C, 0, 0xFFFFFFFF);
    g_exceptionList = v_m10;
    return a0;
}
    }
}
