// vfx4_005E.cpp - B14-fx continuation 4, group `vfx`.
// clVfxManager / particle-pool functions reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx4.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E4810 clVfxManager::draw_all   [reconstructed]
// ECX = clVfxPool at entry, also [ebp+8] (cdecl, no ret N: the prologue is
// SEH-free but aligns ESP to 8). Walks clVfxPool::emitter_list (+0x3C0):
//  - for every emitter, tests bitset bit 2 of its type descriptor
//    (instance->[0] -> +0x48 array, +0x4C dword count): draw is always called,
//    and update only when the draw pass left the bit set (draw cleared it);
//  - then, when the selected render-batch entry has count*stride > 0, calls
//    the batch object's vtable slot +0x28 with (object, 4, 0, &handle) and
//    records the handle/size in the batch (+0x1E4/+0x1E8/+0x1EC);
//  - finally walks the same list again and submits every emitter whose bit 2
//    is clear, then calls vtable slot +0x2C of the batch object.
// The 2 in the div is the bit index; the bitset chooses slot 2/count, bit
// 2%count.
// @lift 005E4810
// @this ecx
// @class clVfxPool
// @branches 9
// @indirect 2
// @delegated 0x28 0x2C (vtable slots read through ECX after it is reloaded
// with the batch object's vtable)
void clVfxManager__draw_all(clVfxPool *pool)
{
    const uint32_t bit_index = 2;

    auto *batch = reinterpret_cast<VfxRenderBatch *>(
        static_cast<uintptr_t>(g_EC2B5C));  // 0xEC2B5C
    VfxRenderBatchEntry *entry = &batch->entries[batch->index];

    VfxEmitterNode *sentinel = static_cast<VfxEmitterNode *>(pool->emitter_list);  // +0x3C0
    for (VfxEmitterNode *node = sentinel->next; node != sentinel; node = node->next) {
        auto *instance = reinterpret_cast<uintptr_t *>(node->instance_08);  // +0x08
        auto *type = reinterpret_cast<VfxInstanceType *>(*instance);

        uint32_t slot = bit_index / type->bit_count_4C;      // +0x4C
        uint32_t mask = 1u << (bit_index % type->bit_count_4C);
        bool was_set = (type->bits_48[slot] & mask) != 0;     // +0x48

        guest::clVfx__draw(instance);  // slot/mask in EDX/ECX, instance pushed

        // the draw pass may consume the bit; update only when it was set
        // before the draw and is clear after it.
        if (was_set && (type->bits_48[slot] & mask) == 0)
            guest::clVfx__update(instance, 0.0f);
    }

    int32_t batch_bytes = static_cast<int32_t>(entry->count_0C * entry->stride_08);
    if (batch_bytes > 0) {
        uint32_t *object = entry->object_04;
        auto **vtable = reinterpret_cast<void **>(*object);
        using Slot28 = void (*)(void *, uint32_t, uint32_t, void *);
        uint32_t handle = 0;
        reinterpret_cast<Slot28>(vtable[0x28 / 4])(object, 4, 0, &handle);
        batch->field_1E4 = handle;                       // +0x1E4
        batch->field_1E8 = static_cast<uint32_t>(batch_bytes);  // +0x1E8
        batch->field_1EC = 0;                             // +0x1EC
    }

    for (VfxEmitterNode *node = sentinel->next; node != sentinel; node = node->next) {
        auto *instance = reinterpret_cast<uintptr_t *>(node->instance_08);
        auto *type = reinterpret_cast<VfxInstanceType *>(*instance);
        uint32_t slot = bit_index / type->bit_count_4C;
        uint32_t mask = 1u << (bit_index % type->bit_count_4C);
        if ((type->bits_48[slot] & mask) == 0)
            guest::clVfx__submit(instance);
    }

    if (batch_bytes > 0) {
        uint32_t *object = entry->object_04;
        auto **vtable = reinterpret_cast<void **>(*object);
        using Slot2C = void (*)(void *);
        reinterpret_cast<Slot2C>(vtable[0x2C / 4])(object);
    }
}
}
