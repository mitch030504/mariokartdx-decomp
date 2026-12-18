// ---------------------------------------------------------------------------
// clEventNoticeInGameScene.cpp - reconstructed runtime sources, group "clEventNoticeInGameScene" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEventNoticeInGameScene.h"
namespace mkdx {
    namespace ui {
// 0x007E2180 - clEventNoticeInGameScene__vslot6_00A06AEC
// @lift 007E2180
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clEventNoticeInGameScene__vslot6_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA06A90, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E21B3;
    L_007E21B3:;
    return 0;
}
// 0x007E21C0 - clEventNoticeInGameScene__vtable_init_007E21C0
// @lift 007E21C0
// @branches 21
// @indirect 0
// @calls 007E89D0, 00856EE0, 007E28E0, 00793330, 008B2BC6
uint32_t sub_007E21C0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t phi1;
    uint32_t ecx_unk = guest_undefined();
    uint32_t phi2;
    uint32_t v_m18_unk = guest_undefined();
    uint32_t t58;
    uint32_t r59;
    uint32_t _ct;
    uint32_t t61;
    uint32_t r62;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r66;
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t v_m18;
    (void)d0;
    (void)a4;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    a0 = 0xA06AEC;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint32_t>(a0, 0xc4) = 0;
    field<uint32_t>(a0, 0xcc) = 0;
    gmem<uint32_t>(a0 + 0xCC + 0x4) = 0;
    gmem<uint32_t>(a0 + 0xCC + 0x8) = 0;
    v_m8 = 2;
    v_m14 = 0x98C6BC;
    v_m18 = 0;
    L_007E2240:;
    if (edi_unk >= gmem<uint32_t>(a0 + 0xCC + 0x4)) goto L_007E22AC;
    if (field<uint32_t>(a0, 0xcc) <= edi_unk) {
        if (gmem<uint32_t>(a0 + 0xCC + 0x4) != gmem<uint32_t>(a0 + 0xCC + 0x8)) goto L_007E2297;
        if ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2 > 0x3FFFFFFE) goto L_007E23F9;
        if (((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2) + 1 > (int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) {
            if (0x3FFFFFFF - ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2 >> 1) >= (int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) {
                phi1 = 0;
            } else {
                phi1 = ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) + ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2 >> 1);
            }
            if (phi1 >= ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2) + 1) goto L_007E228E;
            L_007E228E:;
            sub_00856EE0(ecx_unk);
        }
        if (gmem<uint32_t>(a0 + 0xCC + 0x4) != 0) {
            gmem<uint32_t>(gmem<uint32_t>(a0 + 0xCC + 0x4)) = gmem<uint32_t>(edi_unk);
        }
        goto L_007E22FE;
    }
    if (gmem<uint32_t>(a0 + 0xCC + 0x4) != gmem<uint32_t>(a0 + 0xCC + 0x8)) goto L_007E22F3;
    if ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2 <= 0x3FFFFFFE) {
        if (((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2) + 1 > (int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) {
            if (0x3FFFFFFF - ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2 >> 1) >= (int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) {
                phi2 = 0;
            } else {
                phi2 = ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2) + ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x8) - field<uint32_t>(a0, 0xcc)) >> 2 >> 1);
            }
            if (phi2 >= ((int32_t)(gmem<uint32_t>(a0 + 0xCC + 0x4) - field<uint32_t>(a0, 0xcc)) >> 2) + 1) goto L_007E22EA;
            L_007E22EA:;
            sub_00856EE0(ecx_unk);
        }
        if (gmem<uint32_t>(a0 + 0xCC + 0x4) != 0) {
            gmem<uint32_t>(gmem<uint32_t>(a0 + 0xCC + 0x4)) = gmem<uint32_t>(edi_unk);
        }
        t58 = v_m18_unk;
        gmem<uint32_t>(a0 + 0xCC + 0x4) += 4;
        v_m18 = t58 + 4;
        v_m14 = edi_unk + 4;
        if (t58 + 4 < 0x20) goto L_007E2240;
        r59 = sub_007E28E0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        field<uint32_t>(a0, 0xc8) = r59;
        if (g_00EAD0D0 != 0) {
            field<uint32_t>(a0, 0xc8) = 12;
        }
        if (field<uint32_t>(a0, 0xc8) == 12) goto L_007E240D;
        if (field<uint8_t>(field<uint32_t>(a0, 0x38), 0x482) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x38), 0x450), 0x14);
            invoke(_ct, 0x7EAE8651, 2);
            t61 = field<uint32_t>(a0, 0x38);
            field<uint16_t>(field<uint32_t>(a0, 0x38), 0x480) = 0;
            field<uint8_t>(t61, 0x482) = 0;
        }
        if (field<uint32_t>(a0, 0xc0) != 0) goto L_007E2417;
        ++g_00EAF02C;
        r62 = malloc(0x1A8);
        if (r62 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x1A8, g_00EAF02C);
            MessageBoxA(esi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        v_m18 = esi_unk;
        v_m8 = 3;
        if (esi_unk == 0) goto L_007E2403;
        r66 = sub_00793330(esi_unk);
        field<uint32_t>(a0, 0xc0) = r66;
        goto L_007E2417;
    }
    sub_008B2BC6(gmem<uint32_t>(a0 + 0xCC + 0x8), 0x99C72C);
    L_007E2403:;
    field<uint32_t>(a0, 0xc0) = 0;
    goto L_007E2417;
    L_007E240D:;
    field<uint32_t>(a0, 0xc4) = 4;
    L_007E2417:;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
    L_007E2297:;
    L_007E22AC:;
    L_007E22F3:;
    L_007E22FE:;
    L_007E23F9:;
}
// 0x007E2430 - clEventNoticeInGameScene__dtor_00A06AEC
// @lift 007E2430
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E2460
uint32_t clEventNoticeInGameScene__dtor_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E2460(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E2460 - clEventNoticeInGameScene__vtable_init_007E2460
// @lift 007E2460
// @this ecx
// @branches 3
// @indirect 0
// @calls 007E8F40
uint32_t sub_007E2460(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t20;
    uint32_t t22;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24;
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
    a0 = 0xA06AEC;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xc0), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc0) = 0;
    }
    if (field<uint32_t>(a0, 0xcc) != 0) {
        t20 = field<uint32_t>(a0, 0xcc);
        --g_00EAF02C;
        free(t20);
    }
    field<uint32_t>(a0, 0xcc) = 0;
    field<uint32_t>(a0, 0xd0) = 0;
    field<uint32_t>(a0, 0xd4) = 0;
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t22 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t22);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r24 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r24;
}
// 0x007E2830 - clEventNoticeInGameScene__vslot11_00A06AEC
// @lift 007E2830
// @this ecx
// @branches 3
// @indirect 0
uint32_t clEventNoticeInGameScene__vslot11_00A06AEC(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r4;
    (void)in_esi;
    if (field<uint32_t>(self, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
        r4 = invoke(_ct);
        if ((uint8_t)r4 != 0) goto L_007E285A;
    }
    if (field<uint32_t>(self, 0xc4) != 4) {
        return 0;
    }
    return 1;
    L_007E285A:;
}
// 0x007E2870 - clEventNoticeInGameScene__vslot12_00A06AEC
// @lift 007E2870
// @this ecx
// @branches 0
// @indirect 0
uint32_t clEventNoticeInGameScene__vslot12_00A06AEC(uint32_t self)
{
    return field<uint32_t>(self, 0xc4) != 6 & 0xFF;
}
// 0x007E2880 - clEventNoticeInGameScene__vslot18_00A06AEC
// @lift 007E2880
// @this ecx
// @branches 2
// @indirect 0
uint32_t clEventNoticeInGameScene__vslot18_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t13;
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)a2;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 3) {
        _ct = gmem<uint32_t>(field<uint32_t>(self, 0xc4) * 4 + 0xA749C0);
        invoke(_ct);
    }
    if (field<uint32_t>(self, 0xc0) != 0) {
        t13 = field<uint32_t>(self, 0xc0);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xc0));
    }
    return 0;
}
// 0x007E28C0 - clEventNoticeInGameScene__vslot19_00A06AEC
// @lift 007E28C0
// @branches 1
// @indirect 0
uint32_t clEventNoticeInGameScene__vslot19_00A06AEC()
{
    uint32_t ecx_unk = guest_undefined();
    if (field<uint32_t>(ecx_unk, 0xc0) != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10));
    }
    return 0;
}
// 0x007E28E0 - clEventNoticeInGameScene__helper_007E28E0
// @lift 007E28E0
// @branches 12
// @indirect 0
// @calls 007BF870, 0071D870
uint32_t sub_007E28E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call9 = guest_undefined();
    uint32_t t17;
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r18;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r19;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call12 = guest_undefined();
    uint32_t t21;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    t17 = field<uint32_t>(in_edi, 0xcc);
    gmem<uint32_t>(esp_after_call9 + -8 + 0xC) = 12;
    if (t17 == field<uint32_t>(in_edi, 0xd0)) goto L_007E29B0;
    goto L_007E2910;
    L_007E2910:;
    if ((int32_t)gmem<uint32_t>(esi_unk) < 0) goto L_007E2976;
    r18 = sub_007BF870(field<uint32_t>(g_00EAEE6C, 0x70), eax_unk, field<uint32_t>(g_00EAEE6C, 0x70), field<uint32_t>(g_00EAEE6C, 0x74));
    if ((uint8_t)r18 == 0) goto L_007E2976;
    if (gmem<uint32_t>(esi_unk) == 4) {
        if (field<uint8_t>(g_00EAEE5C, 0x5cc) == 0) goto L_007E2972;
        goto L_007E2976;
    }
    if (ebx_unk == 9) {
        if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) goto L_007E2976;
        if (field<uint32_t>(g_00EAEE5C, 0x108) > 0) goto L_007E2972;
        goto L_007E2976;
    }
    if (ebx_unk == 11) {
        r19 = sub_0071D870();
        if (r19 >= 2) goto L_007E2976;
    }
    field<uint32_t>(esp_unk, 0xc) = ebx_unk;
    L_007E2976:;
    memmove(esi_unk, esi_unk + 4, ((int32_t)(field<uint32_t>(in_edi, 0xd0) - (esi_unk + 4)) >> 2) + ((int32_t)(field<uint32_t>(in_edi, 0xd0) - (esi_unk + 4)) >> 2) + (((int32_t)(field<uint32_t>(in_edi, 0xd0) - (esi_unk + 4)) >> 2) + ((int32_t)(field<uint32_t>(in_edi, 0xd0) - (esi_unk + 4)) >> 2)));
    t21 = gmem<uint32_t>(esp_after_call12 + 0x18);
    field<uint32_t>(in_edi, 0xd0) += 0xFFFFFFFC;
    if (t21 == 12) {
        if (esi_unk != field<uint32_t>(in_edi, 0xd0)) goto L_007E2910;
    }
    return 0;
    L_007E2972:;
    L_007E29B0:;
}
    }
}
