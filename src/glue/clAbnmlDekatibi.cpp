// ---------------------------------------------------------------------------
// clAbnmlDekatibi.cpp - reconstructed glue sources, group "clAbnmlDekatibi" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlDekatibi.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00642E70 - clAbnmlDekatibi__vtable_init_00642E70
// symbol-map: class clAbnmlDekatibi, confirmed, thiscall
// installs the clAbnmlDekatibi vtable 0x9bdebc (constructor/destructor)
// @lift 00642E70
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00642E70(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    double _fp0;
    double _fp1;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = self;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0x30) = 0;
    field<uint32_t>(in_eax, 0x34) = 0;
    field<uint32_t>(in_eax, 0x38) = 0;
    field<uint32_t>(in_eax, 0x20) = d0 | 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x24) = d0 | 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x40) = f2u(_fp0);
    gmem<uint32_t>(in_eax) = 0x9BDEBC;
    _fp1 = g_00992668;
    field<uint32_t>(in_eax, 0x44) = 0;
    field<uint32_t>(in_eax, 0x48) = f2u(_fp1);
    return in_eax;
}
// 0x00642EC0 - clAbnmlDekatibi__dtor_009BDEBC
// symbol-map: class clAbnmlDekatibi, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlDekatibi (RTTI vftable 0x9bdebc)
// @lift 00642EC0
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlDekatibi__dtor_009BDEBC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BDEBC;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00642F00 - clAbnmlDekatibi__vslot2_009BDEBC
// symbol-map: class clAbnmlDekatibi, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlDekatibi (RTTI vftable 0x9bdebc)
// @lift 00642F00
// @this ecx
// @branches 33
// @indirect 6
// @calls 00641850, 008C68A1
uint32_t clAbnmlDekatibi__vslot2_009BDEBC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t t157;
    uint32_t r162;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m14;
    double _fp0;
    (void)in_ebx;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    v_m2C = self;
    v_m28 = a0;
    sub_00641850(self, a0, in_edi, in_esi);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x304);
    field<uint32_t>(self, 0x40) = f2u(_fp0);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e4) != 2) {
        v_m10 = 1;
        v_mC = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00642FBD;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 2;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4ec) != 2) {
        v_m10 = 3;
        v_mC = 5;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064303D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 2;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e0) != 2) {
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_006430E5;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_006430E5;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_006430E5;
        v_m10 = 0;
        v_mC = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_006430D1;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 2;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e8) != 2) {
        v_m10 = 2;
        v_mC = 4;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064314D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 2;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    if (gmem<uint32_t>(ecx_unk + ((c << field<uint32_t>(ecx_unk, 0x4e4)) - field<uint32_t>(ecx_unk, 0x4e4)) * 8 + 0x29C) != 0) {
        _fp0 = 0.0;
        t157 = gmem<uint32_t>(gmem<uint32_t>(ecx_unk + ((c << field<uint32_t>(ecx_unk, 0x4e4)) - field<uint32_t>(ecx_unk, 0x4e4)) * 8 + 0x29C));
        v_m18 = _fp0;
        v_m1C = _fp0;
        v_m20 = _fp0;
        v_mC = _fp0;
        v_m10 = _fp0;
        v_m14 = _fp0;
        invoke(gmem<uint32_t>(gmem<uint32_t>(t157) + 0x74), 0, frame - 0x1C, frame - 0x10);
        _fp0 = _fp0 - _fp0;
        _fp0 = _fp0 * g_00A177D8;
        field<uint32_t>(self, 0x3c) = f2u(_fp0);
        do {
            if (gmem<uint32_t>(edi_unk) != 0) {
                r162 = invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x6C), esi_unk);
                if (r162 == 0) goto L_006431E8;
                field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffd8), 0x44) = esi_unk;
            }
        } while ((int32_t)(esi_unk + 1) < 10);
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00642FBD:;
    L_0064303D:;
    L_006430D1:;
    L_006430E5:;
    L_0064314D:;
    L_006431E8:;
}
// 0x00643200 - clAbnmlDekatibi__vslot3_009BDEBC
// symbol-map: class clAbnmlDekatibi, confirmed, stdcall, 4 args
// vtable slot 3 of clAbnmlDekatibi (RTTI vftable 0x9bdebc)
// @lift 00643200
// @branches 27
// @indirect 4
// @calls 00641D90
uint32_t clAbnmlDekatibi__vslot3_009BDEBC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    double _fp0;
    double _fp1;
    (void)a3;
    sub_00641D90(a0, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e4) != 0) {
        v_m10 = 1;
        v_mC = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064327D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e0) != 0) {
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_0064331F;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_0064331F;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_0064331F;
        v_m10 = 0;
        v_mC = 6;
        goto L_006432E0;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064330D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4ec) != 0) {
        v_m10 = 3;
        v_mC = 5;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643384;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e8) != 0) {
        v_m10 = 2;
        v_mC = 4;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_006433FD;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    _fp0 = 0.0;
    field<uint32_t>(a0, 0x510) = f2u(_fp0);
    field<uint32_t>(a0, 0x50c) = f2u(_fp0);
    field<uint32_t>(a0, 0x508) = f2u(_fp0);
    field<uint32_t>(a0, 0x504) = f2u(_fp0);
    field<uint32_t>(a0, 0x4fc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4f8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4f4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4f0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4e8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4e4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4e0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4dc) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x514) = f2u(_fp1);
    field<uint32_t>(a0, 0x500) = f2u(_fp1);
    field<uint32_t>(a0, 0x4ec) = f2u(_fp1);
    field<uint32_t>(a0, 0x4d8) = f2u(_fp1);
    return guest_undefined();
    L_0064327D:;
    L_006432E0:;
    L_0064330D:;
    L_0064331F:;
    L_00643384:;
    L_006433FD:;
}
// 0x00643480 - clAbnmlDekatibi__vslot12_009BDEBC
// symbol-map: class clAbnmlDekatibi, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlDekatibi (RTTI vftable 0x9bdebc)
// @lift 00643480
// @this ecx
// @branches 13
// @indirect 1
// @calls 00641FD0, 00837AF0, 004B75D0
uint32_t clAbnmlDekatibi__vslot12_009BDEBC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t r17;
    uint32_t fpu_top = guest_undefined();
    uint32_t v_mC = guest_undefined();
    uint32_t _ft0;
    uint32_t fpu_sw;
    uint32_t cpu_st = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t r19;
    uint32_t eax_unk = guest_undefined();
    uint32_t r20;
    uint32_t v_m20;
    (void)a4;
    _fp0 = a0;
    v_m20 = _fp0;
    sub_00641FD0(self, self, a1, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(a1, 0xd0), 0x4) != 0) {
    }
    if (gmem<uint32_t>(ecx_unk + ((c << field<uint32_t>(ecx_unk, 0x4e4)) - field<uint32_t>(ecx_unk, 0x4e4)) * 8 + 0x29C) != 0) {
        if (gmem<uint32_t>(gmem<uint32_t>(ecx_unk + ((c << field<uint32_t>(ecx_unk, 0x4e4)) - field<uint32_t>(ecx_unk, 0x4e4)) * 8 + 0x29C)) == 0) goto L_006435C2;
        r17 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ecx_unk + ((c << field<uint32_t>(ecx_unk, 0x4e4)) - field<uint32_t>(ecx_unk, 0x4e4)) * 8 + 0x29C))) + 0x6C), field<uint32_t>(self, 0x44));
        if (r17 == 0) goto L_006435C2;
        sub_00837AF0(in_edi);
        _ft0 = fpu_top;
        _fp0 = field<uint32_t>(self, 0x3c);
        _fp1 = v_mC;
        _fp2 = _fp1;
        _fp0 = _fp0 * _fp2;
        _fp3 = field<uint32_t>(self, 0x40);
        _fp0 = _fp0 - _fp3;
        field<uint32_t>(a1, 0x50c) = f2u(_fp0);
        if (field<uint8_t>(a1, 0x348) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = 0.0;
            fpu_sw = fcompare(_fp0, field<uint32_t>(self, 0x48));
            _fp1 = 1.0;
            if (((uint8_t)((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                fpu_sw = fcompare(_fp0, _fp1);
                if (__pf__) goto L_0064358F;
            } else {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                fpu_sw = fcompare(_fp0, _fp1);
                if (parity8((uint8_t)(((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_00643575;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, field<uint32_t>(self, 0x48));
                if (((uint8_t)((((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00643575;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            }
            if (g_00EC2A34 != 0) {
                r19 = sub_004B75D0(0, g_00EC2A34, 0xC7);
                _fp0 = v_mC;
                field<uint32_t>(self, 0x48) = f2u(_fp0);
                return r19;
                L_00643575:;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                fpu_sw = fcompare(_fp0, _fp1);
                _fp1 = _fp0;
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    fpu_sw = fcompare(_fp0, field<uint32_t>(self, 0x48));
                    if (__pf__) goto L_006435B2;
                    L_0064358F:;
                    if (g_00EC2A34 == 0) goto L_006435B2;
                    r20 = sub_004B75D0(0, g_00EC2A34, 0xC8);
                    _fp0 = v_mC;
                    field<uint32_t>(self, 0x48) = f2u(_fp0);
                    return r20;
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            }
            _fp0 = v_mC;
            field<uint32_t>(self, 0x48) = f2u(_fp0);
    return guest_undefined();
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    return guest_undefined();
    L_006435B2:;
    L_006435C2:;
}
// 0x00873F00 - clAbnmlDekatibi__member_00873F00
// symbol-map: class clAbnmlDekatibi, likely, thiscall, 4 args
// member of clAbnmlDekatibi inferred from its field signature (no role recovered)
// @lift 00873F00
// @this ecx
// @branches 0
// @indirect 0
uint32_t clAbnmlDekatibi__member_00873F00(uint32_t in_eax, uint32_t self, uint32_t a0)
{
    uint32_t t18;
    uint32_t t20;
    uint32_t t21;
    uint32_t t13;
    uint32_t t17;
    uint32_t t15;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t v_mC;
    t13 = gmem<uint32_t>(self);
    v_m18 = field<uint32_t>(in_eax, 0x4);
    t15 = field<uint32_t>(self, 0x8);
    t17 = field<uint32_t>(self, 0x4);
    t18 = gmem<uint32_t>(in_eax);
    v_m14 = field<uint32_t>(in_eax, 0x8);
    v_m10 = t18;
    t20 = field<uint32_t>(in_eax, 0x4);
    v_m8 = field<uint32_t>(in_eax, 0x8);
    t21 = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x6C);
    v_mC = t20;
    field<uint32_t>(t21, 0x4e4) = t18;
    field<uint32_t>(t21, 0x4e8) = t20;
    field<uint32_t>(t21, 0x4ec) = field<uint32_t>(in_eax, 0x8);
    field<uint32_t>(t21, 0x4f0) = t18;
    field<uint32_t>(t21, 0x4f4) = field<uint32_t>(in_eax, 0x4);
    field<uint32_t>(t21, 0x4f8) = field<uint32_t>(in_eax, 0x8);
    field<uint32_t>(t21, 0x4fc) = t13;
    field<uint32_t>(t21, 0x500) = t17;
    field<uint32_t>(t21, 0x504) = t15;
    return t21;
}
    }
}
