// ---------------------------------------------------------------------------
// clDriverMotionState_Jump.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/clDriverMotionState_Jump.h"
namespace mkdx {
    namespace crt {
void *operator_new(unsigned int size);   // 0x00830CA0
    }
// 0x0067ECD0 - singleton factory: allocate the 4-byte object and install the
// vtable. `operator new` returns null on failure and the vtable store is
// skipped in that case (the lift keeps the null check).
// @lift 0067ECD0
// @class clDriverMotionState_Jump
// @branches 1
// @indirect 0
clDriverMotionState_Jump *clDriverMotionState_Jump::Create()
{
    void *block = crt::operator_new(4);
    if (block != nullptr)
        *reinterpret_cast<void **>(block) = &g_vtable_clDriverMotionState_Jump;
    return static_cast<clDriverMotionState_Jump *>(block);
}
}
