// ---------------------------------------------------------------------------
// clCarActItemTeresa.h - clCarActItemTeresa (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : no mkdx_ struct; the symbol map gives class clCarActItemTeresa.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x00636300 (group clCarActItemReactions): clCarActItemReactions
// constructor/initialiser.
void clCarActItemReactionsInit(void *self);

class clCarActItemTeresa : public GuestObject {};

// 0x00637E80 - deleting destructor (ret 4).
clCarActItemTeresa *clCarActItemTeresaRelease(clCarActItemTeresa *self,
                                             bool deleting);

// 0x0065D5C0 - slot body; DEFERRED (see REPORT.md).

} // namespace mkdx
