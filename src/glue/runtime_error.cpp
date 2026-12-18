// ---------------------------------------------------------------------------
// runtime_error.cpp - reconstructed glue sources, group "runtime_error" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/runtime_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008933A0 - runtime_error__vtable_init_008933A0
// symbol-map: class runtime_error, confirmed, thiscall
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 008933A0
// @this ecx
// @branches 7
// @indirect 2
// @calls 00404CA0, 008C6E44, 00404BA0
uint32_t sub_008933A0(uint32_t self, uint32_t in_esi, uint32_t a2)
{
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a2;
    v_m8 = 0;
    if (field<uint8_t>(self, 0x8) <= 7) {
        _jt = gmem<uint32_t>(field<uint8_t>(self, 0x8) * 4 + 0x89344C);
        if (_jt != 0x8933BB) {
            if (_jt == 0x8933CD) goto L_008933CD;
            if (_jt == 0x8933E6) goto L_008933E6;
            if (_jt == 0x893402) goto L_00893402;
    return invoke(_jt);
        }
        sub_00404CA0(in_esi, 0x99CEA0);
        return in_esi;
        L_008933CD:;
        if (gmem<uint32_t>(ecx_unk) != edx_unk) goto L_008933D8;
        L_008933D8:;
        sub_00404CA0(in_esi, ecx_unk);
        return in_esi;
        L_008933E6:;
        if (gmem<uint8_t>(ecx_unk) != (uint8_t)edx_unk) goto L_008933F4;
        L_008933F4:;
        sub_00404CA0(in_esi, eax_unk);
        return in_esi;
        L_00893402:;
        v_m8 = 0xA160AC;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x10, frame - 4);
        v_m14 = 0x944660;
        sub_008C6E44(frame - 0x10, frame - 0x10, 0xA32640);
    }
    field<uint32_t>(esi_unk, 0x14) = 15;
    field<uint32_t>(esi_unk, 0x10) = edx_unk;
    gmem<uint8_t>(esi_unk) = (uint8_t)edx_unk;
    sub_00404BA0(esi_unk, 0x99CEA0, edx_unk);
    return esi_unk;
}
// 0x00893470 - runtime_error__vtable_init_00893470
// symbol-map: class runtime_error, confirmed, thiscall
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 00893470
// @this ecx
// @branches 10
// @indirect 4
// @calls 008C6E44, 008F1A20
uint32_t sub_00893470(uint32_t self, uint32_t a1)
{
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t fpu_top = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t _ft0;
    uint32_t v_m20;
    uint32_t v_m2C;
    double _fp0;
    (void)a1;
    if (field<uint8_t>(self, 0x8) <= 7) {
        _jt = gmem<uint32_t>(field<uint8_t>(self, 0x8) * 4 + 0x893554);
        if (_jt != 0x89348A) {
            if (_jt == 0x893490) goto L_00893490;
            if (_jt == 0x8934C6) goto L_008934C6;
            if (_jt == 0x893518) goto L_00893518;
            if (_jt == 0x893523) goto L_00893523;
            if (_jt == 0x89354C) goto L_0089354C;
    return invoke(_jt);
        }
        return gmem<uint32_t>(ecx_unk);
        L_00893490:;
        if (gmem<uint32_t>(ecx_unk) < 0x7FFFFFFF) goto L_0089354E;
        v_m8 = 0xA160D0;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x10, frame - 4);
        v_m14 = 0x944660;
        sub_008C6E44(frame - 0x10, frame - 0x10, 0xA32640);
        L_008934C6:;
        _fp0 = g_00A17958;
        fpu_sw = fcompare(_fp0, gmem<uint64_t>(ecx_unk));
        if (!__pf__) {
            _fp0 = g_00A17950;
            fpu_sw = fcompare(_fp0, gmem<uint64_t>(ecx_unk));
            if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_008934EF;
            _ft0 = fpu_top;
            _fp0 = gmem<uint64_t>(ecx_unk);
    return sub_008F1A20();
        }
        v_m8 = 0xA160F4;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x1C, frame - 4);
        v_m20 = 0x944660;
        sub_008C6E44(frame - 0x1C, 0xA32640);
        L_00893518:;
        return gmem<uint8_t>(ecx_unk) != 0 & 0xFF;
        L_00893523:;
        v_m8 = 0xA16118;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x28, frame - 4);
        v_m2C = 0x944660;
        sub_008C6E44(frame - 0x28, 0xA32640);
    }
    L_0089354E:;
    return guest_undefined();
    L_008934EF:;
    L_0089354C:;
}
// 0x00893580 - runtime_error__vtable_init_00893580
// symbol-map: class runtime_error, confirmed, thiscall
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 00893580
// @this ecx
// @branches 10
// @indirect 4
// @calls 008C6E44
double sub_00893580(uint32_t self, uint32_t a1)
{
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m6;
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m28;
    uint32_t v_m34;
    double _fp0;
    (void)a1;
    if (field<uint8_t>(self, 0x8) <= 7) {
        _jt = gmem<uint32_t>(field<uint8_t>(self, 0x8) * 4 + 0x893674);
        if (_jt != 0x89359A) {
            if (_jt == 0x8935CD) goto L_008935CD;
            if (_jt == 0x8935D3) goto L_008935D3;
            if (_jt == 0x893637) goto L_00893637;
            if (_jt == 0x893642) goto L_00893642;
            if (_jt == 0x89366B) goto L_0089366B;
    return invoke(_jt);
        }
        if ((int32_t)gmem<uint32_t>(ecx_unk) >= 0) goto L_0089366D;
        v_m8 = 0xA16138;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x18, frame - 4);
        v_m1C = 0x944660;
        sub_008C6E44(frame - 0x18, frame - 0x18, 0xA32640);
        L_008935CD:;
        return gmem<uint32_t>(ecx_unk);
        L_008935D3:;
        _fp0 = 0.0;
        fpu_sw = fcompare(_fp0, gmem<uint64_t>(ecx_unk));
        if (!__pf__) {
            _fp0 = g_00A17830;
            fpu_sw = fcompare(_fp0, gmem<uint64_t>(ecx_unk));
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_0089360E;
            _fp0 = gmem<uint64_t>(ecx_unk);
            v_m6 = fpu_get_cw();
            v_mC = fpu_get_cw() | 0xC00;
            fpu_set_cw(fpu_get_cw() | 0xC00);
            v_m10 = _fp0;
            fpu_set_cw(fpu_get_cw());
            return _fp0;
        }
        v_mC = 0xA16174;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x24, frame - 8);
        v_m28 = 0x944660;
        sub_008C6E44(frame - 0x24, 0xA32640);
        L_00893637:;
        return gmem<uint8_t>(ecx_unk) != 0 & 0xFF;
        L_00893642:;
        v_mC = 0xA16198;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x30, frame - 8);
        v_m34 = 0x944660;
        sub_008C6E44(frame - 0x30, 0xA32640);
    }
    L_0089366D:;
    return guest_undefined();
    L_0089360E:;
    L_0089366B:;
}
// 0x008936A0 - runtime_error__vtable_init_008936A0
// symbol-map: class runtime_error, confirmed, cdecl
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 008936A0
// @branches 9
// @indirect 2
// @calls 008C6E44
uint32_t sub_008936A0(uint32_t in_eax, uint32_t a1)
{
    uint32_t _jt;
    uint32_t fpu_top = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t14;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0;
    (void)a1;
    if (field<uint8_t>(in_eax, 0x8) <= 7) {
        _jt = gmem<uint32_t>(field<uint8_t>(in_eax, 0x8) * 4 + 0x893714);
        if (_jt != 0x8936B6) {
            if (_jt == 0x8936BC) goto L_008936BC;
            if (_jt == 0x8936D2) goto L_008936D2;
            if (_jt == 0x8936D8) goto L_008936D8;
            if (_jt == 0x8936E3) goto L_008936E3;
            if (_jt == 0x89370C) goto L_0089370C;
    return invoke(_jt);
        }
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(eax_unk);
    return guest_undefined();
        L_008936BC:;
        _ft0 = fpu_top;
        t14 = gmem<uint32_t>(eax_unk);
        v_m8 = gmem<uint32_t>(eax_unk);
        _fp0 = gmem<uint32_t>(eax_unk);
        if ((int32_t)t14 >= 0) goto L_0089370E;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 + g_00A17838;
    return guest_undefined();
        L_008936D2:;
        _ft0 = fpu_top;
        _fp0 = gmem<uint64_t>(eax_unk);
    return guest_undefined();
        L_008936D8:;
        if (gmem<uint8_t>(eax_unk) == 0) goto L_0089370C;
        _ft0 = fpu_top;
        _fp0 = 1.0;
    return guest_undefined();
        L_008936E3:;
        v_m8 = 0xA161B8;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x10, frame - 4);
        v_m14 = 0x944660;
        sub_008C6E44(frame - 0x10, 0xA32640);
    }
    _ft0 = fpu_top;
    _fp0 = 0.0;
    L_0089370E:;
    return guest_undefined();
    L_0089370C:;
}
// 0x008B2C90 - runtime_error__vtable_init_008B2C90
// symbol-map: class runtime_error, confirmed, cdecl
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 008B2C90
// @branches 0
// @indirect 0
// @calls 008C690E, 008C6E44
uint32_t sub_008B2C90(uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10;
    (void)in_edi;
    (void)a2;
    a0 = a0;
    sub_008C690E(frame - 12, frame + 8);
    v_m10 = 0x944660;
    sub_008C6E44(frame - 12, 0xA32640);
    return guest_undefined();
}
// 0x008B3DBC - runtime_error__vtable_init_008B3DBC
// symbol-map: class runtime_error, confirmed, cdecl
// installs the runtime_error vtable 0x944660 (constructor/destructor)
// @lift 008B3DBC
// @branches 10
// @indirect 0
// @calls 008C690E, 008C6E44, 008C6B52, 008C6FAE, 0074F790
uint32_t sub_008B3DBC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r22;
    uint32_t stack_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r23;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a2 == 0) {
        a2 = 0x99F680;
        sub_008C690E(frame - 12, frame + 0x10);
        v_m10 = 0x944660;
        sub_008C6E44(frame - 12, 0xA32640);
    }
    if (gmem<uint8_t>(a2) == 0x2A) {
        if (field<uint8_t>(a2, 0x1) == 0) goto L_008B3E3F;
    }
    if (field<uint32_t>(ebp_unk, 0xc) == 0) {
        if (field<uint32_t>(ebp_unk, 0xc) != 0x3F) {
            do {
                if ((field<uint32_t>(ebp_unk, 0xc) & (int32_t)c >> (c << 1)) != 0) {
                    sub_008C6B52(edi_unk, a2);
                }
            } while ((int32_t)(edi_unk + 1) <= 5);
        }
    }
    r22 = sub_008C6B52(0);
    field<uint32_t>(ebp_unk, 0x10) = r22;
    if (r22 != 0) {
        L_008B3E3F:;
    } else {
        if (field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x1c) != 0) goto L_008B3E56;
        L_008B3E56:;
        r23 = sub_008C6FAE(stack_unk, eax_unk, 0x9B0DE4);
        if (r23 == 0) goto L_008B3E72;
    }
    sub_0074F790(field<uint32_t>(ebp_unk, 0x8) + 0x1C);
    L_008B3E72:;
    return field<uint32_t>(ebp_unk, 0x8);
}
    }
}
