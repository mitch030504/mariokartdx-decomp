// vfx_cont_004C_005D_misc.cpp - B14-fx continuation, group `vfx`.
// Mixed 004C/005D helpers reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C0870 clVfxState__reset_transform   [reconstructed]
// Resets a 0x54-byte transform state: dword and byte zeroed, the ten floats
// +0x08..+0x30 zeroed, +0x34 written 1.0 and then the 0x28..0x34 block
// re-zeroed (so +0x34 ends 0, the corpus summary "float_34 = 1.0" is the
// intermediate write), +0x38/+0x3C/+0x40 zeroed; +0x08..+0x14 are finally
// 1.0.
// @lift 004C0870
// @this eax
// @class VfxPoolState54
// @branches 0
// @indirect 0
void clVfxState__reset_transform(VfxPoolState54 *self)
{
    self->field_00 = 0;                        // +0x00
    self->field_04 = 0;                        // +0x04
    self->float_08 = 0.0f;                     // +0x08
    self->float_0C = 0.0f;                     // +0x0C
    self->float_10 = 0.0f;                     // +0x10
    self->float_14 = 0.0f;                     // +0x14
    self->float_18 = 0.0f;                     // +0x18
    self->float_1C = 0.0f;                     // +0x1C
    self->float_20 = 0.0f;                     // +0x20
    self->float_24 = 0.0f;                     // +0x24
    self->float_28 = 0.0f;                     // +0x28
    self->float_2C = 0.0f;                     // +0x2C
    self->float_30 = 0.0f;                     // +0x30
    self->float_34 = 1.0f;                     // +0x34 (overwritten below)
    self->field_38 = 0;                        // +0x38
    self->field_3C = 0;                        // +0x3C
    self->field_40 = 0;                        // +0x40

    self->float_08 = 1.0f;
    self->float_0C = 1.0f;
    self->float_10 = 1.0f;
    self->float_14 = 1.0f;
    self->float_28 = 0.0f;
    self->float_2C = 0.0f;
    self->float_30 = 0.0f;
    self->float_34 = 0.0f;
}
// ---------------------------------------------------------------------------
// 004C0AA0 clVfxState__release_asset   [reconstructed]
// Re-releases the state asset and re-registers it, returning true either way:
// with the global map [0xEC2B58] present, the +0xA8 key is rewritten through
// 0040FBB0 (this = &+0xA8, args arg2, 0, -1) and inserted through
// 005E70F0(*map, self, &+0xA8, ECX = map); without it, Root__create is called
// on (g_EC2A50, &+0xA0, self). The returned handle lands at +0x00.
// @lift 004C0AA0
// @this esi   (esi = eax at entry; [ebp+8] = self, [ebp+0xC] = arg2)
// @class VfxStateHolder
// @branches 1
// @indirect 0
bool clVfxState__release_asset(VfxStateHolder *self, uint32_t arg1, uint32_t arg2)
{
    (void)arg1;
    clVfxState__get_asset(self);                // 004C0B10, ESI = self

    if (g_EC2B58) {                            // 0xEC2B58
        guest::msg_invalid_string_position_0040FBB0(&self->field_A8, arg2, 0, 0xFFFFFFFF);
        void **map = reinterpret_cast<void **>(g_EC2B58);
        self->field_00 = guest::vfx_asset_map_insert_005E70F0(*map, self, &self->field_A8);
        return true;
    }

    self->field_00 = guest::Root__create(reinterpret_cast<void *>(g_EC2A50), &self->field_A0, self);
    return true;
}
// ---------------------------------------------------------------------------
// 004C0A00 clVfxState__clVfxState (catalog: clVfxState__dtor)   [reconstructed,
// SEH scaffolding not reproduced]
// Destroys the state resources: re-releases the asset (004C0B10), frees the
// +0xA8 block through [0x943480] when its +0xBC counter is >= 8, writes the
// teardown values (+0xBC = 7, +0xB8 = 0, word +0xA8 = 0), frees the +0x48
// block when present and zeroes +0x50. No value is returned.
// @lift 004C0A00
// @this esi
// @class clVfxInstanceState
// @branches 2
// @indirect 2
void clVfxState__clVfxState(clVfxInstanceState *self)
{
    // SEH frame (handler g_8F8A79, cookie g_A57ABC) is compiler scaffolding.
    clVfxState__get_asset(reinterpret_cast<VfxStateHolder *>(self));

    void (*free_fn)(void *) = reinterpret_cast<void (*)(void *)>(g_freeFn_943480);  // 0x943480
    uint32_t *count_BC = reinterpret_cast<uint32_t *>(&self->_reserved_00A8[0x14]);  // +0xBC
    if (*count_BC >= 8) {
        void *block = *reinterpret_cast<void **>(&self->_reserved_00A8[0]);          // +0xA8
        --g_liveBlockCount;                    // 0xEAF02C
        free_fn(block);
    }
    *count_BC = 7;
    *reinterpret_cast<uint32_t *>(&self->_reserved_00A8[0x10]) = 0;   // +0xB8
    *reinterpret_cast<uint16_t *>(&self->_reserved_00A8[0]) = 0;      // +0xA8, word store

    if (self->flags) {                         // +0x48
        --g_liveBlockCount;
        free_fn(reinterpret_cast<void *>(self->flags));
        self->flags = 0;
    }
    *reinterpret_cast<uint32_t *>(&self->_reserved_0050[0]) = 0;      // +0x50
}
// ---------------------------------------------------------------------------
// 004C0C30 clVfx__dtor   [reconstructed, SEH scaffolding not reproduced]
// Releases the instance references (004C0CC0), destroys and frees the state
// block at [self] (004C0A00, live-block count, [0x943480]) and nulls it, then
// releases the refcounted object at +0x234: one atomic decrement of its +0x08
// count and, when the old value was 1, a vtable slot 1 call.
// @lift 004C0C30
// @this esi
// @class VfxInstanceExt
// @branches 3
// @indirect 2
void clVfx__dtor(VfxInstanceExt *self)
{
    // SEH frame (handler g_8F9CFD, cookie g_A57ABC) is compiler scaffolding.
    clVfx__release_refs(self);

    clVfxInstanceState *state = static_cast<clVfxInstanceState *>(self->state);  // [self]
    if (state) {
        clVfxState__clVfxState(state);         // 004C0A00
        --g_liveBlockCount;                    // 0xEAF02C
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(state);  // 0x943480
        self->state = nullptr;
    }

    VfxRefCounted *ref = self->field_234;       // +0x234
    if (ref) {
        const uint32_t old = __sync_fetch_and_add(&ref->count_08, 0xFFFFFFFFu);  // lock xadd
        if (old == 1) {
            void **vtable = *reinterpret_cast<void ***>(ref);
            reinterpret_cast<void (*)(void *)>(vtable[1])(ref);
        }
    }
}
// ---------------------------------------------------------------------------
// 004C46A0 vfx_billboard_from_screen_004C46A0   [reconstructed]
// Screen-billboard variant of 004C2870: if +0x98 is clear and the layer is
// enabled with +0xD9 set, transform through 004CB8A0 (EAX = layer), compose
// the billboard 004CC3A0 with the +0xDC float and clear +0xD9. Then the same
// vtable slot 1/2/3 chain and 004D37A0(layer, self) run.
// @lift 004C46A0
// @this esi   (esi = ecx at entry; [ebp+8] = layer)
// @class VfxParticleSlot
// @branches 4
// @indirect 3
void vfx_billboard_from_screen_004C46A0(VfxParticleSlot *self, VfxLayer *layer)
{
    if (!self->flag_98) {                       // +0x98
        if (layer->enabled_11C && self->flag_D9) {  // +0x11C, +0xD9
            guest::render_object_transform_batch(layer, self);
            guest::vfx_billboard_quad_from_screen(self, reinterpret_cast<float &>(self->field_DC));  // +0xDC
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
// 004C52A0 vfx_billboard_from_screen_004C52A0   [reconstructed]
// Sibling of 004C46A0 with 004D1DD0 as the transform step.
// @lift 004C52A0
// @this esi
// @class VfxParticleSlot
// @branches 4
// @indirect 3
void vfx_billboard_from_screen_004C52A0(VfxParticleSlot *self, VfxLayer *layer)
{
    if (!self->flag_98) {                       // +0x98
        if (layer->enabled_11C && self->flag_D9) {  // +0x11C, +0xD9
            guest::render_object_transform_batch_b(layer, self);
            guest::vfx_billboard_quad_from_screen(self, reinterpret_cast<float &>(self->field_DC));  // +0xDC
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
// 004D50B0 vfx_hash_table_register_004D50B0   [reconstructed]
// Registers one 5-dword record (self+0x58..0x68) with the per-element kernel
// 004E2460 using stride 0x1D4, then (when +0x18 is set) feeds the computed
// offset to 005D5730. Custom ABI: EDI = self; base = self+0x20.
// @lift 004D50B0
// @this edi
// @class VfxHashReg
// @branches 1
// @indirect 0
void vfx_hash_table_register_004D50B0(VfxHashReg *self, int32_t index_a, int32_t index_b)
{
    const uint32_t stride = 0x1D4;
    const uint32_t base = self->field_20;       // +0x20
    uint32_t record[5] = { self->record_start_54[1], self->record_start_54[2],
                           self->record_start_54[3], self->record_start_54[4],
                           self->record_start_54[5] };

    guest::vfx_hash_table_register_004E2460(base + index_b * stride,  // stack arg 1 (top)
                                            self->field_08,           // stack arg 2
                                            record);                  // stack block
    // ECX = base + index_a * stride

    if (self->field_18) {                       // +0x18
        const uint32_t offset = self->field_50 + self->field_18 * index_a;  // +0x50
        guest::vfx_particle_update_variant_a_005D5730(base + index_b * stride,
                                                     offset,
                                                     self->field_08,
                                                     &self->record_start_54[1]);
        // ECX = base + index_a * stride
    }
}
// ---------------------------------------------------------------------------
// 004D5AA0 vfx_matrix_batch_004D5AA0   [reconstructed]
// Same registration shape with stride 0xCC, base self+0x1C, kernel 004F3570
// (this = +0x08, arg1 = base + i*stride, arg2 = base + j*stride, record), then
// 005D5EB0.
// @lift 004D5AA0
// @this edi
// @class VfxHashReg
// @branches 1
// @indirect 0
void vfx_matrix_batch_004D5AA0(VfxHashReg *self, int32_t index_a, int32_t index_b)
{
    const uint32_t stride = 0xCC;
    const uint32_t base = self->field_1C;       // +0x1C
    uint32_t record[5] = { self->record_start_54[0], self->record_start_54[1],
                           self->record_start_54[2], self->record_start_54[3],
                           self->record_start_54[4] };

    guest::vfx_matrix_batch_kernel_004F3570(base + index_a * stride,  // stack arg 1 (top)
                                           base + index_b * stride,  // stack arg 2
                                           record);                  // stack block
    // ECX (this of the call) = self->field_08

    if (self->field_14) {                      // +0x14
        const uint32_t offset = self->field_4C + self->field_14 * index_a;  // +0x4C
        guest::vfx_particle_update_variant_c_005D5EB0(base + index_b * stride,
                                                     offset,
                                                     self->field_08,
                                                     &self->record_start_54[0]);
        // ECX = base + index_a * stride
    }
}
// ---------------------------------------------------------------------------
// 004D6400 vfx_hash_table_register_004D6400   [reconstructed]
// Same registration shape with stride 0x134, base self+0x20, kernel 004F6020
// (arg1 = base + i*stride, arg2 = base + j*stride, record, this = +0x08),
// then 005D61C0.
// @lift 004D6400
// @this edi
// @class VfxHashReg
// @branches 1
// @indirect 0
void vfx_hash_table_register_004D6400(VfxHashReg *self, int32_t index_a, int32_t index_b)
{
    const uint32_t stride = 0x134;
    const uint32_t base = self->field_20;       // +0x20
    uint32_t record[5] = { self->record_start_54[1], self->record_start_54[2],
                           self->record_start_54[3], self->record_start_54[4],
                           self->record_start_54[5] };

    guest::vfx_hash_table_register_004F6020(base + index_a * stride,  // stack arg 1 (top)
                                            base + index_b * stride,  // stack arg 2
                                            record);                  // stack block
    // ECX (this of the call) = self->field_08

    if (self->field_18) {                      // +0x18
        const uint32_t offset = self->field_50 + self->field_18 * index_a;  // +0x50
        guest::vfx_particle_update_variant_d_005D61C0(base + index_b * stride,
                                                     offset,
                                                     self->field_08,
                                                     &self->record_start_54[1]);
        // ECX = base + index_a * stride
    }
}
// ---------------------------------------------------------------------------
// 004D55A0 vfx_hash_table_register_004D55A0   [reconstructed]
// Same registration shape with stride 0x154, base self+0x20, kernel 004ECAD0
// (this = +0x08 first on the stack, then base + j*stride, then
// base + i*stride on top, record), then 005D5AF0.
// @lift 004D55A0
// @this edi
// @class VfxHashReg
// @branches 1
// @indirect 0
void vfx_hash_table_register_004D55A0(VfxHashReg *self, int32_t index_a, int32_t index_b)
{
    const uint32_t stride = 0x154;
    const uint32_t base = self->field_20;       // +0x20
    uint32_t record[5] = { self->record_start_54[1], self->record_start_54[2],
                           self->record_start_54[3], self->record_start_54[4],
                           self->record_start_54[5] };

    guest::vfx_hash_table_register_004ECAD0(base + index_a * stride,  // stack arg 1 (top)
                                            base + index_b * stride,  // stack arg 2
                                            self->field_08,           // stack arg 3
                                            record);                  // stack block

    if (self->field_18) {                      // +0x18
        const uint32_t offset = self->field_50 + self->field_18 * index_a;  // +0x50
        guest::vfx_particle_update_variant_b_005D5AF0(base + index_b * stride,
                                                     offset,
                                                     self->field_08,
                                                     &self->record_start_54[1]);
        // ECX = base + index_a * stride
    }
}
}
