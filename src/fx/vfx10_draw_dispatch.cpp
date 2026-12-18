// vfx10_draw_dispatch.cpp - B14-fx continuation 10, group `vfx`.
// 004CC740 / 004CD260: the two per-record draw dispatchers of the vfx submit
// path. Both build one 12-float render matrix, walk a 0x60-stride record
// array, hand each live record to the element writer and then to the submit
// helper.
#include "mkdx/fx/vfx10.h"
namespace mkdx::fx {
namespace {

// The 0x18-byte local block both dispatchers assemble before the final submit
// call (negative ebp offsets in the lift: -0x28 .. -0x10).
struct VfxDispatchLocal {
    uint8_t visible;          // -0x28 byte flag from the pool's flag array
    uint8_t _pad_29[0x3];
    uint32_t slot;            // -0x24 render-slot value
    uint32_t count6;          // -0x20 index * 6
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

// The 12-float render matrix: 8 dwords from source+0x110 and 4 from
// source+0xC0, then the (2,1)/(2,2) state override on the last row.
void build_render_matrix(float *m, uint8_t *source, int32_t state_48C,
                         int32_t state_490, const float *alt_38,
                         const float *alt_CC)
{
    for (int i = 0; i < 8; ++i)
        m[i] = reinterpret_cast<float *>(source + 0x110)[i];
    for (int i = 0; i < 4; ++i)
        m[8 + i] = reinterpret_cast<float *>(source + 0xC0)[i];
    if (state_48C == 2) {
        if (state_490 == 1) {
            for (int i = 0; i < 4; ++i)
                m[8 + i] = alt_38[i];
        } else if (state_490 == 2) {
            for (int i = 0; i < 4; ++i)
                m[8 + i] = alt_CC[i];
        }
    }
}

} // namespace
// ---------------------------------------------------------------------------
// 004CC740 vfx_draw_dispatch_004CC740   [reconstructed]
// EAX = owner (-> EDI), [ebp+8] = record list (later reused as the running
// element index), [ebp+0xC] = index pointer. ret 8.
//
// 1. guard: list->limit_28 > 0 and list->sub_08->field_2C != 0;
// 2. build the render matrix (see build_render_matrix);
// 3. walk list->records_2C .. + 0x40*0x60; for each record with count > 0:
//    - vtable slot 0x30 of *list, ECX = list, args (self, index, count,
//      element); a zero result ends the whole function;
//    - 004D9220(&local, index, array_20, count, &array_24[element], result,
//      sub_04->field_100), ECX = &local;
//    - element += count;
// 4. read the pool visibility byte, call vtable slot 0x2C (this = list) and,
//    when it returns nonzero, slot 0x30 with (self, index, 0, 0);
// 5. 004D95D0(self /*EDX*/, array_24 /*EAX*/, array_20, sub_08, index,
//    sub_04, &local, drawOffset).
// @lift 004CC740
// @this edi   (edi = the owner, from the incoming EAX)
// @class VfxDrawDispatchOwnerA
// @branches 10
// @indirect 3
void vfx_draw_dispatch_004CC740(VfxDrawDispatchOwnerA *self,
                                VfxDrawRecordList *list, uint32_t *index)
{
    if (list->limit_28 <= 0)                                      // +0x28
        return;
    if (list->sub_08->field_2C == 0)                              // +0x08 -> +0x2C
        return;

    float matrix[12];
    build_render_matrix(matrix, reinterpret_cast<uint8_t *>(list->sub_04),
                        list->sub_08->state_48C, list->sub_08->substate_490,
                        self->matrix_38, self->matrix_CC);         // +0x38 +0xCC

    uint32_t slot = self->slot_114;                               // +0x114
    uint8_t *end = list->records_2C                             // +0x2C
                 + list->record_count_40 * 0x60;                  // +0x40
    int32_t element = 0;
    if (list->records_2C != end) {
        // The asm keeps its cursor at record + 0x34, so the count it reads at
        // [cursor+0x14] is record + 0x48 and the dword it copies is
        // record + 0x34.
        for (uint8_t *cursor = list->records_2C + 0x34; cursor - 0x34 != end;
             cursor += 0x60) {
            int32_t count = *reinterpret_cast<int32_t *>(cursor + 0x14);
            if (count <= 0)
                continue;
            uint32_t virt = reinterpret_cast<uint32_t (*)(void *, uint32_t *,
                                                          int32_t, int32_t)>(
                (list->vtable_00)[0x30 / 4])(list, index, count, element);
            if (virt == 0)
                return;

            VfxDispatchLocal local;
            local.slot = slot;
            local.count6 = *index * 6;
            local.count14 = list->count_14;                         // +0x14
            local.fieldE8 = *reinterpret_cast<uint32_t *>(cursor) + 0xE8;
            local.field100 = list->sub_04->field_100;                // +0x100
            guest::d3d10_resource__member_004D9220(
                &local, index, list->array_20, count,                  // +0x20
                reinterpret_cast<uint8_t *>(list->array_24) + element * 4,  // +0x24
                virt, list->sub_04->field_100);
            element += count;
        }
    }

    // The pool's visibility byte at [flagblock + 0x8C + 0x9C].
    VfxDispatchLocal local;
    local.visible = flag_block_byte(list->sub_04->flags_F8);
    local.slot = slot;
    local.count6 = *index * 6;
    local.count14 = list->count_14;
    if (reinterpret_cast<uint8_t (*)(void *)>(
            (list->vtable_00)[0x2C / 4])(list) != 0) {
        local.virt30 = reinterpret_cast<uint32_t (*)(void *, uint32_t *,
                                                     int32_t, void *)>(
            (list->vtable_00)[0x30 / 4])(list, index, 0, self);
    } else {
        local.virt30 = 0;
    }

    int32_t drawOffset = self->scale_118 * list->scale_74            // +0x118 +0x74
                       + list->base_70;                             // +0x70
    guest::vfx__helper_004D95D0(
        self, list->array_24, list->array_20, list->sub_08, index,
        list->sub_04, &local, drawOffset);
}
// ---------------------------------------------------------------------------
// 004CD260 vfx_draw_dispatch_004CD260   [reconstructed]
// The same dispatch over owner view B: EDI is the incoming owner, [ebp+8] is
// the element-index pointer, [ebp+0xC] the frame state (its +0x114 slot and
// +0x118 scale are read, and its +0x00 counter is the index). ret 8.
// Differences from 004CC740: no (2,1)/(2,2) matrix override; the per-record
// writer is 004D99B0 (ECX = elementPtr, EAX = &local, one extra sub_08
// argument) and the final submit helper is 004D9BB0.
// @lift 004CD260
// @this edi   (the incoming owner)
// @class VfxDrawDispatchOwnerB
// @branches 7
// @indirect 3
void vfx_draw_dispatch_004CD260(VfxDrawDispatchOwnerB *self,
                                uint32_t *elementPtr, VfxDrawFrameState *state)
{
    if (self->limit_28 <= 0)                                      // +0x28
        return;
    if (self->sub_08->field_2C == 0)                              // +0x08 -> +0x2C
        return;

    float matrix[12];
    build_render_matrix(matrix, reinterpret_cast<uint8_t *>(self->sub_04),
                        0, 0, nullptr, nullptr);

    uint32_t slot = state->slot_114;                              // +0x114
    uint8_t *end = self->records_2C                              // +0x2C
                 + self->count_40 * 0x60;                         // +0x40
    int32_t element = 0;
    if (self->records_2C != end) {
        for (uint8_t *cursor = self->records_2C + 0x34; cursor - 0x34 != end;
             cursor += 0x60) {
            int32_t count = *reinterpret_cast<int32_t *>(cursor + 0x14);
            if (count <= 0)
                continue;
            // ECX = self, args (state, elementPtr, count, element).
            uint32_t virt = reinterpret_cast<uint32_t (*)(void *, void *,
                                                          uint32_t *, int32_t,
                                                          int32_t)>(
                (self->vtable_00)[0x30 / 4])(self, state, elementPtr, count,
                                             element);
            if (virt == 0)
                return;

            VfxDispatchLocal local;
            local.slot = slot;
            local.count6 = state->index_00 * 6;
            local.count14 = self->field_14;                        // +0x14
            local.fieldE8 = *reinterpret_cast<uint32_t *>(cursor) + 0xE8;
            local.field100 = self->sub_04->field_100;              // +0x100
            // ECX = elementPtr, EAX = &local; stack (top first): array_20,
            // count, &array_24[element], state, sub_08, result, field_100.
            guest::vfx_matrix_batch_004D99B0(
                elementPtr, &local, self->array_20, count,             // +0x20
                reinterpret_cast<uint8_t *>(self->array_24) + element * 4,  // +0x24
                state, self->sub_08, virt, self->sub_04->field_100);
            element += count;
        }
    }

    VfxDispatchLocal local;
    local.visible = flag_block_byte(self->sub_04->flags_F8);
    local.slot = slot;
    local.count6 = state->index_00 * 6;
    local.count14 = self->field_14;
    if (reinterpret_cast<uint8_t (*)(void *)>(
            (self->vtable_00)[0x2C / 4])(self) != 0) {
        local.virt30 = reinterpret_cast<uint32_t (*)(void *, void *,
                                                     int32_t, void *)>(
            (self->vtable_00)[0x30 / 4])(self, state, 0, elementPtr);
    } else {
        local.virt30 = 0;
    }

    int32_t drawOffset = state->scale_118 * self->scale_74         // +0x118 +0x74
                       + self->base_70;                          // +0x70
    // EDX = state, ESI = limit_28 before the call (register arguments).
    guest::vfx__helper_004D9BB0(
        self, self->array_24, self->array_20, self->sub_08, elementPtr,
        self->sub_04, &local, drawOffset);
}
}
