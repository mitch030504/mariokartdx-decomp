// ---------------------------------------------------------------------------
// clItemBumper.h - clItemBumper (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_bumper - base clItemPut, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// Global read by the bumper effect setup (float at 0x00992668).
extern float g_itemEffectScale; // 0x00992668

class clItemBumper : public clItemPut {
public:
    // 0x006E4580 - ret 8; the two incoming arguments are never read.
    void Dispatch(int arg0, int arg1);
};

// 0x006DD3F0 - forwards the constant 0xF to the clItemPut state dispatcher.
void DispatchPutStateF();

// 0x006D9020 (group network in the partition): state dispatcher driven by
// clItemPut::put_state (+0x1C0); the symbol map's network label is a vote, not
// an RTTI result.
void ItemPutStateDispatch(int state);

// 0x0068C680 (group clItemBananaTrain, not yet reconstructed): effect state
// update. Argument shape taken from this call site (4 stack dwords).
void BananaTrainEffectState(void *effect, int a1, int a2, float a3);

} // namespace mkdx
