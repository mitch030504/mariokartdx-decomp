// vfx13_font_helper.cpp - B14-fx continuation 13, group `vfx`.
// 004C3C50 Font::helper: walks the font's per-index records and dispatches each
// element of the index's element array to one of eight builders by type id.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// x87 fucompp + fnstsw ax + test ah,0x44: the code jumps when (C3|C2) == 0,
// i.e. when the two values are different and ordered (neither is NaN).
inline bool x87_different_ordered(float a, float b)
{
    return !(a == b) && !(a != a) && !(b != b);
}

// The type-id -> case-index byte table lives in .text at 0x4C3F9B; the 8-entry
// jump table is at 0x4C3F78. A table value of 8 would jump through the zero
// dword at 0x4C3F98, so valid elements never carry such a type.
constexpr uintptr_t kTypeCaseTable = 0x4C3F9B;

} // namespace
// ---------------------------------------------------------------------------
// 004C3C50 Font__helper_004C3C50   [reconstructed]
// [ebp+8] = owner, [ebp+0xC] = argument passed to the builders; ret 8.
//
// 1. guard: sub = owner->+0x04, if owner->count_14 == 0 return; the inner limit
//    is [sub+0x10] clamped: 0x40 when [sub+0x10]-0x40 >= 0, else [sub+0x10]
//    (a negative limit means the inner loop is skipped);
// 2. outer loop i in [0, owner->count_B8):
//    - index = owner->indices_C8[i];
//    - 0x164-stride matrix record and 0xE4-stride record selected by index;
//    - the 0xE4 record's +0xD4..+0xE0 are set to (0, 0, 0, 1);
//    - inner loop j in [0, limit): element = sub->array_14[j]; the type id at
//      element+0x00 selects a case through the byte table at 0x4C3F9B;
//    - each case calls its builder and advances the payload cursor by the
//      record's own size (0x18, 0x58, 0x4C, 0x38, 0x14, 0x78, 0x20);
//    - case 6 (0x4C3DA5) also transforms the position by the matrix and stores
//      the result into element+0xC4..+0xD0 when a component is different and
//      ordered;
//    - after the inner loop the +0xC0..+0xCC accumulators are updated from the
//      0xE4 record's +0xD4..+0xE0 and +0xCC is set to 1.0;
// 3. the two x87 slots carried across the outer loop hold (1.0, 0.0).
// @lift 004C3C50
// @this ecx   (the owner at entry; inside a case body ecx is the element)
// @class VfxFontOwner
// @branches 18
// @indirect 0
// @delegatedGlobals 0x4C3D15 0x4C3D2E 0x4C3D4E 0x4C3D71 0x4C3D8B 0x4C3DA5 0x4C3ED4 0x4C3EF5 0x4C3F78 0x4C3F9B
void Font__helper_004C3C50(VfxFontOwner *owner, void *argC)
{
    VfxFontSub *sub = reinterpret_cast<VfxFontSub *>(owner->sub_04); // +0x04
    if (owner->count_14 <= 0)                                       // +0x14
        return;

    // 004C3C6C: limit = min(0x40, [sub+0x10]) with a signed test.
    int32_t limit = 0x40;
    int32_t subLimit = sub->limit_10;                               // +0x10
    if (subLimit - 0x40 < 0)
        limit = subLimit;

    int32_t outer = 0;
    do {
        uint32_t index = owner->indices_C8[outer];                  // +0xC8
        VfxFontMatrixRecord *matrix_record =
            reinterpret_cast<VfxFontMatrixRecord *>(
                reinterpret_cast<uint8_t *>(owner->matrices_C0) +   // +0xC0
                index * 0x164);
        VfxFontRecord *record = reinterpret_cast<VfxFontRecord *>(
            owner->records_C4 + index * 0xE4);                       // +0xC4
        // The x87 slots carried into this iteration are (st0, st1) =
        // (1.0, 0.0): they are stored into the record and reused below.
        record->field_D4 = 0.0f;                                    // +0xD4
        record->field_D8 = 0.0f;                                    // +0xD8
        record->field_DC = 0.0f;                                    // +0xDC
        record->field_E0 = 1.0f;                                    // +0xE0

        uint8_t *record_d4 = reinterpret_cast<uint8_t *>(record) + 0xD4;
        uint8_t *payload = owner->payload_D0 + index * owner->count_14;
        for (int32_t inner = 0; inner < limit; ++inner) {
            VfxFontElement *element =
                reinterpret_cast<VfxFontElement *>(sub->array_14[inner]); // +0x14
            uint8_t case_index =
                reinterpret_cast<const uint8_t *>(kTypeCaseTable)[
                    element->type_00];                            // +0x00
            switch (case_index) {
            case 0:  // 004C3EF5
                break;
            case 1:  // 004C3D15: ECX = EAX = element, args (payload, payload)
                guest::vfx_billboard_quad_copy(record_d4, payload);
                payload += 0x18;
                break;
            case 2:  // 004C3D2E: ECX = matrix record, EAX = owner->+0x08
                guest::vfx_billboard_helper_004C5CB0(
                    record_d4, owner->field_08, element, argC, element);
                payload += 0x58;
                break;
            case 3:  // 004C3D4E: ECX = matrix record, EAX = owner->+0x08
                guest::vfx_particle_billboard_update_g(
                    record_d4, payload, element, argC, element);
                payload += 0x4C;
                break;
            case 4:  // 004C3D71: ECX = owner, EDX = owner->+0x08
                guest::vfx_billboard_quad_from_view(record_d4, element,
                                                   matrix_record);
                payload += 0x38;
                break;
            case 5:  // 004C3D8B: ECX = EAX = element
                guest::vfx_billboard_helper_004C6690(record_d4, payload,
                                                    matrix_record, argC);
                payload += 0x14;
                break;
            case 6: { // 004C3DA5: ECX = ESI = element, EDI = matrix record
                guest::vfx_billboard_from_camera_004C67B0(record_d4, payload,
                                                         element);
                float *m = matrix_record->matrix_00;                // +0x00
                float v0 = record->field_64 + record->field_D4;      // +0x64 +0xD4
                float v1 = record->field_68 + record->field_D8;      // +0x68 +0xD8
                float v2 = record->field_6C + record->field_DC;      // +0x6C +0xDC
                // Row-vector times matrix, in the x87 evaluation order:
                // out[j] = ((m[j]*v0 + m[4+j]*v1) + m[8+j]*v2) + m[12+j].
                float out0 = ((m[0] * v0 + m[4] * v1) + m[8] * v2) + m[12];
                float out1 = ((m[1] * v0 + m[5] * v1) + m[9] * v2) + m[13];
                float out2 = ((m[2] * v0 + m[6] * v1) + m[10] * v2) + m[14];
                float out3 = ((m[3] * v0 + m[7] * v1) + m[11] * v2) + m[15];
                if (x87_different_ordered(element->field_C4, out0) || // +0xC4
                    x87_different_ordered(element->field_C8, out1) || // +0xC8
                    x87_different_ordered(element->field_CC, out2) || // +0xCC
                    x87_different_ordered(element->field_D0, out3)) { // +0xD0
                    element->field_C4 = out0;                       // +0xC4
                    element->field_C8 = out1;                       // +0xC8
                    element->field_CC = out2;                       // +0xCC
                    element->field_D0 = out3;                       // +0xD0
                }
                payload += 0x78;
                break;
            }
            case 7:  // 004C3ED4: ECX = element, EDX = owner->+0x08
                guest::fpu_leaf_004C6880(record_d4, element, matrix_record);
                payload += 0x20;
                break;
            default: // 0x4C3F98 holds 0: a type id mapped to 8 never occurs
                break;
            }
        }

        // 004C3F0C: accumulate the record's +0xD4..+0xE0 into the matrix
        // record. The x87 top at this point holds 1.0 (st0) and 0.0 (st1).
        matrix_record->accum_C0 += record->field_D4;                // +0xC0 +0xD4
        matrix_record->accum_C4 += record->field_D8;                // +0xC4 +0xD8
        matrix_record->accum_C8 += record->field_DC;                // +0xC8 +0xDC
        matrix_record->field_CC = 1.0f;                              // +0xCC
        ++outer;
    } while (outer < owner->count_B8);                               // +0xB8
}
}
