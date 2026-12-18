// ---------------------------------------------------------------------------
// clSequenceCourseSelect.cpp - course select sequence (selector 25) from the
// lift. The destructor chains into the menu-net helper release, consistent
// with the RTTI base clSequenceMenuNetBase; the class is modelled flat.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x007620C0 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 007620C0
// @this esi   (esi = ecx at entry)
// @class clSequenceCourseSelect
// @branches 1
// @indirect 1
clSequenceCourseSelect *clSequenceCourseSelect::Release(bool deleteThis)
{
    this->~clSequenceCourseSelect();                       // 0x007620F0
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x007620F0 - destructor body: releases +0x30, the menu-net helper at +0x2C
// and the state object at +0x28 (clearing [0xEAEE74]), then restores the base
// vtable.
// @lift 007620F0
// @this esi   (esi = ecx at entry)
// @class clSequenceCourseSelect
// @branches 3
// @indirect 2
clSequenceCourseSelect::~clSequenceCourseSelect()
{
    if (field30 != nullptr) {                              // +0x30
        static_cast<Releasable *>(field30)->Release(true); // vtable slot 0
        field30 = nullptr;
    }
    if (field2C != nullptr) {                              // +0x2C
        ReleaseSequenceNetSlots(field2C);                   // 0x00765BA0
        field2C = nullptr;
    }
    if (field28 != nullptr) {                              // +0x28
        --g_liveBlockCount;
        g_sequenceNetState = nullptr;                      // 0x00EAEE74
        ::operator delete(field28);
        field28 = nullptr;
    }
}
// 0x00762190 - builds the 0x1A8-byte object at +0x30 (ctor 0x007DFAF0).
// @lift 00762190
// @this esi   (esi = ecx at entry)
// @class clSequenceCourseSelect
// @branches 1
// @indirect 0
void clSequenceCourseSelect::Init()
{
    void *memory = AllocGuestBlock(0x1A8);                  // 0x00830CA0
    field30 = memory != nullptr                            // +0x30
        ? ConstructCourseSelectObject(memory)              // 0x007DFAF0
        : nullptr;
}
}
