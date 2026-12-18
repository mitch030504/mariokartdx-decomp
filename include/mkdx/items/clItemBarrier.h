// ---------------------------------------------------------------------------
// clItemBarrier.h - clItemBarrier (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_barrier - base clItemBase.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);
// 0x0068B9F0 (group clItemManager): releases one ref-counted sub-object.
void ItemManagerHelper_68B9F0(void *object);

class clItemBarrier : public clItemBase {
public:
    // 0x006D28C0 - destructor body (this in ECX).

    // 0x006D2890 - deleting destructor (ret 4).
    clItemBarrier *Release(bool deleting);

    // Guest vtable +0xA0 (slot 40).
    void Slot40(int arg);
};

// 0x006D28C0 - destructor body.
void clItemBarrierDestroy(clItemBarrier *self);

} // namespace mkdx
