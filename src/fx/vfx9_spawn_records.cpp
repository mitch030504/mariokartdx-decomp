// vfx9_spawn_records.cpp - B14-fx continuation 9, group `vfx`.
// 004D0280: per-record spawn accounting over 0x60-stride records.
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D0280 vfx_instance_record_build_004D0280   [reconstructed]
// Walks owner->records_38, a 0x60-stride array of record_count_4C records.
// For every record:
//  - n = 004DC940(arg, &owner->context_64, owner->field_04) with EAX =
//    owner->field_08 and ECX = record;
//  - budget = (float)n * arg->scale_E4 + owner->accum_60 (x87:
//    fild n; fmul [arg+0xE4]; fadd [owner+0x60]);
//  - spawn = __ftol2(budget); owner->accum_60 = budget - (float)spawn
//    (fisub of the converted value, so the fractional remainder is kept);
//  - if (spawn <= 0) next record;
//  - count = spawn, clamped to owner->count_40;
//  - the record's value_40 is advanced by count inside [limit_3C, ...) with a
//    wrap loop subtracting count_40, and field_44 is advanced by count and
//    clamped to count_40.
// Two record paths: when value_40 - limit_3C + count > 0 the 004D6AF0 /
// 004D68F0 pairs run with (owner, value_40, ...) and (field_38, field_38 +
// count, ...); otherwise with (owner, count_40, count + count_40, ...) and
// (value_40, value_40 + count, ...).
// Register ABI: EAX = owner on entry, ESI = owner in the body; stack argument
// [ebp+8] = arg (the context scaled by +0xE4). ret 4.
// @lift 004D0280
// @this esi   (esi = the owner, from the incoming EAX)
// @class VfxParticleSpawner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004D0280(VfxParticleSpawner *owner,
                                        VfxSpawnContext *arg)
{
    VfxSpawnRecord *end = reinterpret_cast<VfxSpawnRecord *>(
        reinterpret_cast<uint8_t *>(owner->records_38)
        + owner->record_count_4C * 0x60);                        // +0x38 +0x4C
    if (owner->records_38 == end)
        return;

    for (VfxSpawnRecord *record = owner->records_38; record != end;
         record = reinterpret_cast<VfxSpawnRecord *>(
             reinterpret_cast<uint8_t *>(record) + 0x60)) {
        // EAX = owner->field_08, ECX = record;
        // stack: arg, &owner->context_64, owner->field_04
        int32_t n = guest::network__member_004DC940(
            owner->field_08 /* EAX */, record /* ECX */,
            arg, &owner->context_64, owner->field_04);            // +0x08 +0x64 +0x04
        float budget = static_cast<float>(n) * arg->scale_E4      // +0xE4
                     + owner->accum_60;                          // +0x60
        // __ftol2 (0x8F1A20); the exact rounding mode of the helper is not
        // established here, C truncation is the model.
        int32_t spawn = guest::KEEP_ftol2(budget);               // st0 -> int
        owner->accum_60 = budget - static_cast<float>(spawn);
        if (spawn <= 0)
            continue;

        int32_t cap = owner->count_40;                            // +0x40
        int32_t count = spawn;
        if (spawn - cap >= 0)
            count = cap;

        int32_t delta = record->value_40 - record->limit_3C + count;  // +0x40 +0x3C
        if (delta > 0) {
            // stack: &record->field_34, limit_3C, value_40, owner
            guest::vfx_instance_record_init_004D6AF0(
                owner, record->value_40, record->limit_3C, &record->field_34);
            // stack: &record->field_34, field_38 + count, field_38, owner
            guest::vfx_instance_record_init_004D6AF0(
                owner, record->field_38, record->field_38 + delta,
                &record->field_34);
            // stack: record, limit_3C, value_40
            guest::vfx_hash_table_register_004D68F0(
                record->value_40, record->limit_3C, record);
            // stack: record, field_38 + count, field_38
            guest::vfx_hash_table_register_004D68F0(
                record->field_38, record->field_38 + delta, record);
        } else {
            // stack: &record->field_34, count + count_40, count_40, owner
            guest::vfx_instance_record_init_004D6AF0(
                owner, cap, count + cap, &record->field_34);
            // stack: record, value_40 + count, value_40
            guest::vfx_hash_table_register_004D68F0(
                record->value_40, record->value_40 + count, record);
        }

        record->value_40 += count;
        while (record->limit_3C <= record->value_40)
            record->value_40 -= cap;
        record->field_44 += count;                               // +0x44
        if (record->field_44 > cap)
            record->field_44 = cap;
    }
}
// ---------------------------------------------------------------------------
// 004D03B0 vfx_instance_record_build_004D03B0   [reconstructed]
// The 004D0280 spawn accounting over the wider VfxSpawnRecordB: the same
// fractional accumulator (budget = n * arg->scale_E4 + owner->accum_60,
// spawn = __ftol2(budget), accum_60 = budget - spawn) and the same clamp of
// spawn to owner->count_40. The record is then advanced in [limit_3C, ...)
// with a wrap loop, its +0x44 counter is advanced and clamped, and the 0x34
// sub-record is updated through 004D6980 / 004D68F0 pairs.
// Register ABI: EAX = owner on entry, ESI = owner in the body; [ebp+8] = arg.
// ret 4.
// @lift 004D03B0
// @this esi   (esi = the owner, from the incoming EAX)
// @class VfxParticleSpawner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004D03B0(VfxParticleSpawner *owner,
                                        VfxSpawnContext *arg)
{
    VfxSpawnRecordB *end = reinterpret_cast<VfxSpawnRecordB *>(
        reinterpret_cast<uint8_t *>(owner->records_38)
        + owner->record_count_4C * 0x60);                        // +0x38 +0x4C
    if (reinterpret_cast<VfxSpawnRecordB *>(owner->records_38) == end)
        return;

    for (VfxSpawnRecordB *record = reinterpret_cast<VfxSpawnRecordB *>(owner->records_38);
         record != end;
         record = reinterpret_cast<VfxSpawnRecordB *>(
             reinterpret_cast<uint8_t *>(record) + 0x60)) {
        // EAX = owner->field_08, ECX = record;
        // stack: arg, &owner->context_64, owner->field_04
        int32_t n = guest::network__member_004DC940(
            owner->field_08 /* EAX */, record /* ECX */,
            arg, &owner->context_64, owner->field_04);            // +0x08 +0x64 +0x04
        float budget = static_cast<float>(n) * arg->scale_E4      // +0xE4
                     + owner->accum_60;                          // +0x60
        int32_t spawn = guest::KEEP_ftol2(budget);                // st0 -> int
        owner->accum_60 = budget - static_cast<float>(spawn);
        if (spawn <= 0)
            continue;

        int32_t cap = owner->count_40;                            // +0x40
        int32_t count = spawn;
        if (spawn - cap >= 0)
            count = cap;

        int32_t delta = record->value_40 - record->limit_3C + count;  // +0x40 +0x3C
        if (delta > 0) {
            // stack: &record->field_34, limit_3C, value_40, owner
            record->flag_5E = 1;                                 // +0x5E
            guest::vfx_instance_record_init_004D6980(
                owner, record->value_40, record->limit_3C, &record->field_34);
            // stack: &record->field_34, start_38 + delta, start_38, owner
            guest::vfx_instance_record_init_004D6980(
                owner, record->start_38, record->start_38 + delta,
                &record->field_34);
            record->field_4C = record->value_40;                 // +0x4C
            record->field_50 = record->limit_3C;                 // +0x50
            record->field_54 = record->start_38;                 // +0x54
            record->field_58 = record->start_38 + delta;         // +0x58
            // stack: record, limit_3C, value_40
            guest::vfx_hash_table_register_004D68F0(
                record->value_40, record->limit_3C, record);
            // stack: record, start_38 + delta, start_38
            guest::vfx_hash_table_register_004D68F0(
                record->start_38, record->start_38 + delta, record);
        } else {
            // stack: &record->field_34, limit_3C + value_40, value_40, owner
            guest::vfx_instance_record_init_004D6980(
                owner, record->value_40, record->limit_3C + record->value_40,
                &record->field_34);
            record->field_4C = record->value_40;                 // +0x4C
            record->field_50 = record->limit_3C + record->value_40;  // +0x50
            // stack: record, start_38 + count, start_38
            guest::vfx_hash_table_register_004D68F0(
                record->start_38, record->start_38 + count, record);
        }

        record->value_40 += count;
        while (record->limit_3C <= record->value_40)
            record->value_40 -= cap;
        record->field_44 += count;                               // +0x44
        if (record->field_44 > cap)
            record->field_44 = cap;
    }
}
}
