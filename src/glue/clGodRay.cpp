// ---------------------------------------------------------------------------
// clGodRay.cpp - reconstructed glue sources, group "clGodRay" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clGodRay.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006A0E30 - clGodRay__vslot6_009DA024
// symbol-map: class clGodRay, confirmed, thiscall
// vtable slot 6 of clGodRay (RTTI vftable 0x9da024)
// @lift 006A0E30
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clGodRay__vslot6_009DA024(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9D9FD0, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_006A0E57;
    L_006A0E57:;
    return guest_undefined();
}
// 0x006A0EE0 - clGodRay__dtor_009DA024
// symbol-map: class clGodRay, confirmed, thiscall, 4 args
// vtable slot 0 of clGodRay (RTTI vftable 0x9da024)
// @lift 006A0EE0
// @this ecx
// @branches 1
// @indirect 1
// @calls 006A0F10
uint32_t clGodRay__dtor_009DA024(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_006A0F10(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006A0F10 - clGodRay__vtable_init_006A0F10
// symbol-map: class clGodRay, confirmed, thiscall
// installs the clGodRay vtable 0x9da024 (constructor/destructor)
// @lift 006A0F10
// @this ecx
// @branches 6
// @indirect 2
// @calls 00847CA0
uint32_t sub_006A0F10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t42;
    uint32_t t44;
    uint32_t t46;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    (void)a6;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x9DA024;
    v_m8 = 1;
    field<uint32_t>(g_00EAD0B0, 0x4464) = 0;
    if (field<uint32_t>(self, 0x38) != 0) {
        sub_00847CA0(self);
        t42 = field<uint32_t>(self, 0x38);
        --g_00EAF02C;
        free(t42);
        field<uint32_t>(self, 0x38) = 0;
    }
    if (field<uint32_t>(self, 0x30) >= 0x10) {
        t44 = field<uint32_t>(self, 0x1c);
        --g_00EAF02C;
        free(t44, t44);
    }
    field<uint32_t>(self, 0x30) = 15;
    field<uint32_t>(self, 0x2c) = 0;
    field<uint8_t>(self, 0x1c) = 0;
    t46 = field<uint32_t>(self, 0x4) + field<uint32_t>(self, 0x4) * 2;
    gmem<uint32_t>(self) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + t46 * 4) == self) {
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
// 0x006A1180 - clGodRay__vslot2_009DA024
// symbol-map: class clGodRay, confirmed, thiscall, 4 args
// vtable slot 2 of clGodRay (RTTI vftable 0x9da024)
// @lift 006A1180
// @this ecx
// @branches 7
// @indirect 4
uint32_t clGodRay__vslot2_009DA024(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t44;
    uint32_t t45 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t49;
    uint32_t t50 = guest_undefined();
    uint32_t t53;
    uint32_t t54 = guest_undefined();
    uint32_t r56;
    uint32_t v_m14;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(self, 0x38) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x38), 0x8) == 0) goto L_006A11AD;
            _fp0 = a0;
            t44 = field<uint32_t>(field<uint32_t>(self, 0x38), 0x8);
            v_m14 = _fp0;
            invoke(t45, field<uint32_t>(field<uint32_t>(self, 0x38), 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            _fp0 = a0;
            t49 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t50, gmem<uint32_t>(esi_unk));
        }
        if (field<uint32_t>(esi_unk, 0x4) != 0) {
            _fp0 = a0;
            t53 = field<uint32_t>(esi_unk, 0x4);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t54, field<uint32_t>(esi_unk, 0x4));
        }
        if (field<uint32_t>(self, 0x38) != 0) {
            r56 = invoke(field<uint32_t>(field<uint32_t>(self, 0x38), 0x1c));
            if (r56 == 0) goto L_006A11F0;
        }
        field<uint8_t>(self, 0x19) = 1;
    }
    return guest_undefined();
    L_006A11AD:;
    L_006A11F0:;
}
    }
}
