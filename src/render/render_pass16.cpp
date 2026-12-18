// B12-render continuation 7, render group: render-graph pass 16.
// The pass selector +0x34C picks between the full pass (2, with the
// render-manager camera-record section) and a simple target/render-state pass
// (1); anything else returns at once. The +0x44A5 skip byte is shared with
// every other pass.
#include <cstdint>
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void* SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void BindSingleRenderTarget(void* target, u32 value); // 0x0040F380
void DrawQuadCached(void* context, int x, int y);     // 0x008476C0
void SpriteDrawBatchMode1(void* batch);               // 0x00847DC0
// Out-of-batch helpers (tools/externals.tsv).
void clAppCameraManager__update(void* manager);       // 0x008324F0
void sprite_draw_batch_mode0_00847D70(void* batch);   // 0x00847D70 (argument in EAX)
// The object at 0x00EC29C0: only its +0x04/+0x08 dimensions are established
// here (the same object is g_submitCtx in RenderPass2.h).
struct SubmitDimensions {
    uint8_t pad00[4]; // +0x00
    int32_t width;   // +0x04
    int32_t height;  // +0x08
};
// @lift 0040D9F0
// @this esi
// @class render::RendererTargets
// @branches 14
// @indirect 8
// @extra 0x4510 0x5EB4
// @cc custom 0 (this arrives in EAX and is moved to ESI; no stack arguments)
//
// Render-graph pass #16 of 40: when +0x34C == 2 it saves a half-size viewport
// from 0xEC29C0, and - if +0x450C is set - swaps the render-manager camera
// distance (+0x30/+0x1D8) around a camera-manager update, binds +0x770 through
// 0x40F380's single-target path and the 0x847D70 batch, restores the distance,
// then runs the shared pass tail (context +0x30, jitter mirror, +0x5F00 float4,
// blend +0x84 / depth +0x44F4, MRT slot 0 = +0x770 with null depth, the
// 0xEAEE84 sprite batch and the saved viewport). When +0x34C == 1 it binds
// +0x44E8 through device +0x74 and +0x44F8 through +0x68, rebinds +0x770 and
// draws the 0x3D8 quad with half-size dimensions.
void RenderPass16ForwardCameraAlpha(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040D9FA
        return;
    }
    if (renderer->field34C == 1) {                              // 0040DA08/0F
        goto simplePass;
    }
    if (renderer->field34C != 2) {                              // 0040DA15/16
        return;
    }
    {
        SubmitDimensions* dims = reinterpret_cast<SubmitDimensions*>(g_submitCtx); // 0040DA1C [0xEC29C0]
        RenderStateView* rs = g_pRenderState;                  // 0040DA25 [0xEAF49C]
        SetViewport(rs, 0, 0, dims->width / 2, dims->height / 2); // 0040DA41
    }
    if (renderer->field450C) {                                 // 0040DA46
        void* owner = renderer->field446C;                      // 0040DA52
        *reinterpret_cast<void**>(static_cast<uint8_t*>(owner) + 0x10670) =
            renderer->field4504;                               // 0040DA5E
        void* mgr = g_renderManagerEAF4B0;                      // 0040DA64 [0xEAF4B0]
        g_spriteContext = owner;                               // 0040DA6A [0xEAF4C4]
        u32 index = *reinterpret_cast<u32*>(static_cast<uint8_t*>(mgr) + 0xEEC); // 0040DA6F
        float saved = *reinterpret_cast<float*>(
            static_cast<uint8_t*>(mgr) + index * 0x1A8 + 0x30); // 0040DA75-7B, [ebp-4]
        float lensflare = g_float_A18408;                       // 0040DA82 [0xA18408]
        *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x30) = lensflare; // 0040DA88
        *reinterpret_cast<float*>(static_cast<uint8_t*>(
            g_renderManagerEAF4B0) + 0x1D8) = lensflare;       // 0040DA91
        clAppCameraManager__update(g_renderManagerEAF4B0);     // 0040DA9D
        BindSingleRenderTarget(renderer->field770, 0);          // 0040DAAA
        sprite_draw_batch_mode0_00847D70(renderer->field450C); // 0040DAB7 (argument in EAX)
        void* restoreOwner = renderer->field446C;               // 0040DABF
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(restoreOwner) + 0x10670) = 0; // 0040DAC5
        *reinterpret_cast<float*>(static_cast<uint8_t*>(
            g_renderManagerEAF4B0) + 0x30) = saved;            // 0040DAD0
        *reinterpret_cast<float*>(static_cast<uint8_t*>(
            g_renderManagerEAF4B0) + 0x1D8) = saved;           // 0040DAD9
        clAppCameraManager__update(g_renderManagerEAF4B0);     // 0040DAE6
    }
    {
        // Shared pass tail.
        RenderStateView* rs = g_pRenderState;                  // 0040DAF6
        void* ctx = renderer->field447C;                        // 0040DAEB
        void** cvt = *reinterpret_cast<void***>(ctx);
        reinterpret_cast<void (*)()>(cvt[0x30 / 4])();         // 0040DAFC (ECX = ctx)
        ctx = renderer->field447C;                              // 0040DAFE
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0040DB04
        if (renderer->byte5E61) {                               // 0040DB0A
            void* a = renderer->field4478;                      // 0040DB12
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x107D0) =
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040DB24
            u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040DB30
            u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040DB3C
            ctx = renderer->field447C;                          // 0040DB36
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x107D4) = v1; // 0040DB42
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x107D8) = v0; // 0040DB48
        } else {
            ctx = renderer->field447C;                          // 0040DB50
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x107CC) = 0; // 0040DB56
            ctx = renderer->field447C;                          // 0040DB5C
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x107D0) = 0; // 0040DB62
        }
        float f04 = renderer->float5F04;                        // 0040DB68, [ebp-4]
        float f08 = renderer->float5F08;                        // 0040DB7D, [ebp-8]
        ctx = renderer->field447C;                              // 0040DB6E
        *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x107E4) = renderer->float5F00; // 0040DB8C
        *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x107E8) = f04; // 0040DB95
        *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x107EC) = f08; // 0040DB9E
        *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x107F0) = 1.0f; // 0040DBA6
        void* device = mkdx::g_d3d10Device;                      // 0040DB74 [0xEABAA8]
        void* blend = rs->field84;                              // 0040DBAC
        if (device) {                                          // 0040DBB2
            float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};        // [ebp-0x1C..-0x10]
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
                device, blend, factors, -1);                    // 0040DBD1
            device = mkdx::g_d3d10Device;                       // 0040DBD3
        }
        u32 stencilRef = rs->byte44;                            // 0040DBD9
        rs->fieldA4 = blend;                                    // 0040DBDD
        rs->fieldB0 = blend;                                    // 0040DBE3
        void* depth = renderer->field44F4;                      // 0040DBE9
        if (device) {                                          // 0040DBEF
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                device, depth, stencilRef);                     // 0040DBFB
            device = mkdx::g_d3d10Device;                       // 0040DBFD
        }
        rs->fieldA0 = depth;                                   // 0040DC03
        rs->fieldAC = depth;                                   // 0040DC09
        {
            void* pub = renderer->field447C;                    // 0040DC16
            g_spriteContext = pub;                             // 0040DC1C [0xEAF4C4]
            *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
                renderer->byte5E60                               // 0040DC0F
                    ? static_cast<void*>(renderer->field4510)
                    : nullptr;                                  // 0040DC24-2E
        }
        *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field447C) + 0x10804) =
            &renderer->field5EB4;                              // 0040DC3A-40
        {
            void* mrt[8];
            mrt[0] = renderer->field770;                        // [ebp-0x3C]
            for (int i = 1; i < 8; ++i) {
                mrt[i] = nullptr;                              // [ebp-0x38..-0x20]
            }
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                device, 8, mrt, nullptr);                        // 0040DC7A
        }
        rs->fieldB4 = 1;                                       // 0040DC7C
        *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0040DC8C
        if (g_global_EAEE84) {                                 // 0040DC93
            void* obj = *reinterpret_cast<void**>(
                static_cast<uint8_t*>(g_global_EAEE84) + 0x38); // 0040DC9C
            int32_t index = static_cast<int32_t>(
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x18CB90)); // 0040DC9F
            if (index >= 0) {                                  // 0040DCA7
                void** table = *reinterpret_cast<void***>(
                    static_cast<uint8_t*>(obj) + 0x2594);      // 0040DCA9
                if (table[index] != nullptr) {                  // 0040DCAF-B6
                    SpriteDrawBatchMode1(table[index]);         // 0040DCBA (argument in EAX)
                }
            }
        }
        SubmitDimensions* dims = reinterpret_cast<SubmitDimensions*>(g_submitCtx); // 0040DCBF
        SetViewport(rs, 0, 0, dims->width, dims->height);       // 0040DCD3
    }
    return;

