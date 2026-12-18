// ---------------------------------------------------------------------------
// testmode.cpp - reconstructed glue sources, group "testmode" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/testmode.h"
namespace mkdx {
    namespace glue {
// 0x00803800 - testmode_update_check_00803800
// symbol-map: likely
// Runs the test-mode update check: version compare plus the clTestModeMenuUpDateCheck helpers.
// @lift 00803800
// @branches 5
// @indirect 1
// @calls 008033D0, 00401460, 00803760, 008C68A1
uint32_t testmode_update_check_00803800(uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r22;
    uint32_t r23;
    uint32_t r24;
    uint32_t v_m44;
    uint32_t r25;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    r22 = sub_008033D0();
    if ((uint8_t)r22 != 0) {
        r23 = sub_00401460(g_00EC29FC);
        if ((uint8_t)r23 == 0) {
            if (gmem<uint8_t>(g_00EC29FC) != 0) {
                r24 = invoke(field<uint32_t>(field<uint32_t>(g_00EC29FC, 0x4), 0x4c), field<uint32_t>(g_00EC29FC, 0x4), frame - 0x40);
                if ((uint8_t)(r24 & 0xFFFFFF00 | v_m44 == 2 & 0xFF) != 0) goto L_00803865;
            }
            r25 = sub_00803760();
            if ((uint8_t)r25 != 0) goto L_00803865;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
        }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    }
    return sub_008C68A1(g_00A57ABC);
    L_00803865:;
}
// 0x00807380 - testmode_menu_repeat_prev_00807380
// symbol-map: likely
// Auto-repeat predicate for the previous/up menu direction: held bit 5 repeats after 20 frames
//   every 3 frames.
// @lift 00807380
// @branches 2
// @indirect 0
uint32_t testmode_menu_repeat_prev_00807380(uint32_t d0)
{
    int64_t _n;
    int32_t _d;
    if ((int32_t)field<uint32_t>(d0, 0x8) > 0x14) {
        _n = (field<uint32_t>(d0, 0x8) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(d0, 0x8);
        if (_n % _d == 0) goto L_008073AE;
    }
    L_008073AE:;
    return guest_undefined();
}
// 0x008073B0 - testmode_menu_repeat_next_008073B0
// symbol-map: likely
// Auto-repeat predicate for the next/down menu direction: held bit 6 repeats after 20 frames
//   every 3 frames.
// @lift 008073B0
// @branches 2
// @indirect 0
uint32_t testmode_menu_repeat_next_008073B0(uint32_t d0)
{
    int64_t _n;
    int32_t _d;
    if ((int32_t)field<uint32_t>(d0, 0xc) > 0x14) {
        _n = (field<uint32_t>(d0, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(d0, 0xc);
        if (_n % _d == 0) goto L_008073DE;
    }
    L_008073DE:;
    return guest_undefined();
}
// 0x008625C0 - testmode_online_panel_alloc_008625C0
// symbol-map: likely
// allocates the two dword arrays for the test-mode online panel object
// @lift 008625C0
// @this ecx
// @branches 12
// @indirect 0
// @calls 00830CA0, 005E3E10, 00862700
uint32_t testmode_online_panel_alloc_008625C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1, uint32_t a2)
{
    uint32_t __of__ = guest_undefined();
    uint32_t r69;
    uint32_t r71;
    uint32_t ebx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t73;
    uint32_t t75;
    uint32_t t77;
    int64_t _p;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    gmem<uint32_t>(a1) = a2;
    if (field<uint32_t>(a2, 0x40) > 0) {
        _p = field<uint32_t>(a2, 0x40) * 4;
        r69 = sub_00830CA0(0 - (__of__ & 0xFF) | _p, 0 - (__of__ & 0xFF) | _p);
        field<uint32_t>(a1, 0x100) = r69;
        _p = field<uint32_t>(a2, 0x40) * 4;
        r71 = sub_00830CA0(_p, _p);
        field<uint32_t>(a1, 0x108) = r71;
        if ((int32_t)field<uint32_t>(a2, 0x40) <= 0) goto L_00862667;
        do {
            if ((field<uint32_t>(ebx_unk, 0x44) & c << 1) == 0) {
                goto L_00862640;
                do {
                } while ((op_rol(c, eax_unk, 1, 4) & edi_unk) == 0);
            }
            t73 = field<uint32_t>(ebp_unk, 0x10);
            gmem<uint32_t>(field<uint32_t>(a1, 0x100) + edx_unk * 4) = ecx_unk;
            gmem<uint32_t>(field<uint32_t>(a1, 0x108) + edx_unk * 4) = 0;
        } while ((int32_t)(edx_unk + 1) < (int32_t)field<uint32_t>(t73, 0x40));
    }
    t75 = gmem<uint32_t>(gmem<uint32_t>(a1) + 8);
    field<uint32_t>(a1, 0x4) = gmem<uint32_t>(gmem<uint32_t>(a1) + 8);
    if ((int32_t)t75 >= 0) {
        t77 = field<uint32_t>(ebp_unk, 0x8);
        field<uint32_t>(a1, 0xc) = 1;
        field<uint32_t>(a1, 0x8) = _p + field<uint32_t>(t77, 0x370);
        if (ebp_unk + 12 >= gmem<uint32_t>((c << eax_unk) + field<uint32_t>(t77, 0x3c0) + 4)) {
            if (gmem<uint32_t>(edi_unk) > ebp_unk + 12) goto L_008626D0;
            field<uint32_t>(ebp_unk, 0x10) = (int32_t)c >> ebp_unk + 12 - edx_unk;
            if (ecx_unk == field<uint32_t>(edi_unk, 0x8)) {
                sub_005E3E10();
            }
            if (field<uint32_t>(edi_unk, 0x4) == 0) goto L_008626E5;
            gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + eax_unk * 4);
        } else {
            if (ecx_unk == field<uint32_t>(edi_unk, 0x8)) {
                sub_005E3E10();
            }
            if (field<uint32_t>(edi_unk, 0x4) == 0) goto L_008626E5;
            gmem<uint32_t>(eax_unk) = a1;
        }
        field<uint32_t>(edi_unk, 0x4) += 4;
    }
    return sub_00862700(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x8), a1, ebx_unk, field<uint32_t>(ebp_unk, 0x14));
    L_00862640:;
    L_00862667:;
    L_008626D0:;
    L_008626E5:;
}
    }
}
