// vfx13_pool_free.cpp - B14-fx continuation 13, group `vfx`.
// 005E4A60 vfx_particle_buffer_free: teardown of the clVfxPool emitter list,
// two global buffer owners and the two pointer arrays at tables_3A0[0..1] and
// tables_3A0[4..5].
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// [0x943480] is the single-object deallocator slot and [0x9434BC] the
// array deallocator slot of the same global allocator (LIKELY: the two are
// called with one pointer and with (pointer, pointer, size)).
using FreeFn = void (*)(void *);
using FreeArrayFn = void (*)(void *, void *, uintptr_t);

} // namespace
// ---------------------------------------------------------------------------
// 005E4A60 vfx_particle_buffer_free_005E4A60   [reconstructed]
// [ebp+8] = clVfxPool *pool; ret 4, no return value. The SEH frame (handler at
// g_8FCA36) and the stack cookie (g_A57ABC) are compiler bookkeeping and are
// not reconstructed; the `[ebp-4]` stores of 1/-1 are the MSVC EH try levels
// around the two block releases of the second loop and are described in a
// comment there.
//
// 1. 005E49C0 tears down the emitter list at +0x3C0;
// 2. when [0xEC2B58] is non-null its first pointer is passed to 005E6ED0 (the
//    buffer-record teardown seen in vfx8.h);
// 3. the first array (+0x3A0..+0x3A4): every slot's record and the record's
//    child are released, then the array itself is released through
//    [0x9434BC] and the end pointer is set to begin + 0;
// 4. the second array (+0x3B0..+0x3B4): every slot's entry block has its two
//    pointer ranges released, the block is released, and the entry is
//    released; the array is released the same way;
// 5. when [0xEC2B60] is non-null it is released through 008A8A50 and its
//    +0x2C subobject destroyed through 008A8F70.
// The callee identities are from the batch call registry only. 005E2420
// (`worker_stream_read_block`) is called with no argument set up by this body.
// @lift 005E4A60
// @this ebx   (ebx = [ebp+8], the pool; there is no incoming ecx)
// @class clVfxPool
// @branches 14
// @indirect 8
void vfx_particle_buffer_free_005E4A60(clVfxPool *pool)
{
    // The SEH handler installed at entry is g_8FCA36; it is not reconstructed.
    // 005E4A8C: the emitter list at +0x3C0 is destroyed first.
    guest::calls_only_clVfx__calls_only_clVfx(pool);

    // 005E4A91: global buffer owner ([0xEC2B58] -> first pointer).
    if (g_EC2B58 != 0)
        vfx_particle_buffer_helper_005E6ED0(
            *reinterpret_cast<VfxBufferOwner **>(g_EC2B58));

    // 005E4AA2: first array, tables_3A0[0] .. tables_3A0[1].
    VfxPoolSlot *begin = reinterpret_cast<VfxPoolSlot *>(pool->tables_3A0[0]);
    VfxPoolSlot *end = reinterpret_cast<VfxPoolSlot *>(pool->tables_3A0[1]);
    for (VfxPoolSlot *slot = begin; slot != end; ++slot) {
        // 005E4AB0: the record and its +0x00 are loaded before this call and
        // the record is reloaded after it; the first load is dead.
        guest::worker_stream_read_block();

        VfxPoolRecord *record =
            reinterpret_cast<VfxPoolRecord *>(slot->record_00);
        if (record != nullptr) {
            void *child = record->child_00;                       // +0x00
            if (child != nullptr) {
                guest::calls_only_worker_stream_read_block_005E1FD0(child);
                --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
                reinterpret_cast<FreeFn>(g_freeFn_943480)(child);
                record->child_00 = nullptr;                       // +0x00
            }
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<FreeFn>(g_freeFn_943480)(record);
        }
        slot->record_00 = nullptr;                                // +0x00
    }

    // 005E4B05: release the array storage. The size argument is
    // `(end - end) * 4` in the original bytes (8b c1 2b c1 c1 f8 02), i.e.
    // always 0; the end pointer is then set to begin.
    if (begin != end)
        reinterpret_cast<FreeArrayFn>(g_9434BC)(pool->tables_3A0[0],
                                               pool->tables_3A0[1], 0);
    pool->tables_3A0[1] = pool->tables_3A0[0];

    // 005E4B37: second array, tables_3A0[4] .. tables_3A0[5].
    begin = reinterpret_cast<VfxPoolSlot *>(pool->tables_3A0[4]);
    end = reinterpret_cast<VfxPoolSlot *>(pool->tables_3A0[5]);
    for (VfxPoolSlot *slot = begin; slot != end; ++slot) {
        // 005E4B50: same dead pre-load pattern as the first loop.
        guest::worker_stream_read_block();

        VfxPoolEntry *entry = reinterpret_cast<VfxPoolEntry *>(slot->record_00);
        if (entry == nullptr)
            continue;
        VfxPoolBlock *block = reinterpret_cast<VfxPoolBlock *>(entry->block_00);
        if (block != nullptr) {
            // 005E4B69: EH try level 1, then a second lock-like call.
            guest::worker_stream_read_block();
            if (block->buffer_14 != nullptr) {                    // +0x14
                --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
                reinterpret_cast<FreeFn>(g_freeFn_943480)(block->buffer_14);
            }
            block->buffer_14 = nullptr;                           // +0x14
            block->buffer_18 = nullptr;                           // +0x18
            block->buffer_1C = nullptr;                           // +0x1C

            // 005E4BA5: try level -1 around the release of the +0x04 range.
            if (block->buffer_04 != nullptr) {                    // +0x04
                --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
                reinterpret_cast<FreeFn>(g_freeFn_943480)(block->buffer_04);
            }
            block->buffer_04 = nullptr;                           // +0x04
            block->buffer_08 = nullptr;                           // +0x08
            block->buffer_0C = nullptr;                           // +0x0C

            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<FreeFn>(g_freeFn_943480)(block);
            entry->block_00 = nullptr;                            // +0x00
        }
        // 005E4BE4: the entry itself is released as well.
        --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(entry);
        slot->record_00 = nullptr;                                // +0x00
    }

    // 005E4C12: same release for the second array's storage.
    if (begin != end)
        reinterpret_cast<FreeArrayFn>(g_9434BC)(pool->tables_3A0[4],
                                               pool->tables_3A0[5], 0);
    pool->tables_3A0[5] = pool->tables_3A0[4];

    // 005E4C44: global texture/atlas object.
    if (g_EC2B60 != 0) {
        guest::texture_atlas_release_008A8A50(g_EC2B60);
        guest::virtual_object_destroy(
            reinterpret_cast<uint8_t *>(g_EC2B60) + 0x2C);       // +0x2C
    }

    // 005E4C5E: KEEP_security_check_cookie(g_A57ABC ^ ebp).
    guest::KEEP_security_check_cookie(g_A57ABC);
}
}
