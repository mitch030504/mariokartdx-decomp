// ---------------------------------------------------------------------------
// clScreenCumberAnimation.h - screen-cumber animation task (group
// clScreenCumberAnimation).
//
// RTTI  : clScreenCumberAnimation, vtable 0x009EE904, base xelib::clTaskBase
//         (vtable 0x00A101D0).
// Layout: from the six lifted bodies of this group. The +0x1C block is an
// MSVC std::string (16-byte buffer, size +0x2C, capacity +0x30).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

struct TaskManagerEntry {
    void *head;                               // +0x00
    void *tail;                               // +0x04
    u8 flag;                                  // +0x08
    u8 pad[3];                                // +0x09
};

struct TaskManager {
    void *vtable;                             // +0x00
    s32 typeCount;                            // +0x04
    TaskManagerEntry *listsA;                 // +0x08
};

extern TaskManager *g_taskManager;             // 0x00EC3740

class clScreenCumberAnimation {
public:
    const char *Name();                       // 0x00721520
    void *Release(bool deleteThis);            // 0x00721640 (slot 0)
    ~clScreenCumberAnimation();               // 0x00721670
    bool IsActive();                          // 0x00721890
    void ReleaseTableSlots();                  // 0x007218F0
    void Update(float deltaTime);              // 0x00721930

    void *vtable;                             // +0x00 (0x009EE904)
    s32 taskType;                             // +0x04
    s32 taskState;                            // +0x08
    void *taskPrev;                           // +0x0C
    void *taskNext;                           // +0x10
    u8 pad14[0x8];                            // +0x14
    char nameBuffer[16];                      // +0x1C
    u32 nameSize;                             // +0x2C
    u32 nameCapacity;                         // +0x30
    u8 pad34[0x4];                            // +0x34
    void *node38;                             // +0x38
    void *node3C;                             // +0x3C
    void *node40;                             // +0x40
    u32 count44;                              // +0x44
    u32 count48;                              // +0x48
};

// The default name literal at 0x009EE890.
extern const char kScreenCumberDefaultName[];

} // namespace xelib
