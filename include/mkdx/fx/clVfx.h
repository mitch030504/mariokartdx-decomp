// clVfx.h - fx batch B14-fx continuation (cont-particles), group `clVfx`.
// The clVfx / vfx-draw classes have no corpus entry; only the offsets the
// lifts prove are modelled (marked LIKELY).
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY: 0x34-byte entry of the static type table at 0xA95970 indexed by the
// incoming type id (0..0x184) in 0x00686180.
struct VfxTypeEntry {
    void *object_00;            // +0x0
    uint8_t _reserved_04[0x04];  // +0x4..0x8
    float value_08;            // +0x8
    float value_0C;            // +0xC
    uint8_t _reserved_10[0x11];  // +0x10..0x21
    uint8_t flag_21;           // +0x21
    uint8_t _reserved_22[0x2];   // +0x22..0x24
    uint32_t value_24;         // +0x24
    uint8_t _reserved_28[0x0];   // +0x28
    uint8_t flag_28;           // +0x28
};

// LIKELY: draw-node object created by 0x005E5AB0 and filled by 0x00686180.
struct VfxDrawNode {
    void *owner_00;            // +0x0 object with the bitset at +0x48
    uint8_t _reserved_04[0x5];   // +0x4..0x9
    uint8_t flag_09;           // +0x9
    uint8_t _reserved_0A[0x56];  // +0xA..0x60
    float field_60;            // +0x60
    float field_64;            // +0x64
    uint32_t field_68;         // +0x68
};

// LIKELY: the object behind VfxDrawNode::owner_00: a bitset array + count.
struct VfxDrawBitset {
    uint8_t _reserved_00[0x48];  // +0x0..0x48
    uint32_t *array_48;         // +0x48
    uint32_t count_4C;         // +0x4C
};

// LIKELY: destination record written by 0x00686180 (EDI at entry).
struct VfxCreateResult {
    int32_t value_00;  // +0x0
    float value_04;    // +0x4
    void *node_08;     // +0x8
};

void clVfx__create_00686180(uint32_t typeId, void *manager, uint32_t arg,
                            float value, VfxCreateResult *out);  // 00686180

} // namespace mkdx::fx
