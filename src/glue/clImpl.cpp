// ---------------------------------------------------------------------------
// clImpl.cpp - reconstructed glue sources, group "clImpl" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clImpl.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00606680 - clImpl__helper_00606680
// symbol-map: class clImpl, likely, thiscall
// helper used only by clImpl methods (1/1 named callers)
// @lift 00606680
// @branches 0
// @indirect 0
uint32_t sub_00606680(uint32_t in_eax, uint32_t a0, uint32_t a1)
{
    (void)a0;
    (void)a1;
    field<uint32_t>(in_eax, 0x30) = 5;
    gmem<uint32_t>(in_eax) = 0;
    field<uint32_t>(in_eax, 0x4) = 0;
    field<uint32_t>(in_eax, 0xc) = 0;
    field<uint32_t>(in_eax, 0x10) = 0;
    field<uint32_t>(in_eax, 0x14) = 0;
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x1c) = 0;
    field<uint32_t>(in_eax, 0x20) = 0;
    field<uint32_t>(in_eax, 0x24) = 0;
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0x34) = 0;
    field<uint32_t>(in_eax, 0x38) = 0;
    field<uint32_t>(in_eax, 0x3c) = 0;
    field<uint32_t>(in_eax, 0x40) = 0;
    field<uint32_t>(in_eax, 0x44) = 0;
    field<uint8_t>(in_eax, 0x4c) = 0;
    field<uint32_t>(in_eax, 0x50) = 0;
    field<uint32_t>(in_eax, 0x54) = 0;
    field<uint32_t>(in_eax, 0x8) = 1;
    field<uint8_t>(in_eax, 0x67) = 1;
    field<uint32_t>(in_eax, 0x68) = 0;
    field<uint32_t>(in_eax, 0x6c) = 0;
    field<uint32_t>(in_eax, 0x70) = 0;
    field<uint32_t>(in_eax, 0x8c) = 0;
    field<uint32_t>(in_eax, 0x90) = 0;
    field<uint32_t>(in_eax, 0x94) = 0;
    field<uint32_t>(in_eax, 0xb0) = 0;
    field<uint32_t>(in_eax, 0xb4) = 0;
    field<uint32_t>(in_eax, 0xb8) = 0;
    field<uint32_t>(in_eax, 0xd4) = 0;
    field<uint32_t>(in_eax, 0xd8) = 0;
    field<uint32_t>(in_eax, 0xdc) = 0;
    field<uint8_t>(in_eax, 0xf7) = 0;
    field<uint32_t>(in_eax, 0x74) = 4;
    field<uint32_t>(in_eax, 0x98) = 4;
    field<uint32_t>(in_eax, 0x78) = 0;
    field<uint32_t>(in_eax, 0x80) = 0x38;
    field<uint32_t>(in_eax, 0x84) = 0x29;
    field<uint32_t>(in_eax, 0xa4) = 0x38;
    field<uint32_t>(in_eax, 0xa8) = 0x29;
    field<uint32_t>(in_eax, 0xc8) = 0x38;
    field<uint32_t>(in_eax, 0xcc) = 0x29;
    field<uint32_t>(in_eax, 0xec) = 0x38;
    field<uint32_t>(in_eax, 0xf0) = 0x29;
    field<uint32_t>(in_eax, 0x7c) = 0x12;
    field<uint32_t>(in_eax, 0x88) = 0x10101;
    field<uint32_t>(in_eax, 0x9c) = 0;
    field<uint32_t>(in_eax, 0xc0) = 0;
    field<uint32_t>(in_eax, 0xe4) = 0;
    field<uint32_t>(in_eax, 0xa0) = 0x12;
    field<uint32_t>(in_eax, 0xac) = 0x10101;
    field<uint32_t>(in_eax, 0xbc) = 4;
    field<uint32_t>(in_eax, 0xc4) = 0x12;
    field<uint32_t>(in_eax, 0xd0) = 0x10101;
    field<uint32_t>(in_eax, 0xe0) = 4;
    field<uint16_t>(in_eax, 0xf5) = 0x101;
    field<uint8_t>(in_eax, 0xf4) = 1;
    field<uint32_t>(in_eax, 0xe8) = 0x12;
    field<uint32_t>(in_eax, 0x5c) = 0x38;
    field<uint8_t>(in_eax, 0x4f) = 0x29;
    field<uint32_t>(in_eax, 0x60) = 0x29;
    field<uint16_t>(in_eax, 0x4d) = 0x3812;
    field<uint32_t>(in_eax, 0x58) = 0x12;
    field<uint16_t>(in_eax, 0x65) = 0x101;
    field<uint8_t>(in_eax, 0x64) = 1;
    return in_eax;
}
// 0x0061B210 - clImpl__vtable_init_0061B210
// symbol-map: class clImpl, confirmed, cdecl
// installs the clImpl vtable 0x9bc514 (constructor/destructor)
// @lift 0061B210
// @branches 0
// @indirect 0
// @calls 00606680, 006068A0
uint32_t sub_0061B210(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    gmem<uint32_t>(in_edi) = 0x9BC514;
    field<uint32_t>(in_edi, 0x4) = 0;
    sub_00606680(guest_undefined(), in_esi, in_ebx);
    field<uint32_t>(in_edi, 0x8) = 0x59414C50;
    gmem<uint32_t>(in_edi + 8 + 4) = 0x4F4D4544;
    sub_006068A0();
    field<uint32_t>(in_edi, 0x198) = 0;
    field<uint32_t>(in_edi, 0x19c) = 0;
    field<uint32_t>(in_edi, 0x1a0) = 0;
    field<uint32_t>(in_edi, 0x1a8) = 0;
    field<uint32_t>(in_edi, 0x1ac) = 0;
    field<uint32_t>(in_edi, 0x1b0) = 0;
    field<uint16_t>(in_edi, 0x1b8) = 0;
    field<uint32_t>(in_edi, 0x1b4) = 0x5B8D7F;
    return in_edi;
}
// 0x0061B280 - clImpl__vtable_init_0061B280
// symbol-map: class clImpl, confirmed, thiscall
// installs the clImpl vtable 0x9bc514 (constructor/destructor)
// @lift 0061B280
// @this ecx
// @branches 2
// @indirect 2
// @calls 0061B630
uint32_t sub_0061B280(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t15;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x9BC514;
    v_m8 = 0;
    sub_0061B630(self, self, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x8F405E, 0xFFFFFFFF, a1);
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(self, 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    if (field<uint32_t>(self, 0x198) != 0) {
        t15 = field<uint32_t>(self, 0x198);
        --g_00EAF02C;
        free(t15);
    }
    field<uint32_t>(self, 0x198) = 0;
    field<uint32_t>(self, 0x19c) = 0;
    field<uint32_t>(self, 0x1a0) = 0;
    g_exceptionList = v_m10;
    return guest_undefined();
}
// 0x006B4030 - clImpl__vtable_init_006B4030
// symbol-map: class clImpl, confirmed, thiscall, 4 args
// installs the clImpl vtable 0x9daae0 (constructor/destructor)
// @lift 006B4030
// @this ecx
// @branches 3
// @indirect 3
uint32_t sub_006B4030(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9DAAE0;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    if (field<uint32_t>(self, 0x8) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x4), 1);
        field<uint32_t>(self, 0x8) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006B43E0 - clImpl__vtable_init_006B43E0
// symbol-map: class clImpl, confirmed, thiscall, 4 args
// installs the clImpl vtable 0x9daaf0 (constructor/destructor)
// @lift 006B43E0
// @this ecx
// @branches 2
// @indirect 2
uint32_t sub_006B43E0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9DAAF0;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006B4780 - clImpl__vtable_init_006B4780
// symbol-map: class clImpl, confirmed, thiscall, 4 args
// installs the clImpl vtable 0x9dab00 (constructor/destructor)
// @lift 006B4780
// @this ecx
// @branches 2
// @indirect 2
uint32_t sub_006B4780(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9DAB00;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(self, 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
