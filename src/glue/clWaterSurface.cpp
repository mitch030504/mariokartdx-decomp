// ---------------------------------------------------------------------------
// clWaterSurface.cpp - reconstructed glue sources, group "clWaterSurface" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clWaterSurface.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0076E990 - clWaterSurface__vslot6_009F60A0
// symbol-map: class clWaterSurface, confirmed, thiscall
// vtable slot 6 of clWaterSurface (RTTI vftable 0x9f60a0)
// @lift 0076E990
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clWaterSurface__vslot6_009F60A0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9F6050, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_0076E9B7;
    L_0076E9B7:;
    return guest_undefined();
}
// 0x0076EA40 - clWaterSurface__dtor_009F60A0
// symbol-map: class clWaterSurface, confirmed, thiscall, 4 args
// vtable slot 0 of clWaterSurface (RTTI vftable 0x9f60a0)
// @lift 0076EA40
// @this ecx
// @branches 1
// @indirect 1
// @calls 0076EA70
uint32_t clWaterSurface__dtor_009F60A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0076EA70(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0076EA70 - clWaterSurface__vtable_init_0076EA70
// symbol-map: class clWaterSurface, confirmed, thiscall
// installs the clWaterSurface vtable 0x9f60a0 (constructor/destructor)
// @lift 0076EA70
// @this ecx
// @branches 7
// @indirect 2
// @calls 005E5CB0, 00847CA0
uint32_t sub_0076EA70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t47;
    uint32_t t49;
    uint32_t t51;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x9F60A0;
    v_m8 = 1;
    if (field<uint32_t>(self, 0x40) != 0) {
        sub_005E5CB0(self);
        field<uint32_t>(self, 0x40) = 0;
    }
    if (field<uint32_t>(self, 0x3c) != 0) {
        sub_00847CA0();
        t47 = field<uint32_t>(self, 0x3c);
        --g_00EAF02C;
        free(t47);
        field<uint32_t>(self, 0x3c) = 0;
    }
    if (field<uint32_t>(self, 0x30) >= 0x10) {
        t49 = field<uint32_t>(self, 0x1c);
        --g_00EAF02C;
        free(t49);
    }
    field<uint32_t>(self, 0x30) = 15;
    field<uint32_t>(self, 0x2c) = 0;
    field<uint8_t>(self, 0x1c) = 0;
    t51 = field<uint32_t>(self, 0x4);
    gmem<uint32_t>(self) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t51 + t51 * 2) * 4) == self) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(self, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == self) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(self, 0xc);
    }
    if (field<uint32_t>(self, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(self, 0xc), 0x10) = field<uint32_t>(self, 0x10);
    }
    if (field<uint32_t>(self, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(self, 0x10), 0xc) = field<uint32_t>(self, 0xc);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
}
// 0x0076ECB0 - clWaterSurface__vslot2_009F60A0
// symbol-map: class clWaterSurface, confirmed, thiscall, 4 args
// vtable slot 2 of clWaterSurface (RTTI vftable 0x9f60a0)
// @lift 0076ECB0
// @this ecx
// @branches 5
// @indirect 3
uint32_t clWaterSurface__vslot2_009F60A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t28;
    uint32_t t29 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t33;
    uint32_t t34 = guest_undefined();
    uint32_t t37;
    uint32_t t38 = guest_undefined();
    uint32_t v_m10;
    (void)in_esi;
    (void)a2;
    if (field<uint32_t>(self, 0x3c) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x8) == 0) goto L_0076ECDA;
            _fp0 = a0;
            t28 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x8);
            v_m10 = _fp0;
            invoke(t29, field<uint32_t>(field<uint32_t>(self, 0x3c), 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            _fp0 = a0;
            t33 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t34, gmem<uint32_t>(esi_unk));
        }
        if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_0076ED05;
        _fp0 = a0;
        t37 = field<uint32_t>(esi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t38, field<uint32_t>(esi_unk, 0x4));
    }
    return guest_undefined();
    L_0076ECDA:;
    L_0076ED05:;
}
// 0x0076ED10 - clWaterSurface__vslot7_009F60A0
// symbol-map: class clWaterSurface, confirmed, thiscall
// vtable slot 7 of clWaterSurface (RTTI vftable 0x9f60a0)
// @lift 0076ED10
// @this ecx
// @branches 3
// @indirect 1
// @calls 00847D70
uint32_t clWaterSurface__vslot7_009F60A0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    uint32_t edi_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x3c) != 0) {
        if (field<uint32_t>(self, 0x3c) != 0) {
            r7 = invoke(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x1c));
            if (r7 == 0) goto L_0076ED3C;
        }
        sub_00847D70(edi_unk);
    }
    return guest_undefined();
    L_0076ED3C:;
}
    }
}
