// vfx13_draw_submit.cpp - B14-fx continuation 13, group `vfx`.
// 004CF510 vfx_draw_submit: the per-frame draw submit dispatch over the
// VfxDrawRecordList. It is the sibling of 004CC740/004CD260 (cont-vfx10):
// same render-matrix build, same 0x60-stride record walk, but the per-record
// writer is 004DA960 and the final submit helper 004DACA0.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/vfx10.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The 0x18-byte local block assembled before the final submit call (negative
// ebp offsets in the lift: -0x28 .. -0x10). Same layout as the one in
// cont-vfx10's vfx10_draw_dispatch.cpp.
struct VfxDispatchLocal {
    uint8_t visible;          // -0x28 byte flag from the pool's flag array
    uint8_t _pad_29[0x3];
    uint32_t slot;            // -0x24 render-slot value
    uint32_t count6;          // -0x20 index value
    uint32_t count14;         // -0x1C record-list +0x14
    uint32_t virt30;          // -0x18 result of vtable slot 0x30 (or 0)
    uint8_t field100;         // -0x14 sub_04->+0x100
    uint8_t _pad_15[0x3];
    uint32_t fieldE8;         // -0x10 record cursor dword + 0xE8
};

// The visibility byte of a flag block: flags[offset_8C + offset_9C].
inline uint8_t flag_block_byte(VfxFlagBlock *block)
{
    uint8_t *flags = reinterpret_cast<uint8_t *>(block);
    return flags[block->offset_8C + block->offset_9C];
}

} // namespace
// ---------------------------------------------------------------------------
// 004CF510 vfx_draw_submit_004CF510   [reconstructed]
// EBX = list ([ebp+8]), ESI = index pointer ([ebp+0xC]), EDI = owner
// ([ebp+0x10], a VfxDrawDispatchOwnerA-shaped object). ret 0xC. The incoming
// [ebp+8] slot is reused as the running element counter, so it is a local in
// the source.
//
// 1. guard: list->limit_28 > 0 and list->sub_08->field_2C != 0;
// 2. build the render matrix from sub_04 (+0x110 x8 dwords, +0xC0 x4) with the
//    (state 2, sub 1) -> owner+0x38 and (state 2, sub 2) -> owner+0xCC
//    overrides, where state/sub are sub_08->+0x30C/+0x310;
// 3. walk list->records_2C .. +0x40*0x60; for each 0x60-stride record with
//    count (+0x14 of cursor+0x14) > 0:
//    - vtable slot 0x30 of *list, ECX = list, stack (owner, index, count,
//      element); a zero result ends the function;
//    - 004DA960(ECX = &local{count}, EAX = sub_08, stack: array_20, count,
//      &array_24[element], owner, sub_04->field_100);
//    - element += count;
// 4. fill the local block (visible byte, owner slot, *index, list +0x14),
//    call slot 0x2C (this = list) and, on a non-zero byte, slot 0x30 with
//    (owner, index, 0, 0) storing the result;
// 5. 004DACA0(ESI = &local, stack: array_20, limit_28, owner, sub_08, index,
//    sub_04, drawOffset) with drawOffset = owner+0x118 * list+0x74 + +0x70.
// @lift 004CF510
// @this ebx   (ebx = [ebp+8], the record list; there is no incoming ecx)
// @class VfxDrawRecordList
// @branches 10
// @indirect 3
void vfx_draw_submit_004CF510(VfxDrawRecordList *list, uint32_t *index,
                             VfxDrawDispatchOwnerA *owner)
{
    if (list->limit_28 <= 0)                                      // +0x28
        return;
    if (list->sub_08->field_2C == 0)                              // +0x08 -> +0x2C
        return;

    // 004CF53A: render matrix, 8 dwords from sub_04+0x110 and 4 from +0xC0.
    // It is built and never read again in this body (the lift has no reader of
    // [ebp-0x5C..-0x30]); kept because the original stores it.
    [[maybe_unused]] float matrix[12];
    uint8_t *source = reinterpret_cast<uint8_t *>(list->sub_04);
    for (int i = 0; i < 8; ++i)
        matrix[i] = reinterpret_cast<float *>(source + 0x110)[i];  // +0x110
    for (int i = 0; i < 4; ++i)
        matrix[8 + i] = reinterpret_cast<float *>(source + 0xC0)[i]; // +0xC0

    // 004CF5BB: the override only applies when +0x30C == 2; +0x310 selects
    // the 0x38 or the 0xCC alternate row.
    if (list->sub_08->state_48C == 2) {                            // +0x30C
        uint32_t sub = static_cast<uint32_t>(list->sub_08->substate_490);
        if (--sub == 0) {                                         // +0x310 == 1
            for (int i = 0; i < 4; ++i)
                matrix[8 + i] = owner->matrix_38[i];              // +0x38
        } else if (--sub == 0) {                                  // +0x310 == 2
            for (int i = 0; i < 4; ++i)
                matrix[8 + i] = owner->matrix_CC[i];              // +0xCC
        }
    }

    uint32_t slot = owner->slot_114;                              // +0x114
    uint8_t *end = list->records_2C                              // +0x2C
                 + list->record_count_40 * 0x60;                  // +0x40
    int32_t element = 0;
    if (list->records_2C != end) {
        // The cursor stays at record + 0x34: [cursor+0x14] is record +0x48
        // and [cursor] is record + 0x34.
        for (uint8_t *cursor = list->records_2C + 0x34; cursor - 0x34 != end;
             cursor += 0x60) {
            int32_t count = *reinterpret_cast<int32_t *>(cursor + 0x14);
            if (count <= 0)
                continue;
            uint32_t virt = reinterpret_cast<uint32_t (*)(void *, void *,
                                                          uint32_t *,
                                                          int32_t, int32_t)>(
                (list->vtable_00)[0x30 / 4])(list, owner, index, count,
                                            element);
            if (virt == 0)
                return;

            uint32_t local_count = static_cast<uint32_t>(count);
            // ECX = &local_count, EAX = sub_08; stack: array_20, count,
            // &array_24[element], owner, sub_04->field_100.
            guest::vfx_particle_system_update_004DA960(
                &local_count, list->array_20, count,             // +0x20
                reinterpret_cast<uint8_t *>(list->array_24) + element * 4, // +0x24
                owner, list->sub_04->field_100);                 // +0x100
            element += count;
        }
    }

    // 004CF699: local block for the final submit.
    VfxDispatchLocal local;
    local.visible = flag_block_byte(list->sub_04->flags_F8);
    local.slot = slot;
    local.count6 = *index;
    local.count14 = static_cast<uint32_t>(list->count_14);         // +0x14
    if (reinterpret_cast<uint8_t (*)(void *)>(
            (list->vtable_00)[0x2C / 4])(list) != 0) {
        local.virt30 = reinterpret_cast<uint32_t (*)(void *, void *,
                                                     uint32_t *, int32_t,
                                                     int32_t)>(
            (list->vtable_00)[0x30 / 4])(list, owner, index, 0, 0);
    } else {
        local.virt30 = 0;
    }

    local.field100 = list->sub_04->field_100;                      // +0x100
    local.fieldE8 =
        *reinterpret_cast<uint32_t *>(list->records_2C + 0x34) + 0xE8;

    int32_t drawOffset = owner->scale_118 * list->scale_74          // +0x118 +0x74
                       + list->base_70;                            // +0x70
    // ESI = &local; stack: array_20, limit_28, owner, sub_08, index, sub_04,
    // drawOffset.
    guest::vfx__helper_004DACA0(list->array_20, list->limit_28, owner,
                               list->sub_08, index, list->sub_04,
                               drawOffset, &local);
}
}
