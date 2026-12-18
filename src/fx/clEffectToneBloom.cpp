// clEffectToneBloom.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectToneBloom`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectToneBloom.h"
#include "mkdx/fx/guest/clEffectToneBloom.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00421A90 clEffectToneBloom__vtable_init_00421A90   [summarized]
// difficulty medium; lifted body 119 lines; this=esi; 2 field
// offsets; 1 branches; 2 indirect dispatches.
// direct calls: clTexture__vtable_init_00836B40, KEEP_ArrayUnwind
// guest globals: 836B40,8F8EF4,99F078,A57ABC
// Lifted body: lift/00421A90.c   facts: notes/facts/00421A90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00424260 clEffectToneBloom__dtor_delete_0099F078   [summarized]
// difficulty medium; lifted body 86 lines; this=none; 0 field
// offsets; 0 branches; 9 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00424260.c   facts: notes/facts/00424260.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00427500 clEffectToneBloom__helper_00427500   [summarized]
// difficulty easy; lifted body 43 lines; this=edi; 2 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: memset
// guest globals: -
// Lifted body: lift/00427500.c   facts: notes/facts/00427500.md
// ---------------------------------------------------------------------------
void clTexture__vtable_init_00836AD0(void *self);  // 00836AD0
void clTexture__vtable_init_00836B40(void *self);  // 00836B40
void KEEP_ArrayConstruct(void *dest, uint32_t elemSize, uint32_t count,
                         void *elemCtor, void *elemCtorArg);  // 008C6920
