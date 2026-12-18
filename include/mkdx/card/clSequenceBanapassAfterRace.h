// ---------------------------------------------------------------------------
// clSequenceBanapassAfterRace.h - post-race Banapass sequence
// (vtable 0x009F4AA0, 8 slots, base clSequenceBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSequenceBanapassAfterRace : clSequenceBase {
    void *Release(bool deleteThis);   // 0x00755E30 (vtable slot 0)
    void SaveCardState();             // 0x00756040
    void PushButtonMessage();         // 0x0075E490
    void UpdateMenu();                // 0x00756090 (vtable slot 3)
    void Enter();                     // 0x00755EB0 (symbol map says dtor_delete; the body is the enter path)

    uint32_t child_state_28;           // +0x0028
    uint32_t state_timer_2c;           // +0x002C
    uint32_t reserved_30;             // +0x0030
    uint8_t flag_34;                 // +0x0034
    uint8_t _reserved_0035[0x3];       // +0x0035..0x0038
    uint32_t child_sequence_38;       // +0x0038
    uint32_t requested_state_3c;      // +0x003C
    uint32_t tick_40;                // +0x0040
    uint32_t current_state_44;        // +0x0044
};

// Per-state menu handler table indexed by current_state_44.
extern void (*g_afterRaceHandlerTable[])(clSequenceBanapassAfterRace *); // 0x00A7A438
