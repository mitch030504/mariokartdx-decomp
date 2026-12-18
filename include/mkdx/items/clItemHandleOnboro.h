// ---------------------------------------------------------------------------
// clItemHandleOnboro.h - clItemHandleOnboro (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_handle_onboro - base clItemHandle, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);

// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

// Default limit read by the handle constructors (5.0f at 0x0098BE38).
extern float g_itemHandleDefaultLimit; // 0x0098BE38

class clItemHandleOnboro : public clItemHandle {
public:
    // 0x006E1B50 - constructor body (this on the stack, ret 4; no other argument).
    clItemHandleOnboro *Init();
};

} // namespace mkdx
