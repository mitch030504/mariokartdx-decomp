// vfx_cont_004B_004C.cpp - B14-fx continuation, group `vfx`.
// Functions in the 004C range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C1A10 clVfx__set_visible   [reconstructed]
// Marks the instance visible for one vfx slot: sets bit (3 % divisor) of the
// flag word at state+0x48 + (3 / divisor) * 4. The division is unsigned.
// When the instance's +0x08 byte is set, a chain state -> [state] ->
// [obj+0xC0] is walked and bit 0 of the final object's +0x130 dword is set
// (roles of that chain are not established). A non-zero `sync` argument
// clears the alive latch at instance+0x9.
// @lift 004C1A10
// @this edi   (edi = the clVfx instance; esi = [edi] = its state block)
// @class clVfxInstance
// @branches 2
// @indirect 0
void clVfx__set_visible(clVfxInstance *self, int32_t sync)
{
    clVfxInstanceState *state = static_cast<clVfxInstanceState *>(self->state);

    const uint32_t index = 3u / state->divisor;   // +0x4C
    const uint32_t bit = 3u % state->divisor;
    reinterpret_cast<uint32_t *>(&state->flags)[index] |= 1u << bit;  // +0x48

    if (self->field_008) {                        // +0x8
        // not established: [state] -> object, [object+0xC0] -> object,
        // bit 0 of the last object's +0x130 is set.
        uint32_t *owner = *reinterpret_cast<uint32_t **>(state);
        uint32_t *target = reinterpret_cast<uint32_t *>(owner[0xC0 / 4]);
        target[0x130 / 4] |= 1u;
    }

    if (sync)
        self->alive = 0;                         // +0x9
}
// ---------------------------------------------------------------------------
// 004C2470 offset_from_fields_004C2470   [reconstructed]
// Element offset arithmetic: two signed index fields select an offset inside
// a per-type table, then the result is scaled by the stride at +0x18.
// The 32-bit arithmetic wraps exactly like the original.
// @lift 004C2470
// @this esi
// @class VfxEmitterDesc
// @branches 2
// @indirect 0
int32_t offset_from_fields_004C2470(VfxEmitterDesc *self)
{
    int32_t offset = self->index_34 * 2;                    // +0x34

    if (self->index_34 >= 3) {
        offset = offset + self->index_34 * 24 - 0x18;
        if (self->sub_50 >= 1)                              // +0x50
            offset += 0x18 - self->sub_50 * 24;
    }

    return (offset + self->sub_50 * 2 + 2) * self->stride_18;  // +0x18
}
// ---------------------------------------------------------------------------
// 004C4720 vfx__helper_004C4720   [reconstructed]
// Per-type particle flush: if the layer is enabled and the slot's +0x80 flag
// is set, rebuild the slot (004CCFE0) and submit its +0x84 float (004CCF40)
// when the +0x28 count is positive, then clear the flag. Finally forwards
// (layer, slot, &slot+0xC) to 004CC740.
// @lift 004C4720
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
// ABI note: at the final call EAX = layer, [ebp+8] = slot, [ebp+0xC] =
// &slot->block_0C (004CC740 is `ret 8`).
void vfx_helper_004C4720(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via edi)
        if (slot->flag_80) {                    // +0x80
            if (slot->field_28 > 0) {           // +0x28
                guest::network__member_004CCFE0(slot);
                guest::alias_of_network__member_005BB770_004CCF40(slot, slot->field_84);  // +0x84
            }
            slot->flag_80 = 0;
        }
    }

    guest::vfx__helper_004CC740(layer, slot, &slot->block_0C);
}
// ---------------------------------------------------------------------------
// 004C4770 vfx__helper_004C4770   [reconstructed]
// Same flush shape as 004C4720 for the next particle type: rebuild through
// 004CDB30, submit the +0x84 float through 004CDA90, clear +0x80, then
// forward to 004CD260.
// @lift 004C4770
// @this edi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
// ABI note: at the final call EAX = &slot->block_0C, [ebp+8] =
// &slot->block_0C, [ebp+0xC] = layer.
void vfx_helper_004C4770(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via esi)
        if (slot->flag_80) {                    // +0x80
            if (slot->field_28 > 0) {           // +0x28
                guest::network__member_004CDB30(slot);
                guest::vfx_particle_update_004CDA90(slot, slot->field_84);  // +0x84
            }
            slot->flag_80 = 0;
        }
    }

    guest::vfx__helper_004CD260(&slot->block_0C, &slot->block_0C, layer);
}
// ---------------------------------------------------------------------------
// 004C47C0 vfx__helper_004C47C0   [reconstructed]
// Third variant of the flush: +0x7C flag, +0x24 count, +0x80 float, rebuild
// through 004CE650, submit through 004CE5B0, forward to 004CDDB0.
// @lift 004C47C0
// @this edi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
void vfx_helper_004C47C0(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via esi)
        if (slot->flag_7C) {                    // +0x7C
            if (slot->field_24 > 0) {           // +0x24
                guest::network__member_004CE650(slot);
                guest::vfx_particle_update_004CE5B0(slot, reinterpret_cast<float &>(slot->flag_80));  // +0x80 read as float
            }
            slot->flag_7C = 0;
        }
    }

    guest::vfx__helper_004CDDB0(&slot->block_0C, &slot->block_0C, layer);
}
// ---------------------------------------------------------------------------
// 004C4840 vfx__helper_004C4840   [reconstructed]
// Fourth variant of the flush: +0x80 flag, +0x28 count, +0x84 float, rebuild
// through 004CFD80, submit through 004CFCE0, forward to 004CF510.
// @lift 004C4840
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
// ABI note: at the final call [ebp+8] = slot, [ebp+0xC] = &slot->block_0C,
// [ebp+0x10] = layer.
void vfx_helper_004C4840(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via edi)
        if (slot->flag_80) {                    // +0x80
            if (slot->field_28 > 0) {           // +0x28
                guest::network__member_004CFD80(slot);
                guest::vfx_particle_update_004CFCE0(slot, slot->field_84);  // +0x84
            }
            slot->flag_80 = 0;
        }
    }

    guest::vfx__helper_004CF510(layer, slot, &slot->block_0C);
}
// ---------------------------------------------------------------------------
// 004C4800 set_field_0x114_004C4800   [reconstructed]
// Catalog name says "set field 0x114"; the body is a flush: when the layer is
// enabled and slot+0x114 is set, rebuild the slot (004CF280) if the +0xBC
// count is positive, clear +0x114, then forward (&slot->block_0C, layer) to
// 004CE8D0.
// @lift 004C4800
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
void set_field_0x114_004C4800(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via edi)
        if (slot->flag_114) {                   // +0x114
            if (slot->count_BC > 0)             // +0xBC
                guest::vfx_particle_ground_build(slot);
            slot->flag_114 = 0;
        }
    }

    guest::vfx__helper_004CE8D0(&slot->block_0C, layer);  // `ret 8`
}
// ---------------------------------------------------------------------------
// 004C4890 vfx_flush_90_004C4890   [reconstructed]
// Catalog name `get_field_0x34_004C4890` is contradicted: the body returns
// void, flushes through 004D0970/004D08D0 with the +0x90 float when the +0x8C
// flag and the +0x34 count are set, clears +0x8C, then forwards to the
// memcpy thunk 004D0000 with ECX = &slot->block_0C, EAX = layer, stack = slot.
// @lift 004C4890
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 0
void vfx_flush_90_004C4890(VfxParticleSlot *slot, VfxLayer *layer)
{
    if (layer->enabled_11C) {                    // +0x11C (layer, via edi)
        if (slot->flag_8C) {                    // +0x8C
            if (slot->field_34 > 0) {           // +0x34
                guest::network__member_004D0970(slot);
                guest::vfx_particle_update_004D08D0(slot, slot->field_90);  // +0x90
            }
            slot->flag_8C = 0;
        }
    }

    guest::calls_only_thunk_memcpy_008C6E50_004BFDB0(layer, slot, &slot->block_0C);
}
// ---------------------------------------------------------------------------
// 0089A200 alias_of_uses_crt_0089A060_0089A200   [reconstructed]
// CRT strlen-shaped alias: the string arrives in EDX, the value returned in
// EAX is whatever EAX held on entry (kept in EDI). The byte length before the
// NUL is forwarded with the string to 0089A060.
// @lift 0089A200
// @branches 1
// @indirect 0
uint32_t alias_of_uses_crt_0089A060_0089A200(uint32_t eax_in, const char *text)
{
    const char *p = text;
    const char *start = p + 1;   // esi = eax + 1, with eax = text
    char ch;

    do {
        ch = *p++;
    } while (ch);

    const uint32_t length = static_cast<uint32_t>(p - start);
    guest::uses_crt_0089A060(text, length);
    return eax_in;
}
// ---------------------------------------------------------------------------
// 0089A260 alias_of_uses_crt_0089A130_0089A260   [reconstructed]
// UTF-16 counterpart of 0089A200: counts 16-bit units before the NUL
// (SAR 1 of the byte distance) and forwards the count with the string to
// 0089A130. Returns EAX unchanged.
// @lift 0089A260
// @branches 1
// @indirect 0
uint32_t alias_of_uses_crt_0089A130_0089A260(uint32_t eax_in, const uint16_t *text)
{
    const uint16_t *p = text;
    const uint16_t *start = p + 2;   // esi = eax + 2, with eax = text
    uint16_t ch;

    do {
        ch = *p++;
    } while (ch);

    const uint32_t byte_distance =
        static_cast<uint32_t>(reinterpret_cast<const char *>(p) -
                              reinterpret_cast<const char *>(start));
    const uint32_t length = byte_distance >> 1;   // sar eax, 1
    guest::uses_crt_0089A130(text, length);
    return eax_in;
}
// ---------------------------------------------------------------------------
// 004C1A60 clVfx__set_emitter_params   [reconstructed]
// Writes the emitter parameters into the instance state: speed scaled by the
// double constant at [0xA17738] to +0xC4/+0xC8, life to +0xCC and a 3-dword
// vector to +0xD0/+0xD4/+0xD8. Then sets instance flag slot 6 and, when
// `sync` is non-zero, clears the alive latch.
// @lift 004C1A60
// @this esi   (the clVfx instance; state = [esi])
// @class clVfxInstance
// @branches 1
// @indirect 0
void clVfx__set_emitter_params(clVfxInstance *self, float speed, float life,
                               const uint32_t *vec3, int32_t sync)
{
    clVfxInstanceState *state = static_cast<clVfxInstanceState *>(self->state);

    const float scaled = static_cast<float>(
        speed * *reinterpret_cast<const double *>(&g_A17738));   // 0xA17738, qword
    uint8_t *state_bytes = reinterpret_cast<uint8_t *>(state);
    *reinterpret_cast<float *>(state_bytes + 0xC4) = scaled;
    *reinterpret_cast<float *>(state_bytes + 0xC8) = scaled;
    *reinterpret_cast<float *>(state_bytes + 0xCC) = life;
    uint32_t *vec = reinterpret_cast<uint32_t *>(state_bytes + 0xD0);
    vec[0] = vec3[0];                       // +0xD0
    vec[1] = vec3[1];                       // +0xD4
    vec[2] = vec3[2];                       // +0xD8

    const uint32_t index = 6u / state->divisor;
    const uint32_t bit = 6u % state->divisor;
    reinterpret_cast<uint32_t *>(&state->flags)[index] |= 1u << bit;

    if (sync)
        self->alive = 0;                   // +0x9
}
// ---------------------------------------------------------------------------
// 004C2870 vfx_render_object_004C2870   [reconstructed]
// If +0x98 is clear: when the layer is enabled and +0xD9 is set, transform the
// object (004C2CD0 with ECX = layer) and compose its billboard with the +0xDC
// float (004C38A0), then clear +0xD9. Afterwards calls the object's vtable slot
// 1; when true, slot 2 returns a sub-object whose vtable slot 3 (0xC) is
// invoked with the layer, and finally 004D37A0(layer, self) runs.
// @lift 004C2870
// @this esi
// @class VfxParticleSlot
// @branches 4
// @indirect 3
void vfx_render_object_004C2870(VfxParticleSlot *self, VfxLayer *layer)
{
    if (!self->flag_98) {                       // +0x98
        if (layer->enabled_11C && self->flag_D9) {  // +0x11C, +0xD9
            guest::render_object_transform_batch_d(layer, self);
            guest::vfx_billboard_compose_004C38A0(self, reinterpret_cast<float &>(self->field_DC));  // +0xDC
            self->flag_D9 = 0;
        }

        using SlotFn = bool (*)(VfxParticleSlot *);
        if (reinterpret_cast<SlotFn>(self->vtable_0[1])(self)) {
            using MakeFn = void *(*)(VfxParticleSlot *);
            void *sub = reinterpret_cast<MakeFn>(self->vtable_0[2])(self);
            void **sub_vtable = *reinterpret_cast<void ***>(sub);
            using ApplyFn = void (*)(void *, VfxLayer *);
            reinterpret_cast<ApplyFn>(sub_vtable[0xC / 4])(sub, layer);
        }

        guest::vfx_type_update_004D37A0(layer, self);
    }
}
// ---------------------------------------------------------------------------
// 004C0CC0 clVfx__release_refs   [reconstructed]
// Releases the three references of an instance: the +0x238 object through its
// vtable slot 0 with delete flag 1; the +0x6C cache entry (005E3A80, nulled on
// success); the state asset (004C0B10 on [inst]); and the +0x04 object, whose
// refcount at +0x2C is decremented before +0x04/+0x08 are cleared.
// @lift 004C0CC0
// @this ebx
// @class VfxInstanceExt
// @branches 5
// @indirect 1
void clVfx__release_refs(VfxInstanceExt *inst)
{
    if (inst->field_238) {                      // +0x238
        void *obj = *reinterpret_cast<void **>(inst->field_238);
        void **vtable = *reinterpret_cast<void ***>(obj);
        using ReleaseFn = void (*)(void *, int32_t);
        reinterpret_cast<ReleaseFn>(vtable[0])(obj, 1);
        inst->field_238 = nullptr;
    }

    if (inst->pool_6C) {                        // +0x6C
        if (guest::vfx_cache_remove(inst))
            inst->pool_6C = nullptr;
    }

    clVfxState__get_asset(reinterpret_cast<VfxStateHolder *>(inst->state));  // [inst]

    if (inst->field_008) {                      // +0x8
        if (inst->field_004) {                  // +0x4
            uint32_t *obj = *reinterpret_cast<uint32_t **>(inst->field_004);
            --obj[0x2C / 4];
            inst->field_004 = 0;
            inst->field_008 = 0;
        }
    }
}
// ---------------------------------------------------------------------------
// 004CDA90 vfx_particle_update_004CDA90   [reconstructed]
// Per-type particle submit: when the +0x18 count is non-zero, forwards the
// object's buffers and parameters to the type kernel 005C5AE0. Argument order
// is the push order read bottom-up (the callee is cdecl, `add esp, 0x20`).
// @lift 004CDA90
// @this eax
// @class VfxParticleSubmit
// @branches 1
// @indirect 0
void vfx_particle_update_004CDA90(VfxParticleSubmit *self, float t)
{
    if (self->count_18) {                       // +0x18
        guest::vfx_particle_update_005C5AE0(
            self->buffer_04, self->buffer_08, t, self->count_18,
            self->field_50, self->field_24, self->field_28, self->field_20);
    }
}
// ---------------------------------------------------------------------------
// 004CE5B0 vfx_particle_update_004CE5B0   [reconstructed]
// Sibling of 004CDA90 with its own field set; forwards to 005C6AB0.
// @lift 004CE5B0
// @this eax
// @class VfxParticleSubmit
// @branches 1
// @indirect 0
void vfx_particle_update_004CE5B0(VfxParticleSubmit *self, float t)
{
    if (self->count_14) {                       // +0x14
        guest::vfx_particle_update_billboard_f_005C6AB0(
            self->buffer_04, self->buffer_08, t, self->count_14,
            self->field_4C, self->field_20, self->field_24, self->field_1C);
    }
}
// ---------------------------------------------------------------------------
// 004CFCE0 vfx_particle_update_004CFCE0   [reconstructed]
// Sibling of 004CDA90; forwards to 005CC740.
// @lift 004CFCE0
// @this eax
// @class VfxParticleSubmit
// @branches 1
// @indirect 0
void vfx_particle_update_004CFCE0(VfxParticleSubmit *self, float t)
{
    if (self->count_18) {                       // +0x18
        guest::vfx_particle_update_005CC740(
            self->buffer_04, self->buffer_08, t, self->count_18,
            self->field_50, self->field_24, self->field_28, self->field_20);
    }
}
// ---------------------------------------------------------------------------
// 004D08D0 vfx_particle_update_004D08D0   [reconstructed]
// Sibling of 004CDA90; forwards to 005D2B60.
// @lift 004D08D0
// @this eax
// @class VfxParticleSubmit
// @branches 1
// @indirect 0
void vfx_particle_update_004D08D0(VfxParticleSubmit *self, float t)
{
    if (self->field_24) {                      // +0x24
        guest::vfx_particle_update_005D2B60(
            self->buffer_04, self->buffer_08, t, self->field_24,
            self->field_5C, self->field_30, self->field_34, self->field_2C);
    }
}
// ---------------------------------------------------------------------------
// 004C0B10 clVfxState__get_asset   [reconstructed]
// Releases the asset at +0x00 and nulls it. Two paths:
//  - when the global map [0xEC2B58] exists, the map pointer ([[0xEC2B58]])
//    and &self+0xA8 go to 005E7190 (ECX = &self+0xA8);
//  - otherwise the asset's vtable init 004C2720 runs, the block header at
//    (asset-0x10) is subtracted from [0xEC2B28], and the allocator
//    [0xEC2B50] frees (asset-0x10) through its vtable slot 2 with flag 0.
// @lift 004C0B10
// @this esi
// @class VfxStateHolder
// @branches 2
// @indirect 1
void clVfxState__get_asset(VfxStateHolder *self)
{
    void *asset = self->field_00;
    if (!asset)
        return;

    if (g_EC2B58) {                                                  // 0xEC2B58
        void *map = *reinterpret_cast<void **>(g_EC2B58);           // [[0xEC2B58]]
        guest::vfx_asset_map_find_release_005E7190(map, &self->field_A8);  // ECX = &self->field_A8
        self->field_00 = nullptr;
        return;
    }

    guest::Base__vtable_init_004C2720(asset);
    uint8_t *block = static_cast<uint8_t *>(asset) - 0x10;
    g_EC2B28 -= *reinterpret_cast<uint32_t *>(block);                // [asset-0x10]
    void **allocator_vtable = *reinterpret_cast<void ***>(g_EC2B50); // 0xEC2B50
    using FreeFn = void (*)(void *allocator, void *block, uint32_t flags);
    reinterpret_cast<FreeFn>(allocator_vtable[2])(reinterpret_cast<void *>(g_EC2B50), block, 0);
    self->field_00 = nullptr;
}
// ---------------------------------------------------------------------------
// 004C1E90 clVfxState__set_field_4   [reconstructed]
// Zeroes the two dwords at `out`, then - if the +0x04 object exists -
// increments its refcount (005E1F50, argument in EDX) and, when that reports
// success, releases it through 006AA5B0 with the +0x00 owner (stack args:
// +0x00 owner first, +0x04 object second). Returns `out`.
// @lift 004C1E90
// @this eax
// @class VfxStateHolder
// @branches 2
// @indirect 0
uint32_t *clVfxState__set_field_4(VfxStateHolder *self, uint32_t *out)
{
    void *owner = self->field_00;               // +0x00
    void *object = self->field_04;              // +0x04

    out[0] = 0;
    out[1] = 0;

    if (object) {
        if (guest::atomic_refcount_inc_005E1F50(object))
            guest::Ref_count__helper_006AA5B0(owner, object);
    }
    return out;
}
// ---------------------------------------------------------------------------
// 004C1AE0 clVfx__destroy_instance   [reconstructed]
// If the instance has a cache entry at +0x6C, removes it (005E3A80) and
// nulls the field on success. Then marks the instance's state slot 4 as
// used (bit 4 % divisor of flags[4 / divisor]) and clears the alive latch.
// @lift 004C1AE0
// @this ebx
// @class VfxInstanceExt
// @branches 2
// @indirect 0
void clVfx__destroy_instance(VfxInstanceExt *inst)
{
    if (inst->pool_6C) {                       // +0x6C
        if (guest::vfx_cache_remove(inst))
            inst->pool_6C = nullptr;
    }

    clVfxInstanceState *state = static_cast<clVfxInstanceState *>(inst->state);
    const uint32_t index = 4u / state->divisor;
    const uint32_t bit = 4u % state->divisor;
    reinterpret_cast<uint32_t *>(&state->flags)[index] |= 1u << bit;
    inst->alive = 0;                           // +0x9
}
// ---------------------------------------------------------------------------
// 00899280 vfx__helper_00899280   [reconstructed]
// Builds a 4x4 diagonal scale matrix on the stack (m00 at [ebp+8], m11 at
// [ebp+0xC], m22 at [ebp+0x10], m33 = 1) and hands it to 00899460 in EDX.
// @lift 00899280
// @branches 0
// @indirect 0
void vfx__helper_00899280(float scale_x, float scale_y, float scale_z)
{
    float matrix[16] = {
        scale_x, 0.0f,    0.0f,    0.0f,
        0.0f,    scale_y, 0.0f,    0.0f,
        0.0f,    0.0f,    scale_z, 0.0f,
        0.0f,    0.0f,    0.0f,    1.0f,
    };

    guest::geometry_query_leaf(matrix);        // EDX = &matrix
}
// ---------------------------------------------------------------------------
// 004CF220 vfx__helper_004CF220   [reconstructed]
// Bails out unless the +0xBC count is positive. Then asks two vtable slots of
// the +0x00 vtable (0x1C and 0x20) with (+0x08 object); the second only runs
// when the first returns true. On success computes a record offset from
// (+0xCC * 5) << 4 + 0xDC and calls 004DA700(offset, +0xBC, +0xB8); EDI is
// loaded with +0xB4 right before the call and restored after it.
// @lift 004CF220
// @this esi
// @class VfxParticleSlot
// @branches 3
// @indirect 2
void vfx__helper_004CF220(VfxParticleSlot *self)
{
    if (self->count_BC <= 0)                    // +0xBC
        return;

    using VtableTest = bool (*)(VfxParticleSlot *, void *);
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x1C / 4])(self, self->field_08))
        return;
    if (!reinterpret_cast<VtableTest>(self->vtable_0[0x20 / 4])(self, self->field_08))
        return;

    uint32_t offset = self->field_CC + self->field_CC * 4;   // +0xCC
    offset <<= 4;
    offset += self->field_DC;                                // +0xDC

    // Hidden register argument, not proven to be consumed by the callee:
    // EDI = self->field_B4 across the call.
    guest::matrix_record_init_array_004DA700(offset, static_cast<uint32_t>(self->count_BC), self->field_B8);
}
// ---------------------------------------------------------------------------
// 004C1920 clVfx__attach_source   [reconstructed]
// Debug-checks the source block (matrix_nan_check_messagebox, 0x1B0 bytes,
// EDX = self, ESI = [0x9B4198]), copies 16 dwords (rep movsd) from self to
// source+0x0C, and when source+0x5C is an ordered non-zero float writes it
// onto the matrix diagonal (elements 0, 5, 10).
// @lift 004C1920
// @branches 1
// @indirect 0
void clVfx__attach_source(void *self, VfxSourceRecord *source)
{
    guest::matrix_nan_check_messagebox(0x1B0u, self, reinterpret_cast<void *>(g_9B4198));

    const float *from = reinterpret_cast<const float *>(self);
    for (int i = 0; i < 0x10; ++i)
        source->matrix_0C[i] = from[i];          // rep movsd, 0x40 bytes

    const float scale = source->field_5C;        // +0x5C
    if (scale == scale && scale != 0.0f) {       // NaN and 0 skip, as the jp/je sequence does
        source->matrix_0C[0] = scale;
        source->matrix_0C[5] = scale;
        source->matrix_0C[10] = scale;
    }
}
}
