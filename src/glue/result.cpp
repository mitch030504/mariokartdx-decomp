// ---------------------------------------------------------------------------
// result.cpp - reconstructed glue sources, group "result" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/result.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006BF870 - result_animation_helper_006BF870
// symbol-map: likely
// Result animation helper over fields +0x14..+0x8C.
// @lift 006BF870
// @this ecx
// @branches 2
// @indirect 1
uint32_t result_animation_helper_006BF870(uint32_t self)
{
    uint32_t edx_unk = guest_undefined();
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) != 0) {
        if (field<uint8_t>(self, 0x8c) != 0) goto L_006BF896;
        L_006BF896:;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14), edx_unk);
    }
    return guest_undefined();
}
// 0x006BF8A0 - result_animation_helper_006BF8A0
// symbol-map: likely
// Result animation helper over fields +0x20/+0x84..+0x8C.
// @lift 006BF8A0
// @branches 3
// @indirect 1
uint32_t result_animation_helper_006BF8A0(uint32_t in_eax)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    if (field<uint8_t>(in_eax, 0x8c) != 0) goto L_006BF8BE;
    L_006BF8BE:;
    r4 = invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x20), edx_unk);
    if ((uint8_t)r4 != 2) {
        if ((uint8_t)eax_unk == 4) goto L_006BF8D9;
        return 0;
    }
    return 1;
    L_006BF8D9:;
}
// 0x007BCA40 - result_anim_node_free
// symbol-map: likely
// destroys a result-animation node: releases its subobject via 007BD000 and frees the two
//   std::string members at +0x39C/+0x3B8
// @lift 007BCA40
// @branches 2
// @indirect 2
// @calls 007BD000
uint32_t result_anim_node_free(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t17;
    uint32_t t19;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    g_exceptionList = frame - 12;
    sub_007BD000(g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x91806C, 0xFFFFFFFF, a3);
    if (field<uint32_t>(a0, 0x3cc) >= 0x10) {
        t17 = field<uint32_t>(a0, 0x3b8);
        --g_00EAF02C;
        free(t17);
    }
    field<uint32_t>(a0, 0x3cc) = 15;
    field<uint32_t>(a0, 0x3c8) = 0;
    field<uint8_t>(a0, 0x3b8) = 0;
    if (field<uint32_t>(a0, 0x3b0) >= 0x10) {
        t19 = field<uint32_t>(a0, 0x39c);
        --g_00EAF02C;
        free(t19, t19);
    }
    field<uint32_t>(a0, 0x3b0) = 15;
    field<uint32_t>(a0, 0x3ac) = 0;
    field<uint8_t>(a0, 0x39c) = 0;
    g_exceptionList = v_m10;
    return guest_undefined();
}
// 0x007D2BC0 - result_reward_buffer_release
// symbol-map: likely
// releases a result-reward animation's resources: destroys the four slot objects, frees
//   buffers, unlinks the nine draw objects from the VFX cache and unwinds the 7-element array
//   at +0x60
// @lift 007D2BC0
// @branches 16
// @indirect 7
// @calls 00847CA0, 005E3A80, 008C69E3
uint32_t result_reward_buffer_release(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t63;
    uint32_t t65;
    uint32_t ebp_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r71;
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r74;
    uint32_t r78;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    if (field<uint32_t>(a0, 0x28) != 0) {
        do {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk + field<uint32_t>(a0, 0x28) * 1)) + 4));
            if (gmem<uint32_t>(esi_unk + field<uint32_t>(a0, 0x28) * 1) != 0) {
                if (gmem<uint32_t>(eax_unk) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(eax_unk)), 1);
                }
                gmem<uint32_t>(esi_unk + field<uint32_t>(a0, 0x28) * 1) = 0;
            }
        } while ((int32_t)(esi_unk + 4) < 0x10);
    }
    if (field<uint32_t>(a0, 0x2c) != 0) {
        t63 = field<uint32_t>(a0, 0x2c);
        --g_00EAF02C;
        free(t63);
        field<uint32_t>(a0, 0x2c) = 0;
    }
    if (field<uint32_t>(a0, 0x28) != 0) {
        t65 = field<uint32_t>(a0, 0x28);
        --g_00EAF02C;
        free(t65);
        field<uint32_t>(a0, 0x28) = 0;
    }
    if (field<uint32_t>(a0, 0x58) != 0) {
        invoke(field<uint32_t>(a0, 0x58), 1);
        field<uint32_t>(a0, 0x58) = 0;
    }
    if (field<uint32_t>(a0, 0x5c) != 0) {
        invoke(field<uint32_t>(a0, 0x5c), 1);
        field<uint32_t>(a0, 0x5c) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffff0) = a0 + 4;
    field<uint32_t>(ebp_unk, 0xffffffec) = 9;
    goto L_007D2C97;
    do {
        L_007D2C97:;
        if (gmem<uint32_t>(ebx_unk) != 0) {
            sub_00847CA0();
            --g_00EAF02C;
            free(esi_unk);
            gmem<uint32_t>(ebx_unk) = 0;
        }
        if (field<uint32_t>(ebx_unk, 0x30) != 0) {
            if (field<uint32_t>(ebx_unk, 0x6c) != 0) {
                r71 = sub_005E3A80();
                if ((uint8_t)r71 == 0) goto L_007D2CDD;
                field<uint32_t>(ebx_unk, 0x6c) = 0;
            }
            _d = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x4C);
            gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x48) + _n / _d * 4) |= c << 1;
            field<uint8_t>(ebx_unk, 0x9) = 0;
        }
        field<uint32_t>(ebp_unk, 0xfffffff0) += 4;
        --field<uint32_t>(ebp_unk, 0xffffffec);
    } while (field<uint32_t>(ebp_unk, 0xffffffec) - 1 != 0);
    if (field<uint32_t>(edi_unk, 0x10c) != 0) {
        if (field<uint32_t>(field<uint32_t>(edi_unk, 0x10c), 0x6c) != 0) {
            r74 = sub_005E3A80(field<uint32_t>(field<uint32_t>(edi_unk, 0x10c), 0x6c));
            if ((uint8_t)r74 == 0) goto L_007D2D2F;
            field<uint32_t>(field<uint32_t>(edi_unk, 0x10c), 0x6c) = 0;
        }
        _d = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x4C);
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x48) + _n / _d * 4) |= c << 1;
        field<uint8_t>(ebx_unk, 0x9) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r78 = sub_008C69E3(edi_unk + 0x60, 0x10, 7, 0x625D90);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r78;
    L_007D2CDD:;
    L_007D2D2F:;
}
    }
}
