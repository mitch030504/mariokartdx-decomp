// ---------------------------------------------------------------------------
// alias_of_clDrawLayerInterface.h - container ctor aliased to the draw-layer
// interface by the partitioner (group alias_of_clDrawLayerInterface).
//
// The body 0x00739370 builds an object whose +0x1C member is the same dynamic
// bitset used by clDrawLayerInterface (0x004BA630). No RTTI is proven.
// ---------------------------------------------------------------------------
#pragma once

#include "clDrawLayerInterface.h"

namespace xelib {

class clBitContainer {
public:
    clBitContainer();                         // 0x00739370 (this on the stack)

    u32 field00;                              // +0x00
    u32 field04;                              // +0x04
    u32 field08;                              // +0x08
    u32 field0C;                              // +0x0C
    u32 field10;                              // +0x10
    u32 field14;                              // +0x14
    u32 field18;                              // +0x18
    DynamicBitset bitset;                     // +0x1C
    u8 flag28;                                // +0x28
};

} // namespace xelib
