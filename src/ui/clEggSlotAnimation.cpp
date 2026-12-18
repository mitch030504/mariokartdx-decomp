// ---------------------------------------------------------------------------
// clEggSlotAnimation.cpp - reconstructed runtime sources, group "clEggSlotAnimation" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEggSlotAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00791450 - clEggSlotAnimation__dtor_delete_009F9F9C
// @lift 00791450
// @this ecx
// @branches 1
// @indirect 0
// @calls 00791480
uint32_t clEggSlotAnimation__dtor_delete_009F9F9C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00791480(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00791480 - clEggSlotAnimation__vtable_init_00791480
// @lift 00791480
// @this ecx
// @branches 6
// @indirect 0
// @calls 004B9DF0, 004B86A0, 00606C50, 0060D900, 00402CD0
uint32_t sub_00791480(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t67;
    uint32_t t70;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t73;
    uint32_t t76;
    uint32_t t79;
    uint32_t eax_unk = guest_undefined();
    uint32_t t82;
    uint32_t r88;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0x9F9F9C;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0xa8) != 0) {
        t67 = field<uint32_t>(a0, 0xa8);
        v_m14 = field<uint32_t>(a0, 0xa8);
        if (t67 != 0) {
            sub_004B9DF0(self);
            t70 = field<uint32_t>(a0, 0xa8);
            --g_00EAF02C;
            free(t70);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xa8) = 0;
    }
    if (field<uint32_t>(a0, 0xb0) != 0) {
        t73 = field<uint32_t>(a0, 0xb0);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0xb0);
        if (t73 != 0) {
            sub_004B9DF0();
            t76 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t76, t76);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xb0) = 0;
    }
    if (field<uint32_t>(a0, 0xa4) != 0) {
        t79 = field<uint32_t>(a0, 0xa4);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0xa4);
        if (t79 != 0) {
            sub_004B86A0(eax_unk);
            t82 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t82);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xa4) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0xC0);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0xB8);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 3;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r88 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r88;
}
    }
}
