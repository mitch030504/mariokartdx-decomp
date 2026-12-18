// vfx13_font_helper_b.cpp - B14-fx continuation 13, group `vfx`.
// 004C38A0 vfx_billboard_compose: sibling of 004C3C50. Same outer/inner walk
// over the font records, but the inner builders also receive the incoming
// float argument, which the case bodies pop from the x87 stack.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The type-id -> case-index byte table is at 0x4C3C2D, the 8-entry jump table
// at 0x4C3C0C (case 0 -> 0x4C3B81, 1 -> 0x4C396C, 2 -> 0x4C398D, 3 -> 0x4C39B6,
// 4 -> 0x4C39DC, 5 -> 0x4C3A01, 6 -> 0x4C3A1E, 7 -> 0x4C3B5C).
constexpr uintptr_t kTypeCaseTable = 0x4C3C2D;

// x87 fucompp + fnstsw ax + test ah,0x44: the branch is taken when (C3|C2)
// is zero, i.e. when the values are different and ordered (neither is NaN).
inline bool x87_different_ordered(float a, float b)
{
    return !(a == b) && !(a != a) && !(b != b);
}

} // namespace
// ---------------------------------------------------------------------------
// 004C38A0 vfx_billboard_compose_004C38A0   [reconstructed]
// [ebp+8] = owner, [ebp+0xC] = float argument handed to the builders; ret 8.
//
// The structure is the one of 004C3C50 (see Font__helper_004C3C50): the inner
// limit is min(0x40, [sub+0x10]), the outer loop runs [owner+0xB8] times, the
// 0x164-stride matrix record and 0xE4-stride record are selected by
// owner->indices_C8[i], and after each outer iteration the record's
// +0xD4..+0xE0 are accumulated into the matrix record.
//
// The incoming float is pushed on the x87 stack; every case body pops it and
// passes it as the last argument of its builder, and the loop tail reloads it
// (`fld [ebp+0xC]`) for the next element.
// @lift 004C38A0
// @this ecx   (the owner at entry; inside a case body ecx is the element)
// @class VfxFontOwner
// @branches 18
// @indirect 0
// @delegatedGlobals 0x4C396C 0x4C398D 0x4C39B6 0x4C39DC 0x4C3A01 0x4C3A1E 0x4C3B5C 0x4C3B81 0x4C3C0C 0x4C3C2D
void vfx_billboard_compose_004C38A0(VfxFontOwner *owner, float argC)
{
    VfxFontSub *sub = reinterpret_cast<VfxFontSub *>(owner->sub_04); // +0x04
    if (owner->count_14 == 0)                                       // +0x14
        return;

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
        record->field_D4 = 0.0f;                                    // +0xD4
        record->field_D8 = 0.0f;                                    // +0xD8
        record->field_DC = 0.0f;                                    // +0xDC
        record->field_E0 = 1.0f;                                    // +0xE0

        // Cases 2, 3, 4 and 7 also receive owner->field_08 in EAX.
        uint8_t *record_d4 = reinterpret_cast<uint8_t *>(record) + 0xD4;
        uint8_t *payload = owner->payload_D0 + index * owner->count_14;
        for (int32_t inner = 0; inner < limit; ++inner) {
            VfxFontElement *element =
                reinterpret_cast<VfxFontElement *>(sub->array_14[inner]); // +0x14
            uint8_t case_index =
                reinterpret_cast<const uint8_t *>(kTypeCaseTable)[
                    element->type_00];                            // +0x00
            switch (case_index) {
            case 0:  // 004C3B81: the float is discarded
                break;
            case 1:  // 004C396C: ECX = EAX = element, args (record+0xD4, payload)
                guest::vfx_billboard_quad_copy(record_d4, payload);
                payload += 0x18;
                break;
            case 2:  // 004C398D: ECX = matrix record, EAX = owner->+0x08
                guest::vfx_billboard_helper_004C54F0(
                    record_d4, element, argC, element);
                payload += 0x58;
                break;
            case 3:  // 004C39B6: ECX = matrix record, EAX = owner->+0x08
                guest::vfx_particle_billboard_update_h(
                    record_d4, payload, element, argC, element);
                payload += 0x4C;
                break;
            case 4:  // 004C39DC: EDX = owner->+0x08
                guest::vfx_billboard_quad_from_view(record_d4, element,
                                                   matrix_record);
                payload += 0x38;
                break;
            case 5:  // 004C3A01: ECX = element
                guest::vfx_billboard_helper_004C5B90(record_d4, payload,
                                                    matrix_record, argC);
                payload += 0x14;
                break;
            case 6: { // 004C3A1E: ECX = ESI = element, EDI = matrix record
                guest::vfx_billboard_from_camera_004C67B0(record_d4, payload,
                                                         element);
                float *m = matrix_record->matrix_00;                // +0x00
                float v0 = record->field_64 + record->field_D4;      // +0x64 +0xD4
                float v1 = record->field_68 + record->field_D8;      // +0x68 +0xD8
                float v2 = record->field_6C + record->field_DC;      // +0x6C +0xDC
                // Row-vector times matrix, in the x87 evaluation order.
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
            case 7:  // 004C3B5C: ECX = element, EDX = owner->+0x08
                guest::fpu_leaf_004C6880(record_d4, element, matrix_record);
                payload += 0x20;
                break;
            default: // 0x4C3C2C holds 0: a type id mapped to 8 never occurs
                break;
            }
        }

        // 004C3B9D: accumulate the record's +0xD4..+0xE0; the x87 top holds
        // 1.0 and the next slot 0.0.
        matrix_record->accum_C0 += record->field_D4;                // +0xC0 +0xD4
        matrix_record->accum_C4 += record->field_D8;                // +0xC4 +0xD8
        matrix_record->accum_C8 += record->field_DC;                // +0xC8 +0xDC
        matrix_record->field_CC = 1.0f;                              // +0xCC
        ++outer;
    } while (outer < owner->count_B8);                               // +0xB8
}
}
