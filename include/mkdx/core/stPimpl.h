// ---------------------------------------------------------------------------
// stPimpl.h - pimpl of the system/thread state block (vtable 0x00A11498).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Embedded state object at +0x2688 (vtable 0x00A111E8).
class EmbeddedState {
public:
    void *vtable;                       // +0x00
    void *field04;                      // +0x04
};

// One thread state entry: 0x148 bytes, guarded by a critical section.
class ThreadState {
public:
    u8 pad00[4];
    void *field04;                      // +0x04
    u8 pad08[0xF4];
    u8 flagFC;                          // +0xFC
    u8 flagFD;                          // +0xFD
    u8 flagFE;                          // +0xFE
};

class stPimpl {
public:
    void *Release(bool deleteThis);     // 0x008527C0
    void Construct();                   // 0x008529D0
    void *ReleaseFull(bool deleteThis); // 0x00852CA0
    s32 InvokeCallback();              // 0x008533B0

    u8 pad00[0x14];
    s32 field14;                        // +0x14  callback
    s32 field18;                        // +0x18  callback argument
    s32 field1C;                        // +0x1C  callback result
    u8 pad20[0xD1];
    u8 flagF1;                          // +0xF1
    u8 flagF2;                          // +0xF2
    u8 padF3[5];
    u8 flagF8;                          // +0xF8
    u8 padF9[3];
    u8 flagFC;                          // +0xFC
    u8 flagFD;                          // +0xFD
    u8 flagFE;                          // +0xFE
    u8 padFF[0x56];
    u8 flag155;                         // +0x155
    u8 pad156[0x2532];
    EmbeddedState *embedded2688;        // +0x2688  embedded state object
    void *field268C;                    // +0x268C
};

void ConstructArray(void *memory);     // 0x00853610
void ThreadStateCtor(void *entry);      // 0x00852D40
void ThreadStateDtor(void *entry);      // 0x00852DC0
void ThrowBadAlloc(size_t size);        // bad_alloc throw sequence

// Guest IAT helpers used by the thread loops (identities not established).
void Iat9431C4(int value);              // [0x009431C4]
void Iat9431C0(void *handle, int timeout); // [0x009431C0]
void Iat943180(void *handle);           // [0x00943180]
void Iat9431A4(void *object);           // [0x009431A4]
extern u8 g_threadStateFlag;            // 0x00EAF504

} // namespace mkdx
