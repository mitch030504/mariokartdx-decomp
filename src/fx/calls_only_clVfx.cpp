// calls_only_clVfx.cpp - fx batch B14-fx, group `calls_only_clVfx`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/calls_only_clVfx.h"
#include "mkdx/fx/guest/calls_only_clVfx.h"
namespace mkdx::fx {
using namespace guest;
// 004C4160 - build a draw-node parameter block on the stack and hand it to
// 0x4C1ED0 together with this+4. The 0x10 bytes before the identity matrix are
// never written by this function (kept uninitialised, as in the original).
// @lift 004C4160
// @this ecx
// @class clVfxInstance
// @branches 0
// @indirect 0
void clVfx__prepare_draw_node(clVfxInstance *self)
{
    // 0x50-byte stack block: an uninitialised vec4 followed by a 4x4 identity.
    struct DrawNodeParams {
        float uninitialised_00[4];   // +0x00..0x10 (never written here)
        float matrix[0x10];          // +0x10..0x50
    } params;

    for (int i = 0; i < 0x10; ++i)
        params.matrix[i] = (i % 5 == 0) ? 1.0f : 0.0f;

    // 0x4C416E: push &params; ecx = this+4; push ecx; call 0x4C1ED0
    clVfx__alloc_draw_node(reinterpret_cast<uint32_t>(self) + 4, &params);
}
// 005E49C0 - tear down the clVfx instance list of a pool: destroy and free
// every payload, reset the sentinel, then free the list nodes themselves.
// @lift 005E49C0
// @this ebx   (ebx = [ebp+8]: the clVfxPool)
// @class clVfxPool
// @branches 5
// @indirect 2
void clVfxPool__destroy_instances(clVfxPool *self)
{
    const auto freeBlock = [](void *block) {
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(block);
    };

    VfxPoolListNode *sentinel =
        reinterpret_cast<VfxPoolListNode *>(self->emitter_list);   // +0x3C0
    for (VfxPoolListNode *node = sentinel->next; node != sentinel; node = node->next) {
        if (node->payload != nullptr) {
            clVfx__clVfx(reinterpret_cast<clVfxInstance *>(node->payload));  // 0x4C0C30
            --g_liveBlockCount;                                            // [0xEAF02C]
            freeBlock(node->payload);
            node->payload = nullptr;
        }
    }

    // Sentinel reset; the nodes that were linked before the reset are freed.
    VfxPoolListNode *node = sentinel->next;
    sentinel->next = sentinel;
    sentinel->prev = sentinel;
    self->emitter_count = 0;                                        // +0x3C4
    while (node != sentinel) {
        VfxPoolListNode *next = node->next;
        --g_liveBlockCount;
        freeBlock(node);
        node = next;
    }
}
}
