// ---------------------------------------------------------------------------
// HitPlane.cpp - reconstructed glue sources, group "HitPlane" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/HitPlane.h"
#include "mkdx/glue/clFogCube.h"
#include "mkdx/glue/map.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0060CCD0 - alias_of_HitPlane__helper_007460B0_0060CCD0
// symbol-map: confirmed, cdecl
// single-call wrapper around HitPlane__helper_007460B0
// @lift 0060CCD0
// @branches 5
// @indirect 0
// @calls 007460B0
uint32_t sub_0060CCD0(uint32_t in_esi)
{
    if (gmem<uint32_t>(in_esi) == 8) {
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x10), 0x29) != 0) {
            if (field<uint8_t>(field<uint32_t>(in_esi, 0x10), 0xc78ee) == 0) goto L_0060CCF4;
            sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1, guest_undefined());
        }
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x14), 0x29) == 0) goto L_0060CD13;
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x14), 0xc78ee) == 0) goto L_0060CD13;
        sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1, guest_undefined());
    }
    return guest_undefined();
    L_0060CCF4:;
    L_0060CD13:;
}
// 0x0060CD20 - alias_of_HitPlane__helper_007460B0_0060CD20
// symbol-map: confirmed, cdecl
// single-call wrapper around HitPlane__helper_007460B0
// @lift 0060CD20
// @branches 5
// @indirect 0
// @calls 007460B0
uint32_t sub_0060CD20(uint32_t in_esi)
{
    if (gmem<uint32_t>(in_esi) == 8) {
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x10), 0x29) != 0) {
            if (field<uint8_t>(field<uint32_t>(in_esi, 0x10), 0xc78ee) == 0) goto L_0060CD44;
            sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 2, guest_undefined());
        }
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x14), 0x29) == 0) goto L_0060CD63;
        if (field<uint8_t>(field<uint32_t>(in_esi, 0x14), 0xc78ee) == 0) goto L_0060CD63;
        sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 2, guest_undefined());
    }
    return guest_undefined();
    L_0060CD44:;
    L_0060CD63:;
}
// 0x0073B450 - HitPlane__vtable_init_0073B450
// symbol-map: class HitPlane, confirmed, stdcall, 4 args
// installs the HitPlane vtable 0xa1198c (constructor/destructor)
// @lift 0073B450
// @this ecx
// @branches 8
// @indirect 8
// @calls 0073E0B0, 008C69E3, 00836B40, 0076BB50, 0068DDF0, 00744F00, 00744D30, 00744660
uint32_t sub_0073B450(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t95;
    uint32_t t97;
    uint32_t t109;
    uint32_t t111;
    uint32_t t114;
    uint32_t eax_unk = guest_undefined();
    uint32_t t116;
    uint32_t t118;
    uint32_t t120;
    uint32_t t122;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r124;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    g_exceptionList = frame - 12;
    v_m8 = 14;
    sub_0073E0B0(self, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x8FADC5, 0xFFFFFFFF, a4);
    if (field<uint32_t>(a0, 0x18cc58) != 0) {
        t95 = field<uint32_t>(a0, 0x18cc58);
        --g_00EAF02C;
        free(t95);
        field<uint32_t>(a0, 0x18cc58) = 0;
    }
    if (field<uint32_t>(a0, 0x18cc54) != 0) {
        t97 = field<uint32_t>(a0, 0x18cc54);
        --g_00EAF02C;
        free(t97);
        field<uint32_t>(a0, 0x18cc54) = 0;
    }
    v_m14 = a0 + 0x18CC98;
    field<uint32_t>(a0, 0x18cc98) = 0xA1198C;
    v_m8 = 15;
    sub_008C69E3(a0 + 0x18CC98 + 0x38, 12, 4, 0x625D90);
    v_m8 = 13;
    sub_008C69E3(a0 + 0x18CC98 + 8, 12, 4, 0x625D90);
    v_m8 = 12;
    sub_008C69E3(a0 + 0x18CC68, a0 + 0x18CC68, 12, 4, 0x625D90);
    v_m8 = 11;
    sub_008C69E3(a0 + 0x18CBF4, 12, 8, 0x625D90);
    v_m8 = 10;
    sub_008C69E3(a0 + 0x18CB94, 12, 8, 0x625D90);
    v_m8 = 9;
    sub_00836B40(a0 + 0x18CA40);
    v_m8 = 8;
    sub_00836B40(a0 + 0x18C8FC);
    v_m8 = 7;
    field<uint32_t>(a0, 0xc77bc) = 0x9F5E9C;
    sub_0076BB50(a0 + 0xC77BC);
    v_m8 = 6;
    sub_0076BB50(a0 + 0x267C);
    sub_0068DDF0();
    if (field<uint32_t>(a0, 0x2650) != 0) {
        t109 = field<uint32_t>(a0, 0x2650);
        --g_00EAF02C;
        free(t109);
        field<uint32_t>(a0, 0x2650) = 0;
    }
    field<uint32_t>(a0, 0x2658) = 0;
    if (field<uint32_t>(a0, 0x2644) != 0) {
        t111 = field<uint32_t>(a0, 0x2644);
        --g_00EAF02C;
        free(t111);
        field<uint32_t>(a0, 0x2644) = 0;
    }
    field<uint32_t>(a0, 0x264c) = 0;
    v_m8 = 2;
    sub_00744F00(field<uint32_t>(a0, 0x2618));
    t114 = field<uint32_t>(a0, 0x2618);
    v_m14 = field<uint32_t>(a0, 0x2618);
    if (t114 != 0) {
        sub_00744D30(eax_unk);
        t116 = field<uint32_t>(a0, 0x2618);
        --g_00EAF02C;
        free(t116, t116);
        field<uint32_t>(a0, 0x2618) = 0;
    }
    if (field<uint32_t>(a0, 0x25ac) != 0) {
        t118 = field<uint32_t>(a0, 0x25ac);
        --g_00EAF02C;
        free(t118);
        field<uint32_t>(a0, 0x25ac) = 0;
    }
    if (field<uint32_t>(a0, 0x2608) != 0) {
        t120 = field<uint32_t>(a0, 0x2608);
        --g_00EAF02C;
        free(t120);
        field<uint32_t>(a0, 0x2608) = 0;
    }
    field<uint32_t>(a0, 0x2610) = 0;
    if (field<uint32_t>(a0, 0x2548) != 0) {
        t122 = field<uint32_t>(a0, 0x2548);
        --g_00EAF02C;
        free(t122);
        field<uint32_t>(a0, 0x2548) = 0;
    }
    field<uint32_t>(a0, 0x2550) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r124 = sub_00744660(a0 + 0x20);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r124;
}
// 0x0073BCC0 - HitPlane__member_0073BCC0
// symbol-map: class HitPlane, likely, thiscall
// member of HitPlane inferred from its field signature (no role recovered)
// @lift 0073BCC0
// @branches 4
// @indirect 0
uint32_t HitPlane__member_0073BCC0(uint32_t in_eax, uint32_t in_edi)
{
    uint32_t ecx_unk = guest_undefined();
    (void)in_edi;
    if (field<uint32_t>(in_eax, 0x264c) > 0) {
        do {
            gmem<uint32_t>(field<uint32_t>(in_eax, 0x2644) + ecx_unk * 4) = 0;
        } while (ecx_unk + 1 < field<uint32_t>(in_eax, 0x264c));
    }
    if (field<uint32_t>(in_eax, 0x2658) > 0) {
        do {
            gmem<uint32_t>(field<uint32_t>(in_eax, 0x2650) + ecx_unk * 4) = 0;
        } while (ecx_unk + 1 < field<uint32_t>(in_eax, 0x2658));
    }
    field<uint16_t>(in_eax, 0x265c) = 0x101;
    return in_eax;
}
// 0x0073F990 - HitPlane__member_0073F990
// symbol-map: class HitPlane, likely, cdecl
// member of HitPlane inferred from its field signature (no role recovered)
// @lift 0073F990
// @branches 10
// @indirect 0
// @calls 0040F4E0, 00847D70
uint32_t HitPlane__member_0073F990(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_edi;
    _d = field<uint32_t>(in_esi, 0x2648);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x2644) + _n / _d * 4) & c << 1) != 0) {
        if (field<uint8_t>(in_esi, 0x265e) != 0) goto L_0073FA1F;
        if (field<uint32_t>(in_esi, 0x2598) == 0) goto L_0073FA1F;
        sub_0040F4E0(_n % _d);
        if ((int32_t)field<uint32_t>(in_esi, 0x2590) <= 0) goto L_0073FA1F;
        goto L_0073F9E0;
        do {
            if (gmem<uint32_t>(field<uint32_t>(in_esi, 0x2598) + ebx_unk * 4) != 0) {
                if (field<uint32_t>(in_esi, 0x25ac) != 0) {
                    if (in_esi + 0x25B0 == 0) goto L_0073FA0D;
                    if (ebx_unk >= field<uint32_t>(in_esi, 0x25b0)) goto L_0073FA16;
                    if (gmem<uint8_t>(in_esi + 0x25B0 + ebx_unk * 1 + 4) == 0) goto L_0073FA16;
                }
                sub_00847D70();
            }
        } while ((int32_t)(ebx_unk + 1) < (int32_t)field<uint32_t>(in_esi, 0x2590));
    }
    return guest_undefined();
    L_0073F9E0:;
    L_0073FA0D:;
    L_0073FA16:;
    L_0073FA1F:;
}
// 0x0073FC60 - HitPlane__member_0073FC60
// symbol-map: class HitPlane, likely, cdecl
// member of HitPlane inferred from its field signature (no role recovered)
// @lift 0073FC60
// @branches 10
// @indirect 0
// @calls 00847E10, 007460B0
uint32_t HitPlane__member_0073FC60(uint32_t in_esi, uint32_t in_edi)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)in_edi;
    _d = field<uint32_t>(in_esi, 0x2648);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x2644) + _n / _d * 4) & c << 1) != 0) {
        if (field<uint8_t>(in_esi, 0x265e) != 0) goto L_0073FCEA;
        if (field<uint32_t>(in_esi, 0x2594) != 0) {
            if ((int32_t)field<uint32_t>(in_esi, 0x2590) <= 0) goto L_0073FCDD;
            do {
                if (gmem<uint32_t>(field<uint32_t>(in_esi, 0x2594) + edi_unk * 4) != 0) {
                    if (field<uint32_t>(in_esi, 0x25ac) != 0) {
                        if (in_esi + 0x25B0 == 0) goto L_0073FCCD;
                        if (edi_unk >= field<uint32_t>(in_esi, 0x25b0)) goto L_0073FCD4;
                        if (gmem<uint8_t>(in_esi + 0x25B0 + edi_unk * 1 + 4) == 0) goto L_0073FCD4;
                    }
                    sub_00847E10();
                }
            } while ((int32_t)(edi_unk + 1) < (int32_t)field<uint32_t>(in_esi, 0x2590));
        }
        sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 2, guest_undefined());
    }
    return guest_undefined();
    L_0073FCCD:;
    L_0073FCD4:;
    L_0073FCDD:;
    L_0073FCEA:;
}
// 0x0073FCF0 - HitPlane__member_0073FCF0
// symbol-map: class HitPlane, likely, cdecl
// member of HitPlane inferred from its field signature (no role recovered)
// @lift 0073FCF0
// @this ecx
// @branches 10
// @indirect 0
// @calls 00847E60, 007460B0
uint32_t HitPlane__member_0073FCF0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_edi;
    _d = field<uint32_t>(in_esi, 0x2648);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x2644) + _n / _d * 4) & c << 1) != 0) {
        if (field<uint8_t>(in_esi, 0x265e) != 0) goto L_0073FD7A;
        if (field<uint32_t>(in_esi, 0x2594) == 0) goto L_0073FD7A;
        if ((int32_t)field<uint32_t>(in_esi, 0x2590) > 0) {
            do {
                if (gmem<uint32_t>(field<uint32_t>(in_esi, 0x2594) + edi_unk * 4) != 0) {
                    if (field<uint32_t>(in_esi, 0x25ac) != 0) {
                        if (in_esi + 0x25B0 == 0) goto L_0073FD5D;
                        if (edi_unk >= field<uint32_t>(in_esi, 0x25b0)) goto L_0073FD64;
                        if (gmem<uint8_t>(in_esi + 0x25B0 + edi_unk * 1 + 4) == 0) goto L_0073FD64;
                    }
                    sub_00847E60(guest_undefined(), guest_undefined(), guest_undefined());
                }
            } while ((int32_t)(edi_unk + 1) < (int32_t)field<uint32_t>(in_esi, 0x2590));
        }
        sub_007460B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 3, guest_undefined());
    }
    return guest_undefined();
    L_0073FD5D:;
    L_0073FD64:;
    L_0073FD7A:;
}
// 0x00740F90 - fnptr_cltaskbase_vtable_init_00740_00740F90
// symbol-map: likely, thiscall
// function pointer installed by clTaskBase__vtable_init_00740AA0
// @lift 00740F90
// @this ecx
// @branches 7
// @indirect 0
// @calls 00430150, 0073FCF0
uint32_t fnptr_cltaskbase_vtable_init_00740_00740F90(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t r23;
    uint32_t t24;
    uint32_t t26;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp1;
    double _fp0;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x2540) != 0) {
        if (g_00EAD0B0 == 0) goto L_0074103B;
        field<uint8_t>(g_00EAD0B0, 0x44a7) = 1;
        if (g_00EAEE88 != 0) {
            r23 = sub_00430150(g_00EAEE88);
            _ft0 = fpu_top;
            _fp0 = g_00992698;
            t24 = field<uint32_t>(r23, 0x8);
            t26 = field<uint32_t>(r23, 0x4);
            v_m10 = gmem<uint32_t>(r23);
            _fp1 = gmem<uint32_t>(r23);
            fpu_sw = fcompare(_fp1, _fp0);
            v_m8 = t24;
            v_mC = t26;
            _fp0 = _fp1;
            if (((uint8_t)((t24 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, g_00A182B8);
                if (__pf__) goto L_00741033;
                _ft0 = _ft0 + 1 & 7;
                _fp0 = g_00A182B4;
                _fp1 = v_m8_unk;
                fpu_sw = fcompare(_fp1, _fp0);
                _fp0 = _fp1;
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00741031;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, g_00A182B0);
                if (!__pf__) goto L_0074103B;
    return sub_0073FCF0();
            }
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
    }
    sub_0073FCF0();
    L_0074103B:;
    return guest_undefined();
    L_00741031:;
    L_00741033:;
}
// 0x007460B0 - HitPlane__helper_007460B0
// symbol-map: likely, stdcall, 4 args
// helper with a HitPlane plurality among named callers (2/4)
// @lift 007460B0
// @this ecx
// @branches 8
// @indirect 2
uint32_t sub_007460B0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint64_t _n = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    if (in_eax + 0x10 != in_eax + field<uint32_t>(in_eax, 0xc) * 4 + 0x10) {
        do {
            if (field<uint8_t>(in_eax, 0x10424) != 0) {
                if (field<uint8_t>(ecx_unk, 0xb1) != 0) goto L_007460EC;
            }
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24), a0);
            L_007460EC:;
        } while (esi_unk + 4 != in_eax + field<uint32_t>(in_eax, 0xc) * 4 + 0x10);
    }
    if (field<uint32_t>(in_eax, 0x410) != 0) {
        _d = field<uint32_t>(field<uint32_t>(in_eax, 0x410), 0x20);
        if ((gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x410), 0x1c) + _n / _d * 4) & c << 1) == 0) goto L_0074613C;
        do {
            if (gmem<uint32_t>(esi_unk) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 0x24), a0);
            }
        } while (edi_unk - 1 != 0);
    }
    return guest_undefined();
    L_0074613C:;
}
// 0x00847E60 - HitPlane__helper_00847E60
// symbol-map: likely, cdecl
// helper used only by HitPlane methods (1/1 named callers)
// @lift 00847E60
// @this ecx
// @branches 5
// @indirect 2
uint32_t sub_00847E60(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0x18) != 0) {
        if ((g_00EAF4C8 & 1) != 0) {
            if (field<uint32_t>(in_eax, 0x4) == 0) goto L_00847E87;
        }
        if (ecx_unk != 0) {
            if (g_00EAF4C4 == 0) {
    return invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x30));
            }
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x3C), g_00EAF4B0, g_00EAF4C4);
        }
    }
    return guest_undefined();
    L_00847E87:;
}
// 0x0085B3F0 - HitPlane__vtable_init_0085B3F0
// symbol-map: class HitPlane, confirmed, thiscall
// installs the HitPlane vtable 0xa1198c (constructor/destructor)
// @lift 0085B3F0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C6920
uint32_t sub_0085B3F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    double _fp0;
    (void)a0;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA1198C;
    sub_008C6920(self, self + 8, 12, 4, 0x431230, 0x625D90, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x8F4986, 0xFFFFFFFF, a2);
    v_m8 = 0;
    sub_008C6920(self + 0x38, 12, 4, 0x431230, 0x625D90);
    _fp0 = 0.0;
    field<uint32_t>(self, 0x70) = f2u(_fp0);
    field<uint32_t>(self, 0x6c) = f2u(_fp0);
    field<uint32_t>(self, 0x68) = f2u(_fp0);
    field<uint32_t>(self, 0x4) = 0;
    field<uint32_t>(self, 0x8) = f2u(_fp0);
    gmem<uint32_t>(self + 8 + 4) = f2u(_fp0);
    gmem<uint32_t>(self + 8 + 8) = f2u(_fp0);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    field<uint32_t>(self, 0x18) = f2u(_fp0);
    field<uint32_t>(self, 0x1c) = f2u(_fp0);
    field<uint32_t>(self, 0x20) = f2u(_fp0);
    field<uint32_t>(self, 0x24) = f2u(_fp0);
    field<uint32_t>(self, 0x28) = f2u(_fp0);
    field<uint32_t>(self, 0x2c) = f2u(_fp0);
    field<uint32_t>(self, 0x30) = f2u(_fp0);
    field<uint32_t>(self, 0x34) = f2u(_fp0);
    field<uint32_t>(self, 0x38) = f2u(_fp0);
    gmem<uint32_t>(self + 0x38 + 4) = f2u(_fp0);
    gmem<uint32_t>(self + 0x38 + 8) = f2u(_fp0);
    field<uint32_t>(self, 0x44) = f2u(_fp0);
    field<uint32_t>(self, 0x48) = f2u(_fp0);
    field<uint32_t>(self, 0x4c) = f2u(_fp0);
    field<uint32_t>(self, 0x50) = f2u(_fp0);
    field<uint32_t>(self, 0x54) = f2u(_fp0);
    field<uint32_t>(self, 0x58) = f2u(_fp0);
    field<uint32_t>(self, 0x5c) = f2u(_fp0);
    field<uint32_t>(self, 0x60) = f2u(_fp0);
    field<uint32_t>(self, 0x64) = f2u(_fp0);
    field<uint32_t>(self, 0x68) = f2u(_fp0);
    field<uint32_t>(self, 0x6c) = f2u(_fp0);
    field<uint32_t>(self, 0x70) = f2u(_fp0);
    field<uint32_t>(self, 0x74) = f2u(_fp0);
    g_exceptionList = v_m10;
    return self;
}
// 0x0085B4D0 - HitPlane__vtable_init_0085B4D0
// symbol-map: class HitPlane, confirmed, thiscall, 4 args
// installs the HitPlane vtable 0xa1198c (constructor/destructor)
// @lift 0085B4D0
// @this ecx
// @branches 1
// @indirect 1
// @calls 008C69E3
uint32_t sub_0085B4D0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA1198C;
    v_m8 = 0;
    sub_008C69E3(self, self + 0x38, 12, 4, 0x625D90, g_00A57ABC ^ frame, in_esi, self, g_exceptionList, 0x8F2F16, 0xFFFFFFFF, a2);
    v_m8 = 0xFFFFFFFF;
    sub_008C69E3(self + 8, self + 8, 12, 4, 0x625D90);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x0085B560 - HitPlane__vtable_init_0085B560
