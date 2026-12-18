// ---------------------------------------------------------------------------
// ring.cpp - reconstructed glue sources, group "ring" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ring.h"
namespace mkdx {
    namespace glue {
// 0x006006D0 - ring_buffer_length_006006D0
// symbol-map: likely
// Counts the elements between two positions of a circular buffer descriptor (data +0x1C,
//   capacity +0xC, stride +0x10, head +0x20).
// @lift 006006D0
// @branches 7
// @indirect 0
uint32_t ring_buffer_length_006006D0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t t15;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    if (field<uint8_t>(in_eax, 0x4) != 0) {
        return 0;
    }
    t15 = field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0xc);
    v_m8 = in_esi;
    if (t15 != 0) {
        if (edi_unk == 0) goto L_0060072A;
        if (eax_unk < in_esi) {
            do {
                if (ecx_unk + 1 >= edx_unk) {
                    v_mC = eax_unk + edi_unk;
                    if (in_esi < eax_unk + edi_unk) goto L_0060071C;
                    L_0060071C:;
                }
            } while (eax_unk < in_esi);
        }
        return ebx_unk;
    }
    return 0;
    L_0060072A:;
}
// 0x00605210 - ring_index_next_00605210
// symbol-map: likely
// Advances a ring-buffer cursor: increments [edx], wraps to [edx+4] when it reaches [edx+8],
//   and normalises the result into the ring by adding/subtracting the span.
// @lift 00605210
// @branches 4
// @indirect 0
uint32_t ring_index_next_00605210(uint32_t d0)
{
    uint32_t t17;
    uint32_t ecx_unk = guest_undefined();
    t17 = gmem<uint32_t>(d0) + 1;
    ++gmem<uint32_t>(d0);
    if (t17 == field<uint32_t>(d0, 0x8)) {
        gmem<uint32_t>(d0) = field<uint32_t>(d0, 0x4);
    return guest_undefined();
    }
    L_00605230:;
    if (ecx_unk >= field<uint32_t>(d0, 0x4)) {
        if ((int32_t)field<uint32_t>(d0, 0x8) >= (int32_t)ecx_unk) goto L_00605244;
        if (ecx_unk <= field<uint32_t>(d0, 0x8)) goto L_00605230;
        goto L_00605230;
    }
    goto L_00605230;
    L_00605244:;
    gmem<uint32_t>(d0) = ecx_unk;
    return guest_undefined();
}
    }
}
