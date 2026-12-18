// ---------------------------------------------------------------------------
// clHudNamcamActionScribbleMustache.h - NamCam scribble/mustache action
//
// RTTI class, vtable 0x009DA4C8. The action drives a HUD effect through an
// owner object at +0x10 and a per-effect index at +0x14; +0x18 is the state.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/audio/audio.h"

namespace mkdx {

// Invoke one virtual slot of a guest object with one or two stack arguments.
uint32_t CallVirtual1(void *object, uint32_t slotOffset, uint32_t argument);
uint32_t CallVirtual2(void *object, uint32_t slotOffset, uint32_t a, uint32_t b);

class clHudNamcamActionScribbleMustache {
public:
    void Init(void *owner, uint32_t index);         // 0x006AB370, ret 8
    void Update();                                 // 0x006AB3E0 (vslot2)
    void UpdateNext();                             // 0x006AB430 (vslot3)
    bool IsDone();                                 // 0x006AB490 (vslot5)

    uint32_t vtable;                                // +0x00 CONFIRMED 0x009DA4C8
    uint8_t reserved04[0xC];                         // +0x04..0x10
    uint32_t field10;                              // +0x10 CONFIRMED owner object
    uint32_t field14;                              // +0x14 CONFIRMED effect index
    uint32_t field18;                              // +0x18 CONFIRMED state (1 running, 2/3 done-ish)
};

} // namespace mkdx
