// ---------------------------------------------------------------------------
// heap.cpp - reconstructed runtime sources, group "heap" (32 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/heap.h"
namespace mkdx {
    namespace runtime {
// 0x005DBBF0 - introsort_468_005DBBF0
// @lift 005DBBF0
// @this ecx
// @branches 7
// @indirect 0
// @calls 005DF850, 005DBBF0, 005E0F90, 005E0E80, 005E0F40
uint32_t introsort_468_005DBBF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t r24 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)(esi_unk & esi_unk) <= 0) goto L_005DBC9A;
            sub_005DF850(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_005DBBF0(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_005DBBF0(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_005E0F90(edi_unk, ebx_unk, a3);
    }
    return 0;
    L_005DBC9A:;
    if (eax_unk <= 0x20) goto L_005DBC80;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_005E0E80(ebx_unk, a3);
    }
    return sub_005E0F40(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x14));
    L_005DBC80:;
}
// 0x005DC810 - introsort_340_005DC810
// @lift 005DC810
// @this ecx
// @branches 7
// @indirect 0
// @calls 005DFDB0, 005DC810, 005E1230, 005E1120, 005E11E0
uint32_t introsort_340_005DC810(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t r24 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)(esi_unk & esi_unk) <= 0) goto L_005DC8BA;
            sub_005DFDB0(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_005DC810(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_005DC810(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_005E1230(edi_unk, ebx_unk, a3);
    }
    return 0;
    L_005DC8BA:;
    if (eax_unk <= 0x20) goto L_005DC8A0;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_005E1120(ebx_unk, a3);
    }
    return sub_005E11E0(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x14));
    L_005DC8A0:;
}
// 0x005DD430 - introsort_204_005DD430
// @lift 005DD430
// @this ecx
// @branches 7
// @indirect 0
// @calls 005E0310, 005DD430, 005E14D0, 005E13C0, 005E1480
uint32_t introsort_204_005DD430(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t r24 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)(esi_unk & esi_unk) <= 0) goto L_005DD4DA;
            sub_005E0310(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_005DD430(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_005DD430(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_005E14D0(edi_unk, ebx_unk, a3);
    }
    return 0;
    L_005DD4DA:;
    if (eax_unk <= 0x20) goto L_005DD4C0;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_005E13C0(ebx_unk, a3);
    }
    return sub_005E1480(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x14));
    L_005DD4C0:;
}
// 0x005DDF90 - introsort_308_005DDF90
// @lift 005DDF90
// @this ecx
// @branches 7
// @indirect 0
// @calls 005E0870, 005DDF90, 005E1770, 005E1660, 005E1720
uint32_t introsort_308_005DDF90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t r24 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a2;
    if ((int32_t)((int32_t)c >> a1 - a0) > 0x20) {
        do {
            if ((int32_t)(esi_unk & esi_unk) <= 0) goto L_005DE03A;
            sub_005E0870(frame - 8, frame - 8, edi_unk, ebx_unk, a3);
            if ((int32_t)(v_mC - edi_unk & 0xFFFFFFFC) >= (int32_t)(ebx_unk - v_m8 & 0xFFFFFFFC)) {
                sub_005DDF90(edi_unk, v_mC, esi_unk, a3);
            } else {
                sub_005DDF90(a3, v_m8, ebx_unk, esi_unk, a3);
            }
        } while ((int32_t)((int32_t)c >> ebx_unk - edi_unk) > 0x20);
    }
    if ((int32_t)eax_unk > 1) {
        sub_005E1770(edi_unk, ebx_unk, a3);
    }
    return 0;
    L_005DE03A:;
    if (eax_unk <= 0x20) goto L_005DE020;
    if ((int32_t)(ebx_unk - edi_unk & 0xFFFFFFFC) > 4) {
        sub_005E1660(ebx_unk, a3);
    }
    return sub_005E1720(field<uint32_t>(ebp_unk, 0x14), field<uint32_t>(ebp_unk, 0x14));
    L_005DE020:;
}
// 0x005DF850 - partition_by_median_468_float_005DF850
// @lift 005DF850
// @this ecx
// @branches 43
// @indirect 0
// @calls 005E0DD0
uint32_t partition_by_median_468_float_005DF850(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t t119;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t t101 = guest_undefined();
    uint32_t v_mC;
    uint32_t t102 = guest_undefined();
    uint32_t t103 = guest_undefined();
    uint32_t t104 = guest_undefined();
    uint32_t t105 = guest_undefined();
    uint32_t t106 = guest_undefined();
    uint32_t t107 = guest_undefined();
    uint32_t t108 = guest_undefined();
    uint32_t t109 = guest_undefined();
    uint32_t t110 = guest_undefined();
    uint32_t t111 = guest_undefined();
    uint32_t t112 = guest_undefined();
    uint32_t t113 = guest_undefined();
    uint32_t t114 = guest_undefined();
    uint32_t t115 = guest_undefined();
    uint32_t t116 = guest_undefined();
    uint32_t t117 = guest_undefined();
    uint32_t t118 = guest_undefined();
    uint32_t t120 = guest_undefined();
    uint32_t t121 = guest_undefined();
    uint32_t t122 = guest_undefined();
    uint32_t t123 = guest_undefined();
    uint32_t t124 = guest_undefined();
    uint32_t t125 = guest_undefined();
    uint32_t t126 = guest_undefined();
    uint32_t t127 = guest_undefined();
    uint32_t t128 = guest_undefined();
    uint32_t t129 = guest_undefined();
    uint32_t t130 = guest_undefined();
    uint32_t t131 = guest_undefined();
    uint32_t t132 = guest_undefined();
    (void)self;
    (void)a4;
    sub_005E0DD0(a1, a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4, a3, in_edi, in_esi, in_ebx);
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        goto L_005DF890;
        do {
            _p = field<uint32_t>(ebx_unk, 0xfffffffc) * 0x1D4;
            _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DF8DB;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DF8DB;
        } while (a1 < ebx_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 >= a2) goto L_005DFA55;
    if ((int32_t)c >> a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 + ((a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005DF9F7;
    _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
    L_005DF910:;
    _p = gmem<uint32_t>(esi_unk) * 0x1D4;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA55;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA55;
    _p = field<uint32_t>(esi_unk, 0x4) * 0x1D4;
    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA48;
        _p = field<uint32_t>(esi_unk, 0x8) * 0x1D4;
        if (((uint8_t)((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA4D;
        if (((uint8_t)(((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA4D;
        _p = field<uint32_t>(esi_unk, 0xc) * 0x1D4;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA52;
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA52;
        if (esi_unk + 0x10 < a2 - 12) goto L_005DF910;
        L_005DF9F7:;
        if (esi_unk >= a2) goto L_005DFA55;
        _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
        do {
            _p = gmem<uint32_t>(esi_unk) * 0x1D4;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA55;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFA55;
        } while (esi_unk + 4 < a2);
    } else {
        goto L_005DFA55;
        L_005DFA4D:;
        goto L_005DFA55;
        L_005DFA52:;
    }
    v_m8 = ebx_unk;
    L_005DFA60:;
    if (ecx_unk < a2) {
        if ((int32_t)c >> a2 - ecx_unk + 3 + ((a2 - ecx_unk + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005DFC18;
        L_005DFA82:;
        _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
        _p = gmem<uint32_t>(ecx_unk) * 0x1D4;
        v_m10 = _p + a3 * 1 + 0x1D0;
        if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFC93;
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = gmem<uint32_t>(ecx_unk);
            ecx_unk = gmem<uint32_t>(esi_unk);
        }
        _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
        _p = field<uint32_t>(ecx_unk, 0x4) * 0x1D4;
        v_m10 = _p + a3 * 1 + 0x1D0;
        if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFB43;
        if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = field<uint32_t>(ecx_unk, 0x4);
            field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(esi_unk);
            L_005DFB43:;
            _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
            _p = field<uint32_t>(ecx_unk, 0x8) * 0x1D4;
            v_m10 = _p + a3 * 1 + 0x1D0;
            if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFC8B;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0x8);
                field<uint32_t>(ecx_unk, 0x8) = gmem<uint32_t>(esi_unk);
            }
            _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
            _p = field<uint32_t>(ecx_unk, 0xc) * 0x1D4;
            v_m10 = _p + a3 * 1 + 0x1D0;
            if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFC90;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0xc);
                field<uint32_t>(ecx_unk, 0xc) = gmem<uint32_t>(esi_unk);
            }
            if (ecx_unk + 0x10 < a2 - 12) goto L_005DFA82;
            L_005DFC18:;
            if (ecx_unk >= a2) goto L_005DFC93;
            do {
                _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
                _p = gmem<uint32_t>(ecx_unk) * 0x1D4;
                v_m10 = _p + a3 * 1 + 0x1D0;
                if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFC93;
                    v_mC = gmem<uint32_t>(esi_unk);
                    esi_unk = gmem<uint32_t>(ecx_unk);
                    ecx_unk = gmem<uint32_t>(esi_unk);
                }
            } while (ecx_unk + 4 < a2);
        } else {
            goto L_005DFC93;
            L_005DFC8B:;
            goto L_005DFC93;
            L_005DFC90:;
        }
    }
    if (edx_unk > a1) {
        do {
            _p = field<uint32_t>(edx_unk, 0xfffffffc) * 0x1D4;
            v_m10 = _p + a3 * 1 + 0x1D0;
            _p = gmem<uint32_t>(ebx_unk) * 0x1D4;
            v_mC = _p + a3 * 1 + 0x1D0;
            if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x1D0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFD0C;
                v_m10 = field<uint32_t>(ebx_unk, 0xfffffffc);
                gmem<uint32_t>(ebx_unk - 4) = field<uint32_t>(edx_unk, 0xfffffffc);
                field<uint32_t>(edx_unk, 0xfffffffc) = field<uint32_t>(ebx_unk, 0xfffffffc);
            }
            v_m8 = edx_unk - 4;
        } while (a1 < edx_unk - 4);
        L_005DFD0C:;
    }
    if (__zf__) {
        if (ecx_unk == a2) goto L_005DFD9C;
        if (esi_unk != ecx_unk) {
            t119 = gmem<uint32_t>(ebx_unk);
            ebx_unk = gmem<uint32_t>(esi_unk);
            esi_unk = t119;
        }
        v_mC = gmem<uint32_t>(ebx_unk);
        v_m10 = ecx_unk;
        ebx_unk = gmem<uint32_t>(ecx_unk);
        ecx_unk = gmem<uint32_t>(ebx_unk);
        goto L_005DFA60;
    }
    v_m8 = edx_unk - 4;
    if (ecx_unk == a2) {
        if (edx_unk - 4 != ebx_unk - 4) {
            v_m10 = gmem<uint32_t>(edx_unk - 4);
            gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
            gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(edx_unk - 4);
        }
        v_m10 = gmem<uint32_t>(ebx_unk - 4);
        gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
        goto L_005DFA60;
    }
    v_m10 = gmem<uint32_t>(ecx_unk);
    ecx_unk = gmem<uint32_t>(edx_unk - 4);
    gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ecx_unk);
    goto L_005DFA60;
    L_005DFD9C:;
    field<uint32_t>(a0, 0x4) = esi_unk;
    a0 = ebx_unk;
    return a0;
    L_005DF890:;
    L_005DF8DB:;
    L_005DFA48:;
    L_005DFA55:;
    L_005DFC93:;
}
// 0x005DFDB0 - partition_by_median_340_float_005DFDB0
// @lift 005DFDB0
// @this ecx
// @branches 43
// @indirect 0
// @calls 005E1070
uint32_t partition_by_median_340_float_005DFDB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t t119;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t t101 = guest_undefined();
    uint32_t v_mC;
    uint32_t t102 = guest_undefined();
    uint32_t t103 = guest_undefined();
    uint32_t t104 = guest_undefined();
    uint32_t t105 = guest_undefined();
    uint32_t t106 = guest_undefined();
    uint32_t t107 = guest_undefined();
    uint32_t t108 = guest_undefined();
    uint32_t t109 = guest_undefined();
    uint32_t t110 = guest_undefined();
    uint32_t t111 = guest_undefined();
    uint32_t t112 = guest_undefined();
    uint32_t t113 = guest_undefined();
    uint32_t t114 = guest_undefined();
    uint32_t t115 = guest_undefined();
    uint32_t t116 = guest_undefined();
    uint32_t t117 = guest_undefined();
    uint32_t t118 = guest_undefined();
    uint32_t t120 = guest_undefined();
    uint32_t t121 = guest_undefined();
    uint32_t t122 = guest_undefined();
    uint32_t t123 = guest_undefined();
    uint32_t t124 = guest_undefined();
    uint32_t t125 = guest_undefined();
    uint32_t t126 = guest_undefined();
    uint32_t t127 = guest_undefined();
    uint32_t t128 = guest_undefined();
    uint32_t t129 = guest_undefined();
    uint32_t t130 = guest_undefined();
    uint32_t t131 = guest_undefined();
    uint32_t t132 = guest_undefined();
    (void)self;
    (void)a4;
    sub_005E1070(a1, a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4, a3, in_edi, in_esi, in_ebx);
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        goto L_005DFDF0;
        do {
            _p = field<uint32_t>(ebx_unk, 0xfffffffc) * 0x154;
            _p = gmem<uint32_t>(ebx_unk) * 0x154;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFE3B;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFE3B;
        } while (a1 < ebx_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 >= a2) goto L_005DFFB5;
    if ((int32_t)c >> a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 + ((a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005DFF57;
    _p = gmem<uint32_t>(ebx_unk) * 0x154;
    L_005DFE70:;
    _p = gmem<uint32_t>(esi_unk) * 0x154;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB5;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB5;
    _p = field<uint32_t>(esi_unk, 0x4) * 0x154;
    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFA8;
        _p = field<uint32_t>(esi_unk, 0x8) * 0x154;
        if (((uint8_t)((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFAD;
        if (((uint8_t)(((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFAD;
        _p = field<uint32_t>(esi_unk, 0xc) * 0x154;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB2;
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB2;
        if (esi_unk + 0x10 < a2 - 12) goto L_005DFE70;
        L_005DFF57:;
        if (esi_unk >= a2) goto L_005DFFB5;
        _p = gmem<uint32_t>(ebx_unk) * 0x154;
        do {
            _p = gmem<uint32_t>(esi_unk) * 0x154;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB5;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005DFFB5;
        } while (esi_unk + 4 < a2);
    } else {
        goto L_005DFFB5;
        L_005DFFAD:;
        goto L_005DFFB5;
        L_005DFFB2:;
    }
    v_m8 = ebx_unk;
    L_005DFFC0:;
    if (ecx_unk < a2) {
        if ((int32_t)c >> a2 - ecx_unk + 3 + ((a2 - ecx_unk + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005E0178;
        L_005DFFE2:;
        _p = gmem<uint32_t>(ebx_unk) * 0x154;
        _p = gmem<uint32_t>(ecx_unk) * 0x154;
        v_m10 = _p + a3 * 1 + 0x150;
        if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E01F3;
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = gmem<uint32_t>(ecx_unk);
            ecx_unk = gmem<uint32_t>(esi_unk);
        }
        _p = gmem<uint32_t>(ebx_unk) * 0x154;
        _p = field<uint32_t>(ecx_unk, 0x4) * 0x154;
        v_m10 = _p + a3 * 1 + 0x150;
        if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E00A3;
        if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = field<uint32_t>(ecx_unk, 0x4);
            field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(esi_unk);
            L_005E00A3:;
            _p = gmem<uint32_t>(ebx_unk) * 0x154;
            _p = field<uint32_t>(ecx_unk, 0x8) * 0x154;
            v_m10 = _p + a3 * 1 + 0x150;
            if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E01EB;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0x8);
                field<uint32_t>(ecx_unk, 0x8) = gmem<uint32_t>(esi_unk);
            }
            _p = gmem<uint32_t>(ebx_unk) * 0x154;
            _p = field<uint32_t>(ecx_unk, 0xc) * 0x154;
            v_m10 = _p + a3 * 1 + 0x150;
            if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E01F0;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0xc);
                field<uint32_t>(ecx_unk, 0xc) = gmem<uint32_t>(esi_unk);
            }
            if (ecx_unk + 0x10 < a2 - 12) goto L_005DFFE2;
            L_005E0178:;
            if (ecx_unk >= a2) goto L_005E01F3;
            do {
                _p = gmem<uint32_t>(ebx_unk) * 0x154;
                _p = gmem<uint32_t>(ecx_unk) * 0x154;
                v_m10 = _p + a3 * 1 + 0x150;
                if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E01F3;
                    v_mC = gmem<uint32_t>(esi_unk);
                    esi_unk = gmem<uint32_t>(ecx_unk);
                    ecx_unk = gmem<uint32_t>(esi_unk);
                }
            } while (ecx_unk + 4 < a2);
        } else {
            goto L_005E01F3;
            L_005E01EB:;
            goto L_005E01F3;
            L_005E01F0:;
        }
    }
    if (edx_unk > a1) {
        do {
            _p = field<uint32_t>(edx_unk, 0xfffffffc) * 0x154;
            v_m10 = _p + a3 * 1 + 0x150;
            _p = gmem<uint32_t>(ebx_unk) * 0x154;
            v_mC = _p + a3 * 1 + 0x150;
            if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x150 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E026C;
                v_m10 = field<uint32_t>(ebx_unk, 0xfffffffc);
                gmem<uint32_t>(ebx_unk - 4) = field<uint32_t>(edx_unk, 0xfffffffc);
                field<uint32_t>(edx_unk, 0xfffffffc) = field<uint32_t>(ebx_unk, 0xfffffffc);
            }
            v_m8 = edx_unk - 4;
        } while (a1 < edx_unk - 4);
        L_005E026C:;
    }
    if (__zf__) {
        if (ecx_unk == a2) goto L_005E02FC;
        if (esi_unk != ecx_unk) {
            t119 = gmem<uint32_t>(ebx_unk);
            ebx_unk = gmem<uint32_t>(esi_unk);
            esi_unk = t119;
        }
        v_mC = gmem<uint32_t>(ebx_unk);
        v_m10 = ecx_unk;
        ebx_unk = gmem<uint32_t>(ecx_unk);
        ecx_unk = gmem<uint32_t>(ebx_unk);
        goto L_005DFFC0;
    }
    v_m8 = edx_unk - 4;
    if (ecx_unk == a2) {
        if (edx_unk - 4 != ebx_unk - 4) {
            v_m10 = gmem<uint32_t>(edx_unk - 4);
            gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
            gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(edx_unk - 4);
        }
        v_m10 = gmem<uint32_t>(ebx_unk - 4);
        gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
        goto L_005DFFC0;
    }
    v_m10 = gmem<uint32_t>(ecx_unk);
    ecx_unk = gmem<uint32_t>(edx_unk - 4);
    gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ecx_unk);
    goto L_005DFFC0;
    L_005E02FC:;
    field<uint32_t>(a0, 0x4) = esi_unk;
    a0 = ebx_unk;
    return a0;
    L_005DFDF0:;
    L_005DFE3B:;
    L_005DFFA8:;
    L_005DFFB5:;
    L_005E01F3:;
}
// 0x005E0310 - partition_by_median_204_float_005E0310
// @lift 005E0310
// @this ecx
// @branches 43
// @indirect 0
// @calls 005E1310
uint32_t partition_by_median_204_float_005E0310(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t t119;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t t101 = guest_undefined();
    uint32_t v_mC;
    uint32_t t102 = guest_undefined();
    uint32_t t103 = guest_undefined();
    uint32_t t104 = guest_undefined();
    uint32_t t105 = guest_undefined();
    uint32_t t106 = guest_undefined();
    uint32_t t107 = guest_undefined();
    uint32_t t108 = guest_undefined();
    uint32_t t109 = guest_undefined();
    uint32_t t110 = guest_undefined();
    uint32_t t111 = guest_undefined();
    uint32_t t112 = guest_undefined();
    uint32_t t113 = guest_undefined();
    uint32_t t114 = guest_undefined();
    uint32_t t115 = guest_undefined();
    uint32_t t116 = guest_undefined();
    uint32_t t117 = guest_undefined();
    uint32_t t118 = guest_undefined();
    uint32_t t120 = guest_undefined();
    uint32_t t121 = guest_undefined();
    uint32_t t122 = guest_undefined();
    uint32_t t123 = guest_undefined();
    uint32_t t124 = guest_undefined();
    uint32_t t125 = guest_undefined();
    uint32_t t126 = guest_undefined();
    uint32_t t127 = guest_undefined();
    uint32_t t128 = guest_undefined();
    uint32_t t129 = guest_undefined();
    uint32_t t130 = guest_undefined();
    uint32_t t131 = guest_undefined();
    uint32_t t132 = guest_undefined();
    (void)self;
    (void)a4;
    sub_005E1310(a1, a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4, a3, in_edi, in_esi, in_ebx);
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        goto L_005E0350;
        do {
            _p = field<uint32_t>(ebx_unk, 0xfffffffc) * 0xCC;
            _p = gmem<uint32_t>(ebx_unk) * 0xCC;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E039B;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E039B;
        } while (a1 < ebx_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 >= a2) goto L_005E0515;
    if ((int32_t)c >> a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 + ((a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005E04B7;
    _p = gmem<uint32_t>(ebx_unk) * 0xCC;
    L_005E03D0:;
    _p = gmem<uint32_t>(esi_unk) * 0xCC;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0515;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0515;
    _p = field<uint32_t>(esi_unk, 0x4) * 0xCC;
    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0508;
        _p = field<uint32_t>(esi_unk, 0x8) * 0xCC;
        if (((uint8_t)((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E050D;
        if (((uint8_t)(((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E050D;
        _p = field<uint32_t>(esi_unk, 0xc) * 0xCC;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0512;
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0512;
        if (esi_unk + 0x10 < a2 - 12) goto L_005E03D0;
        L_005E04B7:;
        if (esi_unk >= a2) goto L_005E0515;
        _p = gmem<uint32_t>(ebx_unk) * 0xCC;
        do {
            _p = gmem<uint32_t>(esi_unk) * 0xCC;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0515;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0515;
        } while (esi_unk + 4 < a2);
    } else {
        goto L_005E0515;
        L_005E050D:;
        goto L_005E0515;
        L_005E0512:;
    }
    v_m8 = ebx_unk;
    L_005E0520:;
    if (ecx_unk < a2) {
        if ((int32_t)c >> a2 - ecx_unk + 3 + ((a2 - ecx_unk + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005E06D8;
        L_005E0542:;
        _p = gmem<uint32_t>(ebx_unk) * 0xCC;
        _p = gmem<uint32_t>(ecx_unk) * 0xCC;
        v_m10 = _p + a3 * 1 + 0xC8;
        if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0753;
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = gmem<uint32_t>(ecx_unk);
            ecx_unk = gmem<uint32_t>(esi_unk);
        }
        _p = gmem<uint32_t>(ebx_unk) * 0xCC;
        _p = field<uint32_t>(ecx_unk, 0x4) * 0xCC;
        v_m10 = _p + a3 * 1 + 0xC8;
        if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0603;
        if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = field<uint32_t>(ecx_unk, 0x4);
            field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(esi_unk);
            L_005E0603:;
            _p = gmem<uint32_t>(ebx_unk) * 0xCC;
            _p = field<uint32_t>(ecx_unk, 0x8) * 0xCC;
            v_m10 = _p + a3 * 1 + 0xC8;
            if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E074B;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0x8);
                field<uint32_t>(ecx_unk, 0x8) = gmem<uint32_t>(esi_unk);
            }
            _p = gmem<uint32_t>(ebx_unk) * 0xCC;
            _p = field<uint32_t>(ecx_unk, 0xc) * 0xCC;
            v_m10 = _p + a3 * 1 + 0xC8;
            if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0750;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0xc);
                field<uint32_t>(ecx_unk, 0xc) = gmem<uint32_t>(esi_unk);
            }
            if (ecx_unk + 0x10 < a2 - 12) goto L_005E0542;
            L_005E06D8:;
            if (ecx_unk >= a2) goto L_005E0753;
            do {
                _p = gmem<uint32_t>(ebx_unk) * 0xCC;
                _p = gmem<uint32_t>(ecx_unk) * 0xCC;
                v_m10 = _p + a3 * 1 + 0xC8;
                if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0753;
                    v_mC = gmem<uint32_t>(esi_unk);
                    esi_unk = gmem<uint32_t>(ecx_unk);
                    ecx_unk = gmem<uint32_t>(esi_unk);
                }
            } while (ecx_unk + 4 < a2);
        } else {
            goto L_005E0753;
            L_005E074B:;
            goto L_005E0753;
            L_005E0750:;
        }
    }
    if (edx_unk > a1) {
        do {
            _p = field<uint32_t>(edx_unk, 0xfffffffc) * 0xCC;
            v_m10 = _p + a3 * 1 + 0xC8;
            _p = gmem<uint32_t>(ebx_unk) * 0xCC;
            v_mC = _p + a3 * 1 + 0xC8;
            if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0xC8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E07CC;
                v_m10 = field<uint32_t>(ebx_unk, 0xfffffffc);
                gmem<uint32_t>(ebx_unk - 4) = field<uint32_t>(edx_unk, 0xfffffffc);
                field<uint32_t>(edx_unk, 0xfffffffc) = field<uint32_t>(ebx_unk, 0xfffffffc);
            }
            v_m8 = edx_unk - 4;
        } while (a1 < edx_unk - 4);
        L_005E07CC:;
    }
    if (__zf__) {
        if (ecx_unk == a2) goto L_005E085C;
        if (esi_unk != ecx_unk) {
            t119 = gmem<uint32_t>(ebx_unk);
            ebx_unk = gmem<uint32_t>(esi_unk);
            esi_unk = t119;
        }
        v_mC = gmem<uint32_t>(ebx_unk);
        v_m10 = ecx_unk;
        ebx_unk = gmem<uint32_t>(ecx_unk);
        ecx_unk = gmem<uint32_t>(ebx_unk);
        goto L_005E0520;
    }
    v_m8 = edx_unk - 4;
    if (ecx_unk == a2) {
        if (edx_unk - 4 != ebx_unk - 4) {
            v_m10 = gmem<uint32_t>(edx_unk - 4);
            gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
            gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(edx_unk - 4);
        }
        v_m10 = gmem<uint32_t>(ebx_unk - 4);
        gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
        goto L_005E0520;
    }
    v_m10 = gmem<uint32_t>(ecx_unk);
    ecx_unk = gmem<uint32_t>(edx_unk - 4);
    gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ecx_unk);
    goto L_005E0520;
    L_005E085C:;
    field<uint32_t>(a0, 0x4) = esi_unk;
    a0 = ebx_unk;
    return a0;
    L_005E0350:;
    L_005E039B:;
    L_005E0508:;
    L_005E0515:;
    L_005E0753:;
}
// 0x005E0870 - partition_by_median_308_float_005E0870
// @lift 005E0870
// @this ecx
// @branches 43
// @indirect 0
// @calls 005E15B0
uint32_t partition_by_median_308_float_005E0870(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t t119;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t t101 = guest_undefined();
    uint32_t v_mC;
    uint32_t t102 = guest_undefined();
    uint32_t t103 = guest_undefined();
    uint32_t t104 = guest_undefined();
    uint32_t t105 = guest_undefined();
    uint32_t t106 = guest_undefined();
    uint32_t t107 = guest_undefined();
    uint32_t t108 = guest_undefined();
    uint32_t t109 = guest_undefined();
    uint32_t t110 = guest_undefined();
    uint32_t t111 = guest_undefined();
    uint32_t t112 = guest_undefined();
    uint32_t t113 = guest_undefined();
    uint32_t t114 = guest_undefined();
    uint32_t t115 = guest_undefined();
    uint32_t t116 = guest_undefined();
    uint32_t t117 = guest_undefined();
    uint32_t t118 = guest_undefined();
    uint32_t t120 = guest_undefined();
    uint32_t t121 = guest_undefined();
    uint32_t t122 = guest_undefined();
    uint32_t t123 = guest_undefined();
    uint32_t t124 = guest_undefined();
    uint32_t t125 = guest_undefined();
    uint32_t t126 = guest_undefined();
    uint32_t t127 = guest_undefined();
    uint32_t t128 = guest_undefined();
    uint32_t t129 = guest_undefined();
    uint32_t t130 = guest_undefined();
    uint32_t t131 = guest_undefined();
    uint32_t t132 = guest_undefined();
    (void)self;
    (void)a4;
    sub_005E15B0(a1, a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4, a3, in_edi, in_esi, in_ebx);
    if (a1 < a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4) {
        goto L_005E08B0;
        do {
            _p = field<uint32_t>(ebx_unk, 0xfffffffc) * 0x134;
            _p = gmem<uint32_t>(ebx_unk) * 0x134;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E08FB;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E08FB;
        } while (a1 < ebx_unk - 4);
    }
    if (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4 >= a2) goto L_005E0A75;
    if ((int32_t)c >> a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 + ((a2 - (a1 + ((int32_t)c >> ((int32_t)c >> a2 - a1) - ((int32_t)c >> a2 - a1 & 0x80000000 ? 0xFFFFFFFF : 0)) * 4 + 4) + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005E0A17;
    _p = gmem<uint32_t>(ebx_unk) * 0x134;
    L_005E0930:;
    _p = gmem<uint32_t>(esi_unk) * 0x134;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A75;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A75;
    _p = field<uint32_t>(esi_unk, 0x4) * 0x134;
    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A68;
        _p = field<uint32_t>(esi_unk, 0x8) * 0x134;
        if (((uint8_t)((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A6D;
        if (((uint8_t)(((((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A6D;
        _p = field<uint32_t>(esi_unk, 0xc) * 0x134;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A72;
        if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A72;
        if (esi_unk + 0x10 < a2 - 12) goto L_005E0930;
        L_005E0A17:;
        if (esi_unk >= a2) goto L_005E0A75;
        _p = gmem<uint32_t>(ebx_unk) * 0x134;
        do {
            _p = gmem<uint32_t>(esi_unk) * 0x134;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A75;
            if (((uint8_t)(((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0A75;
        } while (esi_unk + 4 < a2);
    } else {
        goto L_005E0A75;
        L_005E0A6D:;
        goto L_005E0A75;
        L_005E0A72:;
    }
    v_m8 = ebx_unk;
    L_005E0A80:;
    if (ecx_unk < a2) {
        if ((int32_t)c >> a2 - ecx_unk + 3 + ((a2 - ecx_unk + 3 & 0x80000000 ? 0xFFFFFFFF : 0) & 3) < 4) goto L_005E0C38;
        L_005E0AA2:;
        _p = gmem<uint32_t>(ebx_unk) * 0x134;
        _p = gmem<uint32_t>(ecx_unk) * 0x134;
        v_m10 = _p + a3 * 1 + 0x130;
        if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0CB3;
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = gmem<uint32_t>(ecx_unk);
            ecx_unk = gmem<uint32_t>(esi_unk);
        }
        _p = gmem<uint32_t>(ebx_unk) * 0x134;
        _p = field<uint32_t>(ecx_unk, 0x4) * 0x134;
        v_m10 = _p + a3 * 1 + 0x130;
        if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0B63;
        if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            v_mC = gmem<uint32_t>(esi_unk);
            esi_unk = field<uint32_t>(ecx_unk, 0x4);
            field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(esi_unk);
            L_005E0B63:;
            _p = gmem<uint32_t>(ebx_unk) * 0x134;
            _p = field<uint32_t>(ecx_unk, 0x8) * 0x134;
            v_m10 = _p + a3 * 1 + 0x130;
            if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0CAB;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0x8);
                field<uint32_t>(ecx_unk, 0x8) = gmem<uint32_t>(esi_unk);
            }
            _p = gmem<uint32_t>(ebx_unk) * 0x134;
            _p = field<uint32_t>(ecx_unk, 0xc) * 0x134;
            v_m10 = _p + a3 * 1 + 0x130;
            if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0CB0;
                v_mC = gmem<uint32_t>(esi_unk);
                esi_unk = field<uint32_t>(ecx_unk, 0xc);
                field<uint32_t>(ecx_unk, 0xc) = gmem<uint32_t>(esi_unk);
            }
            if (ecx_unk + 0x10 < a2 - 12) goto L_005E0AA2;
            L_005E0C38:;
            if (ecx_unk >= a2) goto L_005E0CB3;
            do {
                _p = gmem<uint32_t>(ebx_unk) * 0x134;
                _p = gmem<uint32_t>(ecx_unk) * 0x134;
                v_m10 = _p + a3 * 1 + 0x130;
                if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0CB3;
                    v_mC = gmem<uint32_t>(esi_unk);
                    esi_unk = gmem<uint32_t>(ecx_unk);
                    ecx_unk = gmem<uint32_t>(esi_unk);
                }
            } while (ecx_unk + 4 < a2);
        } else {
            goto L_005E0CB3;
            L_005E0CAB:;
            goto L_005E0CB3;
            L_005E0CB0:;
        }
    }
    if (edx_unk > a1) {
        do {
            _p = field<uint32_t>(edx_unk, 0xfffffffc) * 0x134;
            v_m10 = _p + a3 * 1 + 0x130;
            _p = gmem<uint32_t>(ebx_unk) * 0x134;
            v_mC = _p + a3 * 1 + 0x130;
            if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                if (((uint8_t)((_p + a3 * 1 + 0x130 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_005E0D2C;
                v_m10 = field<uint32_t>(ebx_unk, 0xfffffffc);
                gmem<uint32_t>(ebx_unk - 4) = field<uint32_t>(edx_unk, 0xfffffffc);
                field<uint32_t>(edx_unk, 0xfffffffc) = field<uint32_t>(ebx_unk, 0xfffffffc);
            }
            v_m8 = edx_unk - 4;
        } while (a1 < edx_unk - 4);
        L_005E0D2C:;
    }
    if (__zf__) {
        if (ecx_unk == a2) goto L_005E0DBC;
        if (esi_unk != ecx_unk) {
            t119 = gmem<uint32_t>(ebx_unk);
            ebx_unk = gmem<uint32_t>(esi_unk);
            esi_unk = t119;
        }
        v_mC = gmem<uint32_t>(ebx_unk);
        v_m10 = ecx_unk;
        ebx_unk = gmem<uint32_t>(ecx_unk);
        ecx_unk = gmem<uint32_t>(ebx_unk);
        goto L_005E0A80;
    }
    v_m8 = edx_unk - 4;
    if (ecx_unk == a2) {
        if (edx_unk - 4 != ebx_unk - 4) {
            v_m10 = gmem<uint32_t>(edx_unk - 4);
            gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
            gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(edx_unk - 4);
        }
        v_m10 = gmem<uint32_t>(ebx_unk - 4);
        gmem<uint32_t>(ebx_unk - 4) = gmem<uint32_t>(esi_unk - 4);
        gmem<uint32_t>(esi_unk - 4) = gmem<uint32_t>(ebx_unk - 4);
        goto L_005E0A80;
    }
    v_m10 = gmem<uint32_t>(ecx_unk);
    ecx_unk = gmem<uint32_t>(edx_unk - 4);
    gmem<uint32_t>(edx_unk - 4) = gmem<uint32_t>(ecx_unk);
    goto L_005E0A80;
    L_005E0DBC:;
    field<uint32_t>(a0, 0x4) = esi_unk;
    a0 = ebx_unk;
    return a0;
    L_005E08B0:;
    L_005E08FB:;
    L_005E0A68:;
    L_005E0A75:;
    L_005E0CB3:;
}
// 0x005E0DD0 - median_guess_468_005E0DD0
// @lift 005E0DD0
// @this ecx
// @branches 1
// @indirect 0
// @calls 005E1850
uint32_t median_guess_468_005E0DD0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t c = guest_undefined();
    uint32_t r14 = guest_undefined();
    uint32_t r15 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)a5;
    (void)a2;
    (void)a3;
    (void)a4;
    if ((int32_t)((int32_t)c >> in_eax - self) > 0x28) {
        v_m8 = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1;
        v_mC = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        sub_005E1850(((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, self, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self, a1, in_edi);
        sub_005E1850(a0, a0 - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + a0 * 1, a1);
        v_m10 = in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4;
        sub_005E1850(in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8, in_eax, a1);
    return sub_005E1850(a0, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, a1);
    }
    return sub_005E1850(a0, self, in_eax, a1);
}
// 0x005E0E80 - heap_adjust_468_005E0E80
// @lift 005E0E80
// @branches 6
// @indirect 0
// @calls 005E1D10
uint32_t heap_adjust_468_005E0E80(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t13;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t _p;
    uint32_t t14 = guest_undefined();
    uint32_t t15 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = (int32_t)c >> a0 - in_eax;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0) & (int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_005E0EB3;
        do {
            L_005E0EB3:;
            t13 = gmem<uint32_t>(in_eax + esi_unk * 4 - 4);
            a0 = ecx_unk - 2;
            v_mC = t13;
            if ((int32_t)(ecx_unk - 2) < (int32_t)((int32_t)c >> a0 - in_eax)) {
                goto L_005E0ED0;
                do {
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x1D4;
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x1D4;
                    if (((uint8_t)((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E0EFE;
                    L_005E0EFE:;
                    gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
                } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)((int32_t)c >> a0 - in_eax));
            }
            if (__zf__) {
                gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ((int32_t)c >> a0 - in_eax) * 4 - 4);
            }
            sub_005E1D10(frame - 8, esi_unk, frame - 8, a1);
        } while ((int32_t)(esi_unk & esi_unk) > 0);
    }
    return 0;
    L_005E0ED0:;
}
// 0x005E0F40 - heap_sort_range_005E0F40
// @lift 005E0F40
// @this ecx
// @branches 2
// @indirect 0
// @calls 005E1900
uint32_t heap_sort_range_005E0F40(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t11 = guest_undefined();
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
            sub_005E1900(t10, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return 0;
}
// 0x005E0F90 - heap_sort_range_468_float_005E0F90
// @lift 005E0F90
// @branches 5
// @indirect 0
uint32_t heap_sort_range_468_float_005E0F90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t _p;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t t18 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t t20 = guest_undefined();
    uint32_t t21 = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t t23 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_mC = a0 + 4 - a0;
            goto L_005E0FC3;
            do {
                L_005E0FC3:;
                _p = gmem<uint32_t>(esi_unk) * 0x1D4;
                v_m10 = gmem<uint32_t>(esi_unk);
                _p = gmem<uint32_t>(a0) * 0x1D4;
                v_m8 = esi_unk;
                if (((uint8_t)((a2 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    invoke(g_009434BC, esi_unk - (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk))) + 4, a0, ((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk)));
                    a0 = v_m10_unk;
                } else {
                    L_005E1020:;
                    _p = field<uint32_t>(ecx_unk, 0xfffffffc) * 0x1D4;
                    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        v_m8_unk = edx_unk;
                        v_m8 = ecx_unk;
                        goto L_005E1020;
                    }
                    v_m8_unk = v_m10_unk;
                }
                v_mC = v_mC_unk + 4;
            } while (esi_unk + 4 != a1);
        }
    }
    return 0;
}
// 0x005E1070 - median_guess_340_005E1070
// @lift 005E1070
// @this ecx
// @branches 1
// @indirect 0
// @calls 005E1980
uint32_t median_guess_340_005E1070(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t c = guest_undefined();
    uint32_t r14 = guest_undefined();
    uint32_t r15 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)a5;
    (void)a2;
    (void)a3;
    (void)a4;
    if ((int32_t)((int32_t)c >> in_eax - self) > 0x28) {
        v_m8 = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1;
        v_mC = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        sub_005E1980(((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, self, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self, a1, in_edi);
        sub_005E1980(a0, a0 - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + a0 * 1, a1);
        v_m10 = in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4;
        sub_005E1980(in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8, in_eax, a1);
    return sub_005E1980(a0, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, a1);
    }
    return sub_005E1980(a0, self, in_eax, a1);
}
// 0x005E1120 - heap_adjust_340_005E1120
// @lift 005E1120
// @branches 6
// @indirect 0
// @calls 005E1DA0
uint32_t heap_adjust_340_005E1120(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t13;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t _p;
    uint32_t t14 = guest_undefined();
    uint32_t t15 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = (int32_t)c >> a0 - in_eax;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0) & (int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_005E1153;
        do {
            L_005E1153:;
            t13 = gmem<uint32_t>(in_eax + esi_unk * 4 - 4);
            a0 = ecx_unk - 2;
            v_mC = t13;
            if ((int32_t)(ecx_unk - 2) < (int32_t)((int32_t)c >> a0 - in_eax)) {
                goto L_005E1170;
                do {
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x154;
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x154;
                    if (((uint8_t)((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E119E;
                    L_005E119E:;
                    gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
                } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)((int32_t)c >> a0 - in_eax));
            }
            if (__zf__) {
                gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ((int32_t)c >> a0 - in_eax) * 4 - 4);
            }
            sub_005E1DA0(frame - 8, esi_unk, frame - 8, a1);
        } while ((int32_t)(esi_unk & esi_unk) > 0);
    }
    return 0;
    L_005E1170:;
}
// 0x005E11E0 - heap_sort_range_005E11E0
// @lift 005E11E0
// @this ecx
// @branches 2
// @indirect 0
// @calls 005E1A30
uint32_t heap_sort_range_005E11E0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t11 = guest_undefined();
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
            sub_005E1A30(t10, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return 0;
}
// 0x005E1230 - heap_sort_range_340_float_005E1230
// @lift 005E1230
// @branches 5
// @indirect 0
uint32_t heap_sort_range_340_float_005E1230(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t _p;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t t18 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t t20 = guest_undefined();
    uint32_t t21 = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t t23 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_mC = a0 + 4 - a0;
            goto L_005E1263;
            do {
                L_005E1263:;
                _p = gmem<uint32_t>(esi_unk) * 0x154;
                v_m10 = gmem<uint32_t>(esi_unk);
                _p = gmem<uint32_t>(a0) * 0x154;
                v_m8 = esi_unk;
                if (((uint8_t)((a2 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    invoke(g_009434BC, esi_unk - (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk))) + 4, a0, ((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk)));
                    a0 = v_m10_unk;
                } else {
                    L_005E12C0:;
                    _p = field<uint32_t>(ecx_unk, 0xfffffffc) * 0x154;
                    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        v_m8_unk = edx_unk;
                        v_m8 = ecx_unk;
                        goto L_005E12C0;
                    }
                    v_m8_unk = v_m10_unk;
                }
                v_mC = v_mC_unk + 4;
            } while (esi_unk + 4 != a1);
        }
    }
    return 0;
}
// 0x005E1310 - median_guess_204_005E1310
// @lift 005E1310
// @this ecx
// @branches 1
// @indirect 0
// @calls 005E1AB0
uint32_t median_guess_204_005E1310(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t c = guest_undefined();
    uint32_t r14 = guest_undefined();
    uint32_t r15 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)a5;
    (void)a2;
    (void)a3;
    (void)a4;
    if ((int32_t)((int32_t)c >> in_eax - self) > 0x28) {
        v_m8 = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1;
        v_mC = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        sub_005E1AB0(((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, self, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self, a1, in_edi);
        sub_005E1AB0(a0, a0 - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + a0 * 1, a1);
        v_m10 = in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4;
        sub_005E1AB0(in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8, in_eax, a1);
    return sub_005E1AB0(a0, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, a1);
    }
    return sub_005E1AB0(a0, self, in_eax, a1);
}
// 0x005E13C0 - heap_adjust_204_005E13C0
// @lift 005E13C0
// @branches 6
// @indirect 0
// @calls 005E1E30
uint32_t heap_adjust_204_005E13C0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t13;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t _p;
    uint32_t t14 = guest_undefined();
    uint32_t t15 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = (int32_t)c >> a0 - in_eax;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0) & (int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_005E13F3;
        do {
            L_005E13F3:;
            t13 = gmem<uint32_t>(in_eax + esi_unk * 4 - 4);
            a0 = ecx_unk - 2;
            v_mC = t13;
            if ((int32_t)(ecx_unk - 2) < (int32_t)((int32_t)c >> a0 - in_eax)) {
                goto L_005E1410;
                do {
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0xCC;
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0xCC;
                    if (((uint8_t)((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E143E;
                    L_005E143E:;
                    gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
                } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)((int32_t)c >> a0 - in_eax));
            }
            if (__zf__) {
                gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ((int32_t)c >> a0 - in_eax) * 4 - 4);
            }
            sub_005E1E30(frame - 8, esi_unk, frame - 8, a1);
        } while ((int32_t)(esi_unk & esi_unk) > 0);
    }
    return 0;
    L_005E1410:;
}
// 0x005E1480 - heap_sort_range_005E1480
// @lift 005E1480
// @this ecx
// @branches 2
// @indirect 0
// @calls 005E1B60
uint32_t heap_sort_range_005E1480(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t11 = guest_undefined();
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
            sub_005E1B60(t10, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return 0;
}
// 0x005E14D0 - heap_sort_range_204_float_005E14D0
// @lift 005E14D0
// @branches 5
// @indirect 0
uint32_t heap_sort_range_204_float_005E14D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t _p;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t t18 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t t20 = guest_undefined();
    uint32_t t21 = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t t23 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_mC = a0 + 4 - a0;
            goto L_005E1503;
            do {
                L_005E1503:;
                _p = gmem<uint32_t>(esi_unk) * 0xCC;
                v_m10 = gmem<uint32_t>(esi_unk);
                _p = gmem<uint32_t>(a0) * 0xCC;
                v_m8 = esi_unk;
                if (((uint8_t)((a2 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    invoke(g_009434BC, esi_unk - (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk))) + 4, a0, ((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk)));
                    a0 = v_m10_unk;
                } else {
                    L_005E1560:;
                    _p = field<uint32_t>(ecx_unk, 0xfffffffc) * 0xCC;
                    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        v_m8_unk = edx_unk;
                        v_m8 = ecx_unk;
                        goto L_005E1560;
                    }
                    v_m8_unk = v_m10_unk;
                }
                v_mC = v_mC_unk + 4;
            } while (esi_unk + 4 != a1);
        }
    }
    return 0;
}
// 0x005E15B0 - median_guess_308_005E15B0
// @lift 005E15B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 005E1BE0
uint32_t median_guess_308_005E15B0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t c = guest_undefined();
    uint32_t r14 = guest_undefined();
    uint32_t r15 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)a5;
    (void)a2;
    (void)a3;
    (void)a4;
    if ((int32_t)((int32_t)c >> in_eax - self) > 0x28) {
        v_m8 = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1;
        v_mC = ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8;
        sub_005E1BE0(((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, self, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8 + self, a1, in_edi);
        sub_005E1BE0(a0, a0 - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + a0 * 1, a1);
        v_m10 = in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4;
        sub_005E1BE0(in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 8, in_eax, a1);
    return sub_005E1BE0(a0, ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4 + self * 1, in_eax - ((int32_t)c >> ((int32_t)c >> in_eax - self) + 1 + ((((int32_t)c >> in_eax - self) + 1 & 0x80000000 ? 0xFFFFFFFF : 0) & 7)) * 4, a1);
    }
    return sub_005E1BE0(a0, self, in_eax, a1);
}
// 0x005E1660 - heap_adjust_308_005E1660
// @lift 005E1660
// @branches 6
// @indirect 0
// @calls 005E1EC0
uint32_t heap_adjust_308_005E1660(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t13;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t _p;
    uint32_t t14 = guest_undefined();
    uint32_t t15 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = (int32_t)c >> a0 - in_eax;
    if ((int32_t)((int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0) & (int32_t)c >> ((int32_t)c >> a0 - in_eax) - ((int32_t)c >> a0 - in_eax & 0x80000000 ? 0xFFFFFFFF : 0)) > 0) {
        goto L_005E1693;
        do {
            L_005E1693:;
            t13 = gmem<uint32_t>(in_eax + esi_unk * 4 - 4);
            a0 = ecx_unk - 2;
            v_mC = t13;
            if ((int32_t)(ecx_unk - 2) < (int32_t)((int32_t)c >> a0 - in_eax)) {
                goto L_005E16B0;
                do {
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x134;
                    _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x134;
                    if (((uint8_t)((a1 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E16DE;
                    L_005E16DE:;
                    gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
                } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)((int32_t)c >> a0 - in_eax));
            }
            if (__zf__) {
                gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ((int32_t)c >> a0 - in_eax) * 4 - 4);
            }
            sub_005E1EC0(frame - 8, esi_unk, frame - 8, a1);
        } while ((int32_t)(esi_unk & esi_unk) > 0);
    }
    return 0;
    L_005E16B0:;
}
// 0x005E1720 - heap_sort_range_005E1720
// @lift 005E1720
// @this ecx
// @branches 2
// @indirect 0
// @calls 005E1C90
uint32_t heap_sort_range_005E1720(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t10;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t11 = guest_undefined();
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
            sub_005E1C90(t10, frame - 4, a0);
        } while ((int32_t)(eax_unk - 4 & 0xFFFFFFFC) > 4);
    }
    return 0;
}
// 0x005E1770 - heap_sort_range_308_float_005E1770
// @lift 005E1770
// @branches 5
// @indirect 0
uint32_t heap_sort_range_308_float_005E1770(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t _p;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t t18 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t t20 = guest_undefined();
    uint32_t t21 = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t t23 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a0 != a1) {
        if (a0 + 4 != a1) {
            v_mC = a0 + 4 - a0;
            goto L_005E17A3;
            do {
                L_005E17A3:;
                _p = gmem<uint32_t>(esi_unk) * 0x134;
                v_m10 = gmem<uint32_t>(esi_unk);
                _p = gmem<uint32_t>(a0) * 0x134;
                v_m8 = esi_unk;
                if (((uint8_t)((a2 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    invoke(g_009434BC, esi_unk - (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk))) + 4, a0, ((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk) + (((int32_t)c >> ecx_unk) + ((int32_t)c >> ecx_unk)));
                    a0 = v_m10_unk;
                } else {
                    L_005E1800:;
                    _p = field<uint32_t>(ecx_unk, 0xfffffffc) * 0x134;
                    if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        v_m8_unk = edx_unk;
                        v_m8 = ecx_unk;
                        goto L_005E1800;
                    }
                    v_m8_unk = v_m10_unk;
                }
                v_mC = v_mC_unk + 4;
            } while (esi_unk + 4 != a1);
        }
    }
    return 0;
}
// 0x005E1900 - heap_sift_down_005E1900
// @lift 005E1900
// @this ecx
// @branches 4
// @indirect 0
// @calls 005E1D10
uint32_t heap_sift_down_005E1900(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t r12 = guest_undefined();
    uint32_t v_m8;
    uint32_t t10 = guest_undefined();
    uint32_t t11 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a6;
    v_m8 = d0;
    if ((int32_t)(d0 + d0 * 1 + 2) < (int32_t)in_esi) {
        goto L_005E1920;
        do {
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x1D4;
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x1D4;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E194B;
            L_005E194B:;
            gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
        } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)in_esi);
    }
    if (__zf__) {
        gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + in_esi * 4 - 4);
    }
    return sub_005E1D10(d0, d0, a0, a1);
    L_005E1920:;
}
// 0x005E1A30 - heap_sift_down_005E1A30
// @lift 005E1A30
// @this ecx
// @branches 4
// @indirect 0
// @calls 005E1DA0
uint32_t heap_sift_down_005E1A30(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t r12 = guest_undefined();
    uint32_t v_m8;
    uint32_t t10 = guest_undefined();
    uint32_t t11 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a6;
    v_m8 = d0;
    if ((int32_t)(d0 + d0 * 1 + 2) < (int32_t)in_esi) {
        goto L_005E1A50;
        do {
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x154;
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x154;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E1A7B;
            L_005E1A7B:;
            gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
        } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)in_esi);
    }
    if (__zf__) {
        gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + in_esi * 4 - 4);
    }
    return sub_005E1DA0(d0, d0, a0, a1);
    L_005E1A50:;
}
// 0x005E1B60 - heap_sift_down_005E1B60
// @lift 005E1B60
// @this ecx
// @branches 4
// @indirect 0
// @calls 005E1E30
uint32_t heap_sift_down_005E1B60(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t r12 = guest_undefined();
    uint32_t v_m8;
    uint32_t t10 = guest_undefined();
    uint32_t t11 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a6;
    v_m8 = d0;
    if ((int32_t)(d0 + d0 * 1 + 2) < (int32_t)in_esi) {
        goto L_005E1B80;
        do {
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0xCC;
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0xCC;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E1BAB;
            L_005E1BAB:;
            gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
        } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)in_esi);
    }
    if (__zf__) {
        gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + in_esi * 4 - 4);
    }
    return sub_005E1E30(d0, d0, a0, a1);
    L_005E1B80:;
}
// 0x005E1C90 - heap_sift_down_005E1C90
// @lift 005E1C90
// @this ecx
// @branches 4
// @indirect 0
// @calls 005E1EC0
uint32_t heap_sift_down_005E1C90(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    uint32_t r12 = guest_undefined();
    uint32_t v_m8;
    uint32_t t10 = guest_undefined();
    uint32_t t11 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a6;
    v_m8 = d0;
    if ((int32_t)(d0 + d0 * 1 + 2) < (int32_t)in_esi) {
        goto L_005E1CB0;
        do {
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4) * 0x134;
            _p = gmem<uint32_t>(in_eax + ecx_unk * 4 - 4) * 0x134;
            if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_005E1CDB;
            L_005E1CDB:;
            gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + ecx_unk * 4);
        } while ((int32_t)(ecx_unk + ecx_unk * 1 + 2) < (int32_t)in_esi);
    }
    if (__zf__) {
        gmem<uint32_t>(in_eax + edx_unk * 4) = gmem<uint32_t>(in_eax + in_esi * 4 - 4);
    }
    return sub_005E1EC0(d0, d0, a0, a1);
    L_005E1CB0:;
}
// 0x005E1D10 - heap_sift_up_005E1D10
// @lift 005E1D10
// @this ecx
// @branches 3
// @indirect 0
uint32_t heap_sift_up_005E1D10(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t14;
    uint32_t t12 = guest_undefined();
    uint32_t t13 = guest_undefined();
    (void)self;
    (void)a2;
    if ((int32_t)a0 < (int32_t)in_eax) {
        L_005E1D30:;
        _p = gmem<uint32_t>(edi_unk + ecx_unk * 4) * 0x1D4;
        _p = gmem<uint32_t>(a1) * 0x1D4;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(edi_unk + esi_unk * 4) = edx_unk;
            if ((int32_t)a0 < (int32_t)ecx_unk) goto L_005E1D30;
            gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
    return 0;
        }
        gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
        return a1;
    }
    t14 = gmem<uint32_t>(a1);
    gmem<uint32_t>(in_edi + in_eax * 4) = gmem<uint32_t>(a1);
    return t14;
}
// 0x005E1DA0 - heap_sift_up_005E1DA0
// @lift 005E1DA0
// @this ecx
// @branches 3
// @indirect 0
uint32_t heap_sift_up_005E1DA0(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t14;
    uint32_t t12 = guest_undefined();
    uint32_t t13 = guest_undefined();
    (void)self;
    (void)a2;
    if ((int32_t)a0 < (int32_t)in_eax) {
        L_005E1DC0:;
        _p = gmem<uint32_t>(edi_unk + ecx_unk * 4) * 0x154;
        _p = gmem<uint32_t>(a1) * 0x154;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(edi_unk + esi_unk * 4) = edx_unk;
            if ((int32_t)a0 < (int32_t)ecx_unk) goto L_005E1DC0;
            gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
    return 0;
        }
        gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
        return a1;
    }
    t14 = gmem<uint32_t>(a1);
    gmem<uint32_t>(in_edi + in_eax * 4) = gmem<uint32_t>(a1);
    return t14;
}
// 0x005E1E30 - heap_sift_up_005E1E30
// @lift 005E1E30
// @this ecx
// @branches 3
// @indirect 0
uint32_t heap_sift_up_005E1E30(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t14;
    uint32_t t12 = guest_undefined();
    uint32_t t13 = guest_undefined();
    (void)self;
    (void)a2;
    if ((int32_t)a0 < (int32_t)in_eax) {
        L_005E1E50:;
        _p = gmem<uint32_t>(edi_unk + ecx_unk * 4) * 0xCC;
        _p = gmem<uint32_t>(a1) * 0xCC;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(edi_unk + esi_unk * 4) = edx_unk;
            if ((int32_t)a0 < (int32_t)ecx_unk) goto L_005E1E50;
            gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
    return 0;
        }
        gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
        return a1;
    }
    t14 = gmem<uint32_t>(a1);
    gmem<uint32_t>(in_edi + in_eax * 4) = gmem<uint32_t>(a1);
    return t14;
}
// 0x005E1EC0 - heap_sift_up_005E1EC0
// @lift 005E1EC0
// @this ecx
// @branches 3
// @indirect 0
uint32_t heap_sift_up_005E1EC0(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t14;
    uint32_t t12 = guest_undefined();
    uint32_t t13 = guest_undefined();
    (void)self;
    (void)a2;
    if ((int32_t)a0 < (int32_t)in_eax) {
        L_005E1EE0:;
        _p = gmem<uint32_t>(edi_unk + ecx_unk * 4) * 0x134;
        _p = gmem<uint32_t>(a1) * 0x134;
        if (((uint8_t)((_p & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            gmem<uint32_t>(edi_unk + esi_unk * 4) = edx_unk;
            if ((int32_t)a0 < (int32_t)ecx_unk) goto L_005E1EE0;
            gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
    return 0;
        }
        gmem<uint32_t>(edi_unk + esi_unk * 4) = gmem<uint32_t>(a1);
        return a1;
    }
    t14 = gmem<uint32_t>(a1);
    gmem<uint32_t>(in_edi + in_eax * 4) = gmem<uint32_t>(a1);
    return t14;
}
    }
}