// symbol-map: class HitPlane, confirmed, thiscall
// installs the HitPlane vtable 0xa1198c (constructor/destructor)
// @lift 0085B560
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C69E3
uint32_t sub_0085B560(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r4;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA1198C;
    v_m8 = 0;
    sub_008C69E3(self, self + 0x38, 12, 4, 0x625D90, g_00A57ABC ^ frame, in_esi, self, g_exceptionList, 0x8F2F16, 0xFFFFFFFF, a1);
    v_m8 = 0xFFFFFFFF;
    r4 = sub_008C69E3(self + 8, 12, 4, 0x625D90);
    g_exceptionList = v_m10;
    return r4;
}
// 0x00872BF0 - HitPlane__vtable_init_00872BF0
// symbol-map: class HitPlane, confirmed, thiscall, 4 args
// installs the HitPlane vtable 0xa1198c (constructor/destructor)
// @lift 00872BF0
// @this ecx
// @branches 3
// @indirect 2
// @calls 008C69E3
uint32_t sub_00872BF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    g_exceptionList = frame - 12;
    v_m14 = self;
    if (((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) & 2) != 0) {
        sub_008C69E3(self, self, 0x7C, field<uint32_t>(self, 0xfffffffc), 0x85B560);
        if (((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) & 1) != 0) {
            --g_00EAF02C;
            free(self - 4);
        }
        g_exceptionList = v_m10;
        return self - 4;
    }
    gmem<uint32_t>(self) = 0xA1198C;
    v_m8 = 0;
    sub_008C69E3(self + 0x38, self + 0x38, 12, 4, 0x625D90);
    v_m8 = 0xFFFFFFFF;
    sub_008C69E3(self + 8, 12, 4, 0x625D90);
    if (((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = v_m10;
    return self;
}
    }
}
