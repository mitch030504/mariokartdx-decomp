// B12-render continuation 5, render group: render-graph passes 5 and 17.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040C440
// @this ebx
// @class render::RendererTargets
// @branches 4
// @indirect 4   (device vtable +0x64, +0x68, +0x60 and the +0xEAEE84 object's +0x14 slot)
// @cc custom 1 (renderer on the stack, this in EBX)
//
// Render-graph pass #5 of 40 (forward setup): rebinds blend and depth state,
// takes the two MRTs from the +0x4468 context (+0x109BC/+0x10B00) with the
// +0x8B8 depth target, marks bind counter 2 and runs the +0xEAEE84 object's
// +0x14 slot on its +0xC77BC sub-object.
void RenderPass05ForwardSetup(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040C44A
        return;
    }
    void* device = mkdx::g_d3d10Device;                         // 0040C459 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                      // 0040C45F [0xEAF49C]
    void* blend = rs->field84;                                  // 0040C465
    if (device) {                                              // 0040C46B
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040C48A
        device = mkdx::g_d3d10Device;                           // 0040C48C
    }
    u32 stencilRef = rs->byte44;                                // 0040C492
    rs->fieldA4 = blend;                                        // 0040C496
    rs->fieldB0 = blend;                                        // 0040C49C
    void* depthTarget = renderer->field44F4;                    // 0040C4A2
    if (device) {                                              // 0040C4A8
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, stencilRef);                   // 0040C4B4
        device = mkdx::g_d3d10Device;                           // 0040C4B6
    }
    rs->fieldA0 = depthTarget;                                  // 0040C4BC
    rs->fieldAC = depthTarget;                                  // 0040C4C2
    void* ctx = renderer->field4468;                            // 0040C4C8
    void* mrt0 = *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx) + 0x109BC); // 0040C4CE
    void* mrt1 = *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx) + 0x10B00); // 0040C4D4
    void* depth2 = renderer->field8B8;                          // 0040C4DA
    rs = g_pRenderState;                                       // 0040C4E0
    g_spriteContext = ctx;                                     // 0040C4E6 [0xEAF4C4]
    void* mrt[8];
    mrt[0] = mrt0;                                             // [ebp-0x34]
    mrt[1] = mrt1;                                             // [ebp-0x30]
    for (int i = 2; i < 8; ++i) {
        mrt[i] = nullptr;                                      // [ebp-0x2C..-0x18]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040C515
    }
    rs->fieldB4 = 2;                                           // 0040C517
    void* owner = g_global_EAEE84;                             // 0040C521 [0xEAEE84]
    if (owner) {                                               // 0040C526
        void* sub = *reinterpret_cast<void**>(static_cast<uint8_t*>(owner) + 0x38); // 0040C52A
        void* slot = *reinterpret_cast<void**>(static_cast<uint8_t*>(sub) + 0xC77BC); // 0040C52D
        void** vt = *reinterpret_cast<void***>(slot);
        reinterpret_cast<void (*)(void*)>(vt[0x14 / 4])(static_cast<uint8_t*>(sub) + 0xC77BC); // 0040C53C
    }
}
// @lift 0040CB20
// @this esi
// @class render::RendererTargets
// @branches 4
// @indirect 4   (device vtable +0x64, +0x68, +0x60 and context +0x30)
// @extra 0x660
// @cc custom 0 (this in ESI)
//
// Render-graph pass #17 of 40 (alpha sub-pass): rebinds blend and +0x44F4
// depth, runs the +0x447C context's +0x30 slot, clears its +0x1061C word,
// publishes +0x660 at +0x10624 and the context as sprite context, binds the
// +0x449C MRT with the +0x8B8 depth target, sets +0x107FC = 1 and flushes 7.
void RenderPass17AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040CB26
        return;
    }
    void* taskManager = g_taskManager;                         // 0040CB35 [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                      // 0040CB3A [0xEAF49C]
    void* blend = rs->field84;                                 // 0040CB40
    void* device = mkdx::g_d3d10Device;                         // 0040CB49 [0xEABAA8]
    if (device) {                                             // 0040CB4E
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040CB6D
        device = mkdx::g_d3d10Device;                          // 0040CB6F
    }
    u32 stencilRef = rs->byte44;                               // 0040CB74
    rs->fieldA4 = blend;                                       // 0040CB78
    rs->fieldB0 = blend;                                       // 0040CB7E
    void* depthTarget = renderer->field44F4;                   // 0040CB84
    if (device) {                                             // 0040CB8A
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, stencilRef);                  // 0040CB96
        device = mkdx::g_d3d10Device;                          // 0040CB98
    }
    rs->fieldA0 = depthTarget;                                 // 0040CB98
    rs->fieldAC = depthTarget;                                 // 0040CB9E
    void* ctx = renderer->field447C;                           // 0040CBA4
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)(void*)>(cvt[0x30 / 4])(ctx);     // 0040CBAF
    ctx = renderer->field447C;                                 // 0040CBB1
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040CBB7
    ctx = renderer->field447C;                                 // 0040CBC1
    *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx) + 0x10624) = renderer->field660; // 0040CBD3
    void* mrt0 = renderer->field449C;                          // 0040CBD9
    void* depth2 = renderer->field8B8;                         // 0040CBDF
    rs = g_pRenderState;                                      // 0040CBE5
    g_spriteContext = ctx;                                    // 0040CBEB [0xEAF4C4]
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x24]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x20..-8]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                           // 0040CC17
    }
    rs->fieldB4 = 1;                                          // 0040CC1E
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 1; // 0040CC2A
    if (taskManager) {                                        // 0040CC33
        FlushDrawBatch(taskManager, 7);                        // 0040CC3D
    }
}
}
