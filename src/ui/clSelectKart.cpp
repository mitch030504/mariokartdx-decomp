// ---------------------------------------------------------------------------
// clSelectKart.cpp - reconstructed runtime sources, group "clSelectKart" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSelectKart.h"
namespace mkdx {
    namespace ui {
// 0x007D01D0 - clSelectKart__vslot6_00A04BC4
// @lift 007D01D0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clSelectKart__vslot6_00A04BC4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0xA04B38, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007D01F7;
    L_007D01F7:;
    return 0;
}
// 0x007D0BE0 - clSelectKart__dtor_00A04BC4
// @lift 007D0BE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007D0CF0
uint32_t clSelectKart__dtor_00A04BC4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007D0CF0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007D0CF0 - clSelectKart__vtable_init_007D0CF0
// @lift 007D0CF0
// @this ecx
// @branches 15
// @indirect 0
// @calls 00620770, 006866F0, 00847CA0, 005E5CB0, 008C69E3
uint32_t sub_007D0CF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t74;
    uint32_t t82;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t85;
    uint32_t t87;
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
    a0 = 0xA04BC4;
    v_m8 = 3;
    if (g_00EAEEB0 == 0) goto L_007D0D67;
    sub_00620770(1);
    if (field<uint32_t>(a0, 0x50) > 0x20) goto L_007D0D67;
    if (gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x50) + field<uint32_t>(a0, 0x50) * 8) * 4 + 0x650) == 0) goto L_007D0D67;
    if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x50) + field<uint32_t>(a0, 0x50) * 8) * 4 + 0x650) + 0x4) == 0) goto L_007D0D67;
    if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x50) + field<uint32_t>(a0, 0x50) * 8) * 4 + 0x650) + 0x4) + 0xC) != 0) {
        sub_006866F0(g_00EAEEB0, gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x50) + field<uint32_t>(a0, 0x50) * 8) * 4 + 0x650) + 0x4) + 0xC));
    }
    if (field<uint32_t>(a0, 0x650) != 0) {
        sub_00847CA0();
        t74 = field<uint32_t>(a0, 0x650);
        --g_00EAF02C;
        free(t74);
        field<uint32_t>(a0, 0x650) = 0;
    }
    if (field<uint32_t>(a0, 0x1bc) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x1bc) = 0;
    }
    if (field<uint32_t>(a0, 0x1c0) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x1c0) = 0;
    }
    if (field<uint32_t>(a0, 0x1c4) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x1c4) = 0;
    }
    if (field<uint32_t>(a0, 0x658) != 0) {
        t82 = field<uint32_t>(a0, 0x658);
        --g_00EAF02C;
        free(t82);
    }
    field<uint32_t>(a0, 0x658) = 0;
    field<uint32_t>(a0, 0x65c) = 0;
    field<uint32_t>(a0, 0x660) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_008C69E3(a0 + 0x2E0, 0x2C, 0x14, 0x625D90);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t85 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t85);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t87 = field<uint32_t>(a0, 0x4);
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t87 + t87 * 2) * 4) == a0) {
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
    L_007D0D67:;
}
// 0x007D0FD0 - clSelectKart__vslot2_00A04BC4
// @lift 007D0FD0
// @this ecx
// @branches 13
// @indirect 0
// @calls 00620940, 007D12E0, 008314E0, 00831650, 00831F80, 00405160, 00410280, 0040F510, 008C68A1
uint32_t clSelectKart__vslot2_00A04BC4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t129;
    uint32_t eax_unk = guest_undefined();
    uint32_t r132;
    uint32_t phi1;
    uint32_t _ct;
    uint32_t edx_unk = guest_undefined();
    uint32_t phi2 = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t phi3;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call55 = guest_undefined();
    uint32_t t140;
    uint32_t t142;
    uint32_t t143;
    uint32_t t144;
    uint32_t t145;
    uint32_t esp_after_call59 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t152;
    uint32_t esi_unk = guest_undefined();
    uint32_t t157;
    uint32_t t161;
    uint32_t phi4 = guest_undefined();
    uint32_t t166;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x1B4 + 0x1B0) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x1B4;
    t129 = field<uint32_t>(self, 0x40);
    field<uint32_t>(self, 0x38) = 0;
    if (t129 != 0x1F) {
        field<uint32_t>(self, 0x50) = gmem<uint32_t>(self + (eax_unk + eax_unk * 2 + 0x15 + field<uint32_t>(self, 0x48)) * 4);
    }
    if (field<uint32_t>(self, 0x50) == 0xFFFFFFFF) goto L_007D10A2;
    r132 = sub_00620940(field<uint32_t>(self, 0x1c8));
    if ((uint8_t)r132 == 0) goto L_007D10A2;
    if (field<uint32_t>(self, 0x50) > 0x20) {
        phi1 = gmem<uint32_t>(field<uint32_t>(self, 0x1c8) + (field<uint32_t>(self, 0x50) + field<uint32_t>(self, 0x50) * 8) * 4 + 0x650);
    } else {
        phi1 = 0;
    }
    field<uint32_t>(self, 0x38) = phi1;
    if (field<uint32_t>(self, 0x650) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x650), 0x70);
        invoke(_ct, edx_unk);
    }
    guest_rep_movs(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x44, phi2, _n, 0, 4);
    if (field<uint32_t>(self, 0x38) != 0) {
        if (field<uint32_t>(field<uint32_t>(self, 0x38), 0x4) == 0) {
            phi3 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc);
        } else {
            phi3 = 0;
        }
        field<uint8_t>(phi3, 0x115c) = 0;
    }
    sub_007D12E0();
    if (field<uint32_t>(self, 0x38) != 0) {
        sub_008314E0(esp_unk + 0x10);
        sub_00831650();
        _fp0 = field<uint32_t>(self, 0x20c);
        t140 = field<uint32_t>(self, 0x1f4);
        t142 = field<uint32_t>(self, 0x1fc);
        gmem<uint32_t>(esp_after_call55 + 0x14) = field<uint32_t>(self, 0x1f8);
        gmem<uint32_t>(esp_after_call55 + 0x34) = _fp0;
        t143 = field<uint32_t>(self, 0x204);
        gmem<uint32_t>(esp_after_call55 + 0x10) = t140;
        t144 = field<uint32_t>(self, 0x200);
        gmem<uint32_t>(esp_after_call55 + 0x18) = t142;
        t145 = field<uint32_t>(self, 0x208);
        gmem<uint32_t>(esp_after_call55 + 0x20) = t143;
        gmem<uint32_t>(esp_after_call55 + 0x1C) = t144;
        gmem<uint32_t>(esp_after_call55 + 0x24) = t145;
        sub_00831F80(esp_after_call55 + 0x10);
        sub_00405160();
        sub_00410280(0);
        sub_00410280(1);
        gmem<uint32_t>(esp_after_call59 + -8) = _fp0;
        sub_0040F510(1, ecx_clobber, 1);
        if (field<uint8_t>(field<uint32_t>(self, 0x650), 0x19) == 0) goto L_007D118E;
        if (field<uint32_t>(field<uint32_t>(self, 0x650), 0x8) != 0) {
            t152 = field<uint32_t>(field<uint32_t>(self, 0x650), 0x8);
            gmem<uint32_t>(esp_after_call0 + -8) = _fp0;
            invoke(_ct, field<uint32_t>(field<uint32_t>(self, 0x650), 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            t157 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
            invoke(_ct, gmem<uint32_t>(esi_unk));
        }
        if (field<uint32_t>(esi_unk, 0x4) != 0) {
            t161 = field<uint32_t>(esi_unk, 0x4);
            gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
            invoke(_ct, field<uint32_t>(esi_unk, 0x4));
        }
        if (field<uint32_t>(self, 0x650) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x650), 0x70);
            invoke(_ct, field<uint32_t>(self, 0x654));
        }
        guest_rep_movs(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x44, phi4, _n, 0, 4);
        t166 = field<uint32_t>(self, 0x38);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0x38));
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x1bc) ^ esp_after_call0 + 12);
    L_007D10A2:;
    L_007D118E:;
}
    }
}
