// B12-render continuation, render group: render-graph passes, second set.
#include "mkdx/render/RefsDraw.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// @lift 0040B230
// @this esi   (the object is copied from EAX to ESI at entry)
// @class render::RendererTargets
// @branches 2
// @indirect 2   (device vtable +0x60 twice)
// @cc thiscall 0
//
// Render-graph pass 28: bind (renderer+0x449C, NULL x7) with no depth target,
// flag the render state, flush batch tag 0x11, then bind the same MRT set with
// the renderer's +0x8B8 depth target and flag the state again.
void RenderPass28MrtRebind(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040B239
        return;
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B25D
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B264..276
    void* device = mkdx::g_d3d10Device;                    // 0x0040B24C
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, nullptr);       // 0x0040B281
    g_pRenderState->fieldB4 = 1;                          // 0x0040B283
    if (g_taskManager)                                   // 0x0040B294
        FlushDrawBatch(static_cast<DrawBatchList*>(g_taskManager), 0x11); // 0x0040B29C
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B2D5
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B2BC..CE
    void* depth = self->field8B8;                         // 0x0040B2A7
    device = mkdx::g_d3d10Device;                          // 0x0040B2AD
    vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depth);         // 0x0040B2E0
    g_pRenderState->fieldB4 = 1;                          // 0x0040B2E2
}
// @lift 0040AF30
// @this edi   (the object is copied from EAX to EDI at entry)
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64 / +0x68 / +0x60)
// @cc thiscall 0
//
// Render-graph pass 9: re-apply the blend and depth-stencil objects, publish
// the +0x446C object to 0xEAF4C4, bind the MRT set with the +0x8B8 depth target,
// then flush batch tag 0x0F.
void RenderPass9ForwardTargets(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040AF3B
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040AF48
    RenderStateView* rs = g_pRenderState;                  // 0x0040AF4E
    void* batch = g_taskManager;                           // 0x0040AF54
    void* blend = rs->field84;                             // 0x0040AF59
    if (device) {                                        // 0x0040AF62
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040AF81
        device = mkdx::g_d3d10Device;                      // 0x0040AF83
    }
    uint32_t mode = rs->byte44;                            // 0x0040AF89
    rs->fieldA4 = blend;                                   // 0x0040AF8D
    rs->fieldB0 = blend;                                   // 0x0040AF93
    void* depth = self->field44F4;                         // 0x0040AF99
    if (device) {                                        // 0x0040AFA1
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040AFAD
        device = mkdx::g_d3d10Device;                      // 0x0040AFAD
    }
    rs->fieldA0 = depth;                                  // 0x0040AFB3
    rs->fieldAC = depth;                                  // 0x0040AFB9
    g_spriteContext = self->field446C;                     // 0x0040AFCD
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040AFE0
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040AFE7..F9
    void* depthTarget = self->field8B8;                    // 0x0040AFD9
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040B004
    rs->fieldB4 = 1;                                      // 0x0040B009
    if (batch)                                           // 0x0040B015
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 0x0F); // 0x0040B01D
}
// @lift 0040B030
// @this edi   (the object is copied from EAX to EDI at entry)
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64 / +0x68 / +0x60)
// @cc thiscall 0
//
// Render-graph pass 9: re-apply the blend and depth-stencil objects, publish
// the +0x446C object to 0xEAF4C4, bind the MRT set with the +0x8B8 depth target,
// then flush batch tag 0x0F.
void RenderPass13ForwardTargets(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040B03B
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040B048
    RenderStateView* rs = g_pRenderState;                  // 0x0040B04E
    void* batch = g_taskManager;                           // 0x0040B054
    void* blend = rs->field84;                             // 0x0040B059
    if (device) {                                        // 0x0040B062
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040B081
        device = mkdx::g_d3d10Device;                      // 0x0040B083
    }
    uint32_t mode = rs->byte44;                            // 0x0040B089
    rs->fieldA4 = blend;                                   // 0x0040B08D
    rs->fieldB0 = blend;                                   // 0x0040B093
    void* depth = self->field44F4;                         // 0x0040B099
    if (device) {                                        // 0x0040B0A1
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040B0AD
        device = mkdx::g_d3d10Device;                      // 0x0040B0AD
    }
    rs->fieldA0 = depth;                                  // 0x0040B0B3
    rs->fieldAC = depth;                                  // 0x0040B0B9
    g_spriteContext = self->field446C;                     // 0x0040B0CD
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B0E0
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B0E7..F9
    void* depthTarget = self->field8B8;                    // 0x0040B0D9
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040B104
    rs->fieldB4 = 1;                                      // 0x0040B109
    if (batch)                                           // 0x0040B115
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 0x12); // 0x0040B11D
}
// @lift 0040B130
// @this edi   (the object is copied from EAX to EDI at entry)
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64 / +0x68 / +0x60)
// @cc thiscall 0
//
// Render-graph pass 9: re-apply the blend and depth-stencil objects, publish
// the +0x446C object to 0xEAF4C4, bind the MRT set with the +0x8B8 depth target,
// then flush batch tag 0x0F.
void RenderPass18ForwardTargets(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040B13B
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040B148
    RenderStateView* rs = g_pRenderState;                  // 0x0040B14E
    void* batch = g_taskManager;                           // 0x0040B154
    void* blend = rs->field84;                             // 0x0040B159
    if (device) {                                        // 0x0040B162
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040B181
        device = mkdx::g_d3d10Device;                      // 0x0040B183
    }
    uint32_t mode = rs->byte44;                            // 0x0040B189
    rs->fieldA4 = blend;                                   // 0x0040B18D
    rs->fieldB0 = blend;                                   // 0x0040B193
    void* depth = self->field44F4;                         // 0x0040B199
    if (device) {                                        // 0x0040B1A1
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040B1AD
        device = mkdx::g_d3d10Device;                      // 0x0040B1AD
    }
    rs->fieldA0 = depth;                                  // 0x0040B1B3
    rs->fieldAC = depth;                                  // 0x0040B1B9
    g_spriteContext = self->field446C;                     // 0x0040B1CD
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B1E0
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B1E7..F9
    void* depthTarget = self->field8B8;                    // 0x0040B1D9
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040B204
    rs->fieldB4 = 1;                                      // 0x0040B209
    if (batch)                                           // 0x0040B215
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 0x10); // 0x0040B21D
}
// @lift 0040B300
// @this edi   (the object is copied from EAX to EDI at entry)
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64 / +0x68 / +0x60)
// @cc thiscall 0
//
// Render-graph pass 9: re-apply the blend and depth-stencil objects, publish
// the +0x446C object to 0xEAF4C4, bind the MRT set with the +0x8B8 depth target,
// then flush batch tag 0x0F.
void RenderPass29ForwardTargets(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040B30B
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040B318
    RenderStateView* rs = g_pRenderState;                  // 0x0040B31E
    void* batch = g_taskManager;                           // 0x0040B324
    void* blend = rs->field84;                             // 0x0040B329
    if (device) {                                        // 0x0040B332
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040B351
        device = mkdx::g_d3d10Device;                      // 0x0040B353
    }
    uint32_t mode = rs->byte44;                            // 0x0040B359
    rs->fieldA4 = blend;                                   // 0x0040B35D
    rs->fieldB0 = blend;                                   // 0x0040B363
    void* depth = self->field44F4;                         // 0x0040B369
    if (device) {                                        // 0x0040B371
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040B37D
        device = mkdx::g_d3d10Device;                      // 0x0040B37D
    }
    rs->fieldA0 = depth;                                  // 0x0040B383
    rs->fieldAC = depth;                                  // 0x0040B389
    g_spriteContext = self->field446C;                     // 0x0040B39D
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B3B0
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B3B7..F9
    void* depthTarget = self->field8B8;                    // 0x0040B3A9
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040B3D4
    rs->fieldB4 = 1;                                      // 0x0040B3D9
    if (batch)                                           // 0x0040B3E5
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 0x13); // 0x0040B3ED
}
// @lift 0040B400
// @this edi   (the object is copied from EAX to EDI at entry)
// @class render::RendererTargets
// @branches 4
// @indirect 3   (device vtable +0x64 / +0x68 / +0x60)
// @cc thiscall 0
//
// Render-graph pass 9: re-apply the blend and depth-stencil objects, publish
// the +0x446C object to 0xEAF4C4, bind the MRT set with the +0x8B8 depth target,
// then flush batch tag 0x0F.
void RenderPass37ForwardTargets(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040B40B
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040B418
    RenderStateView* rs = g_pRenderState;                  // 0x0040B41E
    void* batch = g_taskManager;                           // 0x0040B424
    void* blend = rs->field84;                             // 0x0040B429
    if (device) {                                        // 0x0040B432
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040B451
        device = mkdx::g_d3d10Device;                      // 0x0040B453
    }
    uint32_t mode = rs->byte44;                            // 0x0040B459
    rs->fieldA4 = blend;                                   // 0x0040B45D
    rs->fieldB0 = blend;                                   // 0x0040B463
    void* depth = self->field44F4;                         // 0x0040B469
    if (device) {                                        // 0x0040B471
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040B47D
        device = mkdx::g_d3d10Device;                      // 0x0040B47D
    }
    rs->fieldA0 = depth;                                  // 0x0040B483
    rs->fieldAC = depth;                                  // 0x0040B489
    g_spriteContext = self->field446C;                     // 0x0040B49D
    uint32_t targets[8];
    targets[0] = reinterpret_cast<uint32_t>(self->field449C); // 0x0040B4B0
    for (int i = 1; i < 8; ++i)
        targets[i] = 0;                                  // 0x0040B4B7..F9
    void* depthTarget = self->field8B8;                    // 0x0040B4A9
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040B4D4
    rs->fieldB4 = 1;                                      // 0x0040B4D9
    if (batch)                                           // 0x0040B4E5
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 0x1B); // 0x0040B4ED
}
// @lift 0040C440
// @this ebx
// @class render::RendererTargets
// @branches 4
// @indirect 4   (device vtable +0x64 / +0x68 / +0x60, then +0x14 on 0xEAEE84+0xC77BC)
// @cc cdecl 1 (renderer at [ebp+8], ret 4)
//
// Render-graph pass 5: re-apply the blend and depth-stencil objects, publish
// the +0x4468 owner to 0xEAF4C4, bind the two-entry MRT set
// (+0x109BC, +0x10B00) with the +0x8B8 depth target, then run the
// 0xEAEE84+0x38+0xC77BC vtable slot +0x14 when that singleton is live.
void RenderPass5ForwardSetup(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040C44A
        return;
    void* device = mkdx::g_d3d10Device;                    // 0x0040C459
    RenderStateView* rs = g_pRenderState;                  // 0x0040C45F
    void* blend = rs->field84;                             // 0x0040C465
    if (device) {                                        // 0x0040C46B
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040C48A
        device = mkdx::g_d3d10Device;                      // 0x0040C48C
    }
    uint32_t mode = rs->byte44;                            // 0x0040C492
    rs->fieldA4 = blend;                                   // 0x0040C496
    rs->fieldB0 = blend;                                   // 0x0040C49C
    void* depth = self->field44F4;                         // 0x0040C4A2
    if (device) {                                        // 0x0040C4A8
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040C4B4
        device = mkdx::g_d3d10Device;                      // 0x0040C4B6
    }
    rs->fieldA0 = depth;                                  // 0x0040C4BC
    rs->fieldAC = depth;                                  // 0x0040C4C2
    uint8_t* owner = static_cast<uint8_t*>(self->field4468); // 0x0040C4C8
    uint32_t mrt0 = *reinterpret_cast<uint32_t*>(owner + 0x109BC); // 0x0040C4CE
    uint32_t mrt1 = *reinterpret_cast<uint32_t*>(owner + 0x10B00); // 0x0040C4D4
    void* depthTarget = self->field8B8;                    // 0x0040C4DA
    rs = g_pRenderState;                                  // 0x0040C4E0
    g_spriteContext = owner;                               // 0x0040C4E6
    uint32_t targets[8] = {mrt0, mrt1, 0, 0, 0, 0, 0, 0};  // [ebp-0x34]..[ebp-0x18]
    void** vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040C515
    rs->fieldB4 = 2;                                      // 0x0040C517
    if (g_global_EAEE84) {                                // 0x0040C528
        uint8_t* obj = static_cast<uint8_t*>(
            *reinterpret_cast<void**>(static_cast<uint8_t*>(g_global_EAEE84) + 0x38)); // 0x0040C52A
        void** vt2 = *reinterpret_cast<void***>(obj + 0xC77BC); // 0x0040C52D
        reinterpret_cast<void (*)(void*)>(vt2[0x14 / 4])(obj + 0xC77BC); // 0x0040C53C
    }
}
// @lift 0040CB20
// @this esi
// @class render::RendererTargets
// @extra 0x660 (only its address is taken)
// @branches 4
// @indirect 4   (device vtable +0x64 / +0x68 / +0x60, then +0x30 on +0x447C)
// @cc thiscall 0
//
// Render-graph pass 17: re-apply blend/depth, reset the +0x447C owner's
// +0x1061C dword and publish this+0x660 at its +0x10624, bind the MRT set with
// the +0x8B8 depth target, flag the render state, set the +0x107FC byte and
// flush batch tag 7.
void RenderPass17AlphaPass(RendererTargets* self)
{
    if (self->byte44A5)                                  // 0x0040CB26
        return;
    void* batch = g_taskManager;                           // 0x0040CB35
    RenderStateView* rs = g_pRenderState;                  // 0x0040CB3A
    void* blend = rs->field84;                             // 0x0040CB40
    void* device = mkdx::g_d3d10Device;                    // 0x0040CB49
    if (device) {                                        // 0x0040CB50
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(
            vt[0x64 / 4])(device, blend, factors, -1);    // 0x0040CB6D
        device = mkdx::g_d3d10Device;                      // 0x0040CB6F
    }
    uint32_t mode = rs->byte44;                            // 0x0040CB74
    rs->fieldA4 = blend;                                   // 0x0040CB78
    rs->fieldB0 = blend;                                   // 0x0040CB7E
    void* depth = self->field44F4;                         // 0x0040CB84
    if (device) {                                        // 0x0040CB8C
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(
            vt[0x68 / 4])(device, depth, mode);           // 0x0040CB96
    }
    rs->fieldA0 = depth;                                  // 0x0040CB98
    rs->fieldAC = depth;                                  // 0x0040CB9E
    uint8_t* owner = static_cast<uint8_t*>(self->field447C); // 0x0040CBA4
    void** vt = *reinterpret_cast<void***>(owner);
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(owner); // 0x0040CBAF
    owner = static_cast<uint8_t*>(self->field447C);        // 0x0040CBB1
    *reinterpret_cast<uint32_t*>(owner + 0x1061C) = 0;     // 0x0040CBB7
    owner = static_cast<uint8_t*>(self->field447C);        // 0x0040CBC1
    *reinterpret_cast<void**>(owner + 0x10624) = self->field660; // 0x0040CBD3
    g_spriteContext = owner;                              // 0x0040CBEB
    uint32_t targets[8] = {
        reinterpret_cast<uint32_t>(self->field449C), 0, 0, 0, 0, 0, 0, 0}; // 0x0040CBF3..0C
    void* depthTarget = self->field8B8;                    // 0x0040CBDF
    device = mkdx::g_d3d10Device;                          // 0x0040CBC7
    vt = *reinterpret_cast<void***>(device);
    reinterpret_cast<void (*)(void*, uint32_t, const uint32_t*, void*)>(
        vt[0x60 / 4])(device, 8, targets, depthTarget);   // 0x0040CC17
    rs->fieldB4 = 1;                                      // 0x0040CC1E
    *reinterpret_cast<uint8_t*>(
        static_cast<uint8_t*>(self->field447C) + 0x107FC) = 1; // 0x0040CC2A
    if (batch)                                           // 0x0040CC35
        FlushDrawBatch(static_cast<DrawBatchList*>(batch), 7); // 0x0040CC3D
}
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);              // 0x00847950
void ObjectTailConsumer(void* ring);                    // 0x00848C50
void SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void ReapplyCachedState(RenderStateView* state);        // 0x00847640
// @lift 00409E60
// @this ebx
// @class render::RendererTargets
// @branches 7
// @indirect 5   (device vtable +0x64, +0x74, +0x68, +0x60 and +0x2C)
// @cc custom 1 (renderer on the stack, this in EBX)
//
// Render-graph pass #2 of 40 (scene targets, no draw): rebinds blend, colour
// target and depth target, publishes the +0x4E8 MRT, sets a full-viewport
// rectangle through 0x8475A0, rebinds the present context's +0x44 through
// device slot +0x2C, flushes batch tag 2 and re-applies the cached state.
void RenderPass02SceneTargets(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 00409E6A
        return;
    }
    void* device = mkdx::g_d3d10Device;                        // 00409E79 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                     // 00409E7F [0xEAF49C]
    void* taskManager = g_taskManager;                         // 00409E85 [0xEAF4B4]
    void* blend = rs->field84;                                 // 00409E8A
    if (device) {                                             // 00409E93
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x14..-8]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 00409EB2
        device = mkdx::g_d3d10Device;                          // 00409EB4
    }
    rs->fieldA4 = blend;                                       // 00409EBA
    rs->fieldB0 = blend;                                       // 00409EC0
    void* colorTarget = renderer->field44E8;                   // 00409EC6
    if (device) {                                             // 00409ECC
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                             // 00409ED7
        device = mkdx::g_d3d10Device;                          // 00409ED9
    }
    rs->field9C = colorTarget;                                 // 00409EE3
    rs->fieldA8 = colorTarget;                                 // 00409EE9
    void* depthTarget = renderer->field44F8;                   // 00409EEF
    if (device) {                                             // 00409EF5
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, rs->byte44);                  // 00409F01
        device = mkdx::g_d3d10Device;                          // 00409F03
    }
    rs->fieldA0 = depthTarget;                                 // 00409F0C
    rs->fieldAC = depthTarget;                                 // 00409F12
    renderer->field449C = renderer->field4E8;                  // 00409F37
    rs = g_pRenderState;                                      // 00409F3D
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x34]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x30..-0x18]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                          // 00409F4E
    }
    rs->fieldB4 = 1;                                          // 00409F55
    void* submit = g_submitCtx;                                // 00409F50 [0xEC29C0]
    SetViewport(rs, 0, 0,
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x04),
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x08)); // 00409F6D
    if (device) {                                             // 00409F77
        void* present = g_presentCtx;                          // 00409F7B [0xEC29C4]
        u32 value = *reinterpret_cast<u32*>(static_cast<uint8_t*>(present) + 0x44);
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, value);                                   // 00409F8B
    }
    if (taskManager) {                                        // 00409F90
        FlushDrawBatch(taskManager, 2);                        // 00409F9A
    }
    if (g_pRenderState) {                                     // 00409FA5
        ReapplyCachedState(g_pRenderState);                    // 00409FA9
    }
}
// @lift 00409FF0
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 5   (device vtable +0x74, +0x68, +0x64, +0x60 and context +0x30)
// @cc custom 0 (this in EAX, moved to ESI at 00409FF8)
//
// Render-graph pass #4 of 40 (second scene target binding): binds the +0x44E0
// colour target, the +0x44F4 depth target and the +0x80 blend state, runs the
// +0x4468 context's +0x30 slot, publishes +0x4468 as the sprite context, binds
// the +0x4E8 MRT, flushes batch tags 3 and 4 and drains the object tail ring.
void RenderPass04SceneTargets2(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 00409FFA
        return;
    }
    void* taskManager = g_taskManager;                         // 0040A008 [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                      // 0040A00D [0xEAF49C]
    void* colorTarget = renderer->field44E0;                   // 0040A013
    void* device = mkdx::g_d3d10Device;                         // 0040A01C [0xEABAA8]
    if (device) {                                              // 0040A021
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                              // 0040A02C
        device = mkdx::g_d3d10Device;                           // 0040A02E
    }
    u32 stencilRef = rs->byte44;                                // 0040A033
    rs->field9C = colorTarget;                                  // 0040A037
    rs->fieldA8 = colorTarget;                                  // 0040A03D
    void* depthTarget = renderer->field44F4;                    // 0040A043
    if (device) {                                              // 0040A049
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, stencilRef);                   // 0040A055
        device = mkdx::g_d3d10Device;                           // 0040A057
    }
    rs->fieldA0 = depthTarget;                                  // 0040A05C
    rs->fieldAC = depthTarget;                                  // 0040A062
    void* blend = rs->field80;                                  // 0040A068
    if (device) {                                              // 0040A06E
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x14..-8]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040A08D
    }
    rs->fieldA4 = blend;                                        // 0040A08F
    rs->fieldB0 = blend;                                        // 0040A095
    void* ctx = renderer->field4468;                            // 0040A09B
    void** cvt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (*)(void*)>(cvt[0x30 / 4])(ctx);      // 0040A0A6
    g_spriteContext = renderer->field4468;                      // 0040A0B4 [0xEAF4C4]
    renderer->field449C = renderer->field4E8;                   // 0040A0C0
    void* depth2 = renderer->field8B8;                          // 0040A0C6
    rs = g_pRenderState;                                       // 0040A0CC
    void* mrt[8];
    mrt[0] = renderer->field449C;                               // [ebp-0x24]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                      // [ebp-0x20..-8]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth2);                            // 0040A0F9
    }
    rs->fieldB4 = 1;                                           // 0040A0FE
    if (taskManager) {                                         // 0040A108
        FlushDrawBatch(taskManager, 3);                         // 0040A112
        FlushDrawBatch(taskManager, 4);                         // 0040A11D
    }
    if (g_lineRingOwner) {                                     // 0040A127 [0xEAF4AC]
        ObjectTailConsumer(g_lineRingOwner);                   // 0040A12C
    }
}
}
// B12-render continuation 5, render group: render-graph passes 2 and 4.
#include <cstdint>
