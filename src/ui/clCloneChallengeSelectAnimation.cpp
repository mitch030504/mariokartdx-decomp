// ---------------------------------------------------------------------------
// clCloneChallengeSelectAnimation.cpp - reconstructed runtime sources, group "clCloneChallengeSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneChallengeSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0077F2D0 - clCloneChallengeSelectAnimation__dtor_delete_009F6C64
// @lift 0077F2D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0077F300
uint32_t clCloneChallengeSelectAnimation__dtor_delete_009F6C64(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0077F300(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0077F300 - clCloneChallengeSelectAnimation__vtable_init_0077F300
// @lift 0077F300
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_0077F300(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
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
    a0 = 0x9F6C64;
    v_m8 = 1;
    sub_00606C50(a0 + 0x94, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x913353, 0xFFFFFFFF, a1);
    v_m8 = 0;
    sub_00606C50(a0 + 0x8C);
    a0 = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r8 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r8;
}
// 0x0077F390 - clCloneChallengeSelectAnimation__helper_0077F390
// @lift 0077F390
// @this ecx
// @branches 9
// @indirect 0
uint32_t sub_0077F390(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    if (__zf__) {
        if (self - 1 != 0) {
            if (self - 1 - 1 != 0) goto L_0077F4C9;
            if (field<uint32_t>(in_eax, 0x9c) == 0) {
                _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
                invoke(_ct, 0x9C66BE0B, 0);
                _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xA948ACB9, 1);
            }
            if (field<uint32_t>(in_eax, 0x9c) != 1) goto L_0077F4C9;
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xAA07D9E7, 0);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xC2638D, 1);
        }
        if (field<uint32_t>(in_eax, 0x9c) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0xF63DD32F, 1);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0x9C66BE0B, 2);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xA948ACB9, 0);
        }
        if (field<uint32_t>(in_eax, 0x9c) != 1) goto L_0077F4C9;
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xC05CB4C3, 1);
    } else {
        if (field<uint32_t>(in_eax, 0x9c) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0x9C66BE0B, 1);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xA948ACB9, 0);
        }
        if (field<uint32_t>(in_eax, 0x9c) != 1) goto L_0077F4C9;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0xC2638D, 0);
    L_0077F4C9:;
    return 0;
}
// 0x0077F4D0 - get_field_0077F4D0
// @lift 0077F4D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t get_field_0077F4D0(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
}
// 0x0077F9E0 - clCloneChallengeSelectAnimation__dtor_009F6C64
// @lift 0077F9E0
// @this ecx
// @branches 4
// @indirect 0
// @calls 0077F390
uint32_t clCloneChallengeSelectAnimation__dtor_009F6C64(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi1;
    (void)in_esi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_0077FA2E;
    if (field<uint8_t>(self, 0xa4) != 0) {
        sub_0077F390(guest_undefined(), 0, guest_undefined());
        if (field<uint32_t>(self, 0x9c) != 0) {
            phi1 = 0x6731E736;
        } else {
            if (field<uint32_t>(self, 0x9c) != 1) goto L_0077FA27;
            phi1 = 0x356CD275;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, phi1, 1);
        L_0077FA27:;
        field<uint8_t>(self, 0xa4) = 0;
    }
    return 0;
    L_0077FA2E:;
}
    }
}
