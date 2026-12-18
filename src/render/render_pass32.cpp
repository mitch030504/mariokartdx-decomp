// B12-render continuation 6, render group: render-graph pass 32 (alpha scene
// begin). Same family as pass 12 (0040C8F0) but its own body: one MRT slot,
// an opaque device call before the context update, and batch tag 5.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040A140
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 5   (device +0x90, context +0x30, device +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #32 of 40 (alpha scene begin): runs the +0x447C context's
// +0x30 slot, clears +0x1061C, mirrors the +0x4478 jitter words into the
// context (+0x107D0/+0x107D4/+0x107D8) or clears +0x107CC/+0x107D0, uploads
// the +0x5F00 float4, rebinds blend (+0x80) and +0x44F4 depth, publishes the
// +0x4510 block / +0x5EB4, binds the 8-slot MRT (slot 0 = +0x449C, depth
// +0x8B8), clears +0x107FC and flushes tag 5.
void RenderPass32AlphaSceneBegin(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040A146
        return;
    }
    void* taskManager = g_taskManager;                         // 0040A155 [0xEAF4B4], kept at [ebp-0xC]
    RenderStateView* rs = g_pRenderState;                      // 0040A162 [0xEAF49C]
    void* device = mkdx::g_d3d10Device;                         // 0040A16B [0xEABAA8]
    {
        // Opaque device call: six stack arguments
        // (device, +0x8B8, 3, 1.0f, device vtable, 0) through slot +0x90.
        // The role of the arguments is not established; the structure is.
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, int, float, void*, int)>(
            vt[0x90 / 4])(device, renderer->field8B8, 3, 1.0f,
                         static_cast<void*>(vt), 0);            // 0040A183
    }
    void* ctx = renderer->field447C;                           // 0040A185
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)(void*)>(cvt[0x30 / 4])(ctx);     // 0040A190
    ctx = renderer->field447C;                                 // 0040A192
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040A198
    if (renderer->byte5E61) {                                  // 0040A19E
        void* a = renderer->field4478;                         // 0040A1A6
        void* b = renderer->field447C;                         // 0040A1B2
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040A1B8
        a = renderer->field4478;                               // 0040A1BE
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040A1C4
        b = renderer->field447C;                               // 0040A1CA
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040A1D0
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v1; // 0040A1D6
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v0; // 0040A1DC
    } else {
        void* b = renderer->field447C;                         // 0040A1E4
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0040A1EA
        b = renderer->field447C;                               // 0040A1F0
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0040A1F6
    }
    void* passCtx = renderer->field447C;                       // 0040A202
    // +0x5F04/+0x5F08 are rounded to float on the stack, then stored in
    // +0x5F00, +0x5F04, +0x5F08 order with 1.0 in the fourth lane.
    float f04 = renderer->float5F04;                           // [ebp-4]
    float f08 = renderer->float5F08;                           // [ebp-8]
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0040A220
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f04; // 0040A229
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f08; // 0040A232
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0040A23A
    void* blend = rs->field80;                                 // 0040A240
    if (device) {                                             // 0040A246
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x1C..-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040A265
        device = mkdx::g_d3d10Device;                          // 0040A267
    }
    u32 stencilRef = rs->byte44;                               // 0040A26D
    rs->fieldA4 = blend;                                       // 0040A271
    rs->fieldB0 = blend;                                       // 0040A277
    void* depth = renderer->field44F4;                         // 0040A27D
    if (device) {                                             // 0040A283
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                         // 0040A28F
        device = mkdx::g_d3d10Device;                          // 0040A291
    }
    rs->fieldA0 = depth;                                       // 0040A297
    rs->fieldAC = depth;                                       // 0040A29D
    void* camOwner = renderer->field4468;                      // 0040A2A3
    void* pub = renderer->field447C;                           // 0040A2A9
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0040A2B5
    u32 enable = renderer->byte5E60;                           // 0040A2BB
    g_spriteContext = pub;                                    // 0040A2C2 [0xEAF4C4]
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
        enable ? static_cast<void*>(renderer->field4510) : nullptr; // 0040A2C9-CF
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
        &renderer->field5EB4;                                 // 0040A2EB
    void* mrt0 = renderer->field449C;                          // 0040A2F1
    void* depth2 = renderer->field8B8;                         // 0040A2F7
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x3C]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x38..-0x20]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040A32A
    }
    rs->fieldB4 = 1;                                          // 0040A32F
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040A33F
    if (taskManager) {                                        // 0040A346 (reloaded from [ebp-0xC])
        FlushDrawBatch(taskManager, 5);                        // 0040A350
    }
}
}
