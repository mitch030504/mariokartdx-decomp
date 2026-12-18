// ---------------------------------------------------------------------------
// resource8.cpp - the renderer resource setup 0x004236F0 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/resource8.h"
namespace d3d10_res {
// One 0x144-byte slot init as the original repeats it: reset the slot object
// (vtable +4), create the texture into the slot's +0x138 field (device vtable
// +0x124), the two views (device +0x12C / +0x130), then record the extent and
// the created flag. `slotField` is the address of the +0x138 field; the slot
// base is slotField-0x138 and the views go to +0x10C / +0x110.
static void InitSlot144(GuestPtr device, GuestPtr slotField, u32 width,
                        u32 height, u32 format, u32 extentW, u32 extentH)
{
    Slot144 *slot = reinterpret_cast<Slot144 *>(
        reinterpret_cast<u8 *>(AsPointer(slotField)) - 0x138);
    VCall(slot->object, 0x04);                    // +0x00 vtable +4
    Texture2DDesc6 desc = {width, height, 1, 1, format, 1, 0, 0, 0x28, 0, 0};
    if (static_cast<s32>(VCallRet(device, 0x124, &desc, 0u, slotField)) < 0)
        return;
    ViewDesc6 view1 = {format, 4, 0, 1};
    if (static_cast<s32>(VCallRet(device, 0x12C, *reinterpret_cast<u32 *>(
            AsPointer(slotField)), &view1,
            slotField - 0x2C)) < 0)               // +0x10C
        return;
    ViewDesc6 view2;                            // +0x0C left unwritten
    view2.format00 = format;                    // +0x00
    view2.dimension04 = 4;                      // +0x04
    view2.mostDetailedMip08 = 0;                 // +0x08
    if (static_cast<s32>(VCallRet(device, 0x130, *reinterpret_cast<u32 *>(
            AsPointer(slotField)), &view2,
            slotField - 0x28)) < 0)               // +0x110
        return;
    *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(slotField)) + 4) = extentW; // +0x13C
    *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(AsPointer(slotField)) + 8) = extentH; // +0x140
    slot->created135 = 1;                         // +0x135
}
// ---------------------------------------------------------------------------
// 0x004236F0 - create the renderer's texture slots
// ---------------------------------------------------------------------------
// 0x004236F0 - thiscall (this ECX -> EDI), two stack arguments, ret 8. Stores
// the arguments at +0x557C / +0x5580 and their truncating quarter at
// +0x5034 / +0x5038. Then, when the device [0xEABAA8] exists:
//   * vtable +4 of the +0x74 object, then a texture block based at +0x180
//     (texture +0x1AC, views +0x180/+0x184, extent +0x1B0/+0x1B4, created
//     byte +0x1A9);
//   * the same for the slot whose +0x138 field is +0x2F0 (views +0x2C4 /
//     +0x2C8, extent +0x2F4 / +0x2F8, created +0x2ED) with the quarter sizes;
//   * +0x5040 = +0x5038 and +0x503C = +0x5034;
//   * three loops of the same slot init: five slots from +0x2FC, two from
//     +0x3458 (format 0x36) and twelve from +0x3968;
//   * a last block (views +0x49A4/+0x49A8, texture +0x49D0, extent
//     +0x49D4/+0x49D8, created +0x49CD) with the quarter sizes.
// Every device call checks its HRESULT signed and leaves the rest of the
// block untouched on failure. No this register is annotated (EDI moves
// through the slot arrays).
// @lift 004236F0
// @branches 36
// @indirect 32
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void CreateEffectResources(Renderer236F0 *owner, u32 width, u32 height)
{
    // 0x0042370A: the division is `cdq; and edx,3; add; sar 2`, i.e. a
    // truncating division by four.
    owner->f5034 = static_cast<u32>(static_cast<s32>(width) / 4);  // +0x5034
    owner->f5038 = static_cast<u32>(static_cast<s32>(height) / 4); // +0x5038
    owner->f557C = width;                          // +0x557C
    owner->f5580 = height;                         // +0x5580

    GuestPtr base = AsGuestPtr(owner);
    GuestPtr device = g_pDeviceWrapper;           // 0x00EABAA8

    // 0x00423754: reset the +0x74 object and create the +0x180 block.
    if (device != 0) {
        VCall(base + 0x74, 0x04);                  // +0x74 vtable +4
        TextureBlock180 *block = reinterpret_cast<TextureBlock180 *>(
            reinterpret_cast<u8 *>(AsPointer(base)) + 0x180);
        Texture2DDesc6 desc = {owner->f5034, owner->f5038, 1, 1, 0x0A, 1,
                               0, 0, 0x28, 0, 0};
        if (static_cast<s32>(VCallRet(device, 0x124, &desc, 0u,
                                      &block->texture2C)) >= 0) { // +0x1AC
            ViewDesc6 view1 = {0x0A, 4, 0, 1};
            if (static_cast<s32>(VCallRet(device, 0x12C, block->texture2C,
                                          &view1, &block->view00)) >= 0) { // +0x180
                ViewDesc6 view2;                // +0x0C left unwritten
                view2.format00 = 0x0A;          // +0x00
                view2.dimension04 = 4;          // +0x04
                view2.mostDetailedMip08 = 0;    // +0x08
                if (static_cast<s32>(VCallRet(device, 0x130,
                                              block->texture2C, &view2,
                                              &block->view04)) >= 0) { // +0x184
                    block->width30 = owner->f5034;  // +0x1B0
                    block->height34 = owner->f5038; // +0x1B4
                    block->created29 = 1;           // +0x1A9
                }
            }
        }
    }

    // 0x00423895: the slot whose +0x138 field is at +0x2F0.
    if (device != 0)
        InitSlot144(device, base + 0x2F0, owner->f5034, owner->f5038, 0x0A, owner->f5034, owner->f5038);

    // 0x004239FC: cache the extents, then the five-slot loop from +0x2FC.
    owner->f5040 = owner->f5038;                   // +0x5040
    owner->f503C = owner->f5034;                   // +0x503C
    u32 slotField = base + 0x434;                  // slot +0x138 of +0x2FC
    for (u32 n = 5; n != 0; --n, slotField += 0x144) {
        if (device != 0)
            InitSlot144(device, slotField, owner->f5034, owner->f5038, 0x0A, 1u, 1u);
    }
    // 0x00423B8C: two slots from +0x3458 (format 0x36).
    slotField = base + 0x3590;
    for (u32 n = 2; n != 0; --n, slotField += 0x144) {
        if (device != 0)
            InitSlot144(device, slotField, 1u, 1u, 0x36, 1u, 1u);
    }
    // 0x00423F69: twelve slots from +0x3968.
    slotField = base + 0x3AA0;
    for (u32 n = 12; n != 0; --n, slotField += 0x144) {
        if (device != 0)
            InitSlot144(device, slotField, owner->f5034, owner->f5038, 0x0A, 1u, 1u);
    }

    // 0x004240EA: the last block at +0x49A4.
    if (device != 0) {
        TextureBlock49A4 *block = reinterpret_cast<TextureBlock49A4 *>(
            reinterpret_cast<u8 *>(AsPointer(base)) + 0x49A4);
        VCall(block->texture2C, 0x04);             // object at +0x4898
        Texture2DDesc6 desc = {owner->f5034, owner->f5038, 1, 1, 0x0A, 1,
                               0, 0, 0x28, 0, 0};
        if (static_cast<s32>(VCallRet(device, 0x124, &desc, 0u,
                                      &block->texture2C)) >= 0) { // +0x49D0
            ViewDesc6 view1 = {0x0A, 4, 0, 1};
            if (static_cast<s32>(VCallRet(device, 0x12C, block->texture2C,
                                          &view1, &block->view00)) >= 0) { // +0x49A4
                ViewDesc6 view2;                // +0x0C left unwritten
                view2.format00 = 0x0A;          // +0x00
                view2.dimension04 = 4;          // +0x04
                view2.mostDetailedMip08 = 0;    // +0x08
                if (static_cast<s32>(VCallRet(device, 0x130,
                                              block->texture2C, &view2,
                                              &block->view04)) >= 0) { // +0x49A8
                    block->width30 = owner->f5034;  // +0x49D4
                    block->height34 = owner->f5038; // +0x49D8
                    block->created29 = 1;           // +0x49CD
                }
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 0x00408810 - create the renderer's texture resources
// ---------------------------------------------------------------------------
// 0x00408810 - thiscall (this ECX -> ESI), no stack arguments, ret 0.
// Resets the four sub-objects at +0x3D8/+0x51C/+0x660/+0x8E8 (vtable +4),
// then creates nine 0x144-byte texture slots from the projection source
// [0xEC29C8]: +0x51C, +0x660, +0x8E8, +0xB70, +0x7A4, +0xCB4, +0xDF8,
// +0xF3C, +0x1080 (device [0xEABAA8] present). Each block resets the slot
// object (vtable +4), creates the texture at slot+0x138 (device +0x124),
// the two views at +0x10C/+0x110 (+0x12C/+0x130), then stores +0x13C/+0x140
// and the created byte +0x135. The texture size is [0xEC29C8]+0x28/+0x2C
// halved for the first seven slots and quartered for the last two; the
// format is 0xA for the first two, 0x2C for +0x7A4 and 0x1C for the rest
// (read off each block's descriptor).
// Finally 0x41D7D0 is called with [owner+0x4468] and the two source
// dimensions, and vtable slot 0 of [owner+0x4494] is called with them.
// @lift 00408810
// @this esi the renderer object (arrives in ECX)
// @class Renderer4088
// @branches 40
// @indirect 51
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void CreateRendererResources(Renderer4088 *owner)
{
    VCall(owner->object3D8, 0x04);                 // +0x3D8 vtable +4
    VCall(owner->object51C, 0x04);                 // +0x51C vtable +4
    VCall(owner->object660, 0x04);                 // +0x660 vtable +4
    VCall(owner->object8E8, 0x04);                 // +0x8E8 vtable +4

    ProjectionSource6 *projection = reinterpret_cast<ProjectionSource6 *>(
        AsPointer(g_projectionEC29C8));           // 0x00EC29C8
    u32 width = projection->field28;               // +0x28
    u32 height = projection->field2C;              // +0x2C
    u32 halfW = static_cast<u32>(static_cast<s32>(width) / 2);   // sar 1
    u32 halfH = static_cast<u32>(static_cast<s32>(height) / 2);
    u32 quarterW = static_cast<u32>(static_cast<s32>(width) / 4); // sar 2
    u32 quarterH = static_cast<u32>(static_cast<s32>(height) / 4);

    GuestPtr base = AsGuestPtr(owner);
    GuestPtr device = g_pDeviceWrapper;           // 0x00EABAA8
    if (device != 0) {
        InitSlot144(device, base + 0x51C, halfW, halfH, 0x0A, halfW, halfH);
        InitSlot144(device, base + 0x660, halfW, halfH, 0x0A, halfW, halfH);
        InitSlot144(device, base + 0x8E8, halfW, halfH, 0x1C, halfW, halfH);
        InitSlot144(device, base + 0xB70, halfW, halfH, 0x1C, halfW, halfH);
        InitSlot144(device, base + 0x7A4, halfW, halfH, 0x2C, halfW, halfH);
        InitSlot144(device, base + 0xCB4, halfW, halfH, 0x1C, halfW, halfH);
        InitSlot144(device, base + 0xDF8, halfW, halfH, 0x1C, halfW, halfH);
        InitSlot144(device, base + 0xF3C, quarterW, quarterH, 0x1C,
                    quarterW, quarterH);
        InitSlot144(device, base + 0x1080, quarterW, quarterH, 0x1C,
                    quarterW, quarterH);
    }

    // 0x40965A: the +0x4468 slot creator and the +0x4494 interface.
    d3d10_resource_effect_registry_0041D7D0(owner->object4468, width,
                                            height); // 0x0041D7D0
    VCall(owner->object4494, 0x00, width, height); // +0x4494 vtable +0
}
}
