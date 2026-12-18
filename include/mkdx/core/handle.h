// ---------------------------------------------------------------------------
// handle.h - generic handle / bitmap lookup (group `handle`).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Process-wide handle registry ([0x00EAD0B0]); only the members touched by
// the reconstructed functions are named.
class CHandleSystem {
public:
    u8 pad00[0x5FB0];
    s32 field5FB0;                       // +0x5FB0  (0xFFFFFFFF = unset)
};

extern CHandleSystem *g_handleSystem;     // 0x00EAD0B0

// A handle: an index (`value`) into a bitmap of `width`-bit words.
class CHandle {
public:
    bool IsBitSet();                    // 0x00405AF0

    u8 pad00[4];                        // +0x00
    u32 value;                          // +0x04
    u32 *bitmap;                        // +0x08
    u32 width;                          // +0x0C
    u8 pad10[8];                        // +0x10
    u8 flag18;                          // +0x18
};

} // namespace mkdx
