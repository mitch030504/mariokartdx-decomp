// ---------------------------------------------------------------------------
// MotionBlur.cpp - reconstructed from the lift (see MotionBlur.h).
// ---------------------------------------------------------------------------
#include "mkdx/shape/MotionBlur.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// @lift 0089CDC0
// @class MotionBlur
// @branches 4
// @indirect 4
// @this esi   (non-standard ABI: the object is already in ESI at entry)
// Releases the four owned members. The block at +0x14 is an allocation with a
// 0x10-byte header: its size is subtracted from g_shapeBytes and it is
// returned to g_shapeAllocator. +0x04 and +0x08/+0x0C go through the second
// allocator's virtual interface.
MotionBlur::~MotionBlur()
{
    if (field14 != 0) {
        g_shapeBytes -= *reinterpret_cast<uint32_t *>(field14 - 0x10);
        g_shapeAllocator->Release(reinterpret_cast<void *>(field14 - 0x10), 0);
    }
    if (field04 != 0)
        g_shapePool->Release();
    if (field08 != 0)
        g_shapePool->Slot14();
    if (field0C != 0)
        g_shapePool->Slot14();
}
// @lift 0089CE30
// @class MotionBlur
// @branches 1
// @indirect 1
// @this esi   (ESI = ECX at entry)
// Scalar deleting destructor (vtable 0x00A1659C): catalog called it
// "vtable_init", but the body runs the destructor and optionally frees.
MotionBlur *MotionBlur::Delete(bool flag)
{
    this->~MotionBlur();
    if (flag & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
}
