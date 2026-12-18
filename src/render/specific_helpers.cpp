// ---------------------------------------------------------------------------
// specific_helpers.cpp - small non-class helpers of the B12 render slice.
// ---------------------------------------------------------------------------
#include "mkdx/render/specific_helpers.h"
namespace xelib {
using mkdx::OperatorNew;
FloatPair EntryRatio(f32 value);                       // 0x006B2860
f32 ComputeEntryRatio(f32 *dst, f32 *a, f32 *b, f32 value); // 0x00607A10
// 0x004BA6B0 - wraps the value of a RangeRecord into [low, high): when the
// value equals high it is replaced by low, otherwise it is moved by whole
// ranges until it lies inside. Original ABI: the record is passed in EAX and
// ECX (the code reads through EAX and writes through ECX); returns the record
// in EAX.
// The exact x87 comparison order is not fully pinned; the wrap interpretation
// is inferred from the two add/subtract loops.
// @lift 004BA6B0
// @this ecx
// @class RangeRecord
// @branches 5
// @indirect 0
// @extra 0x0 (the value is read through EAX without displacement)
RangeRecord *WrapRange(RangeRecord *record)
{
    f32 value = record->value;                         // +0x00
    if (value == record->high) {                       // +0x08
        record->value = record->low;                   // +0x04
        return record;
    }
    f32 range = record->high - record->low;
    for (;;) {
        if (value < record->low)
            value += range;
        else if (value >= record->high)
            value -= range;
        else
            break;
    }
    record->value = value;
    return record;
}
// 0x006B2880 - returns {0, 0} for a zero input, otherwise the pair produced
// by 0x006B2860 for 1/value. Original ABI: float at [ebp+8] (ret 4), result
// written through ESI.
// @lift 006B2880
// @this esi
// @class FloatPair
// @branches 1
// @indirect 0
// @extra 0x0 (first result lane written without displacement)
FloatPair EntryReciprocal(f32 value)
{
    FloatPair result;
    if (value == 0.0f) {                               // x87 fucomp + flag test
        result.x = 0.0f;                              // +0x00
        result.y = 0.0f;                              // +0x04
        return result;
    }
    f32 reciprocal = 1.0f / value;
    FloatPair pair = EntryRatio(reciprocal);           // 0x006B2860
    result.x = pair.x;
    result.y = pair.y;
    return result;
}
// 0x006B22D0 - rebuilds the pooled 0x18-byte entry for a mode byte: when the
// mode changed and no entry is live, selects the two source floats (mode 0
// uses 0 and g_altValue; any other mode zeroes +0x128/+0x12C and uses 1/1),
// allocates the entry, computes the reciprocal pair and stores it at
// +0x0C/+0x10. Original ABI: pool at [ebp+8] (EBX), mode byte at [ebp+0xC]
// (ret 8).
// @lift 006B22D0
// @this ebx
// @class EntryPool
// @branches 4
// @indirect 0
void UpdateEntryPool(EntryPool *pool, u8 mode)
{
    if (pool->field13C == mode)                        // +0x13C
        return;
    if (pool->field134 != nullptr)                     // +0x134
        return;

    f32 a;
    f32 b;
    if (mode != 0) {
        pool->field128 = 0.0f;                         // +0x128
        pool->field12C = 0.0f;                         // +0x12C
        a = 1.0f;
        b = 1.0f;
    } else {
        a = 0.0f;
        b = g_altValue;                               // 0x00948D5C
    }

    Entry18 *entry = static_cast<Entry18 *>(OperatorNew(0x18)); // 0x00830CA0
    if (entry != nullptr) {
        entry->link = &pool->field128;                 // +0x00
        entry->field04 = a;                           // +0x04
        entry->field08 = b;                           // +0x08
        entry->field14 = g_fallbackValue;              // +0x14
        f32 scratch = 0.0f;
        f32 ratio = ComputeEntryRatio(&scratch, &a, &pool->field128,
                                      g_fallbackValue); // 0x00607A10
        FloatPair pair = EntryReciprocal(ratio);       // 0x006B2880
        entry->field0C = pair.x;                       // +0x0C
        entry->field10 = pair.y;                       // +0x10
    }
    pool->field134 = entry;
    pool->field13C = mode;
}
}
