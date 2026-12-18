// B12-render continuation 7, render group: render-graph pass 15.
// The pass skeleton of the family, but with five effect-variable uploads from
// the +0x106B4..+0x106C4 object block, a five-slot MRT bind and two extra
// single-slot binds. The +0x447C context of the other passes is +0x4484 here.
#include <cstdint>
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type); // 0x00847950
// Out-of-batch helpers (tools/externals.tsv).
void d3d10_resource_effect_registry_004263D0(void* object); // 0x004263D0
// @lift 0040A9D0
// @this esi
// @class render::RendererTargets
// @branches 8
// @indirect 13
// @extra 0x4510 0x4654 0x4798 0x48DC 0x4A20 0x4B64
// @cc thiscall 0 (this in ECX, no stack arguments)
//
// Render-graph pass #15 of 40: rebinds blend (+0x84) and two depth targets,
// uploads a zero float4 through device +0x8C with +0x48A8, publishes
// +0x4468+0x10AFC into +0x4484+0x10714 and the embedded blocks +0x4654/+0x4798/
// +0x48DC/+0x4A20/+0x4B64 into its +0x10624..+0x10634 slots, pushes five floats
// (+0x5F20..+0x5F30) to the +0x106B4..+0x106C4 objects, binds a five-slot MRT
// (+0x4764/+0x48A8/+0x49EC/+0x4B30/+0x4C74 with depth +0x8B8, flush 6), then
// two single-slot binds (+0x4C74 flush 8; +0x449C flush none) and two more
// +0x68 depth binds (+0x44FC, +0x44F0) around the 0x4263D0 registry call.
// The /GS cookie (0xA57ABC, 0x8C68A1) is compiler-generated and omitted.
void RenderPass15Water(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040A9E4
        return;
    }
    void* taskManager = g_taskManager;                         // 0040A9F2 [0xEAF4B4], kept at [ebp-0x38]
    RenderStateView* rs = g_pRenderState;                      // 0040A9F9 [0xEAF49C]
    void* blend = rs->field84;                                 // 0040A9FF
    void* device = mkdx::g_d3d10Device;                         // 0040AA08 [0xEABAA8]
    if (device) {                                             // 0040AA0D
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // [ebp-0x24..-0x18]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);                        // 0040AA2A
        device = mkdx::g_d3d10Device;                          // 0040AA2E
    }
    u32 stencilRef = rs->byte44;                               // 0040AA33
    rs->fieldA4 = blend;                                       // 0040AA37
    rs->fieldB0 = blend;                                       // 0040AA3D
    void* depth = renderer->field44F0;                         // 0040AA43
    if (device) {                                             // 0040AA49
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
            device, depth, stencilRef);                         // 0040AA57
        device = mkdx::g_d3d10Device;                          // 0040AA5B
    }
    rs->fieldA0 = depth;                                       // 0040AA60
    rs->fieldAC = depth;                                       // 0040AA66
    {
        float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};             // [ebp-0x14..-0x8]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
            device, renderer->field48A8, zero4);                // 0040AA8C
    }
    {
        // +0x4468's camera word is republished into the +0x4484 context and
        // that context becomes the sprite context.
        void* owner = renderer->field4468;                      // 0040AA8E
        void* pub = renderer->field4484;                        // 0040AA94
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(pub) + 0x10714) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(owner) + 0x10AFC); // 0040AAA0
        g_spriteContext = pub;                                 // 0040AAAD [0xEAF4C4]
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pub) + 0x10620) =
            renderer->byte5E60
                ? static_cast<void*>(renderer->field4510)
                : nullptr;                                     // 0040AAA6-AC4
    }
    // Embedded blocks of the renderer handed to the context as its per-slot
    // argument sources (+0x10624..+0x10634).
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field4484) + 0x10624) =
        renderer->field4654;                                   // 0040AAD6
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field4484) + 0x10628) =
        renderer->field4798;                                   // 0040AAE8
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field4484) + 0x1062C) =
        renderer->field48DC;                                   // 0040AAFA
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field4484) + 0x10630) =
        renderer->field4A20;                                   // 0040AB0C
    *reinterpret_cast<void**>(static_cast<uint8_t*>(renderer->field4484) + 0x10634) =
        renderer->field4B64;                                   // 0040AB1E
    // Five float uploads to the effect-variable objects at +0x106B4..+0x106C4.
    // The callee receives the interface word at obj+0 in ECX and the object
    // plus the float on the stack; written vt[0x64](obj, value) following the
    // convention of pass 20 - the roles are not established.
    {
        void* obj = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(renderer->field4484) + 0x106B4); // 0040AB2A
        void** vt = *reinterpret_cast<void***>(obj);            // 0040AB36
        reinterpret_cast<void (*)(void*, float)>(vt[0x64 / 4])(
            obj, renderer->float5F20);                          // 0040AB40
    }
    {
        float value28 = renderer->float5F28;                    // 0040AB42, [ebp-0x3C]
        float value2C = renderer->float5F2C;                    // 0040AB57, [ebp-0x40]
        void* obj = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(renderer->field4484) + 0x106B8); // 0040AB51
        void** vt = *reinterpret_cast<void***>(obj);            // 0040AB5D
        reinterpret_cast<void (*)(void*, float)>(vt[0x64 / 4])(
            obj, renderer->float5F24);                          // 0040AB70
        obj = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(renderer->field4484) + 0x106BC); // 0040AB75
        vt = *reinterpret_cast<void***>(obj);                   // 0040AB7B
        reinterpret_cast<void (*)(void*, float)>(vt[0x64 / 4])(
            obj, value28);                                     // 0040AB85
        obj = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(renderer->field4484) + 0x106C0); // 0040AB8A
        vt = *reinterpret_cast<void***>(obj);                   // 0040AB90
        reinterpret_cast<void (*)(void*, float)>(vt[0x64 / 4])(
            obj, value2C);                                     // 0040AB9A
        obj = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(renderer->field4484) + 0x106C4); // 0040ABA2
        vt = *reinterpret_cast<void***>(obj);                   // 0040ABAE
        reinterpret_cast<void (*)(void*, float)>(vt[0x64 / 4])(
            obj, renderer->float5F30);                          // 0040ABB8
    }
    {
        // Five-slot MRT bind from the renderer's own target words with
        // +0x8B8 depth; the remaining three slots are null.
        void* device2 = mkdx::g_d3d10Device;                     // 0040ABC6
        void* mrt[8];
        mrt[0] = renderer->field4764;                           // [ebp-0x34]
        mrt[1] = renderer->field48A8;                           // [ebp-0x30]
        mrt[2] = renderer->field49EC;                           // [ebp-0x2C]
        mrt[3] = renderer->field4B30;                           // [ebp-0x28]
        mrt[4] = renderer->field4C74;                           // [ebp-0x24]
        for (int i = 5; i < 8; ++i) {
            mrt[i] = nullptr;                                  // [ebp-0x20..-0x18]
        }
        void** vt = *reinterpret_cast<void***>(device2);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device2, 8, mrt, renderer->field8B8);               // 0040AC17
    }
    rs->fieldB4 = 5;                                           // 0040AC1C
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(renderer->field4484) + 0x106E0) = 0; // 0040AC2C
    if (taskManager) {                                        // 0040AC36
        FlushDrawBatch(taskManager, 6);                        // 0040AC40
    }
    {
        // Second bind: only +0x4C74 with a null depth target.
        void* pub = renderer->field4480;                        // 0040AC45
        void* slot0 = renderer->field4C74;                      // 0040AC4B
        void* device2 = mkdx::g_d3d10Device;                     // 0040AC51
        g_spriteContext = pub;                                 // 0040AC57
        void* mrt[8];
        mrt[0] = slot0;                                        // [ebp-0x60]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                                  // [ebp-0x5C..-0x44]
        }
        void** vt = *reinterpret_cast<void***>(device2);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device2, 8, mrt, nullptr);                          // 0040AC83
    }
    rs->fieldB4 = 1;                                           // 0040AC85
    *reinterpret_cast<u32*>(static_cast<uint8_t*>(renderer->field4480) + 0x1067C) = 0; // 0040AC95
    if (taskManager) {                                        // 0040AC9F
        FlushDrawBatch(taskManager, 8);                        // 0040ACA9
    }
    {
        // Third bind: only +0x449C with a null depth target.
        void* pub = renderer->field4484;                        // 0040ACAE
        void* slot0 = renderer->field449C;                      // 0040ACB4
        void* device2 = mkdx::g_d3d10Device;                     // 0040ACBA
        RenderStateView* rs2 = g_pRenderState;                 // 0040ACC0
        g_spriteContext = pub;                                 // 0040ACC6
        void* mrt[8];
        mrt[0] = slot0;                                        // [ebp-0x34]
        for (int i = 1; i < 8; ++i) {
            mrt[i] = nullptr;                                  // [ebp-0x30..-0x18]
        }
        void** vt = *reinterpret_cast<void***>(device2);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device2, 8, mrt, nullptr);                          // 0040ACF8
        rs2->fieldB4 = 1;                                      // 0040ACFF
    }
    {
        void* depth2 = renderer->field44FC;                     // 0040AD09
        u32 ref = rs->byte44;                                  // 0040AD0F
        void* device2 = mkdx::g_d3d10Device;                     // 0040ACFA
        if (device2) {                                        // 0040AD13
            void** vt = *reinterpret_cast<void***>(device2);
            reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                device2, depth2, ref);                          // 0040AD1F
        }
        rs->fieldA0 = depth2;                                  // 0040AD21
        rs->fieldAC = depth2;                                  // 0040AD27
    }
    d3d10_resource_effect_registry_004263D0(renderer->field4484); // 0040AD34
    {
        void* depth2 = renderer->field44F0;                     // 0040AD3E (ESI reused)
        u32 ref = rs->byte44;                                  // 0040AD44
        void* device2 = mkdx::g_d3d10Device;                     // 0040AD39
        if (device2) {                                        // 0040AD48
            void** vt = *reinterpret_cast<void***>(device2);
            reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                device2, depth2, ref);                          // 0040AD54
        }
        rs->fieldA0 = depth2;                                  // 0040AD56
        rs->fieldAC = depth2;                                  // 0040AD5C
    }
}
}
