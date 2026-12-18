// ---------------------------------------------------------------------------
// clSequenceEventNotice.h - event-notice sequence (selector 8)
//
// RTTI clSequenceEventNotice, vtable 0x009F5510, 8 slots, base clSequenceBase.
// The two bodies here drive the sync object at +0x28 (four 0x14-byte channel
// records; see SequenceNetState).
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clSequenceBase.h"

namespace mkdx {

class clSequenceEventNotice : public clSequenceBase {
public:
    clSequenceEventNotice();           // ctor outside this chunk (vtable 0x009F5510)
    void Update(float dt);             // 0x00762880 (slot 3; base trampoline takes no args)
    void ResetSyncState();             // 0x00762A20
    void *field_28;                    // +0x28 sync/notice object
};

// Vtable init of the object at +0x28. The symbol map calls it
// clNBGPSyncData__vtable_init_007208B0; the target's layout matches
// SequenceNetState's four 0x14-byte channel records.
void InitNBGPSyncData(SequenceNetState *state); // 0x007208B0

// Menu title/tips refresh tail-called by Update (0x00765B50).
void sequence_title_tips_update(clSequenceBase *sequence); // 0x00765B50

// Input-lock predicate (0x006CAF80); the ready flag arrives in EAX (custom ABI).
bool player_input_locked(uint32_t ready);

} // namespace mkdx
