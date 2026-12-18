// ---------------------------------------------------------------------------
// forward6.cpp - d3d10-resource group (continuation pass cont-backend6-res):
// the two interface-forwarding bodies 0x0041B120 and 0x004263D0.
//
// Both are "begin/end one render pass" sequences: they hand a 0x20-byte
// begin block to the device wrapper (vtable +0x60), feed a series of
// interface slots (+0x64 / +0x6C / +0x74), run the generic technique
// executor, and close the pass the same way. The exact interface classes are
// not established; calls are named by slot offset.
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/render/forward6.h"
namespace d3d10_res {
static PassBeginBlock MakeBeginBlock(SceneRoot110 *scene)
{
    PassBeginBlock block;
    block.object = scene->field449C;              // +0x449C
    block.zero04 = 0;
    block.zero08 = 0;
    block.zero0C = 0;
    block.zero10 = 0;
    block.zero14 = 0;
    block.zero18 = 0;
    block.zero1C = 0;
    return block;
}
// ---------------------------------------------------------------------------
// 0x0041B120 - begin/apply/end one render pass (the 0x1113C interface set)
// ---------------------------------------------------------------------------
// 0x0041B120 - first begin block on the device wrapper, then the four
// +0x1113C..+0x1114C interfaces (+0x64) with the renderer fields and the scene
// fields, a camera transform batch over the matrix at [0xEAF4B0]->+0xEE8+0xB4
// (result handed to +0x11138), a 4-float vector {m[0],m[1],m[2],m[0xC]} handed
// to +0x11154 (+0x6C), +0x11150 (+0x74, argument 0), the technique executor,
// the same five interfaces again with 0, the +0x110E8 interface pair
// (+0x10 then +0x1C of its result), and a second begin block.
// Original ABI: renderer at [esp+4] (EBX), ret 4.
// Note: the begin block is 8 dwords: [0] = [scene+0x449C], [1..7] = 0; the
// callee gets (8, &block, [scene+0x8B8]) with itself as the first argument.
// @lift 0041B120
// @this ebx the renderer object (first stack argument)
// @class Renderer11100
// @branches 0
// @indirect 17
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void BeginScenePass(Renderer11100 *renderer)
{
    SceneRoot110 *scene = reinterpret_cast<SceneRoot110 *>(
        AsPointer(g_pSceneRoot));                  // 0x00EAD0B0
    RenderContext110 *context = reinterpret_cast<RenderContext110 *>(
        AsPointer(g_pRenderContext));              // 0x00EAF49C
    RenderMain110 *main = reinterpret_cast<RenderMain110 *>(
        AsPointer(g_pRenderer));                   // 0x00EAF4B0
    ProjectionSource110 *projection = reinterpret_cast<ProjectionSource110 *>(
        AsPointer(g_projectionSource));            // 0x00EC29C0

    // 0x0041B129: begin block 1.
    PassBeginBlock begin = MakeBeginBlock(scene);  // [ebp-0x2C]
    VCall(g_pDeviceWrapper, 0x60, 8u, &begin, scene->field8B8); // +0x8B8
    context->field0B4 = 1;                          // +0xB4

    // 0x0041B190: the four interface slots.
    VCall(renderer->iface1113C, 0x64, renderer->field10AFC);
    VCall(renderer->iface11140, 0x64, scene->field8B0);
    VCall(renderer->iface11144, 0x64, renderer->field10C40);
    VCall(renderer->iface11148, 0x64, renderer->field10EC8);
    VCall(renderer->iface1114C, 0x64,
          reinterpret_cast<Object1062C *>(AsPointer(scene->object4470))
              ->field1062C);

    // 0x0041B1FF: camera transform batch. The 0x40-byte matrix at
    // [0xEAF4B0]->+0xEE8+0xB4 is copied to [ebp-0x8C]; the batch is called
    // with ESI = [ebp-0x4C] and EAX = [ebp-0x8C]; its return value is copied
    // back over [ebp-0x8C] and handed to +0x11138.
    u8 matrix[0x40];                               // [ebp-0x8C]
    u8 matrixOut[0x40];                            // [ebp-0x4C]
    memcpy(matrix,
           reinterpret_cast<void *>(AsPointer(main->fieldEE8 + 0xB4)),
           sizeof(matrix));
    void *result = camera_effect_transform_batch(matrixOut, matrix); // 0x00837340
    memcpy(matrix, result, sizeof(matrix));
    VCall(renderer->iface11138, 0x64, matrix);

    // 0x0041B255: 4-float vector {m[0], m[1], m[2], m[0xC]} of the +0xEE8 block.
    f32 vector[4];                                 // [ebp-0xA8]
    const f32 *m = reinterpret_cast<const f32 *>(
        AsPointer(main->fieldEE8));                // +0xEE8
    vector[0] = m[0];
    vector[1] = m[1];
    vector[2] = m[2];
    vector[3] = m[0x30 / 4];
    VCall(renderer->iface11154, 0x6C, vector);
    VCall(renderer->iface11150, 0x74, 0u);

    // 0x0041B2C9: technique executor.
    render_apply_technique_pass(scene, projection->field04,
                                projection->field08, 0, 0, 0xFFFFFFFFu);

    // 0x0041B2ED: the same five interfaces, this time with 0.
    VCall(renderer->iface1113C, 0x64, 0u);
    VCall(renderer->iface11140, 0x64, 0u);
    VCall(renderer->iface11144, 0x64, 0u);
    VCall(renderer->iface11148, 0x64, 0u);
    VCall(renderer->iface1114C, 0x64, 0u);

    // 0x0041B33D: +0x110E8 vtable +0x10, then +0x1C of the returned object.
    GuestPtr inner = VCallRet(renderer->object110E8, 0x10, 0u);
    VCall(inner, 0x1C, 0u);

    // 0x0041B357: begin block 2.
    PassBeginBlock begin2 = MakeBeginBlock(scene);
    VCall(g_pDeviceWrapper, 0x60, 8u, &begin2, scene->field8B8);
    context->field0B4 = 1;                          // +0xB4
}
// ---------------------------------------------------------------------------
// 0x004263D0 - begin/apply/end one render pass (the 0x106xx interface set)
// ---------------------------------------------------------------------------
// 0x004263D0 - early-out when [renderer+0x10628] is null. Then: +0x106FC
// (+0x6C) with the address [0xEAF4B8]+0x4C4; three 4-float vectors
// {+0x488,+0x48C,+0x490,1} / {+0x498,+0x49C,+0x4A0,1} / {+0x4A8,+0x4AC,
// +0x4B0,1} of the effect source handed to +0x106F0/+0x106F4/+0x106F8
// (+0x6C); +0x10700 (+0x64) with [+0xEAF4B8]+0x4D8; a vector
// {[main+0xEE8][0..2], 0} to +0x10708 (+0x6C); the 0x40-byte block at
// [main+0xEE8]+0x34 to +0x10668 (+0x64); the begin block on the device
// wrapper; three +0x64 calls on +0x106CC/+0x106D0/+0x106DC with the +0x10C
// member of +0x10628/+0x1062C/+0x10634; the technique executor; +0x106CC
// again with 0; and the +0x1071C interface pair (+0x10 then +0x1C).
// Original ABI: renderer at [esp+4] (EBX), ret 4.
// @lift 004263D0
// @this ebx the renderer object (first stack argument)
// @class Renderer11100
// @branches 1
// @indirect 14
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void ApplyScenePass(Renderer11100 *renderer)
{
    if (renderer->field10628 == 0)                  // +0x10628
        return;

    EffectSource110 *effect = reinterpret_cast<EffectSource110 *>(
        AsPointer(g_pEffectSource));               // 0x00EAF4B8
    RenderMain110 *main = reinterpret_cast<RenderMain110 *>(
        AsPointer(g_pRenderer));                   // 0x00EAF4B0
    SceneRoot110 *scene = reinterpret_cast<SceneRoot110 *>(
        AsPointer(g_pSceneRoot));                  // 0x00EAD0B0
    RenderContext110 *context = reinterpret_cast<RenderContext110 *>(
        AsPointer(g_pRenderContext));              // 0x00EAF49C

    // 0x004263F6: first interface, pointed at the +0x4C4 block.
    VCall(renderer->iface106FC, 0x6C, &effect->field4C4);

    // 0x00426417: three vectors of the effect source, one per interface.
    f32 vector0[4] = {effect->vec488, effect->vec48C, effect->vec490, 1.0f};
    VCall(renderer->iface106F0, 0x6C, vector0);
    f32 vector1[4] = {effect->vec498, effect->vec49C, effect->vec4A0, 1.0f};
    VCall(renderer->iface106F4, 0x6C, vector1);
    f32 vector2[4] = {effect->vec4A8, effect->vec4AC, effect->vec4B0, 1.0f};
    VCall(renderer->iface106F8, 0x6C, vector2);

    // 0x004264E2: one float argument.
    VCall(renderer->iface10700, 0x64, effect->field4D8);

    // 0x004264FA: {[main+0xEE8][0..2], 0}.
    f32 vector3[4];                                // [ebp-0x74]
    const f32 *m = reinterpret_cast<const f32 *>(
        AsPointer(main->fieldEE8));                // +0xEE8
    vector3[0] = m[0];
    vector3[1] = m[1];
    vector3[2] = m[2];
    vector3[3] = 0.0f;
    VCall(renderer->iface10708, 0x6C, vector3);

    // 0x00426534: the 0x40-byte block at [main+0xEE8]+0x34.
    u8 matrix[0x40];                               // [ebp-0x4C]
    memcpy(matrix,
           reinterpret_cast<void *>(AsPointer(main->fieldEE8 + 0x34)),
           sizeof(matrix));
    VCall(renderer->iface10668, 0x64, matrix);

    // 0x00426559: begin block.
    PassBeginBlock begin = MakeBeginBlock(scene);  // [ebp-0xB4]
    VCall(g_pDeviceWrapper, 0x60, 8u, &begin, scene->field8B8);
    context->field0B4 = 1;                          // +0xB4

    // 0x004265C5: three interfaces with the +0x10C member of three objects.
    VCall(renderer->iface106CC, 0x64,
          reinterpret_cast<Object10C *>(AsPointer(renderer->field10628))
              ->field10C);
    VCall(renderer->iface106D0, 0x64,
          reinterpret_cast<Object10C *>(AsPointer(renderer->object1062C))
              ->field10C);
    VCall(renderer->iface106DC, 0x64,
          reinterpret_cast<Object10C *>(AsPointer(renderer->object10634))
              ->field10C);

    // 0x00426616: technique executor.
    ProjectionSource110 *projection = reinterpret_cast<ProjectionSource110 *>(
        AsPointer(g_projectionSource));            // 0x00EC29C0
    render_apply_technique_pass(scene, projection->field04,
                                projection->field08, 0, 0, 0xFFFFFFFFu);

    // 0x00426634: close the pass.
    VCall(renderer->iface106CC, 0x64, 0u);
    GuestPtr inner = VCallRet(renderer->object1071C, 0x10, 0u); // +0x1071C
    VCall(inner, 0x1C, 0u);
}
}
