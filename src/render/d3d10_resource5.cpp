// ---------------------------------------------------------------------------
// d3d10_resource5.cpp - d3d10-resource group (continuation pass
// cont-backend5-res): ring vertex generation and render-target rebuild.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_resource5.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x00413010 - generate the ring vertex buffer
// ---------------------------------------------------------------------------
// 0x00413010 - build a 13-vertex ring (0x138 bytes, 0x18-byte stride) and
// upload it: the first vertex is zero in its four named dwords; the other
// twelve are {A(t), B(t), source height, 1.0} with t = i*30 degrees in radians
// and the ring radius = helper(half base angle) * height. Then create the
// vertex buffer (bind flags 1) through the device wrapper vtable +0x11C when
// the output slot is empty, or update it through +0x88.
// Original ABI: source at [esp+4] (EBX), output at [esp+8] (ret 8).
// Note: the descriptor's usage/cpuAccess/misc and the initial data's
// pitch/slicePitch are never written by the original.
// @lift 00413010
// @this ebx the source object (first stack argument)
// @class RingSource
// @branches 3
// @indirect 2
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void GenerateRingVertices(RingSource *source, RingOutput *out)
{
    if (out == nullptr)
        return;
    RingVertex18 vertices[13];                  // [esp+0x40], 0x138 bytes
    vertices[0].x = 0.0f;                        // +0x00
    vertices[0].y = 0.0f;                        // +0x04
    vertices[0].z = 0.0f;                        // +0x08
    vertices[0].w = 0.0f;                        // +0x0C
    // Radius: helper applied to the half base angle in radians (0.5 at
    // 0xA177D8, pi/180 at 0xA17908) times the ring height.
    f32 radius = AngleHelper008F1BF4(
                     source->angle68 * static_cast<f32>(g_doubleHalf) *
                     static_cast<f32>(g_doubleDegToRad)) *
                 source->height50;
    for (u32 i = 0; i < 12; ++i) {
        // 30 degrees per ring step (0xA17748 = 30.0).
        f32 t = static_cast<f32>(i) * static_cast<f32>(g_doubleRingStep) *
                static_cast<f32>(g_doubleDegToRad);
        f32 a = AngleHelper008F1BFA(t) * radius;
        f32 b = AngleHelper008F1C00(t) * radius;
        RingVertex18 *v = &vertices[1 + i];      // [esp+0x58 + i*0x18]
        v->x = a;                               // +0x00
        v->y = b;                               // +0x04
        v->z = source->height50;                 // +0x08
        v->w = 1.0f;                             // +0x0C
    }
    void *device = AsPointer(g_pDeviceWrapper);  // 0x00EABAA8
    void **deviceVtable = *reinterpret_cast<void ***>(device);
    if (out->buffer == 0) {                      // +0x00
        BufferDesc desc;
        desc.byteWidth = 0x138;                  // +0x00
        desc.bindFlags = 1;                     // +0x08 vertex buffer
        SubresourceData data;
        data.sysMem = vertices;                  // +0x00
        data.pitch = 0;                         // +0x04
        data.slicePitch = 0;                    // +0x08
        typedef s32 (*CreateBufferFn)(void *, const BufferDesc *,
                                      const SubresourceData *, GuestPtr *);
        reinterpret_cast<CreateBufferFn>(deviceVtable[0x11C / 4])(
            device, &desc, &data, &out->buffer);
    } else {
        typedef void (*UpdateSubresourceFn)(void *, GuestPtr, u32, u32,
                                            const void *, u32, u32);
        reinterpret_cast<UpdateSubresourceFn>(deviceVtable[0x88 / 4])(
            device, out->buffer, 0, 0, vertices, 0, 0);
    }
}
// ---------------------------------------------------------------------------
// 0x00412AB0 - rebuild the draw-context render-target vectors
// ---------------------------------------------------------------------------
// 0x00412AB0 - clamp the count to [0, 0xA], store it at +0x4D0 and rebuild the
// three vectors of the 0xEAD0B8 draw context:
//   +0x4D4: released (heap free through 0x943480) and resized (0x7A27E0);
//   +0x4B0: every old slot destroyed through vtable +0x04, the vector
//           released, then resized (0x4141B0) and refilled: per slot a
//           0x400 x 0x400 texture (format 0x2C, bind flags 0x48) through
//           device vtable +0x124 and two views (0x2E/0x2D) through +0x12C/
//           +0x134, then the extent and the created flag;
//   +0x4C0: released and resized (0x414260).
// Every HRESULT is checked signed; a failing slot keeps its old state.
// Original ABI: count at [esp+4] (ret 4).
// Note: the +0x4B0 slots are destroyed twice: once through vtable +0x04
// before the vector is released (elements still owned), and once through
// vtable +0x00 after the swap (the released range).
// @lift 00412AB0
// @branches 17
// @indirect 9
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void RebuildRenderTargets(u32 requested)
{
    DrawContext4D0 *ctx = reinterpret_cast<DrawContext4D0 *>(
        AsPointer(g_pDrawContext));                // 0x00EAD0B8

    // Clamp to [0, 0xA] (the original sign-tests the count).
    u32 count = requested;
    if (static_cast<s32>(count) > 0xA)
        count = 0xA;
    else if (static_cast<s32>(count) < 0)
        count = 0;
    ctx->count4D0 = count;                          // +0x4D0

    // Release and resize the +0x4D4 vector.
    u8 *oldExtra = ctx->extra4D4;                    // +0x4D4
    ctx->extra4D4 = nullptr;
    ctx->extra4D8 = nullptr;
    ctx->extra4DC = nullptr;
    if (oldExtra != nullptr) {
        --g_heapAllocCount;                         // 0x00EAF02C
        g_freeHeap(oldExtra);                       // 0x00943480
    }
    ResizeSlotVector(reinterpret_cast<RenderSlot144 **>(&ctx->extra4D4),
                     ctx->count4D0);                // 0x007A27E0

    // Destroy every slot still owned by +0x4B0 through its vtable +0x04.
    for (RenderSlot144 *slot = ctx->targets4B0; slot != ctx->targets4B4;
         ++slot) {
        void **vtable = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *)>(vtable[0x04 / 4])(slot);
    }
    // Swap the +0x4B0 vector with an empty one and release the old range:
    // each element destroyed through vtable +0x00, then the buffer freed.
    u8 *oldBegin = reinterpret_cast<u8 *>(ctx->targets4B0);
    u8 *oldEnd = reinterpret_cast<u8 *>(ctx->targets4B4);
    ctx->targets4B0 = nullptr;
    ctx->targets4B4 = nullptr;
    ctx->targets4B8 = nullptr;
    if (oldBegin != nullptr) {
        for (u8 *p = oldBegin; p != oldEnd; p += 0x144) {
            void **vtable = *reinterpret_cast<void ***>(p);
            reinterpret_cast<void (*)(void *, u32)>(vtable[0x00 / 4])(p, 0);
        }
        --g_heapAllocCount;
        g_freeHeap(oldBegin);
    }
    Vector144Resize(&ctx->targets4B0, ctx->count4D0,
                    AsGuestPtr(ctx));               // 0x004141B0

    // Refill: one texture and two views per slot.
    for (RenderSlot144 *slot = ctx->targets4B0; slot != ctx->targets4B4;
         ++slot) {
        if (g_pDeviceWrapper == 0)                  // 0x00EABAA8
            continue;
        void *wrapper = AsPointer(g_pDeviceWrapper);
        void *iface = *reinterpret_cast<void **>(wrapper);   // +0x00
        void **vtable = *reinterpret_cast<void ***>(iface);
        Texture2DDesc desc = {0x400, 0x400, 1, 1, 0x2C, 1, 0, 0, 0x48, 0, 0};
        typedef s32 (*CreateTexture2DFn)(void *, void *,
                                         const Texture2DDesc *, const void *,
                                         GuestPtr *);
        s32 hr = reinterpret_cast<CreateTexture2DFn>(vtable[0x124 / 4])(
            iface, wrapper, &desc, nullptr, &slot->texture138); // +0x138
        if (hr < 0)
            continue;
        ShaderResourceViewDesc view1 = {0x2E, 4, 0, 1};
        typedef s32 (*CreateViewFn)(void *, void *, GuestPtr,
                                    const ShaderResourceViewDesc *, GuestPtr *);
        hr = reinterpret_cast<CreateViewFn>(vtable[0x12C / 4])(
            iface, wrapper, slot->texture138, &view1, &slot->view10C); // +0x10C
        if (hr < 0)
            continue;
        // The second view's mipLevels is never written by the original.
        ShaderResourceViewDesc view2;
        view2.format = 0x2D;                     // +0x00
        view2.viewDimension = 3;                 // +0x04
        view2.mostDetailedMip = 0;               // +0x08
        hr = reinterpret_cast<CreateViewFn>(vtable[0x134 / 4])(
            iface, wrapper, slot->texture138, &view2, &slot->view114); // +0x114
        if (hr < 0)
            continue;
        slot->width13C = 0x400;                     // +0x13C
        slot->height140 = 0x400;                    // +0x140
        slot->created135 = 1;                      // +0x135
    }

    // Release the +0x4C0 camera vector and resize it.
    u8 *oldCamera = ctx->camera4C0;                  // +0x4C0
    ctx->camera4C0 = nullptr;
    ctx->camera4C4 = nullptr;
    ctx->camera4C8 = nullptr;
    if (oldCamera != nullptr) {
        --g_heapAllocCount;
        g_freeHeap(oldCamera);
    }
    Vector1A8Resize(&ctx->camera4C0, ctx->count4D0,
                    AsGuestPtr(ctx));               // 0x00414260
}
}
