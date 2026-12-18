// clEffectWaterRendering.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectWaterRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectWaterRendering.h"
#include "mkdx/fx/guest/clEffectWaterRendering.h"
namespace mkdx::fx {
using namespace guest;
// 004250F0 - clEffectWaterRendering constructor (vtable 0x0099F37C).
// @lift 004250F0
// @this edx
// @class clEffectWaterRendering
// @branches 0
// @indirect 0
void clEffectWaterRendering__ctor(clEffectWaterRendering *self)
{
    clEffectBase__ctor(self);
    self->param_objects_a[0] = nullptr;  // +0x10638
    self->param_objects_a[1] = nullptr;  // +0x1063C
    self->param_objects_a[2] = nullptr;  // +0x10640
    self->param_objects_a[3] = nullptr;  // +0x10644
    self->param_objects_a[4] = nullptr;  // +0x10648
    self->param_objects_a[5] = nullptr;  // +0x1064C
    self->param_objects_a[6] = nullptr;  // +0x10650
    self->param_objects_a[7] = nullptr;  // +0x10654
    self->param_objects_a[8] = nullptr;  // +0x10658
    self->param_objects_a[9] = nullptr;  // +0x1065C
    self->param_objects_a[10] = nullptr;  // +0x10660
    self->param_objects_a[11] = nullptr;  // +0x10664
    self->param_objects_a[12] = nullptr;  // +0x10668
    self->indexed_params[0] = nullptr;  // +0x1066C
    self->indexed_params[1] = nullptr;  // +0x10670
    self->indexed_params[2] = nullptr;  // +0x10674
    self->indexed_params[3] = nullptr;  // +0x10678
    self->indexed_params[4] = nullptr;  // +0x1067C
    self->indexed_params[5] = nullptr;  // +0x10680
    self->indexed_params[6] = nullptr;  // +0x10684
    self->technique_object = nullptr;  // +0x10688
    self->param_objects_b[0] = nullptr;  // +0x1068C
    self->param_objects_b[1] = nullptr;  // +0x10690
    self->param_objects_b[2] = nullptr;  // +0x10694
    self->param_objects_b[3] = nullptr;  // +0x10698
    self->param_objects_b[4] = nullptr;  // +0x1069C
    self->param_objects_b[5] = nullptr;  // +0x106A0
    self->param_objects_b[6] = nullptr;  // +0x106A4
    self->param_objects_b[7] = nullptr;  // +0x106A8
    self->param_objects_b[8] = nullptr;  // +0x106AC
    self->param_objects_b[9] = nullptr;  // +0x106B0
    self->param_objects_b[10] = nullptr;  // +0x106B4
    self->param_objects_b[11] = nullptr;  // +0x106B8
    self->param_objects_b[12] = nullptr;  // +0x106BC
    self->param_objects_b[13] = nullptr;  // +0x106C0
    self->param_objects_b[14] = nullptr;  // +0x106C4
    self->param_objects_b[15] = nullptr;  // +0x106C8
    self->param_objects_b[16] = nullptr;  // +0x106CC
    self->param_objects_b[17] = nullptr;  // +0x106D0
    self->param_objects_b[18] = nullptr;  // +0x106D4
    self->param_objects_b[19] = nullptr;  // +0x106D8
    self->param_objects_b[20] = nullptr;  // +0x106DC
    self->current_technique_index = 0;  // +0x106E0
    self->field_106E4 = 0;  // +0x106E4
    self->field_106E8 = 0;  // +0x106E8
    self->byte_param_object = nullptr;  // +0x106EC
    self->param_objects_c[0] = nullptr;  // +0x106F0
    self->param_objects_c[1] = nullptr;  // +0x106F4
    self->param_objects_c[2] = nullptr;  // +0x106F8
    self->param_objects_c[3] = nullptr;  // +0x106FC
    self->param_objects_c[4] = nullptr;  // +0x10700
    self->param_objects_c[5] = nullptr;  // +0x10704
    self->param_objects_c[6] = nullptr;  // +0x10708
    self->param_handle = nullptr;  // +0x1070C
    self->byte_param_value = 0;  // +0x10710
    self->scalar_param_values[0] = 0;  // +0x10714
    self->vtable = reinterpret_cast<void *>(kVtableClEffectWaterRendering);  // +0x0
    self->scalar_param_values[1] = 0;  // +0x10718
    self->scalar_param_values[2] = 0;  // +0x1071C
    self->scalar_param_values[3] = 0;  // +0x10720
    self->scalar_param_values[4] = 0;  // +0x10724
    self->scalar_param_values[5] = 0;  // +0x10728
    self->input_resources[0] = nullptr;  // +0x10620
    self->input_resources[1] = nullptr;  // +0x10624
    self->input_resources[2] = nullptr;  // +0x10628
    self->input_resources[3] = nullptr;  // +0x1062C
    self->input_resources[4] = nullptr;  // +0x10630
    self->input_resources[5] = nullptr;  // +0x10634
}
// ---------------------------------------------------------------------------
// 00425E90 clEffectWaterRendering__vslot3_0099F37C   [summarized]
// difficulty medium; lifted body 101 lines; this=edi; 8 field
// offsets; 0 branches; 9 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00425E90.c   facts: notes/facts/00425E90.md
// ---------------------------------------------------------------------------
// 00425F70 - vtable 0x0099F37C: set the parameter at +0x10658 from the
// caller's argument block (the catalog calls this a deleting destructor; the
// body dispatches the param object's vtable+0x64 with arg->[0] instead).
// @lift 00425F70
// @this ecx
// @class clEffectWaterRendering
// @branches 0
// @indirect 1
// @delegated 0x64 (vtable slot of the param object, not a field of this)
void clEffectWaterRendering__set_param_10658(clEffectWaterRendering *self, const uint32_t *arg)
{
    D3D10EffectVariable *param = reinterpret_cast<D3D10EffectVariable *>(self->param_objects_a[8]);
    effectVarCall(param, 0x64, *arg);   // +0x10658, arg->[0]
}
// 00425F90 - vtable 0x0099F37C slot 2: tail call into the shared math helper
// 0x425FB0 (the argument is popped by the callee).
// @lift 00425F90
// @this ecx
// @class clEffectWaterRendering
// @branches 0
// @indirect 0
void clEffectWaterRendering__vslot2(clEffectWaterRendering *self, void *arg)
{
    math__member_00425FB0(self, arg);   // 0x425FB0
}
namespace {

// Call a guest object's vtable slot (byte offset) with one opaque argument.
void bindSlot(void *target, uint32_t slot, uintptr_t value)
{
    using SlotFn = void (*)(void *owner, uintptr_t value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

} // namespace
// 00425E90 - vtable slot 3: bind the technique index through +0x10688 slot
// 0x74, toggle +0x1066C slot 0x74 (0/1) and, when the argument's count is
// non-zero, bind the first six indexed param objects (+0x10670..+0x10684)
// slot 0x64 from the argument's dwords 1..6. `this` in ECX; ret 4.
// @lift 00425E90
// @this edi   (edi = ecx)
// @class clEffectWaterRendering
// @branches 7
// @indirect 9
void clEffectWaterRendering__vslot3(clEffectWaterRendering *self, const uint8_t *arg)
{
    const uint32_t count = *reinterpret_cast<const uint32_t *>(arg);
    bindSlot(self->technique_object, 0x74, count);  // +0x10688

    if (count == 0) {
        bindSlot(self->indexed_params[0], 0x74, 0);  // +0x1066C
        return;
    }
    bindSlot(self->indexed_params[0], 0x74, 1);  // +0x1066C
    for (int i = 0; i < 6; ++i) {
        if (count >= static_cast<uint32_t>(i + 1)) {
            bindSlot(self->indexed_params[i + 1], 0x64,
                     *reinterpret_cast<const uint32_t *>(arg + 4 + i * 4));  // +0x10670 + i*4
        }
    }
}
}
