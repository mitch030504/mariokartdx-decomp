// ---------------------------------------------------------------------------
// clHitHeightField.cpp - reconstructed glue sources, group "clHitHeightField" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clHitHeightField.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008572C0 - clHitHeightField__helper_008572C0
// symbol-map: class clHitHeightField, likely, cdecl
// helper used only by clHitHeightField methods (1/1 named callers)
// @lift 008572C0
// @branches 0
// @indirect 0
// @calls 008C6920
uint32_t sub_008572C0(uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    double _fp0;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    gmem<uint32_t>(in_esi) = 0;
    field<uint32_t>(in_esi, 0x4) = 0;
    field<uint32_t>(in_esi, 0x8) = 0;
    field<uint32_t>(in_esi, 0xc) = 0;
    sub_008C6920(in_esi + 0x10, 0x18, 2, 0x857330, 0x625D90, in_edi);
    _fp0 = 0.0;
    field<uint32_t>(in_esi, 0x48) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x44) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x40) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x54) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x50) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x4c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x58) = 0;
    field<uint32_t>(in_esi, 0x64) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x60) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x5c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x68) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x6c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x78) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x7c) = 0;
    field<uint32_t>(in_esi, 0x74) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x80) = 0;
    field<uint32_t>(in_esi, 0x84) = 0;
    field<uint32_t>(in_esi, 0x70) = f2u(_fp0);
    return in_esi;
}
// 0x00857330 - clHitHeightField__reset_vec3_00857330
// symbol-map: likely
// zeroes the three floats at +8/+0xC/+0x10 of the object
// @lift 00857330
// @this ecx
// @branches 0
// @indirect 0
uint32_t clHitHeightField__reset_vec3_00857330(uint32_t self)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(self, 0x10) = f2u(_fp0);
    field<uint32_t>(self, 0xc) = f2u(_fp0);
    field<uint32_t>(self, 0x8) = f2u(_fp0);
    return self;
}
// 0x008592D0 - clHitHeightField__vtable_init_008592D0
// symbol-map: class clHitHeightField, confirmed, stdcall, 4 args
// installs the clHitHeightField vtable 0xa11944 (constructor/destructor)
// @lift 008592D0
// @branches 0
// @indirect 0
// @calls 008572C0
uint32_t sub_008592D0(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0xA11944;
    sub_008572C0(guest_undefined(), guest_undefined(), g_00A57ABC ^ frame, in_edi, in_esi, g_exceptionList, 0x8F67C8, 0xFFFFFFFF, a1);
    _fp0 = 0.0;
    field<uint32_t>(a0, 0xcc) = f2u(_fp0);
    field<uint32_t>(a0, 0xc8) = f2u(_fp0);
    field<uint32_t>(a0, 0xc4) = f2u(_fp0);
    field<uint32_t>(a0, 0xc0) = f2u(_fp0);
    field<uint32_t>(a0, 0xbc) = f2u(_fp0);
    field<uint32_t>(a0, 0xb8) = f2u(_fp0);
    field<uint32_t>(a0, 0xb4) = f2u(_fp0);
    field<uint32_t>(a0, 0xb0) = f2u(_fp0);
    field<uint32_t>(a0, 0xac) = f2u(_fp0);
    field<uint32_t>(a0, 0xa8) = f2u(_fp0);
    field<uint32_t>(a0, 0xa4) = f2u(_fp0);
    field<uint32_t>(a0, 0xa0) = f2u(_fp0);
    field<uint32_t>(a0, 0x9c) = f2u(_fp0);
    field<uint32_t>(a0, 0x98) = f2u(_fp0);
    field<uint32_t>(a0, 0x94) = f2u(_fp0);
    field<uint32_t>(a0, 0x90) = f2u(_fp0);
    field<uint32_t>(a0, 0xc8) = f2u(_fp0);
    field<uint32_t>(a0, 0xc4) = f2u(_fp0);
    field<uint32_t>(a0, 0xc0) = f2u(_fp0);
    field<uint32_t>(a0, 0xbc) = f2u(_fp0);
    field<uint32_t>(a0, 0xb4) = f2u(_fp0);
    field<uint32_t>(a0, 0xb0) = f2u(_fp0);
    field<uint32_t>(a0, 0xac) = f2u(_fp0);
    field<uint32_t>(a0, 0xa8) = f2u(_fp0);
    field<uint32_t>(a0, 0xa0) = f2u(_fp0);
    field<uint32_t>(a0, 0x9c) = f2u(_fp0);
    field<uint32_t>(a0, 0x98) = f2u(_fp0);
    field<uint32_t>(a0, 0x94) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0xcc) = f2u(_fp1);
    field<uint32_t>(a0, 0xb8) = f2u(_fp1);
    field<uint32_t>(a0, 0xa4) = f2u(_fp1);
    field<uint32_t>(a0, 0x90) = f2u(_fp1);
    g_exceptionList = v_m10;
    return a0;
}
// 0x008593F0 - clHitHeightField__dtor_00A11944
// symbol-map: class clHitHeightField, confirmed, thiscall, 4 args
// vtable slot 0 of clHitHeightField (RTTI vftable 0xa11944)
// @lift 008593F0
// @this ecx
// @branches 1
// @indirect 1
// @calls 00857340, 00859200, 008C69E3
uint32_t clHitHeightField__dtor_00A11944(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    uint32_t v_m18;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA11944;
    v_m8 = 0;
    v_m18 = self + 4;
    v_m8 = 2;
    sub_00857340(self, g_00A57ABC ^ frame, in_edi, in_esi);
    v_m8 = 1;
    sub_00859200(self + 4 + 0x7C);
    v_m8 = 0;
    sub_008C69E3(self + 4 + 0x10, 0x18, 2, 0x625D90);
    gmem<uint32_t>(self) = 0xA11930;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
    }
}
