// B12-render continuation 6, render group: render-graph pass 20 (alpha).
// The shared pass skeleton with pass-20 particulars: the +0x44E0 colour target
// is bound first through device slot +0x74, and the object at +0x447C+0x106A4
// gets one +0x64 call with +0x628 before the MRT bind.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040B810
// @this esi
// @class render::RendererTargets
// @branches 7
// @indirect 6   (device +0x74, context +0x30, device +0x64, +0x68, context +0x106A4 object's +0x64, device +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #20 of 40 (alpha): binds +0x44E0 as colour target, runs the
// +0x447C context's +0x30 slot, clears +0x1061C, mirrors or clears the jitter
// words, uploads the +0x5F00 float4, rebinds blend (+0x84) and +0x44F4 depth,
// publishes +0x10AFC, calls the +0x106A4 object with +0x628, sets +0x10620
// from +0x4510 and +0x10804 from +0x5EB4, binds the 8-slot MRT (slot 0 =
// +0x449C, depth +0x8B8), clears +0x107FC and flushes tag 0x15.
void RenderPass20AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B816
        return;
    }
    void* taskManager = g_taskManager;                         // 0040B825 [0xEAF4B4], kept at [ebp-0xC]
    RenderStateView* rs = g_pRenderState;                      // 0040B82A [0xEAF49C]
    void* colorTarget = renderer->field44E0;                   // 0040B830
    void* device = mkdx::g_d3d10Device;                         // 0040B839 [0xEABAA8]
    if (device) {                                             // 0040B83E
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                             // 0040B849
    }
    rs->field9C = colorTarget;                                 // 0040B84B
    rs->fieldA8 = colorTarget;                                 // 0040B851
    void* ctx = renderer->field447C;                           // 0040B857
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)()>(cvt[0x30 / 4])();             // 0040B862 (ECX = ctx)
    ctx = renderer->field447C;                                 // 0040B864
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040B86C
    if (renderer->byte5E61) {                                  // 0040B872
        void* a = renderer->field4478;                         // 0040B87A
        void* b = renderer->field447C;                         // 0040B886
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040B88C
        a = renderer->field4478;                               // 0040B892
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040B898
        b = renderer->field447C;                               // 0040B89E
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040B8A4
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v1; // 0040B8AA
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v0; // 0040B8B0
    } else {
        void* b = renderer->field447C;                         // 0040B8B8
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0040B8BE
        b = renderer->field447C;                               // 0040B8C4
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0040B8CA
    }
    void* passCtx = renderer->field447C;                       // 0040B8D6
    float f04 = renderer->float5F04;                           // [ebp-4]
    float f08 = renderer->float5F08;                           // [ebp-8]
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0040B8EE
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f04; // 0040B8F7
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f08; // 0040B900
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0040B908
    device = mkdx::g_d3d10Device;                               // 0040B90E
    void* blend = rs->field84;                                 // 0040B913
    if (device) {                                             // 0040B919
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x1C..-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040B938
        device = mkdx::g_d3d10Device;                          // 0040B93A
    }
    u32 stencilRef = rs->byte44;                               // 0040B93F
    rs->fieldA4 = blend;                                       // 0040B943
    rs->fieldB0 = blend;                                       // 0040B949
    void* depth = renderer->field44F4;                         // 0040B94F
    if (device) {                                             // 0040B955
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                         // 0040B961
    }
    rs->fieldA0 = depth;                                       // 0040B963
    rs->fieldAC = depth;                                       // 0040B969
    void* camOwner = renderer->field4468;                      // 0040B96F
    void* pub = renderer->field447C;                           // 0040B975
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) =
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0040B981
    void* arg628 = renderer->field628;                         // 0040B987
    g_spriteContext = pub;                                    // 0040B98D [0xEAF4C4]
    void* inner = *reinterpret_cast<void**>(static_cast<uint8_t*>(
        renderer->field447C) + 0x106A4);                       // 0040B998
    void** ivt = *reinterpret_cast<void***>(inner);
    reinterpret_cast<void (*)(void*, void*)>(ivt[0x64 / 4])(
        inner, arg628);                                       // 0040B9A5
    if (renderer->byte5E60) {                                  // 0040B9A7
        *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10620) =
            renderer->field4510;                              // 0040B9C0
    } else {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10620) =
            nullptr;                                          // 0040B9B8
    }
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
        &renderer->field5EB4;                                 // 0040B9D2-D8
    device = mkdx::g_d3d10Device;                               // 0040B9CC
    void* mrt0 = renderer->field449C;                          // 0040B9E4
    void* depth2 = renderer->field8B8;                         // 0040B9DE
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x2C]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x28..-0x10]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040BA17
    }
    rs = g_pRenderState;                                      // 0040B9EA
    rs->fieldB4 = 1;                                          // 0040BA1C
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040BA2C
    if (taskManager) {                                        // 0040BA33
        FlushDrawBatch(taskManager, 0x15);                     // 0040BA3D
    }
}
}
