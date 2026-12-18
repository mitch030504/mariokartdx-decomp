// ---------------------------------------------------------------------------
// range_error.cpp - reconstructed glue sources, group "range_error" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/range_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0074D358 - range_error__member_0074D358
// symbol-map: class range_error, likely, cdecl
// member of range_error inferred from its field signature (no role recovered)
// @lift 0074D358
// @branches 2
// @indirect 1
// @calls 0074D3C8, 0040FBB0, 0074D3B2
uint32_t range_error__member_0074D358(uint32_t in_ebx, uint32_t in_edi, uint32_t a1)
{
    uint32_t t24;
    uint32_t t26;
    (void)in_ebx;
    if (field<uint8_t>(in_edi, 0x4a) == 0) {
    return sub_0074D3C8(guest_undefined(), guest_undefined());
    }
    t24 = field<uint32_t>(a1, 0xffffffac);
    field<uint32_t>(field<uint32_t>(a1, 0xffffffac), 0x14) = 7;
    field<uint32_t>(t24, 0x10) = 0;
    gmem<uint16_t>(t24) = 0;
    sub_0040FBB0(t24, in_edi + 0x28, 0, 0xFFFFFFFF);
    if (field<uint32_t>(a1, 0xffffffe8) >= 8) {
        t26 = field<uint32_t>(a1, 0xffffffd4);
        --g_00EAF02C;
        free(t26);
    }
    field<uint32_t>(a1, 0xffffffe8) = 7;
    field<uint32_t>(a1, 0xffffffe4) = 0;
    return sub_0074D3B2(0);
}
// 0x0074D3C8 - range_error__vtable_init_0074D3C8
// symbol-map: class range_error, confirmed, cdecl
// installs the range_error vtable 0x9f42b0 (constructor/destructor)
// @lift 0074D3C8
// @branches 1
// @indirect 2
// @calls 008C6E44, 0074D35E
uint32_t sub_0074D3C8(uint32_t in_edi, uint32_t a0)
{
    field<uint32_t>(a0, 0xffffffb0) = 0x9F4264;
    imp__0exception_std_QAE_ABQBD_Z_5767(a0 - 0x64);
    field<uint32_t>(a0, 0xffffff9c) = 0x9F42B0;
    sub_008C6E44(a0 - 0x64, a0 - 0x64, 0xA32744);
    if (field<uint8_t>(in_edi, 0x4a) != 0) {
    return sub_0074D35E();
    }
    field<uint32_t>(a0, 0xffffffb0) = 0x9F4264;
    imp__0exception_std_QAE_ABQBD_Z_5767(a0 - 0x70, a0 - 0x50);
    field<uint32_t>(a0, 0xffffff90) = 0x9F42B0;
    sub_008C6E44(a0 - 0x70, a0 - 0x70, 0xA32744);
}
// 0x0074D3F1 - range_error__vtable_init_0074D3F1
// symbol-map: class range_error, confirmed, cdecl
// installs the range_error vtable 0x9f42b0 (constructor/destructor)
// @lift 0074D3F1
// @branches 1
// @indirect 1
// @calls 0074D35E, 008C6E44
uint32_t sub_0074D3F1(uint32_t in_edi, uint32_t a1)
{
    if (field<uint8_t>(in_edi, 0x4a) != 0) {
    return sub_0074D35E();
    }
    field<uint32_t>(a1, 0xffffffb0) = 0x9F4264;
    imp__0exception_std_QAE_ABQBD_Z_5767(a1 - 0x70, a1 - 0x50);
    field<uint32_t>(a1, 0xffffff90) = 0x9F42B0;
    sub_008C6E44(a1 - 0x70, a1 - 0x70, 0xA32744);
}
// 0x0074D430 - range_error__vtable_init_0074D430
// symbol-map: class range_error, confirmed, thiscall, 8 args
// installs the range_error vtable 0x9f42b0 (constructor/destructor)
// @lift 0074D430
// @this ecx
// @branches 18
// @indirect 7
// @calls 00428320, 00403860, 00404690, 008C68A1, 004047D0, 008C6E44
uint32_t sub_0074D430(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r62;
    uint32_t v_m50_unk = guest_undefined();
    uint32_t t64;
    uint32_t v_m60 = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m5C;
    uint32_t v_m54;
    uint32_t v_m58;
    uint32_t v_m50;
    uint32_t v_m38;
    uint32_t v_m3C;
    uint32_t v_m4C;
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m30;
    uint32_t v_m78;
    uint32_t v_m6C;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m5C = self;
    v_m54 = 0;
    v_m58 = a0;
    v_m50 = a1;
    v_m38 = 15;
    v_m3C = 0;
    v_m4C = 0;
    v_m8 = 0;
    v_m1C = 15;
    v_m20 = 0;
    v_m30 = 0;
    v_m8 = 1;
    v_m54 = a1;
    if (field<uint8_t>(d0, 0x48) == 0) {
        field<uint32_t>(d0, 0x44) = g_00EC5B6C;
    }
    sub_00428320(frame - 0x48, 8, 0);
    field<uint32_t>(d0, 0x4c) = 0;
    if (a1 != self) {
        do {
            if (0) goto L_0074D4CC;
            L_0074D4CC:;
            r62 = invoke(field<uint32_t>(field<uint32_t>(d0, 0x4), 0x14), d0 + 0x44, eax_unk, self, frame - 0x4C, esi_unk, esi_unk, frame - 0x5C);
            if (r62 < 0) goto L_0074D660;
            if (eax_unk <= 1) {
                if (eax_unk != 3) goto L_0074D660;
                if (v_m50_unk == self) goto L_0074D556;
                do {
                    sub_00428320(frame - 0x2C, 1, gmem<uint8_t>(eax_unk));
                    t64 = v_m50_unk + 2;
                    v_m50 = v_m50_unk + 2;
                } while (t64 != self);
            } else {
                if (esi_unk >= v_m60) {
                    sub_00403860(frame - 0x2C, esi_unk, v_m60 - esi_unk);
                } else {
                    if (0) goto L_0074D5E3;
                    sub_00428320(frame - 0x48, 8, 0);
                }
            }
            field<uint32_t>(d0, 0x4c) = (int32_t)c >> eax_unk - a1;
        } while (eax_unk != self);
    }
    field<uint32_t>(a0, 0x14) = 15;
    field<uint32_t>(a0, 0x10) = 0;
    gmem<uint8_t>(a0) = 0;
    sub_00404690(a0, frame - 0x2C);
    if (0) {
        --g_00EAF02C;
        free(0);
    }
    field<uint32_t>(ebp_unk, 0xffffffe8) = 15;
    field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
    L_0074D5AA:;
    field<uint8_t>(ebp_unk, 0xffffffd4) = 0;
    if (field<uint32_t>(ebp_unk, 0xffffffcc) >= 0x10) {
        L_0074D5B8:;
        --g_00EAF02C;
        free();
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_0074D5E3:;
    if (field<uint8_t>(d0, 0x49) != 0) {
        field<uint32_t>(a0, 0x14) = 15;
        field<uint32_t>(a0, 0x10) = 0;
        gmem<uint8_t>(a0) = 0;
        sub_004047D0(a0, d0 + 12, 0, 0xFFFFFFFF);
        if (0) {
            --g_00EAF02C;
            free(0);
        }
        field<uint32_t>(ebp_unk, 0xffffffe8) = 15;
        field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
        goto L_0074D5AA;
    }
    v_m54 = 0x9F4264;
    imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x74, frame - 0x50);
    v_m78 = 0x9F42B0;
    sub_008C6E44(frame - 0x74, 0xA32744);
    L_0074D660:;
    if (field<uint8_t>(d0, 0x49) != 0) {
        field<uint32_t>(a0, 0x14) = 15;
        field<uint32_t>(a0, 0x10) = 0;
        gmem<uint8_t>(a0) = 0;
        sub_004047D0(a0, d0 + 12, 0, 0xFFFFFFFF);
        if (0) {
            --g_00EAF02C;
            free(0, 0);
        }
        field<uint32_t>(ebp_unk, 0xffffffe8) = 15;
        field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
        field<uint8_t>(ebp_unk, 0xffffffd4) = 0;
        if (field<uint32_t>(ebp_unk, 0xffffffcc) < 0x10) goto L_0074D5C3;
        goto L_0074D5B8;
    }
    v_m54 = 0x9F4264;
    imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x68, frame - 0x50);
    v_m6C = 0x9F42B0;
    sub_008C6E44(frame - 0x68, frame - 0x68, 0xA32744);
    L_0074D556:;
    L_0074D5C3:;
}
// 0x0074D6F0 - range_error__vtable_init_0074D6F0
// symbol-map: class range_error, confirmed, thiscall, 4 args
// installs the range_error vtable 0x9f42b0 (constructor/destructor)
// @lift 0074D6F0
// @this ecx
// @branches 0
// @indirect 1
uint32_t sub_0074D6F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    (void)a0;
    imp__0exception_std_QAE_ABV01_Z_14a9(self);
    gmem<uint32_t>(self) = 0x9F42B0;
    return self;
}
    }
}
