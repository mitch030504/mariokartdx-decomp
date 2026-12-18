// ---------------------------------------------------------------------------
// clSequence.h - the generic sequence object prefix (group clSequence)
//
// The single body in this group (0x0060B390) releases the objects a sequence
// owns at +0x1C/+0x24 and tears down the shared sub-state at [0xEC3834]+4.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern void *g_sequenceContext;         // 0x00EC3834  LIKELY: shared sequence sub-state owner
extern void *g_sequenceSlotTable[];     // 0x00A9C6C8  slot-object table indexed by +0x90

class clSequence {
public:
    void ReleaseOwnedObjects();        // 0x0060B390

    uint8_t pad00[0x1C];                // +0x00..0x1C
    void *field1C;                     // +0x1C
    uint8_t pad20[0x4];                 // +0x20..0x24
    Releasable *field24;               // +0x24
};

} // namespace mkdx
