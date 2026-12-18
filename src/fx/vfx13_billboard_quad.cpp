// vfx13_billboard_quad.cpp - B14-fx continuation 13, group `vfx`.
// 004CC3A0 vfx_billboard_quad_from_screen: third instantiation of the font
// walk (siblings 004C3C50, 004C38A0), over 0xF8-stride records and with the
// billboard-quad builders of the 004D8xxx/004D9xxx family.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The type-id -> case-index byte table is at 0x4CC71D, the 8-entry jump table
// at 0x4CC6FC (case 0 -> 0x4CC674 discard, 1 -> 0x4CC46D, 2 -> 0x4CC48B,
// 3 -> 0x4CC4B1, 4 -> 0x4CC4D4, 5 -> 0x4CC4F8, 6 -> 0x4CC514, 7 -> 0x4CC652).
constexpr uintptr_t kTypeCaseTable = 0x4CC71D;

// x87 fucompp + fnstsw ax + test ah,0x44: taken when (C3|C2) is zero, i.e. when
// the values are different and ordered (neither is NaN).
inline bool x87_different_ordered(float a, float b)
{
    return !(a == b) && !(a != a) && !(b != b);
}

} // namespace
// ---------------------------------------------------------------------------
// 004CC3A0 vfx_billboard_quad_from_screen_004CC3A0   [reconstructed]
// [ebp+8] = owner, [ebp+0xC] = float argument popped by the builders; ret 8.
// Same skeleton as Font__helper_004C3C50: the inner limit is
// min(0x40, [sub+0x10]), the outer loop runs owner->count_B8 times, and after
// each outer iteration the record's four floats are accumulated into the
// matrix record.
//
// Differences from the two siblings: the 0xF8-stride record is selected by
// index and is shared by the matrix (at owner->C0 + index*0xF8) and the data
// (at owner->C4 + index*0xF8); the payload cursor is
// owner->payload_D0 + index*count_14; the four floats live at +0xE8..+0xF4,
// the matrix record's accumulators at +0xC0..+0xCC, and the transform reads
// record+0x78..0x80 and writes record+0xD8..0xE4.
// @lift 004CC3A0
// @this esi   (esi = [ebp+8], the owner; no incoming ecx)
// @class VfxFontOwner
// @branches 18
// @indirect 0
// @delegatedGlobals 0x4CC46D 0x4CC48B 0x4CC4B1 0x4CC4D4 0x4CC4F8 0x4CC514 0x4CC652 0x4CC674 0x4CC6FC 0x4CC71D
void vfx_billboard_quad_from_screen_004CC3A0(VfxFontOwner *owner, float argC)
{
    VfxFontSub *sub = reinterpret_cast<VfxFontSub *>(owner->sub_04); // +0x04
    if (owner->count_14 == 0)                                       // +0x14
        return;

    int32_t limit = 0x40;
    int32_t subLimit = sub->limit_10;                               // +0x10
    if (subLimit - 0x40 < 0)
        limit = subLimit;

    int32_t outer = 0;
    if (owner->count_B8 > 0) {                                      // +0xB8
        do {
            uint32_t index = owner->indices_C8[outer];              // +0xC8
            uint32_t scale = index * 0xF8;
            VfxComposeRecord *record = reinterpret_cast<VfxComposeRecord *>(
                owner->records_C4 + scale);                          // +0xC4
            VfxComposeMatrixRecord *matrix_record =
                reinterpret_cast<VfxComposeMatrixRecord *>(
                    reinterpret_cast<uint8_t *>(owner->matrices_C0) + scale); // +0xC0
            // EAX carries owner->field_08 into cases 2, 3, 4 and 7, and the
            // record's +0xF4 is reached through esi as +0x0C (the owner slot
            // owner->field_0C).
            uint8_t *record_e8 = reinterpret_cast<uint8_t *>(record) + 0xE8;
            uint8_t *payload = owner->payload_D0 + index * owner->count_14;

            record->field_E8 = 0.0f;                                // +0xE8
            record->field_EC = 0.0f;                                // +0xEC
            record->field_F0 = 0.0f;                                // +0xF0
            record->field_F4 = 1.0f;                                // +0xF4

            for (int32_t inner = 0; inner < limit; ++inner) {
                VfxComposeElement *element =
                    reinterpret_cast<VfxComposeElement *>(
                        sub->array_14[inner]);                     // +0x14
                uint8_t case_index =
                    reinterpret_cast<const uint8_t *>(kTypeCaseTable)[
                        element->type_00];
                switch (case_index) {
                case 0:  // 004CC674: the float is discarded
                    break;
                case 1:  // 004CC46D: ECX = EAX = element
                    guest::vfx_billboard_quad_copy(record_e8, payload);
                    payload += 0x18;
                    break;
                case 2:  // 004CC48B: ECX = matrix record, EAX = owner->+0x08
                    guest::vfx_billboard_helper_004D7BB0(
                        record_e8, element, argC, record);
                    payload += 0x58;
                    break;
                case 3:  // 004CC4B1: ECX = matrix record, EAX = owner->+0x08
                    guest::vfx_particle_billboard_update_d(
                        record_e8, payload, element, argC, record);
                    payload += 0x4C;
                    break;
                case 4:  // 004CC4D4: EAX = matrix record, EDX = owner->+0x08
                    guest::vfx_billboard_quad_from_camera(record_e8, element,
                                                         matrix_record);
                    payload += 0x38;
                    break;
                case 5:  // 004CC4F8: ECX = element, EAX = record base
                    guest::vfx_billboard_helper_004D8280(record_e8, payload,
                                                       matrix_record, argC);
                    payload += 0x14;
                    break;
                case 6: { // 004CC514: ESI = matrix record, EDI = record
                    guest::vfx_billboard_from_camera_004D9140(record_e8,
                                                             payload, element);
                    float *m = matrix_record->matrix_00;            // +0x00
                    float v0 = record->field_78 + record->field_E8;  // +0x78 +0xE8
                    float v1 = record->field_7C + record->field_EC;  // +0x7C +0xEC
                    float v2 = record->field_80 + record->field_F0;  // +0x80 +0xF0
                    // Row-vector times matrix, in the x87 evaluation order.
                    float out0 = ((m[0] * v0 + m[4] * v1) + m[8] * v2) + m[12];
                    float out1 = ((m[1] * v0 + m[5] * v1) + m[9] * v2) + m[13];
                    float out2 = ((m[2] * v0 + m[6] * v1) + m[10] * v2) + m[14];
                    float out3 = ((m[3] * v0 + m[7] * v1) + m[11] * v2) + m[15];
                    if (x87_different_ordered(record->field_D8, out0) || // +0xD8
                        x87_different_ordered(record->field_DC, out1) || // +0xDC
                        x87_different_ordered(record->field_E0, out2) || // +0xE0
                        x87_different_ordered(record->field_E4, out3)) { // +0xE4
                        record->field_D8 = out0;                    // +0xD8
                        record->field_DC = out1;                    // +0xDC
                        record->field_E0 = out2;                    // +0xE0
                        record->field_E4 = out3;                    // +0xE4
                    }
                    payload += 0x78;
                    break;
                }
                case 7:  // 004CC652: ECX = record base, EDX = owner->+0x08
                    guest::vfx_billboard_helper_004D83A0(record_e8, element);
                    payload += 0x20;
                    break;
                default: // 0x4CC71C holds 0: a type id mapped to 8 never occurs
                    break;
                }
            }

            // 004CC68D: accumulate the record's +0xE8..+0xF4; the x87 top
            // holds 1.0 and the next slot 0.0.
            matrix_record->accum_C0 += record->field_E8;            // +0xC0 +0xE8
            matrix_record->accum_C4 += record->field_EC;            // +0xC4 +0xEC
            matrix_record->accum_C8 += record->field_F0;            // +0xC8 +0xF0
            matrix_record->field_CC = 1.0f;                          // +0xCC
            ++outer;
        } while (outer < owner->count_B8);                           // +0xB8
    }
}
}
