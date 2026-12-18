// ---------------------------------------------------------------------------
// clLiveCameraPreview.cpp - group clLiveCameraPreview (10 functions)
//
// Done here: 008717A0 ctor, 00871830 dtor, 00871E60 OnReadSample,
// 008720D0 AddRef, 008720F0 Release, 00872130 helper, 0084BEC0 factory.
// Not reconstructed: 00871EB0 ReadSample, 005DA530 / 005DF7D0 frame helpers
// (recorded in REPORT.md).
// ---------------------------------------------------------------------------
#include "clLiveCameraPreview.h"
#include <new>
namespace mkdx {
// Imported helpers (IAT slot in the comment).
void InitializeCriticalSection(void *cs);     // 0x00943178
void EnterCriticalSection(void *cs);          // 0x00943170
void LeaveCriticalSection(void *cs);          // 0x0094316C
void DeleteCriticalSection(void *cs);         // 0x00943174
void MemsetGuest(void *dst, int value, uint32_t size); // 0x008C6F7E (LIKELY memset)
void Fn836AD0(void *p);                        // 0x00836AD0
void Fn836B40(void *p);                        // 0x00836B40
uint32_t Fn9430E4(void *p);                    // 0x009430E4  InterlockedIncrement-like
uint32_t Fn9430E0(void *p);                    // 0x009430E0  InterlockedDecrement-like
void Fn943594(int32_t a, const void *fmt, uint32_t b, uint32_t c3); // 0x00943594
void Fn943210(uint32_t a, uint32_t b);         // 0x00943210
void clLiveCameraPreviewDestroy(clLiveCameraPreview *self); // 0x00871830
// ===========================================================================
// 0x008717A0 - constructor. ABI: this in ESI, object on the stack.
// ===========================================================================
// @lift 008717A0
// @this esi
// @class clLiveCameraPreview
// @branches 0
// @indirect 1
// @extra 0x04,0x1A8 (the mutex and the frame buffer are passed by address)
clLiveCameraPreview::clLiveCameraPreview()
{
    vptr = 0x00A13A84;                    // +0x00 vtable
    sourceReader = nullptr;               // +0x1C
    mediaSource = nullptr;                // +0x20
    mediaType = nullptr;                  // +0x24
    refCount = 1;                         // +0x28
    readPending = 0;                      // +0x2C
    field30 = 0;                         // +0x30
    field34 = 0;                         // +0x34
    width = 0;                           // +0x38
    height = 0;                          // +0x3C
    stride = 0;                          // +0x40
    format = 0;                          // +0x44
    Fn836AD0(reinterpret_cast<uint8_t *>(this) + 0x48); // 0x00836AD0
    buffer18C = nullptr;                  // +0x18C
    byte190 = 0;                          // +0x190
    field194 = 0; field198 = 0; field19C = 0; field1A0 = 0; field1A4 = 0;
    InitializeCriticalSection(&lock);     // +0x04, 0x00943178
    MemsetGuest(frameBuffer, 0, 0x400000); // +0x1A8, 0x008C6F7E
}
// ===========================================================================
// 0x00871830 - destructor: releases the source reader, frees the media
// source, deletes the critical section and the +0x48 sub-object.
// ===========================================================================
// @lift 00871830
// @this none   (the object is [ebp+8])
// @branches 2
// @indirect 7
void clLiveCameraPreviewDestroy(clLiveCameraPreview *self)
{
    self->vptr = 0x00A13A84;              // +0x00
    EnterCriticalSection(&self->lock);    // +0x04, 0x00943170
    if (self->sourceReader != nullptr) {  // +0x1C
        VCall(self->sourceReader, 2);       // slot 2
        self->sourceReader = nullptr;
    }
    CoTaskMemFree(self->mediaSource);     // +0x20, 0x00943868
    self->readDone = 0;                   // +0x2F
    self->mediaSource = nullptr;          // +0x20
    self->mediaType = nullptr;            // +0x24
    LeaveCriticalSection(&self->lock);    // 0x0094316C
    if (self->buffer18C != nullptr) {      // +0x18C
        --g_liveBlockCount;                // 0x00EAF02C
        GameFreeNoCount(self->buffer18C);  // 0x00943480
        self->buffer18C = nullptr;
    }
    DeleteCriticalSection(&self->lock);   // 0x00943174
    Fn836B40(reinterpret_cast<uint8_t *>(self) + 0x48); // 0x00836B40
}
// ===========================================================================
// 0x00871E60 - OnReadSample: takes the lock, marks the sample consumed and
// (when the flush flag is clear) asks the media source to deliver, then
// unlocks.
// ===========================================================================
// @lift 00871E60
// @this esi
// @class clLiveCameraPreview
// @branches 3
// @extra 0x04,0x2E (the critical section is passed by address; +0x2E is written by the 16-bit store at +0x2D)
// @indirect 3
void clLiveCameraPreview::OnReadSample()
{
    if (sourceReader == nullptr)         // +0x1C
        return;
    EnterCriticalSection(&lock);         // +0x04, 0x00943170
    bool wasDone = readDone != 0;        // +0x2F
    activeFlag = 1;                       // +0x2D (the lift writes a word: 1,0)
    flushFlag = 0;                        // +0x2E
    if (!wasDone) {
        void *reader = sourceReader;     // +0x1C
        typedef int32_t (*Fn)(void *, int, int, int, int, int, int, int);
        Fn fn = reinterpret_cast<Fn>(*reinterpret_cast<void **>(
            *static_cast<void ***>(reader) + 0x24 / 4)); // [ecx+0x24]
        if (fn(reader, 0, 0, 0, 0, 0, -4, 0) >= 0)
            readDone = 1;                // +0x2F
    }
    LeaveCriticalSection(&lock);         // 0x0094316C
}
// ===========================================================================
// 0x008720D0 - AddRef: increments the counter at +0x28.
// ===========================================================================
// @lift 008720D0
// @this none   (object is [ebp+8])
// @branches 0
// @indirect 1
uint32_t clLiveCameraPreviewAddRef(clLiveCameraPreview *self)
{
    return Fn9430E4(&self->refCount);     // +0x28, 0x009430E4
}
// ===========================================================================
// 0x008720F0 - Release: decrements the counter and destroys the object at 0.
// ===========================================================================
// @lift 008720F0
// @this none   (object is [ebp+8])
// @branches 2
// @indirect 2
uint32_t clLiveCameraPreviewRelease(clLiveCameraPreview *self)
{
    uint32_t left = Fn9430E0(&self->refCount); // +0x28, 0x009430E0
    if (left == 0 && self != nullptr) {
        clLiveCameraPreviewDestroy(self);       // 0x00871830
        --g_liveBlockCount;                     // 0x00EAF02C
        GameFreeNoCount(self);                  // 0x00943480
    }
    return left;
}
// ===========================================================================
// 0x00872130 - forwards three arguments and a format literal.
// ===========================================================================
// @lift 00872130
// @this none
// @branches 0
// @indirect 1
void clLiveCameraPreview::Helper00872130(uint32_t a, uint32_t b, uint32_t d)
{
    Fn943594(static_cast<int32_t>(a), reinterpret_cast<const void *>(0x00A13A70),
             b, d);                       // 0x00943594
}
// ===========================================================================
// 0x0084BEC0 - singleton factory: allocates 0x4001A8 bytes and constructs.
// The slot is the pointer in EDI; returns true in both paths.
// ===========================================================================
// @lift 0084BEC0
// @this none   (edi = slot)
// @branches 2
// @indirect 1
bool CreateLiveCameraPreview(clLiveCameraPreview **slot)
{
    Fn943210(0x20070, 0);                 // 0x00943210
    if (*slot == nullptr) {
        void *block = GameNew(0x4001A8);  // 0x00830CA0
        if (block == nullptr) {
            *slot = nullptr;
        } else {
            *slot = new (block) clLiveCameraPreview(); // 0x008717A0
            return true;
        }
    }
    return true;
}
}
