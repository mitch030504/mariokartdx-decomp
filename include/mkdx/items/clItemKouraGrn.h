// ---------------------------------------------------------------------------
// clItemKouraGrn.h - clItemKouraGrn (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_koura_grn - base clItemKoura, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006E49D0 (group clItemKoura): clItemKoura constructor. Register ABI at
// the 0x6E583F call site: ESI/ECX = this, EAX = variant, one stack argument.
void clItemKouraCtor(void *self, int variant, int param);

// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

class clItemKouraGrn : public clItemKoura {
public:
    // 0x006E5810 - constructor body (this on the stack, ret 8).
    clItemKouraGrn *Init(int arg);
};

} // namespace mkdx
