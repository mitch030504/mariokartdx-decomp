// ---------------------------------------------------------------------------
// clActorMagic.cpp - reconstructed glue sources, group "clActorMagic" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActorMagic.h"
#include "mkdx/glue/clActor.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0073ACE0 - clActorMagic__vtable_init_0073ACE0
// symbol-map: class clActorMagic, confirmed, thiscall
// installs the clActorMagic vtable 0x9f0634 (constructor/destructor)
// @lift 0073ACE0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00739B40, 0072EC90, 008C68A1
uint32_t sub_0073ACE0(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m58;
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m28;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m38;
    uint32_t v_m3C;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m4C;
    uint32_t v_m50;
    uint32_t v_m18;
    uint32_t v_m2C;
    uint32_t v_m40;
    uint32_t v_m54;
    double _fp0;
    double _fp1;
    (void)a1;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m58 = self;
    sub_00739B40(self, guest_undefined(), g_00A57ABC ^ frame, in_esi);
    v_m8 = 0;
    _fp0 = 0.0;
    v_m1C = _fp0;
    v_m20 = _fp0;
    v_m24 = _fp0;
    gmem<uint32_t>(self) = 0x9F0634;
    v_m28 = _fp0;
    field<uint32_t>(self, 0x13c) = 0;
    v_m30 = _fp0;
    v_m34 = _fp0;
    v_m38 = _fp0;
    v_m3C = _fp0;
    v_m44 = _fp0;
    v_m48 = _fp0;
    v_m4C = _fp0;
    v_m50 = _fp0;
    _fp1 = 1.0;
    v_m18 = _fp1;
    v_m2C = _fp1;
    v_m40 = _fp1;
    v_m54 = _fp1;
    gmem<uint32_t>(esp_after_call4 + -4) = f2u(_fp1);
    sub_0072EC90(self, ecx_clobber);
    g_exceptionList = v_m10;
    return sub_008C68A1(g_00A57ABC);
}
// 0x0073AD90 - clActorMagic__dtor_009F0634
// symbol-map: class clActorMagic, confirmed, thiscall, 4 args
// vtable slot 0 of clActorMagic (RTTI vftable 0x9f0634)
// @lift 0073AD90
// @this ecx
// @branches 1
// @indirect 1
// @calls 00739C70
uint32_t clActorMagic__dtor_009F0634(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9F0634;
    sub_00739C70(self, guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0073ADD0 - clActorMagic__vslot2_009F0634
// symbol-map: class clActorMagic, confirmed, thiscall
// vtable slot 2 of clActorMagic (RTTI vftable 0x9f0634)
// @lift 0073ADD0
// @this ecx
// @branches 2
// @indirect 1
// @calls 008EF8D0
uint32_t clActorMagic__vslot2_009F0634(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t11;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x8) != 0) {
        if (field<uint32_t>(self, 0x8) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x5c), 0x9F05A8);
        }
        field<uint32_t>(self, 0x13c) = eax_unk;
        sub_008EF8D0(edi_unk);
        gmem<uint8_t>(self + 0xC8 + 0x28) = 1;
        gmem<uint32_t>(self + 0xC8 + 0x30) = 1;
    }
    _d = field<uint32_t>(self, 0xa8);
    t11 = field<uint32_t>(self, 0xa4) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(self, 0xa4) + _n / _d * 4) |= c << 1;
    return t11;
}
// 0x0073AE30 - clActorMagic__vslot13_009F0634
// symbol-map: class clActorMagic, confirmed, thiscall, 4 args
// vtable slot 13 of clActorMagic (RTTI vftable 0x9f0634)
// @lift 0073AE30
// @this ecx
// @branches 3
// @indirect 0
// @calls 00739D70, 0073AE70
uint32_t clActorMagic__vslot13_009F0634(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if ((int32_t)a0 >= 5) {
        if ((int32_t)a0 > 7) {
            if (a0 != 10) goto L_0073AE6A;
            sub_00739D70(field<uint32_t>(self, 0x13c), 0x127, 1);
            sub_0073AE70();
        }
        field<uint32_t>(self, 0xc4) = a0;
    }
    return guest_undefined();
    L_0073AE6A:;
}
// 0x0073AE70 - clActorMagic__get_field_0x8_0073AE70
// symbol-map: class clActorMagic, likely, cdecl
// field getter: returns the dword at [esi+0x8]
// @lift 0073AE70
// @branches 2
// @indirect 1
// @calls 004B6600, 0076A420
uint32_t clActorMagic__get_field_0x8_0073AE70(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x8) != 0) {
        r10 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x8), 0x6c), field<uint32_t>(in_eax, 0x13c));
        if (r10 == 0) goto L_0073AEB0;
        sub_004B6600(in_eax + 0xC8, in_edi);
        sub_0076A420(in_eax + 0xC8, 0x69E, 0xFFFFFFFF);
    }
    return guest_undefined();
    L_0073AEB0:;
}
    }
}
