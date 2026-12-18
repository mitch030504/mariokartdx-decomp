// ---------------------------------------------------------------------------
// clNetGameInput.h - per-player network input source
//
// RTTI clNetGameInput, vtable 0x009EDD98, 6 slots, base clGameInputBase.
// The object is 0x10 bytes: base (+0x00) plus the per-player table index at
// +0x0C. The six vtable getters all index the same JVS snapshot table:
//     [[0x00EC2A40]] + player_index * 0x1C + 0x2A8 ...
// (full-1141 corpus note on clNetGameInput; input-steering.md).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/game/input/clGameInputBase.h"

namespace mkdx {

// One 0x1C-byte per-player record of the JVS snapshot block. The record base
// is snapshot + 0x2A8; the field order follows the offsets the getters read.
// Which analog channel is steering/accelerator/brake is LIKELY (channel order
// from input-steering.md) but not proven for this table.
struct JvsPlayerInput {
    float analog_00;        // +0x00  (absolute +0x2A8)
    float analog_04;        // +0x04  (absolute +0x2AC)
    float analog_08;        // +0x08  (absolute +0x2B0)
    uint8_t switch_0C;      // +0x0C  (absolute +0x2B4)
    uint8_t switch_0D;      // +0x0D  (absolute +0x2B5)
    uint8_t pad_0E[0x0E];    // +0x0E..0x1C
};

// Snapshot block pointed to by [0x00EC2A40]; player records start at +0x2A8.
// The number of players is not established; the JVS analog record documents
// eight channels, so eight records are modelled.
struct JvsSnapshotBlock {
    uint8_t pad_0000[0x2A8];
    JvsPlayerInput players[8]; // +0x2A8, stride 0x1C
};

extern JvsSnapshotBlock *g_jvsSnapshot; // 0x00EC2A40

class clNetGameInput : public clGameInputBase {
public:
    float GetAnalog0();   // 0x00716510  (snapshot +0x2A8)
    float GetAnalog1();   // 0x00716530  (snapshot +0x2AC)
    float GetAnalog2();   // 0x00716550  (snapshot +0x2B0)
    uint8_t GetSwitch0(); // 0x00716590  (snapshot +0x2B4)
    uint8_t GetSwitch1(); // 0x00716570  (snapshot +0x2B5)

    int32_t player_index; // +0x0C
};

} // namespace mkdx
