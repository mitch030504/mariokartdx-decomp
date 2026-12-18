// ---------------------------------------------------------------------------
// clItemRabbitEar.h - clItemRabbitEar (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_rabbit_ear - base clItemFront, no own storage.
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

class clItemRabbitEar : public clItemFront {
public:
    // 0x006EC400 - constructor body (this on the stack, ret 4).
    clItemRabbitEar *Init();

    // 0x006EC490 - deleting destructor (ret 4).
    clItemRabbitEar *Release(bool deleting);

    // 0x006EC4D0 - slot: CHandle init at +0x148 then +0xBC(3,1,1) (ret 8).
    void SlotHandle();
};

} // namespace mkdx
