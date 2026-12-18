// ---------------------------------------------------------------------------
// clFrameItemHit.h - clFrameItemHit (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : no mkdx_ struct; fields below come from the lifts.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x00830CA0 (group crt): operator new.
void *GuestNew(unsigned size);
// 0x00402A20 (group crt): constructs the 0x78-byte object allocated by the ctor.
void GuestCtor_402A20(void *object);
// 0x00402CD0 (group crt): destroys that object.
void GuestDtor_402CD0(void *object);
// 0x00402F90 (group crt): registration helper (this in ECX).
void GuestRegister_402F90(void *self, void *object);

class clFrameItemHit : public GuestObject {
public:
    // 0x006B28F0 - constructor body (this in ESI).
    clFrameItemHit *Init();

    // 0x006B2980 - deleting destructor (ret 4).
    clFrameItemHit *Release(bool deleting);

    void *object; // +0x04
    uint32_t field_08; // +0x08
    uint8_t field_10; // +0x10
    uint8_t _reserved_11[0x23]; // +0x11..0x34
    int32_t field_34; // +0x34
};

} // namespace mkdx
