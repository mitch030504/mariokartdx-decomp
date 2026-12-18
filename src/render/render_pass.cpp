// B12-render continuation, render group: render-graph passes.
#include <cmath>
#include "mkdx/render/RenderPass.h"
// Out-of-batch edges (tools/externals.tsv).
void clAppCameraManager__update(void* manager);          // 0x008324F0
void render_draw_batch_flush(void* table, unsigned tag);  // 0x00847950
float AngleDeltaWrap(float a, float b, float window);      // 0x004C1FC0
namespace render {
// @lift 0040E920
// @branches 1
// @indirect 0
// @cc cdecl 0
//
// Render-graph pass 27: switch the camera manager into orthographic mode with
// the projection terms derived from the active camera's pixel dimensions,
// flush the type-0x1A draw batch, then restore perspective. The two doubles at
// 0xA17740/0xA177D8 are unnamed scale constants.
void RenderPass27OrthoCameraSwitch()
{
    Camera* camera = g_activeCamera;                    // 0x0040E926
    RenderStateB0* mgr = g_spriteState;                  // 0x0040E94D

    // x87 order preserved: (h * A) * B and B * (A * w).
    double scaledH = static_cast<double>(camera->viewH) * g_orthoScaleA;
    float  y = static_cast<float>(scaledH * g_orthoScaleB);      // [ebp-8]
    double scaledW = static_cast<double>(camera->viewW) * g_orthoScaleA;
    float  x = static_cast<float>(g_orthoScaleB * scaledW);      // [ebp-4]

    mgr->projNegX = -x;                                  // 0x0040E95E
    mgr->projX = x;                                      // 0x0040E964
    mgr->projY = y;                                      // 0x0040E96D
    mgr->projNegY = -y;                                  // 0x0040E975
    mgr->orthoMode = 1;                                  // 0x0040E980
    clAppCameraManager__update(mgr);                     // 0x0040E98E
    if (g_taskManager)                                   // 0x0040E995
        render_draw_batch_flush(g_taskManager, 0x1A);     // 0x0040E99D
    mgr->orthoMode = 0;                                  // 0x0040E9A8
    clAppCameraManager__update(mgr);                     // 0x0040E9B5
}
// @lift 004DCA30
// @this esi
// @class vfx::AngleVec4
// @extra 0x0
// @branches 0
// @indirect 0
// @cc custom 2 (vec at ESI, two floats at [ebp+8]/[ebp+0xC], ret 8)
//
// Wrap each component of a 4-float angle vector into the canonical range.
// Each component is replaced by angle_delta_wrap(component, arg8, argC); the
// x87 return value is popped back into the component.
void WrapVec4Angles(AngleVec4* self, float a, float b)
{
    self->x = AngleDeltaWrap(self->x, a, b);              // 0x004DCA49
    self->y = AngleDeltaWrap(self->y, a, b);              // 0x004DCA64
    self->z = AngleDeltaWrap(self->z, a, b);              // 0x004DCA80
    self->w = AngleDeltaWrap(self->w, a, b);              // 0x004DCA9C
}
}
