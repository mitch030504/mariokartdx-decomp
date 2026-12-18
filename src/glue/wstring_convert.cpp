// ---------------------------------------------------------------------------
// wstring_convert.cpp - reconstructed glue sources, group "wstring_convert" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/wstring_convert.h"
#include "mkdx/glue/Locimp.h"
#include "mkdx/glue/global.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0074CA10 - wstring_convert__vtable_init_0074CA10
// symbol-map: class wstring_convert, confirmed, stdcall, 4 args
// installs the wstring_convert vtable 0x9f42a4 (constructor/destructor)
// @lift 0074CA10
// @branches 2
// @indirect 0
// @calls 008B31C5, 008B307F, 008B2F71, 008B2F99, 00830CA0, 00429990, 008B3631, 00429A60, 0074D110
uint32_t sub_0074CA10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r29;
    uint32_t r30;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r33;
    uint32_t r35;
    uint32_t edx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a3;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0x9F42A4;
    r29 = sub_008B31C5(g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    field<uint32_t>(a0, 0x8) = r29;
    r30 = sub_008B307F();
    sub_008B2F71(frame - 0x10, 0);
    if (field<uint32_t>(r30, 0x4) < 0xFFFFFFFF) {
        field<uint32_t>(esi_unk, 0x4) = eax_unk + 1;
    }
    sub_008B2F99(frame - 0x10);
    v_m8 = 0;
    field<uint32_t>(a0, 0x20) = 15;
    field<uint32_t>(a0, 0x1c) = 0;
    field<uint8_t>(a0, 0xc) = 0;
    field<uint32_t>(a0, 0x3c) = 7;
    field<uint32_t>(a0, 0x38) = 0;
    field<uint16_t>(a0, 0x28) = 0;
    field<uint16_t>(a0, 0x48) = 0;
    field<uint8_t>(a0, 0x4a) = 0;
    r33 = sub_00830CA0(0x10);
    v_m14 = r33;
    if (r33 == 0) {
        field<uint32_t>(esi_unk, 0x4) = 0;
        v_m8 = 4;
        gmem<uint32_t>(esi_unk) = 0x944A78;
        sub_00429990(frame - 0x34, 0x9F42A8);
        r35 = sub_008B3631();
        field<uint32_t>(esi_unk, 0x8) = r35;
        field<uint32_t>(esi_unk, 0xc) = edx_clobber;
        sub_00429A60(frame - 0x34);
        gmem<uint32_t>(esi_unk) = 0x9F4280;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_0074D110(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
}
// 0x0074CB10 - wstring_convert__vtable_init_0074CB10
// symbol-map: class wstring_convert, confirmed, thiscall
// installs the wstring_convert vtable 0x9f42a4 (constructor/destructor)
// @lift 0074CB10
// @this ecx
// @branches 6
// @indirect 3
// @calls 008B2F71, 008B2F99
uint32_t sub_0074CB10(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>(self) = 0x9F42A4;
    if (field<uint32_t>(self, 0x3c) >= 8) {
        --g_00EAF02C;
        free(self);
    }
    field<uint32_t>(self, 0x3c) = 7;
    field<uint32_t>(self, 0x38) = 0;
    field<uint16_t>(self, 0x28) = 0;
    if (field<uint32_t>(self, 0x20) >= 0x10) {
        --g_00EAF02C;
        free(0);
    }
    field<uint32_t>(self, 0x20) = 15;
    field<uint32_t>(self, 0x1c) = 0;
    field<uint8_t>(self, 0xc) = 0;
    if (field<uint32_t>(self, 0x8) != 0) {
        sub_008B2F71(frame - 4, 0);
        if (field<uint32_t>(field<uint32_t>(self, 0x8), 0x4) != 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x8), 0x4) >= 0xFFFFFFFF) goto L_0074CB95;
            --field<uint32_t>(field<uint32_t>(self, 0x8), 0x4);
        }
        sub_008B2F99(frame - 4);
        if ((~(0 - field<uint32_t>(esi_unk, 0x4) - (0 - field<uint32_t>(esi_unk, 0x4))) & esi_unk) == 0) goto L_0074CBB4;
        invoke(gmem<uint32_t>(gmem<uint32_t>(~(0 - field<uint32_t>(esi_unk, 0x4) - (0 - field<uint32_t>(esi_unk, 0x4))) & esi_unk)), 1);
    }
    return guest_undefined();
    L_0074CB95:;
    L_0074CBB4:;
}
// 0x0074E100 - wstring_convert__facet_init_0074E100
// symbol-map: likely
// Builds the locale facet table for the wstring conversion (operator_new + _Locimp init +
//   AAA538 table insert).
// @lift 0074E100
// @this ecx
// @branches 4
// @indirect 0
// @calls 00830CA0, 0074F800, 008B2F71, 008B2F99, 008B3C4F, 0074F790
uint32_t wstring_convert__facet_init_0074E100(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r25;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t27;
    uint32_t edi_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)a0;
    g_exceptionList = frame - 12;
    v_m14 = 0;
    r25 = sub_00830CA0(self, 0x20, g_00A57ABC ^ frame, in_edi, self, g_exceptionList, 0x8F4EFB, 0xFFFFFFFF, a4);
    v_m14 = r25;
    v_m8 = 0;
    if (r25 == 0) {
        sub_0074F800(guest_undefined(), guest_undefined(), guest_undefined(), eax_unk);
    }
    t27 = field<uint32_t>(ebp_unk, 0xc);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    gmem<uint32_t>(in_esi) = eax_unk;
    if (t27 != 0) {
        if (g_00AAA5B8 == 0) {
            sub_008B2F71(ebp_unk + 8, 0);
            if (g_00AAA5B8 == 0) {
                ++g_00AAA5A8;
                g_00AAA5B8 = g_00AAA5A8 + 1;
            }
            sub_008B2F99(ebp_unk + 8);
        }
        sub_008B3C4F(g_00AAA5B8, gmem<uint32_t>(in_esi), edi_unk, g_00AAA5B8);
        gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x10) = 0;
        sub_0074F790(gmem<uint32_t>(in_esi) + 0x18, 0x9B0DE4);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return in_esi;
}
    }
}
