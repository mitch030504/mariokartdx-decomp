// vfx12_vertex_build.cpp - B14-fx continuation 12, group `vfx`.
// 004DB0C0 vfx_type_vertex_build: dispatches by a type byte and a sub-type to
// one of six vertex builders, then transforms the indexed element matrices
// into the owner's bounds record.
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004DB0C0 vfx_type_vertex_build_004DB0C0   [reconstructed]
// Stack arguments (lowest first): [ebp+8] base, [ebp+0xC] count,
// [ebp+0x10] index array, [ebp+0x14] owner, [ebp+0x18] value, [ebp+0x1C] type
// byte. Register arguments read before being written: EAX, ECX and EDI (they
// are forwarded to the builder).
//
// 1. sub = owner->subtype_388;
//    type == 0: sub == 0 -> 005D0750, sub == 1 -> 005D1270, else 005D1F40;
//    type != 0: sub == 0 -> 005CCC90, sub == 1 -> 005CDEC0, else 005CF390;
//    each gets (ECX, base, count, index array, EDI, EAX, owner, value);
// 2. sink->field_114 += builder_result - value;
// 3. n = min(owner->count_10, 0x40); if n == 0 return;
// 4. the owner's +0x14 pointer array is scanned for a dword 0x13; none ->
//    return;
// 5. count <= 0 -> return;
// 6. for each i < count: element = base + index[i] * 0x160;
//    out[0..3] = element->matrix_row0_88[0..3] dotted with the four columns
//    of the object matrix at element->object_00; the translation at +0x14C
//    is added to out[0..2];
//    when any of the four is NaN (the fucompp parity tests) the four values
//    are stored at element+0x13C..0x148.
// @lift 004DB0C0
// @branches 16
// @indirect 0
void vfx_type_vertex_build_004DB0C0(uint8_t *base, int32_t count,
                                   uint32_t *indices, VfxVertexOwner *owner,
                                   uint32_t value, uint8_t type,
                                   uint32_t eax_in, uint32_t ecx_in,
                                   uint32_t edi_in)
{
    uint32_t sub = owner->subtype_388;                                // +0x388
    uint32_t built;
    if (type == 0) {
        if (sub == 0)
            built = static_cast<uint32_t>(guest::vfx_trig_vertex_build_005D0750(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
        else if (sub == 1)
            built = static_cast<uint32_t>(guest::vfx_type_vertex_build_005D1270(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
        else
            built = static_cast<uint32_t>(guest::vfx_ribbon_emitter_update(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
    } else {
        if (sub == 0)
            built = static_cast<uint32_t>(guest::vfx_trig_vertex_build_005CCC90(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
        else if (sub == 1)
            built = static_cast<uint32_t>(guest::vfx_type_vertex_build_005CDEC0(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
        else
            built = static_cast<uint32_t>(guest::vfx_ribbon_emitter_update_b(
                ecx_in, base, count, indices, edi_in, eax_in, owner, value));
    }

    // 004DB164: EDI is the sink object, +0x114 accumulates the difference.
    VfxVertexSink *sink = reinterpret_cast<VfxVertexSink *>(edi_in);
    sink->field_114 += built - value;                                 // +0x114

    // 004DB16C: n = min(owner->count_10, 0x40).
    uint32_t n = owner->count_10;                                     // +0x10
    if (static_cast<int32_t>(n - 0x40) >= 0)
        n = 0x40;
    if (n == 0)
        return;

    // 004DB185: scan the +0x14 array for an element whose first dword is 0x13.
    uint8_t **scan = owner->array_14;                                 // +0x14
    bool has_13 = false;
    do {
        if (*reinterpret_cast<uint32_t *>(*scan) == 0x13)
            has_13 = true;
        ++scan;
    } while (--n != 0);
    if (!has_13)
        return;
    if (count <= 0)                                                  // +0xC
        return;

    // 004DB1B0: transform loop.
    for (int32_t i = 0; i < count; ++i) {
        VfxVertexElement *element = reinterpret_cast<VfxVertexElement *>(
            base + indices[i] * 0x160);
        uint8_t *object = element->object_00;                         // +0x00
        float *m = element->matrix_row0_88;                           // +0x88
        float out[4];
        // Row 0 of the element matrix times the four columns of the object
        // matrix (columns at +0x00/+0x10/+0x20/+0x30).
        for (int col = 0; col < 4; ++col) {
            const float *column =
                reinterpret_cast<const float *>(object) + col * 4;
            out[col] = m[0] * column[0] + m[1] * column[1] +
                       m[2] * column[2] + m[3] * column[3];
            if (col < 3)
                out[col] += element->translation_14C[col];            // +0x14C
        }

        // 004DB2A1..004DB2DE: store when any of the four is unordered (NaN).
        if (out[0] != out[0] || out[1] != out[1] || out[2] != out[2] ||
            out[3] != out[3]) {
            element->bounds_13C[0] = out[0];                          // +0x13C
            element->bounds_13C[1] = out[1];                          // +0x140
            element->bounds_13C[2] = out[2];                          // +0x144
            element->bounds_13C[3] = out[3];                          // +0x148
        }
    }
}
}
