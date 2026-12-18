// ---------------------------------------------------------------------------
// clSequenceBanapassBuy.h - Banapass purchase sequence
// (vtable 0x009F4AF4, 8 slots, base clSequenceBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSequenceBanapassBuy : clSequenceBase {
    void *Release(bool deleteThis);   // 0x00758980 (vtable slot 0)
    void SaveCardState();             // 0x00758B10
    void UpdateMenu();                // 0x00758B60 (vtable slot 3)
    void Enter();                     // 0x00758A00 (symbol map says dtor_delete; the body is the enter path)

    uint32_t child_state_28;           // +0x0028
    uint32_t state_timer_2c;           // +0x002C
    uint8_t phase_30;                // +0x0030
    uint8_t _reserved_0031[0x3];       // +0x0031..0x0034
    uint32_t check_scene_34;          // +0x0034  owned clBanapassBuyCheckScene*
    uint32_t frame_counter_38;        // +0x0038
    uint32_t state_id_3c;             // +0x003C
};

// Per-state menu handler table indexed by state_id_3c.
extern void (*g_buyHandlerTable[])(clSequenceBanapassBuy *); // 0x00A7A3E0
