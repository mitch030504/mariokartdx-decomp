// ---------------------------------------------------------------------------
// clItemKouraGld.h - clItemKouraGld (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_koura_gld - base clItemKouraBomb, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006E49D0 (group clItemKoura): clItemKoura constructor. Register ABI at
// the call site: ESI/ECX = this, EAX = variant, one stack argument.
void clItemKouraCtor(void *self, int variant, int param);

// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

// 0x005E3940 (group crt): releases the object stored in the effect pointer.
void EffectObjectRelease(void *object);

// 0x006D6F10 (group clItemFront): front-item helper called by the slot.
void clItemFrontHelper_6D6F10(void *self);

// Per-class blast radius constant (0x00A18528).
extern float g_itemKouraGldBlastRadius; // 0x00A18528

class clItemKouraGld : public clItemKouraBomb {
public:
    // 0x006E6810 - constructor body (this on the stack, ret 8).
    clItemKouraGld *Init(int arg);

    // Guest vtable +0xAC (slot 43).
    void Slot43();
};

} // namespace mkdx
