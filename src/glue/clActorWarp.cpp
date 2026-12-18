// ---------------------------------------------------------------------------
// clActorWarp.cpp - reconstructed glue sources, group "clActorWarp" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActorWarp.h"
#include "mkdx/glue/clActor.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0073AB10 - clActorWarp__vtable_init_0073AB10
// symbol-map: class clActorWarp, confirmed, thiscall
// installs the clActorWarp vtable 0x9f05f8 (constructor/destructor)
// @lift 0073AB10
// @this ecx
// @branches 0
// @indirect 0
// @calls 00739B40, 0072EC90, 008C68A1
uint32_t sub_0073AB10(uint32_t self, uint32_t in_esi, uint32_t a1)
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
    gmem<uint32_t>(self) = 0x9F05F8;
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
// 0x0073ABC0 - clActorWarp__dtor_009F05F8
// symbol-map: class clActorWarp, confirmed, thiscall, 4 args
// vtable slot 0 of clActorWarp (RTTI vftable 0x9f05f8)
// @lift 0073ABC0
// @this ecx
// @branches 1
// @indirect 1
// @calls 00739C70
uint32_t clActorWarp__dtor_009F05F8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9F05F8;
    sub_00739C70(self, guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0073AC00 - clActorWarp__vslot2_009F05F8
// symbol-map: class clActorWarp, confirmed, thiscall
// vtable slot 2 of clActorWarp (RTTI vftable 0x9f05f8)
// @lift 0073AC00
// @this ecx
// @branches 2
// @indirect 1
uint32_t clActorWarp__vslot2_009F05F8(uint32_t self, uint32_t in_esi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t6;
    uint64_t _n = guest_undefined();
    (void)in_esi;
    if (field<uint32_t>(self, 0x8) != 0) {
        if (field<uint32_t>(self, 0x8) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x5c), 0x9F0598);
        }
        field<uint32_t>(self, 0x13c) = eax_unk;
    }
    _d = field<uint32_t>(self, 0xa8);
    t6 = field<uint32_t>(self, 0xa4) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(self, 0xa4) + _n / _d * 4) |= c << 1;
    return t6;
}
// 0x0073AC50 - clActorWarp__vslot13_009F05F8
// symbol-map: class clActorWarp, confirmed, thiscall, 4 args
// vtable slot 13 of clActorWarp (RTTI vftable 0x9f05f8)
// @lift 0073AC50
// @this ecx
// @branches 5
// @indirect 1
// @calls 00739D70, 005E3880
uint32_t clActorWarp__vslot13_009F05F8(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _jt;
    uint32_t r14;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (a0 - 1 <= 11) {
        _jt = gmem<uint32_t>(gmem<uint8_t>(a0 - 1 + 0x73ACC8) * 4 + 0x73ACBC);
        if (_jt != 0x73AC70) {
            if (_jt == 0x73AC90) goto L_0073AC90;
            if (_jt == 0x73ACB4) goto L_0073ACB4;
    return invoke(_jt, a0);
        }
        r14 = sub_00739D70(field<uint32_t>(self, 0x13c), 0x129, 1);
        field<uint32_t>(self, 0xc4) = a0;
        return r14;
        L_0073AC90:;
        sub_005E3880(field<uint32_t>(self, 0xc0), field<uint32_t>(self, 0xc0));
        if (field<uint32_t>(self, 0x8) != 0) {
            field<uint8_t>(field<uint32_t>(self, 0x8), 0x18) = 0;
        }
        field<uint32_t>(self, 0xc4) = 0;
        field<uint32_t>(self, 0xc4) = a0;
    }
    return guest_undefined();
    L_0073ACB4:;
}
    }
}
