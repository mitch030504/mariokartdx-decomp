// ---------------------------------------------------------------------------
// clQRPopupAnimation.cpp - destructor body, deleting destructor and predicate.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clQRPopupAnimation.h"
namespace mkdx {
// 0x007AC410 - destructor body. Destroys the four sub-objects; the original
// re-stamps vtable 0x009FACB4 first and 0x009DAB14 before the last call.
// Original ABI: this on the stack (`ret 4`).
// @lift 007AC410
// @this esi   (esi = [ebp+8])
// @class clQRPopupAnimation
// @branches 0
// @indirect 0
// @extra 0x0C,0x84,0x90,0x98 (sub-objects reached with lea)
clQRPopupAnimation::~clQRPopupAnimation()
{
    ReleasePopupHolder(&holder98);          // 0x00606C50
    ReleasePopupHolder(&holder90);          // 0x00606C50
    ReleasePopupPart84(sub84);              // 0x0060D900
    ReleasePopupPart0C(sub0C);              // 0x00402CD0
}
// 0x007AC3E0 - MSVC scalar deleting destructor (slot 0). Runs the destructor
// body, then frees the object when the delete flag bit 0 is set.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 007AC3E0
// @this esi   (esi = ecx at entry)
// @class clQRPopupAnimation
// @branches 1
// @indirect 1   (free through [0x943480])
// @delegatedGlobals 0x943480
clQRPopupAnimation *clQRPopupAnimation::Release(bool deleteThis)
{
    this->~clQRPopupAnimation();           // 0x007AC410
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x007AC530 - vtable slot 2. True when the +0x80 flag is set and the node at
// +0x90 reports done and the node at +0x98 (when present) reports done.
// LIKELY: the exact role of the predicate (advance/quit gate) is not
// established; the structure is exact.
// @lift 007AC530
// @this esi
// @class clQRPopupAnimation
// @branches 4
// @indirect 2
bool clQRPopupAnimation::IsReady()
{
    if (flag80 == 0)                       // +0x80
        return false;
    if (!holder90.object->IsDone())         // +0x90, slot 1
        return false;
    if (holder98.object == nullptr)         // +0x98
        return true;
    if (holder98.object->IsDone())          // slot 1
        return true;
    return false;
}
}
