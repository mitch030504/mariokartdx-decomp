// ---------------------------------------------------------------------------
// task.h - generic task/state helpers.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class TaskState {
public:
    u8 pad00[0x0C];
    s32 field0C;                            // +0x0C
};

// Sub-object at +0x94 of the task: an interface pointer with two virtuals.
class TaskSubObject {
public:
    virtual s32 Start(u32 id);              // vtable +0x18
    virtual void Stop(u32 id, int flag);    // vtable +0x14
    void *vtable;                          // +0x00
};

typedef s32 (*StartFn)(TaskSubObject *, u32);

class Task {
public:
    s32 StateId();                          // 0x00749280
    void StartSubObjectOnce();              // 0x0078BEC0

    u8 pad00[0x18];                        // +0x00
    StartFn start18;                      // +0x18  start callback for the sub-object
    u8 pad1C[0x1C];                        // +0x1C
    TaskState *state38;                    // +0x38
    s32 state3C;                           // +0x3C
    u8 pad40[4];
    u32 state44;                           // +0x44
    u8 pad48[0x4C];
    TaskSubObject subobject94;             // +0x94
    u8 pad98[0x18];                        // +0x98
    u8 flagB0;                             // +0xB0
    u8 padB1[0x33];
    u8 flagE4;                             // +0xE4
};

constexpr u32 kTaskSubObjectId = 0xF27E85FCu;

} // namespace mkdx
