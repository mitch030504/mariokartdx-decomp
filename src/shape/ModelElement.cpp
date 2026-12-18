// ---------------------------------------------------------------------------
// ModelElement.cpp - reconstructed from the lift (see ModelElement.h).
// ---------------------------------------------------------------------------
#include "mkdx/shape/ModelElement.h"
#include "mkdx/shape/MotionBlur.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// One 0x30-byte sub-object as the lift initialises it three times per element:
// vtable 0x00A1654C at +0x00, zeros through +0x24, the owner's field08 at
// +0x20, and the element counter at +0x10.
static void constructSub(uint8_t *sub, uint32_t owner)
{
    *reinterpret_cast<uint32_t *>(sub + 0x04) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x08) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x0C) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x10) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x14) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x18) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x1C) = 0;
    *reinterpret_cast<uint32_t *>(sub + 0x20) = owner;
    *reinterpret_cast<uint32_t *>(sub + 0x00) = 0x00A1654C;
}
// @lift 0089F080
// @class ModelElement
// @branches 12
// @indirect 1
// @this edi   (the object arrives in EDI; count at [ebp+8])
// Allocates and constructs the element array. The allocation is
// count*0x30*g_modelStride bytes plus a 0x10-byte header; the header keeps the
// size and a link field, and g_shapeBytes is charged for it. The array holds
// g_modelStride*count elements of 0xC0 bytes; each element initialises three
// 0x28-byte sub-objects with vtable 0x00A1654C.
bool ModelElement::Build(uint32_t count)
{
    const uint32_t elementBytes = count * 3 * 0x10;      // count * 0x30
    field74 = elementBytes;
    const int32_t total = static_cast<int32_t>(elementBytes) * static_cast<int32_t>(g_modelStride);
    if (total <= 0)
        return false;

    ShapeAllocator *allocator = g_shapeAllocator;
    uint8_t *block = static_cast<uint8_t *>(allocator->Allocate(total + 0x10, 0));
    if (block == nullptr)
        return false;

    *reinterpret_cast<uint32_t *>(block) = total;
    *reinterpret_cast<uint32_t *>(block + 4) = 0;
    g_shapeBytes += total;
    block += 0x10;

    field70 = block;
    uint32_t elements = g_modelStride * count;
    if (elements >= 4) {
        uint32_t batches = ((elements - 4) >> 2) + 1;
        batches *= 4;
        uint8_t *p = field70;
        for (uint32_t i = 0; i < batches; ++i) {
            constructSub(p - 0x34, field08);
            constructSub(p - 0x04, field08);
            constructSub(p + 0x2C, field08);
            p += 0xC0;
        }
        elements -= batches;
    }
    // Remainder: 0x30-byte sub-objects for the last elements.
    uint8_t *p = field70 + (g_modelStride * count - elements) * 0xC0;
    for (uint32_t i = 0; i < elements; ++i) {
        constructSub(p, field08);
        p += 0x30;
    }
    return true;
}
}
