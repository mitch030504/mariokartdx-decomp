// B12-render continuation 6, render group: render-graph pass 34 (HUD/sprite).
// Sibling of passes 39/40: colour +0x44E8 and depth +0x44F8 binds, singleton
// +0x188 under the D3D10 lock as MRT with a null depth target, viewport from
// the 0xEC29C0 object, then the 0xEC29C4 object's +0x44 through device +0x2C.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);              // 0x00847950
void SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void ReapplyCachedState();                              // 0x00847640 (this ECX = g_pRenderState)
// Out-of-batch helpers (tools/externals.tsv).
void network__member_00887FD0(void* arg);               // 0x00887FD0 (arg in EDX)
void render_quad_state_00836850();                      // 0x00836850
void render_object_member_00405D90();                   // 0x00405D90 (this ECX = [0xEAF4BC], in-batch)
void render_object_member_00405E70();                   // 0x00405E70 (this ECX = [0xEAF4BC])
// @lift 0040ED00
// @this ebx
// @class render::RendererTargets
// @branches 14
// @indirect 9   (device +0x64, +0x74, +0x68 twice, the two critical-section pointers, +0x60, +0x2C twice)
// @cc custom 1 (renderer on the stack, this in EBX; ret 4)
//
// Render-graph pass #34 of 40 (HUD/sprite): binds blend (+0x84), colour
// +0x44E8 and depth +0x44F8, reads the process singleton's +0x188 under the
// D3D10 lock, stores it to +0x449C and binds it as the only MRT with a null
// depth target, sets the viewport from 0xEC29C0, hands +0x4468+0x10B34 to the
// network member, pushes 0xEC29C4's +0x44 through device +0x2C, then runs the
// 0x847640 / 0x836850 / 0x405D90 / 0x405E70 housekeeping calls and flushes
// tag 0x22.
void RenderPass34HudSprite(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040ED0A
        return;
    }
    void* taskManager = g_taskManager;                         // 0040ED19 [0xEAF4B4], kept at [ebp-8]
    RenderStateView* rs = g_pRenderState;                      // 0040ED1E [0xEAF49C]
    void* blend = rs->field84;                                 // 0040ED24
    void* device = mkdx::g_d3d10Device;                         // 0040ED2D [0xEABAA8]
    if (device) {                                             // 0040ED32
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x18..-0xC]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040ED51
        device = mkdx::g_d3d10Device;                          // 0040ED53
    }
    rs->fieldA4 = blend;                                       // 0040ED58
    rs->fieldB0 = blend;                                       // 0040ED5E
    void* colorTarget = renderer->field44E8;                   // 0040ED64
    if (device) {                                             // 0040ED6A
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                             // 0040ED75
        device = mkdx::g_d3d10Device;                          // 0040ED77
    }
    u32 stencilRef = rs->byte44;                               // 0040ED7C
    rs->field9C = colorTarget;                                 // 0040ED80
    rs->fieldA8 = colorTarget;                                 // 0040ED86
    void* depthTarget = renderer->field44F8;                   // 0040ED8C
    if (device) {                                             // 0040ED92
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, stencilRef);                  // 0040ED9E
    }
    rs->fieldA0 = depthTarget;                                 // 0040EDA0
    rs->fieldAC = depthTarget;                                 // 0040EDA6
    ProcessSingleton* singleton = GetProcessSingleton();       // 0040EDAC
    if (g_lockEnabled) {                                      // 0040EDB1 [0xA5C33F]
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040EDC1 [0x943170]
    }
    void* mrt0 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);       // 0040EDCE
    if (g_lockEnabled) {                                      // 0040EDC7
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 0040EDDB [0x94316C]
    }
    renderer->field449C = mrt0;                                // 0040EDE4
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x28]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x24..-0xC]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                          // 0040EE1D
    }
    rs = g_pRenderState;                                      // 0040EDEA
    rs->fieldB4 = 1;                                          // 0040EE27
    void* submit = g_submitCtx;                                // 0040EE22 [0xEC29C0]
    SetViewport(rs, 0, 0,
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x04),
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x08)); // 0040EE3F
    void* networkArg = reinterpret_cast<uint8_t*>(renderer->field4468) + 0x10B34; // 0040EE50
    void* present = g_presentCtx;                              // 0040EE4A [0xEC29C4]
    network__member_00887FD0(networkArg);                     // 0040EE59
    if (device) {                                             // 0040EE63
        u32 value = *reinterpret_cast<u32*>(static_cast<uint8_t*>(present) + 0x44);
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, value);                                   // 0040EE73
        device = mkdx::g_d3d10Device;                          // 0040EE75
    }
    if (taskManager) {                                        // 0040EE7D
        FlushDrawBatch(taskManager, 0x1E);                     // 0040EE87
        device = mkdx::g_d3d10Device;                          // 0040EE8C
    }
    if (g_pRenderState) {                                     // 0040EE97
        ReapplyCachedState();                                 // 0040EE9B (this ECX = g_pRenderState, LIKELY)
        device = mkdx::g_d3d10Device;                          // 0040EEA0
    }
    if (g_fullscreenQuadArg) {                                 // 0040EEA5 [0xEAF4A8]
        render_quad_state_00836850();                         // 0040EEAE
        device = mkdx::g_d3d10Device;                          // 0040EEB3
    }
    void* depth2 = renderer->field44F8;                        // 0040EEB8
    if (device) {                                             // 0040EEC2
        u32 ref = rs->byte44;                                  // 0040EEBE
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth2, ref);                             // 0040EECE
        rs->fieldA0 = depth2;                                  // 0040EED0
    }
    if (g_objectBC) {                                         // 0040EEDC [0xEAF4BC]
        render_object_member_00405D90();                       // 0040EEE0 (this ECX = [0xEAF4BC])
        render_object_member_00405E70();                       // 0040EEEB (this ECX = [0xEAF4BC])
    }
    {
        void* networkArg2 = reinterpret_cast<uint8_t*>(renderer->field4468) + 0x10B34; // 0040EEF9
        network__member_00887FD0(networkArg2);                 // 0040EEFF
    }
    if (device) {                                             // 0040EF09
        // [ebp+8] was overwritten with the render state at 0040EE08, so the
        // word handed to device +0x2C is read from render state +0x44.
        u32 value = *reinterpret_cast<u32*>(reinterpret_cast<uint8_t*>(rs) + 0x44);
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, value);                                   // 0040EF19
    }
    if (taskManager) {                                        // 0040EF1E
        FlushDrawBatch(taskManager, 0x22);                     // 0040EF28
    }
}
}
