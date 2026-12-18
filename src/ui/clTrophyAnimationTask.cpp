// ---------------------------------------------------------------------------
// clTrophyAnimationTask.cpp - trophy animation task members.
//
// Reconstructed in chunk 3: the state-record copy, the name getter, the
// deleting destructor and two poll helpers.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTrophyAnimationTask.h"
#include <cstring>
namespace mkdx {
void assign(void *buffer, const char *text);       // 0x00833670
void UpdateTrophyParts(void *part, uint32_t a, uint32_t b); // 0x00725270
// 0x0068ED40 - copies the 0x66-byte state record (field by field in the lift;
// the ranges are contiguous, so one copy is equivalent).
// @lift 0068ED40
// @this none   (source in ECX, destination in EAX)
// @class clTrophyAnimationTask
// @branches 0
// @indirect 0
void CopyTrophyState(void *destination, const void *source)
{
    std::memcpy(destination, source, 0x66);
}
// 0x00724350 - name getter: lazily assigns the literal at 0x009EEEA0 into the
// buffer at +0x1C; returns the heap pointer when the capacity at +0x30 is
// >= 0x10, else the inline buffer.
// @lift 00724350
// @this edi
// @class clTrophyAnimationTask
// @branches 2
// @indirect 0
// @extra 0x1C (the buffer is addressed with lea)
const char *clTrophyAnimationTask::Name()
{
    if (nameSize == 0)                 // +0x2C
        assign(nameBuffer, kTrophyTaskName); // 0x00833670
    return nameCapacity >= 0x10        // +0x30
        ? *reinterpret_cast<const char **>(nameBuffer)
        : nameBuffer;
}
// 0x00724510 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00724510
// @this esi   (esi = ecx at entry)
// @class clTrophyAnimationTask
// @branches 1
// @indirect 1
clTrophyAnimationTask *clTrophyAnimationTask::Release(bool deleteThis)
{
    this->~clTrophyAnimationTask();    // 0x00724560
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x00724CE0 - poll helper: when +0xF0 is set, updates the +0x7C part with the
// +0x118/+0x11C values, then asks the +0x108 object's slot 8; if that reports
// zero, asks slot 7 and sets +0x114 when it reports non-zero.
// @lift 00724CE0
// @this esi   (custom ABI: object in esi)
// @class clTrophyAnimationTask
// @branches 5
// @indirect 2
void clTrophyAnimationTask::PollState()
{
    if (fieldF0 == 0)                 // +0xF0
        return;
    UpdateTrophyParts(reinterpret_cast<uint8_t *>(this) + 0x7C, field118, field11C); // 0x00725270
    void *object = *reinterpret_cast<void **>(field108); // +0x108
    if (object == nullptr)
        return;
    if (CallVtableSlotBool(object, 8)) // [vtable+0x20]
        return;
    if (!CallVtableSlotBool(object, 7)) // [vtable+0x1C]
        return;
    field114 = 1;                     // +0x114
}
// 0x00725400 - panel helper: when +0x74 is set and +0x78 is clear, drives the
// embedded +0x58 object; if it reports 2 or 4 and +0x88 is clear, starts the
// next animation and marks +0x88.
// @lift 00725400
// @this edi   (custom ABI: object in edi)
// @class clTrophyAnimationTask
// @branches 5
// @indirect 2
void clTrophyAnimationTask::CheckPanel()
{
    if (field74 == 0)                 // +0x74
        return;
    if (field78 != 0)                 // +0x78
        return;
    uint8_t result = (uint8_t)CallVtableSlot(&field58, 8); // +0x58, [vtable+0x20]
    if (result != 2 && result != 4)
        return;
    if (field88 != 0)                 // +0x88
        return;
    CallVtableSlot2(&field58, 5, 0x15360118, 1); // [vtable+0x14]
    field88 = 1;                      // +0x88
}
}
