#pragma once
// Item-select popup resource registration (B12-render continuation 3).
#include <stdint.h>
namespace render {
// The popup owner of RegisterItemSelectPopupResources (0x0079B6F0, ESI).
// Only the fields the body reads are named.
struct MsgItemSelect {
    void*    vtable;   // +0x00
    uint8_t  pad04[0x80]; // +0x04
    void*    field84;  // +0x84 record sink (AppendRecord20's EAX)
    uint8_t  pad88[0x04]; // +0x88
    void*    field8C;  // +0x8C record source A
    uint8_t  pad90[0x0C]; // +0x90
    void*    field9C;  // +0x9C record source B
    uint8_t  padA0[0x04]; // +0xA0
    void*    fieldA4;  // +0xA4 record source C
    uint8_t  padA8[0x58]; // +0xA8
    void*    field100; // +0x100 8-byte index table
    uint8_t  pad104[0x18]; // +0x104
    uint32_t field11C; // +0x11C selection state (0/1/2)
    uint8_t  pad120[0x80]; // +0x120
    void*    field1A0; // +0x1A0 popup state object
};
// Inline resource-name strings (char arrays, read from the PE).
extern const char g_itemSelectPopSwtexTypeBack[]; // 0x009FA540 "ITEM_SELECT_POP_SWTEX_TYPE_BACK"
extern const char g_itemSelectPopSwtexTypeFont[]; // 0x009FA560 "ITEM_SELECT_POP_SWTEX_TYPE_FONT"
extern const char g_itemSelectPopSwtexBack[];     // 0x009FA580 "ITEM_SELECT_POP_SWTEX_BACK"
}
