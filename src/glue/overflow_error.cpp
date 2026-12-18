// ---------------------------------------------------------------------------
// overflow_error.cpp - reconstructed glue sources, group "overflow_error" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/overflow_error.h"
namespace mkdx {
    namespace glue {
// 0x008B2C60 - overflow_error__vtable_init_008B2C60
// symbol-map: class overflow_error, confirmed, cdecl
// installs the overflow_error vtable 0x94466c (constructor/destructor)
// @lift 008B2C60
// @branches 0
// @indirect 0
// @calls 008C690E, 008C6E44
uint32_t sub_008B2C60(uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10;
    (void)in_edi;
    (void)a2;
    a0 = a0;
    sub_008C690E(frame - 12, frame + 8);
    v_m10 = 0x94466C;
    sub_008C6E44(frame - 12, 0xA31360);
    return guest_undefined();
}
// 0x008B2CFE - overflow_error__vtable_init_008B2CFE
// symbol-map: class overflow_error, confirmed, thiscall, 4 args
// installs the overflow_error vtable 0x94466c (constructor/destructor)
// @lift 008B2CFE
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C68B0
uint32_t sub_008B2CFE(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    (void)in_edi;
    sub_008C68B0(self, a0, in_esi, a3);
    gmem<uint32_t>(self) = 0x94466C;
    return self;
}
    }
}
