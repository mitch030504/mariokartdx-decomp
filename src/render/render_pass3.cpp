// B12-render continuation 3, render group: render-graph pass 8 (state-only).
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);
void FlushLineRing(void* ring);
void FlushLineStripRing(void* ring);
void clAppCameraManager__update(void* manager);           // 0x008324F0
void d3d10_resource_subsystem_0041F1A0(void* self, void* a, void* b); // 0x0041F1A0
u32* SetViewport(void* state, u32 x, u32 y, u32 w, u32 h); // 0x008475A0
void draw_quad_4v(void* self, void* arg1, u32 x, u32 y, u32 h, u32 w, u32 one); // 0x00836510
void network__member_00887FD0(void* arg);                  // 0x00887FD0 (arg in EDX)
// @lift 0040E800
// @this ebx
// @class render::RendererTargets
// @branches 7
// @indirect 4   (device vtable +0x74 once, +0x64, +0x68, +0x74 again)
//
// Render-graph pass #8 of 40: no draw, only the cached pipeline state is
// re-applied (render target, blend, depth-stencil), the batch is flushed and
// the previous render target is restored. `renderer` is [ebp+8] and is also
// the object whose fields are read through EBX.
void RenderPass08StateOnly(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                              // 0x0040E80A
        return;
    }
    void* device = mkdx::g_d3d10Device;                    // 0x0040E819 [0xEABAA8]
    void* taskManager = g_taskManager;                     // 0x0040E81F [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                  // 0x0040E824 [0xEAF49C]
    void* target = renderer->field44D8;                    // 0x0040E82A
    if (device) {                                         // 0x0040E833
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, target);
        device = mkdx::g_d3d10Device;                      // 0x0040E840
    }
    rs->field9C = target;                                 // 0x0040E846
    rs->fieldA8 = target;                                 // 0x0040E84C
    void* blend = rs->field84;                             // 0x0040E852
    if (device) {                                         // 0x0040E858
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;                      // 0x0040E879
    }
    u32 mode = rs->byte44;                                 // 0x0040E87F
    rs->fieldA4 = blend;                                   // 0x0040E883
    rs->fieldB0 = blend;                                   // 0x0040E889
    void* depth = renderer->field44F4;                     // 0x0040E88F
    if (device) {                                         // 0x0040E895
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, mode);
        device = mkdx::g_d3d10Device;                      // 0x0040E8A3
    }
    rs->fieldA0 = depth;                                  // 0x0040E8AC
    rs->fieldAC = depth;                                  // 0x0040E8B2
    if (taskManager) {                                    // 0x0040E8B8 ([ebp+8] was overwritten with the task manager)
        FlushDrawBatch(taskManager, 0x19);                 // 0x0040E8C2
    }
    void* lineRing = g_lineRingOwner;                      // 0x0040E8CD [0xEAF4AC]
    if (lineRing) {                                       // 0x0040E8D2
        FlushLineRing(lineRing);                          // 0x0040E8D8
        FlushLineStripRing(lineRing);                      // 0x0040E8DE
    }
    void* restore = renderer->field44E0;                   // 0x0040E8E9
    if (device) {                                         // 0x0040E8EF
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, restore);
    }
    rs->field9C = restore;                                // 0x0040E8FC
    rs->fieldA8 = restore;                                // 0x0040E902
}
// @lift 0040CC50
// @this esi
// @class render::RendererTargets
// @branches 3
// @indirect 2   (device vtable +0x64 and +0x60)
// @cc custom 0 (this in EAX, moved to ESI at 0040CC58)
//
// Render-graph pass #31 of 40 (lens flare): re-applies the blend object, saves
// the per-index camera distance entry at spriteState[0x30 + index*0x1A8],
// overwrites the near distance and +0x1D8 with a constant, updates the camera
// manager, rebinds an 8-slot MRT array (the pass MRT plus seven nulls) through
// device vtable +0x60, flushes batch 0x17 and restores the camera distance.
void RenderPass31Lensflare(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                              // 0x0040CC5A
        return;
    }
    void* taskManager = g_taskManager;                     // 0x0040CC68 [0xEAF4B4]
    RenderStateView* rs = g_pRenderState;                  // 0x0040CC6D [0xEAF49C]
    void* blend = rs->field84;                             // 0x0040CC73
    void* device = mkdx::g_d3d10Device;                    // 0x0040CC7C [0xEABAA8]
    if (device) {                                         // 0x0040CC81
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x18]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);
    }
    rs->fieldA4 = blend;                                  // 0x0040CCA2
    rs->fieldB0 = blend;                                  // 0x0040CCA8
    uint8_t* spriteState = reinterpret_cast<uint8_t*>(g_spriteState); // 0x0040CCAE
    int32_t index = *reinterpret_cast<int32_t*>(spriteState + 0xEEC);  // 0x0040CCB4
    float savedDistance = *reinterpret_cast<float*>(
        spriteState + 0x30 + index * 0x1A8);              // 0x0040CCC0
    float constant = g_float_A18408;                       // 0x0040CCC7 [0xA18408]
    *reinterpret_cast<float*>(spriteState + 0x30) = constant;   // 0x0040CCCD
    spriteState = reinterpret_cast<uint8_t*>(g_spriteState);   // 0x0040CCD0
    *reinterpret_cast<float*>(spriteState + 0x1D8) = constant;  // 0x0040CCD6
    clAppCameraManager__update(g_spriteState);             // 0x0040CCE3

    void* source = renderer->field4468;                    // 0x0040CCE8
    void* dest = renderer->field4488;                      // 0x0040CCEE
    u32 value = *reinterpret_cast<u32*>(
        static_cast<uint8_t*>(source) + 0x10AFC);          // 0x0040CCF4
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(dest) + 0x10648) = value; // 0x0040CD00
    void* mrt = renderer->field449C;                       // 0x0040CD06
    void* depth = renderer->field8B8;                      // 0x0040CD0C
    device = mkdx::g_d3d10Device;                          // 0x0040CD12
    g_spriteContext = dest;                               // 0x0040CD18 [0xEAF4C4]
    void* slots[8] = {mrt, nullptr, nullptr, nullptr,
                     nullptr, nullptr, nullptr, nullptr}; // [ebp-0x28]
    void** vt = *reinterpret_cast<void***>(device);        // 0x0040CD3C
    reinterpret_cast<void (*)(void*, int, void**, void*)>(vt[0x60 / 4])(
        device, 8, slots, depth);                         // 0x0040CD44
    rs->fieldB4 = 1;                                      // 0x0040CD49
    if (taskManager) {                                    // 0x0040CD53
        FlushDrawBatch(taskManager, 0x17);                 // 0x0040CD5D
    }
    spriteState = reinterpret_cast<uint8_t*>(g_spriteState);   // 0x0040CD62
    *reinterpret_cast<float*>(spriteState + 0x30) = savedDistance;  // 0x0040CD6B
    spriteState = reinterpret_cast<uint8_t*>(g_spriteState);   // 0x0040CD6E
    *reinterpret_cast<float*>(spriteState + 0x1D8) = savedDistance; // 0x0040CD74
    clAppCameraManager__update(g_spriteState);            // 0x0040CD80
}
// @lift 0040E9C0
// @this edi
// @class render::RendererTargets
// @branches 10
// @indirect 8   (device vtable +0x74, +0x60, +0x68 x2, +0x64 x2, +0x68 x2)
// @cc custom 0 (this in EAX, moved to EDI at 0040E9C9)
//
// Render-graph pass #30 of 40 (god rays): guarded by the +0x5F10 byte and the
// +0x448C/+0x4464 targets. Re-applies the render target, binds an 8-slot MRT
// array (pass MRT + seven nulls, null depth), applies depth-stencil and blend
// state, runs the d3d10 resource subsystem on (viewParams+4, viewParams+8),
// then re-applies the depth/blend pair twice more and restores the depth target.
void RenderPass30Godray(RendererTargets* renderer)
{
    if (!renderer->byte5F10) {                             // 0x0040E9CB
        return;
    }
    if (!renderer->field448C) {                            // 0x0040E9D8
        return;
    }
    if (!renderer->field4464) {                            // 0x0040E9E5
        return;
    }
    void* device = mkdx::g_d3d10Device;                    // 0x0040E9F2 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                  // 0x0040E9F8 [0xEAF49C]
    void* target = renderer->field44E8;                    // 0x0040E9FE
    if (device) {                                         // 0x0040EA04
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, target);
        device = mkdx::g_d3d10Device;                      // 0x0040EA11
    }
    rs->field9C = target;                                 // 0x0040EA1A
    rs->fieldA8 = target;                                 // 0x0040EA20
    void* mrt = renderer->field449C;                       // 0x0040EA26
    void* slots[8] = {mrt, nullptr, nullptr, nullptr,
                     nullptr, nullptr, nullptr, nullptr}; // [ebp-0x30]
    void** vt = *reinterpret_cast<void***>(device);        // 0x0040EA4E
    reinterpret_cast<void (*)(void*, int, void**, void*)>(vt[0x60 / 4])(
        device, 8, slots, nullptr);                        // 0x0040EA56
    device = mkdx::g_d3d10Device;                          // 0x0040EA58
    rs->fieldB4 = 1;                                       // 0x0040EA5D
    void* obj = renderer->field44FC;                       // 0x0040EA67
    u32 mode = rs->byte44;                                 // 0x0040EA6D
    if (device) {                                         // 0x0040EA71
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt2[0x68 / 4])(
            device, obj, mode);
        device = mkdx::g_d3d10Device;                      // 0x0040EA7F
    }
    mode = rs->byte44;                                    // 0x0040EA84
    rs->fieldA0 = obj;                                     // 0x0040EA88
    obj = renderer->field44F0;                             // 0x0040EA8E
    if (device) {                                         // 0x0040EA94
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt2[0x68 / 4])(
            device, obj, mode);
        device = mkdx::g_d3d10Device;                      // 0x0040EAA2
    }
    rs->fieldA0 = obj;                                     // 0x0040EAA9
    void* blend = rs->field88;                             // 0x0040EAAF
    if (device) {                                         // 0x0040EAB7
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x10]
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt2[0x64 / 4])(
            device, blend, factors, -1);                   // 0x0040EAD2
    }
    rs->fieldA4 = blend;                                   // 0x0040EADD
    rs->fieldB0 = blend;                                   // 0x0040EAE3
    void* view = g_viewParams;                             // 0x0040EAD8 [0xEC29C0]
    d3d10_resource_subsystem_0041F1A0(
        reinterpret_cast<uint8_t*>(renderer) + 0x4DEC,    // this
        *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 4),
        *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 8)); // 0x0040EAFD
    device = mkdx::g_d3d10Device;                          // 0x0040EB02
    blend = rs->field80;                                  // 0x0040EB07
    if (device) {                                         // 0x0040EB0D
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x10]
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt2[0x64 / 4])(
            device, blend, factors, -1);                   // 0x0040EB2C
        device = mkdx::g_d3d10Device;                      // 0x0040EB2E
    }
    u32 mode2 = rs->byte44;                                // 0x0040EB33
    rs->fieldA4 = blend;                                   // 0x0040EB37
    rs->fieldB0 = blend;                                   // 0x0040EB3D
    obj = renderer->field44FC;                             // 0x0040EB43
    if (device) {                                         // 0x0040EB49
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt2[0x68 / 4])(
            device, obj, mode2);
        device = mkdx::g_d3d10Device;                      // 0x0040EB57
    }
    mode2 = rs->byte44;                                   // 0x0040EB5C
    rs->fieldA0 = obj;                                     // 0x0040EB60
    rs->fieldAC = obj;                                     // 0x0040EB66
    obj = renderer->field44F0;                             // 0x0040EB6C
    if (device) {                                         // 0x0040EB72
        void** vt2 = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt2[0x68 / 4])(
            device, obj, mode2);                          // 0x0040EB7E
    }
    rs->fieldA0 = obj;                                     // 0x0040EB80
    rs->fieldAC = obj;                                     // 0x0040EB86
}
// @lift 0040EBA0
// @this ebx
// @class render::RendererTargets
// @branches 6
// @indirect 5   (device vtable +0x64, +0x74, +0x68, +0x60 and +0x2C)
// @cc cdecl 1 (renderer at [ebp+8], ret 4; [ebp+8] is later reused for g_taskManager)
//
// Render-graph pass #26 of 40 (god rays): guarded by +0x44A5. Re-applies the
// blend object, the +0x44E8 render target, the +0x44F8 depth target and an
// 8-slot MRT array (pass MRT + seven nulls, null depth), sets the viewport from
// the two view-parameter dimensions, runs the +0x10B34 network helper on the
// +0x4468 owner, applies one more device slot +0x2C and flushes batch 0x1D.
void RenderPass26Godray(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                              // 0x0040EBAA
        return;
    }
    void* device = mkdx::g_d3d10Device;                    // 0x0040EBB9 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                  // 0x0040EBBF [0xEAF49C]
    void* taskManager = g_taskManager;                    // 0x0040EBC5 [0xEAF4B4]
    void* blend = rs->field84;                             // 0x0040EBCA
    if (device) {                                         // 0x0040EBD3
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;                      // 0x0040EBF4
    }
    rs->fieldA4 = blend;                                  // 0x0040EBFA
    rs->fieldB0 = blend;                                  // 0x0040EC00
    void* target = renderer->field44E8;                    // 0x0040EC06
    if (device) {                                         // 0x0040EC0C
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, target);
        device = mkdx::g_d3d10Device;                      // 0x0040EC19
    }
    u32 mode = rs->byte44;                                 // 0x0040EC1F
    rs->field9C = target;                                 // 0x0040EC23
    rs->fieldA8 = target;                                 // 0x0040EC29
    void* depth = renderer->field44F8;                     // 0x0040EC2F
    if (device) {                                         // 0x0040EC35
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, mode);
        device = mkdx::g_d3d10Device;                      // 0x0040EC43
    }
    void* mrt = renderer->field449C;                       // 0x0040EC58
    void* slots[8] = {mrt, nullptr, nullptr, nullptr,
                     nullptr, nullptr, nullptr, nullptr}; // [ebp-0x34]
    void** vt = *reinterpret_cast<void***>(device);        // 0x0040EC80
    reinterpret_cast<void (*)(void*, int, void**, void*)>(vt[0x60 / 4])(
        device, 8, slots, nullptr);                        // 0x0040EC88
    rs->fieldB4 = 1;                                      // 0x0040EC8F
    void* view = g_viewParams;                             // 0x0040EC8A [0xEC29C0]
    void* viewW = *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 4);
    void* viewH = *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 8);
    SetViewport(rs, 0, 0,
                reinterpret_cast<u32>(viewW),
                reinterpret_cast<u32>(viewH));             // 0x0040ECA7
    void* arg = reinterpret_cast<uint8_t*>(renderer->field4468) + 0x10B34; // 0x0040ECB8
    void* context = g_context_EC29C4;                      // 0x0040ECB2 [0xEC29C4]
    network__member_00887FD0(arg);                         // 0x0040ECBE (arg in EDX, this in ESI)
    device = mkdx::g_d3d10Device;                          // 0x0040ECC3
    if (device) {                                         // 0x0040ECC8
        void* value = *reinterpret_cast<void**>(static_cast<uint8_t*>(context) + 0x44); // 0x0040ECCC
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x2C / 4])(device, value); // 0x0040ECD6
    }
    if (taskManager) {                                    // 0x0040ECDB
        FlushDrawBatch(taskManager, 0x1D);                 // 0x0040ECE5
    }
}
// @lift 0040DE00
// @this ebx
// @class render::RendererTargets
// @branches 3
// @indirect 4   (device vtable +0x64, +0x74, +0x68, +0x60)
// @cc cdecl 1 (renderer at [ebp+8], ret 4)
//
// Render-graph pass #19 of 40 (fullscreen quad): applies blend, the +0x44E8
// render target and the +0x44F8 depth target, binds an 8-slot MRT array
// (the +0x62C target plus seven nulls, null depth), then draws the fullscreen
// quad through 0x00836510 with the half-size viewport dimensions. The four
// words at 0xA9F374 are copied into a 16-byte stack local that the call does
// not use (dead in this body).
void RenderPass19FullscreenQuad(RendererTargets* renderer)
{
    void* device = mkdx::g_d3d10Device;                    // 0x0040DE03 [0xEABAA8]
    RenderStateView* rs = g_pRenderState;                  // 0x0040DE11 [0xEAF49C]
    void* blend = rs->field84;                             // 0x0040DE18
    if (device) {                                         // 0x0040DE1E
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x14]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;                      // 0x0040DE3F
    }
    rs->fieldA4 = blend;                                  // 0x0040DE45
    rs->fieldB0 = blend;                                  // 0x0040DE4B
    void* target = renderer->field44E8;                    // 0x0040DE51
    if (device) {                                         // 0x0040DE57
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, target);
        device = mkdx::g_d3d10Device;                      // 0x0040DE64
    }
    u32 mode = rs->byte44;                                 // 0x0040DE6A
    rs->field9C = target;                                 // 0x0040DE6E
    rs->fieldA8 = target;                                 // 0x0040DE74
    void* depth = renderer->field44F8;                     // 0x0040DE7A
    if (device) {                                         // 0x0040DE80
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, mode);
        device = mkdx::g_d3d10Device;                      // 0x0040DE8E
    }
    void* mrt = renderer->field62C;                        // 0x0040DEA3
    void* slots[8] = {mrt, nullptr, nullptr, nullptr,
                     nullptr, nullptr, nullptr, nullptr}; // [ebp-0x34]
    void** vt = *reinterpret_cast<void***>(device);        // 0x0040DECB
    reinterpret_cast<void (*)(void*, int, void**, void*)>(vt[0x60 / 4])(
        device, 8, slots, nullptr);                        // 0x0040DED3
    rs->fieldB4 = 1;                                      // 0x0040DEDA
    void* view = g_viewParams;                             // 0x0040DED5 [0xEC29C0]
    void* viewW = *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 4);
    void* viewH = *reinterpret_cast<void**>(static_cast<uint8_t*>(view) + 8);
    SetViewport(rs, 0, 0,
                reinterpret_cast<u32>(viewW),
                reinterpret_cast<u32>(viewH));             // 0x0040DEF2
    int32_t w = static_cast<int32_t>(
        reinterpret_cast<uintptr_t>(viewH)) / 2;           // 0x0040DF2B
    int32_t h = static_cast<int32_t>(
        reinterpret_cast<uintptr_t>(viewW)) / 2;           // 0x0040DF36
    // The 16-byte local built from 0xA9F374..0xA9F380 is not passed on.
    u32 c0 = g_renderConstA9F374;                          // 0x0040DEF7
    u32 c1 = g_renderConstA9F378;                          // 0x0040DEFD
    u32 c2 = g_renderConstA9F37C;                          // 0x0040DF0A
    u32 c3 = g_renderConstA9F380;                          // 0x0040DF13
    (void)c0; (void)c1; (void)c2; (void)c3;
    draw_quad_4v(reinterpret_cast<uint8_t*>(renderer) + 0x3D8,
                 g_fullscreenQuadArg, 0, 0,
                 static_cast<u32>(h), static_cast<u32>(w), 1); // 0x0040DF49
}
// @lift 0040F3E0
// @this ebx
// @class render::RendererTargets
// @branches 4
// @indirect 7   (device vtable +0x2C, +0x30, +0x48, +0x24; edi vtable +4 and +0x10;
//                the returned object's vtable +0x1C)
// @cc custom 0 (renderer at [ebp+8], two register arguments EAX/EDX, two stack
//               arguments [ebp+0xC]/[ebp+0x10], a loop index limit at [ebp+0x14],
//               ret 0x10)
//
// Applies one technique pass: saves the current viewport rectangle (six dwords
// from the 0x008475A0 snapshot), sets the pass viewport, rebinds the +0x44D0
// state through device slot +0x2C, issues the +0x30 setup (0, 1, argC, arg10,
// arg8 with arg10 = 0x18), selects device slot +0x48 with state 5, then loops
// over the pass list returned by edi slot +4: for each index (all of them when
// [ebp+0x14] < 0, otherwise only that index) it calls edi slot +0x10, then the
// returned object's slot +0x1C with 0, and device slot +0x24 with (4, 0).
// Finally the saved viewport is restored.
void RenderApplyTechniquePass(RendererTargets* renderer, u32 argC, u32 arg10,
                              u32 regEdx, u32 regEax, int32_t onlyIndex,
                              void* ediArg)
{
    RenderStateView* rs = g_pRenderState;                  // 0x0040F3E6 [0xEAF49C]
    void* device = mkdx::g_d3d10Device;                    // 0x0040F3F1 [0xEABAA8]
    u32* snapshot = SetViewport(rs, argC, arg10, regEdx, regEax); // 0x0040F404
    u32 saved0 = snapshot[0];                              // [ebp-0x28]
    u32 saved1 = snapshot[1];                              // [ebp-0x24]
    u32 saved2 = snapshot[2];                              // [ebp-0x20]
    u32 saved3 = snapshot[3];                              // [ebp-0x1C]
    u32 saved4 = snapshot[4];                              // [ebp-0x18]
    u32 saved5 = snapshot[5];                              // [ebp-0x14]
    (void)saved4; (void)saved5;
    void** vt = *reinterpret_cast<void***>(device);        // 0x0040F426
    reinterpret_cast<void (*)(void*, void*)>(vt[0x2C / 4])(
        device, renderer->field44D0);                      // 0x0040F439
    vt = *reinterpret_cast<void***>(device);               // 0x0040F441
    u32 localC = reinterpret_cast<u32>(renderer->field44D4); // 0x0040F443 [ebp+0xC]
    u32 local10 = 0x18;                                    // 0x0040F45B [ebp+0x10]
    u32 local8 = 0;                                       // 0x0040F462 [ebp+8]
    reinterpret_cast<void (*)(void*, u32, u32, u32*, u32*, u32*)>(
        vt[0x30 / 4])(device, 0, 1, &localC, &local10, &local8); // 0x0040F465
    vt = *reinterpret_cast<void***>(device);               // 0x0040F467
    reinterpret_cast<void (*)(void*, u32)>(vt[0x48 / 4])(device, 5); // 0x0040F46F
    u32 count = 0;                                        // [ebp-0xC]
    void* list = nullptr;                                 // [ebp-0x10]
    void** evt = *reinterpret_cast<void***>(ediArg);       // 0x0040F471
    reinterpret_cast<void (*)(void*, void**, u32*)>(evt[1])(
        ediArg, reinterpret_cast<void**>(&list), &count);  // 0x0040F47B
    for (u32 i = 0; i < count; ++i) {                      // 0x0040F480/4B0
        if (onlyIndex >= 0 && static_cast<u32>(onlyIndex) != i) { // 0x0040F487/48B
            continue;
        }
        void** objVt = *reinterpret_cast<void***>(ediArg); // 0x0040F48D
        void* obj = reinterpret_cast<void* (*)(void*, u32)>(objVt[4])(ediArg, i); // 0x0040F494
        void** itemVt = *reinterpret_cast<void***>(obj);   // 0x0040F496
        reinterpret_cast<void (*)(void*, u32)>(itemVt[0x1C / 4])(obj, 0); // 0x0040F49E
        void** devVt = *reinterpret_cast<void***>(device); // 0x0040F4A0
        reinterpret_cast<void (*)(void*, u32, u32)>(devVt[0x24 / 4])(device, 4, 0); // 0x0040F4AA
    }
    SetViewport(rs, saved0, saved1, saved2, saved3);       // 0x0040F4C5
}
}
