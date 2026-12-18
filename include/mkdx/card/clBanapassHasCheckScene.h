// ---------------------------------------------------------------------------
// clBanapassHasCheckScene.h - Banapass "has card" check scene
// (vtable 0x00A04F74, 23 slots, base clMenuSceneBase).
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/card/Common.h"
struct clCardPopup;
struct clBanapassHasCheckScene : clMenuSceneBase {
    clBanapassHasCheckScene();        // 0x007D5C30 (object passed on the stack)
    ~clBanapassHasCheckScene();       // 0x007D5D00 (vtable slot 0 body)
    void *Release(bool deleteThis);   // 0x007D5CD0 (scalar deleting dtor)

    const char *GetString();          // 0x007D5BF0 (vtable slot 6)
    bool IsShown();                   // 0x007D5DF0 (vtable slot 11)
    void SetParam(float value);       // 0x007D5E40 (vtable slot 18)
    void ForwardQuery();              // 0x007D5E60 (vtable slot 19)

    uint8_t popup_text_buffer[16]; // +0x00A4  SSO buffer of the popup text
    uint32_t popup_text_size;     // +0x00B4
    uint32_t popup_text_capacity; // +0x00B8
    clCardPopup *popup;          // +0x00C0
};
// Popup object created by the scene constructor (0x00790D10, 0x9C bytes) and
// driven only through its vtable: slot 1 releases, slot 2 queries, slot 3
// takes a float parameter, slot 4 is a tail-forwarded query.
struct clCardPopup {
    uint32_t vtable;             // +0x0000
};
clCardPopup *ConstructCardPopup(clCardPopup *self);   // 0x00790D10
bool QueryMenuSceneFlag(void *self, void *sceneField); // 0x007FB6C0
