// ---------------------------------------------------------------------------
// vfx_matrix_batch_kernel.cpp - group vfx_matrix_batch_kernel (3 functions)
// ---------------------------------------------------------------------------
#include "vfx_matrix_batch_kernel.h"
#include <cstdint>
namespace mkdx {
// 0x005DA920 - this in EAX, selector on the stack; returns the sub-object at
// +0x39C when the selector is zero and at +0x3D4 otherwise.
// @lift 005DA920
// @this eax
// @class VfxMatrixBatch
// @branches 1
// @indirect 0
void *VfxMatrixBatch::SlotA(int selector)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(this);
    return selector == 0 ? base + 0x39C : base + 0x3D4;
}
// 0x005DAA50 - same shape, pair 0x314 / 0x34C.
// @lift 005DAA50
// @this eax
// @class VfxMatrixBatch
// @branches 1
// @indirect 0
void *VfxMatrixBatch::SlotB(int selector)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(this);
    return selector == 0 ? base + 0x314 : base + 0x34C;
}
// 0x005DBAC0 - same shape, pair 0x33C / 0x374.
// @lift 005DBAC0
// @this eax
// @class VfxMatrixBatch
// @branches 1
// @indirect 0
void *VfxMatrixBatch::SlotC(int selector)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(this);
    return selector == 0 ? base + 0x33C : base + 0x374;
}
}
