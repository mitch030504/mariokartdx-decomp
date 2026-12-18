// ---------------------------------------------------------------------------
// clSequenceCourseMirrorSelect.cpp - course-mirror selector
// (RTTI clSequenceCourseMirrorSelect).  The ctor is not in this chunk.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x00765BA0: releases the 8-byte net-slot helper.
void ReleaseSequenceNetSlots(SequenceNetSlots *slots);
// 0x007DEF60: ctor of the 0x184-byte scene stored at +0x30.
void *ConstructCourseMirrorSelectObject(void *object);
// @lift 00761F80
// @this esi
// @class clSequenceCourseMirrorSelect
// @branches 1
// @indirect 1
void clSequenceCourseMirrorSelect::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    this->~clSequenceCourseMirrorSelect();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00761FB0
// @this esi
// @class clSequenceCourseMirrorSelect
// @branches 3
// @indirect 2
clSequenceCourseMirrorSelect::~clSequenceCourseMirrorSelect()
{
    // Own vtable 0x009F53B0, then the menu-net base vtable 0x009F5948
    // (implicit in C++).
    if (field_30) {
        static_cast<ReleasableDestroy *>(field_30)->destroy(1);
        field_30 = nullptr;
    }
    if (slots_2C) {
        ReleaseSequenceNetSlots(slots_2C);
        slots_2C = nullptr;
    }
    if (field_28) {
        --g_crtBlockCount;
        g_netState = nullptr;
        FreeGuestBlock(field_28);
        field_28 = nullptr;
    }
}
// @lift 00762050
// @this esi
// @class clSequenceCourseMirrorSelect
// @branches 1
// @indirect 0
void clSequenceCourseMirrorSelect::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    void *object = AllocGuestBlock(0x184);
    if (object)
        field_30 = ConstructCourseMirrorSelectObject(object);
    else
        field_30 = nullptr;
}
// @lift 00767E70
// @this esi
// @class clSequenceCourseMirrorSelect
// @branches 1
// @indirect 1
void clSequenceCourseMirrorSelect::ReleaseScene()
{
    if (field_30) {
        static_cast<ReleasableDestroy *>(field_30)->destroy(1);
        field_30 = nullptr;
    }
}
}
