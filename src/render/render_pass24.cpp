// B12-render continuation 7, render group: render-graph pass 24.
// The biggest reconstructed pass: target/render-state rebinding, two
// conditional MRT/effect sections, the +0x4490/+0x4494/+0x4498 effect objects
// and a final viewport restore.
#include <cstdint>
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void* SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void MathHelper0041F130(void* self, int value);       // 0x0041F130
void SetSubobjectFloats(float a, float b, float c, float d); // 0x004062D0
// Out-of-batch helpers (tools/externals.tsv). The custom-ABI ones take their
// first argument in ECX; the C++ parameter order is the caller-side order.
void fpu_heavy_transform_geometry_0041EF00(void* self, void* arg); // 0x0041EF00
void fpu_heavy_transform_geometry_004247F0(void* self); // 0x004247F0
void fpu_heavy_transform_geometry_00420410(void* self); // 0x00420410
void fpu_heavy_transform_geometry_00421EE0(void* self); // 0x00421EE0
void* alias_of_lazy_singleton_getter_0083B160(void);  // 0x0083B160
uint8_t unknown_callee_00749600(void);                 // 0x00749600 (no established name; returns a status byte)
// @lift 0040DF60
// @this edi
// @class render::RendererTargets
// @branches 30
// @indirect 17
// @extra 0x5EB4 0x5BD8 0x5D1C 0x5074 0x51B8 0x4CA8 0x4DEC 0x4F30
// @cc custom 0 (this in EDI, no stack arguments) 0x8C68A1
//
// Render-graph pass #24 of 40: rebinds +0x44E8 (device +0x74) and the +0x80
// blend, resolves a trampoline through [0xEAEE84]+0x38/+0x2580/+0x738 and the
// 0x749600 callback flag, then - gated by +0x4490 - binds +0x44FC/+0x44F0,
// sets the full viewport, publishes +0x5074/+0x51B8 into the +0x4490 object and
// calls its +0x4247F0 slot. When +0x5F10/+0x448C/+0x4464 are all set it uploads
// a float4 (x,x,x,1), binds +0x4DB8, publishes +0x5F14..+0x5F9C into +0x448C,
// runs three more MRT binds and the 0x41F130/0x41EF00 helpers. The +0x4494
// block then gets the 0x5584..0x55A4 parameter set (with the 0x99265C clamp and
// the 0..0xB clamp), and the +0x4498 block the 0x33C..0x3A4 set before
// 0x4062D0/0x420410. The /GS cookie (0xA57ABC, 0x8C68A1) is compiler-generated
// and omitted.
void RenderPass24PostBloom(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 0040DF70
        return;
    }
    RenderStateView* rs = g_pRenderState;                      // 0040DF85 [0xEAF49C]
    void* device = mkdx::g_d3d10Device;                         // 0040DF7F [0xEABAA8]
    {
        void* color = renderer->field44E8;                      // 0040DF8B
        if (device) {                                          // 0040DF91
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(
                device, color);                                // 0040DF9C
            device = mkdx::g_d3d10Device;                       // 0040DF9E
        }
        rs->field9C = color;                                   // 0040DFA6
        rs->fieldA8 = color;                                   // 0040DFAC
        void* blend = rs->field80;                              // 0040DFB2
        if (device) {                                          // 0040DFB8
            float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};        // [ebp-0x4C..-0x40]
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
                device, blend, factors, -1);                    // 0040DFD5
            device = mkdx::g_d3d10Device;                       // 0040DFD9
        }
        rs->fieldA4 = blend;                                    // 0040DFDF
        rs->fieldB0 = blend;                                    // 0040DFE5
    }
    void* trampoline = nullptr;                                // ESI
    if (g_global_EAEE84) {                                     // 0040DFEB
        void* a = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(g_global_EAEE84) + 0x38);    // 0040DFF6
        if (a) {                                              // 0040DFF9
            void* b = *reinterpret_cast<void**>(
                static_cast<uint8_t*>(a) + 0x2580);            // 0040DFFD
            if (b) {                                          // 0040E003
                trampoline = *reinterpret_cast<void**>(
                    static_cast<uint8_t*>(b) + 0x738);         // 0040E007
            }
        }
    }
    bool callbackNull = false;                                 // CL
    if (g_global_EAEE80) {                                     // 0040E013
        callbackNull = (unknown_callee_00749600() == 0);       // 0040E01C-23 (sete cl)
    }
    if (renderer->field4490) {                                  // 0040E026
        bool run = (static_cast<int32_t>(reinterpret_cast<intptr_t>(trampoline)) > 0) ||
                   (*reinterpret_cast<uint8_t*>(
                        static_cast<uint8_t*>(renderer->field4490) + 0x24) == 0) ||
                   !callbackNull;                              // 0040E036-40
        if (run) {
            // ---- +0x4490 section ----------------------------------------
            void* depth = renderer->field44FC;                  // 0040E046
            u32 ref = rs->byte44;                              // 0040E04E
            if (device) {                                     // 0040E052
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                    device, depth, ref);                       // 0040E05E
                device = mkdx::g_d3d10Device;                   // 0040E060
            }
            ref = rs->byte44;                                 // 0040E066
            rs->fieldA0 = depth;                              // 0040E06A
            depth = renderer->field44F0;                      // 0040E070
            if (device) {                                     // 0040E076
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                    device, depth, ref);                       // 0040E082
            }
            rs->fieldA0 = depth;                              // 0040E089
            {
                // Viewport from 0xEC29C0 (+4 width, +8 height).
                int32_t w = *reinterpret_cast<int32_t*>(
                    static_cast<uint8_t*>(g_submitCtx) + 0x04); // 0040E092
                int32_t h = *reinterpret_cast<int32_t*>(
                    static_cast<uint8_t*>(g_submitCtx) + 0x08); // 0040E08F
                SetViewport(rs, 0, 0, w, h);                   // 0040E09D
            }
            if (renderer->field52F0) {                         // 0040E0A2
                float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};     // [ebp-0x14..-0x8]
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
                    device, renderer->field52C8, zero4);       // 0040E0D2
            }
            {
                void* obj = renderer->field4490;                // 0040E0D4
                *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x18) =
                    static_cast<void*>(renderer->field5074);   // 0040E0E0
                obj = renderer->field4490;                     // 0040E0E3
                *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x1C) =
                    static_cast<void*>(renderer->field51B8);   // 0040E0EF
                fpu_heavy_transform_geometry_004247F0(renderer->field4490); // 0040E0F8
            }
            {
                void* depth2 = renderer->field44FC;             // 0040E103
                u32 ref2 = rs->byte44;                         // 0040E109
                if (device) {                                 // 0040E10D
                    void** vt = *reinterpret_cast<void***>(device);
                    reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                        device, depth2, ref2);                 // 0040E119
                    device = mkdx::g_d3d10Device;               // 0040E11B
                }
                rs->fieldA0 = depth2;                          // 0040E125
                rs->fieldAC = depth2;                          // 0040E12B
                void* depth3 = renderer->field44F0;             // 0040E131
                if (device) {                                 // 0040E137
                    void** vt = *reinterpret_cast<void***>(device);
                    reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                        device, depth3, ref2);                 // 0040E143
                    device = mkdx::g_d3d10Device;               // 0040E145
                }
                rs->fieldA0 = depth3;                          // 0040E14D
                rs->fieldAC = depth3;                          // 0040E153
            }
        }
    }
    if (renderer->byte5F10 && renderer->field448C && renderer->field4464) { // 0040E159-7A
        {
            // ---- +0x448C effect section ---------------------------------
            void* depth = renderer->field44FC;                  // 0040E180
            u32 ref = rs->byte44;                              // 0040E186
            if (device) {                                     // 0040E18A
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                    device, depth, ref);                       // 0040E198
                device = mkdx::g_d3d10Device;                   // 0040E19C
            }
            rs->fieldA0 = depth;                              // 0040E1A6
            depth = renderer->field44F0;                      // 0040E1AC
            if (device) {                                     // 0040E1B2
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                    device, depth, ref);                       // 0040E1C0
                device = mkdx::g_d3d10Device;                   // 0040E1C4
            }
            float upload[4];
            upload[0] = 0.0f;                                  // 0040E1CA-1D4 LIKELY: the x87
            upload[1] = 0.0f;                                  //   stack value copied three times
            upload[2] = 0.0f;                                  //   (a fldz left by the blend block)
            upload[3] = 1.0f;                                  // 0040E1DD fld1
            {
                void* arg = renderer->field4DB8;                // 0040E1DF
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, void*, const float*)>(vt[0x8C / 4])(
                    device, arg, upload);                      // 0040E1F2
            }
            {
                void* mrt[8];
                mrt[0] = renderer->field4DB8;                   // [ebp-0x38]
                for (int i = 1; i < 8; ++i) {
                    mrt[i] = nullptr;                         // [ebp-0x34..-0x1C]
                }
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                    device, 8, mrt, nullptr);                   // 0040E228
            }
            rs->fieldB4 = 1;                                   // 0040E22A
            {
                void* ctx = renderer->field448C;                 // 0040E23A
                float f18 = renderer->float5F18;                 // 0040E234, [ebp-0x3C]
                *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x1067C) =
                    renderer->float5F14;                        // 0040E249
                *reinterpret_cast<float*>(static_cast<uint8_t*>(ctx) + 0x10680) =
                    f18;                                       // 0040E252
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x10670) =
                    renderer->field5F94;                        // 0040E264
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x10674) =
                    renderer->field5F98;                        // 0040E270
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(ctx) + 0x10678) =
                    renderer->field5F9C;                        // 0040E27C
            }
            fpu_heavy_transform_geometry_0041EF00(
                renderer->field4464, renderer->field448C);      // 0040E28F
            MathHelper0041F130(
                static_cast<uint8_t*>(renderer->field4468) + 0x10DBC, 0); // 0040E2A8
            {
                // Bind 2: +0x4EFC (saved at [ebp-0x18] for the fourth bind).
                void* slot = renderer->field4EFC;                // 0040E2B3
                void* mrt[8];
                mrt[0] = slot;                                  // [ebp-0x38]
                for (int i = 1; i < 8; ++i) {
                    mrt[i] = nullptr;                           // [ebp-0x34..-0x1C]
                }
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                    device, 8, mrt, nullptr);                   // 0040E2EC
            }
            rs->fieldB4 = 1;                                   // 0040E2EE
            MathHelper0041F130(
                reinterpret_cast<uint8_t*>(renderer) + 0x4CA8, 2);   // 0040E306
            {
                // Bind 3: +0x5040.
                void* slot = renderer->field5040;                // 0040E2AD, [ebp-0x3C]
                void* mrt[8];
                mrt[0] = slot;                                  // [ebp-0x38]
                for (int i = 1; i < 8; ++i) {
                    mrt[i] = nullptr;                           // [ebp-0x34..-0x1C]
                }
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                    device, 8, mrt, nullptr);                   // 0040E33C
            }
            rs->fieldB4 = 1;                                   // 0040E33E
            MathHelper0041F130(
                reinterpret_cast<uint8_t*>(renderer) + 0x4DEC, 2);   // 0040E356
            {
                // Bind 4: +0x4EFC again.
                void* slot = renderer->field4EFC;                // 0040E35B, [ebp-0x18]
                void* mrt[8];
                mrt[0] = slot;                                  // [ebp-0x38]
                for (int i = 1; i < 8; ++i) {
                    mrt[i] = nullptr;                           // [ebp-0x34..-0x1C]
                }
                void** vt = *reinterpret_cast<void***>(device);
                reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                    device, 8, mrt, nullptr);                   // 0040E38C
            }
            rs->fieldB4 = 1;                                   // 0040E38E
            MathHelper0041F130(
                reinterpret_cast<uint8_t*>(renderer) + 0x4F30, 2);   // 0040E3A6
            {
                void* depth2 = renderer->field44FC;              // 0040E3B1
                u32 ref2 = rs->byte44;                          // 0040E3B7
                if (device) {                                  // 0040E3BB
                    void** vt = *reinterpret_cast<void***>(device);
                    reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                        device, depth2, ref2);                  // 0040E3C7
                    device = mkdx::g_d3d10Device;                // 0040E3C9
                }
                rs->fieldA0 = depth2;                           // 0040E3D3
                rs->fieldAC = depth2;                           // 0040E3D9
                depth2 = renderer->field44F0;                    // 0040E3DF
                if (device) {                                  // 0040E3E5
                    void** vt = *reinterpret_cast<void***>(device);
                    reinterpret_cast<void (*)(void*, void*, u32)>(vt[0x68 / 4])(
                        device, depth2, ref2);                  // 0040E3F1
                }
                rs->fieldA0 = depth2;                           // 0040E3F9
                rs->fieldAC = depth2;                           // 0040E3FF
            }
        }
    }
    if (renderer->field4494) {                                  // 0040E409
        // ---- +0x4494 parameter block ------------------------------------
        void* obj = renderer->field4494;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x70) =
            renderer->field4E4;                                // 0040E41D
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x5584) =
            renderer->float5E84;                               // 0040E42C
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x5590) =
            renderer->float5E88;                               // 0040E43E
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x5598) =
            renderer->float5E94;                               // 0040E459
        {
            float v = renderer->float5E90;                      // 0040E44A, [ebp-0x18]
            *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x5594) = v; // 0040E462
            // fcom with 0x99265C + fnstsw/test ah,1: the constant is stored
            // back when it is not less than the value.
            if (g_float_99265C >= v) {                          // 0040E468-77
                *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x5594) =
                    g_float_99265C;                            // 0040E479
            }
        }
        {
            int32_t n = renderer->field5E9C;                    // 0040E483
            if (n > 0xB) {                                     // 0040E48F-92
                n = 0xB;                                       // 0040E494
            } else if (n < 0) {                                // 0040E49B-9D
                n = 0;                                         // 0040E49F
            }
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x559C) = n; // 0040E4A1
        }
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x55A4) =
            renderer->float5EA0;                               // 0040E4B3
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x558C) =
            renderer->float5F70;                               // 0040E4C5
        fpu_heavy_transform_geometry_00421EE0(obj);            // 0040E4D1
    }
    {
        // ---- +0x449C target bind ----------------------------------------
        void* target;
        if (renderer->field5E74) {                              // 0040E4DC
            target = renderer->fieldC80;                       // 0040E4E5
        } else {
            target = alias_of_lazy_singleton_getter_0083B160(); // 0040E4ED (returns the target)
        }
        renderer->field449C = target;                          // 0040E4F8
        {
            void* mrt[8];
            mrt[0] = target;                                   // [ebp-0x38]
            for (int i = 1; i < 8; ++i) {
                mrt[i] = nullptr;                              // [ebp-0x34..-0x1C]
            }
            void** vt = *reinterpret_cast<void***>(device);
            reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
                device, 8, mrt, renderer->field8B8);            // 0040E531
        }
        rs->fieldB4 = 1;                                       // 0040E538
        {
            int32_t w = *reinterpret_cast<int32_t*>(
                static_cast<uint8_t*>(g_submitCtx) + 0x04);     // 0040E545
            int32_t h = *reinterpret_cast<int32_t*>(
                static_cast<uint8_t*>(g_submitCtx) + 0x08);     // 0040E542
            SetViewport(rs, 0, 0, w, h);                        // 0040E550
        }
    }
    if (!renderer->field4498) {                                 // 0040E555
        return;
    }
    {
        // ---- +0x4498 effect block ---------------------------------------
        void* obj = renderer->field4498;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x54) =
            renderer->field449C;                               // 0040E569
        obj = renderer->field4498;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x32C) =
            static_cast<void*>(renderer->field5BD8);            // 0040E578
        obj = renderer->field4498;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x330) =
            static_cast<void*>(renderer->field5D1C);            // 0040E58A
        obj = renderer->field4498;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x84) =
            renderer->field4E4;                                // 0040E59C
        {
            void* src = renderer->field4494;                    // 0040E5A2
            int32_t index = *reinterpret_cast<int32_t*>(
                static_cast<uint8_t*>(src) + 0x5030);           // 0040E5A8
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x88) =
                *reinterpret_cast<u32*>(
                    static_cast<uint8_t*>(src) + index * 0x144 + 0x3564); // 0040E5BA-C1
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x8C) =
                *reinterpret_cast<u32*>(
                    static_cast<uint8_t*>(src) + index * 0x144 + 0x37EC); // 0040E5DF-E6
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0xA0) =
                *reinterpret_cast<u32*>(
                    static_cast<uint8_t*>(src) + index * 0x144 + 0x3564); // 0040E604-B
            {
                int32_t index2 = *reinterpret_cast<int32_t*>(
                    static_cast<uint8_t*>(src) + 0x55A0);       // 0040E617
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x90) =
                    *reinterpret_cast<u32*>(
                        static_cast<uint8_t*>(src) + index2 * 0x144 + 0x408); // 0040E630-37
            }
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x94) =
                *reinterpret_cast<u32*>(static_cast<uint8_t*>(src) + 0x3A74); // 0040E64F
        }
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x364) =
            renderer->float5EA4;                               // 0040E661
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x368) =
            renderer->float5EA8;                               // 0040E673
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x36C) =
            1.0f / renderer->float5EB0;                         // 0040E67F-8F
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x370) =
            renderer->float5E84;                               // 0040E6A1
        *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(obj) + 0x37C) =
            renderer->byte5E80;                                // 0040E6B3
        *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(obj) + 0x37D) =
            renderer->byte5E8C;                                // 0040E6C5
        *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(obj) + 0x37E) =
            renderer->byte5E98;                                // 0040E6D7
        *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(obj) + 0x37F) = 1; // 0040E6E3
        *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x374) =
            renderer->float5F70;                               // 0040E6F6
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x344) =
            renderer->field5FA8;                               // 0040E708
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x348) =
            renderer->field5FAC;                               // 0040E714
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x33C) =
            renderer->field5FA0;                               // 0040E726
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x340) =
            renderer->field5FA4;                               // 0040E732
        if (g_frameStepGate == 0) {                             // 0040E629/738
            *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x3A0) +=
                renderer->float5F34;                           // 0040E755
            *reinterpret_cast<float*>(static_cast<uint8_t*>(obj) + 0x3A4) +=
                renderer->float5F38;                           // 0040E764
        }
        SetSubobjectFloats(renderer->float5F3C, renderer->float5F44,
                           renderer->float5F40, renderer->float5F48); // 0040E79A
        *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x98) =
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(renderer->field4468) + 0x10AFC); // 0040E7B1
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x1DC) =
            &renderer->field5EB4;                              // 0040E7C3
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0x9C) =
            renderer->field8B0;                                // 0040E7D5
        fpu_heavy_transform_geometry_00420410(obj);             // 0040E7E2
    }
}
}