void KEEP_ArrayUnwind(void *dest, uint32_t elemSize, uint32_t count, void *elemDtor);  // 008C69E3
namespace {

// Release one guest sub-object: [object] is its vtable, slot 1 (byte +4) is
// invoked with the object as `this` in ECX (represented here as the first
// argument).
void destroyObject(void *object)
{
    using SlotFn = void (*)(void *self);
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<SlotFn>(vtable[1])(object);
}

} // namespace
// 004217D0 - constructor of clEffectToneBloom: stamps vtable 0x0099F078,
// builds the 30 embedded textures (single ones and arrays of 5, 6, 0x12, 4,
// 4, 2, 2, 0xC, 5 elements), initialises the bloom filter at +0x5044 and the
// scalar parameters, and clears the 0x64-byte block at +0x8. `this` on the
// stack; returns it; ret 4.
// @lift 004217D0
// @this esi   (esi = [ebp+8])
// @class clEffectToneBloom
// @branches 0
// @indirect 0
// @delegatedGlobals 0x8F902B (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
clEffectToneBloom *clEffectToneBloom__ctor_004217D0(clEffectToneBloom *self)
{
    auto textureCtor = [](uint8_t *object) {
        clTexture__vtable_init_00836AD0(object);
    };
    auto textureArray = [](uint8_t *elements, uint32_t count) {
        KEEP_ArrayConstruct(elements, 0x144, count,
                            reinterpret_cast<void *>(g_836AD0),
                            reinterpret_cast<void *>(g_836B40));
    };
    uint8_t *base = reinterpret_cast<uint8_t *>(self);

    self->vtable = reinterpret_cast<void *>(kVtableClEffectToneBloom);  // +0x0
    self->owned_child = nullptr;  // +0x4
    self->state_6C = 0;           // +0x6C
    self->state_70 = 0;           // +0x70

    textureCtor(base + 0x74);    // +0x74
    textureCtor(base + 0x1B8);   // +0x1B8
    textureArray(base + 0x2FC, 5);
    textureArray(base + 0x950, 6);
    textureArray(base + 0x10E8, 0x12);
    textureCtor(base + 0x27B0);  // +0x27B0
    textureCtor(base + 0x28F4);  // +0x28F4
    textureArray(base + 0x2A38, 4);
    textureArray(base + 0x2F48, 4);
    textureArray(base + 0x3458, 2);
    textureArray(base + 0x36E0, 2);
    textureArray(base + 0x3968, 0xC);
    textureCtor(base + 0x4898);  // +0x4898
    textureArray(base + 0x49DC, 5);

    self->state_5030 = 0;  // +0x5030
    clEffectToneBloom__helper(&self->bloom_filter_5044);  // +0x5044

    self->bloom_param_5584 = *reinterpret_cast<const float *>(&g_98BCBC);  // +0x5584
    self->bloom_param_5590 = 1.0f;  // +0x5590
    self->bloom_param_5594 = *reinterpret_cast<const float *>(&g_98BCDC);  // +0x5594
    self->bloom_param_5598 = 1.0f;  // +0x5598
    self->param_5538 = 0;  // +0x5538
    self->param_553C = 0;  // +0x553C
    self->param_5540 = 0;  // +0x5540
    self->param_5544 = 0;  // +0x5544
    self->param_5548 = 0;  // +0x5548
    self->param_554C = 0;  // +0x554C
    self->param_5550 = 0;  // +0x5550
    self->param_5554 = 0;  // +0x5554
    self->param_5558 = 0;  // +0x5558
    self->param_555C = 0;  // +0x555C
    self->param_5560 = 0;  // +0x5560
    self->param_5564 = 0;  // +0x5564
    self->param_5568 = 0;  // +0x5568
    self->param_556C = 0;  // +0x556C
    self->param_5570 = 0;  // +0x5570
    self->param_5574 = 0;  // +0x5574
    self->param_5578 = 0;  // +0x5578
    self->bloom_param_55A4 = *reinterpret_cast<const float *>(&g_992688);  // +0x55A4
    self->width_557C = 1;   // +0x557C
    self->height_5580 = 1;  // +0x5580
    self->state_5588 = 0;   // +0x5588
    self->bloom_count_559C = 4;  // +0x559C
    self->bloom_count_55A0 = 3;  // +0x55A0

    memset(base + 8, 0, 0x64);  // +0x8..+0x6C
    self->width_div4_5034 = 0;   // +0x5034
    self->height_div4_5038 = 0;  // +0x5038
    self->state_503C = 0;        // +0x503C
    self->state_5040 = 0;        // +0x5040
    self->bloom_param_558C = *reinterpret_cast<const float *>(&g_948D5C);  // +0x558C
    return self;
}
// 00427500 - initialise the 0x4F4-byte bloom filter sub-object: clear the two
// interior blocks, zero the scalar fields, clear the head block and zero the
// ten floats at +0x200 (one x87 zero stored repeatedly). `this` arrives in ECX;
// the body keeps ESI = this and EDI = ESI + 0x228 for the two memsets.
// @lift 00427500
// @this esi
// @class BloomFilter4f4
// @branches 0
// @indirect 0
void clEffectToneBloom__helper(BloomFilter4f4 *self)
{
    uint8_t *const at228 = reinterpret_cast<uint8_t *>(self) + 0x228;  // EDI
    memset(at228, 0, 0x200);           // +0x228..0x428
    memset(at228 + 0x204, 0, 0xC0);    // +0x42C..0x4EC
    self->param_4EC = 0.0f;            // +0x4EC (fldz / fstp)
    self->field_428 = 0;               // +0x428
    self->flag_4F0 = 0;                // +0x4F0
    memset(self, 0, 0x200);            // +0x0..0x200
    for (int i = 0; i < 10; ++i)       // +0x200..0x228: one x87 zero, fst chain
        self->params_200[i] = 0.0f;
}
// 00421A90 - full destructor of clEffectToneBloom (the catalog calls it a
// vtable init): releases the owned child at +0x4, dispatches the object's own
// slot 1, unwinds every embedded texture array (0x144 stride, element dtor
// 0x00836B40), destroys the single textures and finally the texture at +0x74.
// `this` on the stack; ret 4.
// @lift 00421A90
// @this esi   (esi = [ebp+8])
// @class clEffectToneBloom
// @branches 1
// @indirect 2
// @delegatedGlobals 0x8F8EF4 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
void clEffectToneBloom__dtor_00421A90(clEffectToneBloom *self)
{
    self->vtable = reinterpret_cast<void *>(kVtableClEffectToneBloom);  // +0x0

    if (self->owned_child != nullptr) {  // +0x4
        void *child = self->owned_child;
        void **vtable = *reinterpret_cast<void ***>(child);
        using ReleaseFn = void (*)(void *);
        reinterpret_cast<ReleaseFn>(vtable[2])(child);
        self->owned_child = nullptr;  // +0x4
    }

    destroyObject(self);  // 0x421AE0: call [vtable+4] on this

    auto destroyTextureArray = [](uint8_t *elements, uint32_t count) {
        KEEP_ArrayUnwind(elements, 0x144, count,
                         reinterpret_cast<void *>(g_836B40));
    };

    // Texture arrays, largest first, in the lift's order.
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x49DC, 5);
    reinterpret_cast<BloomFilter4f4 *>(&self->bloom_filter_5044)->field_428 = 0;  // +0x546C
    clTexture__vtable_init_00836B40(reinterpret_cast<uint8_t *>(self) + 0x4898);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x3968, 0xC);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x36E0, 2);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x3458, 2);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x2F48, 4);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x2A38, 4);
    clTexture__vtable_init_00836B40(reinterpret_cast<uint8_t *>(self) + 0x28F4);
    clTexture__vtable_init_00836B40(reinterpret_cast<uint8_t *>(self) + 0x27B0);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x10E8, 0x12);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x950, 6);
    destroyTextureArray(reinterpret_cast<uint8_t *>(self) + 0x2FC, 5);
    clTexture__vtable_init_00836B40(reinterpret_cast<uint8_t *>(self) + 0x1B8);
    clTexture__vtable_init_00836B40(reinterpret_cast<uint8_t *>(self) + 0x74);
}
// 00424260 - release the tone-bloom subordinate objects in address order:
// the two single objects at +0x74 and +0x1B8, four pairs from +0x2A38
// (stride 0x144, second of each pair +0x510), two pairs from +0x3458 (second
// +0x288), five at +0x49DC, five at +0x2FC, twelve at +0x3968, and the object
// at +0x4898 as a tail call. `this` in ECX (moved to EBX).
// @lift 00424260
// @this ebx   (ebx = ecx)
// @class clEffectToneBloom
// @branches 5
// @indirect 9
void clEffectToneBloom__destroy_children_00424260(clEffectToneBloom *self)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(self);

    destroyObject(base + 0x74);   // +0x74
    destroyObject(base + 0x1B8);  // +0x1B8

    uint8_t *cursor = base + 0x2F48;
    for (int i = 0; i < 4; ++i) {
        destroyObject(cursor - 0x510);  // +0x2A38 + i*0x144
        destroyObject(cursor);          // +0x2F48 + i*0x144
        cursor += 0x144;
    }

    cursor = base + 0x36E0;
    for (int i = 0; i < 2; ++i) {
        destroyObject(cursor - 0x288);  // +0x3458 + i*0x144
        destroyObject(cursor);          // +0x36E0 + i*0x144
        cursor += 0x144;
    }

    cursor = base + 0x49DC;
    for (int i = 0; i < 5; ++i) {
        destroyObject(cursor);
        cursor += 0x144;
    }

    cursor = base + 0x2FC;
    for (int i = 0; i < 5; ++i) {
        destroyObject(cursor);
        cursor += 0x144;
    }

    cursor = base + 0x3968;
    for (int i = 0; i < 12; ++i) {
        destroyObject(cursor);
        cursor += 0x144;
    }

    destroyObject(base + 0x4898);  // +0x4898 (tail call in the lift)
}
}
#include <cstring>
