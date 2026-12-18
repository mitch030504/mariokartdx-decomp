// B12-render continuation 5, render group: render-graph pass 27.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// Out-of-batch helper (tools/externals.tsv).
void clAppCameraManager__update(void* manager); // 0x008324F0
// @lift 0040E920
// @branches 1
// @indirect 0
//
// Render-graph pass #27 of 40 (ortho camera switch). Derives an orthographic
// projection from the active camera's pixel dimensions - half extents are
// viewW/viewH scaled by the two doubles at 0xA17740/0xA177D8 - stores it into
// the shared render-state projection terms (+0x198..+0x1A4, left/right and
// top/bottom with their signs), switches the state to ortho mode, updates the
// camera manager, flushes the batch (tag 0x1A) and restores perspective mode.
// The x87 sequence is kept in the lift's evaluation order; extended-precision
// intermediates are not reproducible in portable C.
void RenderPass27OrthoCameraSwitch()
{
    Camera* cam = g_activeCamera;                             // 0040E926 [0xEC29C8]
    double scaleA = g_orthoScaleA;                             // 0040E92F [0xA17740]
    double scaleB = g_orthoScaleB;                             // 0040E93D [0xA177D8]
    void* taskManager = g_taskManager;                         // 0040E935 [0xEAF4B4]
    float halfH = static_cast<float>(((double)cam->viewH * scaleA) * scaleB); // [ebp-8]
    float halfW = static_cast<float>(scaleB * (scaleA * (double)cam->viewW)); // [ebp-4]
    RenderStateB0* rs = g_spriteState;                         // 0040E94D [0xEAF4B0]
    rs->projNegX = -halfW;                                     // 0040E95E
    rs->projX = halfW;                                         // 0040E964
    rs->projY = halfH;                                         // 0040E96D
    rs->projNegY = -halfH;                                     // 0040E975
    rs->orthoMode = 1;                                         // 0040E980
    clAppCameraManager__update(g_spriteState);                 // 0040E98E
    if (taskManager) {                                        // 0040E993
        FlushDrawBatch(taskManager, 0x1A);                     // 0040E99D
    }
    g_spriteState->orthoMode = 0;                              // 0040E9A8
    clAppCameraManager__update(g_spriteState);                 // 0040E9B5
}
}
