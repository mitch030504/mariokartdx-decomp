// B12-render continuation 6, render group: render-graph pass 3
// (lights/shadows). The largest of the pass family reconstructed so far: it
// drives the per-index context loop, the camera-manager record step, and two
// viewport binds around the MRT.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/RenderPass.h"
#include "mkdx/render/RenderPass2.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void FlushDrawBatch(void* list, u32 type);                    // 0x00847950
void* SetViewport(RenderStateView* state, int x, int y, int w, int h); // 0x008475A0
void clAppCameraManager__update(void* manager);               // 0x008324F0
// Out-of-batch helpers (tools/externals.tsv). The guest passes "first"
// arguments in EAX/ECX for the custom-ABI ones; the C++ parameter order below
// is the caller-side order, not a proven callee signature.
void render_helper_0040F600(void* renderer);                  // 0x0040F600
void render_context_reset_00418E10(void* context);            // 0x00418E10
void render_index_helper_00419400(u32 index);                 // 0x00419400
void object_member_00741060();                                // 0x00741060
void object_member_0060CCD0();                                // 0x0060CCD0
void object_member_0060CD20();                                // 0x0060CD20
void object_member_0069DB20();                                // 0x0069DB20
void matrix_transform_00410140(float* out, const float* matrix, const float* v); // 0x00410140 (out EAX, matrix ECX, v stack)
void vec3_helper_0040FA40(float* v);                          // 0x0040FA40 (arg in ESI, not established)
void* BlendVector3(float* out, const float* a, const float* b); // 0x0040F9C0
void object_member_0073FB50(void* self, u32 value);          // 0x0073FB50 (this ECX = [0xEAEE84]+0x38)
void object_member_0060F450(void* self, u32 value);          // 0x0060F450 (this ECX = an object from [0xEC29CC])
// @lift 00409910
// @this ebx
// @class render::RendererTargets
// @branches 39
// @indirect 5   (context +0x34, device +0x90, device +0x60, selected-object +0x30 and +0x3C)
// @extra 0x4510
// @cc custom 1 (renderer on the stack, this in EBX; ret 4)
//
// Render-graph pass #3 of 40 (lights/shadows): publishes +0x4474 as the sprite
// context, runs the +0x4478-indexed context loop (per-index helper, batch
// flush tag 0xD, optional global callbacks, context +0x34), then - when
// +0x5E60 is set - updates the render manager's camera record (+0xEEC/+0xEE8,
// records of 0x1A8 bytes at manager+0), swaps +0x6D0 with the global lensflare
// distance, binds the MRT from +0x4620 with depth +0xB40, sets a 0x280x0x280
// viewport, runs a two-iteration matrix loop, and restores the viewport.
void RenderPass03LightsShadows(RendererTargets* renderer)
{
    if (renderer->byte44A5) {                                  // 00409926
        return;
    }
    RenderStateView* rs = g_pRenderState;                      // 00409933 (also stored to [ebp+8])
    g_renderFlagsEAF4C8 = 1;                                   // 0040994A
    g_spriteContext = renderer->field4474;                     // 00409954
    if (renderer->byte5E61) {                                  // 0040992C/5A
        render_helper_0040F600(renderer);                      // 00409961
        render_context_reset_00418E10(renderer->field4478);    // 0040996D
        *reinterpret_cast<uint8_t*>(
            static_cast<uint8_t*>(renderer->field4474) + 0x1065C) = 1; // 00409978
        g_spriteContext = renderer->field4474;                 // 00409987
        for (u32 i = 0; ; ++i) {                               // 00409992 (bound re-read)
            if (!(renderer->byte44A7 && i == 2)) {              // 0040999F-A4
                render_index_helper_00419400(i);               // 004099A7
                if (g_taskManager) {                           // 004099B1
                    FlushDrawBatch(g_taskManager, 0xD);         // 004099BB
                }
                if (i == 0 || (i == 1 && !renderer->byte44A8)) { // 004099C0-D6
                    if (g_global_EAEE84) {                     // 004099DF
                        object_member_00741060();              // 004099E1
                    }
                    if (g_context_EC29CC) {                    // 004099EE
                        object_member_0060CCD0();              // 004099F0
                        object_member_0060CD20();              // 004099FB
                    }
                    if (g_global_EAEE94) {                     // 00409A07
                        object_member_0069DB20();              // 00409A09
                    }
                }
            }
            {   // context +0x34 slot, ECX = context
                void* ctx = renderer->field4478;               // 00409A1B
                void** cvt = *reinterpret_cast<void***>(ctx);
                reinterpret_cast<void (*)()>(cvt[0x34 / 4])(); // 00409A19
            }
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(
                    *reinterpret_cast<u32*>(static_cast<uint8_t*>(
                        renderer->field4478) + 0x10770))) {     // 00409A28
                break;
            }
        }
    }
    g_renderFlagsEAF4C8 = 0;                                   // 00409A35
    if (!renderer->byte5E60) {                                 // 00409A3F
        return;
    }
    // Working vectors reused across the two stages below (stack slots from
    // the lift): mat = [ebp-0x14..-0xC], vec = [ebp-0x2C..-0x24],
    // out = [ebp-0x20..-0x18], blended = [ebp-0x78..-0x70].
    float mat[3];
    float vec[3];
    float out[3];
    float blended[3];
    void* mgr = g_renderManagerEAF4B0;                         // 00409A45 [0xEAF4B0]
    {
        u32* src = *reinterpret_cast<u32**>(static_cast<uint8_t*>(mgr) + 0xEE8); // 00409A4B
        for (int k = 0; k < 3; ++k) {
            mat[k] = *reinterpret_cast<float*>(src + k);       // [eax..eax+8]
            vec[k] = *reinterpret_cast<float*>(src + 3 + k);   // [eax+0xC..0x14]
        }
        matrix_transform_00410140(out, mat, vec);              // 00409A7E
        vec3_helper_0040FA40(out);                             // 00409A86 (arg in ESI)
        // The double constant is added in extended precision and rounded
        // once on the store (00409A8D-9F).
        out[1] = static_cast<float>(out[1] + g_double_A17910);
        void* r = BlendVector3(blended, out, mat);             // 00409AA2
        {
            const float* v = static_cast<const float*>(r);     // EAX = out pointer
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6A0) = v[0]; // 00409AA9
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6A4) = v[1]; // 00409AB2
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6A8) = v[2]; // 00409ABE
        }
        BlendVector3(blended, out, vec);                       // 00409ACA
        {
            mgr = g_renderManagerEAF4B0;                       // 00409AD1
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6AC) = blended[0]; // 00409AD7
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6B0) = blended[1]; // 00409AE0
            *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0x6B4) = blended[2]; // 00409AE9
        }
    }
    // Camera record step of the manager: +0xEEC is the record index, +0xEE8
    // the current record pointer (records of 0x1A8 bytes at manager+0).
    u32 recordIndex = *reinterpret_cast<u32*>(static_cast<uint8_t*>(mgr) + 0xEEC); // 00409AF4, kept at [ebp-0x34]
    {
        mgr = g_renderManagerEAF4B0;                           // 00409AEF
        u32* pIndex = reinterpret_cast<u32*>(static_cast<uint8_t*>(mgr) + 0xEEC);
        uint8_t** pRecord = reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(mgr) + 0xEE8);
        if (recordIndex != 4) {                                // 00409B08
            *pIndex = 4;                                      // 00409B17
            *pRecord = static_cast<uint8_t*>(mgr) + 0x6A0;    // 00409B1D
            if (*reinterpret_cast<u32*>(static_cast<uint8_t*>(mgr) + 0xEFC) == 4) { // 00409B0A
                float f = *reinterpret_cast<float*>(static_cast<uint8_t*>(mgr) + 0xEF0);
                // x87 fcomp + test ah,5: the lea runs only when f is not NaN.
                if (f == f) {                                 // 00409B27-32
                    *pRecord = static_cast<uint8_t*>(mgr) + 0xD40; // 00409B3A
                }
            }
            if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(mgr) + 0xF00) &&
                *pIndex == 1) {                               // 00409B40-4C
                *pRecord = static_cast<uint8_t*>(mgr) + 0x9F0; // 00409B54
            }
            clAppCameraManager__update(mgr);                         // 00409B5B
        }
    }
    // Lensflare camera distance: save +0x6D0, swap in 0xA18408, update,
    // restore before the final record step.
    float savedDistance = *reinterpret_cast<float*>(static_cast<uint8_t*>(
        g_renderManagerEAF4B0) + 0x6D0);                       // 00409B65, [ebp-0x30]
    *reinterpret_cast<float*>(static_cast<uint8_t*>(
        g_renderManagerEAF4B0) + 0x6D0) = g_float_A18408;     // 00409B74
    clAppCameraManager__update(g_renderManagerEAF4B0);       // 00409B80
    g_renderFlagsEAF4C8 |= 6;                                  // 00409B90
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field446C) + 0x10674) = 1; // 00409B97
    void* device = mkdx::g_d3d10Device;                         // [ebp-8] from 00409938
    g_spriteContext = renderer->field446C;                     // 00409BAC
    {
        void** vt = *reinterpret_cast<void***>(device);
        // Opaque device call, six stack arguments
        // (device, +0xB40, 3, 1.0f, device vtable, 0) through slot +0x90,
        // the same shape as passes 1/32/35. Argument roles not established.
        reinterpret_cast<void (*)(void*, void*, int, float, void*, int)>(
            vt[0x90 / 4])(device, renderer->fieldB40, 3, 1.0f,
                         static_cast<void*>(vt), 0);            // 00409BC2
    }
    void* viewport = SetViewport(rs, 0, 0, 0x280, 0x280);       // 00409BD5
    u32 vp0 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(viewport) + 0x00); // [ebp-0x4C]
    u32 vp1 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(viewport) + 0x04); // [ebp-0x48]
    u32 vp2 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(viewport) + 0x08); // [ebp-0x44]
    u32 vp3 = *reinterpret_cast<u32*>(static_cast<uint8_t*>(viewport) + 0x0C); // [ebp-0x40]
    {
        void* mrt[8];
        mrt[0] = renderer->field4620;                           // [ebp-0x6C]
        for (int k = 1; k < 8; ++k) {
            mrt[k] = nullptr;                                 // [ebp-0x68..-0x50]
        }
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, u32, void**, void*)>(vt[0x60 / 4])(
            device, 8, mrt, renderer->fieldB40);                // 00409C3C
    }
    rs->fieldB4 = 1;                                           // 00409C3E
    if (!renderer->byte44A6) {                                 // 00409C4F
        for (int i = 0; i < 2; ++i) {                           // [ebp-8] reused as i
            if (i == 1) {                                      // 00409C5D
                SetViewport(rs, 0x280, 0, 0x280, 0x280);        // 00409C73
            }
            float tmp[3];                                      // [ebp-0x78..-0x70]
            float xy[3];                                       // [ebp-0x84..-0x7C]
            float out2[3];                                     // [ebp-0x90..-0x88]
            matrix_transform_00410140(tmp, mat, vec);           // 00409C82
            void* r = BlendVector3(xy, out, mat);               // 00409C96 (a = [ebp-0x20])
            matrix_transform_00410140(out2, static_cast<const float*>(r), tmp); // 00409CA4
            {
                void* m = g_renderManagerEAF4B0;               // 00409CAB
                *reinterpret_cast<float*>(static_cast<uint8_t*>(m) + 0x6AC) = out2[0]; // 00409CB1
                *reinterpret_cast<float*>(static_cast<uint8_t*>(m) + 0x6B0) = out2[1]; // 00409CBA
                *reinterpret_cast<float*>(static_cast<uint8_t*>(m) + 0x6B4) = out2[2]; // 00409CC3
            }
            clAppCameraManager__update(g_renderManagerEAF4B0);    // 00409CD0
        }
    }
    {
        // Record step on +0xEEC using the index saved before the MRT bind.
        void* m = g_renderManagerEAF4B0;                       // 00409DB8
        if (*reinterpret_cast<u32*>(static_cast<uint8_t*>(m) + 0xEEC) != recordIndex) { // 00409DC1
            void* record = static_cast<uint8_t*>(m) + recordIndex * 0x1A8; // 00409DCB-D1
            *reinterpret_cast<u32*>(static_cast<uint8_t*>(m) + 0xEEC) = recordIndex; // 00409DD3
            *reinterpret_cast<void**>(static_cast<uint8_t*>(m) + 0xEE8) = record; // 00409DD9
            if (recordIndex == *reinterpret_cast<u32*>(static_cast<uint8_t*>(m) + 0xEFC)) { // 00409DDF
                float f = *reinterpret_cast<float*>(static_cast<uint8_t*>(m) + 0xEF0);
                if (f == f) {                                 // 00409DE9-F4
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(m) + 0xEE8) =
                        static_cast<uint8_t*>(m) + 0xD40;      // 00409DFC
                }
            }
            if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(m) + 0xF00) &&
                (recordIndex == 0 || recordIndex == 1)) {      // 00409E02-12
                *reinterpret_cast<void**>(static_cast<uint8_t*>(m) + 0xEE8) =
                    static_cast<uint8_t*>(m) + 0x9F0;          // 00409E1A
            }
        }
    }
    *reinterpret_cast<float*>(static_cast<uint8_t*>(
        g_renderManagerEAF4B0) + 0x6D0) = savedDistance;       // 00409D30
    clAppCameraManager__update(g_renderManagerEAF4B0);       // 00409D3D
    {
        void* m = g_renderManagerEAF4B0;                       // 00409D42
        if (g_global_EAEE84) {                                 // 00409D49
            void* self = static_cast<uint8_t*>(g_global_EAEE84) + 0x38; // [0xEAEE84]+0x38
            object_member_0073FB50(self, 0);                   // 00409D50
            object_member_0073FB50(self, 1);                   // 00409D5F
        }
        (void)m;
    }
    if (g_context_EC29CC) {                                   // 00409D6B
        void* obj = g_context_EC29CC;                         // 00409D64
        if (*reinterpret_cast<u32*>(obj) == 8) {               // 00409D6D
            u32 a = *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x10); // 00409D74
            u32 b = *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x14); // 00409D7E
            object_member_0060F450(obj, a);                    // 00409D79
            object_member_0060F450(obj, b);                    // 00409D83
            obj = g_context_EC29CC;                            // 00409D88
        }
        if (*reinterpret_cast<u32*>(obj) == 8) {               // 00409D8D
            u32 a = *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x10); // 00409D94
            u32 b = *reinterpret_cast<u32*>(static_cast<uint8_t*>(obj) + 0x14); // 00409D9E
            object_member_0060F450(obj, a);                    // 00409D99
            object_member_0060F450(obj, b);                    // 00409DA3
        }
    }
    {
        void* obj = renderer->field450C;                        // 00409CD5
        void* ctx = renderer->field446C;                        // 00409CDB
        g_spriteContext = ctx;                                 // 00409CE1
        if (obj && *reinterpret_cast<uint8_t*>(
                static_cast<uint8_t*>(obj) + 0x18)) {          // 00409CEB
            void* selected = *reinterpret_cast<void**>(obj);    // 00409CF8
            if (g_renderFlagsEAF4C8 & 1) {                      // 00409CF1
                void* alt = *reinterpret_cast<void**>(
                    static_cast<uint8_t*>(obj) + 0x04);         // 00409CFC
                if (alt) {                                     // 00409CFF
                    selected = alt;                            // 00409D03
                }
            }
            if (selected) {                                    // 00409D05
                void** svt = *reinterpret_cast<void***>(selected);
                if (!ctx) {                                    // 00409D0B
                    reinterpret_cast<void (*)(void*, int)>(svt[0x30 / 4])(
                        selected, 0);                          // 00409D14
                } else {
                    void* manager = g_renderManagerEAF4B0;     // 00409D1E
                    reinterpret_cast<void (*)(void*, void*, void*)>(
                        svt[0x3C / 4])(selected, manager, ctx); // 00409D25
                }
            }
        }
    }
    SetViewport(rs, static_cast<int>(vp0), static_cast<int>(vp1),
                static_cast<int>(vp2), static_cast<int>(vp3)); // 00409E33
    *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(renderer->field446C) + 0x10674) = 0; // 00409E3E
    g_renderFlagsEAF4C8 = 0;                                   // 00409E45
}
}
