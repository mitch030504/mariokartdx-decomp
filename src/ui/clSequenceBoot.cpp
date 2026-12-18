// ---------------------------------------------------------------------------
// clSequenceBoot.cpp - boot sequence members of B19-ui, from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBoot.h"
namespace mkdx {
// 0x0075E8A0 - MSVC scalar deleting destructor (vtable slot 0). It runs the
// sequence's Leave (slot 2), restores the base vtable, then frees when the
// flag byte has bit 0.
// @lift 0075E8A0
// @this esi   (esi = ecx at entry)
// @class clSequenceBoot
// @branches 1
// @indirect 1
clSequenceBoot *clSequenceBoot::Release(bool deleteThis)
{
    Leave();                                        // 0x0075E9C0
    if (deleteThis & 1) {
        --g_liveBlockCount;                         // 0x00EAF02C
        ::operator delete(this);                    // [0x00943480]
    }
    return this;
}
}
