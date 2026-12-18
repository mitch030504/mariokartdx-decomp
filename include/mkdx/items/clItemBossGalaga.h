// ---------------------------------------------------------------------------
// clItemBossGalaga.h - clItemBossGalaga (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_boss_galaga - base clItemFront, no own storage.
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
// 0x006D6F10 (group clItemFront): front-item helper.
void clItemFrontHelper_6D6F10(void *self);
// 0x006D7AD0 (group clItemBase): per-item collision callback setup.
void clItemCollisionSetup(void *self, void *other, void *info);

class clItemBossGalaga : public clItemFront {
public:
    // 0x006DD2B0 - constructor body (this on the stack, ret 4).
    clItemBossGalaga *Init();

    // 0x006DD340 - deleting destructor (ret 4).
    clItemBossGalaga *Release(bool deleting);

    // 0x006DD380 - slot: front helper then virtual +0x124(0xD).
    void SlotUpdate();

    // 0x006EC500 - collision hit handler (2 stack args, ret 8).
    void Hit(void *other, void *info);
};

} // namespace mkdx
