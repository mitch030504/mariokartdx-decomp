// vfx2_004D.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 004D range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D6270 parallel_array_push_0x80_004D6270   [reconstructed]
// This in EAX, one stack argument (the target object), ret 4. When +0x2C is
// set: copies 0x40 bytes from the source block (+0x04 pointer, +0x90) to a
// local buffer and then to a 0x80-byte record at
// target->+0xDC + index_1C*0x50; fills record+0x40..0x4C from the source
// block's +0xD0..+0xDC; calls target vtable slot 0x24 with
// (target, target->+0x08, record); finally stores {record, record+0x40} into
// every 0x80-byte entry between base+index_1C*0x80 and base+index_20*0x80.
// @lift 004D6270
// @this eax
// @class VfxParallelArray
// @branches 3
// @indirect 1
// @delegated 0x24 0xB4 0xD0 0xD4 0xD8 0xDC
void parallel_array_push_0x80_004D6270(VfxParallelArray *self, VfxArrayTarget *target)
{
    if (!self->flag_2C)                         // +0x2C
        return;

    uint32_t index_1C = self->index_1C;         // +0x1C
    uint32_t index_20 = self->index_20;         // +0x20
    uint32_t *src = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(self->src_04) + 0x90);  // +0x04
    uint32_t *record = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(target->array_entries_DC) +  // +0xDC
        index_1C * 0x50);

    uint32_t block[0x10];
    for (int i = 0; i < 0x10; ++i)              // rep movsd [esi] -> [ebp-0x5C]
        block[i] = src[i];
    for (int i = 0; i < 0x10; ++i)              // rep movsd [ebp-0x5C] -> [ebx]
        record[i] = block[i];

    VfxArraySrc *state = self->src_04;          // +0x04
    record[0x40 / 4] = state->field_D0;         // +0xD0
    uint32_t value_D8 = state->field_D8;        // +0xD8
    record[0x44 / 4] = state->field_D4;         // +0xD4
    record[0x48 / 4] = value_D8;
    record[0x4C / 4] = state->field_DC;         // +0xDC

    void **vtable = *reinterpret_cast<void ***>(target);
    using SlotFn = void (*)(VfxArrayTarget *, uint32_t, void *);
    reinterpret_cast<SlotFn>(vtable[0x24 / 4])(
        target, target->field_08, record);      // +0x08

    uint32_t lo = (index_1C << 7) + target->base_B4;  // +0xB4
    uint32_t hi = (index_20 << 7) + target->base_B4;
    for (uint32_t *entry = reinterpret_cast<uint32_t *>(lo);
         entry != reinterpret_cast<uint32_t *>(hi);
         entry += 0x80 / 4) {
        entry[0] = reinterpret_cast<uint32_t>(record);
        entry[1] = reinterpret_cast<uint32_t>(record + 0x40 / 4);
    }
}
// ---------------------------------------------------------------------------
// 004D6330 parallel_array_push_0x80_004D6330   [reconstructed]
// Sibling of 004D6270 gated on +0x2D: same record arithmetic, but the record
// pushed into the array has its two pointers at +0x08/+0x0C instead of
// +0x00/+0x04.
// @lift 004D6330
// @this eax
// @class VfxParallelArray
// @branches 3
// @indirect 1
// @delegated 0x8 0xC 0x24 0xB4 0xD0 0xD4 0xD8 0xDC
void parallel_array_push_0x80_004D6330(VfxParallelArray *self, VfxArrayTarget *target)
{
    if (!self->flag_2D)                        // +0x2D
        return;

    uint32_t index_1C = self->index_1C;         // +0x1C
    uint32_t index_20 = self->index_20;         // +0x20
    uint32_t *src = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(self->src_04) + 0x90);  // +0x04
    uint32_t *record = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(target->array_entries_DC) +  // +0xDC
        index_1C * 0x50);

    uint32_t block[0x10];
    for (int i = 0; i < 0x10; ++i)              // rep movsd [esi] -> [ebp-0x5C]
        block[i] = src[i];
    for (int i = 0; i < 0x10; ++i)              // rep movsd [ebp-0x5C] -> [ebx]
        record[i] = block[i];

    VfxArraySrc *state = self->src_04;          // +0x04
    record[0x40 / 4] = state->field_D0;         // +0xD0
    uint32_t value_D8 = state->field_D8;        // +0xD8
    record[0x44 / 4] = state->field_D4;         // +0xD4
    record[0x48 / 4] = value_D8;
    record[0x4C / 4] = state->field_DC;         // +0xDC

    void **vtable = *reinterpret_cast<void ***>(target);
    using SlotFn = void (*)(VfxArrayTarget *, uint32_t, void *);
    reinterpret_cast<SlotFn>(vtable[0x24 / 4])(
        target, target->field_08, record);      // +0x08

    uint32_t lo = (index_1C << 7) + target->base_B4;  // +0xB4
    uint32_t hi = (index_20 << 7) + target->base_B4;
    for (uint32_t *entry = reinterpret_cast<uint32_t *>(lo);
         entry != reinterpret_cast<uint32_t *>(hi);
         entry += 0x80 / 4) {
        entry[2] = reinterpret_cast<uint32_t>(record);
        entry[3] = reinterpret_cast<uint32_t>(record + 0x40 / 4);
    }
}
}
