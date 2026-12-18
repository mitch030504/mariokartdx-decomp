// clEffectForwardRendering.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectForwardRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectForwardRendering.h"
#include "mkdx/fx/guest/clEffectForwardRendering.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0041E9C0 clEffectForwardRendering__helper_0041E9C0   [summarized]
// difficulty medium; lifted body 232 lines; this=esi; 11 field
// offsets; 6 branches; 13 indirect dispatches.
// direct calls: KEEP_security_check_cookie
// guest globals: A57ABC,EAD0B0,EAEE84
// Lifted body: lift/0041E9C0.c   facts: notes/facts/0041E9C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00426F20 table_dispatch_00426F20   [summarized]
// difficulty trivial; lifted body 17 lines; this=ecx; 2 field
// offsets; 0 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00426F20.c   facts: notes/facts/00426F20.md
// ---------------------------------------------------------------------------
// 0041E2F0 - clEffectForwardRendering constructor (vtable 0x0099E61C).
// @lift 0041E2F0
// @this edx
// @class clEffectForwardRendering
// @branches 0
// @indirect 0
void clEffectForwardRendering__ctor(clEffectForwardRendering *self)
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
    self->param_10640 = nullptr;  // +0x10640
    self->param_10644 = nullptr;  // +0x10644
    self->param_10648 = nullptr;  // +0x10648
    self->param_1064C = nullptr;  // +0x1064C
    self->current_technique_index = 0;  // +0x10650
    self->param_10654 = nullptr;  // +0x10654
    self->param_10658 = nullptr;  // +0x10658
    self->param_1065C = nullptr;  // +0x1065C
    self->param_10660 = nullptr;  // +0x10660
    self->param_10664 = nullptr;  // +0x10664
    self->param_10668 = nullptr;  // +0x10668
    self->param_1066C = nullptr;  // +0x1066C
    self->param_block = nullptr;  // +0x10670
    self->param_flag = 0;  // +0x10674
    self->vtable = reinterpret_cast<void *>(kVtableClEffectForwardRendering);  // +0x0
}
// 0041E990 - vtable 0x0099E61C slot 2: forward to the parameter binder
// 0x41E9C0. Original ABI: this in ESI, the argument block in ECX.
// @lift 0041E990
// @this esi
// @class clEffectForwardRendering
// @branches 0
// @indirect 0
void clEffectForwardRendering__vslot2(clEffectForwardRendering *self, void *argBlock)
{
    clEffectForwardRendering__helper(self, argBlock);   // 0x41E9C0
}
namespace {

void bindSlot(void *target, uint32_t slot, uintptr_t value)
{
    using SlotFn = void (*)(void *owner, uintptr_t value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

void bindSlotF(void *target, uint32_t slot, float value)
{
    using SlotFn = void (*)(void *owner, float value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

} // namespace
// 00426F20 - forward one value to the parameter object held at +0x10640:
// the object's first dword is a slot table and slot +0x64 is called with
// (object, value). The value is the dword pointed to by the caller's single
// stack argument. `ret 4`.
// @lift 00426F20
// @this ecx
// @class clEffectForwardRendering
// @extra 0x64   (slot index read from the parameter object's table after
//               ecx is reassigned to *param_10640; not a field of this)
// @branches 0
// @indirect 1
void clEffectForwardRendering__set_param_10640(clEffectForwardRendering *self, void **arg)
{
    void *param = self->param_10640;  // +0x10640
    const uintptr_t value = *reinterpret_cast<uintptr_t *>(*arg);
    bindSlot(param, 0x64, value);
}
// 0041E9C0 - bind a parameter source block into the forwarding effect:
// object-derived vectors into +0x10620..+0x10630 (with a 0/1 selector
// broadcast when the scene object reports a flag), a texture into +0x10634,
// the object at +0x34 -> +0x10C (or the scene root's +0x1414) into +0x1064C,
// and the two vectors at +4/+0x14 (or one/zero vectors) into +0x10638/
// +0x1063C; finally +0x10650 receives the source's +0x6C unless the flag's
// high bit is set. `this` in ESI, source in EDI.
// @lift 0041E9C0
// @this esi
// @class clEffectForwardRendering
// @branches 10
// @indirect 13
// @delegatedGlobals 0xA57ABC (stack cookie) - SEH cookie check of the epilogue
void clEffectForwardRendering__set_params_0041E9C0(
    clEffectForwardRendering *self, ForwardParamSource *source)
{
    const uint32_t flags = self->field_08;  // +0x8, [ebp-0x2C]
    uint32_t technique = 0;                // ebx

    if (source->object_00 != nullptr) {
        uint8_t *block = reinterpret_cast<uint8_t *>(source->object_00);
        bindSlot(self->param_10624, 0x6C,
                 reinterpret_cast<uintptr_t>(block));  // +0x10624
        bindSlot(self->param_10628, 0x6C,
                 reinterpret_cast<uintptr_t>(block + 0x10));  // +0x10628

        bool usedSelector = false;
        if (g_EAEE84 != 0) {  // [0xEAEE84]
            uint8_t *sub = *reinterpret_cast<uint8_t **>(
                reinterpret_cast<uint8_t *>(g_EAEE84) + 0x38);
            if (sub[0x2542] != 0) {
                const float *v = reinterpret_cast<const float *>(block);
                // 0041EA28..0041EA44: three fcom/fnstsw/test pairs; the
                // selector is 1.0 as soon as a component is strictly > 0.
                const float selector =
                    (v[0x30 / 4] > 0.0f || v[0x34 / 4] > 0.0f || v[0x38 / 4] > 0.0f)
                        ? 1.0f : 0.0f;
                float broadcast[4] = {selector, selector, selector, selector};
                bindSlot(self->param_10620, 0x6C,
                         reinterpret_cast<uintptr_t>(broadcast));  // +0x10620
                usedSelector = true;
            }
        }
        if (!usedSelector) {
            bindSlot(self->param_10620, 0x6C,
                     reinterpret_cast<uintptr_t>(block + 0x30));  // +0x10620
        }
        const float *floats = reinterpret_cast<const float *>(block);
        bindSlotF(self->param_1062C, 0x64, floats[0x20 / 4]);  // +0x1062C
        bindSlotF(self->param_10630, 0x64, floats[0x40 / 4]);  // +0x10630
    }

    // L_0041EAB6 - runs for both paths.
    if (source->object_58 != nullptr) {
        bindSlot(self->param_10634, 0x6C,
                 reinterpret_cast<uintptr_t>(source->object_58));  // +0x10634
    } else {
        float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        bindSlot(self->param_10634, 0x6C,
                 reinterpret_cast<uintptr_t>(zero));  // +0x10634
    }

    if (source->object_34 != nullptr) {
        uintptr_t value = *reinterpret_cast<uintptr_t *>(
            reinterpret_cast<uint8_t *>(source->object_34) + 0x10C);
        bindSlot(self->param_1064C, 0x64, value);  // +0x1064C
    } else {
        uintptr_t value = *reinterpret_cast<uintptr_t *>(
            reinterpret_cast<uint8_t *>(g_PSCENEROOT) + 0x1414);  // [0xEAD0B0]
        bindSlot(self->param_1064C, 0x64, value);  // +0x1064C
    }

    if ((flags & 0x80) == 0)
        technique = reinterpret_cast<uintptr_t>(source->object_6C);

    if (source->value_24 == 1) {
        bindSlot(self->param_10638, 0x6C,
                 reinterpret_cast<uintptr_t>(source->vec_04));  // +0x10638
        bindSlot(self->param_1063C, 0x6C,
                 reinterpret_cast<uintptr_t>(source->vec_14));  // +0x1063C
    } else {
        float one[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        bindSlot(self->param_10638, 0x6C, reinterpret_cast<uintptr_t>(one));  // +0x10638
        float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        bindSlot(self->param_1063C, 0x6C, reinterpret_cast<uintptr_t>(zero));  // +0x1063C
    }

    self->current_technique_index = technique;  // +0x10650
    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
}
// 0041EBA0 - set the parameter block object (or, when it is absent, one of
// four objects selected by the two byte arguments) and publish it at
// [0xEAF49C]+0xA0. `this` in ECX, two stack byte arguments, ret 8.
// @lift 0041EBA0
// @this ecx
// @class clEffectForwardRendering
// @extra 0x68   (vtable slot read from the global object's table after ecx is
//               reassigned to [g_EABAA8]; not a field of this)
// @branches 6
// @indirect 2
void clEffectForwardRendering__set_param_0041EBA0(
    clEffectForwardRendering *self, uint8_t arg0, uint8_t arg1)
{
    uint8_t *global = reinterpret_cast<uint8_t *>(g_EABAA8);        // [0xEABAA8]
    uint8_t *target = reinterpret_cast<uint8_t *>(g_PRENDERSTATE);        // [0xEAF49C]
    void *param = self->param_block;                                // +0x10670

    using SlotFn = void (*)(void *owner, void *param, uint32_t extra);

    if (param != nullptr) {
        if (global != nullptr) {
            void **vtable = *reinterpret_cast<void ***>(global);
            reinterpret_cast<SlotFn>(vtable[0x68 / 4])(global, param, 0);
        }
    } else {
        const uint32_t extra = *reinterpret_cast<uint8_t *>(target + 0x44);
        if (arg0 != 0)
            param = arg1 != 0 ? *reinterpret_cast<void **>(target + 0x2C)
                             : *reinterpret_cast<void **>(target + 0x28);
        else
            param = arg1 != 0 ? *reinterpret_cast<void **>(target + 0x34)
                             : *reinterpret_cast<void **>(target + 0x30);
        if (global != nullptr) {
            void **vtable = *reinterpret_cast<void ***>(global);
            reinterpret_cast<SlotFn>(vtable[0x68 / 4])(global, param, extra);
        }
    }
    *reinterpret_cast<void **>(target + 0xA0) = param;
}
}
