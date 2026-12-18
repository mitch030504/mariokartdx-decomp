// vfx2_005E.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 005E range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E5B70 clVfx__ctor_b   [reconstructed]
// This in ECX (the pool), one stack argument (an owner whose +0x38 points at
// the pool), ret 4. Allocates a 0x240-byte object, constructs it through
// 004C0B60 and links it as a new node at the front of the pool's emitter list
// (+0x3C0) after a length check on +0x3C4 (throws std::length_error with the
// message at 0x99C778 when the count would overflow). Returns the new object,
// or 0 when the pool is null.
// @lift 005E5B70
// @this esi
// @class clVfxPool
// @branches 3
// @indirect 0
// @delegated 0x3C0 0x3C4
uint32_t clVfx__ctor_b(clVfxPool *pool, void *owner)
{
    const uint32_t cookie = static_cast<uint32_t>(g_A57ABC) ^  // 0xA57ABC
                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&owner));
    // SEH frame: scope table 0x9159FB, previous handler chained at fs:[0].
    uintptr_t *seh_scope = reinterpret_cast<uintptr_t *>(&g_9159FB);  // 0x9159FB
    (void)seh_scope;

    uint32_t result = 0;                       // ebx
    if (!pool) {                               // cmp esi, ebx (= 0)
        guest::KEEP_security_check_cookie(
            cookie ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&owner)));
        return result;
    }

    void *memory = guest::operator_new(0x240);
    clVfxInstance *object = clVfx__ctor(static_cast<clVfxInstance *>(memory), pool);  // 004C0B60

    uint32_t *node_local = reinterpret_cast<uint32_t *>(&object);  // [ebp-0x10], set right before the call
    uint32_t *pool_from_owner =
        *reinterpret_cast<uint32_t **>(reinterpret_cast<uint8_t *>(owner) + 0x38);
    uint32_t *list = *reinterpret_cast<uint32_t **>(pool_from_owner + 0x3C0 / 4);
    uint32_t *node = *reinterpret_cast<uint32_t **>(list);
    uint32_t node_next = node[1];

    guest::bad_alloc__vtable_init_0084D1B0(node, node_next, node_local);

    uint32_t count = pool_from_owner[0x3C4 / 4];
    uint32_t room = 0x3FFFFFFEu - count;
    if (room < 1)                              // jae: unsigned compare
        guest::length_error__vtable_init_008B2BC6(reinterpret_cast<const char *>(&g_99C778));  // 0x99C778
    ++count;
    pool_from_owner[0x3C4 / 4] = count;
    node[1] = reinterpret_cast<uint32_t>(object);
    *reinterpret_cast<uint32_t **>(reinterpret_cast<uintptr_t>(object) + 4) = node;

    result = reinterpret_cast<uint32_t>(object);
    guest::KEEP_security_check_cookie(
        cookie ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&owner)));
    return result;
}
// ---------------------------------------------------------------------------
// 005E5180 clVfxManager__ctor   [reconstructed]
// One stack argument (the manager, ret 4). Stamps the first vtable
// (0x9B42E8), runs the destroy body 005E5620, releases the pool at +0x38
// through the free slot [0x943480], releases the +0x1C object when the +0x30
// limit is 0x10 or more, re-initialises the manager fields and unlinks the
// task from the [0xEC3740] task-manager list before stamping the base vtable
// (0xA101D0). The catalog name is ctor but the body is the usual
// base-destructor sequence.
// @lift 005E5180
// @this esi
// @class clVfxManager
// @branches 6
// @indirect 2
void clVfxManager__ctor(clVfxManager *self)
{
    const uint32_t cookie = static_cast<uint32_t>(g_A57ABC) ^  // 0xA57ABC
                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    // SEH frame: scope table 0x8F4D83, previous handler chained at fs:[0].
    uintptr_t *seh_scope = reinterpret_cast<uintptr_t *>(&g_8F4D83);  // 0x8F4D83
    (void)seh_scope;

    self->vtable = reinterpret_cast<void **>(g_9B42E8);  // 0x9B42E8
    clVfxManager__destroy(self);                // 005E5620

    void (*free_fn)(void *) =
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480);  // 0x943480

    void *pool = self->pool;                    // +0x38
    if (pool) {
        guest::bad_alloc__member_005E4620(pool);
        --g_liveBlockCount;                            // 0xEAF02C
        free_fn(pool);
        self->pool = nullptr;                  // +0x38
    }

    if (self->limit_30 >= 0x10) {               // +0x30
        void *object = reinterpret_cast<void *>(self->active_flag);  // +0x1C
        --g_liveBlockCount;                            // 0xEAF02C
        free_fn(object);
    }

    uint32_t type = static_cast<uint32_t>(self->task_type);  // +0x04
    self->limit_30 = 0xF;                      // +0x30
    self->field_2C = 0;                        // +0x2C
    self->active_flag = 0;                     // +0x1C (byte)
    self->vtable = reinterpret_cast<void **>(g_A101D0);  // 0xA101D0

    uint32_t *manager_array = *reinterpret_cast<uint32_t **>(
        static_cast<uint8_t *>(reinterpret_cast<void *>(g_PTASKMANAGER)) + 8);  // 0xEC3740
    uint32_t *slot = manager_array + type * 3;
    if (slot[0] == reinterpret_cast<uint32_t>(self))
        slot[0] = reinterpret_cast<uint32_t>(self->task_next);   // +0x10
    if (slot[1] == reinterpret_cast<uint32_t>(self))
        slot[1] = reinterpret_cast<uint32_t>(self->task_prev);   // +0x0C
    if (self->task_prev)                       // +0x0C
        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(self->task_prev) + 0x10) =
            reinterpret_cast<uint32_t>(self->task_next);         // +0x10
    if (self->task_next)                       // +0x10
        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(self->task_next) + 0x0C) =
            reinterpret_cast<uint32_t>(self->task_prev);         // +0x0C

    guest::KEEP_security_check_cookie(
        cookie ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
}
// ---------------------------------------------------------------------------
// 005E5620 clVfxManager__destroy   [reconstructed]
// One stack argument (the manager, ret 4). Clears the 8 pointer slots at
// pool+0x18..0x34 (each released through 005E5CB0 first), tears the pool down
// (005E49C0, 005E4A60), then releases the global vfx resources in
// [0xEC2B5C]/[0xEC2B60] (atlas, texture board, [0xEC2A50] flag), clears the
// [0x25C] field of the board and frees both globals.
// @lift 005E5620
// @branches 7
// @indirect 2
void clVfxManager__destroy(clVfxManager *self)
{
    void *pool = self->pool;                   // +0x38
    for (uint32_t offset = 0x18; offset < 0x38; offset += 4) {
        uint32_t *slot = reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(pool) + offset);
        if (*slot) {
            guest::registry_node_unlink_free(*slot);
            *slot = 0;
        }
    }

    guest::calls_only_clVfx__calls_only_clVfx(pool);
    guest::vfx_particle_buffer_free(pool);

    uint32_t owner = g_EC2B5C;                 // 0xEC2B5C
    if (!owner)
        return;
    uint32_t board = g_EC2B60;                 // 0xEC2B60
    if (board) {
        void *atlas = reinterpret_cast<void *>(board);
        guest::texture_atlas_release_008A8A50(atlas);
        guest::virtual_object_destroy(
            reinterpret_cast<uint8_t *>(atlas) + 0x2C);
        void *texture = reinterpret_cast<void *>(g_EC2B60);  // 0xEC2B60
        if (texture) {
            guest::string_and_string_array_dtor_005F4440(
                reinterpret_cast<uint8_t *>(texture) + 0x2C);
            guest::operator_delete_wrapper_005F43E0(texture);
            --g_liveBlockCount;                        // 0xEAF02C
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(texture);  // 0x943480
        }
        g_EC2B60 = 0;                          // 0xEC2B60
    }

    if (*reinterpret_cast<uint8_t *>(&g_EC2A50))  // 0xEC2A50 (byte)
        *reinterpret_cast<uint8_t *>(&g_EC2A50) = 0;

    guest::Texture__helper_005F49E0(reinterpret_cast<void *>(owner));
    uint32_t texture = g_EC2B5C;               // 0xEC2B5C
    *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(owner) + 0x25C) = 0;
    if (texture) {
        guest::Texture__vtable_init_005F45C0(reinterpret_cast<void *>(texture));
        --g_liveBlockCount;                            // 0xEAF02C
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(  // 0x943480
            reinterpret_cast<void *>(texture));
    }
    g_EC2B5C = 0;                              // 0xEC2B5C
}
}
