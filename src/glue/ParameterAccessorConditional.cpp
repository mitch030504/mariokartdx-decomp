// ---------------------------------------------------------------------------
// ParameterAccessorConditional.cpp - reconstructed glue sources, group "ParameterAccessorConditional" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ParameterAccessorConditional.h"
#include "mkdx/glue/alias_of_ParameterAccessorConditional.h"
#include "mkdx/glue/length_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00886520 - ParameterAccessorConditional__vtable_init_00886520
// symbol-map: class ParameterAccessorConditional, confirmed, thiscall, 20 args
// installs the ParameterAccessorConditional vtable 0xa14c3c (constructor/destructor)
// @lift 00886520
// @this ecx
// @branches 16
// @indirect 2
// @calls 0088DCF0, 0088D4B0, 00830CA0, 00886910, 00886CD0, 00886DE0, 008B2BC6
uint32_t sub_00886520(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t80;
    uint32_t edi_unk = guest_undefined();
    uint32_t r87;
    uint32_t v_m1C = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t88;
    uint32_t v_m18 = guest_undefined();
    uint32_t t89;
    uint32_t t91;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r94;
    uint32_t t95;
    uint32_t esi_unk = guest_undefined();
    uint32_t t100;
    uint32_t t102;
    uint32_t g_exceptionList;
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t v_m8;
    uint32_t v_m20;
    uint32_t v_m34;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    int64_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a7;
    g_exceptionList = frame - 12;
    if ((int32_t)a1 >= 0) {
        gmem<uint32_t>(gmem<uint32_t>(a0) + (self * 8 - self) * 8 + 0x28) = a1;
        t80 = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x40) + a1 * 4);
        a1 = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x40) + a1 * 4);
        field<uint32_t>(d0, 0x4) = t80;
        v_m3C = 0;
        v_m38 = 0;
        v_m8 = 0;
        v_m20 = self;
        v_m34 = d0;
        v_m2C = a4;
        v_m28 = a3;
        v_m24 = a1;
        if ((int32_t)a2 >= 0) {
            _p = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x2c), 0x24) * a2;
            if (_p + field<uint32_t>(field<uint32_t>(a0, 0x10), 0x44) != 0) {
                a0 = _p + field<uint32_t>(field<uint32_t>(a0, 0x10), 0x44);
            }
            sub_0088DCF0(edi_unk + 0x3C, frame + 0x18);
            if (a4 == field<uint32_t>(edi_unk, 0x40)) goto L_00886648;
            if ((int32_t)field<uint32_t>(a4, 0x10) < 0) goto L_00886648;
            sub_0088D4B0(guest_undefined(), edi_unk, guest_undefined(), guest_undefined());
            v_m8 = 1;
            r87 = sub_00830CA0(0x20);
            if (r87 == 0) {
                t88 = field<uint32_t>(a0, 0x8c);
                t89 = v_m1C;
                field<uint32_t>(eax_unk, 0x4) = 0;
                gmem<uint32_t>(eax_unk) = 0xA14C3C;
                field<uint32_t>(eax_unk, 0xc) = 0;
                field<uint32_t>(eax_unk, 0x10) = t88;
                field<uint32_t>(eax_unk, 0x14) = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x40) + a1 * 4);
                t91 = v_m18;
                field<uint32_t>(eax_unk, 0x8) = 0xA144C4;
                field<uint32_t>(eax_unk, 0x18) = t89;
                field<uint32_t>(eax_unk, 0x1c) = t91;
                if (t91 == 0) goto L_0088662C;
                ++gmem<uint32_t>(ecx_unk);
            }
            sub_00886910();
            field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
            sub_00886CD0(ebp_unk - 0x18);
            if (field<uint32_t>(ebp_unk, 0xffffffc8) != 0) goto L_00886681;
        }
        r94 = sub_00830CA0(0x10);
        if (r94 == 0) {
            t95 = field<uint32_t>(a0, 0x8c);
            field<uint32_t>(eax_unk, 0x4) = 0;
            gmem<uint32_t>(eax_unk) = 0xA144C4;
            field<uint32_t>(eax_unk, 0x8) = t95;
            field<uint32_t>(eax_unk, 0xc) = esi_unk;
        }
        sub_00886910();
        if (field<uint32_t>(ebp_unk, 0xffffffc8) != 0) {
            L_00886681:;
            field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffc8), 0x4) = esi_unk;
            sub_00886DE0(field<uint32_t>(field<uint32_t>(a0, 0x80), 0x4), field<uint32_t>(a0, 0x80), field<uint32_t>(field<uint32_t>(a0, 0x80), 0x4));
            if (0x7FFFFFE - field<uint32_t>(a0, 0x84) < 1) {
                sub_008B2BC6(field<uint32_t>(a0, 0x84), guest_undefined(), guest_undefined(), 0x99C778);
            }
            t100 = field<uint32_t>(a0, 0x80);
            field<uint32_t>(a0, 0x84) = ecx_unk + 1;
            field<uint32_t>(t100, 0x4) = eax_unk;
            field<uint32_t>(eax_unk, 0x4) = eax_unk;
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
        if (field<uint32_t>(ebp_unk, 0xffffffcc) == 0) goto L_00886704;
        t102 = field<uint32_t>(ebp_unk, 0xffffffcc);
        --field<uint32_t>(ebp_unk, 0xffffffcc);
        if (gmem<uint32_t>(t102) != 0) goto L_00886704;
        if (field<uint32_t>(ebp_unk, 0xffffffc8) != 0) {
            invoke(field<uint32_t>(ebp_unk, 0xffffffc8), 1);
        }
        if (gmem<uint32_t>(esi_unk) != 0) goto L_00886704;
        if (field<uint32_t>(esi_unk, 0x4) != 0) goto L_00886704;
        --g_00EAF02C;
        free(esi_unk);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
    L_0088662C:;
    L_00886648:;
    L_00886704:;
}
// 0x008901D0 - ParameterAccessorConditional__dtor_00A14C3C
// symbol-map: class ParameterAccessorConditional, confirmed, thiscall, 4 args
// vtable slot 0 of ParameterAccessorConditional (RTTI vftable 0xa14c3c)
// @lift 008901D0
// @this ecx
// @branches 1
// @indirect 1
// @calls 00886CD0
uint32_t ParameterAccessorConditional__dtor_00A14C3C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00886CD0(self + 0x18, in_esi, a2);
    field<uint32_t>(self, 0x8) = 0xA1440C;
    gmem<uint32_t>(self) = 0xA1440C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00890210 - ParameterAccessorConditional__dtor_delete_00A14C3C
