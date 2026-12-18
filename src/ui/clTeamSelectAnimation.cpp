// ---------------------------------------------------------------------------
// clTeamSelectAnimation.cpp - reconstructed runtime sources, group "clTeamSelectAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTeamSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007B31C0 - clTeamSelectAnimation__dtor_delete_009FB374
// @lift 007B31C0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B31F0
uint32_t clTeamSelectAnimation__dtor_delete_009FB374(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007B31F0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007B31F0 - clTeamSelectAnimation__vtable_init_007B31F0
// @lift 007B31F0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007B31F0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r8;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FB374;
    v_m8 = 1;
    sub_00606C50(a0 + 0xB4, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9112C3, 0xFFFFFFFF, a1);
    v_m8 = 0;
    sub_00606C50(a0 + 0xAC);
    a0 = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r8 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r8;
}
// 0x007B3320 - clTeamSelectAnimation__vslot2_009FB374
// @lift 007B3320
// @this ecx
// @branches 2
// @indirect 0
uint32_t clTeamSelectAnimation__vslot2_009FB374(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xac), 0x4);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 != 0) goto L_007B3338;
    do {
        return eax_unk & 0xFFFFFF00;
        L_007B3338:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xb4), 0x4);
        r8 = invoke(_ct);
    } while ((uint8_t)r8 == 0);
    return eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
}
// 0x007B3360 - clTeamSelectAnimation__dtor_009FB374
// @lift 007B3360
// @this ecx
// @branches 9
// @indirect 0
uint32_t clTeamSelectAnimation__dtor_009FB374(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r10;
    uint32_t edx_clobber = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t11;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    double _fp0 = guest_undefined();
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r10 = invoke(_ct, in_esi);
    if ((uint8_t)r10 == 0) goto L_007B33F7;
    if (field<uint8_t>(self, 0xa4) != (uint8_t)(edx_clobber & 0xFFFFFF00)) {
        t11 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | 1);
        field<uint8_t>(t11, 0xebd) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | 1);
        if (field<uint8_t>(t11, 0x481) == (uint8_t)(edx_clobber & 0xFFFFFF00)) {
            field<uint8_t>(eax_unk, 0x481) = (uint8_t)(edx_clobber & 0xFFFFFF00);
        } else {
            field<uint8_t>(eax_unk, 0x480) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | 1);
            field<uint32_t>(eax_unk, 0x47c) = _fp0;
        }
        field<uint8_t>(self, 0xa4) = (uint8_t)(edx_clobber & 0xFFFFFF00);
    }
    if (field<uint32_t>(self, 0x8c) - 1 > 4) goto L_007B33F7;
    _jt = gmem<uint32_t>((field<uint32_t>(self, 0x8c) - 1) * 4 + 0x7B33FC);
    if (_jt != 0x7B33C9) {
        if (_jt == 0x7B33D5) goto L_007B33D5;
        if (_jt == 0x7B33E1) goto L_007B33E1;
        if (_jt == 0x7B33ED) goto L_007B33ED;
        if (_jt == 0x7B33F7) goto L_007B33F7;
    return invoke(_jt);
    }
    field<uint32_t>(self, 0x8c) = 2;
    return 0;
    L_007B33D5:;
    field<uint32_t>(self, 0x8c) = 3;
    return 0;
    L_007B33E1:;
    field<uint32_t>(self, 0x8c) = 4;
    return 0;
    L_007B33ED:;
    field<uint32_t>(self, 0x8c) = 6;
    L_007B33F7:;
    return 0;
}
    }
}
