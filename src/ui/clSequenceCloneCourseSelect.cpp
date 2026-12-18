// ---------------------------------------------------------------------------
// clSequenceCloneCourseSelect.cpp - clone course-select sequence (vtable
// 0x009F5044): destructor body and Init. The symbol map labels them
// dtor/dtor_delete; the lift shows the opposite (Release / Init).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/ui_externs.h"
namespace mkdx {
// 0x0075FFA0 - destructor body: release +0x28 through slot 0, restore the
// clSequenceBase vtable, then free when the flag byte has bit 0.
// @lift 0075FFA0
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneCourseSelect
// @branches 2
// @indirect 2
clSequenceCloneCourseSelect *clSequenceCloneCourseSelect::Release(bool deleteThis)
{
    if (field28 != nullptr) {                      // +0x28
        void *object = field28;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        field28 = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x00760020 - Init: allocate and construct the 0x180-byte object at +0x28.
// @lift 00760020
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneCourseSelect
// @branches 1
// @indirect 0
void clSequenceCloneCourseSelect::Init()
{
    void *memory = AllocGuestBlock(0x180);          // 0x00830CA0
    field28 = memory != nullptr                    // +0x28
        ? ConstructCloneCourseSelectObject(memory) // 0x007DBFF0
        : nullptr;
}
}
