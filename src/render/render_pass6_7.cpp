// B12-render continuation 5, render group: render-graph passes 6 and 7.
#include <cstdint>
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
#include "mkdx/render/RenderSubsys.h"
#include "mkdx/render/VfxCurve.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);              // 0x00847950
void SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void ReapplyCachedState(RenderStateView* state);        // 0x00847640
void clAppCameraManager__update(void* manager);         // 0x008324F0
// Out-of-batch helpers (tools/externals.tsv).
void sprite_draw_batch_mode0_00847D70(void* batch);     // 0x00847D70
void clXnContBase__member_00413350();                   // 0x00413350
void clRaceStateLiveWait__member_00411050();            // 0x00411050
void fpu_heavy_transform_geometry_0041B3C0(void* arg);  // 0x0041B3C0
void d3d10_resource_effect_registry_0041B120(void* arg); // 0x0041B120
// @lift 0040A7E0
// @this edi
// @class render::RendererTargets
// @branches 8
// @indirect 1   (device vtable +0x60)
// @extra 0x16D4 0x4510
// @cc custom 0 (this in EDI)
//
// Render-graph pass #6 of 40 (G-buffer bind): re-applies the cached state,
// publishes the +0x4E8 MRT, fills the context at +0x4468 (texture/MRT pointer,
// record base +0x16D4 + index*0x144, the two +0x5F4C/+0x5F50 floats), advances
// the 0x144-byte record index from the +0x04 angle and clamps it to +0x00,
// calls the two context services, forwards the +0x4478 render-context words
// when +0x5E61 is set, uploads the +0x5F00 float4 and runs the transform and
// effect-registry helpers.
void RenderPass06GbufferBind(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040A7E6
        return;
    }
    // ECX is not set up in the lift; the render state is the LIKELY this.
    ReapplyCachedState(g_pRenderState);                        // 0040A7FB [0xEAF49C]
    void* device = mkdx::g_d3d10Device;                         // 0040A80C [0xEABAA8]
    renderer->field449C = renderer->field4E8;                   // 0040A814
    RenderStateView* rs = g_pRenderState;                      // 0040A81A
    void* mrt[8];
    mrt[0] = renderer->field4E8;                                // [ebp-0x28]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                      // [ebp-0x24..-0x0C]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, renderer->field8B8);                // 0040A845
    }
    rs->fieldB4 = 1;                                           // 0040A847
    void* ctx = renderer->field4468;                            // 0040A851
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x11180) = 0; // 0040A859
    *reinterpret_cast<void**>(static_cast<uint8_t*>(ctx) + 0x11184) =
        renderer->byte5E60 ? static_cast<void*>(renderer->field4510) : nullptr; // 0040A85F-A878
    *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(ctx) + 0x11188) =
        renderer->field16D4 + g_effectIndex * 0x144;           // 0040A87E-A8A0
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x1119C) = renderer->float5F4C; // 0040A8AC
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x111A0) = renderer->float5F50; // 0040A8BE
    if (g_frameStepGate == 0) {                                // 0040A88C [0xEAD0D2]
        // x87 compare 1.0 vs +0x08 tests only the unordered flag; `x == x` is
        // the same test in C (false only for NaN).
        if (renderer->float08 == renderer->float08) {           // 0040A8CE
            renderer->float08 -= 1.0f;                          // 0040A8DC (g_hermite1)
            ++g_effectIndex;                                   // 0040A8DB [0xEC29B8]
        }
    }
    renderer->float08 += renderer->float04;                     // 0040A8EB
    if (g_effectIndex >= *reinterpret_cast<int32_t*>(renderer)) { // 0040A8F6 [+0x00]
        g_effectIndex = 0;                                     // 0040A8F8
    }
    if (g_viewManager) {                                       // 0040A8FE [0xEAD0B8]
        clXnContBase__member_00413350();                        // 0040A906
    }
    if (g_renderSubsys2) {                                     // 0040A90B [0xEAD0BC]
        clRaceStateLiveWait__member_00411050();                 // 0040A913
    }
    void* ctx2 = renderer->field4468;                           // 0040A91F
    if (renderer->byte5E61) {                                   // 0040A918
        void* a = renderer->field4478;                          // 0040A927
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx2) + 0x111C4) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C); // 0040A933
        a = renderer->field4478;                                // 0040A939
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770); // 0040A93F
        ctx2 = renderer->field4468;                             // 0040A945
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C); // 0040A94B
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx2) + 0x111C8) = v1; // 0040A951
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx2) + 0x111CC) = v0; // 0040A957
    } else {
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx2) + 0x111B8) = 0; // 0040A95F
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(renderer->field4468) + 0x111C4) = 0; // 0040A96B
    }
    ctx2 = renderer->field4468;                                 // 0040A977
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx2) + 0x111D8) = renderer->float5F00; // 0040A98F
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx2) + 0x111DC) = renderer->float5F04; // 0040A998
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx2) + 0x111E0) = renderer->float5F08; // 0040A9A1
    *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx2) + 0x111E4) = 1.0f; // 0040A9A9
    fpu_heavy_transform_geometry_0041B3C0(renderer->field4468); // 0040A9B6
    d3d10_resource_effect_registry_0041B120(renderer->field4468); // 0040A9C2
}
// @lift 0040AD80
// @this esi
// @class render::RendererTargets
// @branches 3
// @indirect 3   (device vtable +0x68 and +0x60 twice; SetViewport is a direct call)
// @cc custom 0 (this in EAX, moved to ESI at 0040AD88)
//
// Render-graph pass #7 of 40 (forward camera/state): when +0x450C is set it
// swaps the camera block's +0x30 float for the +0xA18408 constant (also
// mirrored at +0x1D8/+0xBC8), updates the camera, binds the MRT, runs the
// sprite batch, then restores the saved float and updates again; otherwise it
// binds the +0x4500 depth target with stencil 0, binds the MRT and sets the
// viewport.
void RenderPass07ForwardCamera(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040AD8A
        return;
    }
    RenderStateView* rs = g_pRenderState;                      // 0040AD9F
    if (renderer->field450C != 0) {                            // 0040AD98
        void* ctx = renderer->field446C;                        // 0040ADAB
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x10670) =
            reinterpret_cast<u32>(renderer->field4504);         // 0040ADB7
        g_spriteContext = ctx;                                 // 0040ADC3 [0xEAF4C4]
        RenderStateB0* ss = g_spriteState;                      // 0040ADBD [0xEAF4B0]
        float saved = *reinterpret_cast<float*>(
            reinterpret_cast<uint8_t*>(ss) + ss->indexEEC * 0x1A8 + 0x30); // 0040ADD4
        float one = g_float_A18408;                            // 0040ADDB [0xA18408]
        ss->float30 = one;                                     // 0040ADE1
        ss->float1D8 = one;                                    // 0040ADEA
        ss->floatBC8 = one;                                    // 0040ADF5
        clAppCameraManager__update(ss);                        // 0040AE02
        {
            void* device = mkdx::g_d3d10Device;                // 0040AE0D
            RenderStateView* rs2 = g_pRenderState;             // 0040AE19
            void* mrt[8];
            mrt[0] = renderer->field4E8;                       // [ebp-0x24]
            for (int i = 1; i < 8; ++i) {
                mrt[i] = nullptr;                              // [ebp-0x20..-0x08]
            }
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                device, 8, mrt, renderer->field8B8);            // 0040AE46
            rs2->fieldB4 = 1;                                  // 0040AE48
        }
        sprite_draw_batch_mode0_00847D70(renderer->field450C);  // 0040AE5A
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(renderer->field446C) + 0x10670) = 0; // 0040AE68
        ss = g_spriteState;                                    // 0040AE6E
        ss->float30 = saved;                                   // 0040AE74
        ss->float1D8 = saved;                                   // 0040AE7C
        ss->floatBC8 = saved;                                  // 0040AE88
        clAppCameraManager__update(ss);                        // 0040AE95
    } else {
        void* device = mkdx::g_d3d10Device;                     // 0040AEA1
        void* depth = renderer->field4500;                      // 0040AEA7
        if (device) {                                          // 0040AEAD
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                device, depth, 0);                             // 0040AEBA
            device = mkdx::g_d3d10Device;                       // 0040AEBC
        }
        rs->fieldA0 = depth;                                   // 0040AEC2
        {
            RenderStateView* rs2 = g_pRenderState;             // 0040AED4
            void* mrt[8];
            mrt[0] = renderer->field4E8;                        // [ebp-0x24]
            for (int i = 1; i < 8; ++i) {
                mrt[i] = nullptr;
            }
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                device, 8, mrt, renderer->field8B8);            // 0040AF01
            rs2->fieldB4 = 1;                                   // 0040AF08
        }
        void* submit = g_submitCtx;                             // 0040AF03 [0xEC29C0]
        SetViewport(rs, 0, 0,
                    *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x04),
                    *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x08)); // 0040AF20
    }
}
}
