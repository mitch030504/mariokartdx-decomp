// clEffectLensFlare.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectLensFlare`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectLensFlare.h"
#include "mkdx/fx/guest/clEffectLensFlare.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0041F600 clEffectLensFlare__helper_0041F600   [summarized]
// difficulty medium; lifted body 133 lines; this=esi; 6 field
// offsets; 2 branches; 8 indirect dispatches.
// direct calls: KEEP_security_check_cookie
// guest globals: A57ABC,EAD0B0
// Lifted body: lift/0041F600.c   facts: notes/facts/0041F600.md
// ---------------------------------------------------------------------------
// 0041F260 - clEffectLensFlare constructor (vtable 0x0099E794).
// @lift 0041F260
// @this edx
// @class clEffectLensFlare
// @branches 0
// @indirect 0
void clEffectLensFlare__ctor(clEffectLensFlare *self)
{
    clEffectBase__ctor(self);
    self->param_10620 = nullptr;  // +0x10620
    self->param_10624 = nullptr;  // +0x10624
    self->param_10628 = nullptr;  // +0x10628
    self->param_1062C = nullptr;  // +0x1062C
    self->param_10630 = nullptr;  // +0x10630
    self->param_10634 = nullptr;  // +0x10634
    self->param_10638 = nullptr;  // +0x10638
    self->param_1063C = nullptr;  // +0x1063C
    self->texture = nullptr;  // +0x10640
    self->flag_10644 = 0;  // +0x10644
    self->param_10648 = 0;  // +0x10648
    self->vtable = reinterpret_cast<void *>(kVtableClEffectLensFlare);  // +0x0
}
// 0041F5D0 - vtable 0x0099E794: set the parameter at +0x1062C from the
// caller's argument block (the catalog calls this a deleting destructor; the
// body dispatches the param object's vtable+0x64 with arg->[0] instead).
// @lift 0041F5D0
// @this ecx
// @class clEffectLensFlare
// @branches 0
// @indirect 1
// @delegated 0x64 (vtable slot of the param object, not a field of this)
void clEffectLensFlare__set_param_1062C(clEffectLensFlare *self, const uint32_t *arg)
{
    D3D10EffectVariable *param = reinterpret_cast<D3D10EffectVariable *>(self->param_1062C);
    effectVarCall(param, 0x64, *arg);   // +0x1062C, arg->[0]
}
// 0041F5F0 - vtable 0x0099E794 slot 2: forward the argument to the binder
// 0x41F600. Original ABI: this in ECX, the argument in EDX.
// @lift 0041F5F0
// @this ecx
// @class clEffectLensFlare
// @branches 0
// @indirect 0
void clEffectLensFlare__vslot2(clEffectLensFlare *self, void *arg)
{
    clEffectLensFlare__helper(self, arg);   // 0x41F600
}
namespace {

void bindSlot(void *target, uint32_t slot, uintptr_t value)
{
    using SlotFn = void (*)(void *owner, uintptr_t value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

} // namespace
// 0041F600 - feed the lens-flare source block into the effect parameters:
// the value at source+0x58 (or a zero vector) into +0x10620 slot 0x6C; the
// texture at source+0x34 -> +0x10C (or the scene root's +0x1414) into
// +0x10634 slot 0x64; +0x10648 into +0x10638 slot 0x64; and the two vectors
// at source+4/+0x14 (or one/zero vectors when the selector is not 1) into
// +0x10624/+0x10628 slot 0x6C. `this` in ECX, source in EDX.
// @lift 0041F600
// @this esi   (esi = ecx)
// @class clEffectLensFlare
// @branches 3
// @indirect 8
// @delegatedGlobals 0xA57ABC (stack cookie) - SEH cookie check of the epilogue
void clEffectLensFlare__helper_0041F600(clEffectLensFlare *self, LensFlareSource *source)
{
    if (source->value_58 != 0) {
        bindSlot(self->param_10620, 0x6C, source->value_58);  // +0x10620
    } else {
        float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        bindSlot(self->param_10620, 0x6C, reinterpret_cast<uintptr_t>(zero));  // +0x10620
    }

    void *texture = source->object_34;
    if (texture != nullptr) {
        uintptr_t value = *reinterpret_cast<uintptr_t *>(
            reinterpret_cast<uint8_t *>(texture) + 0x10C);
        bindSlot(self->param_10634, 0x64, value);  // +0x10634
    } else {
        uintptr_t value = *reinterpret_cast<uintptr_t *>(
            reinterpret_cast<uint8_t *>(g_PSCENEROOT) + 0x1414);  // [0xEAD0B0]
        bindSlot(self->param_10634, 0x64, value);  // +0x10634
    }

    bindSlot(self->param_10638, 0x64,
             reinterpret_cast<uintptr_t>(self->param_10648));  // +0x10638, +0x10648

    if (source->selector_24 == 1) {
        bindSlot(self->param_10624, 0x6C,
                 reinterpret_cast<uintptr_t>(source->vec_04));  // +0x10624
        bindSlot(self->param_10628, 0x6C,
                 reinterpret_cast<uintptr_t>(source->vec_14));  // +0x10628
    } else {
        float one[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        bindSlot(self->param_10624, 0x6C, reinterpret_cast<uintptr_t>(one));  // +0x10624
        float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        bindSlot(self->param_10628, 0x6C, reinterpret_cast<uintptr_t>(zero));  // +0x10628
    }
    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
}
}
