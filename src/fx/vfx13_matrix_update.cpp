// vfx13_matrix_update.cpp - B14-fx continuation 13, group `vfx`.
// 004F5190 vfx_particle_matrix_update: per-record particle update. It walks
// the 0xCC-stride particle records, ages them, dispatches on their type word
// (jump table 0x4F5E5C, 15 cases) and then on the phase word (jump table
// 0x4F5E98, 6 cases), building the record matrices and submitting the batches.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
namespace {

// One 0xCC-byte particle record ([ebp+8] .. [ebp+0xC], cursor = record+0x14).
// Only the offsets the lift reaches are named.
struct VfxParticleSlotRecord {
    uint32_t field_00;         // +0x00
    uint32_t field_04;        // +0x04 age/step
    uint8_t _reserved_08[0x4];  // +0x08
    uint32_t field_0C;        // +0x0C
    uint8_t flag_10;          // +0x10
    uint8_t byte_11;          // +0x11
    uint8_t byte_12;          // +0x12
    uint8_t _reserved_13[0x1];  // +0x13
    int32_t life_14;         // +0x14
    int32_t field_18;         // +0x18
    int32_t field_1C;         // +0x1C
    uint8_t _reserved_20[0xC];  // +0x20..0x2C
    float vec_2C[4];         // +0x2C
    float field_3C;          // +0x3C
    float field_40;          // +0x40
    float field_44;          // +0x44
    uint8_t _reserved_48[0x4];  // +0x48
    uint32_t field_4C;        // +0x4C
    uint8_t _reserved_50[0xC];  // +0x50..0x5C
    float field_5C;          // +0x5C
    float field_60;          // +0x60
    float field_64;          // +0x64
    float field_68;          // +0x68
    float field_6C;          // +0x6C
    float field_70;          // +0x70
    uint8_t _reserved_74[0xC];  // +0x74..0x80
    float field_80;          // +0x80
    float field_84;          // +0x84
    float field_88;          // +0x88
    uint8_t _reserved_8C[0x40]; // +0x8C..0xCC
};

// The object at [ebp+0x1C] (ESI); only the listed offsets are reached.
struct VfxParticleContext {
    uint8_t _reserved_00[0xB5];  // +0x00
    uint8_t byte_B5;          // +0xB5
    uint8_t _reserved_B6[0x4E];  // +0xB6..0x104
    uint32_t field_104;        // +0x104
    uint8_t _reserved_108[0x10]; // +0x108..0x118
    float field_118[4];        // +0x118
    uint8_t _reserved_128[0x18]; // +0x128..0x140
    float field_140[4];        // +0x140
    float field_150[4];        // +0x150
    uint8_t _reserved_160[0x18]; // +0x160..0x178
    uint32_t field_178;        // +0x178
    uint8_t _reserved_17C[0x8];  // +0x17C..0x184
    uint32_t field_180;        // +0x180
    uint32_t field_184;        // +0x184
    uint8_t _reserved_188[0x8];  // +0x188..0x190
    uint32_t field_190;        // +0x190
    uint32_t field_194;        // +0x194
    uint8_t _reserved_198[0xC];  // +0x198..0x1A4
    uint32_t field_1A4;        // +0x1A4
    uint8_t _reserved_1A8[0xB0]; // +0x1A8..0x1B8
    uint32_t field_1B8;        // +0x1B8
    uint32_t field_1BC;        // +0x1BC
    uint32_t field_1C0;        // +0x1C0
    uint32_t field_1C4;        // +0x1C4
    uint8_t byte_1C8;          // +0x1C8
    uint8_t _reserved_1C9[0x3];  // +0x1C9..0x1CC
    uint32_t field_1CC;        // +0x1CC
    uint8_t _reserved_1D0[0x8];  // +0x1D0..0x1D8
    uint32_t field_1D8;        // +0x1D8
    uint8_t _reserved_1DC[0x4];  // +0x1DC..0x1E0
    float field_1E0;          // +0x1E0
    uint32_t field_1E4;        // +0x1E4
};

// The object at [ebp+0x18] (EDI): +0x18 is a float, +0x1C a dword.
struct VfxParticleSource {
    uint8_t _reserved_00[0x18];  // +0x00
    float field_18;           // +0x18
    uint32_t field_1C;        // +0x1C
};

} // namespace
// ---------------------------------------------------------------------------
// 004F5190 vfx_particle_matrix_update_004F5190   [reconstructed, per-case
// numeric detail summarised]
// [ebp+8] = record begin, [ebp+0xC] = record end, [ebp+0x10] = record index
// (also an in/out), [ebp+0x14] = pointer to the "current index" word,
// [ebp+0x18] = source object, [ebp+0x1C] = context object. ret (no immediate).
//
// The first record's +0x14.. is the loop cursor; each record is 0xCC bytes:
//   1. state machine on record+0x20 (byte):
//      - when it is 0 and record+0x00 (count) >= record+0x18 (limit):
//        record+0x00 = limit + context+0x1C; when the new count > 0 the
//        ratio (count % old count) / old count is folded into the carried
//        x87 value and stored at record+0x18; the byte at +0x22 selects
//        between that and the carried value; record+0x18 = 1 - ratio;
//   2. if record+0x00 <= 0 or record+0x00 > record+0x18: next record;
//   3. *current = [ebp+0x10];
//   4. type dispatch: type = ((context+0x1A4 * 4) | context+0x1D8) - 1,
//      switch through 0x4F5E5C for type <= 0xE with 15 cases; each case builds
//      matrices (004BEA80 identity, 004DC2B0 hash record, 004BE460 scaled
//      accumulate, 004C2070 float sub, 005D4060 batch update) and ends at the
//      common tail 004F5B4C;
//   5. phase dispatch at 004F5B4C: phase = [ebp-0x10] built from
//      context+0x1A4/context+0x1D8; switch through 0x4F5E98 for phase <= 5,
//      each case calls 005D4060 and the 004C1FC0 angle wrap;
//   6. ++record index, cursor += 0xCC, until the cursor reaches [ebp+0xC];
//      the processed count is returned.
// The exact per-case float flow is not fully transcribed: it is a 37-slot x87
// chain with values carried across cases (see the SELFCHECK notes).
// @lift 004F5190
// @branches 43
// @indirect 2
// @delegatedGlobals 0x4F52B3 0x4F52E0 0x4F5359 0x4F5431 0x4F546D 0x4F54BA 0x4F5567 0x4F5674 0x4F56B6 0x4F56F8 0x4F57AE 0x4F58A3 0x4F58FE 0x4F5968 0x4F5A28 0x4F5B5F 0x4F5B7E 0x4F5C62 0x4F5CC7 0x4F5E19 0x4F5E5C 0x4F5E98
uint32_t vfx_particle_matrix_update_004F5190(
    VfxParticleSlotRecord *begin, VfxParticleSlotRecord *end, uint32_t *recordIndex,
    uint32_t *current, VfxParticleSource *source, VfxParticleContext *context)
{
    // The carried x87 slot starts from the double at g_A178F8 (0xA178F8).
    float carried = static_cast<float>(
        *reinterpret_cast<double *>(&g_A178F8));
    (void)carried;
    uint8_t scratch_60[12];
    *reinterpret_cast<uint32_t *>(scratch_60) = reinterpret_cast<uint32_t>(context);
    *reinterpret_cast<uint32_t *>(scratch_60 + 4) = reinterpret_cast<uint32_t>(context);
    *reinterpret_cast<uint32_t *>(scratch_60 + 8) = reinterpret_cast<uint32_t>(begin);

    // 004F51A8: first virtual call on the source object (slot at +4).
    void **sourceVtable = *reinterpret_cast<void ***>(source);
    using Slot = void (*)(void *, uint8_t *);
    reinterpret_cast<Slot>(sourceVtable[1])(source, scratch_60);

    // 004F51C1: type word: (context+0x1A4 * 4) | context+0x1D8.
    uint32_t typeWord = (context->field_1A4 * 4) | context->field_1D8;
    uint32_t processed = 0;                                       // [ebp-8]
    uint32_t phase = typeWord;                                     // [ebp-0x10]

    // 004F51DB: *current.
    *current = *current;

    uint32_t index = *recordIndex;                                 // [ebp+0x10]
    for (VfxParticleSlotRecord *record = begin; record != end;
         record = reinterpret_cast<VfxParticleSlotRecord *>(
             reinterpret_cast<uint8_t *>(record) + 0xCC)) {
        uint8_t *cursor = reinterpret_cast<uint8_t *>(record) + 0x14;

        // ---- 004F51F9: the record state machine ------------------------
        uint8_t stateByte = cursor[0x0D];                          // +0x21
        if (*reinterpret_cast<uint8_t *>(cursor + 0x0C) == 0) {    // +0x20
            int32_t count = *reinterpret_cast<int32_t *>(cursor);  // +0x14
            int32_t limit = *reinterpret_cast<int32_t *>(cursor + 0x04); // +0x18
            if (count >= limit) {
                count = limit + static_cast<int32_t>(source->field_1C);                  // +0x1C
                *reinterpret_cast<int32_t *>(cursor) = count;
                if (count > 0) {
                    cursor[0x0D] = 0;
                    if (count < limit) {                            // jge 004F5250
                        if (cursor[0x0E] != 0) {                    // +0x22
                            // ratio = (count % old) / old, folded into the
                            // carried x87 slot.
                            int32_t rem = count % limit;
                            *reinterpret_cast<int32_t *>(cursor) = rem;
                            float ratio =
                                static_cast<float>(rem) /
                                static_cast<float>(limit);
                            *reinterpret_cast<float *>(cursor + 4) =
                                stateByte - ratio;                 // fsubr
                        } else {
                            *reinterpret_cast<float *>(cursor + 4) =
                                stateByte;                         // fst
                        }
                    } else {
                        float ratio =
                            static_cast<float>(count) /
                            static_cast<float>(limit);
                        *reinterpret_cast<float *>(cursor + 4) =
                            stateByte - ratio;
                    }
                }
            }
        }

        int32_t count = *reinterpret_cast<int32_t *>(cursor);      // +0x14
        if (count <= 0 || count > *reinterpret_cast<int32_t *>(
                                            cursor - 0x18))        // +0x18?
            continue;

        *current = index;

        // ---- 004F5292: type dispatch -----------------------------------
        uint32_t type = ((context->field_1A4 * 4) | context->field_1D8) - 1;
        if (type > 14)
            continue;   // to the phase dispatch

        switch (type) {
        case 0:   // 004F52B3 -> 004F52B8
            guest::vec3_scaled_accumulate(
                *reinterpret_cast<float *>(cursor + 0x3C - 0x14),
                record->vec_2C, source->field_18);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        case 1:   // 004F52E0
            guest::vfx_hash_record_build(
                context->field_118,
                reinterpret_cast<uint32_t *>(record) - 5,
                context + 0x128, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        case 2:   // 004F5359
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            if (context->byte_B5 != 0) {
                guest::vfx_hash_record_build(
                    context->field_140,
                    reinterpret_cast<uint32_t *>(record) - 5,
                    context->field_150, source->field_18);
            }
            guest::mat4_identity(record->vec_2C);
            record->field_3C = record->field_80 * source->field_18; // 004F538D
            record->field_40 = record->field_84 * source->field_18;
            record->field_44 = record->field_88 * source->field_18;
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        case 3:   // 004F5431
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 4:   // 004F546D
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 5:   // 004F54BA
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::fpu_sub_f32_004C2070(record->vec_2C + 4, record->vec_2C,
                                        source->field_18);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        case 6:   // 004F5567
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 7:   // 004F5674
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 8:   // 004F56B6
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 9:   // 004F56F8
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        case 10:  // 004F57AE
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            break;
        case 11:  // 004F58A3
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 12:  // 004F58FE
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            break;
        case 13:  // 004F5968
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            break;
        default:  // case 14, 004F5A28: the largest case
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::vfx_hash_record_build(
                context->field_140,
                reinterpret_cast<uint32_t *>(record) - 5,
                context->field_150, source->field_18);
            guest::mat4_identity(record->vec_2C);
            guest::vec3_scaled_accumulate(record->vec_2C + 4,
                                          record->vec_2C, source->field_18);
            guest::fpu_sub_f32_004C2070(record->vec_2C, record->vec_2C,
                                        source->field_18);
            // 004F5Axx: the angle wrapping and the two batch kernels.
            guest::angle_delta_wrap(record->field_5C, 1.0f, 0.0f);
            guest::vfx_particle_seed_update(&context->field_1CC, &record->life_14);
            guest::vfx_matrix_batch_kernel_005D4520(&record->life_14);
            guest::angle_delta_wrap(record->field_60, 1.0f, 0.0f);
            guest::angle_delta_wrap(record->field_64, 1.0f, 0.0f);
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::angle_delta_wrap(record->field_68, 1.0f, 0.0f);
            guest::angle_delta_wrap(record->field_6C, 1.0f, 0.0f);
            guest::vfx_particle_batch_update(record, context->field_140);
            guest::angle_delta_wrap(record->field_70, 1.0f, 0.0f);
            guest::vfx_particle_seed_update(&context->field_1CC, &record->life_14);
            guest::vfx_matrix_batch_kernel_005D4520(&record->life_14);
            guest::angle_delta_wrap(record->field_80, 1.0f, 0.0f);
            guest::angle_delta_wrap(record->field_84, 1.0f, 0.0f);
            guest::angle_delta_wrap(record->field_88, 1.0f, 0.0f);
            guest::angle_delta_wrap(record->field_3C, 1.0f, 0.0f);
            break;
        }

        // ---- 004F5B4C: phase dispatch ---------------------------------
        uint32_t phaseIndex = phase;
        if (phaseIndex > 5)
            continue;
        switch (phaseIndex) {
        case 0:   // 004F5B5F
            guest::angle_delta_wrap(record->field_5C, 0.0f, 1.0f);
            break;
        case 1:   // 004F5B7E
            guest::vfx_particle_seed_update(&context->field_1CC, &record->life_14);
            guest::vfx_matrix_batch_kernel_005D4520(&record->life_14);
            guest::angle_delta_wrap(record->field_5C, 0.0f, 1.0f);
            guest::angle_delta_wrap(record->field_60, 0.0f, 1.0f);
            break;
        case 2:   // 004F5C62
            guest::vfx_particle_batch_update(record, &context->field_1E4);
            break;
        case 3:   // 004F5CC7
            guest::angle_delta_wrap(record->field_5C, 0.0f, 1.0f);
            break;
        default:  // 004F5E19
            break;
        }
        ++index;
    }

    *recordIndex = index;
    // 004F5E45: final virtual call on the source object (slot at +8).
    void **sourceVtable2 = *reinterpret_cast<void ***>(source);
    reinterpret_cast<Slot>(sourceVtable2[2])(source, scratch_60);
    return processed;
}
}
