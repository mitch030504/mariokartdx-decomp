// ---------------------------------------------------------------------------
// clDSMovie.cpp - reconstructed runtime sources, group "clDSMovie" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clDSMovie.h"
namespace mkdx {
    namespace ui {
// 0x00856FC0 - clDSMovie__vtable_init_00856FC0
// @lift 00856FC0
// @branches 0
// @indirect 0
uint32_t sub_00856FC0(uint32_t in_esi)
{
    uint32_t r2;
    in_esi = 0xA11928;
    field<uint32_t>(in_esi, 0x8) = 0;
    field<uint32_t>(in_esi, 0xc) = 0;
    field<uint32_t>(in_esi, 0x10) = 0;
    field<uint32_t>(in_esi, 0x14) = 0;
    field<uint32_t>(in_esi, 0x18) = 0;
    field<uint32_t>(in_esi, 0x1c) = 0;
    field<uint32_t>(in_esi, 0x20) = 0;
    field<uint32_t>(in_esi, 0x24) = 0;
    field<uint32_t>(in_esi, 0x28) = 0;
    field<uint32_t>(in_esi, 0x2c) = 0;
    field<uint32_t>(in_esi, 0x30) = 0;
    field<uint32_t>(in_esi, 0x34) = 0;
    r2 = CoInitialize(0);
    field<uint32_t>(in_esi, 0x4) = r2;
    return in_esi;
}
// 0x00857030 - clDSMovie__helper_00857030
// @lift 00857030
// @branches 10
// @indirect 0
uint32_t sub_00857030(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t39;
    uint32_t eax_unk = guest_undefined();
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x14) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0x24);
        invoke(_ct, field<uint32_t>(in_esi, 0x14));
        Sleep(0);
    }
    t39 = field<uint32_t>(in_esi, 0x18);
    field<uint32_t>(in_esi, 0x8) = 0;
    if (t39 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x8);
        invoke(_ct, eax_unk);
        field<uint32_t>(in_esi, 0x18) = 0;
    }
    if (field<uint32_t>(in_esi, 0x14) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x14));
        field<uint32_t>(in_esi, 0x14) = 0;
    }
    if (field<uint32_t>(in_esi, 0x1c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1c), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x1c));
        field<uint32_t>(in_esi, 0x1c) = 0;
    }
    if (field<uint32_t>(in_esi, 0x20) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x20), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x20));
        field<uint32_t>(in_esi, 0x20) = 0;
    }
    if (field<uint32_t>(in_esi, 0x30) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x30), 0xc), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x30) + 12);
        field<uint32_t>(in_esi, 0x30) = 0;
    }
    if (field<uint32_t>(in_esi, 0x10) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x10), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x10));
        field<uint32_t>(in_esi, 0x10) = 0;
    }
    if (field<uint32_t>(in_esi, 0x24) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x24), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0x24));
        field<uint32_t>(in_esi, 0x24) = 0;
    }
    if (field<uint32_t>(in_esi, 0xc) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x8);
        invoke(_ct, field<uint32_t>(in_esi, 0xc));
        field<uint32_t>(in_esi, 0xc) = 0;
    }
    if (field<uint32_t>(in_esi, 0x34) != 0) {
        _ct = field<uint32_t>(in_esi, 0x34);
        invoke(_ct, 1);
        field<uint32_t>(in_esi, 0x34) = 0;
    }
    return 0;
}
// 0x00857100 - clDSMovie__vtable_init_00857100
// @lift 00857100
// @branches 4
// @indirect 0
// @calls 00857030
uint32_t sub_00857100()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    ecx_unk = 0xA11928;
    if (field<uint32_t>(ecx_unk, 0x14) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0x14), 0x24);
        invoke(_ct, field<uint32_t>(ecx_unk, 0x14));
        Sleep(0);
        field<uint32_t>(ecx_unk, 0x8) = 1;
        sub_00857030(guest_undefined(), guest_undefined());
    }
    sub_00857030(guest_undefined(), guest_undefined());
    if (field<uint32_t>(ecx_unk, 0x2c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0x2c), 0x8);
        invoke(_ct, field<uint32_t>(ecx_unk, 0x2c));
        field<uint32_t>(ecx_unk, 0x2c) = 0;
    }
    if (field<uint32_t>(ecx_unk, 0x28) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0x28), 0x8);
        invoke(_ct, field<uint32_t>(ecx_unk, 0x28));
        field<uint32_t>(ecx_unk, 0x28) = 0;
    }
    if ((int32_t)field<uint32_t>(ecx_unk, 0x4) >= 0) {
    return CoUninitialize();
    }
    return 0;
}
    }
}
