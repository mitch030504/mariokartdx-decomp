// ---------------------------------------------------------------------------
// sort.cpp - reconstructed glue sources, group "sort" (18 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/sort.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A3ED0 - vfx__helper_008A3ED0
// symbol-map: likely
// vfx helper called by 1 caller(s), e.g. vfx_submit_record_004C25C0
// @lift 008A3ED0
// @branches 7
// @indirect 0
// @calls 008A4210
uint32_t sub_008A3ED0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t v_m8 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    if (field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x4) != 0) {
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x8) > 0) {
            do {
                if (gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x4) + esi_unk * 4) != 0) {
                    if (field<uint32_t>(eax_unk, 0x4) == 0) goto L_008A3F1C;
                    if (field<uint32_t>(eax_unk, 0x8) <= 1) goto L_008A3F1C;
                    sub_008A4210(field<uint32_t>(eax_unk, 0x4) + ecx_unk * 4, field<uint32_t>(eax_unk, 0x4), field<uint32_t>(eax_unk, 0x4) + ecx_unk * 4, (int32_t)c >> field<uint32_t>(eax_unk, 0x4) + ecx_unk * 4 - field<uint32_t>(eax_unk, 0x4), v_m8);
                }
            } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x8));
        }
        if ((int32_t)field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x8) <= 1) goto L_008A3F4F;
        sub_008A4210(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x4) + field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x8) * 4, field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x4), field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x4) + field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x8) * 4, (int32_t)c >> field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x4) + field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x8) * 4 - field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xc), 0x4), field<uint32_t>(ebp_unk, 0xfffffffc));
    }
    return guest_undefined();
    L_008A3F1C:;
    L_008A3F4F:;
}
// 0x008A4210 - sort_objects_a
// symbol-map: likely
// quicksort driver A over 4-byte elements using the virtual double-key comparator
// @lift 008A4210
// @this ecx
// @branches 7
// @indirect 0
// @calls 008A43D0, 008A4210, 008A4B60, 008A4A40, 008A4B10
uint32_t sort_objects_a(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_mC = guest_undefined();
    uint32_t v_m8 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)esi_unk <= 0) goto L_008A42BA;
            sub_008A43D0(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_008A4210(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_008A4210(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_008A4B60(edi_unk, ebx_unk, a3);
    }
    return guest_undefined();
    L_008A42BA:;
    if (eax_unk <= 0x20) goto L_008A42A0;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_008A4A40(ebx_unk, a3);
    }
    return sub_008A4B10(edi_unk, field<uint32_t>(ebp_unk, 0x14));
    L_008A42A0:;
}
// 0x008A42F0 - sort_objects_b
// symbol-map: likely
// quicksort driver B over 4-byte elements using the virtual double-key comparator
// @lift 008A42F0
// @this ecx
// @branches 7
// @indirect 0
// @calls 008A4610, 008A42F0, 008A4F20, 008A4E30, 008A4ED0
uint32_t sort_objects_b(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_mC = guest_undefined();
    uint32_t v_m8 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)esi_unk <= 0) goto L_008A439A;
            sub_008A4610(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_008A42F0(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_008A42F0(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_008A4F20(edi_unk, ebx_unk, a3);
    }
    return guest_undefined();
    L_008A439A:;
    if (eax_unk <= 0x20) goto L_008A4380;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_008A4E30(edi_unk, a3);
    }
    return sub_008A4ED0(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x14));
    L_008A4380:;
}
// 0x008A43D0 - sort_objects_a_partition
// symbol-map: likely
// partition step A: compares virtual double keys and swaps elements
// @lift 008A43D0
// @this ecx
// @branches 21
// @indirect 16
// @calls 008A49A0
uint32_t sort_objects_a_partition(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t t141;
    uint32_t r142;
    uint32_t fpu_sw;
    uint32_t t144;
    uint32_t r145;
    uint32_t edi_unk = guest_undefined();
    uint32_t t147;
    uint32_t r148;
    uint32_t t150;
    uint32_t r151;
    uint32_t r154;
    uint32_t r157;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t158;
    uint32_t t160;
    uint32_t t161;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t164;
    uint32_t t163;
    uint32_t r166;
    uint32_t r169;
    uint32_t t170;
    uint32_t __zf__ = guest_undefined();
    uint32_t t173;
    uint32_t t172;
    uint32_t eax_unk = guest_undefined();
    uint32_t t175;
    uint32_t t177;
    uint32_t t179;
    uint32_t t180;
    uint32_t t182;
    uint32_t t184;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m18;
    double _fp0;
    (void)self;
    (void)a5;
    sub_008A49A0(a2 - 4, a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4, a2 - 4, a3, in_edi, in_esi, in_ebx);
    v_m8 = a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4;
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        goto L_008A4410;
        do {
            invoke(field<uint32_t>(field<uint32_t>(esi_unk, 0xfffffffc), 0x8));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t141 = gmem<uint32_t>(esi_unk);
            v_m10 = _fp0;
            r142 = invoke(gmem<uint32_t>(gmem<uint32_t>(t141) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r142 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A445C;
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t144 = field<uint32_t>(esi_unk, 0xfffffffc);
            v_m10 = _fp0;
            r145 = invoke(gmem<uint32_t>(gmem<uint32_t>(t144) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r145 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A445C;
        } while (a1 < esi_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 < a2) {
        L_008A4461:;
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 8));
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t147 = gmem<uint32_t>(esi_unk);
        v_m10 = _fp0;
        r148 = invoke(gmem<uint32_t>(gmem<uint32_t>(t147) + 8));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, _fp0);
        if (((uint8_t)((r148 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t150 = gmem<uint32_t>(edi_unk);
            v_m10 = _fp0;
            r151 = invoke(gmem<uint32_t>(gmem<uint32_t>(t150) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r151 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A44AB;
            if (edi_unk + 4 < a2) goto L_008A4461;
        }
        v_m8 = edi_unk;
    }
    L_008A44B0:;
    if (edi_unk < a2) {
        do {
            v_mC = gmem<uint32_t>(edi_unk);
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m18 = _fp0;
            r154 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r154 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                v_mC = gmem<uint32_t>(esi_unk);
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 8));
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                v_m18 = _fp0;
                r157 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, _fp0);
                if (((uint8_t)((r157 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A451A;
                t158 = v_m8_unk;
                t160 = gmem<uint32_t>(edi_unk);
                v_m8 = v_m8_unk + 4;
                t161 = gmem<uint32_t>(t158);
                gmem<uint32_t>(t158) = t160;
                gmem<uint32_t>(edi_unk) = t161;
            }
        } while (edi_unk + 4 < a2);
    }
    if (ebx_unk > a1) {
        do {
            t163 = field<uint32_t>(ebx_unk, 0xfffffffc);
            t164 = field<uint32_t>(ebx_unk, 0xfffffffc);
            v_mC = gmem<uint32_t>(esi_unk);
            invoke(field<uint32_t>(t164, 0x8));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m18 = _fp0;
            r166 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r166 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                v_mC = field<uint32_t>(ebx_unk, 0xfffffffc);
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 8));
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                v_m18 = _fp0;
                r169 = invoke(field<uint32_t>(field<uint32_t>(ebx_unk, 0xfffffffc), 0x8));
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, _fp0);
                if (((uint8_t)((r169 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4582;
                t170 = field<uint32_t>(esi_unk, 0xfffffffc);
                gmem<uint32_t>(esi_unk - 4) = field<uint32_t>(ebx_unk, 0xfffffffc);
                field<uint32_t>(ebx_unk, 0xfffffffc) = t170;
            }
        } while (a1 < ebx_unk - 4);
        L_008A4582:;
    }
    if (__zf__) {
        if (edi_unk == a2) goto L_008A45FC;
        if (v_m8_unk != edi_unk) {
            t172 = v_m8_unk;
            t173 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esi_unk) = gmem<uint32_t>(v_m8_unk);
            gmem<uint32_t>(t172) = t173;
        }
        t175 = gmem<uint32_t>(esi_unk);
        v_m8 = eax_unk + 4;
        v_mC = t175;
        gmem<uint32_t>(esi_unk) = gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = t175;
        goto L_008A44B0;
    }
    if (edi_unk == a2) {
        if (ebx_unk - 4 != esi_unk - 4) {
            t177 = gmem<uint32_t>(ebx_unk - 4);
            gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(esi_unk - 4);
            gmem<uint32_t>(esi_unk - 4) = t177;
        }
        t179 = v_m8_unk - 4;
        t180 = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = field<uint32_t>(v_m8_unk, 0xfffffffc);
        v_m8 = t179;
        gmem<uint32_t>(t179) = t180;
        goto L_008A44B0;
    }
    t182 = gmem<uint32_t>(edi_unk);
    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(ebx_unk - 4);
    gmem<uint32_t>(ebx_unk - 4) = t182;
    goto L_008A44B0;
    L_008A45FC:;
    t184 = v_m8_unk;
    gmem<uint32_t>(a0) = esi_unk;
    field<uint32_t>(a0, 0x4) = t184;
    return a0;
    L_008A4410:;
    L_008A445C:;
    L_008A44AB:;
    L_008A451A:;
}
// 0x008A4610 - sort_objects_b_partition
// symbol-map: likely
// partition step B: compares virtual double keys and swaps elements
// @lift 008A4610
// @this ecx
// @branches 43
// @indirect 0
// @calls 008A4C40
uint32_t sort_objects_b_partition(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t74;
    uint32_t t75;
    uint32_t t76;
    uint32_t t77;
    uint32_t t79;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t81;
    uint32_t t80;
    uint32_t t83;
    uint32_t t89;
    uint32_t t91;
    uint32_t t93;
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp1;
    double _fp0;
    (void)self;
    (void)a5;
    sub_008A4C40(a1, a2 - 4, a3, in_edi, in_esi, in_ebx);
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        do {
            _fp0 = field<uint32_t>(field<uint32_t>(esi_unk, 0xfffffffc), 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4671;
            _fp0 = field<uint32_t>(edx_unk, 0x24);
            _fp1 = field<uint32_t>(ecx_unk, 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4671;
        } while (a1 < esi_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 >= a2) goto L_008A4776;
    if ((int32_t)c >> a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 + ((a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_008A4738;
    L_008A4697:;
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4776;
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    _fp1 = field<uint32_t>(edx_unk, 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4776;
    _fp0 = field<uint32_t>(field<uint32_t>(edi_unk, 0x4), 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        _fp1 = field<uint32_t>(edx_unk, 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4769;
        _fp0 = field<uint32_t>(field<uint32_t>(edi_unk, 0x8), 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A476E;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        _fp1 = field<uint32_t>(edx_unk, 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A476E;
        _fp0 = field<uint32_t>(field<uint32_t>(edi_unk, 0xc), 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4773;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        _fp1 = field<uint32_t>(edx_unk, 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4773;
        if (edi_unk + 0x10 < a2 - 12) goto L_008A4697;
        L_008A4738:;
        if (edi_unk >= a2) goto L_008A4776;
        do {
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4776;
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4776;
        } while (edi_unk + 4 < a2);
    } else {
        goto L_008A4776;
        L_008A476E:;
        goto L_008A4776;
        L_008A4773:;
    }
    v_m8 = esi_unk;
    goto L_008A4780;
    L_008A4780:;
    if (ecx_unk >= a2) goto L_008A48C4;
    if ((int32_t)c >> a2 - ecx_unk + 3 + ((a2 - ecx_unk + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_008A4879;
    L_008A47A2:;
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _fp0 = field<uint32_t>(edx_unk, 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A48C4;
        t74 = gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = edx_unk;
        gmem<uint32_t>(ecx_unk) = t74;
    }
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    _fp1 = field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4806;
    _fp0 = field<uint32_t>(edx_unk, 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t75 = gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = edx_unk;
        field<uint32_t>(ecx_unk, 0x4) = t75;
        L_008A4806:;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        _fp1 = field<uint32_t>(field<uint32_t>(ecx_unk, 0x8), 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _fp0 = field<uint32_t>(edx_unk, 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A48BC;
            t76 = gmem<uint32_t>(edi_unk);
            gmem<uint32_t>(edi_unk) = edx_unk;
            field<uint32_t>(ecx_unk, 0x8) = t76;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
        _fp1 = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc), 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _fp0 = field<uint32_t>(edx_unk, 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A48C1;
            t77 = gmem<uint32_t>(edi_unk);
            gmem<uint32_t>(edi_unk) = edx_unk;
            field<uint32_t>(ecx_unk, 0xc) = t77;
        }
        if (ecx_unk + 0x10 < a2 - 12) goto L_008A47A2;
        L_008A4879:;
        if (ecx_unk >= a2) goto L_008A48C4;
        do {
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
                _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                fpu_sw = fcompare(_fp1, _fp0);
                if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A48C4;
                t79 = gmem<uint32_t>(edi_unk);
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(ecx_unk);
                gmem<uint32_t>(ecx_unk) = t79;
            }
        } while (ecx_unk + 4 < a2);
    } else {
        goto L_008A48C4;
        L_008A48BC:;
        goto L_008A48C4;
        L_008A48C1:;
    }
    if (a1 < v_m8_unk) {
        do {
            _fp0 = field<uint32_t>(field<uint32_t>(v_m8_unk, 0xfffffffc), 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((v_m8_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                _fp1 = field<uint32_t>(edx_unk, 0x24);
                fpu_sw = fcompare(_fp1, _fp0);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008A4917;
                t80 = v_m8_unk;
                t81 = field<uint32_t>(esi_unk, 0xfffffffc);
                gmem<uint32_t>(esi_unk - 4) = field<uint32_t>(v_m8_unk, 0xfffffffc);
                field<uint32_t>(t80, 0xfffffffc) = t81;
            }
            v_m8 = eax_unk - 4;
        } while (a1 < eax_unk - 4);
    }
    if (v_m8_unk == a1) {
        if (ecx_unk == a2) goto L_008A498B;
        if (edi_unk != ecx_unk) {
            t83 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esi_unk) = gmem<uint32_t>(edi_unk);
            gmem<uint32_t>(edi_unk) = t83;
        }
        v_mC = gmem<uint32_t>(esi_unk);
        gmem<uint32_t>(esi_unk) = gmem<uint32_t>(ecx_unk);
        gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(esi_unk);
        goto L_008A4780;
    }
    v_m8 = v_m8_unk - 4;
    if (ecx_unk == a2) {
        if (edx_unk != esi_unk - 4) {
            t89 = gmem<uint32_t>(edx_unk);
            gmem<uint32_t>(edx_unk) = gmem<uint32_t>(esi_unk - 4);
            gmem<uint32_t>(esi_unk - 4) = t89;
        }
        t91 = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = field<uint32_t>(edi_unk, 0xfffffffc);
        gmem<uint32_t>(edi_unk - 4) = t91;
        goto L_008A4780;
    }
    t93 = gmem<uint32_t>(ecx_unk);
    gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(edx_unk);
    gmem<uint32_t>(edx_unk) = t93;
    goto L_008A4780;
    L_008A498B:;
    field<uint32_t>(a0, 0x4) = edi_unk;
    gmem<uint32_t>(a0) = esi_unk;
    return a0;
    L_008A4671:;
    L_008A4769:;
    L_008A4776:;
    L_008A48C4:;
    L_008A4917:;
}
// 0x008A49A0 - sort_objects_a_helper
// symbol-map: likely
// sort A sub-step (median/insertion helper)
// @lift 008A49A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 008A4FC0
uint32_t sort_objects_a_helper(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a11)
{
    uint32_t c = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    (void)a3;
    (void)a4;
    (void)a11;
    if ((int32_t)((int32_t)c >> a1 - in_eax) > 0x28) {
        v_m8 = ((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        v_mC = ((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + in_eax * 1;
        sub_008A4FC0(((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + in_eax, ((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + in_eax, a2, in_ebx);
        sub_008A4FC0(a2, ((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + a0 * 1, a2);
        sub_008A4FC0(a1, a2);
    return sub_008A4FC0(a2, a1 - ((int32_t)c >> ((int32_t)c >> a1 - in_eax) + 1 + ((((int32_t)c >> a1 - in_eax) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, a2);
    }
    return sub_008A4FC0(a1, a1, a2);
}
// 0x008A4A40 - sort_objects_a_helper2
// symbol-map: likely
// sort A sub-step
// @lift 008A4A40
// @this ecx
// @branches 6
// @indirect 2
// @calls 008A5140
uint32_t sort_objects_a_helper2(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t33;
    uint32_t edx_unk = guest_undefined();
    uint32_t t36;
    uint32_t t35;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r38;
    uint32_t fpu_sw;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t39;
    uint32_t t40;
    uint32_t __zf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m18_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t v_m24;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    v_mC = (int32_t)c >> self - in_edi;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> self - in_edi) - ((int32_t)c >> self - in_edi & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_008A4A76;
        do {
            L_008A4A76:;
            t33 = gmem<uint32_t>(in_edi + ebx_unk * 4 - 4);
            v_m10 = esi_unk - 2;
            v_m1C = t33;
            v_m18 = (uint8_t)(edx_unk & 0xFFFFFF00 | a0 & 0xFF);
            v_m8 = ebx_unk - 1;
            if ((int32_t)(esi_unk - 2) < (int32_t)((int32_t)c >> self - in_edi)) {
                do {
                    t35 = gmem<uint32_t>(in_edi + esi_unk * 4);
                    t36 = gmem<uint32_t>(gmem<uint32_t>(in_edi + esi_unk * 4));
                    v_m14 = gmem<uint32_t>(in_edi + esi_unk * 4 - 4);
                    invoke(field<uint32_t>(t36, 0x8));
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    v_m24 = _fp0;
                    r38 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_edi + esi_unk * 4 - 4)) + 8));
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    fpu_sw = fcompare(_fp0, _fp0);
                    if (((uint8_t)((r38 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008A4ABA;
                    L_008A4ABA:;
                    t39 = gmem<uint32_t>(in_edi + esi_unk * 4);
                    t40 = v_m8_unk;
                    v_m8 = esi_unk;
                    gmem<uint32_t>(in_edi + t40 * 4) = t39;
                } while ((int32_t)(esi_unk + esi_unk * 1 + 2) < (int32_t)((int32_t)c >> self - in_edi));
            }
            if (__zf__) {
                gmem<uint32_t>(in_edi + v_m8_unk * 4) = gmem<uint32_t>(in_edi + ((int32_t)c >> self - in_edi) * 4 - 4);
                v_m8 = ((int32_t)c >> self - in_edi) - 1;
            }
            sub_008A5140(frame - 0x18, in_edi, ebx_unk, frame - 0x18, v_m18_unk);
        } while ((int32_t)ebx_unk > 0);
    }
    return guest_undefined();
}
// 0x008A4B10 - sort_objects_a_helper3
// symbol-map: likely
// sort A sub-step
// @lift 008A4B10
// @this ecx
// @branches 2
// @indirect 0
// @calls 008A5050
uint32_t sort_objects_a_helper3(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t c = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if ((int32_t)(in_eax - self & 0xFFFFFFFC) > 4) {
        do {
            t10 = gmem<uint32_t>(self);
            v_m8 = gmem<uint32_t>(self + eax_unk * 1 - 4);
            gmem<uint32_t>(self + eax_unk * 1 - 4) = t10;
            sub_008A5050((int32_t)c >> eax_unk - 4, 0, (int32_t)c >> eax_unk - 4, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return guest_undefined();
}
// 0x008A4B60 - sort_objects_a_helper4
// symbol-map: likely
// sort A sub-step with memory move
// @lift 008A4B60
// @branches 5
// @indirect 5
uint32_t sort_objects_a_helper4(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t60;
    uint32_t t61 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r63;
    uint32_t fpu_sw;
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t65;
    uint32_t r68;
    uint32_t v_mC;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a6;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_mC = a0 + 4 - a0;
            do {
                t60 = gmem<uint32_t>(ebx_unk);
                field<uint32_t>(ebp_unk, 0xfffffff4) = gmem<uint32_t>(edi_unk);
                field<uint32_t>(ebp_unk, 0xfffffffc) = ebx_unk;
                invoke(t61);
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint64_t>(ebp_unk, 0xffffffec) = _fp0;
                r63 = invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x8));
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, field<uint64_t>(ebp_unk, 0xffffffec));
                if (((uint8_t)((r63 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    memmove(ebx_unk - (((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + (((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)))) + 4, ebx_unk - (((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + (((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)))) + 4, edi_unk, ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + (((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8)) + ((int32_t)c >> field<uint32_t>(ebp_unk, 0xfffffff8))));
                    gmem<uint32_t>(edi_unk) = esi_unk;
                } else {
                    L_008A4BE0:;
                    t65 = gmem<uint32_t>(esi_unk);
                    field<uint32_t>(ebp_unk, 0xfffffff4) = field<uint32_t>(edi_unk, 0xfffffffc);
                    invoke(field<uint32_t>(t65, 0x8));
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    field<uint64_t>(ebp_unk, 0xffffffec) = _fp0;
                    r68 = invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x8));
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    fpu_sw = fcompare(_fp0, field<uint64_t>(ebp_unk, 0xffffffec));
                    if (((uint8_t)((r68 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        field<uint32_t>(ebp_unk, 0xfffffffc) = gmem<uint32_t>(edi_unk);
                        field<uint32_t>(ebp_unk, 0xfffffffc) = edi_unk;
                        goto L_008A4BE0;
                    }
                    field<uint32_t>(ebp_unk, 0xfffffffc) = esi_unk;
                }
                field<uint32_t>(ebp_unk, 0xfffffff8) += 4;
            } while (ebx_unk + 4 != field<uint32_t>(ebp_unk, 0xc));
        }
    }
    return guest_undefined();
}
// 0x008A4C40 - sort_objects_b_helper
// symbol-map: likely
// sort B sub-step
// @lift 008A4C40
// @this ecx
// @branches 16
// @indirect 0
uint32_t sort_objects_b_helper(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t c = guest_undefined();
    uint32_t t103;
    uint32_t fpu_sw;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t104;
    uint32_t t106;
    uint32_t eax_unk = guest_undefined();
    uint32_t t108;
    uint32_t t110;
    uint32_t t112;
    uint32_t t114;
    uint32_t t116;
    uint32_t t126;
    uint32_t t128;
    uint32_t t130;
    uint32_t t131;
    uint32_t t133;
    uint32_t t135;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    double _fp1;
    double _fp0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    if ((int32_t)((int32_t)c >> a0 - self) > 0x28) {
        t103 = gmem<uint32_t>(self);
        v_m8 = ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) + 0x24);
        _fp1 = field<uint32_t>(t103, 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t104 = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) = ebx_unk;
            gmem<uint32_t>(self) = t104;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self * 1) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t106 = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self * 1) = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) = t106;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t108 = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) = gmem<uint32_t>(self);
            gmem<uint32_t>(self) = t108;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t110 = gmem<uint32_t>(in_esi);
            gmem<uint32_t>(in_esi) = gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
            gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = t110;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + in_esi * 1) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(in_esi) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t112 = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + in_esi * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + in_esi * 1) = gmem<uint32_t>(in_esi);
            gmem<uint32_t>(in_esi) = t112;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t114 = gmem<uint32_t>(in_esi);
            gmem<uint32_t>(in_esi) = gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
            gmem<uint32_t>(in_esi - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = t114;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        v_m8 = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8) + 0x24);
        t116 = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8);
        v_m10 = a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((t116 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8);
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8) = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x24);
        v_mC = gmem<uint32_t>(a0);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(a0) = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = gmem<uint32_t>(a0);
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        v_m8 = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8);
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8) = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t126 = gmem<uint32_t>(in_esi);
            gmem<uint32_t>(in_esi) = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1);
            gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) = t126;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(in_esi) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            t128 = gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4);
            gmem<uint32_t>(a0 - ((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4) = gmem<uint32_t>(in_esi);
            gmem<uint32_t>(in_esi) = t128;
        }
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008A4E26;
        t130 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1);
        gmem<uint32_t>(((int32_t)c >> ((int32_t)c >> a0 - self) + 1 + ((((int32_t)c >> a0 - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1) = t130;
        return eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF;
    }
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)(((int32_t)c >> a0 - self & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t131 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = gmem<uint32_t>(self);
        gmem<uint32_t>(self) = t131;
    }
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((((int32_t)c >> a0 - self & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t133 = gmem<uint32_t>(a0);
        gmem<uint32_t>(a0) = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = t133;
    }
    _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x24);
    _fp1 = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)(((((int32_t)c >> a0 - self & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t135 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = gmem<uint32_t>(self);
        gmem<uint32_t>(self) = t135;
    }
    return guest_undefined();
    L_008A4E26:;
}
// 0x008A4E30 - sort_objects_b_helper2
// symbol-map: likely
// sort B sub-step
// @lift 008A4E30
// @this ecx
// @branches 6
// @indirect 0
// @calls 008A51D0
uint32_t sort_objects_b_helper2(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t13;
    uint32_t fpu_sw;
    uint32_t edx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    double _fp1;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = (int32_t)c >> in_eax - self;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> in_eax - self) - ((int32_t)c >> in_eax - self & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_008A4E57;
        do {
            L_008A4E57:;
            t13 = gmem<uint32_t>(self + esi_unk * 4 - 4);
            v_mC = ecx_unk - 2;
            v_m10 = t13;
            if (ecx_unk - 2 < (int32_t)c >> in_eax - self) {
                do {
                    _fp0 = gmem<uint32_t>(gmem<uint32_t>(self + ecx_unk * 4) + 0x24);
                    _fp1 = gmem<uint32_t>(gmem<uint32_t>(self + ecx_unk * 4 - 4) + 0x24);
                    fpu_sw = fcompare(_fp1, _fp0);
                    if (((uint8_t)((gmem<uint32_t>(self + ecx_unk * 4 - 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008A4E87;
                    L_008A4E87:;
                    gmem<uint32_t>(self + edx_unk * 4) = gmem<uint32_t>(self + ecx_unk * 4);
                } while (ecx_unk + ecx_unk * 1 + 2 < (int32_t)c >> in_eax - self);
            }
            if (ecx_unk == (int32_t)c >> in_eax - self) {
                gmem<uint32_t>(self + edx_unk * 4) = gmem<uint32_t>(self + ((int32_t)c >> in_eax - self) * 4 - 4);
            }
            sub_008A51D0(frame - 12, esi_unk, frame - 12, a0);
        } while ((int32_t)esi_unk > 0);
    }
    return guest_undefined();
}
// 0x008A4ED0 - sort_objects_b_helper3
// symbol-map: likely
// sort B sub-step
// @lift 008A4ED0
// @this ecx
// @branches 2
// @indirect 0
// @calls 008A50E0
uint32_t sort_objects_b_helper3(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a4;
    if ((int32_t)(in_eax - in_edi & 0xFFFFFFFC) > 4) {
        do {
            t10 = gmem<uint32_t>(in_edi);
            v_m8 = gmem<uint32_t>(in_edi + eax_unk * 1 - 4);
            gmem<uint32_t>(in_edi + eax_unk * 1 - 4) = t10;
            sub_008A50E0(t10, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return guest_undefined();
}
// 0x008A4F20 - sort_objects_b_helper4
// symbol-map: likely
// sort B sub-step with memory move
// @lift 008A4F20
// @this ecx
// @branches 5
// @indirect 1
uint32_t sort_objects_b_helper4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t c = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t v_m8;
    double _fp1;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a2;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_m8 = a0 + 4 - a0;
            goto L_008A4F47;
            do {
                L_008A4F47:;
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                _fp1 = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x24);
                fpu_sw = fcompare(_fp1, _fp0);
                if (((uint8_t)((gmem<uint32_t>(a0) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    memmove(esi_unk - (((int32_t)c >> edx_unk) + ((int32_t)c >> edx_unk) + (((int32_t)c >> edx_unk) + ((int32_t)c >> edx_unk))) + 4);
                    gmem<uint32_t>(a0) = edi_unk;
                } else {
                    L_008A4F81:;
                    _fp0 = field<uint32_t>(edi_unk, 0x24);
                    _fp1 = field<uint32_t>(field<uint32_t>(ecx_unk, 0xfffffffc), 0x24);
                    fpu_sw = fcompare(_fp1, _fp0);
                    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        gmem<uint32_t>(ebx_unk) = edx_unk;
                        goto L_008A4F81;
                    }
                    gmem<uint32_t>(ebx_unk) = edi_unk;
                }
                v_m8 = v_m8_unk + 4;
            } while (esi_unk + 4 != a1);
        }
    }
    return guest_undefined();
}
// 0x008A4FC0 - sort_objects_a_compare
// symbol-map: likely
// sort A comparator: compares two virtual double keys
// @lift 008A4FC0
// @this ecx
// @branches 3
// @indirect 6
uint32_t sort_objects_a_compare(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t t47;
    uint32_t r48;
    uint32_t fpu_sw;
    uint32_t t49;
    uint32_t t52;
    uint32_t r53;
    uint32_t t54;
    uint32_t t57;
    uint32_t r58;
    uint32_t t59;
    uint32_t v_mC;
    double _fp0;
    (void)self;
    (void)a3;
    (void)a1;
    (void)a2;
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi)) + 8), in_ebx);
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t47 = gmem<uint32_t>(in_edi);
    v_mC = _fp0;
    r48 = invoke(gmem<uint32_t>(gmem<uint32_t>(t47) + 8));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    fpu_sw = fcompare(_fp0, _fp0);
    if (((uint8_t)((r48 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t49 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = gmem<uint32_t>(in_edi);
        gmem<uint32_t>(in_edi) = t49;
    }
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0)) + 8));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t52 = gmem<uint32_t>(in_esi);
    v_mC = _fp0;
    r53 = invoke(gmem<uint32_t>(gmem<uint32_t>(t52) + 8));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    fpu_sw = fcompare(_fp0, _fp0);
    if (((uint8_t)((r53 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t54 = gmem<uint32_t>(a0);
        gmem<uint32_t>(a0) = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = t54;
    }
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi)) + 8));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t57 = gmem<uint32_t>(in_edi);
    v_mC = _fp0;
    r58 = invoke(gmem<uint32_t>(gmem<uint32_t>(t57) + 8));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    fpu_sw = fcompare(_fp0, _fp0);
    if (((uint8_t)((r58 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        t59 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(in_esi) = gmem<uint32_t>(in_edi);
        gmem<uint32_t>(in_edi) = t59;
    }
    return guest_undefined();
}
// 0x008A5050 - sort_objects_a_compare_b
// symbol-map: likely
// sort A comparator variant
// @lift 008A5050
// @this ecx
// @branches 4
// @indirect 2
// @calls 008A5140
uint32_t sort_objects_a_compare_b(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t27;
    uint32_t t26;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r29;
    uint32_t fpu_sw;
    uint32_t ebx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    v_m8 = a0;
    if ((int32_t)(a0 + a0 * 1 + 2) < (int32_t)a1) {
        do {
            t26 = gmem<uint32_t>(edi_unk + esi_unk * 4);
            t27 = gmem<uint32_t>(gmem<uint32_t>(edi_unk + esi_unk * 4));
            a0 = gmem<uint32_t>(edi_unk + esi_unk * 4 - 4);
            invoke(field<uint32_t>(t27, 0x8));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m10 = _fp0;
            r29 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk + esi_unk * 4 - 4)) + 8));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, _fp0);
            if (((uint8_t)((r29 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008A5099;
            L_008A5099:;
            gmem<uint32_t>(edi_unk + ebx_unk * 4) = gmem<uint32_t>(edi_unk + esi_unk * 4);
        } while ((int32_t)(esi_unk + esi_unk * 1 + 2) < (int32_t)a1);
    }
    if (__zf__) {
        gmem<uint32_t>(edi_unk + ebx_unk * 4) = gmem<uint32_t>(edi_unk + a1 * 4 - 4);
    }
    return sub_008A5140(a2, edi_unk, a0, a2, a3);
}
// 0x008A50E0 - sort_objects_b_compare
// symbol-map: likely
// sort B comparator variant
// @lift 008A50E0
// @this ecx
// @branches 4
// @indirect 0
// @calls 008A51D0
uint32_t sort_objects_b_compare(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    double _fp1;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a5;
    if ((int32_t)(d0 + d0 * 1 + 2) < (int32_t)in_esi) {
        do {
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(in_eax + ecx_unk * 4) + 0x24);
            _fp1 = gmem<uint32_t>(gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) + 0x24);
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008A5108;
            L_008A5108:;
            gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
        } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)in_esi);
    }
    if (__zf__) {
        gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + in_esi * 4 - 4);
    }
    return sub_008A51D0(a0, d0, a0, a1);
}
// 0x008A5140 - sort_objects_a_index
// symbol-map: likely
// sort A index search (repeated halving)
// @lift 008A5140
// @this ecx
// @branches 3
// @indirect 2
uint32_t sort_objects_a_index(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r24;
    uint32_t fpu_sw;
    uint32_t edi_unk = guest_undefined();
    uint32_t t26;
    uint32_t v_mC;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    (void)a3;
    if ((int32_t)a1 < (int32_t)in_eax) {
        L_008A5160:;
        a0 = gmem<uint32_t>(a2);
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0 + esi_unk * 4)) + 8));
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        v_mC = _fp0;
        r24 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a2)) + 8));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, _fp0);
        if (((uint8_t)((r24 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(a0 + edi_unk * 4) = gmem<uint32_t>(a0 + esi_unk * 4);
            if ((int32_t)a1 < (int32_t)esi_unk) goto L_008A5160;
            t26 = gmem<uint32_t>(a2);
            gmem<uint32_t>(a0 + edi_unk * 4) = gmem<uint32_t>(a2);
            return t26;
        }
        gmem<uint32_t>(a0 + edi_unk * 4) = gmem<uint32_t>(a2);
    return guest_undefined();
    }
    gmem<uint32_t>(a0 + in_eax * 4) = gmem<uint32_t>(a2);
    return a2;
}
// 0x008A51D0 - sort_objects_b_index
// symbol-map: likely
// sort B index search (repeated halving)
// @lift 008A51D0
// @this ecx
// @branches 3
// @indirect 0
uint32_t sort_objects_b_index(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t15;
    uint32_t t17;
    double _fp1;
    double _fp0;
    (void)self;
    (void)a2;
    if ((int32_t)a0 < (int32_t)in_eax) {
        L_008A51F0:;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(edi_unk + ecx_unk * 4) + 0x24);
        _fp1 = gmem<uint32_t>(gmem<uint32_t>(a1) + 0x24);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((gmem<uint32_t>(a1) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(edi_unk + esi_unk * 4) = edx_unk;
            if ((int32_t)a0 < (int32_t)ecx_unk) goto L_008A51F0;
            gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
    return guest_undefined();
        }
        t15 = gmem<uint32_t>(a1) & 0xFFFF0000 | fpu_sw & 0xFFFF;
        gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
        return t15;
    }
    t17 = gmem<uint32_t>(a1);
    gmem<uint32_t>(in_edi + in_eax * 4) = gmem<uint32_t>(a1);
    return t17;
}
    }
}
