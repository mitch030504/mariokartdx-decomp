// ---------------------------------------------------------------------------
// clItemKouraKuppa.h - clItemKouraKuppa (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_koura_kuppa - base clItemKoura, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006E49D0 (group clItemKoura): clItemKoura constructor. Register ABI at
// the call site: ESI/ECX = this, EAX = variant, one stack argument.
void clItemKouraCtor(void *self, int variant, int param);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);
// 0x006D6F10 (group clItemFront): front-item helper.
void clItemFrontHelper_6D6F10(void *self);

class clItemKouraKuppa : public clItemKoura {
public:
    // 0x006E7C30 - constructor body (this on the stack, ret 8).
    clItemKouraKuppa *Init(int arg);

    // 0x006E7D10 - slot: front helper, +0x124(variant_id), CHandle init.
    void SlotUpdate();

    // 0x006E7D50 - hit handler (2 stack args, ret 8).
    void Hit(void *other, void *ownerArg);
};

} // namespace mkdx
