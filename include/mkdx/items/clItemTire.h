// ---------------------------------------------------------------------------
// clItemTire.h - clItemTire (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_tire - base clItemFrontFloat, speed +0x1F8 and
//          lifetime +0x1FC.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);
// Default limit read by the constructor (5.0f at 0x0098BE38).
extern float g_itemHandleDefaultLimit; // 0x0098BE38

// 0x006F1040 - constructor body (this on the stack, ret 8). The layout is
// clItemTire in ItemTypes.h.
clItemTire *clItemTireInit(clItemTire *self, int arg);

// 0x006F1100 - slot body; DEFERRED (see REPORT.md).

} // namespace mkdx
