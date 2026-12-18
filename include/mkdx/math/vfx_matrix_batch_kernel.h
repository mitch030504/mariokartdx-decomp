// ---------------------------------------------------------------------------
// vfx_matrix_batch_kernel.h - slot accessors of the vfx matrix batch object
// (group vfx_matrix_batch_kernel, 3 functions)
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

// The three accessors are the same shape: `this` in EAX, one selector
// argument, and the result is this + (selector ? A : B). They are grouped
// together by the partition, so A/B pairs are listed per function.
class VfxMatrixBatch {
public:
    void *SlotA(int selector);   // 0x005DA920  (0x39C / 0x3D4)
    void *SlotB(int selector);   // 0x005DAA50  (0x314 / 0x34C)
    void *SlotC(int selector);   // 0x005DBAC0  (0x33C / 0x374)
};

} // namespace mkdx