// symbol-map: class ParameterAccessorConditional, confirmed, thiscall
// vtable slot 1 of ParameterAccessorConditional (RTTI vftable 0xa14c3c)
// @lift 00890210
// @this ecx
// @branches 0
// @indirect 1
// @calls 00892330
uint32_t ParameterAccessorConditional__dtor_delete_00A14C3C(uint32_t self, uint32_t in_esi)
{
    invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x4), in_esi);
    return sub_00892330(field<uint32_t>(self, 0x18), guest_undefined(), guest_undefined(), guest_undefined());
}
// 0x00890230 - ParameterAccessorConditional__vslot4_00A14C3C
// symbol-map: class ParameterAccessorConditional, confirmed, cdecl
// vtable slot 4 of ParameterAccessorConditional (RTTI vftable 0xa14c3c)
// @lift 00890230
// @branches 0
// @indirect 1
uint32_t ParameterAccessorConditional__vslot4_00A14C3C()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x8), 0x10));
}
// 0x00892330 - ParameterAccessorConditional__helper_00892330
// symbol-map: likely, thiscall
// helper used only by ParameterAccessorConditional methods (1/1 named callers)
// @lift 00892330
// @this ecx
// @branches 16
// @indirect 1
uint32_t sub_00892330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x4) == 0) goto L_0089237A;
    do {
        if (gmem<uint32_t>(ecx_unk) > 6) goto L_00892391;
        _jt = gmem<uint32_t>(esi_unk * 4 + 0x8923A0);
        if (_jt == 0x89234E) goto L_0089234E;
        if (_jt == 0x89235E) goto L_0089235E;
        if (_jt == 0x89236E) goto L_0089236E;
        if (_jt == 0x892373) goto L_00892373;
        if (_jt == 0x89237E) goto L_0089237E;
        if (_jt == 0x892385) {
            if (_jt == 0x89238C) goto L_0089238C;
    return invoke(_jt);
            L_0089234E:;
            if ((int32_t)eax_unk >= (int32_t)field<uint32_t>(ecx_unk, 0x4)) goto L_00892391;
            do {
                return gmem<uint32_t>(gmem<uint32_t>(self) + (edx_unk + edx_unk * 2) * 4 + 8);
                L_0089235E:;
                if ((int32_t)eax_unk > (int32_t)field<uint32_t>(ecx_unk, 0x4)) goto L_00892391;
                L_00892363:;
                return gmem<uint32_t>(gmem<uint32_t>(self) + (edx_unk + edx_unk * 2) * 4 + 8);
                L_0089236E:;
                if (eax_unk != field<uint32_t>(ecx_unk, 0x4)) goto L_00892391;
                L_00892373:;
                L_0089237A:;
    return guest_undefined();
                L_0089237E:;
            } while (eax_unk != field<uint32_t>(ecx_unk, 0x4));
        } else {
            if ((int32_t)eax_unk >= (int32_t)field<uint32_t>(ecx_unk, 0x4)) goto L_00892363;
            goto L_00892391;
            L_0089238C:;
            if ((int32_t)eax_unk > (int32_t)field<uint32_t>(ecx_unk, 0x4)) goto L_00892373;
        }
    } while (edx_unk + 1 < field<uint32_t>(self, 0x4));
    return guest_undefined();
    L_00892391:;
}
    }
}
