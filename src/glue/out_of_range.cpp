// ---------------------------------------------------------------------------
// out_of_range.cpp - reconstructed glue sources, group "out_of_range" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/out_of_range.h"
namespace mkdx {
    namespace glue {
// 0x008B2C13 - out_of_range__vtable_init_008B2C13
// symbol-map: class out_of_range, confirmed, cdecl
// installs the out_of_range vtable 0x944654 (constructor/destructor)
// @lift 008B2C13
// @branches 0
// @indirect 0
// @calls 008C690E, 008C6E44
uint32_t sub_008B2C13(uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10;
    (void)in_edi;
    (void)a2;
    a0 = a0;
    sub_008C690E(frame - 12, frame + 8);
    v_m10 = 0x944654;
    sub_008C6E44(frame - 12, 0xA31324);
    return guest_undefined();
}
// 0x008B2C43 - out_of_range__vtable_init_008B2C43
// symbol-map: class out_of_range, confirmed, thiscall, 4 args
// installs the out_of_range vtable 0x944654 (constructor/destructor)
// @lift 008B2C43
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C68B0
uint32_t sub_008B2C43(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    (void)in_edi;
    sub_008C68B0(self, a0, in_esi, a3);
    gmem<uint32_t>(self) = 0x944654;
    return self;
}
// 0x008B3B4B - out_of_range__vtable_init_008B3B4B
// symbol-map: class out_of_range, confirmed, cdecl
// installs the out_of_range vtable 0x944654 (constructor/destructor)
// @lift 008B3B4B
// @branches 1
// @indirect 0
// @calls 008C6F96, 008C690E, 008C6E44
uint32_t sub_008B3B4B(uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r10;
    uint32_t v_mC = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m18;
    (void)in_edi;
    (void)a1;
    r10 = sub_008C6F96(frame - 8);
    if (r10 != 0) {
        v_m8 = 0x9448CC;
        sub_008C690E(frame - 0x14, frame - 4);
        v_m18 = 0x944654;
        sub_008C6E44(frame - 0x14, 0xA31324);
    }
    return v_mC;
}
    }
}
