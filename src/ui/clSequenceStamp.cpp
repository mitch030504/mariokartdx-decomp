// ---------------------------------------------------------------------------
// clSequenceStamp.cpp - stamp selector (RTTI clSequenceStamp, vtable 0x009F5C54)
// The ctor 0x00767BE0 is reconstructed with the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x007F50A0: ctor of the 0x130-byte stamp scene; returns the object.
void *ConstructStampObject(void *block, int32_t stampId);
// @lift 00767C20
// @this esi
// @class clSequenceStamp
// @branches 2
// @indirect 2
void clSequenceStamp::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    if (field_28) {
        static_cast<ReleasableDestroy *>(field_28)->destroy(1);
        field_28 = nullptr;
    }
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00767CA0
// @this esi
// @class clSequenceStamp
// @branches 1
// @indirect 0
void clSequenceStamp::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    void *scene = AllocGuestBlock(0x130);
    if (scene)
        field_28 = ConstructStampObject(scene, stampId_2C);
    else
        field_28 = nullptr;
}
}
