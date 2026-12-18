// B12-render continuation 5, render group: HUD sprite passes 39 and 40.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);              // 0x00847950
void SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
// Out-of-batch helpers (tools/externals.tsv).
void network__member_00887FD0(void* arg);               // 0x00887FD0 (arg in EDX)
void d3d10_resource__helper_00849660(void* arg);        // 0x00849660
// @lift 0040EF50
// @this ebx
// @class render::RendererTargets
// @branches 8
// @indirect 7   (device vtable +0x64, +0x74, +0x68, +0x60, +0x2C and the two critical-section pointers)
// @cc custom 1 (renderer on the stack, this in EBX)
//
// Render-graph pass #39 of 40 (HUD/sprite): rebinds blend, +0x44E8 colour and
// +0x44F8 depth targets, takes the D3D10 lock around the +0x188 read of the
// process singleton, binds it as MRT with a null depth target, sets the
// viewport, hands +0x4468+0x10B34 to the network member and flushes tag 0x23.
void RenderPass39HudSprite(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040EF5A
        return;
    }
    void* taskManager = g_taskManager;                         // 0040EF69 [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                      // 0040EF6E [0xEAF49C]
    void* blend = rs->field84;                                 // 0040EF74
    void* device = mkdx::g_d3d10Device;                         // 0040EF7D [0xEABAA8]
    if (device) {                                             // 0040EF82
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040EFA1
        device = mkdx::g_d3d10Device;                          // 0040EFA3
    }
    rs->fieldA4 = blend;                                       // 0040EFA8
    rs->fieldB0 = blend;                                       // 0040EFAE
    void* colorTarget = renderer->field44E8;                   // 0040EFB4
    if (device) {                                             // 0040EFBA
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                             // 0040EFC5
        device = mkdx::g_d3d10Device;                          // 0040EFC7
    }
    rs->field9C = colorTarget;                                 // 0040EFD0
    rs->fieldA8 = colorTarget;                                 // 0040EFD6
    void* depthTarget = renderer->field44F8;                   // 0040EFDC
    if (device) {                                             // 0040EFE2
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, rs->byte44);                  // 0040EFEE
        device = mkdx::g_d3d10Device;                          // 0040EFF0
    }
    rs->fieldA0 = depthTarget;                                 // 0040EFF0
    rs->fieldAC = depthTarget;                                 // 0040EFF6
    ProcessSingleton* singleton = GetProcessSingleton();       // 0040EFFC
    if (g_lockEnabled) {                                      // 0040F00A [0xA5C33F]
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040F011 [0x943170]
    }
    void* mrt0 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);       // 0040F01E
    if (g_lockEnabled) {                                      // 0040F024
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 0040F02B [0x94316C]
    }
    renderer->field449C = mrt0;                                // 0040F034
    rs = g_pRenderState;                                      // 0040F03A
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x28]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x24..-0x0C]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                          // 0040F06D
    }
    rs->fieldB4 = 1;                                          // 0040F077
    void* submit = g_submitCtx;                                // 0040F072 [0xEC29C0]
    SetViewport(rs, 0, 0,
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x04),
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x08)); // 0040F08F
    void* networkArg = reinterpret_cast<uint8_t*>(renderer->field4468) + 0x10B34; // 0040F094-F0A0
    void* present = g_presentCtx;                              // 0040F09A [0xEC29C4]
    network__member_00887FD0(networkArg);                     // 0040F0A6
    if (device) {                                             // 0040F0B0
        u32 value = *reinterpret_cast<u32*>(static_cast<uint8_t*>(present) + 0x44);
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, value);                                   // 0040F0BE
    }
    if (taskManager) {                                        // 0040F0C3
        FlushDrawBatch(taskManager, 0x23);                     // 0040F0CD
    }
}
// @lift 0040F0E0
// @this ebx
// @class render::RendererTargets
// @branches 9
// @indirect 8   (device vtable +0x64, +0x74, +0x68 twice, +0x60, +0x2C and the two critical-section pointers)
// @cc custom 1 (renderer on the stack, this in EBX)
//
// Render-graph pass #40 of 40 (HUD/sprite): the pass-39 skeleton without the
// +0x44A5 guard. The depth target is bound twice (before and after the
// singleton/lock block), the second bind feeding the final +0xA0 store, and
// the pass finishes by calling 0x849660 on the saved +0xEAF4A4 object and
// flushing tag 0x24.
void RenderPass40HudSprite(RendererTargets* renderer)
{
    void* eaf4a4 = g_resourceA4;                               // 0040F0E6 [0xEAF4A4]
    void* taskManager = g_taskManager;                         // 0040F0EB [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                      // 0040F0FF [0xEAF49C]
    void* blend = rs->field84;                                 // 0040F105
    void* device = mkdx::g_d3d10Device;                         // 0040F0F9 [0xEABAA8]
    if (device) {                                             // 0040F10E
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                       // 0040F12D
        device = mkdx::g_d3d10Device;                          // 0040F12F
    }
    rs->fieldA4 = blend;                                       // 0040F134
    rs->fieldB0 = blend;                                       // 0040F13A
    void* colorTarget = renderer->field44E8;                   // 0040F140
    if (device) {                                             // 0040F146
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
            device, colorTarget);                             // 0040F151
        device = mkdx::g_d3d10Device;                          // 0040F153
    }
    rs->field9C = colorTarget;                                 // 0040F15C
    rs->fieldA8 = colorTarget;                                 // 0040F162
    void* depthTarget = renderer->field44F8;                   // 0040F168
    if (device) {                                             // 0040F16E
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, rs->byte44);                  // 0040F17A
    }
    rs->fieldA0 = depthTarget;                                 // 0040F17C
    rs->fieldAC = depthTarget;                                 // 0040F182
    ProcessSingleton* singleton = GetProcessSingleton();       // 0040F188
    if (g_lockEnabled) {                                      // 0040F196
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040F19D
    }
    void* mrt0 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);       // 0040F1AA
    if (g_lockEnabled) {                                      // 0040F1B0
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 0040F1B7
    }
    renderer->field449C = mrt0;                                // 0040F1C0
    rs = g_pRenderState;                                      // 0040F1C6
    void* mrt[8];
    mrt[0] = renderer->field449C;                              // [ebp-0x2C]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x28..-0x10]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                          // 0040F1F9
    }
    rs->fieldB4 = 1;                                          // 0040F203
    void* submit = g_submitCtx;                                // 0040F1FE [0xEC29C0]
    SetViewport(rs, 0, 0,
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x04),
                *reinterpret_cast<int*>(static_cast<uint8_t*>(submit) + 0x08)); // 0040F21B
    void* networkArg = reinterpret_cast<uint8_t*>(renderer->field4468) + 0x10B34; // 0040F220-F22C
    void* present = g_presentCtx;                              // 0040F226 [0xEC29C4]
    network__member_00887FD0(networkArg);                     // 0040F232
    if (device) {                                             // 0040F23C
        u32 value = *reinterpret_cast<u32*>(static_cast<uint8_t*>(present) + 0x44);
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, value);                                   // 0040F24A
        device = mkdx::g_d3d10Device;                          // 0040F24C
    }
    depthTarget = renderer->field44F8;                         // 0040F251
    if (device) {                                             // 0040F25B
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depthTarget, rs->byte44);                  // 0040F267
    }
    rs->fieldA0 = depthTarget;                                 // 0040F26C
    if (eaf4a4) {                                             // 0040F272
        d3d10_resource__helper_00849660(eaf4a4);               // 0040F277
    }
    if (taskManager) {                                        // 0040F27F
        FlushDrawBatch(taskManager, 0x24);                     // 0040F289
    }
}
}
