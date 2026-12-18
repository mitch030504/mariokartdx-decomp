// ---------------------------------------------------------------------------
// clItemVirus.h - clItemVirus (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_virus - base clItemObsess, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006DA100 (group clItemObsess): clItemObsess destructor body.
void clItemObsessDtor(void *self);

// 0x006F2900 - destructor body: installs the vtables, tail-calls the obsess
// destructor.
void clItemVirusDestroy(clItemVirus *self);

// 0x006F2E50 - hit handler (8 stack args); DEFERRED.
void clItemVirusHit(clItemVirus *self, void *a, void *b);

// 0x006F3030 - deleting destructor (ret 4).
clItemVirus *clItemVirusRelease(clItemVirus *self, bool deleting);

} // namespace mkdx
