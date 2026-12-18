// ---------------------------------------------------------------------------
// effect6.cpp - the effect render setup 0x00421EE0 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/effect6.h"
namespace d3d10_res {
// Begin one pass: 0x20-byte block {object, 0...0} on device vtable +0x60 with
// (8, &block, payload), then set the context flag.
static void BeginPassBlock(RenderContext210 *context, GuestPtr device,
                           u32 object, u32 contextFlag)
{
    PassBeginBlock210 block = {object, 0, 0, 0, 0, 0, 0, 0};
    VCall(device, 0x60, 8u, &block);
    context->field0B4 = contextFlag;             // +0xB4
}
static void BeginPassBlockWithPayload(RenderContext210 *context,
                                      GuestPtr device, u32 object,
                                      u32 payload, u32 contextFlag)
{
    PassBeginBlock210 block = {object, 0, 0, 0, 0, 0, 0, 0};
    VCall(device, 0x60, 8u, &block, payload);
    context->field0B4 = contextFlag;             // +0xB4
}
static void BeginPassBlock2(RenderContext210 *context, GuestPtr device,
                            u32 object, u32 second, u32 contextFlag)
{
    PassBeginBlock210 block = {object, second, 0, 0, 0, 0, 0, 0};
    VCall(device, 0x60, 8u, &block);
    context->field0B4 = contextFlag;             // +0xB4
}
// Signed magic division by 3 (0x55555556) as the original emits it.
static s32 DivideBy3(s32 value)
{
    s32 q = static_cast<s32>((static_cast<int64_t>(value) * 0x55555556) >> 32);
    return q + (q >> 31);
}
// ---------------------------------------------------------------------------
// 0x00421EE0 - render setup over the owner's cached interfaces
// ---------------------------------------------------------------------------
// 0x00421EE0 - thiscall, no stack arguments, no return value. Early-out when
// owner+0x70 or owner+0x184 is null. Then a long sequence of blocks, each
// shaped as: device vtable +0x60 with a 0x20-byte block and one payload,
// context+0xB4 = flag (1, once 2), interface vtable +0x64 calls, technique
// passes (0x40F3E0 with the scene and two owner fields in EDX/EAX and a third
// in EDI), 0x424360/0x424520 float helpers and one 0x422780 call. The loop
// from 0x422023 walks four 0x144-byte slots downward from owner+0x4FF8 and
// divides two slot values by 3; the index at owner+0x5030 is reduced modulo 2
// and used on the two slot arrays at +0x3568/+0x37F0 and +0x3564/+0x37EC,
// while owner+0x55A0 cycles through {2,3} and indexes +0x408/+0x40C.
// Original ABI: object in ECX (moved to ESI), plain ret.
// Note: the lift's ESI is reloaded with the render context at 0x422716, so
// the +0xB4 store there is the context flag, not an owner field (the offset
// is delegated below).
// @lift 00421EE0
// @this esi the owner object (arrives in ECX)
// @class EffectRenderOwner
// @branches 5
// @indirect 44
// @delegated 0xB4   (reached through the render context after ESI is reloaded)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void RenderEffectSetup(EffectRenderOwner *owner)
{
    if (owner->field070 == 0)                     // +0x70
        return;
    if (owner->field184 == 0)                     // +0x184
        return;

    SceneRoot210 *scene = reinterpret_cast<SceneRoot210 *>(
        AsPointer(g_pSceneRoot));                // 0x00EAD0B0
    RenderContext210 *context = reinterpret_cast<RenderContext210 *>(
        AsPointer(g_pRenderContext));            // 0x00EAF49C
    GuestPtr device = g_pDeviceWrapper;          // 0x00EABAA8

    // 0x00421F0D: block with owner+0x184.
    BeginPassBlockWithPayload(context, device, owner->field184, 0u, 1);
    VCall(owner->field5538, 0x64, owner->field070);
    render_apply_technique_pass(scene, owner->field5034, owner->field5038, 0, 0, 0xFFFFFFFFu); // EDI = owner->field018

    // 0x00421F84: block with owner+0x4FFC.
    BeginPassBlock(context, device, owner->field4FFC, 1);
    VCall(owner->field5538, 0x64, owner->field180);
    render_apply_technique_pass(scene, owner->field5028, owner->field502C, 0, 0, 0xFFFFFFFFu); // EDI = owner->field060
    VCall(owner->field5538, 0x64, 0u);

    // 0x00422006: four 0x144-byte slots downward from owner+0x4FF8.
    u32 count = 4;                               // [ebp-0x5C]
    u8 *slot = reinterpret_cast<u8 *>(owner) + 0x4FF8; // [ebp-0x64]
    do {
        u32 blockObject = *reinterpret_cast<u32 *>(slot - 0x140); // owner+0x4EB8
        u32 slotValue = *reinterpret_cast<u32 *>(slot);
        BeginPassBlock(context, device, blockObject, 1);
        VCall(owner->field5538, 0x64, slotValue);
        // 0x0042207C: the two magic multiplies.
        s32 a = DivideBy3(*reinterpret_cast<s32 *>(slot + 0x34));
        s32 b = DivideBy3(*reinterpret_cast<s32 *>(slot + 0x30));
        render_apply_technique_pass(scene, static_cast<u32>(b),
                                    static_cast<u32>(a), 0, 0,
                                    0xFFFFFFFFu); // EDI = owner->field064
        VCall(owner->field5538, 0x64, 0u);
        slot -= 0x144;
        --count;
    } while (static_cast<s32>(count) > 0);

    // 0x004220CE: float argument from the image.
    VCall(owner->field5558, 0x64, g_float9915B4);

    // 0x004220E6.
    BeginPassBlock(context, device, 0u, 1);
    VCall(owner->field5538, 0x64,
          *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(owner)
                                   + owner->field5030 * 0x144 + 0x3564));
    VCall(owner->field553C, 0x64, owner->field4AE8);
    VCall(owner->field5540, 0x64,
          *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(owner)
                                   + owner->field5030 * 0x144 + 0x37EC));
    VCall(owner->field5544, 0x64, owner->field4AE8);

    // 0x00422193: (owner+0x5030 + 1) modulo 2, signed, written back at
    // 0x0042221B.
    s32 index = static_cast<s32>(owner->field5030) + 1;
    index &= 0x80000001;
    if (index < 0) {
        --index;
        index |= 0xFFFFFFFE;
        ++index;
    }
    u32 slotIndex = static_cast<u32>(index);      // [ebp-0x5C]
    u32 valueA = *reinterpret_cast<u32 *>(
        reinterpret_cast<u8 *>(owner) + slotIndex * 0x144 + 0x3568);
    u32 valueB = *reinterpret_cast<u32 *>(
        reinterpret_cast<u8 *>(owner) + slotIndex * 0x144 + 0x37F0);
    BeginPassBlock2(context, device, valueA, valueB, 2);
    render_apply_technique_pass(scene, 1u, 1u, 0, 0, 0xFFFFFFFFu); // EDI = owner->field02C
    owner->field5030 = slotIndex;                // +0x5030

    // 0x00422215: two float arguments.
    VCall(owner->field555C, 0x64, g_floatA17AA0);
    VCall(owner->field5578, 0x64, owner->field558C);

    // 0x0042224B.
    BeginPassBlock(context, device, 0u, 1);
    VCall(owner->field5538, 0x64, owner->field180);
    VCall(owner->field553C, 0x64, owner->field4AE8);
    VCall(owner->field556C, 0x64, owner->field5590);

    // 0x004222CC: block with owner+0x2C8, then 0x422780's technique.
    BeginPassBlock(context, device, owner->field2C8, 1);
    render_apply_technique_pass(scene, owner->field5034, owner->field5038, 0, 0, 0xFFFFFFFFu); // EDI = owner->field030
    BeginPassBlock(context, device, 0u, 1);
    VCall(owner->field5538, 0x64, owner->field2C4);
    BeginPassBlock(context, device, owner->field40C, 1);
    render_apply_technique_pass(scene, owner->field503C, owner->field5040, 0, 0, 0xFFFFFFFFu); // EDI = owner->field050
    BeginPassBlock(context, device, 0u, 1);
    VCall(owner->field5538, 0x64, owner->field408);
    BeginPassBlock(context, device, owner->field550, 1);
    // 0x00422472: 0x424360(&local38, owner+0x5594, 1.0f) and context flag.
    f32 local38 = 0.0f;
    effect_helper_00424360(AsGuestPtr(&local38), owner->field5594, 1.0f);
    context->field0B4 = 1;                       // +0xB4
    VCall(owner->field5560, 0x6C,
          reinterpret_cast<u32 *>(&local38)[0], 0u, 0xDu);

    // 0x004224AD: technique, then the +0x55A0 cycle.
    render_apply_technique_pass(scene, owner->field503C, owner->field5040, 0, 0, 0xFFFFFFFFu); // EDI = owner->field050
    u32 old55A0 = owner->field55A0;              // [ebp-0x5C]
    s32 cycle = static_cast<s32>(owner->field55A0) - 2;
    cycle &= 0x80000001;
    if (cycle < 0) {
        --cycle;
        cycle |= 0xFFFFFFFE;
        ++cycle;
    }
    owner->field55A0 = static_cast<u32>(cycle + 3); // +0x55A0 (0x4224F6)
    // 0x004224E0: 0x424520(&local28, owner+0x5594, owner+0x5598).
    GuestPtr local28[7] = {0, 0, 0, 0, 0, 0, 0};
    effect_helper_00424520(AsGuestPtr(local28), owner->field5594,
                           owner->field5598);
    VCall(owner->field5560, 0x6C,
          reinterpret_cast<u32 *>(local28)[0], 0u, 9u);

    // 0x00422522.
    BeginPassBlock(context, device, 0u, 1);
    VCall(owner->field5538, 0x64, owner->field54C);
    BeginPassBlock(context, device, owner->field694, 1);
    render_apply_technique_pass(scene, owner->field503C, owner->field5040, 0, 0, 0xFFFFFFFFu); // EDI = owner->field044
    VCall(owner->field5538, 0x64, owner->field690);
    VCall(owner->field553C, 0x64,
          *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(owner)
                                   + old55A0 * 0x144 + 0x408));
    u32 slotValue = *reinterpret_cast<u32 *>(
        reinterpret_cast<u8 *>(owner) + owner->field55A0 * 0x144 + 0x40C);
    BeginPassBlock(context, device, slotValue, 1);
    render_apply_technique_pass(scene, owner->field503C, owner->field5040, 0, 0, 0xFFFFFFFFu); // EDI = owner->field040
    effect_helper_00422780();                   // 0x00422780 (ECX = owner)

    // 0x004226BF: close.
    VCall(owner->field5538, 0x64, 0u);
    VCall(owner->field553C, 0x64, 0u);
    VCall(owner->field5540, 0x64, 0u);
    VCall(owner->field5544, 0x64, 0u);
    GuestPtr inner = VCallRet(owner->field008, 0x10, 0u);
    VCall(inner, 0x1C, 0u);

    // 0x00422716: final block on the scene object.
    BeginPassBlockWithPayload(context, device, scene->field449C,
                              scene->field8B8, 1);
}
}
