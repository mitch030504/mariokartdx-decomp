// B12-render continuation 6, render group: render-graph pass 11 (alpha).
// The shared pass skeleton with pass-11 particulars: no leading device call,
// two +0x4468 camera words published up front, and a post-flush hook into the
// object at 0xEAEE84.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// Out-of-batch helpers (tools/externals.tsv).
void unknown_callee_0073FA30(void* arg);   // 0x0073FA30 (argument from [0xEAEE84]+0x38)
// @lift 0040B5D0
// @this esi
// @class render::RendererTargets
// @branches 7
// @indirect 4   (context +0x30, device +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #11 of 40 (alpha): runs the +0x447C context's +0x30 slot,
// clears +0x1061C, publishes +0x4468+0x10AFC and +0x4468+0x109B8 into the
// context (+0x107C4/+0x107C8), mirrors the +0x4478 jitter words (+0x107D0/
// +0x107D4/+0x107D8) or clears +0x107CC/+0x107D0, uploads the +0x5F00
// float4, rebinds blend (+0x84) and +0x44F4 depth, republishes +0x10AFC,
// sets +0x10620 from +0x4510 and +0x10804 from +0x5EB4, binds the 8-slot MRT
// (slot 0 = +0x449C, depth +0x8B8), flushes tag 9 and finally calls
// 0x73FA30 with [0xEAEE84]+0x38 when that global is set.
void RenderPass11AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B5D6
        return;
    }
    void* taskManager = g_taskManager;                         // 0040B5E5 [0xEAF4B4], kept at [ebp-0xC]
    RenderStateView* rs = g_pRenderState;                      // 0040B5F2 [0xEAF49C]
    void* ctx = renderer->field447C;                           // 0040B5EA
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)()>(cvt[0x30 / 4])();             // 0040B5FE (ECX = ctx)
    ctx = renderer->field447C;                                 // 0040B600
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040B608
    {
        void* owner = renderer->field4468;                     // 0040B60E
        void* pub = renderer->field447C;                       // 0040B614
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(owner) + 0x10AFC); // 0040B620
        owner = renderer->field4468;                           // 0040B626
        pub = renderer->field447C;                             // 0040B62C
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C8) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(owner) + 0x109B8); // 0040B638
    }
    if (renderer->byte5E61) {                                  // 0040B63E
        void* a = renderer->field4478;                         // 0040B646
        void* b = renderer->field447C;                         // 0040B652
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040B658
        a = renderer->field4478;                               // 0040B65E
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040B664
        b = renderer->field447C;                               // 0040B66A
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040B670
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v1; // 0040B676
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v0; // 0040B67C
    } else {
        void* b = renderer->field447C;                         // 0040B684
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0040B68A
        b = renderer->field447C;                               // 0040B690
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0040B696
    }
    void* passCtx = renderer->field447C;                       // 0040B6A2
    float f04 = renderer->float5F04;                           // [ebp-4]
    float f08 = renderer->float5F08;                           // [ebp-8]
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0040B6C0
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f04; // 0040B6C9
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f08; // 0040B6D2
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0040B6DA
    void* device = mkdx::g_d3d10Device;                         // 0040B6A8 [0xEABAA8]
    void* blend = rs->field84;                                 // 0040B6E0
    if (device) {                                             // 0040B6E6
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x1C..-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040B705
        device = mkdx::g_d3d10Device;                          // 0040B707
    }
    u32 stencilRef = rs->byte44;                               // 0040B70D
    rs->fieldA4 = blend;                                       // 0040B711
    rs->fieldB0 = blend;                                       // 0040B717
    void* depth = renderer->field44F4;                         // 0040B71D
    if (device) {                                             // 0040B723
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                         // 0040B72F
        device = mkdx::g_d3d10Device;                          // 0040B731
    }
    rs->fieldA0 = depth;                                       // 0040B737
    rs->fieldAC = depth;                                       // 0040B73D
    {
        void* owner = renderer->field4468;                     // 0040B743
        void* pub = renderer->field447C;                       // 0040B749
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(owner) + 0x10AFC); // 0040B755
        u32 enable = renderer->byte5E60;                       // 0040B75B
        g_spriteContext = pub;                                // 0040B762 [0xEAF4C4]
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
            enable ? static_cast<void*>(renderer->field4510) : nullptr; // 0040B769-73
    }
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
        &renderer->field5EB4;                                 // 0040B785-8B
    void* mrt0 = renderer->field449C;                          // 0040B791
    void* depth2 = renderer->field8B8;                         // 0040B797
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x3C]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x38..-0x20]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040B7CA
    }
    rs = g_pRenderState;                                      // 0040B79D
    rs->fieldB4 = 1;                                          // 0040B7CF
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040B7DF
    if (taskManager) {                                        // 0040B7E6
        FlushDrawBatch(taskManager, 9);                        // 0040B7F0
    }
    void* owner = g_global_EAEE84;                             // 0040B7F5 [0xEAEE84]
    if (owner) {                                              // 0040B7FA
        unknown_callee_0073FA30(
            *reinterpret_cast<void**>(static_cast<uint8_t*>(owner) + 0x38)); // 0040B802
    }
}
}
