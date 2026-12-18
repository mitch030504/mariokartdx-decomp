// ---------------------------------------------------------------------------
// clActorKameck.cpp - reconstructed glue sources, group "clActorKameck" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActorKameck.h"
#include "mkdx/glue/clActor.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00739E70 - clActorKameck__vtable_init_00739E70
// symbol-map: class clActorKameck, confirmed, cdecl
// installs the clActorKameck vtable 0x9f0670 (constructor/destructor)
// @lift 00739E70
// @branches 0
// @indirect 0
// @calls 00739B40
uint32_t sub_00739E70(uint32_t in_eax, uint32_t in_esi)
{
    double _fp0;
    sub_00739B40(guest_undefined(), guest_undefined(), in_esi, guest_undefined());
    _fp0 = 0.0;
    gmem<uint32_t>(in_eax) = 0x9F0670;
    field<uint32_t>(in_eax, 0x178) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x174) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x170) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x16c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x168) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x164) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x160) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x15c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x158) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x154) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x150) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x148) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x144) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x140) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x13c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1ac) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x19c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x198) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x194) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x190) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x188) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x184) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x180) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x17c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1ec) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1dc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1cc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1bc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x238) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x234) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x230) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x22c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x228) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x224) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x220) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x21c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x218) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x214) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x210) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x20c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x208) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x204) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x200) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1fc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x23c) = 0;
    return in_eax;
}
// 0x0073A010 - clActorKameck__dtor_009F0670
// symbol-map: class clActorKameck, confirmed, thiscall, 4 args
// vtable slot 0 of clActorKameck (RTTI vftable 0x9f0670)
// @lift 0073A010
// @this ecx
// @branches 1
// @indirect 1
// @calls 00739C70
uint32_t clActorKameck__dtor_009F0670(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9F0670;
    sub_00739C70(self, guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0073A050 - clActorKameck__vslot2_009F0670
// symbol-map: class clActorKameck, confirmed, thiscall
// vtable slot 2 of clActorKameck (RTTI vftable 0x9f0670)
// @lift 0073A050
// @this ecx
// @branches 2
// @indirect 1
// @calls 008386E0, 0072EC90
uint32_t clActorKameck__vslot2_009F0670(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t16;
    double _fp0;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x8) != 0) {
        if (field<uint32_t>(self, 0x8) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x5c), 0x9F0590);
        }
        field<uint32_t>(self, 0x23c) = eax_unk;
    }
    sub_008386E0(0x239);
    _fp0 = 1.0;
    gmem<uint32_t>(esp_after_call11) = f2u(_fp0);
    sub_0072EC90(self);
    _d = field<uint32_t>(self, 0xa8);
    t16 = field<uint32_t>(self, 0xa4) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(self, 0xa4) + _n / _d * 4) |= c << 1;
    return t16;
}
// 0x0073A0D0 - clActorKameck__vslot13_009F0670
// symbol-map: class clActorKameck, confirmed, thiscall, 4 args
// vtable slot 13 of clActorKameck (RTTI vftable 0x9f0670)
// @lift 0073A0D0
// @this ecx
// @branches 8
// @indirect 1
// @calls 0073A1C0, 00739D70, 00739D50
uint32_t clActorKameck__vslot13_009F0670(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _jt;
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    uint32_t r29;
    uint32_t r30;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (a0 - 1 <= 10) {
        _jt = gmem<uint32_t>((a0 - 1) * 4 + 0x73A190);
        if (_jt != 0x73A0F0) {
            if (_jt == 0x73A105) goto L_0073A105;
            if (_jt == 0x73A11D) goto L_0073A11D;
            if (_jt == 0x73A135) goto L_0073A135;
            if (_jt == 0x73A14D) goto L_0073A14D;
            if (_jt == 0x73A16F) goto L_0073A16F;
            if (_jt == 0x73A186) goto L_0073A186;
    return invoke(_jt, a0);
        }
        r26 = sub_0073A1C0();
        field<uint32_t>(self, 0xc4) = a0;
        return r26;
        L_0073A105:;
        r27 = sub_0073A1C0();
        field<uint32_t>(self, 0xc4) = a0;
        return r27;
        L_0073A11D:;
        r28 = sub_0073A1C0();
        field<uint32_t>(self, 0xc4) = a0;
        return r28;
        L_0073A135:;
        r29 = sub_0073A1C0();
        field<uint32_t>(self, 0xc4) = a0;
        return r29;
        L_0073A14D:;
        r30 = sub_00739D70(field<uint32_t>(self, 0x23c), 0x126, 0);
        field<uint32_t>(self, 0xc4) = a0;
        return r30;
        L_0073A16F:;
        sub_00739D50();
        sub_00739D70(0, 0x128, 0);
    }
    return guest_undefined();
    L_0073A186:;
}
// 0x0073A840 - mem_copy_0073A840
// symbol-map: class clActorKameck, likely, thiscall, 8 args
// body shape: mem copy over 19 lifted lines (no string, import, vtable or doc signal)
// @lift 0073A840
// @this ecx
// @branches 5
// @indirect 0
uint32_t mem_copy_0073A840(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    if (!__df__) {
        if (_n) {
            if ((c << a0) + self * 1 + 0x13C - a1 >= _cb && a1 - ((c << a0) + self * 1 + 0x13C) >= _cb) {
                guest_memcpy((c << a0) + self * 1 + 0x13C, a1, _cb);
            }
            __l_loop9:;
            if (_n) {
                gmem<uint32_t>((c << a0) + self * 1 + 0x13C + _cb) = gmem<uint32_t>(a1 + _cb);
                goto __l_loop9;
            }
        }
    }
    __l_loop10:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop10;
    }
    return c << a0;
}
    }
}
