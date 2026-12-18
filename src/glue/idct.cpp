// ---------------------------------------------------------------------------
// idct.cpp - reconstructed glue sources, group "idct" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/idct.h"
namespace mkdx {
    namespace glue {
// 0x008CC680 - idct_8x8_q11_008CC680
// symbol-map: likely
// 8x8 integer IDCT with Q11 fixed-point multiplies and +0x400 rounding.
// @lift 008CC680
// @branches 9
// @indirect 0
uint32_t idct_8x8_q11_008CC680(uint32_t in_eax, uint32_t d0, uint32_t a0, uint32_t a1)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t t16;
    uint32_t edx_unk = guest_undefined();
    uint32_t t18;
    uint32_t v_m24_unk = guest_undefined();
    uint32_t t19;
    uint32_t v_m20;
    uint32_t v_m24;
    int64_t _p;
    (void)in_eax;
    (void)d0;
    (void)a1;
    do {
        t16 = (uint8_t)((eax_unk & 0xFFFFFF00 | gmem<uint8_t>(edi_unk) & 0xFF) & 0xFFFFFF00 | (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(edi_unk) & 0xFF) & 15 & 0xFF);
        gmem<uint16_t>(frame - 52 + esi_unk * 2 + 0x18) = (uint16_t)((ecx_unk & 0xFFFFFF00 | (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(edi_unk) & 0xFF) & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(edi_unk) & 0xFF) & 0xFF) & 0xFF);
        gmem<uint16_t>(frame - 52 + esi_unk * 2 + 0x1A) = (uint16_t)t16;
    } while (esi_unk + 2 < 14);
    goto L_008CC6D0;
    do {
        if ((uint16_t)gmem<uint16_t>(frame - 52 + eax_unk * 2 + 0x18) >= 8) {
            gmem<uint16_t>(frame - 52 + eax_unk * 2 + 0x18) = (uint16_t)(ecx_unk - 0x10);
        }
        if ((uint16_t)gmem<uint16_t>(frame - 52 + eax_unk * 2 + 0x1A) >= 8) {
            gmem<uint16_t>(frame - 52 + eax_unk * 2 + 0x1A) = (uint16_t)(ecx_unk - 0x10);
        }
    } while (eax_unk + 2 < 14);
    v_m20 = (uint16_t)(c << 1 & 0xFFFF);
    v_m24 = 7;
    do {
        _p = gmem<uint16_t>(esi_unk) * gmem<uint16_t>(edx_unk);
        _p = gmem<uint16_t>(frame - 26 - a0 + ecx_unk * 1 - 2) * (uint16_t)(c << 1 & 0xFFFF);
        _p = field<uint16_t>(esi_unk, 0x2) * field<uint16_t>(edx_unk, 0x2);
        if ((int32_t)c >> _p + (c << _p) + _p * 1 + 0x400 > 0x7FFF) {
            if ((int32_t)c >> _p + (c << _p) + _p * 1 + 0x400 >= 0xFFFF8000) goto L_008CC766;
        }
        gmem<uint16_t>(ecx_unk) = (uint16_t)eax_unk;
        t18 = _p & 0xFFFF0000 | gmem<uint16_t>(edx_unk) & 0xFFFF;
        gmem<uint16_t>(edx_unk) = (uint16_t)eax_unk;
        field<uint16_t>(edx_unk, 0x2) = (uint16_t)t18;
        _p = field<uint16_t>(esi_unk, 0x2) * (uint16_t)t18;
        _p = gmem<uint16_t>(esi_unk) * (uint16_t)eax_unk;
        _p = gmem<uint16_t>(frame - 26 - a0 + ecx_unk * 1) * (uint16_t)(c << 1 & 0xFFFF);
        if ((int32_t)c >> (c << _p) + (_p + _p) * 1 + 0x400 > 0x7FFF) {
            if ((int32_t)c >> (c << _p) + (_p + _p) * 1 + 0x400 >= 0xFFFF8000) goto L_008CC7B8;
        }
        field<uint16_t>(ecx_unk, 0x2) = (uint16_t)eax_unk;
        t19 = _p + _p & 0xFFFF0000 | gmem<uint16_t>(edx_unk) & 0xFFFF;
        v_m24 = v_m24_unk - 1;
        field<uint16_t>(edx_unk, 0x2) = (uint16_t)t19;
        gmem<uint16_t>(edx_unk) = (uint16_t)eax_unk;
    } while (v_m24_unk - 1 != 0);
    return guest_undefined();
    L_008CC6D0:;
    L_008CC766:;
    L_008CC7B8:;
}
    }
}
