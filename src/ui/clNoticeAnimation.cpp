// ---------------------------------------------------------------------------
// clNoticeAnimation.cpp - reconstructed runtime sources, group "clNoticeAnimation" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clNoticeAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007AB710 - clNoticeAnimation__dtor_delete_009FAC30
// @lift 007AB710
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t clNoticeAnimation__dtor_delete_009FAC30(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0x9FAC30;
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
// 0x007AB7B0 - clNoticeAnimation__vtable_init_007AB7B0
// @lift 007AB7B0
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007AB7B0(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r6;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    a0 = 0x9FAC30;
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
// 0x007AB990 - clNoticeAnimation__dtor_009FAC30
// @lift 007AB990
// @this ecx
// @branches 10
// @indirect 0
// @calls 004032E0, 004032B0
uint32_t clNoticeAnimation__dtor_009FAC30(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r22;
    uint32_t _jt;
    uint32_t r25;
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    (void)in_esi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007ABA76;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x8c), 0x4);
    r22 = invoke(_ct);
    if ((uint8_t)r22 == 0) goto L_007ABA76;
    if (field<uint32_t>(self, 0x94) - 1 > 4) goto L_007ABA76;
    _jt = gmem<uint32_t>((field<uint32_t>(self, 0x94) - 1) * 4 + 0x7ABA78);
    if (_jt != 0x7AB9CC) {
        if (_jt == 0x7ABA10) goto L_007ABA10;
        if (_jt == 0x7ABA2E) goto L_007ABA2E;
        if (_jt == 0x7ABA4D) goto L_007ABA4D;
        if (_jt == 0x7ABA76) goto L_007ABA76;
    return invoke(_jt);
    }
    sub_004032E0(field<uint32_t>(self, 0x8c), 0x9FA87C, field<uint32_t>(field<uint32_t>(self, 0x8c), 0x40) + (field<uint32_t>(self, 0x98) + field<uint32_t>(self, 0x98) * 4) * 4, in_edi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    r25 = invoke(_ct, 0xB67740A0, 1);
    field<uint32_t>(self, 0x94) = 2;
    return r25;
    L_007ABA10:;
    r26 = sub_004032B0(self + 12, 0xB67740A0);
    if ((uint8_t)r26 == 0) goto L_007ABA76;
    field<uint32_t>(self, 0x94) = 3;
    return 0;
    L_007ABA2E:;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    r27 = invoke(_ct, 0xB67740A0, 2);
    field<uint32_t>(self, 0x94) = 5;
    return r27;
    L_007ABA4D:;
    r28 = sub_004032B0(self + 12, 0xB67740A0);
    if ((uint8_t)r28 == 0) {
        field<uint32_t>(self, 0x94) = 6;
    }
    return 0;
    L_007ABA76:;
}
    }
}
