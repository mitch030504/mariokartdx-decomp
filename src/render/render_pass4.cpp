// B12-render continuation 4, render group: render-graph pass 38 (MRT rebind).
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// @lift 0040B500
// @this esi
// @class render::RendererTargets
// @branches 2
// @indirect 2   (device vtable +0x60, once per MRT bind)
// @cc custom 0 (this in EAX, moved to ESI at 0040B507)
//
// Render-graph pass #38 of 40: binds the 8-slot MRT array twice - first the
// pass MRT (+0x449C) with a null depth target, then the same MRT with the
// +0x8B8 depth target - marking the render-state bind counter (+0xB4) after
// each bind, with a batch-0x1C flush in between.
void RenderPass38MrtRebind(void* self)
{
    RendererTargets* renderer = reinterpret_cast<RendererTargets*>(self);
    if (renderer->byte44A5) {                              // 0x0040B509
        return;
    }
    {
        void* device = mkdx::g_d3d10Device;                // 0x0040B51C [0xEABAA8]
        RenderStateView* rs = g_pRenderState;              // 0x0040B525 [0xEAF49C]
        void* mrt[8];
        mrt[0] = renderer->field449C;                      // [ebp-0x20]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                             // [ebp-0x1C..-4]
        }
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, nullptr);                      // 0x0040B551 (no null test in the guest)
        rs->fieldB4 = 1;                                  // 0x0040B553
    }
    void* taskManager = g_taskManager;                    // 0x0040B55D [0xEAF4B4]
    if (taskManager) {                                    // 0x0040B564
        FlushDrawBatch(taskManager, 0x1C);                 // 0x0040B56C
    }
    {
        void* device = mkdx::g_d3d10Device;                // 0x0040B57D
        RenderStateView* rs = g_pRenderState;              // 0x0040B583
        void* depth = renderer->field8B8;                  // 0x0040B577
        void* mrt[8];
        mrt[0] = renderer->field449C;                      // [ebp-0x40]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                             // [ebp-0x3C..-0x24]
        }
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, depth);                        // 0x0040B5B0
        rs->fieldB4 = 1;                                  // 0x0040B5B2
    }
}
}
