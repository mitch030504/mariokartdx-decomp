// ParticleElement.cpp - fx batch B14-fx continuation (cont-particles),
// group `ParticleElement`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/ParticleElement.h"
#include "mkdx/fx/guest/ParticleElement.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0089EA70 ParticleElement__vtable_init_0089EA70   [summarized]
// difficulty medium; lifted body 185 lines; this=eax; 36 field
// offsets; 6 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: A1652C,EC2AF4,EC2B28,EC2B50
// Lifted body: lift/0089EA70.c   facts: notes/facts/0089EA70.md
// ---------------------------------------------------------------------------
namespace {

// The 0x2C-byte element initialised by 0x0089EA70: vtable (0x00A1652C),
// five zero dwords, a value, two zeros, a float and a final dword.
void initElement(uint8_t *element, void *vtable, uint32_t value, uint32_t tail, float f)
{
    uint32_t *dwords = reinterpret_cast<uint32_t *>(element);
    dwords[0] = reinterpret_cast<uintptr_t>(vtable);
    for (int i = 1; i <= 5; ++i)  // +0x04..+0x18 exclusive of the value slot
        dwords[i] = 0;
    dwords[6] = value;  // +0x18
    dwords[7] = 0;     // +0x1C
    dwords[8] = 0;     // +0x20
    *reinterpret_cast<float *>(element + 0x24) = f;  // +0x24
    dwords[10] = tail;  // +0x28
}

} // namespace
// 0089EA70 - construct an array of 0x2C-byte elements for `count` * N groups:
// allocate count*0x2C*groups + 0x10 bytes through the global allocator
// (header stores the payload size and a zero, payload charged to
// [0xEC2B28]), keep the block at +0x70 and the per-count stride at +0x74,
// then initialise elements: every 4-element group of 0xB0 bytes gets three
// elements at +0, +0x2C, +0x58 from a 4-group stride, and the tail elements
// from +0xB0*4-groups are initialised one per 0x2C while the remainder lasts.
// Returns false when the allocation fails. ret 4.
// @lift 0089EA70
// @this edi
// @class ParticleElementOwner
// @branches 12
// @indirect 1
bool ParticleElement__ctor(ParticleElementOwner *self, uint32_t count)
{
    const uint32_t stride = count * 0x2C;
    self->stride_74 = stride;  // +0x74
    const uint32_t groups = g_EC2AF4;
    const uint32_t bytes = stride * groups;

    uint8_t *block = nullptr;
    if (static_cast<int32_t>(bytes) > 0) {
        // Allocator singleton [0xEC2B50], vtable slot 1: allocate(bytes+0x10, 0).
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
    self->elements_70 = block;  // +0x70

    void *const vtable = reinterpret_cast<void *>(g_A1652C);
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