simplePass:
    {
        void* device = mkdx::g_d3d10Device;                      // 0040DCDF
        RenderStateView* rs = g_pRenderState;                  // 0040DCE5
        void* blend = rs->field84;                              // 0040DCEB
        if (device) {                                          // 0040DCF1
            float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};        // [ebp-0x1C..-0x10]
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
                device, blend, factors, -1);                    // 0040DD10
            device = mkdx::g_d3d10Device;                       // 0040DD12
        }
        rs->fieldA4 = blend;                                    // 0040DD18
        rs->fieldB0 = blend;                                    // 0040DD1E
        void* color = renderer->field44E8;                      // 0040DD24
        if (device) {                                          // 0040DD2A
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
                device, color);                                // 0040DD35
            device = mkdx::g_d3d10Device;                       // 0040DD37
        }
        rs->field9C = color;                                   // 0040DD41
        rs->fieldA8 = color;                                   // 0040DD47
        void* depth = renderer->field44F8;                      // 0040DD4D
        u32 stencilRef = rs->byte44;                            // 0040DD3D
        if (device) {                                          // 0040DD53
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                device, depth, stencilRef);                     // 0040DD5F
            device = mkdx::g_d3d10Device;                       // 0040DD61
        }
        rs->fieldA0 = depth;                                   // 0040DD6A
        rs->fieldAC = depth;                                   // 0040DD70
        {
            void* mrt[8];
            mrt[0] = renderer->field770;                        // [ebp-0x3C]
            for (int i = 1; i < 8; ++i) {
                mrt[i] = nullptr;                              // [ebp-0x38..-0x20]
            }
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                device, 8, mrt, nullptr);                        // 0040DDA6
        }
        rs->fieldB4 = 1;                                       // 0040DDAD
        SubmitDimensions* dims = reinterpret_cast<SubmitDimensions*>(g_submitCtx); // 0040DDA8
        SetViewport(rs, 0, 0, dims->width, dims->height);       // 0040DDC5
        DrawQuadCached(reinterpret_cast<uint8_t*>(renderer) + 0x3D8,
                       dims->width / 2, dims->height / 2);      // 0040DDE9
    }
}
}
