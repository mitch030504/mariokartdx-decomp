// ---------------------------------------------------------------------------
// alias_of_clTaskBase.h - four thin wrappers around clTaskBase-family methods.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Resource record reached from the first wrapper.
class AliasResource {
public:
    u8 pad00[0x10];
    u32 field10;                        // +0x10
    u8 pad14[0x10];
    u32 field24;                        // +0x24
};

// 0x00671EF0 - this in ECX, argument in EAX.
class AliasTaskA {
public:
    void Attach(void *arg);
    u8 pad00[0x484];
    AliasResource *resource;            // +0x484
};

class AliasTargetB {
public:
    u8 pad00[4];
    u8 flag04;                          // +0x04
};

// 0x0076F990 - four stack arguments, ret 0x10.
class AliasTaskB {
public:
    void Set(void *a, void *b, float value, AliasTargetB *target);
};

class AliasTargetC {
public:
    u8 pad00[0x37];
    u8 flag37;                          // +0x37
};

// 0x0085A8B0 - three stack arguments.
class AliasTaskC {
public:
    bool Run(void *a, int count, AliasTargetC *target);
};

class AliasTargetD {
public:
    u8 pad00[0x30];
    u32 field30;                        // +0x30
    u8 field34;                         // +0x34
};

// 0x00871080 - three stack arguments.
class AliasTaskD {
public:
    bool Resolve(void *value, int count, AliasTargetD *target);
};

void Sub671C30(void *self, void *arg);   // 0x00671C30
void Sub770D80(void *self, float value); // 0x00770D80
void Sub85A8E0(void *self);              // 0x0085A8E0
bool Sub870F30(void *pair);              // 0x00870F30

} // namespace mkdx
