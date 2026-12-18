// thread.cpp - continuation of the `thread` group: sync-core lifecycle,
// priority setup and the thread entry. See mkdx/core/thread.h.
#include "mkdx/core/thread.h"
namespace mkdx {
// 0x0046A370 - releases the handle in the slot and clears it.
// @lift 0046A370
// @this edi   (the slot is passed in EDI)
// @class ThreadSlot
// @branches 1
// @indirect 0
// @extra 0x00 (the handle store is `[edi] = ...`, with no explicit +0 offset)
void ReleaseThreadSlot(ThreadSlot *slot)
{
    if (slot->handle != nullptr) {
        FreeThreadHandle((ThreadObject *)slot->handle);  // 0x0046A560
        slot->handle = nullptr;
    }
}
// 0x0046A560 - closes the thread handle at +0x168 and frees the object.
// @lift 0046A560
// @this esi   (the thread object is passed in ESI)
// @class ThreadObject
// @branches 1
// @indirect 3
void *FreeThreadHandle(ThreadObject *thread)
{
    if (thread->handle168 != nullptr) {          // +0x168
        IatWaitHandle(thread->handle168, -1);    // [0x009431C0]
        IatCloseHandle(thread->handle168);       // [0x009431A4]
        thread->handle168 = nullptr;
    }
    --g_liveBlockCount;                         // 0x00EAF02C
    g_free(thread);                             // [0x00943480]
    return thread;
}
// 0x005F5100 - locks the core, probes its state, releases the handle when the
// thread is done, and runs the sub-init. `this` is in EAX.
// @lift 005F5100
// @this edi   (edi = eax at entry)
// @class ThreadObject
// @branches 7
// @indirect 4
bool ThreadObject::Init()
{
    ThreadCore *c = core;                       // +0x04
    IatWaitHandle(c->lock, -1);                  // [0x009431C0]
    bool idle = !(c->handle != nullptr && c->flag11 == 0); // +0x08, +0x11
    IatReleaseHandle(c->lock);                  // [0x00943180]
    if (!idle) {
        IatWaitHandle(c->lock, -1);
        bool done = (c->flag10 == 0 && c->handle != nullptr); // +0x10
        IatReleaseHandle(c->lock);
        if (done)
            ReleaseHandle();                    // 0x008534D0
    }
    if (!ThreadSubInit(this))                   // 0x00853730
        return false;
    ThreadSetPriority(this);                    // 0x008536B0
    return true;
}
// 0x005F54B0 - releases the core handle when the thread has finished.
// @lift 005F54B0
// @this eax   (eax = [edi]: the thread object)
// @class ThreadObject
// @branches 4
// @indirect 2
bool ThreadObject::HandleRelease()
{
    if (*(void **)this == nullptr)              // [edi]
        return true;
    ThreadObject *thread = *(ThreadObject **)this;
    ThreadCore *c = thread->core;              // +0x04
    IatWaitHandle(c->lock, -1);
    bool done = (c->flag10 != 0 || c->handle == nullptr); // +0x10, +0x08
    IatReleaseHandle(c->lock);
    if (done) {
        thread->ReleaseHandle();               // 0x008534D0
        return true;
    }
    return false;
}
// 0x005F56F0 - extended init: same probe, then publishes an {begin,end} pair
// from the IAT query and sets the state flags.
// @lift 005F56F0
// @this edi   (edi = eax at entry)
// @class ThreadObject
// @branches 7
// @indirect 7
bool ThreadObject::InitEx()
{
    ThreadCore *c = core;                      // +0x04
    IatWaitHandle(c->lock, -1);
    bool idle = !(c->handle != nullptr && c->flag11 == 0);
    IatReleaseHandle(c->lock);
    if (!idle) {
        IatWaitHandle(c->lock, -1);
        bool done = (c->flag10 == 0 && c->handle != nullptr);
        IatReleaseHandle(c->lock);
        if (done)
            ReleaseHandle();
    }
    u32 pair[2] = {0, 0};
    field18 = 0;                               // +0x18
    flag48 = 1;                                // +0x48
    ((void (*)(u32 *))g_iat943190)(pair);       // [0x00943190]
    field38 = pair[0];                         // +0x38
    field3C = pair[1];                         // +0x3C
    field4C = 0;                               // +0x4C
    if (!ThreadSubInit(this)) {                 // 0x00853730
        IatWaitHandle((void *)field70, -1);     // +0x70
        field18 = 0x61;                        // +0x18
        IatReleaseHandle((void *)field70);
        flag48 = 0;                            // +0x48
        return false;
    }
    ThreadSetPriority(this);                    // 0x008536B0
    return true;
}
// 0x006085D0 - waits for the thread core, releases it, then releases the
// thread object.
// @lift 006085D0
// @this none   (the slot is [ebp+8])
// @branches 4
// @indirect 4
void ThreadWaitAndRelease(ThreadObject *thread)
{
    if (thread == nullptr || thread->core == nullptr)
        return;
    ThreadCore *c = thread->core;               // +0x04
    IatWaitHandle(c->lock, -1);
    bool done = (c->flag10 != 0 || c->handle == nullptr);
    IatReleaseHandle(c->lock);
    if (!done)
        return;
    ThreadObject *t = thread;
    IatWaitHandle((void *)t->field4C, -1);      // +0x4C
    t->flag50 = 1;                             // +0x50
    IatReleaseHandle((void *)t->field4C);
}
// 0x00772150 - deleting destructor of the thread wrapper.
// @lift 00772150
// @this edi
// @class ThreadSlot
// @branches 2
// @indirect 4
// @extra 0x00 (the handle load/store is `[edi]`, with no explicit +0 offset)
void DeleteThreadObject(ThreadSlot *slot)
{
    if (slot->handle != nullptr) {
        ThreadObject *thread = (ThreadObject *)slot->handle;
        ThreadCore *c = thread->core;
        IatWaitHandle(c->lock, -1);
        c->flag12 = 1;                         // +0x12
        IatReleaseHandle(c->lock);
        thread->ReleaseHandle();               // 0x008534D0
        if (slot->handle != nullptr)
            ((Releasable *)slot->handle)->Release(true);
    }
    --g_liveBlockCount;                        // 0x00EAF02C
    g_free(slot);                              // [0x00943480]
}
// 0x00853470 - thread exit: signals the core and (when the thread owns the
// handle) closes it.
// @lift 00853470
// @this esi   (the sync core)
// @class ThreadCore
// @branches 2
// @indirect 5
void ThreadObject::Exit()
{
    ThreadCore *c = core;                      // +0x04
    IatWaitHandle(c->lock, -1);
    if (c->handle == nullptr) {                 // +0x08
        IatReleaseHandle(c->lock);
        return;
    }
    bool hadFlag = c->flag10 != 0;              // +0x10
    c->flag11 = 1;                             // +0x11
    if (hadFlag) {
        IatCloseHandle(c->handle);              // [0x009431A4]
        c->handle = nullptr;
        c->field14 = 0;                        // +0x14
    }
    ((void (*)(int))0x00943310)(0);             // [0x00943310]
    IatReleaseHandle(c->lock);
}
// 0x008534D0 - releases the thread handle: waits for the core, closes the
// handle when the thread has finished, and resets the state.
// @lift 008534D0
// @this esi   (the sync core)
// @class ThreadCore
// @branches 4
// @indirect 6
bool ThreadObject::ReleaseHandle()
{
    ThreadCore *c = core;                      // +0x04
    IatWaitHandle(c->lock, -1);
    if (c->handle == nullptr) {                 // +0x08
        IatReleaseHandle(c->lock);
        return false;
    }
    if (c->flag10 != 0) {                       // +0x10
        IatReleaseHandle(c->lock);
        return false;
    }
    if (c->flag11 == 0) {                       // +0x11
        do {
            IatWaitObject((u32)c->handle, -1, 0, c); // [0x00943138]
        } while (c->flag11 == 0);
    }
    IatCloseHandle(c->handle);                  // [0x009431A4]
    c->handle = nullptr;
    c->field14 = 0;
    c->flag11 = 0;
    IatReleaseHandle(c->lock);
    return true;
}
// 0x00853550 - destructor of the thread object: installs the vtable, waits
// and closes the core handle, then frees the object.
// @lift 00853550
// @this edi   (edi = ecx at entry)
// @class ThreadObject
// @branches 4
// @indirect 6
// @extra 0x00 (vtable store `[edi] = ...`)
void ThreadObject::DestroyThread()
{
    ThreadCore *c = core;                      // +0x04
    vtable = (void *)0x00A114A4;                // +0x00
    IatWaitHandle(c->lock, -1);
    bool done = (c->flag10 == 0 && c->handle != nullptr);
    IatReleaseHandle(c->lock);
    if (done)
        ReleaseHandle();                       // 0x008534D0
    IatCloseHandle(c->handle);
    c->handle = nullptr;
    --g_liveBlockCount;                        // 0x00EAF02C
    g_free(this);                              // [0x00943480]
}
// 0x008535E0 - deleting destructor of the sync core (vtable 0x00A114A4):
// destroys the lock, then frees the object when the deleting flag is set.
// @lift 008535E0
// @this ecx
// @class ThreadSync
// @branches 1
// @indirect 1
void *ThreadSync::Release(bool deleting)
{
    DestroyLock();                      // 0x00853550
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;             // [0x00EAF02C] -= 1
        g_free(this);
    }
    return this;
}
// 0x00853610 - constructor of the sync core: installs the vtable, zeroes the
// two members and allocates the 0x24-byte gate (initialised through
// LockInit). Object in EDI.
// @lift 00853610
// @this edi
// @class ThreadSync
// @branches 1
// @indirect 0
// @extra 0x00 (the vtable store is `[edi] = ...`, with no explicit +0 offset)
ThreadSync::ThreadSync()
{
    vtable = (void *)0x00A114A4;         // +0x00
    gate = nullptr;                     // +0x04
    field08 = nullptr;                  // +0x08
    ThreadGate *block = (ThreadGate *)OperatorNew(0x24);   // 0x00830CA0
    if (block != nullptr) {
        LockInit(block);                // 0x0084BCC0
        block->field08 = 0;
        block->field0C = 0;
        block->field10 = 0;
        block->field12 = 0;
        block->field14 = 0;
        block->field18 = 0;
        block->field1C = 0;
        block->field20 = 0;
        gate = block;
    }
}
// 0x008536B0 - priority setup: waits on the core lock, then either releases it
// (no handle yet) or raises the handle's priority and releases the lock.
// Returns whether the wait object call succeeded.
// @lift 008536B0
// @this eax   (eax = the thread object)
// @class ThreadObject
// @branches 1
// @indirect 4
bool ThreadSetPriority(ThreadObject *thread)
{
    ThreadCore *core = thread->core;     // +0x04
    IatWaitHandle(core->lock, -1);       // [0x009431C0]
    if (core->handle == nullptr) {       // +0x08
        IatReleaseHandle(core->lock);    // [0x00943180]
        return false;
    }
    bool ok = IatWaitObject318((u32)(uintptr_t)core->handle, 0xF, 0) != 0;
    IatReleaseHandle(core->lock);
    return ok;
}
// 0x00853700 - thread entry: releases the object owned at +0x08 through its
// vtable slot 0, then exits the core at +0x04. Returns 0 in EAX.
// @lift 00853700
// @this esi   (esi = [ebp+8], the thread object)
// @class ThreadObject
// @branches 1
// @indirect 1
// @delegated 0x8 (the object at +0x08 is released through its own vtable)
int ThreadEntry(ThreadObject *thread)
{
    void *owned = *(void **)((u8 *)thread + 0x08);
    if (owned != nullptr) {
        void **vtbl = *(void ***)owned;
        ((void (*)(void *))vtbl[0])(owned);
    }
    // the callee receives the core pointer in ESI (see ThreadObject::Exit)
    ((ThreadObject *)thread->core)->Exit();   // 0x00853470
    return 0;
}
}
