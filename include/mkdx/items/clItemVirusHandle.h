// ---------------------------------------------------------------------------
// clItemVirusHandle.h - clItemVirusHandle (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_virus_handle - base clItemVirus, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D9FA0 (group clItemObsess): clItemObsess constructor. Non-standard
// ABI: EAX = a type id, CL = a flag, stack argument.
void clItemObsessCtor(void *self, int id, int arg, int flag);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);

class clItemVirusHandle : public clItemVirus {
public:
    // 0x006F2ED0 - constructor body (this on the stack, ret 8).
    clItemVirusHandle *Init(int arg);
};

} // namespace mkdx
