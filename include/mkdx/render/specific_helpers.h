// ---------------------------------------------------------------------------
// specific_helpers.h - small non-class helpers of the B12 render slice:
// the range record of 0x004BA6B0, the float pair of 0x006B2880 and the pooled
// entry built by 0x006B22D0.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

// Three floats read by 0x004BA6B0 (value at +0x00, low at +0x04, high at +0x08).
struct RangeRecord {
    f32 value;                                // +0x00
    f32 low;                                  // +0x04
    f32 high;                                 // +0x08
};

// Two-float result of 0x006B2880.
struct FloatPair {
    f32 x;                                    // +0x00
    f32 y;                                    // +0x04
};

// 0x18-byte entry allocated by 0x006B22D0.
struct Entry18 {
    f32 *link;                                // +0x00
    f32 field04;                              // +0x04
    f32 field08;                              // +0x08
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    f32 field14;                              // +0x14
};

// The object updated by 0x006B22D0 (this at [ebp+8]).
struct EntryPool {
    u8 pad00[0x128];                          // +0x0000..+0x128
    f32 field128;                             // +0x0128
    f32 field12C;                             // +0x012C
    u8 pad130[0x4];                           // +0x0130
    Entry18 *field134;                        // +0x0134
    u8 pad138[0x4];                           // +0x0138
    u8 field13C;                              // +0x013C
};

RangeRecord *WrapRange(RangeRecord *record);              // 0x004BA6B0
FloatPair EntryReciprocal(f32 value);                      // 0x006B2880
void UpdateEntryPool(EntryPool *pool, u8 mode);            // 0x006B22D0 (this at [ebp+8])

extern const f32 g_altValue;                               // 0x00948D5C
extern const f32 g_fallbackValue;                          // 0x00A8CFE4

} // namespace xelib
