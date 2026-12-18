// ---------------------------------------------------------------------------
// clGameEffectAllDrawTask.h - effect draw task (vtable 0x009D8940).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Shared strong/weak control block (block[0] strong, block[1] weak).
struct EffectRefBlock {
    u32 strong;                         // +0x00
    u32 weak;                           // +0x04
};

// Ref-counted host at +0x68 of the task.
struct EffectRefHost {
    void ReleaseRef();                  // 0x00690CB0 (this in ESI)
    void *object;                       // +0x00
    EffectRefBlock *block;              // +0x04
};

class clGameEffectAllDrawTask {
public:
    ~clGameEffectAllDrawTask();         // 0x006901C0
    void Update(int arg);              // 0x00690220 (vtable slot 2)
    const char *Name();                // 0x00690350 (vtable slot 6)
    void *Release(bool deleteThis);    // 0x00690360

    void *vtable;                      // +0x00
    u32 taskType;                      // +0x04
    u8 pad08[4];
    void *taskPrev;                    // +0x0C
    void *taskNext;                    // +0x10
    u8 flag18;                         // +0x18
    u8 pad19[3];
    u32 state1C;                       // +0x1C
    u32 index20;                       // +0x20
    u8 pad24[0x40];
    u8 flag64;                         // +0x64
    u8 pad65[3];
    EffectRefHost sub68;               // +0x68
};

void StartEntry(clGameEffectAllDrawTask *self, int index); // 0x006902B0
void *Sub690940(void *object);           // 0x00690940

extern void *g_effectOwner68;          // 0x00EAEE68
extern void *g_drawGlobalC0;           // 0x00EAD0C0

} // namespace mkdx
