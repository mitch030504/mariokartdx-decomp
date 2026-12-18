// vfx_cont_005C_005E.cpp - B14-fx continuation, group `vfx`.
// Functions in the 005C/005E range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005CC6E0 render_list_node_b_005CC6E0   [reconstructed]
// Fills one render record from two source objects and registers it in the
// owner reached through arg+0x148 (array +0x04, used count +0x08).
// Custom ABI: EAX = record, ECX = source A, [ebp+8] = value, [ebp+0xC] =
// source B, [ebp+0x10] = owner holder.
// @lift 005CC6E0
// @this eax
// @class VfxRenderOut
// @branches 1
// @indirect 0
void render_list_node_b_005CC6E0(VfxRenderOut *out, uint32_t arg_08,
                                 VfxRenderSrc *src_0C, VfxRenderSrc *src_ECX,
                                 VfxOwnerHolder *holder_10)
{
    out->field_04 = src_ECX->field_04;           // +0x04
    out->field_08 = src_0C->field_04;            // +0x08
    out->field_24 = 0;                           // +0x24, fstp 0.0f
    out->field_1C = arg_08;                      // +0x1C
    out->field_10 = arg_08;                      // +0x10
    out->field_0C = src_0C->field_00;            // +0x0C
    out->field_18 = 3;                           // +0x18
    out->field_14 = 1;                           // +0x14
    out->field_20 = src_ECX->field_0C;           // +0x20

    VfxRecordOwner *owner = holder_10->owner_148;  // +0x148
    if (owner->array_04) {                       // +0x04
        owner->array_04[owner->count_08] = reinterpret_cast<uint32_t>(out);  // +0x08
        ++owner->count_08;
    }
}
// ---------------------------------------------------------------------------
// 005C5A80 render_list_node_005C5A80   [reconstructed]
// Sibling of 005CC6E0: same owner registration, but the record is filled
// with type constants 3/6 and the value argument scaled by 6 at +0x10.
// Custom ABI: EAX = record, EDX = source A, [ebp+8] = value, [ebp+0xC] =
// source B, [ebp+0x10] = owner holder.
// @lift 005C5A80
// @this eax
// @class VfxRenderOut
// @branches 1
// @indirect 0
void render_list_node_005C5A80(VfxRenderOut *out, uint32_t arg_08,
                               VfxRenderSrc *src_0C, VfxRenderSrc *src_EDX,
                               VfxOwnerHolder *holder_10)
{
    out->field_04 = src_EDX->field_04;           // +0x04
    out->field_08 = src_0C->field_04;            // +0x08
    out->field_24 = 0;                           // +0x24, fstp 0.0f
    out->field_1C = arg_08;                      // +0x1C
    out->field_10 = arg_08 * 6;                  // +0x10, (arg*3) doubled
    out->field_0C = src_0C->field_00;            // +0x0C
    out->field_18 = 3;                           // +0x18
    out->field_14 = 6;                           // +0x14
    out->field_20 = src_EDX->field_0C;           // +0x20

    VfxRecordOwner *owner = holder_10->owner_148;  // +0x148
    if (owner->array_04) {                       // +0x04
        owner->array_04[owner->count_08] = reinterpret_cast<uint32_t>(out);  // +0x08
        ++owner->count_08;
    }
}
// ---------------------------------------------------------------------------
// 005E3DB0 vfx_cache_insert   [reconstructed]
// Vector insert of `value` into the uint32 vector at EDI. When `value` is a
// pointer inside [begin, end) the element already in the vector is stored;
// otherwise the dword *pointed to* by `value` is stored. The vector grows
// through 005E3E10 when full; the store is skipped when end is null.
// @lift 005E3DB0
// @this edi
// @class VfxVector
// @branches 6
// @indirect 0
void vfx_cache_insert(VfxVector *vec, void *value)
{
    const uintptr_t v = reinterpret_cast<uintptr_t>(value);
    const uintptr_t begin = reinterpret_cast<uintptr_t>(vec->begin_00);
    const uintptr_t end = reinterpret_cast<uintptr_t>(vec->end_04);

    if (v < end && begin <= v) {
        const uint32_t index = static_cast<uint32_t>((v - begin) >> 2);
        if (vec->end_04 == vec->capacity_08)
            guest::std_vector_length_error_005E3E10(vec);
        if (vec->end_04) {
            *vec->end_04 = vec->begin_00[index];
            ++vec->end_04;
        }
        return;
    }

    if (vec->end_04 == vec->capacity_08)
        guest::std_vector_length_error_005E3E10(vec);
    if (vec->end_04) {
        *vec->end_04 = *reinterpret_cast<uint32_t *>(value);
        ++vec->end_04;
    }
}
// ---------------------------------------------------------------------------
// 005D5110 vfx__helper_005D5110   [reconstructed]
// Builds a 0x38-byte record on the stack (three 1-dwords at +4/+0x10/+0x1C,
// zeros elsewhere except +0x38 = the float argument) and calls the lower-bound
// helper 005D3FF0 with EAX = base + 56 * index, [esp+4] = &record+4 and
// [esp+8] = record+0 (read as a dword although only its low byte was written -
// preserved). The SEH cookie check closes the frame.
// @lift 005D5110
// @branches 0
// @indirect 0
void vfx__helper_005D5110(VfxPair *pair, float value)
{
    VfxMatrixStack record;                     // deliberately not zero-initialised
    record.byte_00 = 0;                        // +0x00, only the low byte is written
    record.one_04 = 1;                         // +0x04
    record.f_08 = 0.0f;                        // +0x08
    record.f_0C = 0.0f;                        // +0x0C
    record.one_10 = 1;                         // +0x10
    record.f_14 = 0.0f;                        // +0x14
    record.f_18 = 0.0f;                        // +0x18
    record.one_1C = 1;                         // +0x1C
    record.f_20 = 0.0f;                        // +0x20
    record.f_24 = 0.0f;                        // +0x24
    record.f_28 = 0.0f;                        // +0x28
    record.f_2C = 0.0f;                        // +0x2C
    record.f_30 = 0.0f;                        // +0x30
    record.f_34 = 0.0f;                        // +0x34
    record.from_arg_38 = value;                // +0x38

    const uint32_t zero = *reinterpret_cast<uint32_t *>(&record.byte_00);  // upper bytes uninitialised
    const uint32_t index = *pair->field_00;     // +0x00
    uint32_t *base = pair->field_04;            // +0x04
    guest::sorted_array_lower_bound_005D3FF0(base + index * 14, &record.one_04, zero);

    guest::KEEP_security_check_cookie(g_A57ABC);  // 0xA57ABC
}
// ---------------------------------------------------------------------------
// 005D56D0 hash_table_bucket_index_005D56D0   [reconstructed]
// Advances a 4-word xorshift-style hash state (when +0x10 is set) and returns
// table+0x84 + (state.w3 % table+0x88); when table+0x88 is zero only the
// base +0x84 is returned.
// @lift 005D56D0
// @this eax
// @class VfxHashState
// @branches 2
// @indirect 0
uint32_t hash_table_bucket_index_005D56D0(VfxHashState *state, VfxHashTable *table)
{
    const uint32_t base = table->field_84;      // +0x84
    const uint32_t modulus = table->field_88;   // +0x88

    if (state->flag_10) {                       // +0x10
        const uint32_t v0 = state->w0;          // +0x00
        uint32_t hash = (v0 << 11) ^ v0;
        const uint32_t v1 = state->w1;          // +0x04
        state->w0 = v1;
        const uint32_t v2 = state->w2;          // +0x08
        state->w1 = v2;
        const uint32_t v3 = state->w3;          // +0x0C
        hash = (((v3 >> 11) ^ hash) >> 8) ^ v3 ^ hash;
        state->w3 = hash;
        state->w2 = v3;
    }

    if (!modulus)
        return base;
    return base + state->w3 % modulus;
}
// ---------------------------------------------------------------------------
// 005E3A80 vfx_cache_remove   [reconstructed]
// Finds `value` in the pointer list at EDI. On a hit: decrements the live
// block count [0xEAF02C], frees the entry through [0x943480], zeroes the
// slot, memmoves the tail down one element through [0x9434BC] and shrinks the
// end pointer by 4. Returns 1 on a hit, 0 otherwise.
// @lift 005E3A80
// @this edi
// @class VfxList
// @branches 4
// @indirect 2
uint8_t vfx_cache_remove(VfxList *list, void *value)
{
    uint32_t *entry = list->begin_00;           // +0x00
    if (entry == list->end_04)                  // +0x04
        return 0;

    while (*entry != reinterpret_cast<uint32_t>(value)) {
        ++entry;
        if (entry == list->end_04)
            return 0;
    }

    void *obj = reinterpret_cast<void *>(*entry);
    if (obj) {
        --g_liveBlockCount;                    // 0xEAF02C
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(obj);  // 0x943480
        *entry = 0;
    }

    uint32_t elements = static_cast<uint32_t>(list->end_04 - (entry + 1));
    uint32_t bytes = elements * 4;
    reinterpret_cast<void (*)(void *, void *, uint32_t)>(g_9434BC)(entry, entry + 1, bytes);  // 0x9434BC
    --list->end_04;
    return 1;
}
// ---------------------------------------------------------------------------
// 005E5C30 clVfx__draw_context_create   [reconstructed, SEH scaffolding not
// reproduced]
// Lazily creates the draw context: if [0xEC2B5C] is null, allocate 0x27C
// bytes (operator new), construct them with 005F44A0 and store the result in
// [0xEC2B5C]; on allocation failure store null. The original wraps this in an
// SEH frame (fs:[0] chain, handler g_8F8A3B, cookie g_A57ABC); that frame is
// compiler scaffolding and is documented, not reproduced.
// @lift 005E5C30
// @branches 2
// @indirect 0
void clVfx__draw_context_create()
{
    // SEH scaffolding not reproduced: the original installs an fs:[0] frame
    // with handler g_8F8A3B and checks the cookie g_A57ABC on exit.
    if (g_EC2B5C)                              // 0xEC2B5C
        return;

    void *mem = guest::operator_new(0x27Cu);
    if (mem)
        g_EC2B5C = static_cast<uint32_t>(guest::GfxMemoryAllocator__vtable_init_005F44A0(mem));
    else
        g_EC2B5C = 0;
}
// ---------------------------------------------------------------------------
// 005E7190 vfx_asset_map_find_release_005E7190   [reconstructed]
// Resolves the record at [esp+4] through the map (ECX) with 005E7690 (the
// record slot itself is passed by address, so the call can rewrite it), then
// compares the resolved value with record+0x04. When it differs and neither
// list at record+0x28 nor record+0x40 is non-empty, the object in EDI (an
// entry register, null-checked) is released: its vtable init 004C2720 runs,
// the block header at edi-0x10 is charged back to [0xEC2B28] and the block is
// freed through allocator [0xEC2B50] vtable slot 2.
// @lift 005E7190
// @branches 4
// @indirect 1
void vfx_asset_map_find_release_005E7190(uint32_t *record, void *map, void *release)
{
    uint32_t *slot = record;                    // [ebp+8]; passed by address
    guest::vfx_asset_map_helper_005E7690(map, &slot, slot);

    bool do_release;
    if (*slot != record[1]) {                   // [ebx+4], ebx = original record
        // Two list probes on the resolved record; either non-empty keeps the
        // object alive. The second call also receives EDI on the stack.
        do_release = !guest::std_list_length_error_005E73C0(reinterpret_cast<uint8_t *>(slot) + 0x28) &&
                     !guest::std_list_length_error_005E73C0(reinterpret_cast<uint8_t *>(slot) + 0x40, release);
    } else {
        do_release = true;
    }

    if (do_release && release) {                // EDI entry register
        guest::Base__vtable_init_004C2720(release);
        uint8_t *block = static_cast<uint8_t *>(release) - 0x10;
        g_EC2B28 -= *reinterpret_cast<uint32_t *>(block);   // 0xEC2B28
        void **allocator_vtable = *reinterpret_cast<void ***>(g_EC2B50);  // 0xEC2B50
        using FreeFn = void (*)(void *allocator, void *block, uint32_t flags);
        reinterpret_cast<FreeFn>(allocator_vtable[2])(reinterpret_cast<void *>(g_EC2B50), block, 0);
    }
}
}
