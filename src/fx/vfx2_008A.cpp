// vfx2_008A.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 008A range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include <cstring>
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 008A87B0 vfx_param_block_reset   [reconstructed]
// This in EDI. Evaluates the registry object [0xEC337C] through its vtable
// slot 0xE4 with three output buffers (a dword result, four zeroed floats and
// a 0x44-byte block). When the result object is non-null it is offered the
// block through slot 0x1C and finally released through slot 8. The two dwords
// the evaluator left at block+0x24/+0x28 are then passed to 008A75D0 (EAX =
// first, ECX = second), the +0x1FC flag is set and its result stored at +0x200.
// @lift 008A87B0
// @this edi
// @class VfxParamBlock
// @branches 2
// @indirect 3
void vfx_param_block_reset(VfxParamBlock *self)
{
    const uint32_t cookie = static_cast<uint32_t>(g_A57ABC) ^      // 0xA57ABC
                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));

    uint8_t block_50[0x44];                    // [ebp-0x50]
    std::memset(block_50, 0, sizeof block_50);
    uint32_t result_54 = 0;                     // [ebp-0x54]
    float zeros_58[4] = {0.0f, 0.0f, 0.0f, 0.0f};  // [ebp-0x64..-0x58]

    void *registry = reinterpret_cast<void *>(g_EC337C);  // 0xEC337C
    void **registry_vtable = *reinterpret_cast<void ***>(registry);
    using EvalFn = uint32_t (*)(void *, void *, void *, uint32_t);
    EvalFn eval = reinterpret_cast<EvalFn>(registry_vtable[0xE4 / 4]);
    uint32_t object = eval(registry, &result_54, zeros_58, 0);

    if (object) {
        void **vtable = *reinterpret_cast<void ***>(object);
        using OfferFn = void (*)(void *, void *);
        reinterpret_cast<OfferFn>(vtable[0x1C / 4])(reinterpret_cast<void *>(object),
                                                    block_50);
        object = result_54;
    }

    uint32_t arg_eax = *reinterpret_cast<uint32_t *>(block_50 + 0x24);  // [ebp-0x2C]
    uint32_t arg_ecx = *reinterpret_cast<uint32_t *>(block_50 + 0x28);  // [ebp-0x28]

    if (object) {
        void **vtable = *reinterpret_cast<void ***>(object);
        using ReleaseFn = void (*)(void *);
        reinterpret_cast<ReleaseFn>(vtable[8 / 4])(reinterpret_cast<void *>(object));
    }

    self->flag_1FC = 1;                        // +0x1FC
    self->field_200 = guest::vfx__helper_008A75D0(arg_eax, arg_ecx);  // +0x200

    guest::KEEP_security_check_cookie(
        cookie ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
}
// ---------------------------------------------------------------------------
// 008A3F60 vfx__helper_008A3F60   [reconstructed]
// One argument ([ebp+8], ret 4) owning a block at +0x04. First every non-null
// element of the block's array (block+0x04, count block+0x08) whose +0x04
// pointer is set is passed to 008A3DF0. Then the list at block+0x0C is sorted
// by 008A42F0 (begin, end, count, owner) and compacted: starting at index 1,
// each candidate is compared by its +0x20 key with the entry kept so far;
// equal keys fold the kept entry's +0x14 value into its +0x10 accumulator and
// bump its +0x1C counter, a different key appends the candidate after the
// kept run and it becomes the new kept entry. The compacted count is written
// back to list+0x08.
// @lift 008A3F60
// @this eax
// @class VfxHashBucketEntry
// @branches 9
// @indirect 0
void vfx__helper_008A3F60(VfxBucketOwner *owner)
{
    VfxHashBucketEntry *bucket =
        reinterpret_cast<VfxHashBucketEntry *>(owner->bucket_04);  // +0x04
    uint32_t *entries = reinterpret_cast<uint32_t *>(bucket->field_04);
    if (!entries)
        return;

    int32_t count = bucket->count_08;
    for (int32_t i = 0; i < count; ++i) {
        uint8_t *element = reinterpret_cast<uint8_t *>(entries[i]);
        if (element && *reinterpret_cast<uint32_t *>(element + 0x4))
            guest::vfx__helper_008A3DF0(element);
    }

    uint32_t *list = *reinterpret_cast<uint32_t **>(
        reinterpret_cast<uint8_t *>(bucket->field_04) + 0xC);
    int32_t list_count = static_cast<int32_t>(list[2]);  // +0x08
    if (list_count <= 1)
        return;

    uint32_t *array = *reinterpret_cast<uint32_t **>(list + 1);  // +0x04
    guest::sort_objects_b(array, array + list_count, list_count, owner);  // 008A42F0

    VfxHashBucketEntry *current =
        reinterpret_cast<VfxHashBucketEntry *>(array[0]);
    uint32_t written = 0;                        // [ebp+8] reused as index
    for (int32_t i = 1; i < list_count; ++i) {
        VfxHashBucketEntry *candidate =
            reinterpret_cast<VfxHashBucketEntry *>(array[i]);
        if (current->key_20 == candidate->key_20) {  // +0x20
            uint32_t delta = current->field_14;  // +0x14
            ++current->field_1C;               // +0x1C
            current->field_10 += delta;         // +0x10
        } else {
            ++written;
            array[written] = reinterpret_cast<uint32_t>(candidate);
            current = candidate;
        }
    }
    list[2] = written + 1;                       // +0x08
}
}
