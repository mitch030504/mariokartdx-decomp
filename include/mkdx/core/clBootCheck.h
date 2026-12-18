// ---------------------------------------------------------------------------
// clBootCheck.h - boot state machine (vtable 0x009B5AA4, base clTaskBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class BootSubObject {
public:
    virtual void Shutdown(int deleting);   // vtable slot 0
    void *vtable;                          // +0x00
};

class clBootCheck {
public:
    clBootCheck();                          // 0x00601D80
    const char *TaskName();                 // 0x00601AA0 (vtable slot 6)
    void *Release(bool deleteThis);         // 0x00601D50
    void Update();                          // 0x006044E0 (vtable slot 2)
    ~clBootCheck();                        // 0x00601D80 is the dtor body

    void *vtable;                           // +0x00
    u32 taskType;                           // +0x04
    u8 pad08[4];
    void *taskPrev;                         // +0x0C
    void *taskNext;                         // +0x10
    u8 nameBuffer[0x10];                    // +0x1C
    u32 nameSize;                           // +0x2C
    u32 nameCapacity;                       // +0x30
    u8 pad34[0x28];
    s32 field5C;                            // +0x5C
    u8 pad60[0x14];
    u8 flag74;                              // +0x74
    u8 pad75[0xA07];
    u32 fieldA7C;                           // +0xA7C
    u8 padA80[0x64];
    void *fieldAE4;                         // +0xAE4
    u8 padAE8[0xB0];
    BootSubObject *fieldB98;                // +0xB98
};

void BootGlobalInit();                      // 0x006020E0
void TaskNameAssign(void *dst, const char *text); // 0x00833670
void Sub4B8ED0(void *object);               // 0x004B8ED0
void Sub4B9DF0(void *object);               // 0x004B9DF0

} // namespace mkdx
