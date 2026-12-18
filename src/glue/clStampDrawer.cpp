// ---------------------------------------------------------------------------
// clStampDrawer.cpp - reconstructed glue sources, group "clStampDrawer" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clStampDrawer.h"
#include "mkdx/glue/result.h"
#include "mkdx/glue/subobject.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007F4860 - clStampDrawer__vtable_init_007F4860
// symbol-map: class clStampDrawer, confirmed, stdcall, 4 args
// installs the clStampDrawer vtable 0xa0971c (constructor/destructor)
// @lift 007F4860
// @this ecx
// @branches 9
// @indirect 2
// @calls 005E5CB0, 007D2BC0, 007BCA40
uint32_t sub_007F4860(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t69;
    uint32_t t72;
    uint32_t t74;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0xA0971C;
    v_m8 = 0;
    if (field<uint32_t>(a0, 0x5b8) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x5b8) = 0;
    }
    if (field<uint32_t>(a0, 0x5b4) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x5b4) = 0;
    }
    if (field<uint32_t>(a0, 0x5b0) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x5b0) = 0;
    }
    if (field<uint32_t>(a0, 0x4dc) != 0) {
        sub_007D2BC0(field<uint32_t>(a0, 0x4dc));
        t69 = field<uint32_t>(a0, 0x4dc);
        --g_00EAF02C;
        free(t69);
        field<uint32_t>(a0, 0x4dc) = 0;
    }
    if (field<uint32_t>(a0, 0x5bc) != 0) {
        sub_007BCA40(field<uint32_t>(a0, 0x5bc));
        t72 = field<uint32_t>(a0, 0x5bc);
        --g_00EAF02C;
        free(t72);
        field<uint32_t>(a0, 0x5bc) = 0;
    }
    t74 = field<uint32_t>(a0, 0x4);
    gmem<uint32_t>(a0) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t74 + t74 * 2) * 4) == a0) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(a0, 0x10);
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
    return guest_undefined();
}
// 0x007F4980 - clStampDrawer__vslot2_00A0971C
// symbol-map: class clStampDrawer, confirmed, thiscall, 4 args
// vtable slot 2 of clStampDrawer (RTTI vftable 0xa0971c)
// @lift 007F4980
// @this ecx
// @branches 2
// @indirect 0
// @calls 007BD0A0, 008314E0, 00831650, 00831F80, 00405160, 008324F0, 00410280, 0040F510, 007D3300, 007D49A0, 008C68A1
uint32_t clStampDrawer__vslot2_00A0971C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call39 = guest_undefined();
    uint32_t t61;
    uint32_t t62;
    uint32_t t63;
    uint32_t t64;
    uint32_t t65;
    uint32_t t66;
    uint32_t esp_after_call44 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t73;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    int64_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x1CC + 0x1C8) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x1CC;
    if (field<uint32_t>(self, 0x5bc) != 0) {
        sub_007BD0A0(self);
    }
    _fp0 = 0.0;
    field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
    _fp1 = g_00A17EFC;
    field<uint32_t>(esp_unk, 0x20) = f2u(_fp1);
    _fp2 = g_00A17EF8;
    field<uint32_t>(esp_unk, 0x24) = f2u(_fp2);
    field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
    _fp3 = g_00946780;
    field<uint32_t>(esp_unk, 0x14) = f2u(_fp3);
    _fp4 = g_00A17788;
    field<uint32_t>(esp_unk, 0x18) = f2u(_fp4);
    sub_008314E0(esp_unk + 0x28);
    sub_00831650();
    _fp0 = g_00A187C4;
    t61 = gmem<uint32_t>(esp_after_call39 + 0x20);
    gmem<uint32_t>(esp_after_call39 + 0x4C) = f2u(_fp0);
    t62 = gmem<uint32_t>(esp_after_call39 + 0x1C);
    t63 = gmem<uint32_t>(esp_after_call39 + 0x24);
    gmem<uint32_t>(esp_after_call39 + 0x2C) = t61;
    t64 = gmem<uint32_t>(esp_after_call39 + 0x14);
    gmem<uint32_t>(esp_after_call39 + 0x28) = t62;
    t65 = gmem<uint32_t>(esp_after_call39 + 0x10);
    gmem<uint32_t>(esp_after_call39 + 0x30) = t63;
    t66 = gmem<uint32_t>(esp_after_call39 + 0x18);
    gmem<uint32_t>(esp_after_call39 + 0x38) = t64;
    gmem<uint32_t>(esp_after_call39 + 0x34) = t65;
    gmem<uint32_t>(esp_after_call39 + 0x3C) = t66;
    sub_00831F80(esp_after_call39 + 0x28);
    _p = field<uint32_t>(g_00EAF4B0, 0xeec) * 0x1A8;
    sub_00405160(g_00EAF4B0);
    sub_008324F0(g_00EAF4B0);
    sub_00410280(0);
    sub_00410280(1);
    _fp0 = g_00992668;
    gmem<uint32_t>(esp_after_call44 + -8) = f2u(_fp0);
    sub_0040F510(1, ecx_clobber, 1);
    if (field<uint32_t>(self, 0x4dc) != 0) {
        _fp0 = a0;
        t73 = field<uint32_t>(self, 0x4dc);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_007D3300(t73, ecx_clobber);
        sub_007D49A0();
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x1d4) ^ esp_after_call0 + 12);
}
// 0x007F4BF0 - clStampDrawer__dtor_00A0971C
// symbol-map: class clStampDrawer, confirmed, thiscall, 4 args
// vtable slot 0 of clStampDrawer (RTTI vftable 0xa0971c)
// @lift 007F4BF0
// @this ecx
// @branches 1
// @indirect 1
// @calls 007F4860
uint32_t clStampDrawer__dtor_00A0971C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F4860(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
