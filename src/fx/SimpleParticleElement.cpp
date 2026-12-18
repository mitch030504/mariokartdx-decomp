// SimpleParticleElement.cpp - fx batch B14-fx continuation (cont-particles),
// group `SimpleParticleElement`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/SimpleParticleElement.h"
#include "mkdx/fx/guest/SimpleParticleElement.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0089ECA0 SimpleParticleElement__vtable_init_0089ECA0   [summarized]
// difficulty medium; lifted body 185 lines; this=eax; 36 field
// offsets; 6 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: A1655C,EC2AF4,EC2B28,EC2B50
// Lifted body: lift/0089ECA0.c   facts: notes/facts/0089ECA0.md
// ---------------------------------------------------------------------------
namespace {

// Same 0x2C-byte element layout as 0x0089EA70, with vtable 0x00A1655C.
void initElement(uint8_t *element, void *vtable, uint32_t value, uint32_t tail, float f)
{
    uint32_t *dwords = reinterpret_cast<uint32_t *>(element);
    dwords[0] = reinterpret_cast<uintptr_t>(vtable);
    for (int i = 1; i <= 5; ++i)
        dwords[i] = 0;
    dwords[6] = value;  // +0x18
    dwords[7] = 0;     // +0x1C
    dwords[8] = 0;     // +0x20
    *reinterpret_cast<float *>(element + 0x24) = f;  // +0x24
    dwords[10] = tail;  // +0x28
}

} // namespace
// 0089ECA0 - identical in shape to 0x0089EA70 (ParticleElement): allocate
// count*0x2C*groups + 0x10 bytes, keep the block at +0x6C and the stride at
// +0x70, initialise three elements per 0xB0 group plus the 0x2C-stride tail.
// Only the owner offsets and the element vtable (0x00A1655C) differ.
// Returns false when the allocation fails. ret 4.
// @lift 0089ECA0
// @this edi
// @class SimpleParticleElementOwner
// @branches 12
// @indirect 1
bool SimpleParticleElement__ctor(SimpleParticleElementOwner *self, uint32_t count)
{
    const uint32_t stride = count * 0x2C;
    self->stride_70 = stride;  // +0x70
    const uint32_t groups = g_EC2AF4;
    const uint32_t bytes = stride * groups;

    uint8_t *block = nullptr;
    if (static_cast<int32_t>(bytes) > 0) {
        void *allocator = reinterpret_cast<void *>(g_EC2B50);
        void **vtable = *reinterpret_cast<void ***>(allocator);
        using AllocFn = void *(*)(void *, uint32_t, uint32_t);
        uint8_t *raw = static_cast<uint8_t *>(
            reinterpret_cast<AllocFn>(vtable[1])(allocator, bytes + 0x10, 0));
        if (raw != nullptr) {
            *reinterpret_cast<uint32_t *>(raw) = bytes;
            *reinterpret_cast<uint32_t *>(raw + 4) = 0;
            g_EC2B28 += bytes;
            block = raw + 0x10;
        }
    }
    if (block == nullptr)
        return false;

    uint32_t remaining = groups * count;
    self->elements_6C = block;  // +0x6C

    void *const vtable = reinterpret_cast<void *>(g_A1655C);
    if (remaining >= 4) {
        const uint32_t fourGroups = (remaining - 4) / 4 + 1;
        const uint32_t handled = fourGroups * 4;
        uint8_t *slot = block;
        uint8_t *cursor = block + 0x34;
        for (uint32_t i = fourGroups; i != 0; --i) {
            initElement(slot, vtable, 3, *reinterpret_cast<uint32_t *>(self->shared_08), 0.0f);
            initElement(cursor - 8, vtable, 3, *reinterpret_cast<uint32_t *>(self->shared_08), 0.0f);
            initElement(cursor + 0x24, vtable, 3, *reinterpret_cast<uint32_t *>(self->shared_08), 0.0f);
            slot += 0xB0;
            cursor += 0xB0;
        }
        uint32_t tail = remaining - handled;
        cursor = slot + 8;
        while (tail != 0) {
            initElement(cursor - 8, vtable, 3, *reinterpret_cast<uint32_t *>(self->shared_08), 0.0f);
            cursor += 0x2C;
            --tail;
        }
    }
    return true;
}
}
