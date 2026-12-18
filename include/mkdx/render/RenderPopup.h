#pragma once
// Popup title resource registration (B12-render continuation).
#include <stdint.h>
namespace render {
// The object reached through [self+0xC04] in PopupTitleSwtexBack (0x007FD590).
struct PopupOwner {
    uint8_t pad00[0x24]; // +0x00
    void*   field24;    // +0x24 added to 0x44A for the first vtable call
    uint8_t pad28[0x1C]; // +0x28
    void*   sink44;     // +0x44 record sink
    uint8_t pad48[0x0C]; // +0x48
    void*   field54;    // +0x54 object whose +0x40 is added to 0x14
    uint8_t pad58[0x04]; // +0x58
    void*   field5C;    // +0x5C object whose +0x40 is added to 0xC8
};
// The outer object (ESI) of PopupTitleSwtexBack.
struct PopupRenderer {
    uint8_t pad00[0xC04]; // +0x00
    PopupOwner* fieldC04; // +0xC04
};
// Resource name constants pushed as the notify argument.
extern const char g_popupTitleSwtex[];     // 0x009F644C
extern const char g_popupTitleSwtexBack[]; // 0x009F6464
}
