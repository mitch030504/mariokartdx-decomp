// ---------------------------------------------------------------------------
// clChara15DecideActionTask.h - facial-expression decision task.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
struct ActionTarget;
struct ActionOwner;
class FaceAccessor;
class ActionContext;
class ActionSource;
class clChara15DecideActionTask {
public:
    void Update();                      // 0x007CEBB0 (vtable slot 2)

    u8 pad00[0x1C];
    ActionSource *slot1C;               // +0x1C
};
class ActionSource {
public:
    u8 pad00[4];
    ActionContext *context04;           // +0x04
};
class ActionContext {
public:
    u8 pad00[8];
    ActionContext *field08;             // +0x08
    u8 pad0C[0xFC];
    FaceAccessor *faceAccessor108;      // +0x108
    u8 pad10C[8];
    struct ActionOwner *field114;       // +0x114
};
struct ActionOwner {
    u8 pad00[4];
    struct ActionTarget *field04;       // +0x04
};
struct ActionTarget {
    virtual float GetAngle();           // vtable +0x34
    void *vtable;                       // +0x00
};
// Facade over the character's face parameters (vtable accessors by name).
class FaceAccessor {
public:
    virtual u32 GetParam(const char *name);     // vtable +0x58 (returns in eax)
    virtual void SetParam(int index, u32 v);    // vtable +0x7C
    void *vtable;                              // +0x00
};
}
