// ---------------------------------------------------------------------------
// int.cpp - reconstructed glue sources, group "int" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/int.h"
namespace mkdx {
    namespace glue {
// 0x00808940 - int_digit_count_fits
// symbol-map: likely
// formats the integer ecx into the wide buffer at ebx with zero/space padding, returning false
//   when its digit count exceeds the field width argument
// @lift 00808940
// @this ecx
// @branches 10
// @indirect 0
uint32_t int_digit_count_fits(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t v_m8;
    int64_t _p = guest_undefined();
    if (self == 0) {
        do {
        } while (self != 0);
        v_m8 = esi_unk;
    } else {
        v_m8 = 1;
    }
    if ((int32_t)esi_unk > (int32_t)a1) {
        return a1 & 0xFFFFFF00;
    }
    if (g_00EAEC58 != 0) goto L_00808997;
    L_00808997:;
    if (a2 != 0) {
        if ((int32_t)(a1 - 1) >= 0) {
            do {
                gmem<uint16_t>(a0 + (esi_unk - 1) * 2 + 2) = (uint16_t)(ecx_unk - ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4 + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4)) + edi_unk);
            } while ((int32_t)(a1 - 1) >= 0);
        }
        gmem<uint16_t>(a0 + a1 * 2) = 0;
        return a1 & 0xFFFFFF00 | 1;
    }
    if (self == 0) {
        gmem<uint16_t>(a0) = (uint16_t)edi_unk;
    }
    if ((int32_t)self >= 0) {
        do {
            gmem<uint16_t>(a0 + (esi_unk - 1) * 2 + 2) = (uint16_t)(ecx_unk - ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4 + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4)) + edi_unk);
        } while ((int32_t)self >= 0);
    }
    gmem<uint16_t>(a0 + v_m8_unk * 2) = 0;
    return 1;
}
    }
}
