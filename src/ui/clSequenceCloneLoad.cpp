// ---------------------------------------------------------------------------
// clSequenceCloneLoad.cpp - clone-load selector (RTTI clSequenceCloneLoad).
// The ctor 0x007600D0 is reconstructed with the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x00781720: ctor of the 0x108-byte object stored at +0x28.
void *ConstructCloneLoadObject(void *object);
// 0x00854E70: screen-label wrapper (x, y, text).
void AppendScreenLabel(int x, int y, const char *text);
// @lift 00760110
// @this esi
// @class clSequenceCloneLoad
// @branches 2
// @indirect 2
void clSequenceCloneLoad::Release(int freeFlag)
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
// @lift 00760190
// @this esi
// @class clSequenceCloneLoad
// @branches 2
// @indirect 0
void clSequenceCloneLoad::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    void *object = AllocGuestBlock(0x108);
    if (object)
        ConstructCloneLoadObject(object);
    else
        object = nullptr;
    field_28 = object;
    // [0xEC2A0C] is the card service (docs/plans/re/card-progression.md).
    uint8_t *cardService = *reinterpret_cast<uint8_t **>(0x00EC2A0C);
    if (cardService)
        *reinterpret_cast<int32_t *>(cardService + 0xEE0) = 0;
}
// @lift 00760210
// @this ecx
// @class clSequenceCloneLoad
// @branches 0
// @indirect 1
void clSequenceCloneLoad::Update()
{
    // Handler table indexed by +0x34; the lift dispatches the entry.
    void (*handler)() = reinterpret_cast<void (**)()>(0x00A7A170)[field_34];
    handler();
    AppendScreenLabel(0x14, 0x64, reinterpret_cast<const char *>(0x009F50FC));
}
}
