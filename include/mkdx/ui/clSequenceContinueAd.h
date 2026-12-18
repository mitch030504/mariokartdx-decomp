// ---------------------------------------------------------------------------
// clSequenceContinueAd.h - continue/ad sequence (group clSequenceContinueAd)
//
// clSequenceBase subclass, RTTI vtable 0x009F536C. This chunk has the
// deleting destructor (0x00761E00), the +0x28 object builder (0x00761EA0) and
// the slot-3 state machine (0x00761F10).
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"
#include "seh_model.h"

namespace mkdx {

void *AllocGuestBlock(uint32_t size);  // 0x00830CA0 - guest operator new
void *fn_007DD810(void *block);        // 0x007DD810 - builds the +0x28 object
void *ComputeNextSelector();          // 0x007BDD30 - scene-finished successor
void FreeMemory(void *block);          // [0x00943480] (operator delete)

} // namespace mkdx
