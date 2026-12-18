// B12-render continuation 5, render group: render-graph pass 12 (alpha).
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040C8F0
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #12 of 40 (alpha sub-pass): runs the +0x447C context's
// +0x30 slot, clears +0x1061C, mirrors the +0x4478 jitter words into the
// context (+0x107D0/+0x107D4/+0x107D8) or clears +0x107CC/+0x107D0, uploads
// the +0x5F00 float4, rebinds blend and +0x44F4 depth, publishes the +0x4510
// block, binds an 8-slot MRT (slot 0 from +0x9F8) and flushes tag 0x14.
void RenderPass12AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040C8F6
        return;
    }
    void* taskManager = g_taskManager;                         // 0040C905 [0xEAF4B4]
    void* ctx = renderer->field447C;                           // 0040C90A
    void** cvt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                      // 0040C912 [0xEAF49C]
    reinterpret_cast<void (*)(void*)>(cvt[0x30 / 4])(ctx);     // 0040C91E
    ctx = renderer->field447C;                                 // 0040C920
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040C928
    if (renderer->byte5E61) {                                  // 0040C92E
        void* a = renderer->field4478;                         // 0040C936
        void* b = renderer->field447C;                         // 0040C942
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040C948
        a = renderer->field4478;                               // 0040C94E
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040C954
        b = renderer->field447C;                               // 0040C95A
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040C960
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v1; // 0040C966
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v0; // 0040C96C
    } else {
        void* b = renderer->field447C;                         // 0040C974
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0040C97A
        b = renderer->field447C;                               // 0040C980
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0040C986
    }
    void* passCtx = renderer->field447C;                       // 0040C992
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0040C9B0
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = renderer->float5F04; // 0040C9B9
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = renderer->float5F08; // 0040C9C2
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0040C9CA
    void* device = mkdx::g_d3d10Device;                         // 0040C998 [0xEABAA8]
    void* blend = rs->field84;                                  // 0040C9D0
    if (device) {                                              // 0040C9D6
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x1C..-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040C9F5
        device = mkdx::g_d3d10Device;                           // 0040C9F7
    }
    u32 stencilRef = rs->byte44;                                // 0040C9FD
    rs->fieldA4 = blend;                                        // 0040CA01
    rs->fieldB0 = blend;                                        // 0040CA07
    void* depthTarget = renderer->field44F4;                    // 0040CA0D
    if (device) {                                              // 0040CA13
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, stencilRef);                   // 0040CA1F
        device = mkdx::g_d3d10Device;                           // 0040CA21
    }
    rs->fieldA0 = depthTarget;                                  // 0040CA27
    rs->fieldAC = depthTarget;                                  // 0040CA2D
    void* camOwner = renderer->field4468;                       // 0040CA33
    void* pub = renderer->field447C;                            // 0040CA39
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0040CA45
    u32 enable = renderer->byte5E60;                            // 0040CA4B
    g_spriteContext = pub;                                     // 0040CA52 [0xEAF4C4]
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
        enable ? static_cast<void*>(renderer->field4510) : nullptr; // 0040CA59-CA69
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
        &renderer->field5EB4;                                  // 0040CA7B
    void* ctx2 = renderer->field4468;                           // 0040CA81
    void* mrt1 = *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx2) + 0x10B00); // 0040CA87
    void* mrt0 = *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx2) + 0x109BC); // 0040CA8D
    void* depth2 = renderer->field8B8;                          // 0040CAB9
    void* mrt[8];
    mrt[0] = renderer->field449C;                               // [ebp-0x4C]
    mrt[1] = mrt0;                                             // [ebp-0x48]
    mrt[2] = renderer->field9F8;                                // [ebp-0x44]
    mrt[3] = mrt1;                                             // [ebp-0x40]
    for (int i = 4; i < 8; ++i) {
        mrt[i] = nullptr;                                      // [ebp-0x3C..-0x30]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040CAE1
    }
    rs->fieldB4 = 4;                                           // 0040CAE6
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040CAF6
    if (taskManager) {                                         // 0040CAFD
        FlushDrawBatch(taskManager, 0x14);                      // 0040CB07
    }
}
}
