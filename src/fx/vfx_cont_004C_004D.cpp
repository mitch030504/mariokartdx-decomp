// vfx_cont_004C_004D.cpp - B14-fx continuation, group `vfx`.
// Functions in the 004C/004D range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C1F70 clVfx__free_draw_nodes   [reconstructed]
// Frees every node of the intrusive draw list and unlinks it: the node's
// 0x10-byte allocation header (node-0x10) is charged back to [0xEC2B28],
// then freed through allocator [0xEC2B50] vtable slot 2 with flag 0;
// prev->next and next->prev are rewired and the list count is decremented.
// @lift 004C1F70
// @branches 2
// @indirect 1
void clVfx__free_draw_nodes(VfxDrawList *list)
{
    VfxDrawNode *node = list->begin_08;          // +0x08
    VfxDrawNode *sentinel = &list->sentinel_0C;   // +0x0C
    if (node == sentinel)
        return;

    do {
        VfxDrawNode *prev = node->prev;          // +0x00
        VfxDrawNode *next = node->next;          // +0x04

        uint8_t *block = reinterpret_cast<uint8_t *>(node) - 0x10;
        g_EC2B28 -= *reinterpret_cast<uint32_t *>(block);   // 0xEC2B28
        void **allocator_vtable = *reinterpret_cast<void ***>(g_EC2B50);  // 0xEC2B50
        using FreeFn = void (*)(void *allocator, void *block, uint32_t flags);
        reinterpret_cast<FreeFn>(allocator_vtable[2])(reinterpret_cast<void *>(g_EC2B50), block, 0);

        prev->next = next;
        next->prev = prev;
        --list->count_00;                       // +0x00
        node = next;
    } while (node != sentinel);
}
// ---------------------------------------------------------------------------
// 004CCF80 vfx_geometry_normalize_004CCF80   [reconstructed]
// Per-type geometry kernel: bails unless +0x28 > 0 and both vtable tests
// (slots 0x1C, 0x20, argument +0x08) return true. Then computes the record
// offset ((+0x38 * 5) << 4) + 0x48 and calls 004D9660 with
// (offset, +0x20, +0x28, +0x24, +0x4C); EAX holds +0x08 at the call.
// @lift 004CCF80
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx_geometry_normalize_004CCF80(VfxParticleSlot *self)
{
    if (self->field_28 <= 0)                     // +0x28
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    const uint32_t offset = ((self->field_38 + self->field_38 * 4) << 4) + self->field_48;  // +0x38, +0x48
    guest::vfx_geometry_normalize_kernel_004D9660(offset, self->field_20, static_cast<uint32_t>(self->field_28),
                                                  self->field_24, self->field_4C);
}
// ---------------------------------------------------------------------------
// 004CDAD0 vfx_geometry_normalize_004CDAD0   [reconstructed]
// Same shape as 004CCF80; calls 004D9D70.
// @lift 004CDAD0
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx_geometry_normalize_004CDAD0(VfxParticleSlot *self)
{
    if (self->field_28 <= 0)                     // +0x28
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    const uint32_t offset = ((self->field_38 + self->field_38 * 4) << 4) + self->field_48;  // +0x38, +0x48
    guest::vfx_geometry_normalize_kernel_004D9D70(offset, self->field_20, static_cast<uint32_t>(self->field_28),
                                                  self->field_24, self->field_4C);
}
// ---------------------------------------------------------------------------
// 004CE5F0 vfx_geometry_normalize_004CE5F0   [reconstructed]
// Same shape as 004CCF80 with its own field set; calls 004DA310 with
// (offset, +0x1C, +0x24, +0x20, +0x48), offset = ((+0x34 * 5) << 4) + 0x44.
// @lift 004CE5F0
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx_geometry_normalize_004CE5F0(VfxParticleSlot *self)
{
    if (self->field_24 <= 0)                     // +0x24
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    const uint32_t offset = ((self->field_34 + self->field_34 * 4) << 4) + self->field_44;  // +0x34, +0x44
    guest::vfx_geometry_normalize_kernel_004DA310(offset, self->field_1C, static_cast<uint32_t>(self->field_24),
                                                  self->field_20, self->field_48);
}
// ---------------------------------------------------------------------------
// 004CFD20 vfx_geometry_normalize_004CFD20   [reconstructed]
// Same shape as 004CCF80; calls 004DAD70.
// @lift 004CFD20
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx_geometry_normalize_004CFD20(VfxParticleSlot *self)
{
    if (self->field_28 <= 0)                     // +0x28
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    const uint32_t offset = ((self->field_38 + self->field_38 * 4) << 4) + self->field_48;  // +0x38, +0x48
    guest::vfx_geometry_normalize_kernel_004DAD70(offset, self->field_20, static_cast<uint32_t>(self->field_28),
                                                  self->field_24, self->field_4C);
}
// ---------------------------------------------------------------------------
// 004D0910 vfx_geometry_normalize_004D0910   [reconstructed]
// Same shape with the 0x30-0x58 field set; calls 004DB3F0 with
// (offset, +0x2C, +0x34, +0x30, +0x58), offset = ((+0x44 * 5) << 4) + 0x54.
// @lift 004D0910
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx_geometry_normalize_004D0910(VfxParticleSlot *self)
{
    if (self->field_34 <= 0)                     // +0x34
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    const uint32_t offset = ((self->field_44 + self->field_44 * 4) << 4) + self->field_54;  // +0x44, +0x54
    guest::vfx_geometry_normalize_kernel_004DB3F0(offset, self->field_2C, static_cast<uint32_t>(self->field_34),
                                                  self->field_30, self->field_58);
}
// ---------------------------------------------------------------------------
// 004D9C40 vfx_curve_object_004D9C40   [reconstructed]
// Two independent curve evaluations on one input record: when +0x40 == 1 the
// curve at +0x54 is evaluated into a 16-byte block and its four dwords are
// copied to obj+0x1C..0x28; when +0x90 == 2 the curve at +0x98 is evaluated
// with the same float and the result (x87 st0) lands at obj+0x08.
// @lift 004D9C40
// @this esi
// @class VfxCurveOut
// @branches 2
// @indirect 0
void vfx_curve_object_004D9C40(VfxCurveOut *obj, void *curve_in, const float *value)
{
    uint8_t *in = reinterpret_cast<uint8_t *>(curve_in);

    if (*reinterpret_cast<uint32_t *>(in + 0x40) == 1) {     // +0x40
        VfxMatrixRes result;
        guest::render_object_helper_004D4490(in + 0x54, *value, &result);  // +0x54, EDI = &result
        obj->field_1C = result.field_00;        // +0x1C
        obj->field_20 = result.field_04;        // +0x20
        obj->field_24 = result.field_08;        // +0x24
        obj->field_28 = result.field_0C;        // +0x28
    }

    if (*reinterpret_cast<uint32_t *>(in + 0x90) == 2) {     // +0x90
        obj->field_08 = guest::vfx_curve_eval(in + 0x98, *value);  // +0x98, result in st0
    }
}
}
