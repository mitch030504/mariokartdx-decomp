// ---------------------------------------------------------------------------
// clItemHanaMegane.h - clItemHanaMegane (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_hana_megane - base clItemFront, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);
// 0x006D6A30 (group clItemFront): clItemFront destructor body.
void clItemFrontDtor(void *self);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

class clItemHanaMegane : public clItemFront {
public:
    // 0x006E1900 - constructor body (this on the stack, ret 4).
    clItemHanaMegane *Init();

    // 0x006E1990 - deleting destructor (ret 4).
    clItemHanaMegane *Release(bool deleting);
};

} // namespace mkdx
