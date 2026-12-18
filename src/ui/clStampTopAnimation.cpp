// ---------------------------------------------------------------------------
// clStampTopAnimation.cpp - reconstructed runtime sources, group "clStampTopAnimation" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clStampTopAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007B1500 - clStampTopAnimation__dtor_delete_009FAF00
// @lift 007B1500
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B1530
uint32_t clStampTopAnimation__dtor_delete_009FAF00(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007B1530(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007B1530 - clStampTopAnimation__vtable_init_007B1530
// @lift 007B1530
// @this ecx
// @branches 6
// @indirect 0
// @calls 004B9DF0, 004B86A0, 00606C50, 0060D900, 00402CD0
uint32_t sub_007B1530(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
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
    a0 = 0x9FAF00;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0xb4) != 0) {
        t67 = field<uint32_t>(a0, 0xb4);
        v_m14 = field<uint32_t>(a0, 0xb4);
        if (t67 != 0) {
            sub_004B9DF0(self);
            t70 = field<uint32_t>(a0, 0xb4);
            --g_00EAF02C;
            free(t70);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xb4) = 0;
    }
    if (field<uint32_t>(a0, 0xbc) != 0) {
        t73 = field<uint32_t>(a0, 0xbc);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0xbc);
        if (t73 != 0) {
            sub_004B9DF0();
            t76 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t76, t76);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xbc) = 0;
    }
    if (field<uint32_t>(a0, 0xb0) != 0) {
        t79 = field<uint32_t>(a0, 0xb0);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0xb0);
        if (t79 != 0) {
            sub_004B86A0(eax_unk);
            t82 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t82);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0xb0) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0xA8);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0xA0);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 3;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r88 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r88;
}
// 0x007B1970 - clStampTopAnimation__vslot2_009FAF00
// @lift 007B1970
// @this ecx
// @branches 5
// @indirect 0
uint32_t clStampTopAnimation__vslot2_009FAF00(uint32_t self, uint32_t in_esi)
{
    uint32_t phi1;
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    (void)in_esi;
    if (field<uint32_t>(self, 0x84) == 0) {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) & 0xFF;
    } else {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
    }
    if ((uint8_t)phi1 == 0) goto L_007B19BE;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007B19BE;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa0), 0x4);
    r7 = invoke(_ct);
    if ((uint8_t)r7 == 0) goto L_007B19BE;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa8), 0x4);
    r8 = invoke(_ct);
    if ((uint8_t)r8 != 0) {
        return 1;
    }
    return 0;
    L_007B19BE:;
}
    }
}
