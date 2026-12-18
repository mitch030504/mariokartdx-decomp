// ---------------------------------------------------------------------------
// clDrawTask.h - draw task node (group clDrawTask).
//
// RTTI  : clDrawTask, vtable 0x009DB7AC; base clTaskBase (vtable 0x00A101D0).
// Layout: from the lift of dtor body 0x006C1BE0 and deleting dtor 0x006C1F30.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

// Common prefix of every task node (RTTI xelib::clTaskBase, 0xA101D0).
class clTaskBase {
public:
    virtual ~clTaskBase();                    // slot 0
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();

    void *vtable;                             // +0x00
    s32 taskType;                             // +0x04
    s32 taskState;                            // +0x08
    clTaskBase *taskPrev;                     // +0x0C
    clTaskBase *taskNext;                     // +0x10
};

// 12-byte per-type list entry in clTaskManager.
struct clTaskManagerEntry {
    clTaskBase *head;                         // +0x00
    clTaskBase *tail;                         // +0x04
    u8 flag;                                  // +0x08
    u8 pad[3];                                // +0x09
};

struct clTaskManager {
    void *vtable;                             // +0x00
    s32 typeCount;                            // +0x04
    clTaskManagerEntry *listsA;               // +0x08
};

extern clTaskManager *g_taskManager;          // 0x00EC3740

class clDrawTask : public clTaskBase {
public:
    ~clDrawTask();                            // 0x006C1BE0 (this in EDI)
    void *Release(bool deleteThis);           // 0x006C1F30 (slot 0)

    s32 taskState;                            // +0x08
    clDrawTask *taskPrev;                     // +0x0C
    clDrawTask *taskNext;                     // +0x10
    s32 taskFlags;                            // +0x14
    u16 taskStateFlags;                        // +0x18
    u8 pad1A[0x2];                            // +0x1A
    u8 pad1C[0x10];                            // +0x1C..+0x2C
    u32 *refObject2C;                         // +0x2C  two-count refcounted block
    u8 pad30[0x8];                            // +0x30..+0x38
    void *object38;                           // +0x38
    void *object3C;                           // +0x3C
    void *object40;                           // +0x40
};

} // namespace xelib
