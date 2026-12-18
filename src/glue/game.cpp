// ---------------------------------------------------------------------------
// game.cpp - reconstructed glue sources, group "game" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/game.h"
#include "mkdx/glue/gameeffect.h"
#include "mkdx/glue/ring.h"
namespace mkdx {
    namespace glue {
// 0x00612B10 - game_demo_effect_create_00612B10
// symbol-map: likely
// Creates a game-demo effect task.
// @lift 00612B10
// @this ecx
// @branches 7
// @indirect 0
// @calls 005E3940, 008C68A1, 00690940, 005E3D40
uint32_t game_demo_effect_create_00612B10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m38;
    uint32_t v_m3C;
    uint32_t v_m40;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m4C;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    if (a0 != 0) {
        if (a0 == 1) goto L_00612BEB;
        sub_005E3940(gmem<uint32_t>(self + (a0 + a0 * 4 + (a0 + a0 * 4)) * 8 + 0x2C4 + 0x48), gmem<uint32_t>(self + (a0 + a0 * 4 + (a0 + a0 * 4)) * 8 + 0x2C4 + 0x48));
        if ((uint16_t)a1 == 0) {
            sub_005E3940(gmem<uint32_t>(self + (a0 + a0 * 4 + (a0 + a0 * 4)) * 8 + 0x2C4 + 0x48));
    return sub_008C68A1(g_00A57ABC);
        }
        if (((uint8_t)a1 & 8) != 0) {
            if (((uint8_t)a1 & 0x10) == 0) {
                if (((uint8_t)a1 & 0x40) == 0) goto L_00612B94;
            }
            goto L_00612B9D;
            L_00612B94:;
            if ((int32_t)(uint8_t)a1 >= 0) goto L_00612B9D;
        }
        _fp0 = 0.0;
        v_m10 = _fp0;
        v_m14 = _fp0;
        v_m18 = _fp0;
        v_m1C = _fp0;
        v_m20 = _fp0;
        v_m24 = _fp0;
        v_m28 = _fp0;
        v_m2C = _fp0;
        v_m30 = _fp0;
        v_m34 = _fp0;
        v_m38 = _fp0;
        v_m3C = _fp0;
        v_m40 = _fp0;
        v_m44 = _fp0;
        v_m48 = _fp0;
        v_m4C = _fp0;
        sub_00690940(frame - 0x48, frame - 0x48, 1);
        sub_005E3D40(self + (a0 + a0 * 4 + (a0 + a0 * 4)) * 8 + 0x2C4 + 0x48, self + (a0 + a0 * 4 + (a0 + a0 * 4)) * 8 + 0x2C4 + 8, 0);
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00612B9D:;
    L_00612BEB:;
}
// 0x00613590 - game_demo_task_helper_00613590
// symbol-map: likely
// Game-demo task helper over fields +0x4468/+0x447C.
// @lift 00613590
// @branches 5
// @indirect 1
uint32_t game_demo_task_helper_00613590(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    if (field<uint32_t>(g_00EAD0B0, 0x4468) != 0) {
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x4468), 0x111fc) = 0x80;
    }
    if (field<uint32_t>(g_00EAD0B0, 0x447c) != 0) {
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x447c), 0x10814) = 0x80;
    }
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            if ((int32_t)field<uint32_t>(eax_unk, 0x30) < 2) goto L_006135EA;
            invoke(field<uint32_t>(field<uint32_t>(eax_unk, 0x38), 0xc), 1);
        }
    } while (edi_unk - 1 != 0);
    return guest_undefined();
    L_006135EA:;
}
// 0x0078BD10 - game_demo_state_update_0078BD10
// symbol-map: likely
// Sequence helper that maintains a demo object's +0xB0/+0xE2/+0xE4 flags, pushes keyed
//   parameters to the interface at +0x94, reads the ring buffer owned by [0xEC2A08] and updates
//   +0xB8/+0xD4/+0xB4.
// @lift 0078BD10
// @branches 10
// @indirect 5
// @calls 006006D0
uint32_t game_demo_state_update_0078BD10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r40;
    uint32_t eax_unk = guest_undefined();
    uint32_t t50;
    (void)in_ebx;
    (void)in_esi;
    if (field<uint8_t>(in_edi, 0xb0) != 0) {
        if (field<uint8_t>(in_edi, 0xe4) != 0) goto L_0078BD60;
        field<uint8_t>(in_edi, 0xe4) = 1;
        r40 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x18), 0xF27E85FC);
        if (r40 == 1) goto L_0078BD60;
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x14), 0xF27E85FC, 1);
    }
    sub_006006D0();
    if (field<uint8_t>(in_edi, 0xe8) != 0) goto L_0078BDA5;
    if (eax_unk == 0) {
        if (field<uint8_t>(g_00EC2A08, 0x4) != 0) goto L_0078BD9B;
        field<uint32_t>(in_edi, 0xb8) = (field<uint32_t>(g_00EC2A08, 0x4) - field<uint32_t>(g_00EC2A08, 0x4) & 0xFFFFFFFC) + 4;
    } else {
        field<uint32_t>(in_edi, 0xb8) = 1;
    }
    if (field<uint8_t>(in_edi, 0xe2) == 0) {
        if (field<uint8_t>(in_edi, 0xb0) == 0) goto L_0078BE67;
        field<uint8_t>(in_edi, 0xe2) = 1;
        field<uint8_t>(in_edi, 0xe5) = 0;
        if (g_00EAEE58 == 0) {
            if (field<uint32_t>(g_00EAEE58, 0x3c) != 0x30) goto L_0078BDE8;
            field<uint32_t>(in_edi, 0xd4) = 1;
        } else {
            field<uint32_t>(in_edi, 0xd4) = 0;
        }
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x14), gmem<uint32_t>(field<uint32_t>(in_edi, 0xd4) * 4 + 0xA9C4E8), 1);
        t50 = field<uint32_t>(in_edi, 0xd4);
        field<uint32_t>(in_edi, 0xd8) = 0;
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x14), gmem<uint32_t>(t50 * 4 + 0xA9C4F8), field<uint32_t>(in_edi, 0xb8));
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x14), gmem<uint32_t>(field<uint32_t>(in_edi, 0xd4) * 8 + 0xA9C500), field<uint32_t>(in_edi, 0xc4));
        field<uint32_t>(in_edi, 0xb4) = 0;
    }
    return guest_undefined();
    L_0078BD60:;
    L_0078BD9B:;
    L_0078BDA5:;
    L_0078BDE8:;
    L_0078BE67:;
}
    }
}
