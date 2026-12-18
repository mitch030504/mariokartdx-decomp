// ---------------------------------------------------------------------------
// clCarActItemKinoko.h - clCarActItemKinoko (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : no mkdx_ struct; the symbol map gives class clCarActItemKinoko
//          with vtable 0x009BD5E4.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006367E0 (group clCarActItemReactions): clCarActItemReactions slot 6.
void clCarActItemReactionsSlot6(void *self);

// 0x00636300 (group clCarActItemReactions): clCarActItemReactions
// constructor/initialiser.
void clCarActItemReactionsInit(void *self);

class clCarActItemKinoko : public GuestObject {};

// 0x00633FC0 - slot 6: tail jump into 0x006367E0.
void clCarActItemKinokoSlot6(clCarActItemKinoko *self);

// 0x00634180 - deleting destructor (ret 4).
clCarActItemKinoko *clCarActItemKinokoRelease(clCarActItemKinoko *self,
                                             bool deleting);

} // namespace mkdx
