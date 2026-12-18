// ---------------------------------------------------------------------------
// clAbnmlPuncture.cpp - reconstructed glue sources, group "clAbnmlPuncture" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlPuncture.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006478A0 - clAbnmlPuncture__vtable_init_006478A0
// symbol-map: class clAbnmlPuncture, confirmed, thiscall
// installs the clAbnmlPuncture vtable 0x9be1fc (constructor/destructor)
// @lift 006478A0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_006478A0(uint32_t in_eax, uint32_t self)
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
    gmem<uint32_t>(in_eax) = 0x9BE1FC;
    return in_eax;
}
// 0x006478E0 - clAbnmlPuncture__dtor_009BE1FC
// symbol-map: class clAbnmlPuncture, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlPuncture (RTTI vftable 0x9be1fc)
// @lift 006478E0
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlPuncture__dtor_009BE1FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BE1FC;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00647920 - clAbnmlPuncture__vslot2_009BE1FC
// symbol-map: class clAbnmlPuncture, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlPuncture (RTTI vftable 0x9be1fc)
// @lift 00647920
// @this ecx
// @branches 64
// @indirect 9
// @calls 00641850, 008380C0, 008C68A1
uint32_t clAbnmlPuncture__vslot2_009BE1FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call36 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t esp_after_call46 = guest_undefined();
    uint32_t r201;
    uint32_t _cb = guest_undefined();
    uint32_t t206;
    uint32_t t205;
    uint32_t t211;
    uint32_t fpu_sw;
    double _fp0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x134 + 0x130) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x134;
    gmem<uint32_t>(esp_after_call36 + -16 + 0x20) = self;
    gmem<uint32_t>(esp_after_call36 + -16 + 0x1C) = a0;
    sub_00641850(self, a0, in_edi, in_esi, in_ebx, a3);
    _fp0 = 0.0;
    fpu_sw = fcompare(_fp0, field<uint32_t>(self, 0x1c));
    if (field<uint32_t>(a0, 0x390) == 0x19) {
        if (!__pf__) {
            if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
            }
            field<uint32_t>(esp_unk, 0xc) = eax_unk;
            if (field<uint32_t>(eax_unk, 0x4e4) != 3) {
                field<uint32_t>(esp_unk, 0x10) = 1;
                field<uint32_t>(esp_unk, 0x14) = 6;
                do {
                    if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                        if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                            if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_006479D0;
                            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                        }
                        gmem<uint32_t>(field<uint32_t>(esp_unk, 0xc) + esi_unk * 4 + 0x4E0) = 3;
                    }
                } while (edi_unk + 1 < 2);
            }
            if (field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4) == 0) {
                field<uint32_t>(esp_unk, 0xc) = field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4), 0xc);
            } else {
                field<uint32_t>(esp_unk, 0xc) = 0;
            }
            if (field<uint32_t>(edx_unk, 0x4ec) != 3) {
                field<uint32_t>(esp_unk, 0x10) = 3;
                field<uint32_t>(esp_unk, 0x14) = 5;
                do {
                    if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                        if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                            if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647A54;
                            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                        }
                        gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 3;
                    }
                } while (edi_unk + 1 < 2);
            }
            _ft0 = fpu_top;
            _fp0 = g_00A18300;
            goto L_00647D97;
        }
        if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
        }
        field<uint32_t>(esp_unk, 0xc) = edx_unk;
        if (field<uint32_t>(edx_unk, 0x4e0) != 3) {
            if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_00647AFB;
            if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_00647AFB;
            if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_00647AFB;
            field<uint32_t>(esp_unk, 0x10) = 0;
            field<uint32_t>(esp_unk, 0x14) = 6;
            do {
                if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                    if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                        if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647AE9;
                        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                    }
                    gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 3;
                }
            } while (edi_unk + 1 < 2);
        }
        if (field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4) != 0) {
        }
        field<uint32_t>(esp_unk, 0xc) = eax_unk;
        if (field<uint32_t>(eax_unk, 0x4e8) != 3) {
            field<uint32_t>(esp_unk, 0x10) = 2;
            field<uint32_t>(esp_unk, 0x14) = 4;
            do {
                if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                    if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                        if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647B61;
                        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                    }
                    gmem<uint32_t>(field<uint32_t>(esp_unk, 0xc) + esi_unk * 4 + 0x4E0) = 3;
                }
            } while (edi_unk + 1 < 2);
        }
    } else {
        if (!__pf__) {
            if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
            }
            field<uint32_t>(esp_unk, 0xc) = eax_unk;
            if (field<uint32_t>(eax_unk, 0x4e4) != 3) {
                field<uint32_t>(esp_unk, 0x10) = 1;
                field<uint32_t>(esp_unk, 0x14) = 6;
                do {
                    if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                        if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                            if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647BE7;
                            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                        }
                        gmem<uint32_t>(field<uint32_t>(esp_unk, 0xc) + esi_unk * 4 + 0x4E0) = 3;
                    }
                } while (edi_unk + 1 < 2);
            }
            if (field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4) == 0) {
                field<uint32_t>(esp_unk, 0xc) = field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4), 0xc);
            } else {
                field<uint32_t>(esp_unk, 0xc) = 0;
            }
            if (field<uint32_t>(edx_unk, 0x4e8) != 3) {
                field<uint32_t>(esp_unk, 0x10) = 2;
                field<uint32_t>(esp_unk, 0x14) = 4;
                do {
                    if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                        if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                            if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647C6B;
                            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                        }
                        gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 3;
                    }
                } while (edi_unk + 1 < 2);
            }
            _ft0 = fpu_top;
            _fp0 = g_00A18300;
            goto L_00647D97;
        }
        if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
        }
        field<uint32_t>(esp_unk, 0xc) = edx_unk;
        if (field<uint32_t>(edx_unk, 0x4e0) != 3) {
            if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_00647D0F;
            if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_00647D0F;
            if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_00647D0F;
            field<uint32_t>(esp_unk, 0x10) = 0;
            field<uint32_t>(esp_unk, 0x14) = 6;
            do {
                if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                    if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                        if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647CFD;
                        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                    }
                    gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 3;
                }
            } while (edi_unk + 1 < 2);
        }
        if (field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xd0), 0x4) != 0) {
        }
        field<uint32_t>(esp_unk, 0xc) = eax_unk;
        if (field<uint32_t>(eax_unk, 0x4e8) != 3) {
            field<uint32_t>(esp_unk, 0x10) = 2;
            field<uint32_t>(esp_unk, 0x14) = 4;
            do {
                if (gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x10) != 6) {
                    if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                        if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647D75;
                        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                    }
                    gmem<uint32_t>(field<uint32_t>(esp_unk, 0xc) + esi_unk * 4 + 0x4E0) = 3;
                }
            } while (edi_unk + 1 < 2);
        }
    }
    _ft0 = fpu_top;
    _fp0 = g_00A17FF0;
    L_00647D97:;
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    r201 = sub_008380C0(ecx_unk);
    _fp0 = 0.0;
    if (!__df__) {
        if (_n) {
            if (gmem<uint32_t>(esp_after_call46 + 0x1C) + 0x498 - r201 >= _cb && r201 - (gmem<uint32_t>(esp_after_call46 + 0x1C) + 0x498) >= _cb) {
                t205 = gmem<uint32_t>(esp_after_call46 + 0x1C);
                t206 = gmem<uint32_t>(esp_after_call46 + 0x1C) + 0x498;
                guest_memcpy(gmem<uint32_t>(esp_after_call46 + 0x1C) + 0x498, r201, _cb);
            }
            __l_loop207:;
            if (_n) {
                gmem<uint32_t>(t206 + _cb) = gmem<uint32_t>(r201 + _cb);
                goto __l_loop207;
            }
        }
    }
    __l_loop208:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop208;
    }
    gmem<uint32_t>(esp_after_call46 + 0x38) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call46 + 0x34) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call46 + 0x30) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call46 + 0x2C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call46 + 0x28) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call46 + 0x24) = f2u(_fp0);
    if (field<uint32_t>(field<uint32_t>(t205, 0xd0), 0x4) != 0) {
    }
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x360) >= 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x108))) + 0x74), gmem<uint32_t>(gmem<uint32_t>(eax_unk + field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x894) + 0x360), esp_after_call0 + -4 + 0x30, esp_unk + 0x20);
    }
    _fp0 = field<uint32_t>(esp_unk, 0x20);
    _fp0 = _fp0 - field<uint32_t>(esp_unk, 0x2c);
    t211 = field<uint32_t>(esp_unk, 0x13c);
    field<uint32_t>(field<uint32_t>(esp_unk, 0x1c), 0x3c) = f2u(_fp0);
    return sub_008C68A1(t211 ^ esp_after_call0 + 12);
    L_006479D0:;
    L_00647A54:;
    L_00647AE9:;
    L_00647AFB:;
    L_00647B61:;
    L_00647BE7:;
    L_00647C6B:;
    L_00647CFD:;
    L_00647D0F:;
    L_00647D75:;
}
// 0x00647E40 - clAbnmlPuncture__vslot12_009BE1FC
// symbol-map: class clAbnmlPuncture, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlPuncture (RTTI vftable 0x9be1fc)
// @lift 00647E40
// @this ecx
// @branches 7
// @indirect 0
// @calls 00641FD0, 008F1BFA, 008380C0, 008F1C00, 008C68A1
uint32_t clAbnmlPuncture__vslot12_009BE1FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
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
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_unk = guest_undefined();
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
    _fp0 = _fp0 * g_00A179D0;
    _fp0 = _fp0 + field<uint32_t>(self, 0x10);
    gmem<uint32_t>(esp_after_call16 + 12) = f2u(_fp0);
    _fp2 = gmem<uint32_t>(esp_after_call16 + 12);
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
    _fp0 = 0.0;
    fpu_sw = fcompare(_fp0, field<uint32_t>(self, 0x1c));
    if (__pf__) {
        _ft0 = _ft0 + 2 & 7;
        _fp0 = g_00A18300;
    } else {
        _ft0 = _ft0 + 2 & 7;
        _fp0 = g_00A17FF0;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
    _fp1 = field<uint32_t>(self, 0x10);
    sub_008F1BFA();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call17 + 0x10) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call17 + 0x10);
    _fp1 = _fp1 * g_00A182F8;
    gmem<uint32_t>(esp_after_call17 + -4 + 0x14) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call17 + -4 + 0x14);
    _fp2 = _fp2 + gmem<uint32_t>(esp_after_call17 + -4 + 0x10);
    gmem<uint32_t>(esp_after_call17 + -4 + 0x10) = f2u(_fp2);
    _fp3 = gmem<uint32_t>(esp_after_call17 + -4 + 0x10);
    gmem<uint32_t>(esp_after_call17 + -4) = f2u(_fp3);
    r39 = sub_008380C0(ecx_clobber);
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(esp_after_call18 + 0x10);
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
    }
}
