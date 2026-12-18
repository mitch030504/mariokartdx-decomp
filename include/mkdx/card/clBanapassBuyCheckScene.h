// ---------------------------------------------------------------------------
// clBanapassBuyCheckScene.h - Banapass "buy card" check scene
// (vtable 0x00A04EBC, 23 slots, base clMenuSceneBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clCardPopup;

struct clBanapassBuyCheckScene : clMenuSceneBase {
    clBanapassBuyCheckScene();       // 0x007D5730 (object passed on the stack)
    ~clBanapassBuyCheckScene();      // 0x007D5800 (vtable slot 0 body)
    void *Release(bool deleteThis);  // 0x007D57D0 (scalar deleting dtor)

    const char *GetString();         // 0x007D56F0 (vtable slot 6)
    bool IsShown();                  // 0x007D59C0 (vtable slot 11)
    void ForwardQuery();             // 0x007D5B70 (vtable slot 19)
    void SetParam(float value);      // 0x007D5A20 (vtable slot 18)
    void PushCardBuyParams();        // 0x007FEE60
    void PushCardBuyParamsAlt();     // 0x007FEF80

    uint8_t popup_text_buffer[16]; // +0x00A4  SSO buffer of the popup text
    uint32_t popup_text_size;     // +0x00B4
    uint32_t popup_text_capacity; // +0x00B8
    uint8_t flag_c0;             // +0x00C0
    uint8_t _reserved_00C1[0x3];  // +0x00C1..0x00C4
    clCardPopup *popup;          // +0x00C4
    uint8_t _reserved_00C8[0xB3C]; // +0x00C8..0x0C04
    uint32_t menu_net;           // +0x0C04
    uint8_t _reserved_0C08[0x488]; // +0x0C08..0x1090
    uint32_t field_1090;         // +0x1090
};

// Scene-manager chain getter (no `this`): [+0x14]->[0x1090].
uint32_t GetSceneField1090();       // 0x007D5E30

void ItemPanelUpdate(void *panel);   // 0x007B3A70  item panel refresh (symbol-map: item_panel_update)
void NotifyStateEnd(void *state);     // 0x007B56C0  latch [eax+0x8C] 1->0 and notify the listener slot 5
