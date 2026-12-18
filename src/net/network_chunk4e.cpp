// network_chunk4e - B17-net continuation slice 4c2.
// 0x005D weighted span variants (same template as 0x004E22F0).
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void *record14_lower_bound_float_004D4400(void *slot, const NetQuad *quad, uint32_t key);
extern void *effect__helper_005DF6F0(void *slot, const NetQuad *quad, uint32_t key);
extern int32_t __ftol2(float value);
namespace {

uint32_t floatBits(float value)
{
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

int32_t clampTotal(int32_t total)
{
    // neg/setns/dec/and: max(total, 0)
    return total <= 0 ? 0 : total;
}

uint32_t decrementClamped(uint32_t value)
{
    const int32_t next = (int32_t)value - 1;
    return next <= 0 ? 0 : (uint32_t)next;
}

}  // namespace
// @lift 005D3BF0
// @this edi
// @class NetHashOwnerVariant
// @branches 7
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// Weighted span update (variant +0x7C/+0xA0/+0xA8/+0xAC). Same body as
// 0x004E22F0: guard, lower-bound a float key in the 0x14-stride span, sum the
// converted weights, clamp at zero, and update the entry when the span ends
// at the container end.
int32_t weightedSpanUpdate_005D3BF0(NetHashEntry *entry, NetHashValue *value,
                                    NetHashOwnerVariant *owner, NetHashState *state,
                                    NetHashCurve *curve)
{
    if ((state->flag_130 & 1) != 0)
        return 0;
    if (owner->field_7C == 1 && owner->field_A0 == 0 && entry->count_00 == 0)
        return 0;

    const float inverse = 1.0f - value->field_08;
    const uint32_t elementSize = owner->field_A8 * 0x14;
    const float weight = value->field_0C * curve->field_18 + inverse;
    const float key = inverse - entry->value_04;
    void *const slot = reinterpret_cast<void *>(uintptr_t(owner->field_AC) + elementSize);

    NetQuad quad = {1, 0.0f, 0.0f, 0.0f};
    void *begin = record14_lower_bound_float_004D4400(slot, &quad, floatBits(key) & 0xFFFFFF00u);

    NetQuad quad2 = {1, 0.0f, 0.0f, 0.0f};
    void *end = effect__helper_005DF6F0(slot, &quad2,
                                        floatBits(weight - entry->value_04) & 0xFFFFFF00u);

    int32_t total = 0;
    for (void *it = begin; it != end; it = reinterpret_cast<uint8_t *>(it) + 0x14)
        total += __ftol2(*reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(it) + 0xC));

    if (end == slot) {
        entry->value_04 = weight;
        entry->count_00 = decrementClamped(entry->count_00);
    }
    return clampTotal(total);
}
// @lift 005D3E80
// @this edi
// @class NetHashOwnerVariant
// @branches 7
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// Weighted span update (variant +0x78/+0x9C/+0xA4/+0xA8): identical to
// 0x005D3BF0 with the four owner offsets shifted by four bytes.
int32_t weightedSpanUpdate_005D3E80(NetHashEntry *entry, NetHashValue *value,
                                    NetHashOwnerVariant *owner, NetHashState *state,
                                    NetHashCurve *curve)
{
    if ((state->flag_130 & 1) != 0)
        return 0;
    if (owner->field_78 == 1 && owner->field_9C == 0 && entry->count_00 == 0)
        return 0;

    const float inverse = 1.0f - value->field_08;
    const uint32_t elementSize = owner->field_A4 * 0x14;
    const float weight = value->field_0C * curve->field_18 + inverse;
    const float key = inverse - entry->value_04;
    void *const slot = reinterpret_cast<void *>(uintptr_t(owner->field_A8) + elementSize);

    NetQuad quad = {1, 0.0f, 0.0f, 0.0f};
    void *begin = record14_lower_bound_float_004D4400(slot, &quad, floatBits(key) & 0xFFFFFF00u);

    NetQuad quad2 = {1, 0.0f, 0.0f, 0.0f};
    void *end = effect__helper_005DF6F0(slot, &quad2,
                                        floatBits(weight - entry->value_04) & 0xFFFFFF00u);

    int32_t total = 0;
    for (void *it = begin; it != end; it = reinterpret_cast<uint8_t *>(it) + 0x14)
        total += __ftol2(*reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(it) + 0xC));

    if (end == slot) {
        entry->value_04 = weight;
        entry->count_00 = decrementClamped(entry->count_00);
    }
    return clampTotal(total);
}
    }
}
