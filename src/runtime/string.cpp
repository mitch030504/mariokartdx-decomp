// ---------------------------------------------------------------------------
// string.cpp - reconstructed runtime sources, group "string" (12 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/string.h"
namespace mkdx {
    namespace runtime {
// 0x004605E0 - string_record_assign_004605E0
// @lift 004605E0
// @this ecx
// @branches 15
// @indirect 0
// @calls 00460BD0, 00429D30, 00830CA0, 00836AD0, 004047D0, 00461390, 00461080, 008C68A1
uint32_t string_record_assign_004605E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a4, uint32_t a5)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r64;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r65;
    uint32_t __sf__ = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t67;
    uint32_t r71;
    uint32_t _ct;
    uint32_t r73;
    uint32_t r75;
    uint32_t t77;
    uint32_t t79;
    uint32_t t82;
    uint32_t r84 = guest_undefined();
    uint32_t v_m18;
    uint32_t g_exceptionList;
    uint32_t v_m44;
    uint32_t v_m8;
    uint32_t v_m40;
    uint32_t t66 = guest_undefined();
    uint32_t t68 = guest_undefined();
    uint32_t t69 = guest_undefined();
    (void)a6;
    (void)a0;
    v_m18 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m44 = self;
    v_m8 = 0;
    r64 = sub_00460BD0(self, frame + 8, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m40 = r64;
    if (r64 == gmem<uint32_t>(self + 0x10 + 4)) {
        if (gmem<uint32_t>(eax_unk + 12 + 0x14) < 0x10) goto L_0046063F;
        L_0046063F:;
        if (a4 < ebx_unk) goto L_00460648;
        L_00460648:;
        if (a5 >= 0x10) goto L_00460653;
        L_00460653:;
        r65 = sub_00429D30(eax_unk, edi_unk);
        if ((r65 & r65) == 0) {
            if (a4 < ebx_unk) {
            }
        }
        if (((uint8_t)(eax_unk & 0xFFFFFF00 | __sf__ & 0xFF) & (uint8_t)(eax_unk & 0xFFFFFF00 | __sf__ & 0xFF)) != 0) goto L_00460685;
    } else {
        field<uint32_t>(ebp_unk, 0xffffffc8) = gmem<uint32_t>(self + 0x10 + 4);
    }
    if (gmem<uint32_t>(eax_unk) == field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffc0), 0x14)) {
        if (field<uint32_t>(ebp_unk, 0x1c) >= 0x10) {
            t67 = field<uint32_t>(ebp_unk, 0x8);
            --g_00EAF02C;
            invoke(g_00943480, t67);
        }
    } else {
        r71 = sub_00830CA0(0x144);
        if ((r71 & r71) == 0) {
            sub_00836AD0(eax_unk);
        }
        if (field<uint32_t>(ebp_unk, 0x1c) >= 0x10) goto L_004606E9;
        L_004606E9:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 12);
        r73 = invoke(_ct, eax_unk);
        if (((uint8_t)r73 & (uint8_t)r73) != 0) {
            field<uint32_t>(ebp_unk, 0xffffffe0) = 15;
            field<uint32_t>(ebp_unk, 0xffffffdc) = 0;
            field<uint8_t>(ebp_unk, 0xffffffcc) = 0;
            sub_004047D0(ebp_unk - 0x34, ebp_unk + 8, 0, 0xFFFFFFFF);
            field<uint32_t>(ebp_unk, 0xffffffe8) = edi_unk;
            field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
            r75 = sub_00461390(self + 0x10, ebp_unk - 0x34);
            sub_00461080(self + 0x10, ebp_unk - 0x44, r75);
            if (field<uint32_t>(ebp_unk, 0xffffffe0) >= 0x10) {
                t77 = field<uint32_t>(ebp_unk, 0xffffffcc);
                --g_00EAF02C;
                invoke(g_00943480, t77);
            }
            if (field<uint32_t>(ebp_unk, 0x1c) >= 0x10) {
                t79 = field<uint32_t>(ebp_unk, 0x8);
                --g_00EAF02C;
                invoke(g_00943480, t79);
            }
            goto L_0046078C;
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk));
        invoke(_ct, 1);
        if (field<uint32_t>(ebp_unk, 0x1c) >= 0x10) {
            t82 = field<uint32_t>(ebp_unk, 0x8);
            --g_00EAF02C;
            invoke(g_00943480, t82);
        }
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xffffffec) ^ ebp_unk);
    L_00460685:;
    L_0046078C:;
}
// 0x0046ED10 - string_array9_default_init_0046ED10
// @lift 0046ED10
// @branches 0
// @indirect 0
uint32_t string_array9_default_init_0046ED10(uint32_t in_eax)
{
    field<uint32_t>(in_eax, 0x14) = 0;
    field<uint32_t>(in_eax, 0x18) = 15;
    field<uint8_t>(in_eax, 0x4) = 0;
    field<uint32_t>(in_eax, 0x34) = 15;
    field<uint32_t>(in_eax, 0x30) = 0;
    field<uint8_t>(in_eax, 0x20) = 0;
    field<uint32_t>(in_eax, 0x50) = 15;
    field<uint32_t>(in_eax, 0x4c) = 0;
    field<uint8_t>(in_eax, 0x3c) = 0;
    field<uint32_t>(in_eax, 0x6c) = 15;
    field<uint32_t>(in_eax, 0x68) = 0;
    field<uint8_t>(in_eax, 0x58) = 0;
    field<uint32_t>(in_eax, 0x88) = 15;
    field<uint32_t>(in_eax, 0x84) = 0;
    field<uint8_t>(in_eax, 0x74) = 0;
    field<uint32_t>(in_eax, 0xa4) = 15;
    field<uint32_t>(in_eax, 0xa0) = 0;
    field<uint8_t>(in_eax, 0x90) = 0;
    field<uint32_t>(in_eax, 0xc0) = 15;
    field<uint32_t>(in_eax, 0xbc) = 0;
    field<uint8_t>(in_eax, 0xac) = 0;
    field<uint32_t>(in_eax, 0x110) = 15;
    field<uint32_t>(in_eax, 0x10c) = 0;
    field<uint8_t>(in_eax, 0xfc) = 0;
    field<uint32_t>(in_eax, 0x1d0) = 0;
    field<uint32_t>(in_eax, 0x1d4) = 0;
    field<uint32_t>(in_eax, 0x1d8) = 0;
    return in_eax;
}
// 0x0046F630 - string_triple_dtor_c
// @lift 0046F630
// @branches 5
// @indirect 0
uint32_t string_triple_dtor_c(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t31;
    uint32_t t33;
    uint32_t t35;
    uint32_t t37;
    uint32_t t39;
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x84) >= 0x10) {
        t31 = field<uint32_t>(in_esi, 0x70);
        --g_00EAF02C;
        invoke(g_00943480, t31);
    }
    field<uint32_t>(in_esi, 0x84) = 15;
    field<uint32_t>(in_esi, 0x80) = 0;
    field<uint8_t>(in_esi, 0x70) = 0;
    if (field<uint32_t>(in_esi, 0x68) >= 0x10) {
        t33 = field<uint32_t>(in_esi, 0x54);
        --g_00EAF02C;
        invoke(g_00943480, t33);
    }
    field<uint32_t>(in_esi, 0x68) = 15;
    field<uint32_t>(in_esi, 0x64) = 0;
    field<uint8_t>(in_esi, 0x54) = 0;
    if (field<uint32_t>(in_esi, 0x4c) >= 0x10) {
        t35 = field<uint32_t>(in_esi, 0x38);
        --g_00EAF02C;
        invoke(g_00943480, t35);
    }
    field<uint32_t>(in_esi, 0x4c) = 15;
    field<uint32_t>(in_esi, 0x48) = 0;
    field<uint8_t>(in_esi, 0x38) = 0;
    if (field<uint32_t>(in_esi, 0x30) >= 0x10) {
        t37 = field<uint32_t>(in_esi, 0x1c);
        --g_00EAF02C;
        invoke(g_00943480, t37);
    }
    field<uint32_t>(in_esi, 0x30) = 15;
    field<uint32_t>(in_esi, 0x2c) = 0;
    field<uint8_t>(in_esi, 0x1c) = 0;
    if (field<uint32_t>(in_esi, 0x14) >= 0x10) {
        t39 = gmem<uint32_t>(in_esi);
        --g_00EAF02C;
        invoke(g_00943480, t39);
    }
    field<uint32_t>(in_esi, 0x10) = 0;
    field<uint32_t>(in_esi, 0x14) = 15;
    in_esi = 0;
    return 0;
}
// 0x0047BCE0 - string_find_char_0047BCE0
// @lift 0047BCE0
// @this ecx
// @branches 9
// @indirect 0
// @calls 00429D30
uint32_t string_find_char_0047BCE0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r10;
    uint32_t r11;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r12;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if ((a2 & a2) == 0) {
        if (in_eax <= field<uint32_t>(a0, 0x10)) goto L_0047BD6C;
    }
    if (eax_unk < field<uint32_t>(a0, 0x10)) {
        if (a2 > field<uint32_t>(a0, 0x10) - eax_unk) goto L_0047BD66;
        if (field<uint32_t>(a0, 0x14) < 0x10) goto L_0047BD13;
        L_0047BD13:;
        r10 = invoke(g_00943440, ecx_unk + eax_unk * 1, gmem<uint8_t>(a1), field<uint32_t>(a0, 0x10) - eax_unk + (1 - a2));
        if ((r10 & r10) == 0) goto L_0047BD66;
        do {
            r11 = sub_00429D30(a1, a2);
            if ((r11 & r11) == 0) goto L_0047BD70;
            r12 = invoke(g_00943440, esi_unk + 1, gmem<uint8_t>(a1), edi_unk + (ebx_unk - esi_unk) * 1 - 1);
        } while ((r12 & r12) != 0);
    }
    L_0047BD6C:;
    return 0;
    L_0047BD70:;
    if (field<uint32_t>(a0, 0x14) < 0x10) goto L_0047BD7B;
    L_0047BD7B:;
    return esi_unk - ecx_unk;
    L_0047BD66:;
}
// 0x004BAA80 - string_slot_reset
// @lift 004BAA80
// @this ecx
// @branches 2
// @indirect 0
// @calls 004BA980, 00830CA0, 008C6F7E, 00404BA0
uint32_t string_slot_reset(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r20;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m8;
    (void)a0;
    v_m8 = 0;
    v_m8 = 0;
    sub_004BA980(frame - 4, 0, frame - 4, in_esi, in_ebx, self, a5);
    r20 = sub_00830CA0(1);
    sub_008C6F7E(r20, 0, 1);
    sub_004BA980(r20, frame - 4);
    field<uint32_t>(in_edi, 0x14) = 15;
    field<uint32_t>(in_edi, 0x10) = 0;
    in_edi = 0;
    do {
    } while (((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) & (uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF)) != 0);
    sub_00404BA0(in_edi, esi_unk, eax_unk - edx_unk);
    if ((esi_unk & esi_unk) != 0) {
        --g_00EAF02C;
        invoke(g_00943480, esi_unk);
    }
    return in_edi;
}
// 0x005F4440 - string_and_string_array_dtor_005F4440
// @lift 005F4440
// @this ecx
// @branches 2
// @indirect 0
// @calls 005F4BA0
uint32_t string_and_string_array_dtor_005F4440(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t t16;
    uint32_t v_m8 = guest_undefined();
    uint32_t t19;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a3;
    if (field<uint32_t>(in_esi, 0x24) >= 0x10) {
        t16 = field<uint32_t>(in_esi, 0x10);
        --g_00EAF02C;
        invoke(g_00943480, t16);
    }
    field<uint32_t>(in_esi, 0x24) = 15;
    field<uint32_t>(in_esi, 0x20) = 0;
    field<uint8_t>(in_esi, 0x10) = 0;
    if (gmem<uint32_t>(in_esi) != 0) {
        sub_005F4BA0(v_m8, field<uint32_t>(in_esi, 0x4), v_m8);
        t19 = gmem<uint32_t>(in_esi);
        --g_00EAF02C;
        invoke(g_00943480, t19);
    }
    in_esi = 0;
    field<uint32_t>(in_esi, 0x4) = 0;
    field<uint32_t>(in_esi, 0x8) = 0;
    return 0;
}
// 0x005F4C20 - string_double_dtor
// @lift 005F4C20
// @branches 2
// @indirect 0
uint32_t string_double_dtor(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t9;
    uint32_t t11;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x30) >= 0x10) {
        t9 = field<uint32_t>(in_esi, 0x1c);
        --g_00EAF02C;
        invoke(g_00943480, t9);
    }
    field<uint32_t>(in_esi, 0x30) = 15;
    field<uint32_t>(in_esi, 0x2c) = 0;
    field<uint8_t>(in_esi, 0x1c) = 0;
    if (field<uint32_t>(in_esi, 0x14) >= 0x10) {
        t11 = gmem<uint32_t>(in_esi);
        --g_00EAF02C;
        invoke(g_00943480, t11);
    }
    field<uint32_t>(in_esi, 0x14) = 15;
    field<uint32_t>(in_esi, 0x10) = 0;
    in_esi = 0;
    return 0;
}
// 0x00706B70 - string_member_release_00706B70
// @lift 00706B70
// @branches 1
// @indirect 0
uint32_t string_member_release_00706B70(uint32_t in_esi)
{
    uint32_t t5;
    if (field<uint32_t>(in_esi, 0x24) >= 0x10) {
        t5 = field<uint32_t>(in_esi, 0x10);
        --g_00EAF02C;
        invoke(g_00943480, t5);
    }
    field<uint32_t>(in_esi, 0x24) = 15;
    field<uint32_t>(in_esi, 0x20) = 0;
    field<uint8_t>(in_esi, 0x10) = 0;
    return 0;
}
// 0x00834E00 - string_buffer_release
// @lift 00834E00
// @this ecx
// @branches 2
// @indirect 0
// @calls 00835320
uint32_t string_buffer_release(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t v_m8 = guest_undefined();
    uint32_t t12;
    uint32_t t14;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(in_esi, 0x20) != 0) {
        sub_00835320(v_m8, field<uint32_t>(in_esi, 0x24), v_m8);
        t12 = field<uint32_t>(in_esi, 0x20);
        --g_00EAF02C;
        invoke(g_00943480, t12);
    }
    field<uint32_t>(in_esi, 0x20) = 0;
    field<uint32_t>(in_esi, 0x24) = 0;
    field<uint32_t>(in_esi, 0x28) = 0;
    if (field<uint32_t>(in_esi, 0x18) >= 0x10) {
        t14 = field<uint32_t>(in_esi, 0x4);
        --g_00EAF02C;
        invoke(g_00943480, t14);
    }
    field<uint32_t>(in_esi, 0x14) = 0;
    field<uint32_t>(in_esi, 0x18) = 15;
    field<uint8_t>(in_esi, 0x4) = 0;
    return 0;
}
// 0x00850650 - string_reset_small
// @lift 00850650
// @this ecx
// @branches 6
// @indirect 0
// @calls 00404BA0, 0047BCE0, 00850780, 008C68A1
uint32_t string_reset_small(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    uint32_t r29;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r32 = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m38;
    uint32_t v_m34;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m30;
    uint32_t v_m8;
    (void)d0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m38 = self;
    v_m34 = a0;
    v_m1C = 15;
    v_m20 = 0;
    v_m30 = 0;
    do {
    } while ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
    sub_00404BA0(frame - 0x2C, a1, eax_unk - (a1 + 1));
    v_m8 = 0;
    r26 = sub_0047BCE0(frame - 0x2C, 0x9B2A28, 1);
    if (r26 != 0xFFFFFFFF) {
        r27 = sub_0047BCE0(frame - 0x2C, 0x9B2A08, 1);
        if (r27 == 0xFFFFFFFF) goto L_008506F2;
    }
    r28 = sub_0047BCE0(frame - 0x2C, frame - 0x2C, 0x9BA2F0, 1);
    if (r28 == 0xFFFFFFFF) goto L_0085070C;
    L_0085070C:;
    r29 = sub_0047BCE0(frame - 0x2C, 0xA1146C, 1);
    if (r29 == 0xFFFFFFFF) goto L_00850726;
    L_00850726:;
    sub_00850780(esi_unk, a2);
    if (0) {
        --g_00EAF02C;
        invoke(g_00943480, 0);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_008506F2:;
}
// 0x00850B00 - string_triple_dtor
// @lift 00850B00
// @branches 3
// @indirect 0
// @calls 004047D0, 00850BE0
uint32_t string_triple_dtor(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a5)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t24;
    uint32_t t26;
    uint32_t eax_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    (void)a5;
    g_exceptionList = frame - 12;
    v_m8 = 1;
    do {
        field<uint32_t>(ebp_unk, 0xfffffff0) = esp_unk - 0x1C;
        gmem<uint32_t>(esp_unk - 0x1C + 0x14) = 15;
        gmem<uint32_t>(esp_unk - 0x1C + 0x10) = 0;
        gmem<uint8_t>(esp_unk - 0x1C) = 0;
        sub_004047D0(esp_unk - 0x1C, ebp_unk + 0x24, 0, 0xFFFFFFFF);
        field<uint32_t>(ebp_unk, 0xffffffec) = esp_after_call16 - 0x1C;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
        gmem<uint32_t>(esp_after_call16 - 0x1C + 0x14) = 15;
        gmem<uint32_t>(esp_after_call16 - 0x1C + 0x10) = 0;
        gmem<uint8_t>(esp_after_call16 - 0x1C) = 0;
        sub_004047D0(esp_after_call16 - 0x1C, ebp_unk + 8, 0, 0xFFFFFFFF);
        field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
        sub_00850BE0(esi_unk);
    } while (esi_unk + 1 < 2);
    if (field<uint32_t>(ebp_unk, 0x1c) >= 0x10) {
        t24 = field<uint32_t>(ebp_unk, 0x8);
        --g_00EAF02C;
        invoke(g_00943480, t24);
    }
    field<uint32_t>(ebp_unk, 0x1c) = 15;
    field<uint32_t>(ebp_unk, 0x18) = 0;
    field<uint8_t>(ebp_unk, 0x8) = 0;
    if (field<uint32_t>(ebp_unk, 0x38) >= 0x10) {
        t26 = field<uint32_t>(ebp_unk, 0x24);
        --g_00EAF02C;
        invoke(g_00943480, t26);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x008A8EA0 - string_exception_unwind
// @lift 008A8EA0
// @this ecx
// @branches 2
// @indirect 0
// @calls 008A8F55, 004047D0
uint32_t string_exception_unwind(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r22 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m8;
    uint32_t t25 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    g_exceptionList = frame - 12;
    v_m14 = frame - 44;
    v_m18 = a1;
    v_m8 = 0;
    L_008A8ED8:;
    if (edi_unk == field<uint32_t>(ebp_unk, 0x8)) {
    return sub_008A8F55();
    }
    field<uint32_t>(ebp_unk, 0xffffffe8) = esi_unk;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    if (esi_unk != 0) {
        field<uint32_t>(esi_unk, 0x14) = 15;
        field<uint32_t>(esi_unk, 0x10) = 0;
        esi_unk = 0;
        sub_004047D0(esi_unk, edi_unk, 0, 0xFFFFFFFF);
        field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
        gmem<uint32_t>(esi_unk + 0x1C + 0x14) = 15;
        gmem<uint32_t>(esi_unk + 0x1C + 0x10) = 0;
        field<uint8_t>(esi_unk, 0x1c) = 0;
        sub_004047D0(esi_unk + 0x1C, edi_unk + 0x1C, 0, 0xFFFFFFFF);
        field<uint32_t>(esi_unk, 0x38) = field<uint32_t>(edi_unk, 0x38);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    field<uint32_t>(ebp_unk, 0xc) = esi_unk + 0x3C;
    goto L_008A8ED8;
}
    }
}
