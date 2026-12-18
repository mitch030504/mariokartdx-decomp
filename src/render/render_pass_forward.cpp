// B12-render continuation 5, render group: forward-target passes 9, 13, 18,
// 29 and 37. The five bodies are instruction-for-instruction identical apart
// from their addresses and the draw-batch tag; each is reconstructed from its
// own lift and verified separately.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// Shared skeleton of the forward-target pass:
//   * skip when renderer->byte44A5 is set;
//   * rebind the cached blend state (device slot +0x64, factors all zero,
//     sample mask -1) and the depth state (slot +0x68, stencil ref from
//     render-state +0x44), mirroring both into the render-state cache;
//   * publish renderer->field446C as the sprite context, bind the 8-slot MRT
//     (slot 0 = renderer->field449C, slots 1..7 null, depth = renderer->field8B8)
//     and mark the bind counter +0xB4;
//   * flush the per-type draw batch with the pass tag.
// No null test surrounds either bind: the guest dereferences the device.
// @lift 0040AF30
// @this edi
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64, +0x68 and +0x60)
// @cc custom 0 (this in EAX, moved to EDI at 0040AF39)
//
// Render-graph pass #9 of 40: forward target set, batch tag 0x0F.
void RenderPass09ForwardTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040AF3B
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 0040AF48 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                     // 0040AF4E [0xEAF49C]
    void* taskManager = g_taskManager;                        // 0040AF54 [0xEAF4B4]
    void* blend = rs->field84;                                // 0040AF59
    if (device) {                                             // 0040AF62
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x14..-8]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040AF81
        device = mkdx::g_d3d10Device;                          // 0040AF83
    }
    u32 stencilRef = rs->byte44;                              // 0040AF89
    rs->fieldA4 = blend;                                       // 0040AF8D
    rs->fieldB0 = blend;                                       // 0040AF93
    void* depth = renderer->field44F4;                         // 0040AF99
    if (device) {                                             // 0040AF9F
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                        // 0040AFAB
        device = mkdx::g_d3d10Device;                          // 0040AFAD
    }
    rs->fieldA0 = depth;                                       // 0040AFB3
    rs->fieldAC = depth;                                       // 0040AFB9
    void* spriteCtx = renderer->field446C;                     // 0040AFBF
    rs = g_pRenderState;                                      // 0040AFC5
    g_spriteContext = spriteCtx;                               // 0040AFCD [0xEAF4C4]
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x30..-0x18]
    }
    void* depth2 = renderer->field8B8;                         // 0040AFD9
    void* dev = mkdx::g_d3d10Device;                           // ECX from 0040AF83
    void** dvt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
        dev, 8, mrt, depth2);                                  // 0040B004
    rs->fieldB4 = 1;                                          // 0040B009
    if (taskManager) {                                        // 0040B013
        FlushDrawBatch(taskManager, 0x0F);                     // 0040B01D
    }
}
// @lift 0040B030
// @this edi
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64, +0x68 and +0x60)
// @cc custom 0 (this in EAX, moved to EDI at 0040B039)
//
// Render-graph pass #13 of 40: same skeleton as pass 9, batch tag 0x12.
void RenderPass13ForwardTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B03B
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 0040B048
    RenderStateView* rs = g_pRenderState;                     // 0040B04E
    void* taskManager = g_taskManager;                        // 0040B054
    void* blend = rs->field84;                                // 0040B059
    if (device) {                                             // 0040B062
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040B081
        device = mkdx::g_d3d10Device;                          // 0040B083
    }
    u32 stencilRef = rs->byte44;                              // 0040B089
    rs->fieldA4 = blend;                                       // 0040B08D
    rs->fieldB0 = blend;                                       // 0040B093
    void* depth = renderer->field44F4;                         // 0040B099
    if (device) {                                             // 0040B09F
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                        // 0040B0AB
        device = mkdx::g_d3d10Device;                          // 0040B0AD
    }
    rs->fieldA0 = depth;                                       // 0040B0B3
    rs->fieldAC = depth;                                       // 0040B0B9
    void* spriteCtx = renderer->field446C;                     // 0040B0BF
    rs = g_pRenderState;                                      // 0040B0C5
    g_spriteContext = spriteCtx;                               // 0040B0CD
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;
    }
    void* depth2 = renderer->field8B8;                         // 0040B0D9
    void* dev = mkdx::g_d3d10Device;
    void** dvt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
        dev, 8, mrt, depth2);                                  // 0040B104
    rs->fieldB4 = 1;                                          // 0040B109
    if (taskManager) {                                        // 0040B113
        FlushDrawBatch(taskManager, 0x12);                     // 0040B11D
    }
}
// @lift 0040B130
// @this edi
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64, +0x68 and +0x60)
// @cc custom 0 (this in EAX, moved to EDI at 0040B139)
//
// Render-graph pass #18 of 40: same skeleton as pass 9, batch tag 0x10.
void RenderPass18ForwardTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B13B
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 0040B148
    RenderStateView* rs = g_pRenderState;                     // 0040B14E
    void* taskManager = g_taskManager;                        // 0040B154
    void* blend = rs->field84;                                // 0040B159
    if (device) {                                             // 0040B162
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040B181
        device = mkdx::g_d3d10Device;                          // 0040B183
    }
    u32 stencilRef = rs->byte44;                              // 0040B189
    rs->fieldA4 = blend;                                       // 0040B18D
    rs->fieldB0 = blend;                                       // 0040B193
    void* depth = renderer->field44F4;                         // 0040B199
    if (device) {                                             // 0040B19F
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                        // 0040B1AB
        device = mkdx::g_d3d10Device;                          // 0040B1AD
    }
    rs->fieldA0 = depth;                                       // 0040B1B3
    rs->fieldAC = depth;                                       // 0040B1B9
    void* spriteCtx = renderer->field446C;                     // 0040B1BF
    rs = g_pRenderState;                                      // 0040B1C5
    g_spriteContext = spriteCtx;                               // 0040B1CD
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;
    }
    void* depth2 = renderer->field8B8;                         // 0040B1D9
    void* dev = mkdx::g_d3d10Device;
    void** dvt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
        dev, 8, mrt, depth2);                                  // 0040B204
    rs->fieldB4 = 1;                                          // 0040B209
    if (taskManager) {                                        // 0040B213
        FlushDrawBatch(taskManager, 0x10);                     // 0040B21D
    }
}
// @lift 0040B300
// @this edi
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64, +0x68 and +0x60)
// @cc custom 0 (this in EAX, moved to EDI at 0040B309)
//
// Render-graph pass #29 of 40: same skeleton as pass 9, batch tag 0x13.
void RenderPass29ForwardTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B30B
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 0040B318
    RenderStateView* rs = g_pRenderState;                     // 0040B31E
    void* taskManager = g_taskManager;                        // 0040B324
    void* blend = rs->field84;                                // 0040B329
    if (device) {                                             // 0040B332
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040B351
        device = mkdx::g_d3d10Device;                          // 0040B353
    }
    u32 stencilRef = rs->byte44;                              // 0040B359
    rs->fieldA4 = blend;                                       // 0040B35D
    rs->fieldB0 = blend;                                       // 0040B363
    void* depth = renderer->field44F4;                         // 0040B369
    if (device) {                                             // 0040B36F
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                        // 0040B37B
        device = mkdx::g_d3d10Device;                          // 0040B37D
    }
    rs->fieldA0 = depth;                                       // 0040B383
    rs->fieldAC = depth;                                       // 0040B389
    void* spriteCtx = renderer->field446C;                     // 0040B38F
    rs = g_pRenderState;                                      // 0040B395
    g_spriteContext = spriteCtx;                               // 0040B39D
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;
    }
    void* depth2 = renderer->field8B8;                         // 0040B3A9
    void* dev = mkdx::g_d3d10Device;
    void** dvt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
        dev, 8, mrt, depth2);                                  // 0040B3D4
    rs->fieldB4 = 1;                                          // 0040B3D9
    if (taskManager) {                                        // 0040B3E3
        FlushDrawBatch(taskManager, 0x13);                     // 0040B3ED
    }
}
// @lift 0040B400
// @this edi
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64, +0x68 and +0x60)
// @cc custom 0 (this in EAX, moved to EDI at 0040B409)
//
// Render-graph pass #37 of 40: same skeleton as pass 9, batch tag 0x1B.
void RenderPass37ForwardTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040B40B
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 0040B418
    RenderStateView* rs = g_pRenderState;                     // 0040B41E
    void* taskManager = g_taskManager;                        // 0040B424
    void* blend = rs->field84;                                // 0040B429
    if (device) {                                             // 0040B432
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040B451
        device = mkdx::g_d3d10Device;                          // 0040B453
    }
    u32 stencilRef = rs->byte44;                              // 0040B459
    rs->fieldA4 = blend;                                       // 0040B45D
    rs->fieldB0 = blend;                                       // 0040B463
    void* depth = renderer->field44F4;                         // 0040B469
    if (device) {                                             // 0040B46F
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                        // 0040B47B
        device = mkdx::g_d3d10Device;                          // 0040B47D
    }
    rs->fieldA0 = depth;                                       // 0040B483
    rs->fieldAC = depth;                                       // 0040B489
    void* spriteCtx = renderer->field446C;                     // 0040B48F
    rs = g_pRenderState;                                      // 0040B495
    g_spriteContext = spriteCtx;                               // 0040B49D
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;
    }
    void* depth2 = renderer->field8B8;                         // 0040B4A9
    void* dev = mkdx::g_d3d10Device;
    void** dvt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
        dev, 8, mrt, depth2);                                  // 0040B4D4
    rs->fieldB4 = 1;                                          // 0040B4D9
    if (taskManager) {                                        // 0040B4E3
        FlushDrawBatch(taskManager, 0x1B);                     // 0040B4ED
    }
}
}
