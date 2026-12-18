// ---------------------------------------------------------------------------
// aes128.cpp - reconstructed glue sources, group "aes128" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/aes128.h"
namespace mkdx {
    namespace glue {
// 0x008D0560 - aes128_key_expand_008D0560
// symbol-map: confirmed
// Expands a 128-bit AES key: builds the 256-byte GF(2^8) S-box at 0xEABDD8 and the round-key
//   schedule at 0xEABEE8.
// @lift 008D0560
// @branches 41
// @indirect 0
uint32_t aes128_key_expand_008D0560()
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t c = guest_undefined();
    uint32_t v_m14C_unk = guest_undefined();
    uint32_t t32;
    uint32_t ebp_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m12C_unk = guest_undefined();
    uint32_t v_m130_unk = guest_undefined();
    uint32_t v_m128_unk = guest_undefined();
    uint32_t v_m134_unk = guest_undefined();
    uint32_t v_m140_unk = guest_undefined();
    uint32_t v_m148_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t34;
    uint32_t t35;
    uint32_t t39;
    uint32_t v_m141_unk = guest_undefined();
    uint32_t t44;
    uint32_t t42;
    uint32_t t45;
    uint32_t v_m138;
    uint32_t v_m14C;
    uint32_t v_m124;
    uint32_t v_m12C;
    uint32_t v_m130;
    uint32_t v_m128;
    uint32_t v_m134;
    uint32_t v_m140;
    uint32_t v_m148;
    uint32_t v_m100;
    uint32_t v_m141;
    uint32_t v_m139;
    v_m138 = 0x90D0B0E;
    do {
        if (edx_unk + 7 < 8) {
            if (edx_unk == 0) goto L_008D05A1;
            do {
                if ((eax_unk + eax_unk & 0x100) == 0) goto L_008D059E;
                L_008D059E:;
            } while (ecx_unk != 1);
        }
        gmem<uint8_t>(frame - 332 + edx_unk * 1 + 0x33) = (uint8_t)eax_unk;
    } while (edx_unk + 1 + 7 < 0x20);
    L_008D05B4:;
    goto L_008D05C0;
    do {
        if ((eax_unk & c << 1) == 0) goto L_008D05CF;
        L_008D05CF:;
    } while (ecx_unk + 1 < 8);
    field<uint8_t>(eax_unk, 0xeabdd8) = (uint8_t)edx_unk;
    if (eax_unk + 1 < 0x100) goto L_008D05B4;
    v_m14C = 0;
    v_m124 = 0xEABEE8;
    do {
        t32 = v_m14C_unk;
        v_m12C = v_m14C_unk & 4;
        v_m130 = t32 & 8;
        v_m128 = t32 & 0x10;
        v_m134 = t32 & 0x20;
        v_m140 = t32 & 0x40;
        v_m148 = t32 & 0x80;
        do {
            if (ebp_unk == 0) goto L_008D0650;
            L_008D0650:;
            if (ebx_unk == 0) goto L_008D0658;
            L_008D0658:;
            if (v_m12C_unk == 0) goto L_008D0663;
            L_008D0663:;
            if (v_m130_unk == 0) goto L_008D066E;
            L_008D066E:;
            if (v_m128_unk == 0) goto L_008D0679;
            L_008D0679:;
            if (v_m134_unk == 0) goto L_008D0684;
            L_008D0684:;
            if (v_m140_unk == 0) goto L_008D068F;
            L_008D068F:;
            if (v_m148_unk == 0) goto L_008D069B;
            L_008D069B:;
        } while (edi_unk + 1 < 4);
        do {
            gmem<uint32_t>(eax_unk) = esi_unk;
        } while (ecx_unk - 1 != 0);
        t34 = v_m14C_unk + 1;
        v_m14C = v_m14C_unk + 1;
        v_m124 = eax_unk;
    } while (t34 < 0x100);
    v_m100 = 0;
    v_m14C = 1;
    L_008D06F2:;
    t35 = v_m14C_unk;
    v_m130 = v_m14C_unk & 8;
    v_m128 = t35 & 0x10;
    v_m134 = t35 & 0x20;
    v_m140 = t35 & 0x40;
    v_m148 = t35 & 0x80;
    L_008D0737:;
    if (esi_unk == 0) goto L_008D0742;
    L_008D0742:;
    if (edi_unk == 0) goto L_008D074A;
    L_008D074A:;
    if (ebp_unk == 0) goto L_008D0752;
    L_008D0752:;
    if (v_m130_unk == 0) goto L_008D075D;
    L_008D075D:;
    if (v_m128_unk == 0) goto L_008D0768;
    L_008D0768:;
    if (v_m134_unk == 0) goto L_008D0773;
    L_008D0773:;
    if (v_m140_unk == 0) goto L_008D077E;
    L_008D077E:;
    if (v_m148_unk == 0) goto L_008D0789;
    L_008D0789:;
    if ((uint8_t)((ecx_unk & 0xFFFFFF00 | gmem<uint8_t>((c >> (uint16_t)edx_unk) + 0xEABDD8) & 0xFF) & 0xFFFFFF00 | ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>((c >> (uint16_t)edx_unk) + 0xEABDD8) & 0xFF) ^ (uint8_t)edx_unk) & 0xFF) == 1) {
        if (ebx_unk + 1 < 0x100) goto L_008D0737;
    } else {
        gmem<uint8_t>(frame - 348 + v_m14C_unk * 1 + 0x5C) = (uint8_t)ebx_unk;
    }
    if (ebx_unk == 0x100) {
        t39 = v_m14C_unk + 1;
        v_m14C = v_m14C_unk + 1;
        if (t39 < 0x100) goto L_008D06F2;
        v_m14C = 0;
        v_m140 = 0xEABBD8;
    } else {
        return 2;
        L_008D07F0:;
    }
    v_m12C = (uint8_t)((eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFFFFFF00 | c << (uint8_t)(eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFF);
    v_m148 = 0;
    v_m141 = (uint8_t)(((uint8_t)((eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFFFFFF00 | c << (uint8_t)(eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFFFFFF00 | c << (uint8_t)((uint8_t)((eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFFFFFF00 | c << (uint8_t)(eax_unk & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)ecx_unk & 0xFF) & 0xFF);
    do {
        v_m139 = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(frame - 348 + (v_m148_unk | v_m12C_unk) * 1 + 0x5C) & 0xFF);
        do {
            do {
                if ((edi_unk & c << 1) == 0) goto L_008D0854;
                L_008D0854:;
            } while (eax_unk + 1 < 4);
        } while (esi_unk + 1 < 8);
        t42 = v_m148_unk;
        t44 = ((edx_unk & 0xFFFFFF00 | 1) & 0xFFFFFF00 | c << (uint8_t)(edx_unk & 0xFFFFFF00 | 1) & 0xFF) & 0xFFFFFF00 | v_m141_unk & 0xFF;
        gmem<uint8_t>(v_m140_unk + v_m148_unk * 1) = (uint8_t)(ebx_unk & 0xFFFFFF00 | ((uint8_t)ebx_unk ^ 0x63) & 0xFF);
        gmem<uint8_t>((uint8_t)(ebx_unk & 0xFFFFFF00 | ((uint8_t)ebx_unk ^ 0x63) & 0xFF) + 0xEABCD8) = (uint8_t)(t44 & 0xFFFFFF00 | (uint8_t)t44 + (uint8_t)t42 & 0xFF);
        v_m148 = t42 + 1;
    } while (t42 + 1 < 0x10);
    t45 = v_m14C_unk;
    v_m140 = v_m140_unk + 0x10;
    v_m14C = t45 + 1;
    if (t45 + 1 < 0x10) goto L_008D07F0;
    do {
        if (edx_unk + 7 < 8) {
            if (edx_unk == 0) goto L_008D08D1;
            do {
                if ((eax_unk + eax_unk & 0x100) == 0) goto L_008D08CE;
                L_008D08CE:;
            } while (ecx_unk != 1);
        }
        field<uint8_t>(edx_unk, 0xeabedf) = (uint8_t)eax_unk;
    } while (edx_unk + 1 + 7 < 8);
    return 0;
    L_008D05A1:;
    L_008D05C0:;
    L_008D08D1:;
}
    }
}
