// B12-render continuation 7, render group: 4-vertex quad drawer (0x00836510).
#include <cstdint>
#include "mkdx/render/Quad4Draw.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void* SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
uint8_t IsCubeTexture(void* texture);   // 0x00836F70 xelib::clTexture::IsCubeTexture
uint8_t IsVolumeTexture(void* texture); // 0x00836F20 xelib::clTexture::IsVolumeTexture
// Out-of-batch helper (tools/externals.tsv); returns a float on the x87 stack.
float unknown_callee_0083B2D0(void);    // 0x0083B2D0
// @lift 00836510
// @this ebx
// @class render::Quad4Context
// @branches 10
// @indirect 12
// @cc custom 0 (sprite context in EAX, render context as the second stack
//               argument; 10 stack arguments, ret 0x28)
//
// Draws a 4-vertex quad: returns early unless -0x4000 <= x, y and
// x + w, y + h <= 0x3FFF (signed). Sets the viewport from the four coordinates,
// saves the returned viewport words, then picks the mode resource from the
// sprite context's texture type (cube 3, volume 2, else 1 - 0 when no sprite
// context), adds 4 when the caller's byte flag is set, hands the mode to
// +0x4E3C and the 0x83B2D0 scale to +0x4E40, fills the caller's out word
// through +0x4E4C, walks the +0x4E44 list (item fetch +0x10, +0x1C per item,
// device +0x24) and restores the viewport.
void DrawQuad4V(void* spriteCtx, Quad4Context* ctx, int32_t x, int32_t y,
                int32_t w, int32_t h, u32 mode, uint8_t flagByte, u32* outWord)
{
    void* device = mkdx::g_d3d10Device;                         // 00836521 [0xEABAA8]
    if (x < -0x4000) {                                         // 00836527
        return;
    }
    if (y < -0x4000) {                                         // 00836535
        return;
    }
    if (x + w > 0x3FFF) {                                      // 00836541
        return;
    }
    if (y + h > 0x3FFF) {                                      // 0083654F
        return;
    }
    {
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x2C / 4])(
            device, 0);                                        // 00836566
        reinterpret_cast<void (*)(void*, u32)>(vt[0x48 / 4])(
            device, 5);                                        // 00836570
    }
    u32 saved[6];
    {
        RenderStateView* rs = g_pRenderState;                  // 00836581 [0xEAF49C]
        void* viewport = SetViewport(rs, x, y, w, h);           // 00836588
        for (int i = 0; i < 6; ++i) {
            saved[i] = *reinterpret_cast<u32*>(static_cast<uint8_t*>(viewport) + i * 4); // [ebp-0x24..-0x10]
        }
    }
    if (spriteCtx) {                                           // 008365B0
        SpriteContext10C* sprite = static_cast<SpriteContext10C*>(spriteCtx);
        if (IsCubeTexture(spriteCtx)) {                        // 008365B4
            void* obj = ctx->field4E38;                         // 008365BD
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void (*)(void*, void*)>(vt[0x64 / 4])(
                obj, sprite->field10C);                         // 008365D7
            mode = 3;                                          // 008365D0
        } else if (IsVolumeTexture(spriteCtx)) {               // 008365DB
            void* obj = ctx->field4E34;                         // 008365EB
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void (*)(void*, void*)>(vt[0x64 / 4])(
                obj, sprite->field10C);                         // 008365FE
            mode = 2;                                          // 008365F7
        } else {
            void* obj = ctx->field4E30;                         // 00836602
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void (*)(void*)>(vt[0x64 / 4])(obj); // 00836615
            mode = 1;                                          // 0083660E
        }
    } else {
        mode = 0;                                              // 00836619
    }
    {
        void* obj = ctx->field4E4C;                             // 00836620
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(void*, u32*)>(vt[0x6C / 4])(
            obj, outWord);                                     // 00836630
    }
    if (flagByte) {                                            // 00836632
        mode += 4;                                             // 00836638
    }
    {
        void* obj = ctx->field4E3C;                             // 0083663C
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(void*, u32)>(vt[0x74 / 4])(
            obj, mode);                                        // 0083664C
    }
    {
        void* obj = ctx->field4E40;                             // 0083664E
        void** iface = *reinterpret_cast<void***>(obj);         // 00836654 (ESI = the interface word)
        float scale = unknown_callee_0083B2D0();                // 00836656, [ebp+0x1C]
        reinterpret_cast<void (*)(void*, float)>(iface[0x64 / 4])(
            obj, scale);                                       // 0083666F
    }
    {
        void* list = ctx->field4E44;                            // 00836671
        u32 info[4];                                           // [ebp-0xC..]
        void** lvt = *reinterpret_cast<void***>(list);
        reinterpret_cast<void (*)(void*, u32*)>(lvt[0x04 / 4])(
            list, info);                                       // 00836681
        u32 count = info[1];                                   // [ebp-8]
        for (u32 i = 0; i < count; ++i) {                       // 00836688
            void* item = reinterpret_cast<void* (*)(void*, u32)>(
                lvt[0x10 / 4])(list, i);                        // 0083669D
            void** ivt = *reinterpret_cast<void***>(item);
            reinterpret_cast<void (*)(void*, u32)>(ivt[0x1C / 4])(
                item, 0);                                      // 008366A7
            void** dvt = *reinterpret_cast<void***>(device);   // 008366A9
            reinterpret_cast<void (*)(void*, u32, u32)>(dvt[0x24 / 4])(
                device, 4, 0);                                 // 008366B3
        }
    }
    SetViewport(g_pRenderState, static_cast<int>(saved[0]), static_cast<int>(saved[1]),
                static_cast<int>(saved[2]), static_cast<int>(saved[3])); // 008366D1
}
}
