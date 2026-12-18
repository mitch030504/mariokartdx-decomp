// ---------------------------------------------------------------------------
// alloc.cpp - reconstructed glue sources, group "alloc" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alloc.h"
#include "mkdx/glue/global.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00869460 - alloc_checked_00869460
// symbol-map: likely
// Allocation wrapper that reports a failed malloc with a message box and a display-mode reset.
// @lift 00869460
// @branches 8
// @indirect 12
// @calls 008C68A1, 00868EC0, 00836AD0
uint32_t alloc_checked_00869460(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r88;
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t arg2 = guest_undefined();
    uint32_t arg3 = guest_undefined();
    uint32_t t92;
    uint32_t r93;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t100;
    uint32_t t101 = guest_undefined();
    uint32_t r102;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t104;
    uint32_t t103 = guest_undefined();
    uint32_t r106;
    uint32_t t108;
    uint32_t t107 = guest_undefined();
    uint32_t r110;
    uint32_t v_mC;
    uint32_t v_m44;
    uint32_t v_m40;
    uint32_t v_m3C;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_mC = g_00A57ABC ^ frame;
    v_m44 = a0;
    v_m40 = g_00EAF4C0;
    L_00869490:;
    if (gmem<uint32_t>(eax_unk) != 0) {
        if ((int32_t)(esi_unk + 1) < 8) goto L_00869490;
    return sub_008C68A1(g_00A57ABC);
    }
    ++g_00EAF02C;
    v_m3C = esi_unk;
    r88 = malloc();
    if (r88 == 0) {
        ChangeDisplaySettingsW(arg0, arg1);
        sprintf(g_00EAF02C);
        MessageBoxA(arg0, arg1, arg2, arg3);
        L_00869515:;
        t92 = field<uint32_t>(g_00EAF4C0, 0x100);
        ++g_00EAF02C;
        gmem<uint32_t>(t92 + esi_unk * 4) = eax_unk;
        r93 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(0x144)));
        if (r93 != 0) goto L_008696AD;
        ChangeDisplaySettingsW(eax_unk, eax_unk);
        sprintf(0xEAB8A0, 0xA10178, 0x144, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        L_00869575:;
        gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(g_00EAF4C0, 0x100) + esi_unk * 4) + 0x90) = eax_unk;
        if (g_00EABAA8 != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 4));
            t100 = gmem<uint32_t>(g_00EABAA8);
            field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
            field<uint32_t>(ebp_unk, 0xffffffe8) = 0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0;
            field<uint32_t>(ebp_unk, 0xffffffcc) = 0x400;
            field<uint32_t>(ebp_unk, 0xffffffd0) = 0x400;
            field<uint32_t>(ebp_unk, 0xffffffd4) = 1;
            field<uint32_t>(ebp_unk, 0xffffffd8) = 1;
            field<uint32_t>(ebp_unk, 0xffffffe0) = 1;
            field<uint32_t>(ebp_unk, 0xffffffdc) = 0x2C;
            field<uint32_t>(ebp_unk, 0xffffffec) = 0x48;
            r102 = invoke(t101, g_00EABAA8, ebp_unk - 0x34, 0, edi_unk + 0x138);
            if ((int32_t)r102 < 0) goto L_00869682;
            t104 = gmem<uint32_t>(g_00EABAA8);
            field<uint32_t>(ebp_unk, 0xffffffa8) = 0x2E;
            field<uint32_t>(ebp_unk, 0xffffffac) = 4;
            field<uint32_t>(ebp_unk, 0xffffffb0) = 0;
            field<uint32_t>(ebp_unk, 0xffffffb4) = 1;
            r106 = invoke(t103, g_00EABAA8, gmem<uint32_t>(ebx_unk), ebp_unk - 0x58, edi_unk + 0x10C);
            if ((int32_t)r106 < 0) goto L_00869682;
            t108 = gmem<uint32_t>(g_00EABAA8);
            field<uint32_t>(ebp_unk, 0xffffffac) = 0x2D;
            field<uint32_t>(ebp_unk, 0xffffffb0) = 3;
            field<uint32_t>(ebp_unk, 0xffffffb4) = 0;
            r110 = invoke(t107, g_00EABAA8, gmem<uint32_t>(ebx_unk), ebp_unk - 0x54, edi_unk + 0x114);
            if (r110 < 0) goto L_00869682;
            field<uint32_t>(edi_unk, 0x13c) = 0x400;
            field<uint32_t>(edi_unk, 0x140) = 0x400;
            field<uint8_t>(edi_unk, 0x135) = 1;
        }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff8) ^ ebp_unk);
    }
    sub_00868EC0();
    goto L_00869515;
    L_008696AD:;
    sub_00836AD0(eax_unk);
    goto L_00869575;
    L_00869682:;
}
// 0x008734F0 - alloc_checked_008734F0
// symbol-map: likely
// Allocation wrapper that reports a failed malloc with a message box and a display-mode reset.
// @lift 008734F0
// @this ecx
// @branches 5
// @indirect 8
// @calls 008736B0, 008C6F7E
uint32_t alloc_checked_008734F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t __of__ = guest_undefined();
    uint32_t r38;
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t arg2 = guest_undefined();
    uint32_t arg3 = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r43;
    uint32_t t47;
    uint32_t v_m8;
    uint64_t _p;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = a0;
    do {
        _p = gmem<uint32_t>(ebx_unk) * 4;
        ++g_00EAF02C;
        r38 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(static_cast<size_t>(0 - (__of__ & 0xFF) | _p))));
        if (r38 == 0) {
            ChangeDisplaySettingsW(arg0, arg1);
            sprintf();
            MessageBoxA(arg0, arg1, arg2, arg3);
        }
        gmem<uint32_t>(v_m8_unk) = esi_unk;
        _p = gmem<uint32_t>(ebx_unk) * 4;
        ++g_00EAF02C;
        r43 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(static_cast<size_t>(0 - (__of__ & 0xFF) | _p))));
        if (r43 == 0) {
            ChangeDisplaySettingsW(arg0, arg1);
            sprintf();
            MessageBoxA(arg0, arg1, arg2, arg3);
        }
        t47 = v_m8_unk;
        field<uint32_t>(v_m8_unk, 0x18c) = esi_unk;
        v_m8 = t47 + 4;
    } while ((int32_t)(ebx_unk + 12) < 0x949214);
    sub_008736B0();
    if (a0 + 0x4A4 != a0 + 0x507) {
        sub_008C6F7E(a0 + 0x507 - (a0 + 0x4A4), a0 + 0x4A4, 0, a0 + 0x507 - (a0 + 0x4A4));
    }
    if (a0 + 0x507 != a0 + 0x56A) {
        sub_008C6F7E(a0 + 0x507, 0, a0 + 0x56A - (a0 + 0x507));
    }
    field<uint32_t>(a0, 0x56c) = 0;
    field<uint32_t>(a0, 0x570) = 0;
    return a0;
}
// 0x0089E560 - alloc_children_0xA8
// symbol-map: likely
// allocates two sub-objects and stores them at +0xA8/+0xAC, accounting them in [0xEC2B28]
// @lift 0089E560
// @branches 7
// @indirect 2
// @calls 008C6F7E
uint32_t alloc_children_0xA8(uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t r11;
    (void)in_esi;
    (void)a3;
    if ((int32_t)in_edi <= 0) {
        r10 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), in_edi + 0x10, 0);
        if (r10 == 0) goto L_0089E592;
        gmem<uint32_t>(eax_unk) = in_edi;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += in_edi;
    }
    field<uint32_t>(a0, 0xa8) = eax_unk;
    if ((int32_t)(in_edi * 4) <= 0) {
        r11 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), in_edi * 4 + 0x10, 0);
        if (r11 == 0) goto L_0089E5D7;
        gmem<uint32_t>(eax_unk) = in_edi * 4;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += in_edi * 4;
    }
    field<uint32_t>(a0, 0xac) = eax_unk;
    if (field<uint32_t>(a0, 0xa8) != 0) {
        sub_008C6F7E(a0, field<uint32_t>(a0, 0xa8), 0, in_edi);
    }
    if (field<uint32_t>(a0, 0xa8) != 0) {
        if (field<uint32_t>(a0, 0xac) == 0) goto L_0089E611;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0089E592:;
    L_0089E5D7:;
    L_0089E611:;
}
    }
}
