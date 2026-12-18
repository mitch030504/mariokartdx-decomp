// clEffectDepthBufferShadow.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectDepthBufferShadow`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectDepthBufferShadow.h"
#include "mkdx/fx/guest/clEffectDepthBufferShadow.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0041E100 clEffectDepthBufferShadow__vslot2_0099E40C   [summarized]
// difficulty easy; lifted body 40 lines; this=esi; 3 field
// offsets; 3 branches; 2 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/0041E100.c   facts: notes/facts/0041E100.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0041E160 clEffectDepthBufferShadow__vslot3_0099E40C   [summarized]
// difficulty medium; lifted body 102 lines; this=edi; 8 field
// offsets; 0 branches; 9 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/0041E160.c   facts: notes/facts/0041E160.md
// ---------------------------------------------------------------------------
// 0041DA00 - clEffectDepthBufferShadow constructor (vtable 0x0099E40C).
// @lift 0041DA00
// @this edx
// @class clEffectDepthBufferShadow
// @branches 0
// @indirect 0
void clEffectDepthBufferShadow__ctor(clEffectDepthBufferShadow *self)
{
    clEffectBase__ctor(self);
    self->shadow_map = nullptr;  // +0x10624
    self->cascade_shadows[0] = nullptr;  // +0x10628
    self->cascade_shadows[1] = nullptr;  // +0x1062C
    self->cascade_shadows[2] = nullptr;  // +0x10630
    self->cascade_shadows[3] = nullptr;  // +0x10634
    self->cascade_shadows[4] = nullptr;  // +0x10638
    self->cascade_shadows[5] = nullptr;  // +0x1063C
    self->cascade_shadows[6] = nullptr;  // +0x10640
    self->cascade_shadows[7] = nullptr;  // +0x10644
    self->depth_target = nullptr;  // +0x10648
    self->cascade_target = nullptr;  // +0x1064C
    self->cascade_target_secondary = nullptr;  // +0x10650
    self->state_block = nullptr;  // +0x10654
    self->shadow_texture = nullptr;  // +0x10658
    self->shadow_pass_enabled = 0;  // +0x1065C
    self->vtable = reinterpret_cast<void *>(kVtableClEffectDepthBufferShadow);  // +0x0
    self->cascade_index = 0xFFFFFFFF;  // +0x10620
}
// 0041E0E0 - vtable 0x0099E40C: set the parameter at +0x10648 from the
// caller's argument block (the catalog calls this a deleting destructor; the
// body dispatches the param object's vtable+0x64 with arg->[0] instead).
// @lift 0041E0E0
// @this ecx
// @class clEffectDepthBufferShadow
// @branches 0
// @indirect 1
// @delegated 0x64 (vtable slot of the param object, not a field of this)
void clEffectDepthBufferShadow__set_param_10648(clEffectDepthBufferShadow *self, const uint32_t *arg)
{
    D3D10EffectVariable *param = reinterpret_cast<D3D10EffectVariable *>(self->depth_target);
    effectVarCall(param, 0x64, *arg);   // +0x10648, arg->[0]
}
namespace {

// Bind one value through a guest object's vtable slot (byte offset).
void bindSlot(void *target, uint32_t slot, void *value)
{
    using SlotFn = void (*)(void *owner, void *value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

} // namespace
// 0041E100 - vtable slot 2: bind the argument's shadow object (+0x34 -> +0x10C)
// through the texture at +0x10658's slot 0x64, then forward a boolean
// (shadow_pass_enabled && arg+0x64 == 1) to the state block at +0x10654's
// slot 0x84. `this` in ECX; one stack argument; ret 4.
// @lift 0041E100
// @this esi   (esi = ecx)
// @class clEffectDepthBufferShadow
// @branches 3
// @indirect 2
void clEffectDepthBufferShadow__vslot2(clEffectDepthBufferShadow *self, const uint8_t *arg)
{
    const uint8_t *shadow = *reinterpret_cast<const uint8_t *const *>(arg + 0x34);
    if (shadow != nullptr) {
        void *texture = self->shadow_texture;  // +0x10658
        void *value = *reinterpret_cast<void *const *>(shadow + 0x10C);
        void **table = *reinterpret_cast<void ***>(texture);
        using SlotFn = void (*)(void *owner, void *value);
        reinterpret_cast<SlotFn>(table[0x64 / 4])(texture, value);
    }

    uint32_t enable = 0;
    if (self->shadow_pass_enabled != 0) {  // +0x1065C
        if (*reinterpret_cast<const uint32_t *>(arg + 0x64) == 1)
            enable = 1;
    }

    void *stateBlock = self->state_block;  // +0x10654
    void **table = *reinterpret_cast<void ***>(stateBlock);
    using SlotFn = void (*)(void *owner, uint32_t value);
    reinterpret_cast<SlotFn>(table[0x84 / 4])(stateBlock, enable);
}
// 0041E160 - vtable slot 3: bind the argument's first dword through
// cascade_shadows[1] (+0x1062C) slot 0x74, then the same value through
// cascade_shadows[0] (+0x10628) slot 0x74 - with zero when the value was null,
// and stopping there in that case. When it was non-null, bind [arg+4],
// [arg+8], ... through cascade_shadows[2..7] (+0x10630..+0x10644) slot 0x64,
// one per count reached.
// `this` in ECX; one stack argument; ret 4.
// @lift 0041E160
// @this edi   (edi = ecx)
// @class clEffectDepthBufferShadow
// @branches 7
// @indirect 9
void clEffectDepthBufferShadow__vslot3(clEffectDepthBufferShadow *self, const uint8_t *arg)
{
    void *const value0 = *reinterpret_cast<void *const *>(arg);
    bindSlot(self->cascade_shadows[1], 0x74, value0);  // +0x1062C

    if (value0 == nullptr) {
        bindSlot(self->cascade_shadows[0], 0x74, value0);  // +0x10628
        return;
    }
    bindSlot(self->cascade_shadows[0], 0x74, value0);  // +0x10628

    const uint32_t count = *reinterpret_cast<const uint32_t *>(arg);
    for (int i = 0; i < 6; ++i) {
        if (count >= static_cast<uint32_t>(i + 1)) {
            void *value = *reinterpret_cast<void *const *>(arg + 4 + i * 4);
            bindSlot(self->cascade_shadows[i + 2], 0x64, value);  // +0x10630 + i*4
        }
    }
}
}
