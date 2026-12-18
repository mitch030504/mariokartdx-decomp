// ---------------------------------------------------------------------------
// clItemTaraiGld.h - clItemTaraiGld (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_tarai_gld - base clItemTarai, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006ED630 (group clItemTarai): clItemTarai constructor.
void clItemTaraiCtor(void *self);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

class clItemTaraiGld : public clItemTarai {
public:
    // 0x006EE8E0 - constructor body (this on the stack, ret 4).
    clItemTaraiGld *Init();
};

} // namespace mkdx
