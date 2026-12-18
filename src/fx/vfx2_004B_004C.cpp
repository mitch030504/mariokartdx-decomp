// vfx2_004B_004C.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 004B/004C range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C53E0 vfx_billboard_from_screen_004C53E0   [reconstructed]
// If the object's +0x98 flag is clear: when the layer is enabled (+0x11C) and
// the object's +0xD9 flag is set, transform it (004D2C50 with ECX = layer) and
// compose its billboard from the screen using the +0xDC float (004CC3A0),
// then clear +0xD9. Afterwards calls vtable slot 1; when true, slot 2 returns
// a sub-object whose vtable slot 3 (0xC) is invoked with the layer, and
// finally 004D37A0(layer, self) runs.
// Same shape as 004C2870 in the previous slice, with 004D2C50/004CC3A0.
// @lift 004C53E0
// @this esi
// @class VfxParticleSlot
// @branches 4
// @indirect 3
void vfx_billboard_from_screen_004C53E0(VfxParticleSlot *self, VfxLayer *layer)
{
    if (!self->flag_98) {                          // +0x98
        if (layer->enabled_11C && self->flag_D9) {  // +0x11C, +0xD9
            guest::render_object_transform_batch_c(layer, self);
            guest::vfx_billboard_quad_from_screen(
                self, reinterpret_cast<float &>(self->field_DC));  // +0xDC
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
// 004C0B60 clVfx__ctor   [reconstructed]
// Constructs a vfx instance in caller-provided memory ([ebp+8], also the
// second ctor argument is the asset at [ebp+0xC], ret 8). Allocates and
// constructs the 0xDC-byte state (004C0900) stored at +0x00, zeroes the float
// block +0x0C..+0x58, constructs the embedded camera block at +0x74
// (008314E0), clears +0x230/+0x234, runs the base init 004BE0A0, stores the
// asset at +0x04, clears the +0x08 flag and runs the asset init 004C1C00
// (this in EDI = the instance). Returns the instance in EAX.
// @lift 004C0B60
// @this esi
// @class clVfxInstance
// @branches 1
// @indirect 0
clVfxInstance *clVfx__ctor(clVfxInstance *self, void *asset)
{
    const uint32_t cookie = static_cast<uint32_t>(g_A57ABC) ^  // 0xA57ABC
                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    // SEH frame: scope table 0x910C1D, previous handler chained at fs:[0].
    uintptr_t *seh_scope = reinterpret_cast<uintptr_t *>(&g_910C1D);  // 0x910C1D
    (void)seh_scope;

    void *state = guest::operator_new(0xDC);
    state = state ? guest::clVfxState__ctor(state) : nullptr;  // 004C0900
    self->state = state;                       // +0x00

    self->field_048 = 0.0f;                     // +0x48
    self->field_044 = 0.0f;                     // +0x44
    self->field_040 = 0.0f;                     // +0x40
    self->field_03C = 0.0f;                     // +0x3C
    self->field_038 = 0.0f;                     // +0x38
    self->field_034 = 0.0f;                     // +0x34
    self->field_030 = 0.0f;                     // +0x30
    self->field_02C = 0.0f;                     // +0x2C
    self->field_028 = 0.0f;                     // +0x28
    self->field_024 = 0.0f;                     // +0x24
    self->field_020 = 0.0f;                     // +0x20
    self->field_01C = 0.0f;                     // +0x1C
    self->field_018 = 0.0f;                     // +0x18
    self->field_014 = 0.0f;                     // +0x14
    self->field_010 = 0.0f;                     // +0x10
    self->field_00C = 0.0f;                     // +0x0C
    self->field_04C = 0.0f;                     // +0x4C
    self->field_050 = 0.0f;                     // +0x50
    self->field_054 = 0.0f;                     // +0x54
    self->field_058 = 0.0f;                     // +0x58

    guest::clAppCameraBase__ctor(&self->subobj_074);  // 008314E0, ECX = self + 0x74

    self->field_230 = 0;                        // +0x230
    self->field_234 = 0;                        // +0x234
    guest::calls_only_clGameDemoTask_C19__update_004BE0A0();  // 004BE0A0

    self->asset = asset;                       // +0x04 = [ebp+0xC]
    self->field_008 = 0;                       // +0x08
    guest::clVfxState__init_asset(self);        // 004C1C00, this in EDI

    guest::KEEP_security_check_cookie(
        cookie ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return self;
}
}
