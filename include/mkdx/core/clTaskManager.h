// ---------------------------------------------------------------------------
// clTaskManager.h - per-type intrusive task lists ([0x00EC3740]).
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
struct TaskRegistryTail;
struct TaskListEntry {
    void *head;                         // +0x00
    void *tail;                         // +0x04
    u8 flag;                            // +0x08
    u8 pad09[3];
};
class clTaskManager {
public:
    clTaskManager(int typeCount);       // 0x008549F0 (this in ESI)
    ~clTaskManager();                   // 0x00854AD0

    void *managerVtable;                // +0x00
    s32 typeCount;                      // +0x04
    TaskListEntry *listsA;              // +0x08
    s32 field0C;                        // +0x0C
    float field10;                      // +0x10
    TaskListEntry *listsB;              // +0x14
    TaskListEntry *listsC;              // +0x18
};
// Task-registry object with two per-type pointer tables and the boot state.
class TaskRegistry {
public:
    bool VerifyAndCreate();             // 0x00690760 (this in EAX)

    void *slots[0x185];                 // +0x00
    void *slots2[0x185];               // +0x614
    s32 stateC2C;                       // +0xC2C
    u8 flagC30;                         // +0xC30
    u8 padC31[7];
    struct TaskRegistryTail *tailC38;   // +0xC38
};
struct TaskRegistryTail {
    s32 count;                          // +0x00
};
void InitTaskBase(void *object);        // 0x006900E0
// A registered task: entry -> object -> type id at +0x28.
struct TaskObject {
    u8 pad00[0x28];
    u32 type28;                         // +0x28
};
struct TaskBase {
    TaskObject *object;                 // +0x00
};
// The bad_alloc throw sequence (four IAT calls); not resolved by name.
void ThrowBadAlloc(size_t size);
}
