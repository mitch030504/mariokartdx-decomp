// ---------------------------------------------------------------------------
// adpcm.cpp - reconstructed glue sources, group "adpcm" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/adpcm.h"
namespace mkdx {
    namespace glue {
// 0x008D31B0 - adpcm_decode_block_008D31B0
// symbol-map: likely
// decodes a 28-sample ADPCM block to PCM
// @lift 008D31B0
// @branches 7
// @indirect 0
uint32_t adpcm_decode_block_008D31B0(uint32_t in_eax, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t f32 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t __cf__ = guest_undefined();
    XMM xmm0_unk = guest_undefined();
    XMM xmm3_unk = guest_undefined();
    if ((uint8_t)(in_eax & 0xFFFFFF00 | field<uint8_t>(in_eax, 0x1) & 0xFF) == 7) {
        return (in_eax & 0xFFFFFF00 | field<uint8_t>(in_eax, 0x1) & 0xFF) & 0xFFFFFF00;
    }
    do {
        if ((c << (gmem<uint8_t>(esi_unk) & 15) & 0x8000) == 0) goto L_008D31F8;
        L_008D31F8:;
        gmem<uint32_t>(frame - 128 + edi_unk * 4 + 0x10) = f2u(gmem<uint32_t>((uint32_t)(uintptr_t)(xmm0_unk.f32)));
        if ((c << (edx_unk & 0xF0) & 0x8000) == 0) goto L_008D321E;
        L_008D321E:;
        gmem<uint32_t>(frame - 128 + (edi_unk + 2) * 4 + 12) = f2u(gmem<uint32_t>((uint32_t)(uintptr_t)(xmm0_unk.f32)));
    } while (edi_unk + 2 < 0x1C);
    goto L_008D3260;
    do {
        field<uint32_t>(a1, 0x4) = f2u(gmem<uint32_t>((uint32_t)(uintptr_t)(xmm0_unk.f32)));
        gmem<uint32_t>(frame - 124 + eax_unk * 4 + 12) = f2u(gmem<uint32_t>((uint32_t)(uintptr_t)(xmm3_unk.f32)));
        gmem<uint32_t>(a1) = f2u(gmem<uint32_t>((uint32_t)(uintptr_t)(xmm3_unk.f32)));
        if (!__cf__) {
            if (!__cf__) goto L_008D32AC;
        }
        gmem<uint16_t>(a0 + eax_unk * 2) = (uint16_t)edx_unk;
    } while (eax_unk + 1 < 0x1C);
    return eax_unk & 0xFFFFFF00 | 1;
    L_008D3260:;
    L_008D32AC:;
}
    }
}
