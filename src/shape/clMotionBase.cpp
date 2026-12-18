// ---------------------------------------------------------------------------
// clMotionBase.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/Common.h"
#include "mkdx/shape/clMotionBase.h"
namespace mkdx {
// 0x00855D80 - MSVC scalar deleting destructor (trivial destructor body: the
// vtable is the only thing the destructor touches).
// @lift 00855D80
// @this esi   (esi = ecx at entry)
// @class clMotionBase
// @branches 1
// @indirect 1
clMotionBase *clMotionBase::Release(bool deleteThis)
{
    *reinterpret_cast<void **>(this) = &g_vtable_clMotionBase;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(this);
    }
    return this;
}
}
