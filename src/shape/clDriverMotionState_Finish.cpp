// ---------------------------------------------------------------------------
// clDriverMotionState_Finish.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/clDriverMotionState_Finish.h"
namespace mkdx {
    namespace crt {
void *operator_new(unsigned int size);   // 0x00830CA0
    }
// 0x0067E3F0 - singleton factory: allocate the 4-byte object and install the
// vtable. `operator new` returns null on failure and the vtable store is
// skipped in that case (the lift keeps the null check).
// @lift 0067E3F0
// @class clDriverMotionState_Finish
// @branches 1
// @indirect 0
clDriverMotionState_Finish *clDriverMotionState_Finish::Create()
{
    void *block = crt::operator_new(4);
    if (block != nullptr)
        *reinterpret_cast<void **>(block) = &g_vtable_clDriverMotionState_Finish;
    return static_cast<clDriverMotionState_Finish *>(block);
}
}
