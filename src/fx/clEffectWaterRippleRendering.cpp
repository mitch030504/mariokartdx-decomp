// clEffectWaterRippleRendering.cpp - fx batch B14-fx continuation
// (cont-particles), group `clEffectWaterRippleRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectWaterRippleRendering.h"
#include "mkdx/fx/guest/clEffectWaterRippleRendering.h"
namespace mkdx::fx {
using namespace guest;
// 00426680 - clEffectWaterRippleRendering constructor (vtable 0x0099F3F4).
// Original ABI: base ctor 0x838B20 takes this in ECX, field stores use EDX.
// @lift 00426680
// @this edx
// @class clEffectWaterRippleRendering
// @branches 0
// @indirect 0
void clEffectWaterRippleRendering__ctor(clEffectWaterRippleRendering *self)
{
    clEffectBase__ctor(self);                     // 0x838B20 (this in ecx)
    self->param_matrix_30 = nullptr;              // +0x10620
    self->param_block_00 = nullptr;               // +0x10624
    self->param_matrix_10 = nullptr;              // +0x10628
    self->param_float_20 = nullptr;               // +0x1062C
    self->param_float_40 = nullptr;               // +0x10630
    self->param_vector_58 = nullptr;              // +0x10634
    self->param_vector_04 = nullptr;              // +0x10638
    self->param_vector_zero = nullptr;            // +0x1063C
    self->param_slot_10640 = nullptr;             // +0x10640
    self->param_world_matrix = nullptr;           // +0x10644
    self->param_view_matrix = nullptr;            // +0x10648
    self->param_proj_matrix = nullptr;            // +0x1064C
    self->param_matrix_4x4 = nullptr;             // +0x10650
    self->param_value_0 = nullptr;                // +0x10654
    self->param_value_1 = nullptr;                // +0x10658
    self->param_value_2 = nullptr;                // +0x1065C
    self->param_value_3 = nullptr;                // +0x10660
    self->param_value_4 = nullptr;                // +0x10664
    self->param_value_5 = nullptr;                // +0x10668
    self->param_value_6 = nullptr;                // +0x1066C
    self->param_count_flag = nullptr;             // +0x10670
    self->param_flag = nullptr;                   // +0x10674
    self->param_texture_id = nullptr;             // +0x10678
    self->current_technique_index = 0;            // +0x1067C
    self->param_byte_target = nullptr;            // +0x10680
    self->param_float_b0 = nullptr;               // +0x10684
    self->param_state_object = nullptr;           // +0x10688
    self->vtable = reinterpret_cast<void *>(kVtableClEffectWaterRippleRendering);  // +0x00
    self->blend_state_index = 0;                  // +0x1068C (byte)
    self->reserved_10690 = nullptr;               // +0x10690
    self->reserved_10694 = nullptr;               // +0x10694
    self->reserved_10698 = nullptr;               // +0x10698
    self->reserved_1069C = nullptr;               // +0x1069C
    self->reserved_106A0 = nullptr;               // +0x106A0
    self->reserved_106A4 = nullptr;               // +0x106A4
}
// ---------------------------------------------------------------------------
// 00426E40 clEffectWaterRippleRendering__vslot3_0099F3F4   [summarized]
// difficulty medium; lifted body 101 lines; this=edi; 8 field
// offsets; 0 branches; 9 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00426E40.c   facts: notes/facts/00426E40.md
// ---------------------------------------------------------------------------
// 00426F40 - vtable 0x0099F3F4 slot 2: forward the render-parameter block to
// the shared setup routine 0x426F70 (the argument is popped by the callee).
// @lift 00426F40
// @this ecx
// @class clEffectWaterRippleRendering
// @branches 0
// @indirect 0
void clEffectWaterRippleRendering__vslot2(clEffectWaterRippleRendering *self, void *renderParams)
{
    effect__member_00426F70(self, renderParams);  // 0x426F70
}
namespace {

void bindSlot(void *target, uint32_t slot, uintptr_t value)
{
    using SlotFn = void (*)(void *owner, uintptr_t value);
    void **table = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(table[slot / 4])(target, value);
}

} // namespace
// 00426E40 - vtable slot 3: bind the count through +0x10670 slot 0x74,
// toggle +0x10654 slot 0x74 (0/1) and, when the count is non-zero, bind the
// six param objects +0x10658..+0x1066C slot 0x64 from the argument's dwords
// 1..6. `this` in ECX; ret 4.
// @lift 00426E40
// @this edi   (edi = ecx)
// @class clEffectWaterRippleRendering
// @branches 7
// @indirect 9
void clEffectWaterRippleRendering__vslot3(
    clEffectWaterRippleRendering *self, const uint8_t *arg)
{
    const uint32_t count = *reinterpret_cast<const uint32_t *>(arg);
    bindSlot(self->param_count_flag, 0x74, count);  // +0x10670

    if (count == 0) {
        bindSlot(self->param_value_0, 0x74, 0);  // +0x10654
        return;
    }
    bindSlot(self->param_value_0, 0x74, 1);  // +0x10654
    void *params[6] = {
        self->param_value_1,  // +0x10658
        self->param_value_2,  // +0x1065C
        self->param_value_3,  // +0x10660
        self->param_value_4,  // +0x10664
        self->param_value_5,  // +0x10668
        self->param_value_6,  // +0x1066C
    };
    for (int i = 0; i < 6; ++i) {
        if (count >= static_cast<uint32_t>(i + 1)) {
            bindSlot(params[i], 0x64, *reinterpret_cast<const uint32_t *>(arg + 4 + i * 4));
        }
    }
}
}
