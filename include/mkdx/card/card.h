// ---------------------------------------------------------------------------
// card.h - Banapass card command wrapper.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// One 8-byte command entry: a status word and the slot it belongs to.
struct CardCommandEntry {
    int32_t status;   // +0x00
    int32_t slot;     // +0x04
};

// 0x00601450: execute a reader command and check the entry status.
bool BanapassExecuteCommand(uint32_t index, CardCommandEntry *entries,
                            uint8_t flag);

// bngrw.dll entry points, called through the guest import slots.
extern int (*g_bangRwExecute)();             // 0x00943728
extern void (*g_bangRwNotify)(int, int, int); // 0x00943738
extern uint32_t *g_banapassSession;          // 0x00AAAC3C

void PushErrorRecord(int index, uint32_t value); // 0x006095C0
