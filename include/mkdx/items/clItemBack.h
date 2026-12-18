// ---------------------------------------------------------------------------
// clItemBack.h - clItemBack (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_back - base clItemFront, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6A30 (group clItemFront): clItemFront destructor body.
void clItemFrontDtor(void *self);

// 0x006D80F0 - slot body; DEFERRED (long, see REPORT.md).

// 0x006D8290 - destructor body: installs the vtables, tail-calls the front
// destructor.
void clItemBackDestroy(clItemBack *self);

// 0x006E67D0 - deleting destructor (ret 4).
clItemBack *clItemBackRelease(clItemBack *self, bool deleting);

} // namespace mkdx
