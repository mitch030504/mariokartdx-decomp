// ---------------------------------------------------------------------------
// clAbnmlKakukaku.cpp - reconstructed glue sources, group "clAbnmlKakukaku" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlKakukaku.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00643B20 - clAbnmlKakukaku__vtable_init_00643B20
// symbol-map: class clAbnmlKakukaku, confirmed, thiscall
// installs the clAbnmlKakukaku vtable 0x9bdfd4 (constructor/destructor)
// @lift 00643B20
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00643B20(uint32_t in_eax, uint32_t self)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = self;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0x30) = 0;
    field<uint32_t>(in_eax, 0x34) = 0;
    field<uint32_t>(in_eax, 0x38) = 0;
    field<uint32_t>(in_eax, 0x20) = 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x24) = 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    gmem<uint32_t>(in_eax) = 0x9BDFD4;
    return in_eax;
}
// 0x00643B60 - clAbnmlKakukaku__dtor_009BDFD4
// symbol-map: class clAbnmlKakukaku, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlKakukaku (RTTI vftable 0x9bdfd4)
// @lift 00643B60
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlKakukaku__dtor_009BDFD4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BDFD4;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00643BA0 - clAbnmlKakukaku__vslot2_009BDFD4
// symbol-map: class clAbnmlKakukaku, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlKakukaku (RTTI vftable 0x9bdfd4)
// @lift 00643BA0
// @this ecx
// @branches 29
// @indirect 5
// @calls 00641850, 008C68A1
uint32_t clAbnmlKakukaku__vslot2_009BDFD4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t104;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t107;
    uint32_t v_m8;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m24;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    double _fp0;
    (void)in_ebx;
    (void)a4;
    v_m8 = g_00A57ABC ^ frame;
    v_m34 = self;
    v_m30 = a0;
    sub_00641850(self, a0, in_edi, in_esi);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e4) != 1) {
        v_m2C = 1;
        v_m28 = 6;
        goto L_00643C00;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x28) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643C2D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 1;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4ec) != 1) {
        v_m2C = 3;
        v_m28 = 5;
        goto L_00643C80;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x28) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643CAD;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 1;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e0) != 1) {
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_00643D59;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_00643D59;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_00643D59;
        v_m2C = 0;
        v_m28 = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x28) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643D43;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 1;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m24 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m24 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e8) != 1) {
        v_m2C = 2;
        v_m28 = 4;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x28) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643DBE;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 1;
            }
        } while (edi_unk + 1 < 2);
    }
    _fp0 = 0.0;
    t104 = field<uint32_t>(a0, 0xd0);
    v_mC = _fp0;
    v_m10 = _fp0;
    v_m14 = _fp0;
    v_m18 = _fp0;
    v_m1C = _fp0;
    v_m20 = _fp0;
    if (field<uint32_t>(t104, 0x4) != 0) {
    }
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x360) >= 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x108))) + 0x74), gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x360), frame - 0x10, frame - 0x1C);
    }
    _fp0 = field<uint32_t>(ebp_unk, 0xffffffe4);
    _fp0 = _fp0 - field<uint32_t>(ebp_unk, 0xfffffff0);
    t107 = field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk;
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffd0), 0x3c) = f2u(_fp0);
    return sub_008C68A1(t107);
    L_00643C00:;
    L_00643C2D:;
    L_00643C80:;
    L_00643CAD:;
    L_00643D43:;
    L_00643D59:;
    L_00643DBE:;
}
// 0x00643E50 - table_dispatch_00643E50
// symbol-map: class clAbnmlKakukaku, likely, stdcall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00643E50
// @branches 27
// @indirect 4
// @calls 00641D90
uint32_t table_dispatch_00643E50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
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
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643ECD;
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
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_00643F6F;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_00643F6F;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_00643F6F;
        v_m10 = 0;
        v_mC = 6;
        goto L_00643F30;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 12) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643F5D;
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
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00643FD4;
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
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064404D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    _fp0 = 0.0;
    field<uint32_t>(a0, 0x4d0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4cc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4bc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a0) = f2u(_fp0);
    field<uint32_t>(a0, 0x49c) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x4d4) = f2u(_fp1);
    field<uint32_t>(a0, 0x4c0) = f2u(_fp1);
    field<uint32_t>(a0, 0x4ac) = f2u(_fp1);
    field<uint32_t>(a0, 0x498) = f2u(_fp1);
    return guest_undefined();
    L_00643ECD:;
    L_00643F30:;
    L_00643F5D:;
    L_00643F6F:;
    L_00643FD4:;
    L_0064404D:;
}
// 0x006440D0 - clAbnmlKakukaku__vslot12_009BDFD4
// symbol-map: class clAbnmlKakukaku, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlKakukaku (RTTI vftable 0x9bdfd4)
// @lift 006440D0
// @this ecx
// @branches 6
// @indirect 0
// @calls 00641FD0, 008F1BFA, 008380C0, 008F1C00, 008C68A1
uint32_t clAbnmlKakukaku__vslot12_009BDFD4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t r37;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call17 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r39;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call19 = guest_undefined();
    uint32_t t46;
    uint32_t t47;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x54 + 0x50) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x54;
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call15 + -20) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call15 + -20 + 0x1C) = a1;
    r37 = sub_00641FD0(self, self, a1, in_edi, in_esi, in_ebx, a4);
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp1 = g_00A17890;
    _fp0 = _fp0 * _fp1;
    _fp0 = _fp0 / g_00A17910;
    _fp0 = _fp0 + field<uint32_t>(self, 0x10);
    gmem<uint32_t>(esp_after_call16 + 0x10) = f2u(_fp0);
    _fp2 = gmem<uint32_t>(esp_after_call16 + 0x10);
    field<uint32_t>(self, 0x10) = f2u(_fp2);
    fpu_sw = fcompare(_fp2, g_00A17730);
    if (((uint8_t)((r37 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp1 - _fp0;
        field<uint32_t>(self, 0x10) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    }
    _ft0 = _ft0 + 2 & 7;
    _fp0 = field<uint32_t>(self, 0x10);
    sub_008F1BFA();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call17 + 0x10) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call17 + 0x10);
    _fp1 = _fp1 * g_00A18320;
    gmem<uint32_t>(esp_after_call17 + -4 + 0x14) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call17 + -4 + 0x14);
    _fp2 = _fp2 + g_00A176A0;
    gmem<uint32_t>(esp_after_call17 + -4 + 0x14) = f2u(_fp2);
    _fp3 = gmem<uint32_t>(esp_after_call17 + -4 + 0x14);
    gmem<uint32_t>(esp_after_call17 + -4) = f2u(_fp3);
    r39 = sub_008380C0(ecx_clobber);
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(esp_after_call18 + 0x14);
    if (!__df__) {
        if (_n) {
            if (a1 + 0x498 - r39 >= _cb && r39 - (a1 + 0x498) >= _cb) {
                guest_memcpy(a1 + 0x498, r39, _cb);
            }
            __l_loop43:;
            if (_n) {
                gmem<uint32_t>(a1 + 0x498 + _cb) = gmem<uint32_t>(r39 + _cb);
                goto __l_loop43;
            }
        }
    }
    __l_loop44:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop44;
    }
    sub_008F1C00();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t46 = gmem<uint32_t>(esp_after_call19 + 0x14);
    t47 = gmem<uint32_t>(esp_after_call19 + 0x5C);
    gmem<uint32_t>(esp_after_call19 + 0x10) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call19 + 0x10);
    _fp2 = 1.0;
    _fp1 = _fp2 - _fp1;
    _fp3 = field<uint32_t>(self, 0x3c);
    _fp3 = -_fp3;
    _fp3 = _fp3 * g_00A177D8;
    _fp1 = _fp1 * _fp3;
    field<uint32_t>(t46, 0x4cc) = f2u(_fp1);
    return sub_008C68A1(t47 ^ esp_after_call19 + 12);
}
// 0x0068A260 - clAbnmlKakukaku__member_0068A260
// symbol-map: class clAbnmlKakukaku, likely, stdcall, 8 args
// member of clAbnmlKakukaku inferred from its field signature (no role recovered)
// @lift 0068A260
// @branches 1
// @indirect 1
uint32_t clAbnmlKakukaku__member_0068A260(uint32_t in_eax, uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    (void)a3;
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x8a4) * 4 + 0x894) + 0x360) >= 0) {
    return invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x8a4) * 4 + 0x894) + 0x108))) + 0x74), gmem<uint32_t>(gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x8a4) * 4 + 0x894) + 0x360), a0, a1, in_esi);
    }
    return gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x8a4) * 4 + 0x894) & 0xFFFFFF00;
}
    }
}
