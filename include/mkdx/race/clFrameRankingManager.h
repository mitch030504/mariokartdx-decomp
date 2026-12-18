// ---------------------------------------------------------------------------
// clFrameRankingManager.h - frame ranking manager (vtable 0x009DAAC8).
// cont-ai fragment: only the vtable-init/release function is reconstructed.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

class clFrameRankingManager {
public:
    void Init();                        // 0x006B3080

    void *vtable;                       // +0x00
    uint8_t pad_0004[0x4];               // +0x04
    Releasable *objects[6];              // +0x08
};

} // namespace mkdx
