// B12-render continuation 4: render-graph alpha sub-passes 10 and 14.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// In-batch helpers not yet reconstructed (tools/externals.tsv).
void render_flush_context_004165D0(void* ctx);   // 0x004165D0
void render_technique_setup_0040F310(void* self); // 0x0040F310
// @lift 0040C550
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 3   (context vtable +0x30, device vtable +0x64 and +0x68)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #10 of 40 (alpha sub-pass): runs the context's +0x30 slot,
// copies the +0x1072C/+0x1076C/+0x10770 words into the pass context (or clears
// +0x107CC/+0x107D0 when the +0x5E61 flag is off), uploads the three +0x5F00
// floats as a float4 with w = 1, rebinds the cached blend and depth states,
// publishes the context, flushes and calls the technique setup.
void RenderPass10AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0x0040C556
        return;
    }
    void* taskManager = g_taskManager;                        // 0x0040C565 [0xEAF4B4]
    void* ctx = renderer->field447C;                           // 0x0040C56A
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                     // 0x0040C572 [0xEAF49C]
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);     // 0x0040C57E
    ctx = renderer->field447C;                                 // 0x0040C580
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0x0040C588
    if (renderer->byte5E61) {                                  // 0x0040C58E
        void* a = renderer->field4478;                         // 0x0040C596
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;                         // 0x0040C5A2
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0; // 0x0040C5A8
        a = renderer->field4478;                               // 0x0040C5AE
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;                               // 0x0040C5BA
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2; // 0x0040C5C6
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1; // 0x0040C5CC
    } else {
        void* b = renderer->field447C;                         // 0x0040C5D4
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0x0040C5DA
        b = renderer->field447C;                               // 0x0040C5E0
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0x0040C5E6
    }
    float f0 = renderer->float5F04;                            // 0x0040C5EC
    void* passCtx = renderer->field447C;                       // 0x0040C5F2
    float f1 = renderer->float5F08;                            // 0x0040C5FB
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0x0040C60A
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0; // 0x0040C613
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1; // 0x0040C61C
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0x0040C624
    void* device = mkdx::g_d3d10Device;                        // 0x0040C62A [0xEABAA8]
    void* blend = rs->field84;                                 // 0x0040C62F
    if (device) {                                             // 0x0040C637
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);                       // 0x0040C654
        device = mkdx::g_d3d10Device;                          // 0x0040C656
    }
    uint32_t stencilRef = rs->byte44;                          // 0x0040C65B
    rs->fieldA4 = blend;                                       // 0x0040C65F
    rs->fieldB0 = blend;                                       // 0x0040C665
    void* depth = renderer->field44F4;                         // 0x0040C66B
    if (device) {                                             // 0x0040C673
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);                        // 0x0040C67D
    }
    rs->fieldA0 = depth;                                       // 0x0040C67F
    rs->fieldAC = depth;                                       // 0x0040C685
    void* camOwner = renderer->field4468;                      // 0x0040C68B
    void* pub = renderer->field447C;                           // 0x0040C691
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040C697
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040C69D
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;   // 0x0040C6A3..0x0040C6B9
    g_spriteContext = pub;                                    // 0x0040C6AA [0xEAF4C4]
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block; // 0x0040C6C1
    render_flush_context_004165D0(renderer->field447C);        // 0x0040C6CE
    void* passCtx2 = renderer->field447C;                      // 0x0040C6D3
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4; // 0x0040C6DF
    render_technique_setup_0040F310(renderer);                // 0x0040C6E7 (this in EAX)
    void* tm = taskManager;                                   // 0x0040C6EC
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0x0040C6F5
    if (tm) {                                                 // 0x0040C6FE
        FlushDrawBatch(tm, 0xB);                               // 0x0040C706
    }
}
// @lift 0040C720
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 3   (context vtable +0x30, device vtable +0x64 and +0x68)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #14 of 40 (alpha sub-pass). Body identical to pass 10
// (0x0040C550); every instruction address is 0x1D0 higher than the pass-10 one
// and the changed stores are 0x0040C7A4 (else branch), 0x0040C826 (blend bind),
// 0x0040C82B (depth state), 0x0040C8B0 (block select), 0x0040C8DB (flush guard).
void RenderPass14AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {
        return;
    }
    void* taskManager = g_taskManager;
    void* ctx = renderer->field447C;
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);
    ctx = renderer->field447C;
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0;
    if (renderer->byte5E61) {
        void* a = renderer->field4478;
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0;
        a = renderer->field4478;
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1;
    } else {
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0;
        b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0;
    }
    float f0 = renderer->float5F04;
    void* passCtx = renderer->field447C;
    float f1 = renderer->float5F08;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f;
    void* device = mkdx::g_d3d10Device;
    void* blend = rs->field84;
    if (device) {
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;
    }
    uint32_t stencilRef = rs->byte44;
    rs->fieldA4 = blend;
    rs->fieldB0 = blend;
    void* depth = renderer->field44F4;
    if (device) {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);
    }
    rs->fieldA0 = depth;
    rs->fieldAC = depth;
    void* camOwner = renderer->field4468;
    void* pub = renderer->field447C;
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC);
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord;
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;
    g_spriteContext = pub;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block;
    render_flush_context_004165D0(renderer->field447C);
    passCtx = renderer->field447C;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx) + 0x10804) = &renderer->field5EB4;
    render_technique_setup_0040F310(renderer);
    void* tm = taskManager;
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0;
    if (tm) {
        FlushDrawBatch(tm, 0xB);
    }
}
// @lift 0040BE50
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 3   (context vtable +0x30, device vtable +0x64 and +0x68)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #23 of 40 (alpha sub-pass that keeps the current target):
// same body as pass 10 except that the +0x1061C mode word is 5 and the
// 0x004165D0 context flush is not called; the +0x10804 block pointer is built
// directly from this+0x5EB4.
void RenderPass23AlphaPassNoMrt(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0x0040BE56
        return;
    }
    void* taskManager = g_taskManager;                        // 0x0040BE65
    void* ctx = renderer->field447C;                           // 0x0040BE6A
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                     // 0x0040BE72
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);     // 0x0040BE7E
    ctx = renderer->field447C;                                 // 0x0040BE80
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 5; // 0x0040BE86
    if (renderer->byte5E61) {                                  // 0x0040BE90
        void* a = renderer->field4478;                         // 0x0040BE99
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;                         // 0x0040BEA5
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0; // 0x0040BEAB
        a = renderer->field4478;                               // 0x0040BEB1
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;                               // 0x0040BEBD
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2; // 0x0040BEC9
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1; // 0x0040BECF
    } else {
        void* b = renderer->field447C;                         // 0x0040BED7
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0x0040BEDF
        b = renderer->field447C;                               // 0x0040BEE5
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0x0040BEEB
    }
    float f0 = renderer->float5F04;                            // 0x0040BEF1
    void* passCtx = renderer->field447C;                       // 0x0040BEF7
    float f1 = renderer->float5F08;                            // 0x0040BF00
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0x0040BF0F
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0; // 0x0040BF18
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1; // 0x0040BF21
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0x0040BF29
    void* device = mkdx::g_d3d10Device;                        // 0x0040BF2F
    void* blend = rs->field84;                                 // 0x0040BF34
    if (device) {                                             // 0x0040BF3C
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);                       // 0x0040BF59
        device = mkdx::g_d3d10Device;                          // 0x0040BF5B
    }
    uint32_t stencilRef = rs->byte44;                          // 0x0040BF60
    rs->fieldA4 = blend;                                       // 0x0040BF64
    rs->fieldB0 = blend;                                       // 0x0040BF6A
    void* depth = renderer->field44F4;                         // 0x0040BF70
    if (device) {                                             // 0x0040BF78
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);                        // 0x0040BF82
    }
    rs->fieldA0 = depth;                                       // 0x0040BF84
    rs->fieldAC = depth;                                       // 0x0040BF8A
    void* camOwner = renderer->field4468;                      // 0x0040BF90
    void* pub = renderer->field447C;                           // 0x0040BF96
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040BF9C
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040BFA2
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;   // 0x0040BFA8..0x0040BFBE
    g_spriteContext = pub;                                    // 0x0040BFAF
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block; // 0x0040BFC6
    void* passCtx2 = renderer->field447C;                      // 0x0040BFCC
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4; // 0x0040BFD8
    render_technique_setup_0040F310(renderer);                // 0x0040BFE0 (this in EAX)
    void* tm = taskManager;                                   // 0x0040BFE5
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field447C) + 0x107FC) = 0; // 0x0040BFEE
    if (tm) {                                                 // 0x0040BFF7
        FlushDrawBatch(tm, 0xB);                               // 0x0040BFFF
    }
}
// @lift 0040C240
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context vtable +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #33 of 40 (alpha sub-pass): the pass-10 sequence (context
// copy, float4 upload, blend/depth rebind, publish) followed by an 8-slot MRT
// bind (the +0x449C target plus seven nulls, depth +0x8B8) and a batch-0xC
// flush. The device is fetched before the float upload and re-read after each
// bind; the +0x4165D0 context flush and the technique setup are not called.
void RenderPass33AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0x0040C246
        return;
    }
    void* taskManager = g_taskManager;                        // 0x0040C255
    void* ctx = renderer->field447C;                           // 0x0040C25A
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                     // 0x0040C262
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);     // 0x0040C26E
    ctx = renderer->field447C;                                 // 0x0040C270
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0x0040C278
    if (renderer->byte5E61) {                                  // 0x0040C27E
        void* a = renderer->field4478;                         // 0x0040C286
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;                         // 0x0040C292
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0; // 0x0040C298
        a = renderer->field4478;                               // 0x0040C29E
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;                               // 0x0040C2AA
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2; // 0x0040C2B6
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1; // 0x0040C2BC
    } else {
        void* b = renderer->field447C;                         // 0x0040C2C4
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0x0040C2CA
        b = renderer->field447C;                               // 0x0040C2D0
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0x0040C2D6
    }
    float f0 = renderer->float5F04;                            // 0x0040C2DC
    void* passCtx = renderer->field447C;                       // 0x0040C2E2
    void* device = mkdx::g_d3d10Device;                        // 0x0040C2E8
    float f1 = renderer->float5F08;                            // 0x0040C2F1
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0x0040C300
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0; // 0x0040C309
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1; // 0x0040C312
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0x0040C31A
    void* blend = rs->field84;                                 // 0x0040C320
    if (device) {                                             // 0x0040C328
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);                       // 0x0040C345
        device = mkdx::g_d3d10Device;                          // 0x0040C347
    }
    uint32_t stencilRef = rs->byte44;                          // 0x0040C34D
    rs->fieldA4 = blend;                                       // 0x0040C351
    rs->fieldB0 = blend;                                       // 0x0040C357
    void* depth = renderer->field44F4;                         // 0x0040C35D
    if (device) {                                             // 0x0040C365
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);                        // 0x0040C36F
        device = mkdx::g_d3d10Device;                          // 0x0040C371
    }
    rs->fieldA0 = depth;                                       // 0x0040C377
    rs->fieldAC = depth;                                       // 0x0040C37D
    void* camOwner = renderer->field4468;                      // 0x0040C383
    void* pub = renderer->field447C;                           // 0x0040C389
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040C38F
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040C395
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;   // 0x0040C39B..0x0040C3B1
    g_spriteContext = pub;                                    // 0x0040C3A2
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block; // 0x0040C3B9
    void* passCtx2 = renderer->field447C;                      // 0x0040C3BF
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4; // 0x0040C3CB
    void* mrtTarget = renderer->field449C;                     // 0x0040C3D1
    void* mrtDepth = renderer->field8B8;                       // 0x0040C3D7
    RenderStateView* rs2 = g_pRenderState;                     // 0x0040C3DD
    void* mrt[8];
    mrt[0] = mrtTarget;
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                    // [ebp-0x38..-0x20]
    }
    {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
            device, 8, mrt, mrtDepth);                         // 0x0040C40A (no null test in the guest)
    }
    rs2->fieldB4 = 1;                                         // 0x0040C40F
    void* ctx2 = renderer->field447C;                          // 0x0040C419
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(ctx2) + 0x107FC) = 0; // 0x0040C41F
    if (taskManager) {                                       // 0x0040C428
        FlushDrawBatch(taskManager, 0xC);                     // 0x0040C430
    }
}
// @lift 0040BA50
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context vtable +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #21 of 40 (alpha sub-pass): the pass-10 sequence with the
// +0x1061C mode word set to 2, followed by an 8-slot MRT bind (+0x449C target,
// depth +0x8B8) and a batch-9 flush; no +0x4165D0 flush and no technique setup.
void RenderPass21AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0x0040BA56
        return;
    }
    void* taskManager = g_taskManager;                        // 0x0040BA65
    void* ctx = renderer->field447C;                           // 0x0040BA6A
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                     // 0x0040BA72
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);     // 0x0040BA7E
    ctx = renderer->field447C;                                 // 0x0040BA80
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 2; // 0x0040BA86
    if (renderer->byte5E61) {                                  // 0x0040BA90
        void* a = renderer->field4478;                         // 0x0040BA99
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;                         // 0x0040BAA5
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0; // 0x0040BAAB
        a = renderer->field4478;                               // 0x0040BAB1
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;                               // 0x0040BABD
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2; // 0x0040BAC9
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1; // 0x0040BACF
    } else {
        void* b = renderer->field447C;                         // 0x0040BAD7
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0x0040BADF
        b = renderer->field447C;                               // 0x0040BAE5
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0x0040BAEB
    }
    float f0 = renderer->float5F04;                            // 0x0040BAF1
    void* passCtx = renderer->field447C;                       // 0x0040BAF7
    void* device = mkdx::g_d3d10Device;                        // 0x0040BAFD
    float f1 = renderer->float5F08;                            // 0x0040BB06
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0x0040BB15
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0; // 0x0040BB1E
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1; // 0x0040BB27
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0x0040BB2F
    void* blend = rs->field84;                                 // 0x0040BB35
    if (device) {                                             // 0x0040BB3D
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);                       // 0x0040BB5A
        device = mkdx::g_d3d10Device;                          // 0x0040BB5C
    }
    uint32_t stencilRef = rs->byte44;                          // 0x0040BB62
    rs->fieldA4 = blend;                                       // 0x0040BB66
    rs->fieldB0 = blend;                                       // 0x0040BB6C
    void* depth = renderer->field44F4;                         // 0x0040BB72
    if (device) {                                             // 0x0040BB7A
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);                        // 0x0040BB84
        device = mkdx::g_d3d10Device;                          // 0x0040BB86
    }
    rs->fieldA0 = depth;                                       // 0x0040BB8C
    rs->fieldAC = depth;                                       // 0x0040BB92
    void* camOwner = renderer->field4468;                      // 0x0040BB98
    void* pub = renderer->field447C;                           // 0x0040BB9E
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040BBA4
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040BBAA
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;   // 0x0040BBB0..0x0040BBC6
    g_spriteContext = pub;                                    // 0x0040BBB7
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block; // 0x0040BBCE
    void* passCtx2 = renderer->field447C;                      // 0x0040BBD4
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4; // 0x0040BBE0
    void* mrtTarget = renderer->field449C;                     // 0x0040BBE6
    void* mrtDepth = renderer->field8B8;                       // 0x0040BBEC
    RenderStateView* rs2 = g_pRenderState;                     // 0x0040BBF2
    void* mrt[8];
    mrt[0] = mrtTarget;
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                    // [ebp-0x38..-0x20]
    }
    {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
            device, 8, mrt, mrtDepth);                         // 0x0040BC1F (no null test in the guest)
    }
    rs2->fieldB4 = 1;                                         // 0x0040BC24
    void* ctx2 = renderer->field447C;                          // 0x0040BC2E
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(ctx2) + 0x107FC) = 0; // 0x0040BC34
    if (taskManager) {                                       // 0x0040BC3D
        FlushDrawBatch(taskManager, 9);                       // 0x0040BC45
    }
}
// @lift 0040C010
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context vtable +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #25 of 40 (alpha sub-pass): pass 21 (0x0040BA50) with the
// +0x1061C mode word 7 and two extra context stores right after it - the camera
// word [+0x107C4] = [renderer+0x4468 + 0x10AFC] and [+0x107C8] =
// [renderer+0x4468 + 0x109B8] at 0x0040C050..0x0040C07A. All other instruction
// addresses are 0x5C0 above the pass-21 ones.
void RenderPass25AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {
        return;
    }
    void* taskManager = g_taskManager;
    void* ctx = renderer->field447C;
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);
    ctx = renderer->field447C;
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 7; // 0x40C046
    void* camOwner0 = renderer->field4468;                     // 0x40C050
    u32 camWord0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner0) + 0x10AFC); // 0x40C056
    void* pub0 = renderer->field447C;                          // 0x40C05C
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub0) + 0x107C4) = camWord0; // 0x40C062
    camOwner0 = renderer->field4468;                           // 0x40C068
    pub0 = renderer->field447C;                                // 0x40C06E
    u32 extraWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner0) + 0x109B8); // 0x40C074
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub0) + 0x107C8) = extraWord; // 0x40C07A
    if (renderer->byte5E61) {
        void* a = renderer->field4478;
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0;
        a = renderer->field4478;
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1;
    } else {
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0;
        b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0;
    }
    float f0 = renderer->float5F04;
    void* passCtx = renderer->field447C;
    void* device = mkdx::g_d3d10Device;
    float f1 = renderer->float5F08;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f;
    void* blend = rs->field84;
    if (device) {
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;
    }
    uint32_t stencilRef = rs->byte44;
    rs->fieldA4 = blend;
    rs->fieldB0 = blend;
    void* depth = renderer->field44F4;
    if (device) {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);
        device = mkdx::g_d3d10Device;
    }
    rs->fieldA0 = depth;
    rs->fieldAC = depth;
    void* camOwner = renderer->field4468;
    void* pub = renderer->field447C;
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC);
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord;
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;
    g_spriteContext = pub;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block;
    void* passCtx2 = renderer->field447C;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4;
    void* mrtTarget = renderer->field449C;
    void* mrtDepth = renderer->field8B8;
    RenderStateView* rs2 = g_pRenderState;
    void* mrt[8];
    mrt[0] = mrtTarget;
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                    // [ebp-0x38..-0x20]
    }
    {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
            device, 8, mrt, mrtDepth);
    }
    rs2->fieldB4 = 1;
    void* ctx2 = renderer->field447C;
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(ctx2) + 0x107FC) = 0;
    if (taskManager) {
        FlushDrawBatch(taskManager, 9);
    }
}
// @lift 0040BC50
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context vtable +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #22 of 40 (alpha sub-pass). Body identical to pass 21
// (0x0040BA50) except the +0x1061C mode word is 5; every address is 0x200
// higher than the pass-21 one.
void RenderPass22AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {
        return;
    }
    void* taskManager = g_taskManager;
    void* ctx = renderer->field447C;
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);
    ctx = renderer->field447C;
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 5;
    if (renderer->byte5E61) {
        void* a = renderer->field4478;
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0;
        a = renderer->field4478;
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1;
    } else {
        void* b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0;
        b = renderer->field447C;
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0;
    }
    float f0 = renderer->float5F04;
    void* passCtx = renderer->field447C;
    void* device = mkdx::g_d3d10Device;
    float f1 = renderer->float5F08;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f;
    void* blend = rs->field84;
    if (device) {
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);
        device = mkdx::g_d3d10Device;
    }
    uint32_t stencilRef = rs->byte44;
    rs->fieldA4 = blend;
    rs->fieldB0 = blend;
    void* depth = renderer->field44F4;
    if (device) {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);
        device = mkdx::g_d3d10Device;
    }
    rs->fieldA0 = depth;
    rs->fieldAC = depth;
    void* camOwner = renderer->field4468;
    void* pub = renderer->field447C;
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC);
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord;
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;
    g_spriteContext = pub;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block;
    void* passCtx2 = renderer->field447C;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4;
    void* mrtTarget = renderer->field449C;
    void* mrtDepth = renderer->field8B8;
    RenderStateView* rs2 = g_pRenderState;
    void* mrt[8];
    mrt[0] = mrtTarget;
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;
    }
    {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
            device, 8, mrt, mrtDepth);
    }
    rs2->fieldB4 = 1;
    void* ctx2 = renderer->field447C;
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(ctx2) + 0x107FC) = 0;
    if (taskManager) {
        FlushDrawBatch(taskManager, 9);
    }
}
// @lift 0040A5B0
// @this esi
// @class render::RendererTargets
// @branches 6
// @indirect 4   (context vtable +0x30, device vtable +0x64, +0x68 and +0x60)
// @extra 0x4510 0x5EB4
// @cc custom 0 (this in ESI)
//
// Render-graph pass #36 of 40 (alpha sub-pass): the pass-21 sequence (mode word
// 0) with one extra context store, [ +0x107C8 ] = [ renderer+0x4468 + 0x109B8 ],
// an 8-slot MRT bind (+0x449C/+0x8B8) and a batch-0x20 flush.
void RenderPass36AlphaPass(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0x0040A5B6
        return;
    }
    void* taskManager = g_taskManager;                        // 0x0040A5C5
    void* ctx = renderer->field447C;                           // 0x0040A5CA
    void** vt = *reinterpret_cast<void***>(ctx);
    RenderStateView* rs = g_pRenderState;                     // 0x0040A5D2
    reinterpret_cast<void (*)(void*)>(vt[0x30 / 4])(ctx);     // 0x0040A5DE
    ctx = renderer->field447C;                                 // 0x0040A5E0
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x1061C) = 0; // 0x0040A5E8
    void* camOwner = renderer->field4468;                      // 0x0040A5EE
    void* pub = renderer->field447C;                           // 0x0040A5F4
    u32 camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040A5FA
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040A600
    camOwner = renderer->field4468;                            // 0x0040A606
    pub = renderer->field447C;                                 // 0x0040A60C
    u32 extraWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x109B8); // 0x0040A612
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C8) = extraWord; // 0x0040A618
    if (renderer->byte5E61) {                                  // 0x0040A61E
        void* a = renderer->field4478;                         // 0x0040A626
        u32 v0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1072C);
        void* b = renderer->field447C;                         // 0x0040A632
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = v0; // 0x0040A638
        a = renderer->field4478;                               // 0x0040A63E
        u32 v1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x10770);
        b = renderer->field447C;                               // 0x0040A64A
        u32 v2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(a) + 0x1076C);
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D4) = v2; // 0x0040A656
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D8) = v1; // 0x0040A65C
    } else {
        void* b = renderer->field447C;                         // 0x0040A664
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107CC) = 0; // 0x0040A66A
        b = renderer->field447C;                               // 0x0040A670
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(b) + 0x107D0) = 0; // 0x0040A676
    }
    float f0 = renderer->float5F04;                            // 0x0040A67C
    void* passCtx = renderer->field447C;                       // 0x0040A682
    void* device = mkdx::g_d3d10Device;                        // 0x0040A688
    float f1 = renderer->float5F08;                            // 0x0040A691
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E4) = renderer->float5F00; // 0x0040A6A0
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107E8) = f0; // 0x0040A6A9
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107EC) = f1; // 0x0040A6B2
    *reinterpret_cast<float*>(static_cast<uint8_t*>(passCtx) + 0x107F0) = 1.0f; // 0x0040A6BA
    void* blend = rs->field84;                                 // 0x0040A6C0
    if (device) {                                             // 0x0040A6C8
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x1C]
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(dvt[0x64 / 4])(
            device, blend, factors, -1);                       // 0x0040A6E5
        device = mkdx::g_d3d10Device;                          // 0x0040A6E7
    }
    uint32_t stencilRef = rs->byte44;                          // 0x0040A6ED
    rs->fieldA4 = blend;                                       // 0x0040A6F1
    rs->fieldB0 = blend;                                       // 0x0040A6F7
    void* depth = renderer->field44F4;                         // 0x0040A6FD
    if (device) {                                             // 0x0040A705
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(dvt[0x68 / 4])(
            device, depth, stencilRef);                        // 0x0040A70F
        device = mkdx::g_d3d10Device;                          // 0x0040A711
    }
    rs->fieldA0 = depth;                                       // 0x0040A717
    rs->fieldAC = depth;                                       // 0x0040A71D
    camOwner = renderer->field4468;                            // 0x0040A723
    pub = renderer->field447C;                                 // 0x0040A729
    camWord = *reinterpret_cast<u32*>(static_cast<uint8_t*>(camOwner) + 0x10AFC); // 0x0040A72F
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x107C4) = camWord; // 0x0040A735
    void* block = (renderer->byte5E60 != 0)
        ? static_cast<void*>(renderer->field4510) : nullptr;   // 0x0040A73B..0x0040A751
    g_spriteContext = pub;                                    // 0x0040A742
    *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) = block; // 0x0040A759
    void* passCtx2 = renderer->field447C;                      // 0x0040A75F
    *reinterpret_cast<void**>(static_cast<uint8_t*>(passCtx2) + 0x10804) = &renderer->field5EB4; // 0x0040A76B
    void* mrtTarget = renderer->field449C;                     // 0x0040A771
    void* mrtDepth = renderer->field8B8;                       // 0x0040A777
    RenderStateView* rs2 = g_pRenderState;                     // 0x0040A77D
    void* mrt[8];
    mrt[0] = mrtTarget;
    for (int i = 1; i < 8; ++i) {
        mrt[i] = nullptr;                                    // [ebp-0x38..-0x20]
    }
    {
        void** dvt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(dvt[0x60 / 4])(
            device, 8, mrt, mrtDepth);                         // 0x0040A7AA (no null test in the guest)
    }
    rs2->fieldB4 = 1;                                         // 0x0040A7AF
    void* ctx2 = renderer->field447C;                          // 0x0040A7B9
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(ctx2) + 0x107FC) = 0; // 0x0040A7BF
    if (taskManager) {                                       // 0x0040A7C8
        FlushDrawBatch(taskManager, 0x20);                    // 0x0040A7D0
    }
}
}
