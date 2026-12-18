// ---------------------------------------------------------------------------
// projection6.cpp - the projection-record consumer 0x0042AD20 and the pass
// submitter 0x0042CFC0 (continuation pass cont-backend6-res).
// ---------------------------------------------------------------------------
#include <cstring>
#include <new>
#include "mkdx/render/projection6.h"
namespace d3d10_res {
// Minimal clTexture: only the vtable and the ctor are needed here.
struct clTexture
{
    void **vtable;                           // +0x00
    u8 pad004[0x140];                        // +0x04..0x143
    clTexture();                             // 0x00836AD0
};
struct Texture2DDesc {
    u32 width00;                             // +0x00
    u32 height04;                            // +0x04
    u32 mipLevels08;                         // +0x08
    u32 arraySize0C;                         // +0x0C
    u32 format10;                            // +0x10
    u32 sampleCount14;                       // +0x14
    u32 sampleQuality18;                     // +0x18
    u32 usage1C;                             // +0x1C
    u32 bindFlags20;                         // +0x20
    u32 cpuAccess24;                         // +0x24
    u32 misc28;                              // +0x28
};
struct ViewDesc {
    u32 format00;                            // +0x00
    u32 dimension04;                         // +0x04
    u32 mostDetailedMip08;                   // +0x08
    u32 mipLevels0C;                         // +0x0C
};
// One texture-slot init block, inlined five times in the original: reset the
// texture object (vtable +4), create the 2D texture (+0x124), the two views
// (+0x12C / +0x130) and record extent and created flag. Every HRESULT is
// checked signed; the first failure leaves the rest untouched.
static void InitTextureSlot(u32 texture, u32 width, u32 height)
{
    clTextureSlot *slot = reinterpret_cast<clTextureSlot *>(
        AsPointer(texture));
    VCall(texture, 0x04);
    Texture2DDesc desc = {width, height, 1, 1, 0x1C, 1, 0, 0, 0x28, 0, 0};
    if (static_cast<s32>(VCallRet(g_pDeviceWrapper, 0x124, &desc, 0u,
                                  &slot->texture138)) < 0)            // +0x138
        return;
    ViewDesc view1 = {0x1C, 4, 0, 1};
    if (static_cast<s32>(VCallRet(g_pDeviceWrapper, 0x12C, slot->texture138,
                                  &view1, &slot->view10C)) < 0) // +0x10C
        return;
    ViewDesc view2;                            // +0x0C never written by the original
    view2.format00 = 0x1C;                      // +0x00
    view2.dimension04 = 4;                     // +0x04
    view2.mostDetailedMip08 = 0;                // +0x08
    if (static_cast<s32>(VCallRet(g_pDeviceWrapper, 0x130, slot->texture138,
                                  &view2, &slot->view110)) < 0) // +0x110
        return;
    slot->width13C = width;                        // +0x13C
    slot->height140 = height;                      // +0x140
    slot->created135 = 1;                          // +0x135
}
// ---------------------------------------------------------------------------
// 0x0042AD20 - prepare the projection textures of the owner
// ---------------------------------------------------------------------------
// 0x0042AD20 - when the owner's +0x24 texture is already there, return at
// once (after the first three steps). The body:
//   * owner+0x18 = argC;
//   * call vtable +0x64 of [[owner+0x3C]+0x10620] with
//     (argC ? [argC+0x10C] : [[0xEAD0B0]+0x1414]);
//   * 0x4216D0(float arg10, float arg14), then 0x42AC40(owner, arg10,
//     arg14) - the 0x48-byte projection record builder;
//   * allocate the five 0x144-byte clTexture slots (+0x24..+0x34) through
//     0x830CA0 + the 0x836AD0 ctor, then (device present) init each:
//     0x400-style 2D texture via device vtable +0x124 with
//     {arg10, arg14, 1, 1, 0x1C, 1, 0, 0, 0x28, 0, 0}, two views (+0x12C /
//     +0x130) with {0x1C,4,0,1} / {0x1C,4,0}, and +0x13C/+0x140/+0x135.
// Original ABI: four stack arguments (owner, argC, arg10, arg14), ret 0x10.
// Note: the five init blocks are identical in the original; they are factored
// into InitTextureSlot here. All vtable calls go through the wrapper at
// [0xEABAA8] with the object itself as first argument.
// @lift 0042AD20
// @this ebx the owner (first stack argument)
// @class ProjectionRecordOwner
// @branches 27
// @indirect 21
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void PrepareProjectionTextures(ProjectionRecordOwner *owner, u32 argC,
                               u32 arg10, u32 arg14)
{
    owner->target18 = argC;                        // +0x18
    GuestPtr chain = reinterpret_cast<Object10620 *>(
        AsPointer(owner->source3C))->field10620;   // +0x3C
    GuestPtr target;
    if (argC != 0)
        target = reinterpret_cast<PassObject10C *>(
            AsPointer(argC))->field10C;            // +0x10C
    else
        target = reinterpret_cast<SceneRoot1414 *>(
            AsPointer(g_pSceneRoot))->field1414;    // 0x00EAD0B0, +0x1414
    VCall(chain, 0x64, target);

    d3d10_resource_helper_004216D0(static_cast<f32>(arg10),
                                   static_cast<f32>(arg14)); // 0x004216D0
    BuildProjectionRecord(reinterpret_cast<FloatRecordOwner *>(owner),
                          static_cast<s32>(arg10),
                          static_cast<s32>(arg14)); // 0x0042AC40

    if (owner->texture24 != 0)                      // +0x24
        return;
    TextureSlotOwner *slots = reinterpret_cast<TextureSlotOwner *>(owner);

    clTexture *texture = static_cast<clTexture *>(OperatorNew(0x144)); // 0x00830CA0
    slots->texture24 = texture != nullptr
        ? AsGuestPtr(new (texture) clTexture()) : 0; // 0x00836AD0
    if (g_pDeviceWrapper != 0)
        InitTextureSlot(slots->texture24, arg10, arg14);

    texture = static_cast<clTexture *>(OperatorNew(0x144)); // 0x00830CA0
    slots->texture28 = texture != nullptr
        ? AsGuestPtr(new (texture) clTexture()) : 0; // 0x00836AD0
    texture = static_cast<clTexture *>(OperatorNew(0x144)); // 0x00830CA0
    slots->texture2C = texture != nullptr
        ? AsGuestPtr(new (texture) clTexture()) : 0; // 0x00836AD0
    texture = static_cast<clTexture *>(OperatorNew(0x144)); // 0x00830CA0
    slots->texture30 = texture != nullptr
        ? AsGuestPtr(new (texture) clTexture()) : 0; // 0x00836AD0
    texture = static_cast<clTexture *>(OperatorNew(0x144)); // 0x00830CA0
    slots->texture34 = texture != nullptr
        ? AsGuestPtr(new (texture) clTexture()) : 0; // 0x00836AD0

    if (g_pDeviceWrapper != 0) {
        InitTextureSlot(slots->texture28, arg10, arg14);
        InitTextureSlot(slots->texture2C, arg10, arg14);
        InitTextureSlot(slots->texture30, arg10, arg14);
        InitTextureSlot(slots->texture34, arg10, arg14);
    }
}
// ---------------------------------------------------------------------------
// 0x0042CFC0 - submit one pass record
// ---------------------------------------------------------------------------
// 0x0042CFC0 - thiscall (ECX = 4-float source, saved to the stack) with two
// stack arguments (pass list, index), ret 8. The index selects a 0x60-byte
// record at [list+0x2C + index*0x60] after the signed range checks
// ([index] must be >= 0 and < 0x28):
//   span = record+0x1C - record+0x20; if negative add record+0x04; ++span;
//   count = min(span, record+0x04); then count must be >= 4 and record+0x00
//   and record+0x18 must be non-null, and the device [0xEABAA8] and the
//   context [0xEAF49C] must exist.
// Then: 0x847640(record) (ECX = record, no stack argument pushed here even
// thought the symbol map records one); cache and re-apply device state:
//   context+0x10 -> device vtable +0x74, then context+0x9C = it;
//   context+0x28 -> device vtable +0x68 with the byte at context+0x44,
//   then context+0xA0 = it;
//   context+0xA4 = context+0x8C;
//   device vtable +0x64 with the 4-float block built by the x87 sequence
//   (four fst stores of the fldz value 0.0) and context+0x8C;
//   device vtable +0x64 with passList+0x0C and passList+0x10;
//   vtable +0x6C with {0x992264, 0x98BE38, 0xA17D8C, st0} and then with
//   the 4 floats of the this object;
//   passList+0x18 vtable +0x6C with the 4 floats of the this object;
//   device vtable +0x2C with passList+0x08;
//   device vtable +0x30 with (0, 1, record, &outA, &outB), then +0x34 with
//   (record+0x18, 0x39, 0), then +0x48 with 0xB;
//   passList+0x04 vtable +0x10 with 1, then +0x1C on the result with 0;
//   device vtable +0x20 with (count, 0, 0).
// Note: the x87 block's outgoing layout is recorded above as the lift shows
// it; the exact argument list of that one +0x64 call is not established.
// @lift 0042CFC0
// @this ebx the pass list (first stack argument)
// @class EffectPassList
// @branches 14
// @indirect 14
// @extra 0x2C 0x48 0x4C   (record table reached through an index register)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void SubmitEffectPass(PassMatrixSource *source, EffectPassList *passes,
                      s32 index)
{
    if (index < 0)                                 // js
        return;
    if (static_cast<u32>(index) >= 0x28)            // jae
        return;
    EffectPassRecord *record = reinterpret_cast<EffectPassRecord *>(
        reinterpret_cast<u8 *>(AsPointer(AsGuestPtr(passes))) + 0x2C
        + static_cast<u32>(index) * 0x60);
    s32 span = static_cast<s32>(record->field1C - record->field20); // +0x1C, +0x20
    if (span < 0)
        span += static_cast<s32>(record->field04);  // +0x04
    ++span;
    u32 count = static_cast<u32>(span);
    if (count > record->field04)                   // +0x04
        count = record->field04;
    if (static_cast<s32>(count) < 4)                // jl
        return;
    if (record->field00 == 0)                       // +0x00
        return;
    if (record->field18 == 0)                       // +0x18
        return;
    if (g_pDeviceWrapper == 0)                     // 0x00EABAA8
        return;
    if (g_pRenderContext == 0)                     // 0x00EAF49C
        return;

    render_apply_cached_state(AsGuestPtr(record)); // 0x00847640

    // 0x0042D05B: cache and re-apply the device state.
    GuestPtr context = g_pRenderContext;           // 0x00EAF49C
    u32 state = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0x10); // +0x10
    if (g_pDeviceWrapper != 0)
        VCall(g_pDeviceWrapper, 0x74, state);
    *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0x9C) = state;     // +0x9C
    u32 state2 = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0x28); // +0x28
    u32 flag = *reinterpret_cast<u8 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0x44);    // +0x44
    if (g_pDeviceWrapper != 0)
        VCall(g_pDeviceWrapper, 0x68, state2, flag);
    *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0xA0) = state2;    // +0xA0
    *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0xA4) =
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(context)) + 0x8C);         // +0xA4, +0x8C
    f32 block[4] = {0.0f, 0.0f, 0.0f, 0.0f};       // four fst stores of fldz
    if (g_pDeviceWrapper != 0)
        VCall(g_pDeviceWrapper, 0x64, block);
    if (g_pDeviceWrapper != 0) {
        VCall(g_pDeviceWrapper, 0x64, passes->interface0C); // +0x0C
        VCall(g_pDeviceWrapper, 0x64, passes->interface10); // +0x10
    }

    // 0x0042D12A: one vector of image constants (fourth = the x87 stack
    // value, which is the zero left by the fldz above) and one vector of the
    // this object's four floats.
    f32 constants[4] = {g_float992264, g_float98BE38, g_floatA17D8C, 0.0f};
    VCall(passes->interface14, 0x6C, constants);   // +0x14
    f32 own[4] = {source->m00, source->m01, source->m02, source->m03};
    VCall(passes->interface18, 0x6C, own);         // +0x18

    // 0x0042D18B: the draw.
    GuestPtr renderer = g_pRenderer;                // 0x00EAF4B0
    VCall(renderer, 0x2C, passes->interface08);     // +0x08
    u32 outA = 0;                                  // [ebp-0x1C]
    u32 outB = 0;                                  // [ebp-0x14]
    VCall(g_pDeviceWrapper, 0x30, 0u, 1u, AsGuestPtr(record), &outA,
          &outB);
    VCall(g_pDeviceWrapper, 0x34, record->field18, 0x39u, 0u); // +0x18
    VCall(g_pDeviceWrapper, 0x48, 0xBu);
    GuestPtr object = passes->interface04;         // +0x04
    GuestPtr inner = VCallRet(object, 0x10, 1u);
    if (inner != 0)
        VCall(inner, 0x1C, 0u);
    VCall(g_pDeviceWrapper, 0x20, count, 0u, 0u);
}
}
