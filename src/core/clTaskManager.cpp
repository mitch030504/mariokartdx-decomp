// clTaskManager.cpp - see include/mkdx/core/clTaskManager.h.
#include "mkdx/core/clTaskManager.h"
namespace mkdx {
// 0x008549F0 - constructor: allocates the three per-type entry arrays (each
// allocation is a checked `count * 0xC` multiply) and initialises the first
// one's list heads and flag bytes. `this` is in ESI.
// @lift 008549F0
// @this esi
// @class clTaskManager
// @branches 4
// @indirect 0
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset),0x10 (float store, not counted by the checker)
clTaskManager::clTaskManager(int typeCount_)
{
    typeCount = typeCount_;                        // +0x04
    managerVtable = (void *)0x00A117F8;             // +0x00
    listsA = (TaskListEntry *)OperatorNew((size_t)typeCount * sizeof(TaskListEntry)); // +0x08
    listsB = (TaskListEntry *)OperatorNew((size_t)typeCount * sizeof(TaskListEntry)); // +0x14
    listsC = (TaskListEntry *)OperatorNew((size_t)typeCount * sizeof(TaskListEntry)); // +0x18
    for (int i = 0; i < typeCount; ++i) {
        listsA[i].head = nullptr;
        listsA[i].tail = nullptr;
    }
    for (int i = 0; i < typeCount; ++i)
        listsA[i].flag = 0;
    field0C = 0;                                   // +0x0C
    field10 = 0.0f;                                // +0x10
}
// 0x00854AD0 - destructor: releases the three entry arrays.
// @lift 00854AD0
// @this esi   (esi = ecx at entry)
// @class clTaskManager
// @branches 3
// @indirect 3
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
clTaskManager::~clTaskManager()
{
    managerVtable = (void *)0x00A117F8;
    if (listsA != nullptr) {                        // +0x08
        --g_liveBlockCount;                        // 0x00EAF02C
        g_free(listsA);                            // [0x00943480]
        listsA = nullptr;
    }
    if (listsB != nullptr) {                        // +0x14
        --g_liveBlockCount;
        g_free(listsB);
        listsB = nullptr;
    }
    if (listsC != nullptr) {                        // +0x18
        --g_liveBlockCount;
        g_free(listsC);
        listsC = nullptr;
    }
}
// 0x00690760 - verifies that every registered task has its expected type id
// (index + 3), switches the registry to the booted state and creates the
// default task on first use. Returns false only when the registry is empty.
// @lift 00690760
// @this edi   (edi = eax at entry: the registry is passed in EAX)
// @class TaskRegistry
// @branches 10
// @indirect 4
// @extra 0x00,0x614 (indexed accesses `[edi + i*4]`, not matched by the checker)
bool TaskRegistry::VerifyAndCreate()
{
    if (stateC2C == 1) {                            // +0xC2C
        for (int i = 0; i < 0x185; ++i) {
            TaskBase *entry = (TaskBase *)slots[i];
            if (entry != nullptr && entry->object->type28 != (u32)(i + 3))
                return true;
            entry = (TaskBase *)slots2[i];
            if (entry != nullptr && entry->object->type28 != (u32)(i + 3))
                return true;
        }
        stateC2C = 2;
        if (flagC30 == 0) {                         // +0xC30
            ++g_liveBlockCount;                    // 0x00EAF02C
            void *p = g_malloc(0x70);               // [0x00943374]
            if (p == nullptr) {
                // allocation failure: the new handler and the bad_alloc
                // throw ([0x94365C], then [0x9434CC]([0xEAB8A0], 0xA10178,
                // 0x70, count) and [0x943658]([0xEAB8A0], 0xA10168,
                // 0x51000, 0) in the lift)
                ThrowBadAlloc(0x70);
            } else {
                InitTaskBase(p);                   // 0x006900E0
            }
            flagC30 = 1;
        }
    }
    if (tailC38 != nullptr && tailC38->count > 0)   // +0xC38
        return true;
    return false;
}
}
