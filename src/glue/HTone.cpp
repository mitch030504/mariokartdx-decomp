// ---------------------------------------------------------------------------
// HTone.cpp - reconstructed glue sources, group "HTone" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/HTone.h"
namespace mkdx {
    namespace glue {
// 0x00783540 - HTone__vtable_init_00783540
// symbol-map: class HTone, confirmed, stdcall, 4 args
// installs the HTone vtable 0x9b3708 (constructor/destructor)
// @lift 00783540
// @branches 1
// @indirect 0
// @calls 00796BE0, 0060D960, 0060D900, 00433E10
uint32_t sub_00783540(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)a3;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0;
    field<uint32_t>(a0, 0x4) = 0;
    v_m8 = 0;
    field<uint32_t>(a0, 0x8) = 0;
    field<uint32_t>(a0, 0xc) = 0;
    v_m8 = 1;
    field<uint32_t>(a0, 0x10) = 0;
    field<uint32_t>(a0, 0x14) = 0;
    v_m8 = 2;
    field<uint32_t>(a0, 0x18) = 0;
    field<uint32_t>(a0, 0x1c) = 0;
    v_m8 = 3;
    field<uint32_t>(a0, 0x20) = 0;
    field<uint32_t>(a0, 0x24) = 0;
    v_m8 = 4;
    _fp0 = g_0098CF10;
    field<uint32_t>(a0, 0x40) = f2u(_fp0);
    field<uint32_t>(a0, 0x28) = 0;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint16_t>(a0, 0x30) = 0;
    field<uint32_t>(a0, 0x34) = 0;
    field<uint32_t>(a0, 0x38) = 0;
    field<uint8_t>(a0, 0x3c) = 0;
    field<uint32_t>(a0, 0x44) = 0x28;
    field<uint32_t>(a0, 0xe8) = 0x86;
    field<uint32_t>(a0, 0x108) = 0;
    field<uint32_t>(a0, 0x10c) = 0;
    field<uint32_t>(a0, 0xec) = 0;
    field<uint32_t>(a0, 0xf0) = 0;
    field<uint32_t>(a0, 0xf4) = 0;
    field<uint8_t>(a0, 0xfc) = 0;
    field<uint32_t>(a0, 0x100) = 0;
    field<uint32_t>(a0, 0x104) = 0;
    field<uint32_t>(a0, 0x114) = 0;
    field<uint32_t>(a0, 0x130) = 0;
    field<uint32_t>(a0, 0x134) = 0;
    field<uint32_t>(a0, 0x118) = 0;
    field<uint32_t>(a0, 0x11c) = 0;
    field<uint32_t>(a0, 0x120) = 0;
    field<uint32_t>(a0, 0x124) = 0;
    field<uint32_t>(a0, 0x128) = 0;
    field<uint32_t>(a0, 0x12c) = 0;
    v_m8 = 5;
    field<uint32_t>(a0, 0x140) = 0;
    field<uint32_t>(a0, 0x144) = 0;
    field<uint32_t>(a0, 0x148) = 0x876500;
    field<uint8_t>(a0, 0x14c) = 0;
    field<uint32_t>(a0, 0x13c) = 0x9B3708;
    v_m8 = 6;
    _fp1 = g_00990428;
    field<uint32_t>(a0, 0x154) = f2u(_fp1);
    _fp2 = 0.0;
    field<uint16_t>(a0, 0x150) = 0;
    field<uint32_t>(a0, 0x15c) = f2u(_fp2);
    sub_00796BE0(g_00EC3758, frame - 0x14, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 7;
    sub_0060D960();
    v_m8 = 6;
    sub_0060D900(frame - 0x14);
    sub_00433E10(0x9A45F0);
    if (field<uint32_t>(a0, 0x130) == 0) goto L_007836BC;
    L_007836BC:;
    field<uint32_t>(a0, 0x138) = eax_unk;
    v_m8 = 0xFFFFFFFF;
    g_exceptionList = v_m10;
    return a0;
}
    }
}
