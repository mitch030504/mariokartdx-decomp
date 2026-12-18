// ---------------------------------------------------------------------------
// clLogoAnimation.cpp - reconstructed runtime sources, group "clLogoAnimation" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clLogoAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A3630 - clLogoAnimation__dtor_delete_009FA88C
// @lift 007A3630
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t clLogoAnimation__dtor_delete_009FA88C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0x9FA88C;
    v_m8 = 0;
    sub_00606C50(self + 0x8C, g_00A57ABC ^ frame, in_esi, self, g_exceptionList, 0x9119C5, 0xFFFFFFFF, a2);
    self = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(self + 0x84);
    v_m8 = 0xFFFFFFFF;
    sub_00402CD0(self + 12);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x007A36D0 - clLogoAnimation__vtable_init_007A36D0
// @lift 007A36D0
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007A36D0(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r6;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    a0 = 0x9FA88C;
    v_m8 = 0;
    sub_00606C50(a0 + 0x8C, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x912745, 0xFFFFFFFF, a1);
    a0 = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r6 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r6;
}
// 0x007A3750 - clLogoAnimation__dtor_009FA88C
// @lift 007A3750
// @this ecx
// @branches 10
// @indirect 0
// @calls 004032E0, 004032B0
uint32_t clLogoAnimation__dtor_009FA88C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t _ct;
    uint32_t r31;
    uint32_t r33;
    uint32_t r34;
    uint32_t t35;
    uint32_t fpu_sw = guest_undefined();
    uint32_t r37;
    uint32_t t38;
    uint32_t t39;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    (void)in_esi;
    (void)a2;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007A3899;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x8c), 0x4);
    r31 = invoke(_ct);
    if ((uint8_t)r31 == 0) goto L_007A3899;
    if (field<uint32_t>(self, 0x94) == 0) {
        sub_004032E0(field<uint32_t>(self, 0x8c), 0x9FA87C, field<uint32_t>(field<uint32_t>(self, 0x8c), 0x40) + (field<uint32_t>(self, 0xa4) + field<uint32_t>(self, 0xa4) * 4) * 4, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        r33 = invoke(_ct, 0xB67740A0, 1);
        ++field<uint32_t>(self, 0x94);
        return r33;
    }
    if (field<uint32_t>(self, 0x94) == 1) {
        r34 = sub_004032B0(self + 12, 0xB67740A0);
        if ((uint8_t)r34 == 0) goto L_007A3899;
        ++field<uint32_t>(self, 0x94);
    return 0;
    }
    if (field<uint32_t>(self, 0x94) == 2) {
        _fp0 = field<uint32_t>(self, 0x9c);
        t35 = field<uint32_t>(self, 0x94);
        v_m8 = _fp0;
        field<uint32_t>(self, 0x9c) = _fp1;
        _fp1 = _fp1 - field<uint32_t>(self, 0x98);
        if (((uint8_t)((t35 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_007A3899;
        field<uint32_t>(self, 0x94) = 3;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0xB67740A0, 2);
    }
    if (field<uint32_t>(self, 0x94) == 3) {
        r37 = sub_004032B0(self + 12, 0xB67740A0);
        if ((uint8_t)r37 != 0) goto L_007A3899;
        if ((int32_t)field<uint32_t>(self, 0xa4) < 3) {
            t38 = field<uint32_t>(self, 0xa4) + 1;
            field<uint32_t>(self, 0x9c) = _fp0;
            field<uint32_t>(self, 0xa4) = t38;
            field<uint32_t>(self, 0x98) = _fp0;
            field<uint32_t>(self, 0x94) = 0;
            return t38;
        }
        t39 = field<uint32_t>(self, 0xa4);
        field<uint32_t>(self, 0x94) = 4;
        return t39;
    }
    field<uint8_t>(self, 0xa0) = 1;
    L_007A3899:;
    return 0;
}
    }
}
