// network_chunk4a - B17-net continuation slice 4c2.
// 0x004D/0x004E records: the five timer updates, the transform aligner, the
// render-list dispatcher, the particle batch tail and the weighted record
// update. Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4.h"
#include <cstring>
namespace mkdx {
    namespace net {
// Callees outside this module. Declared with their stack-visible signature
// only; register-only arguments are named in the call comments. Functions
// whose result comes back on the x87 stack are declared to return float.
extern int32_t vfx_particle_spawn_timer_004E21E0(void *object, uint32_t value);
extern int32_t rng_interval_advance_005D30B0(void *object, uint32_t value);
extern int32_t effect__helper_005D31D0(void *timerBlock, void *target);
extern int32_t rng_interval_advance_b_005D3410(void *object, uint32_t value);
extern int32_t effect__member_005D3530(void *timerBlock, void *target);
extern int32_t effect__member_005D3AD0(void *object, uint32_t value);
extern int32_t network__helper_005D3BF0(void *timerBlock, void *target);
extern int32_t rng_interval_advance_c_005D3D60(void *object, uint32_t value);
extern int32_t network__helper_005D3E80(void *timerBlock, void *target);
extern int32_t network__member_005C6030(uint32_t arg0, int32_t arg1, const uint32_t *arg2);
extern int32_t network__member_005C6440(uint32_t arg0, int32_t arg1, const uint32_t *arg2);
extern int32_t sort_records_204_005C6630(uint32_t arg0);
extern int32_t render_list_build_204_005C6770(uint32_t arg0, void *arg1, void *arg2,
                                             uint32_t arg3, void *arg4, uint32_t arg5,
                                             uint32_t regEax);
extern int32_t render_list_node_204_005C6A50(void *arg0, uint32_t arg1, void *arg2,
                                           uint32_t regEax);
extern float vfx_particle_batch_update(float value, float *target, float one, float zero);
extern float angle_delta_wrap(float angle);
extern void vfx_particle_seed_update(float *table, float *out, float value, void *car);
extern void vfx_matrix_batch_kernel_005D4520(float *frame, void *car, float value, float *out);
extern void *record14_lower_bound_float_004D4400(void *slot, const NetQuad *quad, uint32_t key);
extern void *effect__helper_005DF6F0(void *slot, const NetQuad *quad, uint32_t key);
extern int32_t __ftol2(float value);
int32_t hashRecordUpdate_004E22F0(NetHashEntry *entry, NetHashValue *value,
                                  NetHashOwner *owner, NetHashState *state,
                                  NetHashCurve *curve);
namespace {

// Shared prefix of the five 0x004D4Cxx timer updates. The record carries a
// timer block at +0x1C: current, target, fraction, gate byte +0x2C, reset
// flag +0x2D and scale flag +0x2E. The block is advanced by the delta at
// arg0+0x1C and the fraction is recomputed with the 0xA178F8 scale; each
// function then dispatches on the owner's state word with its own callbacks.
void advanceTimerBlock(NetTimerRecord *self, uint32_t arg0)
{
    if (self->enabled_2C == 0) {
        const int32_t current = self->current_1C;
        int32_t target = self->target_20;
        if (current >= target)
            return;
        target += *reinterpret_cast<uint32_t *>(uintptr_t(arg0) + 0x1C);
        self->target_20 = target;
        if (target <= 0)
            return;
        self->resetFlag_2D = 0;
        // x87: both products are rounded to float by the stores and then
        // divided, so the single-precision intermediates are explicit.
        if (current < target) {
            if (self->scaleFlag_2E != 0) {
                const int32_t remainder = target % current;
                self->target_20 = remainder;
                const float scaledRemainder = (float)((double)remainder * g_timerScale);
                const float scaledCurrent = (float)(g_timerScale * (double)current);
                self->fraction_24 = 1.0f - scaledRemainder / scaledCurrent;
            } else {
                self->fraction_24 = 0.0f;  // fldz
            }
        } else {
            const float scaledTarget = (float)((double)target * g_timerScale);
            const float scaledCurrent = (float)(g_timerScale * (double)current);
            self->fraction_24 = scaledTarget / scaledCurrent;
        }
    }
}

float bitsToFloat(uint32_t bits)
{
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

uint32_t floatBits(float value)
{
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

}  // namespace
// @lift 004D4CE0
// @this esi
// @class NetTimerRecord
// @branches 8
// @indirect 0
// @delegated 0x20, 0x2C
// @extra 0x1C
// @delegatedGlobals 0x00A178F8
//
// Timer advance + callback dispatch. Gate +0x2C; the two callbacks are the
// particle spawn timer and the weighted record update.
int32_t updateTimer_004D4CE0(NetTimerRecord *self, NetHashOwner *owner, uint32_t arg0,
                             [[maybe_unused]] uint32_t arg1, uint32_t arg2)
{
    advanceTimerBlock(self, arg0);
    if (self->target_20 <= 0)
        return 0;
    if (owner->field_68 == 0)
        return vfx_particle_spawn_timer_004E21E0(owner, arg2);  // callee also reads edi = arg1
    if (owner->field_68 == 1)
        return hashRecordUpdate_004E22F0(
            reinterpret_cast<NetHashEntry *>(reinterpret_cast<uint8_t *>(self) + 0x14),
            reinterpret_cast<NetHashValue *>(&self->current_1C), owner,
            reinterpret_cast<NetHashState *>(uintptr_t(arg2)),
            reinterpret_cast<NetHashCurve *>(uintptr_t(arg0)));
    return 0;
}
// @lift 004DB740
// @this esi
// @class NetTimerRecord
// @branches 8
// @indirect 0
// @delegated 0x20, 0x2C
// @extra 0x1C
// @delegatedGlobals 0x00A178F8
//
// Same timer advance; callbacks are the RNG interval advance and its effect
// helper. Owner state word is +0x80.
int32_t updateTimer_004DB740(NetTimerRecord *self, NetHashOwner *owner, uint32_t arg0,
                             [[maybe_unused]] uint32_t arg1, uint32_t arg2)
{
    advanceTimerBlock(self, arg0);
    if (self->target_20 <= 0)
        return 0;
    if (owner->field_68 == 0)
        return rng_interval_advance_005D30B0(owner, arg2);  // callee also reads edi = arg1
    if (owner->field_68 == 1)
        return effect__helper_005D31D0(
            reinterpret_cast<uint8_t *>(self) + 0x14, &self->current_1C);
    return 0;
}
// @lift 004DBB10
// @this esi
// @class NetTimerRecord
// @branches 8
// @indirect 0
// @delegated 0x20, 0x2C
// @extra 0x1C
// @delegatedGlobals 0x00A178F8
//
// Same timer advance; callbacks 0x005D3410/0x005D3530, owner state +0x98.
int32_t updateTimer_004DBB10(NetTimerRecord *self, NetHashOwner *owner, uint32_t arg0,
                             [[maybe_unused]] uint32_t arg1, uint32_t arg2)
{
    advanceTimerBlock(self, arg0);
    if (self->target_20 <= 0)
        return 0;
    if (owner->field_68 == 0)
        return rng_interval_advance_b_005D3410(owner, arg2);  // callee also reads edi = arg1
    if (owner->field_68 == 1)
        return effect__member_005D3530(
            reinterpret_cast<uint8_t *>(self) + 0x14, &self->current_1C);
    return 0;
}
// @lift 004DC850
// @this esi
// @class NetTimerRecord
// @branches 8
// @indirect 0
// @delegated 0x20, 0x2C
// @extra 0x1C
// @delegatedGlobals 0x00A178F8
//
// Same timer advance; callbacks 0x005D3AD0/0x005D3BF0, owner state +0x7C.
int32_t updateTimer_004DC850(NetTimerRecord *self, NetHashOwner *owner, uint32_t arg0,
                             [[maybe_unused]] uint32_t arg1, uint32_t arg2)
{
    advanceTimerBlock(self, arg0);
    if (self->target_20 <= 0)
        return 0;
    if (owner->field_68 == 0)
        return effect__member_005D3AD0(owner, arg2);  // callee also reads edi = arg1
    if (owner->field_68 == 1)
        return network__helper_005D3BF0(
            reinterpret_cast<uint8_t *>(self) + 0x14, &self->current_1C);
    return 0;
}
// @lift 004DC940
// @this esi
// @class NetTimerRecord
// @branches 8
// @indirect 0
// @delegated 0x20, 0x2C
// @extra 0x1C
// @delegatedGlobals 0x00A178F8
//
// Same timer advance; callbacks 0x005D3D60/0x005D3E80, owner state +0x78.
int32_t updateTimer_004DC940(NetTimerRecord *self, NetHashOwner *owner, uint32_t arg0,
                             [[maybe_unused]] uint32_t arg1, uint32_t arg2)
{
    advanceTimerBlock(self, arg0);
    if (self->target_20 <= 0)
        return 0;
    if (owner->field_68 == 0)
        return rng_interval_advance_c_005D3D60(owner, arg2);  // callee also reads edi = arg1
    if (owner->field_68 == 1)
        return network__helper_005D3E80(
            reinterpret_cast<uint8_t *>(self) + 0x14, &self->current_1C);
    return 0;
}
// @lift 004DA0C0
// @this ecx
// @class NetTransformCounter
// @branches 12
// @indirect 0
// @delegated 0x40, 0x44, 0x48, 0x4C, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC
//
// Per-record transform update: build the index range (selector picks one of
// two builders), accumulate its size into counter+0x114, scan the source's
// type list for a 0x13 entry, then for every record compute the transposed
// matrix product of the record source 4x4 with the record column, add the
// record translation and keep the result when it changed.
void alignRecordTransforms_004DA0C0(NetTypeList *source, uint32_t recordBase,
                                    int32_t recordCount, const uint32_t *indexArray,
                                    NetTransformCounter *counter, uint32_t sizeBias,
                                    uint8_t selector)
{
    // Stack args (recordBase, recordCount, indexArray); the builders also read
    // ecx = recordCount, eax = indexArray and edx = sizeBias.
    const int32_t built =
        selector == 1 ? network__member_005C6030(recordBase, recordCount, indexArray)
                      : network__member_005C6440(recordBase, recordCount, indexArray);
    counter->field_114 += (uint32_t)(built - (int32_t)sizeBias);

    uint32_t limit = source->field_10;
    if ((int32_t)(limit - 0x40) >= 0)
        limit = 0x40;
    if (limit == 0)
        return;

    bool sawType13 = false;
    const uint32_t *entry = reinterpret_cast<const uint32_t *>(uintptr_t(source->field_14));
    do {
        if (*reinterpret_cast<const uint32_t *>(uintptr_t(*entry)) == 0x13)
            sawType13 = true;
        ++entry;
    } while (--limit != 0);
    if (!sawType13)
        return;
    if (recordCount <= 0)
        return;

    for (int32_t i = 0; i < recordCount; ++i) {
        NetTransformRecord *record =
            reinterpret_cast<NetTransformRecord *>(recordBase + indexArray[i] * 0xCC);
        const float *m = record->source_00->matrix_00;
        const float *col = record->column_40;
        // x87 evaluates each component in extended precision and rounds once
        // to float when storing to the stack slot.
        const float v0 = (float)((double)m[0x10] * col[0] + (double)m[0x00] * col[1] +
                                 (double)m[0x20] * col[2] + (double)m[0x30] * col[3]);
        const float v1 = (float)((double)m[0x14] * col[0] + (double)m[0x04] * col[1] +
                                 (double)m[0x24] * col[2] + (double)m[0x34] * col[3]);
        const float v2 = (float)((double)m[0x18] * col[0] + (double)m[0x08] * col[1] +
                                 (double)m[0x28] * col[2] + (double)m[0x38] * col[3]);
        const float v3 = (float)((double)m[0x1C] * col[0] + (double)m[0x0C] * col[1] +
                                 (double)m[0x2C] * col[2] + (double)m[0x3C] * col[3]);
        const float w0 = v0 + record->offset_B4[0];
        const float w1 = v1 + record->offset_B4[1];
        const float w2 = v2 + record->offset_B4[2];
        // fucompp + parity test: NaN (unordered) also takes the store path.
        if (!(w0 == record->cached_A4[0] && w1 == record->cached_A4[1] &&
              w2 == record->cached_A4[2] && v3 == record->cached_A4[3])) {
            record->cached_A4[0] = w0;
            record->cached_A4[1] = w1;
            record->cached_A4[2] = w2;
            record->cached_A4[3] = v3;
        }
    }
}
// @lift 004DA280
// @this eax
// @class NetRenderListSource
// @branches 2
// @indirect 0
//
// Render-list build dispatch. The owner at arg3+0xF8 decides the path by a
// byte at (source + source->field_9C + source->field_8C) and arg1 decides the
// second path; both paths end in the list builder at 0x005C6A50 (named
// initRenderListNode in slice 4c). regEsi is the live ESI at entry
// (register argument).
void dispatchRenderListBuild_004DA280(NetRenderListSource *source, uint32_t arg0,
                                      uint32_t arg1, uint32_t arg2,
                                      NetRenderListOwner *arg3, uint32_t arg4,
                                      uint32_t arg5, void *regEsi)
{
    NetRenderListSource *s = arg3->source_F8;
    if (*reinterpret_cast<uint8_t *>(uintptr_t(s) + s->field_9C + s->field_8C) != 0) {
        sort_records_204_005C6630(arg0);  // regEsi pushed as second argument
        // callee also reads ecx = arg4, edx = arg2, eax = arg5
        render_list_build_204_005C6770(arg0, source, regEsi, arg2, arg3, arg4, arg5);
        return;
    }
    if (*reinterpret_cast<uint8_t *>(uintptr_t(arg1) + 0x54) != 0) {
        sort_records_204_005C6630(arg0);  // regEsi pushed as second argument
        // callee also reads ecx = arg4, eax = arg5
        render_list_node_204_005C6A50(regEsi, arg2, arg3, arg5);
        return;
    }
    // callee also reads ecx = arg4, eax = arg5
    render_list_node_204_005C6A50(regEsi, arg2, arg3, arg5);
}
// @lift 004E1F51
// @this esi
// @class NetParticleBatch
// @branches 4
// @indirect 0
// @extra 0x278, 0x288
//
// Mid-function entry: the parent pushed ebx/esi/edi and set ebp; this tail
// uses the parent's live registers and returns through the parent epilogue.
// It lerps the batch angle from the car scale, wraps it, then rebuilds the
// car orientation fields from the batch matrices. `callerSlot` is the
// parent's [ebp+0xC] local, written here and passed by address.
void updateParticleBatchTail_004E1F51(NetParticleBatch *self, NetParticleCar *car,
                                      float &callerSlot)
{
    if (self->field_280 == 1) {
        float angle = self->field_288;
        callerSlot = angle;
        const float value = 1.0f - car->scale_08;
        // args (value, &callerSlot, 1.0f, 0.0f); callee also reads
        // ecx = self+0x28C and eax = car.
        vfx_particle_batch_update(value, &callerSlot, 1.0f, 0.0f);
        car->field_D4 = angle_delta_wrap(callerSlot);
    }

    switch (self->field_250) {
    case 0:
        car->field_D4 = angle_delta_wrap(car->field_D4);
        return;
    case 1:
        break;
    default:
        return;
    }

    uint32_t frame[4];
    frame[0] = self->field_264;
    frame[1] = self->field_268;
    frame[2] = self->field_26C;
    frame[3] = self->field_270;
    const float saved = car->field_D4;
    const float value = 1.0f - car->scale_08;
    uint32_t out[4];
    if (self->field_274 != 0)
        vfx_particle_seed_update(reinterpret_cast<float *>(&self->reserved_278),
                                 reinterpret_cast<float *>(out), value, car);  // also reads esi = frame
    else
        vfx_matrix_batch_kernel_005D4520(reinterpret_cast<float *>(frame), car, value,
                                reinterpret_cast<float *>(out));  // also reads edi = out

    frame[0] = out[0];
    frame[1] = out[1];
    frame[2] = out[2];
    frame[3] = out[3];
    car->field_C8 = angle_delta_wrap(bitsToFloat(frame[0]));
    car->field_CC = angle_delta_wrap(bitsToFloat(frame[1]));
    car->field_D0 = angle_delta_wrap(bitsToFloat(frame[2]));
    car->field_D4 = angle_delta_wrap(saved);
}
// @lift 004E22F0
// @this edi
// @class NetHashOwner
// @branches 7
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// Weighted record update: when the state flag allows it, lower-bound a float
// key in the owner's 0x14-stride element span, sum the converted weights of
// the spanned entries and clamp the total at zero. When the span ends at the
// container end the entry counter is decremented (clamped) and its value is
// replaced by the accumulated weight. The last four parameters are the live
// EDI/EDX/ECX/EAX register inputs of the guest function.
int32_t hashRecordUpdate_004E22F0(NetHashEntry *entry, NetHashValue *value,
                                  NetHashOwner *owner, NetHashState *state,
                                  NetHashCurve *curve)
{
    if ((state->flag_130 & 1) != 0)
        return 0;
    if (owner->field_68 == 1 && owner->field_8C == 0 && entry->count_00 == 0)
        return 0;

    const float inverse = 1.0f - value->field_08;
    const uint32_t elementSize = owner->field_94 * 0x14;
    // x87: value->field_0C * curve->field_18, then + inverse (faddp).
    const float weight = value->field_0C * curve->field_18 + inverse;
    const float key = inverse - entry->value_04;
    void *const slot = reinterpret_cast<void *>(uintptr_t(owner->field_98) + elementSize);

    NetQuad quad = {1, 0.0f, 0.0f, 0.0f};
    void *begin = record14_lower_bound_float_004D4400(slot, &quad, floatBits(key) & 0xFFFFFF00u);

    NetQuad quad2 = {1, 0.0f, 0.0f, 0.0f};
    void *end = effect__helper_005DF6F0(slot, &quad2, floatBits(weight - entry->value_04) & 0xFFFFFF00u);

    int32_t total = 0;
    for (void *it = begin; it != end; it = reinterpret_cast<uint8_t *>(it) + 0x14)
        total += __ftol2(*reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(it) + 0xC));

    if (end == slot) {
        entry->value_04 = weight;
        const int32_t next = (int32_t)entry->count_00 - 1;
        entry->count_00 = next <= 0 ? 0 : (uint32_t)next;
    }
    return total <= 0 ? 0 : total;
}
    }
}
