// ---------------------------------------------------------------------------
// clItemKinokoDrain.h - clItemKinokoDrain (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_kinoko_drain - base clItemPowerUp, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

class clItemKinokoDrain : public clItemPowerUp {
public:
    // 0x006E3F90 - constructor body (this on the stack, ret 8).
    clItemKinokoDrain *Init(int itemParam);

    // Guest vtable +0x44 (slot 17).
    void Slot17();
};

} // namespace mkdx
