// vfx9_particle_list.cpp - B14-fx continuation 9, group `vfx`.
// 004CEE70: the 0x30-stride particle-record flush through 004F5F70.
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CEE70 vfx__helper_004CEE70   [reconstructed]
// Walks owner->record_begin_C0, a 0x30-stride array of record_count_D4
// entries. For every record:
//  - an inactive particle (byte +0xE4 == 0) contributes a zero element count;
//  - a record whose key_14 equals owner->key_C8 calls the particle-position
//    updater 004F5F70 at the 0x80-stride entries 0x0C and 0x10 (both offset
//    by particle_base_B4), then again at 0x10 and 0x08; the first result is
//    added to the second;
//  - any other record calls it once at (0x08 + 0x14) and 0x08.
// The result is accumulated into live_BC and counted into nonzero_D8.
// The slot pointer of every call is seeded with &owner->array_B8[live_BC]
// (plus the first result for the second call); the updater may write through
// it, and the first call's slot is then overwritten with its own result.
// Stack ABI (ret 8): [ebp+8] = owner, [ebp+0xC] = batch object (ESI of the
// updater). The updater also takes owner->context_08 in EAX.
// @lift 004CEE70
// @this ebx   (ebx = the owner, the incoming stack argument)
// @class VfxParticleListOwner
// @branches 7
// @indirect 0
void vfx_particle_list_flush_004CEE70(VfxParticleListOwner *owner,
                                      VfxParticleBatch *batch)
{
    uint8_t *end = owner->record_begin_C0 + owner->record_count_D4 * 0x30;  // +0xC0 +0xD4
    owner->live_BC = 0;                                          // +0xBC
    owner->nonzero_D8 = 0;                                       // +0xD8

    for (uint8_t *cur = owner->record_begin_C0; cur != end; cur += 0x30) {
        VfxParticleListRecord *record =
            reinterpret_cast<VfxParticleListRecord *>(cur);
        VfxParticleE4 *particle =
            static_cast<VfxParticleE4 *>(record->particle_04);   // +0x04
        if (particle->active_E4 == 0) {                          // +0xE4
            record->elements_18 = 0;                             // +0x18
            continue;
        }
        if (record->key_14 == owner->key_C8) {                   // +0x14, +0xC8
            uintptr_t slot1 = reinterpret_cast<uintptr_t>(
                &owner->array_B8[owner->live_BC]);              // +0xB8
            uint32_t ret1 = 0, ret2 = 0;
            if (owner->particle_base_B4 != 0) {                  // +0xB4
                ret1 = guest::vfx_particle_position_update_004F5F70(
                    record->field_0C * 0x80 + owner->particle_base_B4,  // +0x0C
                    record->field_10 * 0x80 + owner->particle_base_B4,  // +0x10
                    &slot1, batch, owner->context_08);
                slot1 = ret1;   // the original stores EAX over the slot
                uintptr_t slot2 = reinterpret_cast<uintptr_t>(
                    &owner->array_B8[owner->live_BC + ret1]);
                ret2 = guest::vfx_particle_position_update_004F5F70(
                    record->field_10 * 0x80 + owner->particle_base_B4,
                    record->field_08 * 0x80 + owner->particle_base_B4,  // +0x08
                    &slot2, batch, owner->context_08);
            }
            record->elements_18 = ret2 + ret1;
        } else {
            if (owner->particle_base_B4 != 0) {
                uintptr_t slot = reinterpret_cast<uintptr_t>(
                    &owner->array_B8[owner->live_BC]);
                record->elements_18 = guest::vfx_particle_position_update_004F5F70(
                    (record->field_08 + record->key_14) * 0x80
                        + owner->particle_base_B4,
                    record->field_08 * 0x80 + owner->particle_base_B4,
                    &slot, batch, owner->context_08);
            } else {
                record->elements_18 = 0;
            }
        }
        owner->live_BC += record->elements_18;
        owner->nonzero_D8 += (record->elements_18 != 0) ? 1 : 0;
    }
}
}
