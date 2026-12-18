// B12-render continuation 6, render group: render-graph pass 1 (frame target
// clear). Takes the D3D10 lock around the singleton MRT reads, binds the MRT,
// feeds three float4s to device slot +0x8C and clears +0x8B8 through +0x90.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// @lift 004096E0
// @this ebx
// @class render::RendererTargets
// @branches 8
// @indirect 11  (device +0x60, +0x8C x3, +0x90 and the six critical-section calls)
// @cc custom 1 (renderer on the stack, this in EBX; ret 4)
//
// Render-graph pass #1 of 40 (frame target clear): binds the singleton's +0x188
// as the only MRT with depth +0x8B8, then - when +0x44A4 and +0x450C are both
// clear - pushes two float4s built from the render state (w = 0.0 and w =
// +0x0C) through device +0x8C together with +0x4E8 and the singleton +0x188,
// and a zero float4 with +0x9F8. Finally clears +0x8B8 through device +0x90.
// The /GS cookie (0xA57ABC, 0x8C68A1) is compiler-generated and omitted.
void RenderPass01FrameTargetsClear(RendererTargets* renderer)
{
    void* depth = renderer->field8B8;                          // 004096F4, kept at [ebp-0x2C]
    RenderStateView* rs = g_pRenderState;                      // 004096FB [0xEAF49C]
    ProcessSingleton* singleton = GetProcessSingleton();       // 00409705
    if (g_lockEnabled) {                                      // 0040970A [0xA5C33F]
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040971A [0x943170]
    }
    void* mrt0 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);        // 00409727
    if (g_lockEnabled) {                                      // 00409720
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 00409737 [0x94316C]
    }
    void* device = mkdx::g_d3d10Device;                         // 00409740 [0xEABAA8]
    void* mrt[8];
    mrt[0] = mrt0;                                            // [ebp-0x60]
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                     // [ebp-0x5C..-0x44]
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth);                            // 00409776
    }
    rs->fieldB4 = 1;                                          // 00409778
    singleton = GetProcessSingleton();                         // 00409788
    if (g_lockEnabled) {                                      // 0040978D
        g_pfnEnterCriticalSection(g_d3d10Lock);                // 0040979E
    }
    void* mrt1 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(singleton) + 0x188);        // 004097AE
    if (g_lockEnabled) {                                      // 004097A4
        g_pfnLeaveCriticalSection(g_d3d10Lock);                // 004097BE
    }
    renderer->field449C = mrt1;                                // 004097D0
    // +0x44A4 clear and +0x450C null gate the two matrix uploads.
    if (!renderer->byte44A4 && !renderer->field450C) {          // 004097C4-D6/DF
        float m0[4];
        m0[0] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x00); // [ebp-0x18]
        m0[1] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x04); // [ebp-0x14]
        m0[2] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x08); // [ebp-0x10]
        m0[3] = 0.0f;                                          // [ebp-0xC] (fldz, rounded)
        {
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
                device, renderer->field4E8, m0);                // 00409853
        }
        float m1[4];
        m1[0] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x00);
        m1[1] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x04);
        m1[2] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x08);
        m1[3] = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rs) + 0x0C); // [ebp-0x30]
        singleton = GetProcessSingleton();                     // 0040986C
        if (g_lockEnabled) {                                  // 00409871
            g_pfnEnterCriticalSection(g_d3d10Lock);            // 00409881
        }
        void* mrt2 = *reinterpret_cast<void**>(
            reinterpret_cast<uint8_t*>(singleton) + 0x188);    // 0040988E
        if (g_lockEnabled) {                                  // 00409887
            g_pfnLeaveCriticalSection(g_d3d10Lock);            // 0040989B
        }
        {
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
                device, mrt2, m1);                             // 004098AF
        }
    }
    {
        float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};              // [ebp-0x28..-0x1C]
        {
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
                device, renderer->field9F8, zero);              // 004098D3
        }
    }
    {
        // Opaque device call, six stack arguments
        // (device, +0x8B8, 3, 1.0f, device vtable, 0) through slot +0x90,
        // the same shape as passes 32/35. Argument roles not established.
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, int, float, void*, int)>(
            vt[0x90 / 4])(device, renderer->field8B8, 3, 1.0f,
                         static_cast<void*>(vt), 0);             // 004098EF
    }
}
}
