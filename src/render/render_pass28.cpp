// B12-render continuation 5, render group: render-graph pass 28 (MRT rebind).
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040B230
// @this esi
// @class render::RendererTargets
// @branches 2
// @indirect 2   (device vtable +0x60, once per MRT bind)
// @cc custom 0 (this in EAX, moved to ESI at 0040B237)
//
// Render-graph pass #28 of 40: binds the 8-slot MRT array twice - first the
// pass MRT (+0x449C) with a null depth target, then the same MRT with the
// +0x8B8 depth target - marking the render-state bind counter (+0xB4) after
// each bind, with a batch-0x11 flush in between. Same skeleton as pass 38
// (0x0040B500), which uses batch tag 0x1C.
void RenderPass28MrtRebind(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                              // 0040B239
        return;
    }
    {
        void* device = mkdx::g_d3d10Device;                // 0040B24C [0xEABAA8]
        RenderStateView* rs = g_pRenderState;              // 0040B255 [0xEAF49C]
        void* mrt[8];
        mrt[0] = renderer->field449C;                      // [ebp-0x20]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                             // [ebp-0x1C..-4]
        }
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                      // 0040B281 (no null test in the guest)
        rs->fieldB4 = 1;                                  // 0040B283
    }
    void* taskManager = g_taskManager;                    // 0040B28D [0xEAF4B4]
    if (taskManager) {                                    // 0040B292
        FlushDrawBatch(taskManager, 0x11);                 // 0040B29C
    }
    {
        void* device = mkdx::g_d3d10Device;                // 0040B2AD
        RenderStateView* rs = g_pRenderState;              // 0040B2B3
        void* depth = renderer->field8B8;                  // 0040B2A7
        void* mrt[8];
        mrt[0] = renderer->field449C;                      // [ebp-0x40]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                             // [ebp-0x3C..-0x24]
        }
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth);                        // 0040B2E0
        rs->fieldB4 = 1;                                  // 0040B2E2
    }
}
}
