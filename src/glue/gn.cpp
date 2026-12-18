// ---------------------------------------------------------------------------
// gn.cpp - reconstructed glue sources, group "gn" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/gn.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006F83F0 - gn_frame_parser_006F83F0
// symbol-map: likely
// parses a GN frame: reads the BE16 length and signed type, then dispatches the payload
// @lift 006F83F0
// @branches 2
// @indirect 3
uint32_t gn_frame_parser_006F83F0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r22;
    uint32_t c = guest_undefined();
    uint32_t t26 = guest_undefined();
    uint32_t r27;
    uint32_t eax_unk = guest_undefined();
    r22 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 12), in_edi, in_ebx, a3);
    if ((int32_t)a0 >= (int32_t)(r22 + 3)) {
        field<uint32_t>(in_esi, 0x4) = gmem<uint8_t>(in_eax);
        field<uint32_t>(in_esi, 0x8) = c << field<uint8_t>(in_eax, 0x1) | field<uint8_t>(in_eax, 0x2);
        r27 = invoke(t26, in_eax + 3, a0 - 3);
        if ((int32_t)r27 < 0) goto L_006F8450;
        return eax_unk + 3;
    }
    invoke(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 12));
    L_006F8450:;
    return guest_undefined();
}
// 0x006FB5B0 - gn_slot_flag_check_006FB5B0
// symbol-map: likely
// checks four flag bytes (bits 1 and 2) of a slot entry and returns a boolean
// @lift 006FB5B0
// @this ecx
// @branches 4
// @indirect 0
uint32_t gn_slot_flag_check_006FB5B0(uint32_t self, uint32_t d0, uint32_t in_ebx)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)in_ebx;
    if (self <= 3) {
        do {
            if (((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(d0 + self * 4 + eax_unk * 1) & 0xFF) & 1) != 0) {
                if (((uint8_t)ecx_unk & 2) == 0) goto L_006FB5D6;
            }
        } while ((int32_t)(eax_unk + 1) < 4);
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_006FB5D6:;
}
// 0x006FB760 - gn_frame_write_006FB760
// symbol-map: likely
// builds a GN frame (3-byte header + payload) in the buffer at arg+0x12184, rejecting frames
//   over 0x2000 bytes
// @lift 006FB760
// @branches 9
// @indirect 4
// @calls 006F82A0
uint32_t gn_frame_write_006FB760(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r22;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r25;
    uint32_t c = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r27;
    uint32_t esi_unk = guest_undefined();
    uint32_t r28;
    uint32_t v_mC;
    (void)in_ebx;
    (void)a4;
    r22 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 12), in_edi, in_esi);
    if ((int32_t)(r22 + 3) >= 0x2000) {
        return 0;
    }
    v_mC = 0;
    if (field<uint32_t>(in_eax, 0x4) == 0xFFFFFFFF) {
        L_006FB79F:;
        exit(1);
    }
    if ((int32_t)edi_unk >= 3) {
        field<uint8_t>(a0, 0x12184) = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(in_eax, 0x4) & 0xFF);
        r25 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 8), a0 + 0x12184 + 3, edi_unk - 3);
        if (r25 < 0) goto L_006FB7DB;
        if (eax_unk + 3 > 0xFFFF) goto L_006FB79F;
        gmem<uint8_t>(a0 + 0x12184 + 1) = (uint8_t)((int32_t)c >> eax_unk);
        gmem<uint8_t>(a0 + 0x12184 + 2) = (uint8_t)eax_unk;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = field<uint32_t>(ebp_unk, 0x8) + 0x12174;
    do {
        r27 = invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0x4));
        if ((uint8_t)r27 != 0) {
            if (esi_unk >= 4) goto L_006FB81B;
            r28 = sub_006F82A0(field<uint32_t>(ebp_unk, 0x8) + 4, field<uint32_t>(ebp_unk, 0x8) + 4, a0 + 0x12184);
            if (r28 < 0) goto L_006FB81B;
            ++field<uint32_t>(ebp_unk, 0xfffffff8);
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
    } while (esi_unk + 1 < 4);
    return field<uint32_t>(ebp_unk, 0xfffffff8);
    L_006FB7DB:;
    L_006FB81B:;
}
    }
}
