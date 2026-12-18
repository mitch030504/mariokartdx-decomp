// ---------------------------------------------------------------------------
// clActor.cpp - reconstructed glue sources, group "clActor" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActor.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00739B40 - clActor__vtable_init_00739B40
// symbol-map: class clActor, confirmed, cdecl
// installs the clActor vtable 0x9f05bc (constructor/destructor)
// @lift 00739B40
// @this ecx
// @branches 1
// @indirect 0
// @calls 0072E390, 00830CA0
uint32_t sub_00739B40(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1)
{
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    double _fp0;
    (void)self;
    (void)a0;
    (void)a1;
    sub_0072E390(in_esi);
    gmem<uint32_t>(in_esi) = 0x9F05BC;
    r8 = sub_00830CA0(0x14);
    if (r8 == 0) {
        gmem<uint32_t>(eax_unk) = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint8_t>(eax_unk, 0x10) = 0;
    }
    _fp0 = 0.0;
    field<uint32_t>(in_esi, 0xc0) = eax_unk;
    field<uint32_t>(in_esi, 0xc4) = 0;
    field<uint32_t>(in_esi, 0xcc) = 0;
    field<uint32_t>(in_esi, 0xd0) = 0;
    field<uint8_t>(in_esi, 0xd8) = 0;
    field<uint32_t>(in_esi, 0xc8) = 0x9B3B00;
    field<uint32_t>(in_esi, 0xd4) = 0x876500;
    field<uint32_t>(in_esi, 0xe8) = 0x876500;
    field<uint32_t>(in_esi, 0xe0) = 0;
    field<uint32_t>(in_esi, 0xe4) = 0;
    field<uint8_t>(in_esi, 0xec) = 0;
    field<uint32_t>(in_esi, 0xdc) = 0x9B3708;
    field<uint8_t>(in_esi, 0xf0) = 0;
    field<uint32_t>(in_esi, 0xf4) = 0xFFFFFFFF;
    field<uint32_t>(in_esi, 0xf8) = 0;
    field<uint32_t>(in_esi, 0x138) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x134) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x130) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x12c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x128) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x124) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x120) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x11c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x118) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x114) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x110) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x10c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x108) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x104) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x100) = f2u(_fp0);
    field<uint32_t>(in_esi, 0xfc) = f2u(_fp0);
    return in_esi;
}
// 0x00739C40 - clActor__dtor_009F05BC
// symbol-map: class clActor, confirmed, thiscall, 4 args
// vtable slot 0 of clActor (RTTI vftable 0x9f05bc)
// @lift 00739C40
// @this ecx
// @branches 1
// @indirect 1
// @calls 00739C70
uint32_t clActor__dtor_009F05BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00739C70(self, guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00739C70 - clActor__vtable_init_00739C70
// symbol-map: class clActor, confirmed, thiscall
// installs the clActor vtable 0x9f05bc (constructor/destructor)
// @lift 00739C70
// @this ecx
// @branches 3
// @indirect 0
// @calls 008EFCB0, 004B6540, 005E3E60, 0072E4E0
uint32_t sub_00739C70(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t r20;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    (void)a5;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x9F05BC;
    v_m8 = 2;
    if ((uint8_t)(frame - 12 & 0xFFFFFF00 | field<uint8_t>(self, 0xf0) & 0xFF) != 0) {
        sub_008EFCB0(self);
        if (gmem<uint32_t>(self + 0xC8 + 0x30) == 1) {
            gmem<uint32_t>(self + 0xC8 + 0x30) = 2;
        }
        gmem<uint8_t>(self + 0xC8 + 0x28) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_004B6540(self + 0xC8);
    if (field<uint32_t>(self, 0xc0) != 0) {
        sub_005E3E60();
        field<uint32_t>(self, 0xc0) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r20 = sub_0072E4E0(self);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r20;
}
// 0x00739D20 - table_dispatch_00739D20
// symbol-map: class clActor, likely, stdcall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00739D20
// @this ecx
// @branches 0
// @indirect 0
// @calls 0072EBA0, 005E3AE0
uint32_t table_dispatch_00739D20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t v_m10;
    _fp0 = a0;
    v_m10 = _fp0;
    sub_0072EBA0(self, self, 1, in_esi, a2);
    return sub_005E3AE0(field<uint32_t>(self, 0xc0));
}
    }
}
