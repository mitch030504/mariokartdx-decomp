// ---------------------------------------------------------------------------
// csv.cpp - reconstructed glue sources, group "csv" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/csv.h"
namespace mkdx {
    namespace glue {
// 0x00834FB0 - csv_parse_int
// symbol-map: likely
// parses a comma-separated digit string into an int with overflow detection
// @lift 00834FB0
// @this ecx
// @branches 18
// @indirect 0
uint32_t csv_parse_int(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t a0, uint32_t a1)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t v_m5_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m5;
    uint32_t v_mC;
    (void)self;
    (void)in_ebx;
    if (a0 == 0) {
        return a0 & 0xFFFFFF00;
    }
    v_m5 = 0;
    v_mC = 0;
    gmem<uint32_t>(a0) = 0;
    if (in_eax <= 0) goto L_00835014;
    L_00834FE0:;
    if ((uint8_t)(a1 & 0xFFFFFF00 | gmem<uint8_t>(edx_unk + a1 * 1) & 0xFF) >= 0x30) {
        if ((uint8_t)eax_unk <= 0x39) goto L_00834FF2;
    }
    if ((uint8_t)eax_unk == 0x2C) {
        L_00834FF2:;
        if ((uint8_t)(eax_unk - 0x30) != 0xFF) goto L_00835001;
    }
    if ((uint8_t)ebx_unk == 0) {
        L_00835001:;
        if ((uint8_t)eax_unk == 0x2D) {
            v_m5 = 1;
        }
        if (edx_unk + 1 < in_eax) goto L_00834FE0;
    }
    if (esi_unk - 1 >= 0) {
        do {
            if ((uint8_t)(a1 & 0xFFFFFF00 | gmem<uint8_t>(edx_unk + a1 * 1) & 0xFF) >= 0x30) {
                if ((uint8_t)eax_unk <= 0x39) goto L_00835032;
            }
            if ((uint8_t)eax_unk != 0x2C) goto L_00835064;
            L_00835032:;
            if ((uint8_t)(eax_unk & 0xFFFFFF00 | (uint8_t)eax_unk - 0x30 & 0xFF) == 0xFF) goto L_00835064;
            if ((uint8_t)eax_unk == 0xFC) goto L_00835049;
            L_00835049:;
        } while (!__sf__);
    }
    if (v_m5_unk != 1) goto L_00835054;
    L_00835054:;
    gmem<uint32_t>(a0) = edi_unk;
    return edi_unk & 0xFFFFFF00 | 1;
    L_00835064:;
    if (ecx_unk != 1) goto L_0083504C;
    return eax_unk & 0xFFFFFF00;
    L_00835014:;
    L_0083504C:;
}
    }
}
