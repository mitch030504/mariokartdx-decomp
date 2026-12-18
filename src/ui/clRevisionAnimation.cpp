// ---------------------------------------------------------------------------
// clRevisionAnimation.cpp - reconstructed runtime sources, group "clRevisionAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clRevisionAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007AD910 - clRevisionAnimation__vslot6_009FAE64
// @lift 007AD910
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clRevisionAnimation__vslot6_009FAE64(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9FADA0, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007AD937;
    L_007AD937:;
    return 0;
}
// 0x007ADB40 - clRevisionAnimation__dtor_009FAE64
// @lift 007ADB40
// @this ecx
// @branches 1
// @indirect 0
// @calls 007ADB70
uint32_t clRevisionAnimation__dtor_009FAE64(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007ADB70(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007ADB70 - clRevisionAnimation__vtable_init_007ADB70
// @lift 007ADB70
// @this ecx
// @branches 9
// @indirect 0
// @calls 005E5CB0, 004B86A0, 004B9DF0, 00402CD0
uint32_t sub_007ADB70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t73;
    uint32_t t74;
    uint32_t t67 = guest_undefined();
    uint32_t phi1;
    uint32_t t78;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t81;
    uint32_t t83;
    uint32_t eax_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0x9FAE64;
    v_m8 = 3;
    if (field<uint32_t>(a0, 0x38) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x38) = 0;
    }
    if (field<uint32_t>(a0, 0x138) == 0) {
        if (field<uint32_t>(a0, 0x138) == 0) {
            sub_004B86A0(field<uint32_t>(a0, 0x138));
            t73 = field<uint32_t>(a0, 0x138);
            t74 = field<uint32_t>(a0, 0x138);
            --g_00EAF02C;
            free(t73);
            t74 = 0;
            phi1 = t67;
        } else {
            phi1 = field<uint32_t>(a0, 0x138);
        }
        --g_00EAF02C;
        free(phi1);
        field<uint32_t>(a0, 0x138) = 0;
    }
    if (field<uint32_t>(a0, 0x13c) != 0) {
        sub_004B9DF0();
        t78 = field<uint32_t>(a0, 0x13c);
        --g_00EAF02C;
        free(t78);
        field<uint32_t>(a0, 0x13c) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00402CD0(a0 + 0x3C);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t81 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t81, t81);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t83 = field<uint32_t>(a0, 0x4) + field<uint32_t>(a0, 0x4) * 2;
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + t83 * 4) == a0) {
        eax_unk = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == a0) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(a0, 0xc);
    }
    if (field<uint32_t>(a0, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0xc), 0x10) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(a0, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0x10), 0xc) = field<uint32_t>(a0, 0xc);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
}
// 0x007AE0C0 - clRevisionAnimation__vslot2_009FAE64
// @lift 007AE0C0
// @this ecx
// @branches 6
// @indirect 0
// @calls 004B8C30, 007ADD80, 00402DE0, 00884F90
uint32_t clRevisionAnimation__vslot2_009FAE64(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t22;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t _ct;
    (void)in_edi;
    (void)a2;
    (void)a0;
    if (g_00EAEE58 != 0) {
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x28) goto L_007AE12B;
    }
    sub_004B8C30(self, in_esi);
    if (field<uint8_t>(self, 0xb0) != 0) {
        sub_007ADD80(self);
    }
    gmem<uint8_t>(self + 0x3C + 0x75) = 1;
    if (field<uint32_t>(self, 0x44) == 0) goto L_007AE12A;
    if (gmem<uint8_t>(self + 0x3C + 0x74) == 0) {
        sub_00402DE0(self + 0x3C);
    }
    if (gmem<uint32_t>(self + 0x3C + 0x8) != 0) {
        t22 = gmem<uint32_t>(self + 0x3C + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t22, ecx_clobber);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x3C + 0x58) + 0x8);
        invoke(_ct);
    }
    L_007AE12B:;
    return 0;
    L_007AE12A:;
}
    }
}
