// ---------------------------------------------------------------------------
// view.cpp - reconstructed runtime sources, group "view" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/view.h"
namespace mkdx {
    namespace ui {
// 0x00868F50 - view_transform_init_00868F50
// @lift 00868F50
// @branches 0
// @indirect 0
// @calls 00849AB0, 004141B0, 00414260, 00869910
uint32_t view_transform_init_00868F50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)a3;
    g_exceptionList = frame - 12;
    field<uint32_t>(a0, 0xc) = _fp0;
    field<uint32_t>(a0, 0x8) = _fp0;
    field<uint32_t>(a0, 0x4) = _fp0;
    field<uint32_t>(a0, 0x18) = _fp0;
    field<uint32_t>(a0, 0x14) = _fp0;
    field<uint32_t>(a0, 0x10) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x8) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0xC) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x10) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x14) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x18) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x1C) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x20) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x24) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x28) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x2C) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x30) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x34) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x40) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x3C) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x38) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x4C) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x48) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x44) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x70) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x74) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x78) = _fp0;
    gmem<uint32_t>(a0 + 0x20 + 0x7C) = _fp0;
    sub_00849AB0(g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    field<uint32_t>(a0, 0xb0) = 0;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint32_t>(a0, 0xb8) = 0;
    v_m8 = 0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint32_t>(a0, 0xc4) = 0;
    gmem<uint32_t>(a0 + 0xC4 + 0x4) = 0;
    gmem<uint32_t>(a0 + 0xC4 + 0x8) = 0;
    sub_004141B0();
    v_m8 = 1;
    field<uint32_t>(a0, 0xd4) = 0;
    gmem<uint32_t>(a0 + 0xD4 + 0x4) = 0;
    gmem<uint32_t>(a0 + 0xD4 + 0x8) = 0;
    sub_00414260();
    field<uint32_t>(a0, 0xe4) = 0;
    field<uint32_t>(a0, 0xe8) = 0;
    field<uint32_t>(a0, 0xec) = 0;
    field<uint32_t>(a0, 0xf0) = 0;
    v_m8 = 3;
    field<uint32_t>(a0, 0xf8) = 0;
    field<uint16_t>(a0, 0xfc) = 0;
    field<uint32_t>(a0, 0x100) = 0;
    field<uint32_t>(a0, 0x104) = 0;
    field<uint32_t>(a0, 0x108) = 0;
    v_m14 = 0;
    sub_00869910(frame - 0x10, frame - 0x10);
    field<uint32_t>(a0, 0x110) = 0;
    field<uint32_t>(a0, 0x114) = 0;
    field<uint32_t>(a0, 0x118) = 0;
    g_exceptionList = v_m10;
    return a0;
}
    }
}
