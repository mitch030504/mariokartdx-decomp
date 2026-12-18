// ---------------------------------------------------------------------------
// record18.cpp - reconstructed glue sources, group "record18" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record18.h"
namespace mkdx {
    namespace glue {
// 0x00713230 - record18_copy_00713230
// symbol-map: likely
// copies one 0x18-byte record (6 dwords)
// @lift 00713230
// @this ecx
// @branches 2
// @indirect 0
// @calls 004047D0
uint32_t record18_copy_00713230(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (in_eax != a0) {
        do {
            gmem<uint32_t>(edi_unk) = field<uint32_t>(esi_unk, 0xfffffff0);
            field<uint32_t>(edi_unk, 0x4) = field<uint32_t>(esi_unk, 0xfffffff4);
            field<uint32_t>(edi_unk, 0x8) = field<uint32_t>(esi_unk, 0xfffffff8);
            field<uint32_t>(edi_unk, 0xc) = field<uint32_t>(esi_unk, 0xfffffffc);
            field<uint32_t>(edi_unk, 0x10) = gmem<uint32_t>(esi_unk);
            field<uint32_t>(edi_unk, 0x14) = field<uint32_t>(esi_unk, 0x4);
            sub_004047D0(edi_unk + 0x18, esi_unk + 8, 0, 0xFFFFFFFF);
            sub_004047D0(edi_unk + 0x34, esi_unk + 0x24, 0, 0xFFFFFFFF);
        } while (esi_unk + 0x50 - 0x10 != a0);
    }
    return edi_unk;
}
// 0x00713310 - record18_copy_00713310
// symbol-map: likely
// copies one 0x18-byte record with exception helpers
// @lift 00713310
// @this ecx
// @branches 0
// @indirect 0
// @calls 004047D0
uint32_t record18_copy_00713310(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = gmem<uint32_t>(self);
    field<uint32_t>(a0, 0x4) = field<uint32_t>(self, 0x4);
    field<uint32_t>(a0, 0x8) = field<uint32_t>(self, 0x8);
    field<uint32_t>(a0, 0xc) = field<uint32_t>(self, 0xc);
    field<uint32_t>(a0, 0x10) = field<uint32_t>(self, 0x10);
    field<uint32_t>(a0, 0x14) = field<uint32_t>(self, 0x14);
    gmem<uint32_t>(a0 + 0x18 + 0x14) = 15;
    gmem<uint32_t>(a0 + 0x18 + 0x10) = 0;
    field<uint8_t>(a0, 0x18) = 0;
    sub_004047D0(a0 + 0x18, self + 0x18, 0, 0xFFFFFFFF, g_00A57ABC ^ frame, in_edi, in_esi, g_exceptionList, 0x8F99EB, 0xFFFFFFFF, a2);
    v_m8 = 0;
    gmem<uint32_t>(a0 + 0x34 + 0x14) = 15;
    gmem<uint32_t>(a0 + 0x34 + 0x10) = 0;
    field<uint8_t>(a0, 0x34) = 0;
    sub_004047D0(a0 + 0x34, self + 0x34, 0, 0xFFFFFFFF);
    g_exceptionList = v_m10;
    return a0;
}
    }
}
