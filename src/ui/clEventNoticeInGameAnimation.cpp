// ---------------------------------------------------------------------------
// clEventNoticeInGameAnimation.cpp - reconstructed runtime sources, group "clEventNoticeInGameAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEventNoticeInGameAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007937E0 - clEventNoticeInGameAnimation__dtor_delete_009FA26C
// @lift 007937E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00793810
uint32_t clEventNoticeInGameAnimation__dtor_delete_009FA26C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00793810(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00793810 - clEventNoticeInGameAnimation__vtable_init_00793810
// @lift 00793810
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 00402CD0, 0060D900
uint32_t sub_00793810(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r18;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FA26C;
    v_m8 = 6;
    sub_00606C50(a0 + 0x1A0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9120FB, 0xFFFFFFFF, a1);
    v_m8 = 5;
    sub_00402CD0(a0 + 0x128);
    v_m8 = 4;
    sub_00606C50(a0 + 0x120);
    v_m8 = 3;
    sub_00606C50(a0 + 0x118);
    v_m8 = 2;
    sub_00606C50(a0 + 0x110);
    v_m8 = 1;
    sub_00402CD0(a0 + 0x98, a0 + 0x98);
    v_m8 = 0;
    sub_00606C50(a0 + 0x90);
    a0 = 0x9DAB14;
    v_m8 = 7;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r18 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r18;
}
// 0x00793E20 - clEventNoticeInGameAnimation__vslot2_009FA26C
// @lift 00793E20
// @this ecx
// @branches 8
// @indirect 0
uint32_t clEventNoticeInGameAnimation__vslot2_009FA26C(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_00793E97;
    if (field<uint8_t>(self, 0x10c) == 0) goto L_00793E97;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x90), 0x4);
    r16 = invoke(_ct);
    if ((uint8_t)r16 == 0) goto L_00793E97;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x110), 0x4);
    r17 = invoke(_ct);
    if ((uint8_t)r17 == 0) goto L_00793E97;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x118), 0x4);
    r18 = invoke(_ct);
    if ((uint8_t)r18 == 0) goto L_00793E97;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x120), 0x4);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_00793E97;
    if (field<uint8_t>(self, 0x19c) == 0) goto L_00793E97;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4);
    r20 = invoke(_ct);
    if ((uint8_t)r20 != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_00793E97:;
}
// 0x00793EA0 - clEventNoticeInGameAnimation__vslot3_009FA26C
// @lift 00793EA0
// @this ecx
// @branches 6
// @indirect 0
// @calls 006B4A00, 00402DE0, 00884F90
uint32_t clEventNoticeInGameAnimation__vslot3_009FA26C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    double _fp0 = guest_undefined();
    uint32_t _ct;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t34;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t38;
    uint32_t v_m10;
    (void)a0;
    v_m10 = _fp0;
    sub_006B4A00(self, self, in_edi, in_esi, a3);
    _ct = gmem<uint32_t>(gmem<uint32_t>(self));
    invoke(_ct);
    gmem<uint8_t>(self + 0x98 + 0x75) = 1;
    if (field<uint32_t>(self, 0xa0) == 0) goto L_00793EF9;
    if (gmem<uint8_t>(self + 0x98 + 0x74) == 0) {
        sub_00402DE0(self + 0x98);
    }
    if (gmem<uint32_t>(self + 0x98 + 0x8) != 0) {
        t34 = gmem<uint32_t>(self + 0x98 + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t34, ecx_clobber);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x98 + 0x58) + 0x8);
        invoke(_ct);
    }
    gmem<uint8_t>(self + 0x128 + 0x75) = 1;
    if (field<uint32_t>(self, 0x130) == 0) goto L_00793F37;
    if (gmem<uint8_t>(self + 0x128 + 0x74) == 0) {
        sub_00402DE0(self + 0x128);
    }
    if (gmem<uint32_t>(self + 0x128 + 0x8) != 0) {
        t38 = gmem<uint32_t>(self + 0x128 + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t38, ecx_clobber);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x128 + 0x58) + 0x8);
        invoke(_ct);
    }
    return 0;
    L_00793EF9:;
    L_00793F37:;
}
// 0x00793F40 - clEventNoticeInGameAnimation__vslot4_009FA26C
// @lift 00793F40
// @this ecx
// @branches 3
// @indirect 0
// @calls 00885AD0
uint32_t clEventNoticeInGameAnimation__vslot4_009FA26C(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x14) != 0) {
        sub_00885AD0(self);
    }
    if (field<uint32_t>(self, 0xa0) != 0) {
        sub_00885AD0();
    }
    if (field<uint32_t>(self, 0x130) != 0) {
    return sub_00885AD0();
    }
    return field<uint32_t>(self, 0x130);
}
    }
}
