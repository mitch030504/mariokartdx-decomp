// ---------------------------------------------------------------------------
// thread.h - thread object and its synchronisation core.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
// Synchronisation core at [thread+0x04].
class ThreadCore {
public:
    u8 pad00[4];
    void *lock;                         // +0x04
    void *handle;                       // +0x08
    u8 pad0C[4];
    u8 flag10;                          // +0x10
    u8 flag11;                          // +0x11
    u8 flag12;                          // +0x12
    u8 pad13;
    u32 field14;                        // +0x14
};
class ThreadObject {
public:
    bool Init();                        // 0x005F5100 (this in EAX)
    bool InitEx();                      // 0x005F56F0
    bool HandleRelease();               // 0x005F54B0
    void WaitAndRelease();             // 0x006085D0
    void DestroyThread();              // 0x00853550
    void Exit();                       // 0x00853470
    bool ReleaseHandle();              // 0x008534D0

    void *vtable;                      // +0x00
    ThreadCore *core;                  // +0x04
    u8 pad08[0x10];
    u32 field18;                       // +0x18
    u32 field38;                       // +0x38
    u32 field3C;                       // +0x3C
    u8 flag48;                         // +0x48
    u8 pad49[3];
    u32 field4C;                       // +0x4C
    u8 pad50[0x20];
    u8 flag50;                         // +0x50
    u32 field70;                       // +0x70
    u8 pad74[0xF4];
    void *handle168;                   // +0x168
};
// One handle slot released by ReleaseThreadSlot.
struct ThreadSlot {
    void *handle;                      // +0x00
};
void ReleaseThreadSlot(ThreadSlot *slot);           // 0x0046A370
void *FreeThreadHandle(ThreadObject *thread);       // 0x0046A560
void DeleteThreadObject(ThreadSlot *slot);          // 0x00772150
void ThreadWaitAndRelease(ThreadObject *thread);    // 0x006085D0
bool ThreadSubInit(ThreadObject *thread);           // 0x00853730
bool ThreadSetPriority(ThreadObject *thread);       // 0x008536B0
int ThreadEntry(ThreadObject *thread);              // 0x00853700
// IAT helpers (identities not established beyond the argument shape).
void IatWaitHandle(void *handle, int timeout);      // [0x009431C0]
void IatReleaseHandle(void *handle);                // [0x00943180]
void IatCloseHandle(void *handle);                  // [0x009431A4]
void IatWaitObject(u32 handle, int timeout, int flags, void *ctx); // [0x00943138]
void IatQueryPair(u32 *pair);                       // [0x00943190]
int IatWaitObject318(u32 handle, int timeout, int flags); // [0x009431B8]
// Sync core owned by ThreadObject::core (vtable 0x00A114A4). The +0x04 block
// is a 0x24-byte gate allocated by the constructor.
class ThreadSync {
public:
    void *Release(bool deleting);      // 0x008535E0 (vtable slot 0)
    ThreadSync();                      // 0x00853610
    void *vtable;                      // +0x00
    void *gate;                        // +0x04
    void *field08;                     // +0x08
};
class ThreadGate {
public:
    u8 pad00[8];
    u32 field08;                       // +0x08
    u32 field0C;                       // +0x0C
    u16 field10;                       // +0x10
    u8 field12;                        // +0x12
    u8 pad13;
    u32 field14;                       // +0x14
    u32 field18;                       // +0x18
    u32 field1C;                       // +0x1C
    u32 field20;                       // +0x20
};
}
