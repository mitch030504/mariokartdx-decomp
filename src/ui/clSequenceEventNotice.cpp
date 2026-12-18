// ---------------------------------------------------------------------------
// clSequenceEventNotice.cpp - event-notice sequence (selector 8) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceEventNotice.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x00762880 - slot 3 (Update).
// @lift 00762880
// @this esi   (esi = ecx at entry)
// @class clSequenceEventNotice
// @branches 5
// @indirect 1
void clSequenceEventNotice::Update(float dt)
{
    (void)dt;
    if (flag_04 != 0 && g_demoCancelBlock->cancelFlag != 0)     // +0x04; 0x00EAF4BC+0x1A
        g_sequenceManager->pendingSelector = 5;                // 0x00EAEE58+0x40
    if (flag_04 != 0)                                           // +0x04
        return;
    InitNBGPSyncData(static_cast<SequenceNetState *>(field_28)); // 0x007208B0; +0x28
    uint32_t ready = 0;
    if (g_gameInput->field_0C != 0) {                            // 0x00EAEE60+0x0C
        ready = (g_cameraState->view->flags80 >> 10) & 1;       // [[0x00EC29F4]+0x10]+0x80
    }
    if (player_input_locked(ready))                             // 0x006CAF80, arg in EAX
        g_sequenceManager->pendingSelector = 4;                // 0x00EAEE58+0x40
    this->Slot6();                                             // [vtable+0x18]
    sequence_title_tips_update(this);                          // 0x00765B50 (tail call)
}
// 0x00762A20 - refreshes the +0x28 sync object: the active byte follows the
// network singleton, and the four channel states are cleared. The symbol map
// files it as table_dispatch_00762A20 (pointer-run heuristic), not a real name.
// @lift 00762A20
// @this ecx
// @class clSequenceEventNotice
// @branches 1
void clSequenceEventNotice::ResetSyncState()
{
    SequenceNetState *state = static_cast<SequenceNetState *>(field_28); // +0x28
    state->active = g_network != nullptr ? 1 : 0;              // 0x00EC3750
    if (state->active)
        state->channels[3].tail = g_netOwnSlot;                 // 0x00A7AF18; +0x54
    state->channels[0].state = 0;                                // +0x16
    state->channels[1].state = 0;                                // +0x2A
    state->channels[2].state = 0;                                // +0x3E
    state->channels[3].state = 0;                                // +0x52
}
}
