// vfx12_manager_tasks.cpp - B14-fx continuation 12, group `vfx`.
// 005E5270 clVfxManager::init_tasks: creates the eight vfx task objects and
// registers each of them in the task-list head, storing them in the pool.
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E5270 clVfxManager__init_tasks_005E5270   [reconstructed]
// No arguments and no incoming this: the manager is read from the
// [0xEAD0C0] singleton (g_PVFXMANAGER). ret 0.
//
// 1. when the draw context [0xEC2B5C] (g_EC2B5C) is null it is created
//    (005E5C30), the 0x264 field is set (005F46B0) and the 16-byte batch entry
//    at draw_context + 16*count + 0xC is handed to 008A89C0 with (0x200000, 1);
// 2. eight task nodes of 0x1C bytes are created (operator new) with
//    {id, 0, prev, next, manager, update_fn, 0} and inserted at the tail of
//    their list; the pool at manager+0x38 stores them at +0x18, +0x28, +0x1C,
//    +0x20, +0x24, +0x2C, +0x30, +0x34 in that order.
// The list head is [[0xEAF4B4] + 4] (g_EAF4B4); each task pair is a
// {first, last} pointer pair at the head offsets listed below.
// @lift 005E5270
// @branches 33
// @indirect 0
void clVfxManager__init_tasks_005E5270()
{
    uint8_t *manager = reinterpret_cast<uint8_t *>(g_PVFXMANAGER);   // [0xEAD0C0]

    if (g_EC2B5C == 0) {                                             // [0xEC2B5C]
        guest::clVfx__draw_context_create();
        uint8_t *draw_context = reinterpret_cast<uint8_t *>(g_EC2B5C);
        guest::set_field_0x264_005F46B0();
        uint32_t count = *reinterpret_cast<uint32_t *>(draw_context);
        // 005E52A5: EDI = draw_context + count*8*2 + 0xC - the 16-byte batch
        // entry of the current batch.
        guest::Bm3RequestResource__helper_008A89C0(
            reinterpret_cast<uintptr_t>(draw_context + count * 8 * 2 + 0xC),
            0x200000, 1);
    }

    VfxTaskPool *pool = reinterpret_cast<VfxTaskPool *>(manager + 0x38);
    VfxTaskRegistryOwner *owner =
        reinterpret_cast<VfxTaskRegistryOwner *>(g_EAF4B4);          // [0xEAF4B4]
    VfxTaskRegistry *registry = owner->registry_04;                   // +0x04

    // A task node is allocated, filled and appended to its {first, last}
    // list; a null head pointer leaves the list untouched (the allocation's
    // result is stored in the pool slot either way).
    auto init_task = [&](uint32_t pair_offset, uint32_t id,
                         uintptr_t update_fn) -> VfxTaskNode * {
        VfxTaskNode *task = static_cast<VfxTaskNode *>(guest::operator_new(0x1C));
        if (task == nullptr)
            return nullptr;
        task->id_00 = id;                                            // +0x00
        task->field_04 = 0;                                         // +0x04
        task->prev_08 = nullptr;                                    // +0x08
        task->next_0C = nullptr;                                    // +0x0C
        task->owner_10 = manager;                                   // +0x10
        task->update_14 = update_fn;                                // +0x14
        task->field_18 = 0;                                        // +0x18
        if (registry != nullptr) {
            VfxTaskPair &pair = registry_pair(registry, pair_offset);
            if (pair.first == nullptr)
                pair.first = task;
            if (pair.last != nullptr) {
                pair.last->next_0C = task;                          // +0x0C
                task->prev_08 = pair.last;                          // +0x08
            }
            pair.last = task;
        }
        return task;
    };

    // 005E5317: id 0x10, update 0x5E5780, list 0x800/0x804 -> pool+0x18.
    pool->task_18 = init_task(0x800, 0x10, g_5E5780);
    // 005E5382: id 0x1A, update 0x5E57B0, list 0xD00/0xD04 -> pool+0x28.
    pool->task_28 = init_task(0xD00, 0x1A, g_5E57B0);
    // 005E53ED: id 0x0F, update 0x5E57E0, list 0x780/0x784 -> pool+0x1C.
    pool->task_1C = init_task(0x780, 0x0F, g_5E57E0);
    // 005E5458: id 0x12, update 0x5E5810, list 0x900/0x904 -> pool+0x20.
    pool->task_20 = init_task(0x900, 0x12, g_5E5810);
    // 005E54C3: id 0x13, update 0x5E5840, list 0x980/0x984 -> pool+0x24.
    pool->task_24 = init_task(0x980, 0x13, g_5E5840);
    // 005E552E: id 0x1B, update 0x5E5870, list 0xD80/0xD84 -> pool+0x2C.
    pool->task_2C = init_task(0xD80, 0x1B, g_5E5870);
    // 005E5599: id 0x11, update 0x5E58A0, list 0x880/0x884 -> pool+0x30.
    pool->task_30 = init_task(0x880, 0x11, g_5E58A0);
    // 005E5600: id 0x1C, update 0x5E58D0, list 0xE00/0xE04 -> pool+0x34.
    pool->task_34 = init_task(0xE00, 0x1C, g_5E58D0);
}
}
