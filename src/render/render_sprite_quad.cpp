// B12-render continuation 7, render group: 2-vertex quad drawer (0x008360E0).
// Projects two screen-space corners to NDC, fills a two-vertex sprite record
// and submits it through the D3D10 device and the sprite-player list.
#include <cstdint>
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
#include "mkdx/render/SpriteDraw.h"
namespace render {
using u32 = uint32_t;
// @lift 008360E0
// @this esi
// @class render::SpriteDrawContext
// @branches 3
// @indirect 8
// @extra 0x0 0x4E2C
// @cc custom 0 (this arrives in ESI, 8 stack arguments; ret 0x20)
//
// Draws one screen-space quad with two vertices: x = (x - w/2)/(w/2),
// y = ((y - h/2)/(h/2)) * g_double_A17868 with w/h from 0xEC29C0 and
// g_orthoScaleB, then writes z = 0, w = 1 and the four float arguments as the
// colour of both vertices. Submits through device +0x88/+0x2C/+0x30/+0x48 and
// walks the +0x4E24 sprite list (item fetch +0x10, +0x1C per item, device +0x24).
void DrawQuad2V(SpriteDrawContext* ctx, float x0, float y0, float x1, float y1,
                float c0, float c1, float c2, float c3)
{
    void* device = mkdx::g_d3d10Device;                         // 008360E7 [0xEABAA8]
    if (!device) {                                            // 008360EF
        return;
    }
    {
        SubmitDimensions* dims = reinterpret_cast<SubmitDimensions*>(g_submitCtx); // 008360F5 [0xEC29C0]
        // x87: fild width/height, fmul the 0.5 double, fsub from the argument,
        // fdivrp. Intermediates are double here, rounded once on the float store.
        double halfW = static_cast<double>(dims->width) * g_orthoScaleB;  // 008360FB-09 [0xA177D8]
        double halfH = static_cast<double>(dims->height) * g_orthoScaleB; // 00836121-24
        ctx->x0 = static_cast<float>((x0 - halfW) / halfW);     // 0083611F
        ctx->y0 = static_cast<float>(
            ((y0 - halfH) / halfH) * g_double_A17868);          // 00836137 [0xA17868]
        ctx->z0 = 0.0f;                                        // 0083613C
        ctx->w0 = 1.0f;                                        // 00836141
        ctx->x1 = static_cast<float>((x1 - halfW) / halfW);     // 00836150
        ctx->y1 = static_cast<float>(
            ((y1 - halfH) / halfH) * g_double_A17868);          // 00836165
        ctx->z1 = 0.0f;                                        // 00836168
        ctx->w1 = 1.0f;                                        // 0083616B
    }
    ctx->c00 = c0;                                            // 00836171
    ctx->c01 = c1;                                            // 00836177
    ctx->c02 = c2;                                            // 0083617D
    ctx->c03 = c3;                                            // 00836183
    ctx->c13 = c3;                                            // 00836186
    ctx->c10 = c0;                                            // 0083618B
    ctx->c11 = c1;                                            // 0083618E
    ctx->c12 = c2;                                            // 00836191
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x88 / 4])(
            device, ctx->res4E2C);                             // 008361A0
        reinterpret_cast<void (*)(void*, void*)>(vt[0x2C / 4])(
            device, ctx->res4E28);                             // 008361AF
        u32 stride = 0x28;                                      // [ebp-8]
        u32 offset = 0;                                        // [ebp-4]
        reinterpret_cast<void (*)(void*, u32, u32, void*, u32*, u32*)>(
            vt[0x30 / 4])(device, 0, 1, &ctx->res4E2C, &stride, &offset); // 008361D2
        reinterpret_cast<void (*)(void*, u32)>(vt[0x48 / 4])(
            device, 2);                                        // 008361DC
    }
    void* list = ctx->list4E24;                                 // 008361DE
    {
        u32 info[4];                                           // [ebp-0x14..-8]
        void** lvt = *reinterpret_cast<void***>(list);
        reinterpret_cast<void (*)(void*, u32*)>(lvt[0x04 / 4])(
            list, info);                                       // 008361EE
        u32 count = info[1];                                   // [ebp-0x10]
        for (u32 i = 0; i < count; ++i) {                       // 008361F5/229
            void* item = reinterpret_cast<void* (*)(void*, u32)>(
                lvt[0x10 / 4])(list, i);                        // 0083620D
            void** ivt = *reinterpret_cast<void***>(item);
            reinterpret_cast<void (*)(void*, u32)>(ivt[0x1C / 4])(
                item, 0);                                      // 00836217
            void** dvt = *reinterpret_cast<void***>(device);   // 00836219
            reinterpret_cast<void (*)(void*, u32, u32)>(dvt[0x24 / 4])(
                device, 2, 0);                                 // 00836223
        }
    }
}
// @lift 008366E0
// @this esi
// @class render::SpriteDrawContext
// @branches 3
// @indirect 8
// @extra 0x0 0x4E2C
// @cc custom 0 (this arrives in ESI, 8 stack arguments; ret 0x20)
//
// Same drawer as DrawQuad2V but it also completes both vertices with
// z/w words (0,0 at +0x20/+0x24, 1,1 at +0x48/+0x4C) and walks the +0x4E50
// sprite list instead of +0x4E24. Projection: x = (x - w/2)/(w/2),
// y = ((y - h/2)/(h/2)) * g_double_A17868 with w/h from 0xEC29C0 and
// g_orthoScaleB, then writes z = 0, w = 1 and the four float arguments as the
// colour of both vertices. Submits through device +0x88/+0x2C/+0x30/+0x48 and
// walks the +0x4E24 sprite list (item fetch +0x10, +0x1C per item, device +0x24).
void DrawQuad2VB(SpriteDrawContext* ctx, float x0, float y0, float x1, float y1,
                float c0, float c1, float c2, float c3)
{
    void* device = mkdx::g_d3d10Device;                         // 008360E7 [0xEABAA8]
    if (!device) {                                            // 008360EF
        return;
    }
    {
        SubmitDimensions* dims = reinterpret_cast<SubmitDimensions*>(g_submitCtx); // 008360F5 [0xEC29C0]
        // x87: fild width/height, fmul the 0.5 double, fsub from the argument,
        // fdivrp. Intermediates are double here, rounded once on the float store.
        double halfW = static_cast<double>(dims->width) * g_orthoScaleB;  // 008360FB-09 [0xA177D8]
        double halfH = static_cast<double>(dims->height) * g_orthoScaleB; // 00836121-24
        ctx->x0 = static_cast<float>((x0 - halfW) / halfW);     // 0083611F
        ctx->y0 = static_cast<float>(
            ((y0 - halfH) / halfH) * g_double_A17868);          // 00836137 [0xA17868]
        ctx->z0 = 0.0f;                                        // 0083613C
        ctx->w0 = 1.0f;                                        // 00836141
        ctx->x1 = static_cast<float>((x1 - halfW) / halfW);     // 00836150
        ctx->y1 = static_cast<float>(
            ((y1 - halfH) / halfH) * g_double_A17868);          // 00836165
        ctx->z1 = 0.0f;                                        // 00836168
        ctx->w1 = 1.0f;                                        // 0083616B
    }
    ctx->c00 = c0;                                            // 00836171
    ctx->c01 = c1;                                            // 00836177
    ctx->c02 = c2;                                            // 0083617D
    ctx->c03 = c3;                                            // 00836183
    ctx->c13 = c3;                                            // 00836186
    ctx->c10 = c0;                                            // 0083618B
    ctx->c11 = c1;                                            // 0083618E
    ctx->c12 = c2;                                            // 00836191
    ctx->z0b = 0.0f;                                          // 0083679B (fst of the held fldz)
    ctx->w0b = 0.0f;                                          // 0083679F (fstp)
    ctx->z1b = 1.0f;                                          // 008367A2 (fst of the held fld1)
    ctx->w1b = 1.0f;                                          // 008367A5 (fstp)
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x88 / 4])(
            device, ctx->res4E2C);                             // 008361A0
        reinterpret_cast<void (*)(void*, void*)>(vt[0x2C / 4])(
            device, ctx->res4E28);                             // 008361AF
        u32 stride = 0x28;                                      // [ebp-8]
        u32 offset = 0;                                        // [ebp-4]
        reinterpret_cast<void (*)(void*, u32, u32, void*, u32*, u32*)>(
            vt[0x30 / 4])(device, 0, 1, &ctx->res4E2C, &stride, &offset); // 008361D2
        reinterpret_cast<void (*)(void*, u32)>(vt[0x48 / 4])(
            device, 2);                                        // 008361DC
    }
    void* list = ctx->list4E50;                                 // 008367EE
    {
        u32 info[4];                                           // [ebp-0x14..-8]
        void** lvt = *reinterpret_cast<void***>(list);
        reinterpret_cast<void (*)(void*, u32*)>(lvt[0x04 / 4])(
            list, info);                                       // 008367FE
        u32 count = info[1];                                   // [ebp-0x10]
        for (u32 i = 0; i < count; ++i) {                       // 00836805/829
            void* item = reinterpret_cast<void* (*)(void*, u32)>(
                lvt[0x10 / 4])(list, i);                        // 0083681D
            void** ivt = *reinterpret_cast<void***>(item);
            reinterpret_cast<void (*)(void*, u32)>(ivt[0x1C / 4])(
                item, 0);                                      // 00836827
            void** dvt = *reinterpret_cast<void***>(device);   // 00836219
            reinterpret_cast<void (*)(void*, u32, u32)>(dvt[0x24 / 4])(
                device, 2, 0);                                 // 00836833
        }
    }
}
}
