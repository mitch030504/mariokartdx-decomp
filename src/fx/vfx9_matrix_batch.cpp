// vfx9_matrix_batch.cpp - B14-fx continuation 9, group `vfx`.
// 004CE210: the record walk that drives the particle-matrix updater.
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CE210 vfx_matrix_batch_004CE210   [reconstructed]
// Walks owner->records_28, a 0x60-stride array of record_count_3C entries.
// For every record it resets the running counters (live_24, nonzero_40), then:
//  - an inactive particle (byte +0xE4 == 0) contributes a zero element count;
//  - a record whose key_44 equals owner->key_30 calls the particle-matrix
//    updater 004F5190 twice (second call's result plus first call's result);
//  - any other record calls it once.
// The updater's result is summed into live_24 and counted into nonzero_40 when
// it is nonzero.
// Stack ABI (ret 4): [ebp+8] = arg, forwarded to every updater call.
// Every updater call has the same six stack arguments, in callee order:
//   (byte_offset_a, byte_offset_b, raw_index, &slot, arg, owner->context_08)
// where byte_offset_x = index_x * 0xCC + owner->base_1C. The `slot` pointed to
// is initialised to &owner->array_20[live_24] (first and third call) or
// &owner->array_20[live_24 + first result] (second call); after the first call
// the original overwrites the slot with EAX (the result), modelled below.
// @lift 004CE210
// @this esi   (esi = the owner, a register argument)
// @class VfxMatrixBatchOwner
// @branches 7
// @indirect 0
void vfx_matrix_batch_004CE210(VfxMatrixBatchOwner *owner, void *arg)
{
    VfxMatrixDrawRecord *end = reinterpret_cast<VfxMatrixDrawRecord *>(
        owner->records_28 + owner->record_count_3C * 0x60);      // +0x28 +0x3C
    owner->live_24 = 0;                                          // +0x24
    owner->nonzero_40 = 0;                                       // +0x40

    for (VfxMatrixDrawRecord *record =
             reinterpret_cast<VfxMatrixDrawRecord *>(owner->records_28);
         record != end;
         record = reinterpret_cast<VfxMatrixDrawRecord *>(
             reinterpret_cast<uint8_t *>(record) + 0x60)) {
        VfxParticleE4 *particle =
            static_cast<VfxParticleE4 *>(record->particle_34);   // +0x34
        if (particle->active_E4 == 0) {                          // +0xE4
            record->elements_48 = 0;                             // +0x48
        } else if (record->key_44 == owner->key_30) {            // +0x44, +0x30
            uintptr_t slot1 = reinterpret_cast<uintptr_t>(
                &owner->array_20[owner->live_24]);              // +0x20
            uintptr_t slot2 = 0;
            uint32_t ret1 = 0, ret2 = 0;
            if (owner->base_1C != 0) {                           // +0x1C
                ret1 = guest::vfx_particle_matrix_update_004F5190(
                    record->index_40 * 0xCC + owner->base_1C,   // +0x40
                    record->index_3C * 0xCC + owner->base_1C,   // +0x3C
                    record->index_40, &slot1, arg, owner->context_08);
                slot1 = ret1;   // the original stores EAX over the slot
                slot2 = reinterpret_cast<uintptr_t>(
                    &owner->array_20[owner->live_24 + ret1]);
                ret2 = guest::vfx_particle_matrix_update_004F5190(
                    record->index_38 * 0xCC + owner->base_1C,   // +0x38
                    record->index_40 * 0xCC + owner->base_1C,
                    record->index_38, &slot2, arg, owner->context_08);
            }
            record->elements_48 = ret2 + ret1;
        } else {
            uintptr_t slot = 0;
            if (owner->base_1C != 0) {
                slot = reinterpret_cast<uintptr_t>(
                    &owner->array_20[owner->live_24]);
                record->elements_48 = guest::vfx_particle_matrix_update_004F5190(
                    record->index_38 * 0xCC + owner->base_1C,
                    record->index_40 * 0xCC + owner->base_1C,
                    record->index_38, &slot, arg, owner->context_08);
            } else {
                record->elements_48 = 0;
            }
        }
        owner->live_24 += record->elements_48;
        owner->nonzero_40 += (record->elements_48 != 0) ? 1 : 0;
    }
}
}
