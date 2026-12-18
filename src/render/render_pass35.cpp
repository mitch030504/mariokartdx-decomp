// B12-render continuation 6, render group: render-graph pass 35 (alpha pass).
// The shared pass skeleton (context +0x30, jitter mirror, +0x5F00 float4,
// blend/depth rebind, +0x4510/+0x5EB4 publish, 8-slot MRT, flush) with the
// pass-35 additions: the process singleton's +0x188 under the D3D10 lock is
// the MRT source, and the pass calls 0x83AFA0 first.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040A360
// @this esi
// @class render::RendererTargets
// @branches 8
// @indirect 7   (device +0x90, context +0x30, device +0x64, +0x68, the two critical-section pointers and device +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #35 of 40 (alpha): the pass-32 skeleton with the singleton
// path: 0x83AFA0 returns the process singleton, its +0x188 is read under the
// D3D10 lock, stored to +0x449C and bound as the only MRT; flush tag 0x1F.
void RenderPass35AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040A366
        return;
    }
    void* taskManager = g_taskManager;                         // 0040A375 [0xEAF4B4], kept at [ebp-0xC]
    RenderStateView* rs = g_pRenderState;                      // 0040A382 [0xEAF49C]
    void* device = mkdx::g_d3d10Device;                         // 0040A38B [0xEABAA8]
    {
        // Opaque device call, six stack arguments: the same
        // (device, +0x8B8, 3, 1.0f, device vtable, 0) shape through slot
        // +0x90 as pass 32. Argument roles not established.
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, int, float, void*, int)>(
            vt[0x90 / 4])(device, renderer->field8B8, 3, 1.0f,
                         static_cast<void*>(vt), 0);            // 0040A3A3
    }
    void* ctx = renderer->field447C;                           // 0040A3A5
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)(void*)>(cvt[0x30 / 4])(ctx);     // 0040A3B0
    ctx = renderer->field447C;                                 // 0040A3B2
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040A3B8
    if (renderer->byte5E61) {                                  // 0040A3BE
        void* a = renderer->field4478;                         // 0040A3C6
        void* b = renderer->field447C;                         // 0040A3D2
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040A3D8
        a = renderer->field4478;                               // 0040A3DE
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040A3E4
        b = renderer->field447C;                               // 0040A3EA
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040A3F0
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v1; // 0040A3F6
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v0; // 0040A3FC
    } else {
        void* b = renderer->field447C;                         // 0040A404
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0040A40A
        b = renderer->field447C;                               // 0040A410
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0040A416
    }
    void* passCtx = renderer->field447C;                       // 0040A422
    float f04 = renderer->float5F04;                           // [ebp-4]
    float f08 = renderer->float5F08;                           // [ebp-8]
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0040A43A
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f04; // 0040A443
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f08; // 0040A44C
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0040A454
    device = mkdx::g_d3d10Device;                               // 0040A45A
    void* blend = rs->field84;                                 // 0040A45F
    if (device) {                                             // 0040A465
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x1C..-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040A484
        device = mkdx::g_d3d10Device;                          // 0040A486
    }
    u32 stencilRef = rs->byte44;                               // 0040A48B
    rs->fieldA4 = blend;                                       // 0040A48F
    rs->fieldB0 = blend;                                       // 0040A495
    void* depth = renderer->field44F4;                         // 0040A49B
    if (device) {                                             // 0040A4A1
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                         // 0040A4AD
    }
    rs->fieldA0 = depth;                                       // 0040A4AF
    rs->fieldAC = depth;                                       // 0040A4B5
    void* camOwner = renderer->field4468;                      // 0040A4BB
    void* pub = renderer->field447C;                           // 0040A4C1
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0040A4CD
    u32 enable = renderer->byte5E60;                           // 0040A4D3
    g_spriteContext = pub;                                    // 0040A4DA [0xEAF4C4]
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
        enable ? static_cast<void*>(renderer->field4510) : nullptr; // 0040A4E1-EB
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
        &renderer->field5EB4;                                 // 0040A4FD-A503
    ProcessSingleton* singleton = GetProcessSingleton();       // 0040A509
    if (g_lockEnabled) {                                      // 0040A50E [0xA5C33F]
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040A51E [0x943170]
    }
    void* mrt0 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);       // 0040A52B
    if (g_lockEnabled) {                                      // 0040A524
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 0040A538 [0x94316C]
    }
    renderer->field449C = mrt0;                                // 0040A551
    void* depth2 = renderer->field8B8;                         // 0040A53E
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x2C]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x28..-0x10]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040A57D
    }
    rs = g_pRenderState;                                      // 0040A557
    rs->fieldB4 = 1;                                          // 0040A582
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040A592
    if (taskManager) {                                        // 0040A599
        FlushDrawBatch(taskManager, 0x1F);                     // 0040A5A3
    }
}
}
