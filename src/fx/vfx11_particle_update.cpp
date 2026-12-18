// vfx11_particle_update.cpp - B14-fx continuation 11, group `vfx`.
// 005D5EB0: the fifth instance of the 005D5730 draw-record builder family
// (vfx8_particle_update.cpp), with its own jump table at 0x5D6188 and type
// classifier at 0x5D61A9 and a different instance stride (0xCC).
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005D5EB0 vfx_particle_update_variant_c_005D5EB0   [reconstructed]
// Per-instance draw-record builder. `src_begin` (ECX) walks an array of
// 0xCC-byte instances up to `src_end`; for every instance it walks
// min(source->count_10, 0x40) draw elements and appends one record per
// element to the `out_base` stream, dispatching on the element type id.
// Stack ABI (ret 0): [ebp+8] = src_end, [ebp+0xC] = out_base (loaded into ESI
// once, then the slot is reused as the instance cursor), [ebp+0x10] =
// source, [ebp+0x14] = context handed to the record writers; ECX = src_begin.
// The record cursor ESI is shared by all instances (it is never reset);
// EDI = ESI + 0x54 is maintained in lockstep and is the record tail.
// The byte classifier g_5D61A9 (5D61A9) maps element type ids onto the
// 8-slot jump table g_5D6188 (5D6188); its contents are
// 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0.
// Type ids 4..6, 15 and 23 select slot 8, which is past the table: the dword
// at 0x5d61a8 is 0 in the image, so the original would jump to null.
// Jump targets: slot 0 0x5D6157 (no record emitted), slot 1 0x5D5F07,
// slot 2 0x5D5F41, slot 3 0x5D5FB6, slot 4 0x5D6017, slot 5 0x5D6068,
// slot 6 0x5D60C9, slot 7 0x5D6112.
// The x87 pair (st0 = 1.0, st1 = 0.0) is loaded once before the element loop
// and re-loaded after every case that consumes it; the case bodies below
// write it out as the literal 0.0f/1.0f values it holds.
// @lift 005D5EB0
// @this esi   (esi = the output record cursor, not an incoming this)
// @class VfxUpdateRecord
// @delegatedGlobals 0x5D5F07 0x5D5F41 0x5D5FB6 0x5D6017 0x5D6068 0x5D60C9 0x5D6112 0x5D6157
//   (jump-table targets: code labels, reached only through the table, never
//   referenced by name in C)
// @branches 22
// @indirect 0   (the jump-table dispatch_jmp is not counted by the checker)
void vfx_particle_update_variant_c_005D5EB0(VfxUpdateSource *src_end,
                                            uint8_t *out_base,
                                            VfxDrawListSource *source,
                                            VfxElementContext *context,
                                            VfxUpdateSource *src_begin /* ECX */)
{
    // [ebp-4] = min(source->count_10, 0x40), signed: a negative count is
    // kept and makes the `j != limit` loop run until the counter wraps.
    int32_t limit = source->count_10;                                 // +0x10
    if (limit >= 0x40)
        limit = 0x40;
    if (src_begin == src_end)
        return;

    // ESI: output cursor, shared by every instance (never reset).
    uint8_t *out = out_base;
    uint8_t *tail = out + 0x54;                        // EDI
    for (VfxUpdateSource *cursor = src_begin; cursor != src_end;
         cursor = reinterpret_cast<VfxUpdateSource *>(
             reinterpret_cast<uint8_t *>(cursor) + 0xCC)) {
        for (int32_t j = 0; j != limit; ++j) {
            VfxDrawElement *element = source->elements_14[j];    // +0x14
            VfxUpdateRecord *record = reinterpret_cast<VfxUpdateRecord *>(out);
            // Byte classifier g_5D61A9: 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0,
            // 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0.
            // Structured form of the jump table g_5D6188 (5D6188).
            const uint8_t *type_to_case =
                reinterpret_cast<const uint8_t *>(&g_5D61A9);
            switch (type_to_case[element->type_00]) {             // +0x00
            case 0:  // 0x5D6157: no record emitted
                break;
            case 1:  // 0x5D5F07
                // st1 to +0x08/+0x0C/+0x10, st0 to +0x14, then the frame
                // builder (ECX = element, EAX = record).
                if (record) {
                    record->w08 = 0.0f;
                    record->w0C = 0.0f;
                    record->w10 = 0.0f;
                    record->w14 = 1.0f;
                }
                vfx_curve_billboard_frame(
                    reinterpret_cast<VfxCurveQuadOwner *>(element),
                    reinterpret_cast<float *>(record));
                out += 0x18;
                tail += 0x18;
                break;
            case 2:  // 0x5D5F41
                // Five 4-float blocks at +0x00..+0x4F, then
                // vfx_particle_billboard_update_l(record, element) with
                // EAX = context.
                if (record) {
                    record->w00 = 0.0f; record->w04 = 0.0f; record->w08 = 0.0f; record->w0C = 1.0f;
                    record->w10 = 0.0f; record->w14 = 0.0f; record->w18 = 0.0f; record->w1C = 1.0f;
                    record->w20 = 0.0f; record->w24 = 0.0f; record->w28 = 0.0f; record->w2C = 1.0f;
                    record->w30 = 0.0f; record->w34 = 0.0f; record->w38 = 0.0f; record->w3C = 1.0f;
                    record->w40 = 0.0f; record->w44 = 0.0f; record->w48 = 0.0f; record->w4C = 1.0f;
                }
                guest::vfx_particle_billboard_update_l(record, element);
                out += 0x58;
                tail += 0x58;
                break;
            case 3:  // 0x5D5FB6
                // Four 4-float blocks at +0x0C..+0x4B, then
                // vfx_particle_billboard_update_m: EAX = context, ECX = record,
                // stack: element.
                if (record) {
                    record->w0C = 0.0f;
                    record->w10 = 0.0f; record->w14 = 0.0f; record->w18 = 0.0f; record->w1C = 1.0f;
                    record->w20 = 0.0f; record->w24 = 0.0f; record->w28 = 0.0f; record->w2C = 1.0f;
                    record->w30 = 0.0f; record->w34 = 0.0f; record->w38 = 0.0f; record->w3C = 1.0f;
                    record->w40 = 0.0f; record->w44 = 0.0f; record->w48 = 1.0f;
                }
                guest::vfx_particle_billboard_update_m(context, record, element);
                out += 0x4C;
                tail += 0x4C;
                break;
            case 4:  // 0x5D6017
                // Three 4-float blocks at +0x00, +0x10 and +0x24 (the +0x20
                // word is left untouched), then vfx_curve_billboard_frame_b
                // with ECX = element.
                if (record) {
                    record->w00 = 0.0f; record->w04 = 0.0f; record->w08 = 0.0f; record->w0C = 1.0f;
                    record->w10 = 0.0f; record->w14 = 0.0f; record->w18 = 0.0f; record->w1C = 1.0f;
                    record->w24 = 0.0f; record->w28 = 0.0f; record->w2C = 0.0f; record->w30 = 1.0f;
                }
                guest::vfx_curve_billboard_frame_b(element);
                out += 0x38;
                tail += 0x38;
                break;
            case 5:  // 0x5D6068
                // One 4-float block at +0x04, written twice: once behind a
                // null check and once unconditionally (the original has no
                // null check on the second store).
                if (record) {
                    record->w04 = 0.0f;
                    record->w08 = 0.0f;
                    record->w0C = 0.0f;
                    record->w10 = 1.0f;
                }
                record->w04 = 0.0f;
                record->w08 = 0.0f;
                record->w0C = 0.0f;
                record->w10 = 1.0f;
                // kind_3C: 0 = constant value_40, 1 = evaluate the curve
                // (EDX = &element->curve_44, stack 0.0f).
                if (element->kind_3C == 0) {                          // +0x3C
                    record->w00 = element->value_40;                 // +0x40
                } else if (element->kind_3C - 1 == 0) {
                    record->w00 = guest::vfx_curve_eval(element->curve_44, 0.0f);
                }
                out += 0x14;
                tail += 0x14;
                break;
            case 6:  // 0x5D60C9
                // The x87 pair is dropped; an optional FPU leaf runs on the
                // record, the element is registered, then the record tail
                // (+0x54..+0x60) and +0x50 are copied from the source.
                if (record)
                    guest::fpu_leaf_005DA680(record);
                guest::vfx_hash_table_register_005DAA70(element);
                {
                    VfxUpdateSourceC *src =
                        reinterpret_cast<VfxUpdateSourceC *>(cursor);
                    record->tail_54 = src->tail_40;                   // +0x54
                    record->tail_58 = src->tail_44;                   // +0x58
                    record->tail_5C = src->tail_48;                   // +0x5C
                    record->tail_60 = src->tail_4C;                   // +0x60
                    record->extent_50 = src->extent_28;               // +0x50
                }
                out += 0x78;
                tail += 0x78;
                break;
            case 7:  // 0x5D6112
                // Two 4-float blocks at +0x00 and +0x10, then
                // vfx_particle_velocity_update(element, record):
                // ECX = element, stack: record, EAX = context.
                if (record) {
                    record->w00 = 0.0f; record->w04 = 0.0f; record->w08 = 0.0f; record->w0C = 1.0f;
                    record->w10 = 0.0f; record->w14 = 0.0f; record->w18 = 0.0f; record->w1C = 1.0f;
                }
                guest::vfx_particle_velocity_update(element, record);
                out += 0x20;
                tail += 0x20;
                break;
            default:
                // classifier slot 8: null jump-table entry in the image
                break;
            }
        }
    }
    (void)tail;  // EDI is maintained in lockstep with ESI by the original
}
}
