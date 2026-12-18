// ---------------------------------------------------------------------------
// display_manager.h - the display mode/state singleton.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class DisplayManager {
public:
    DisplayManager();                   // 0x0086CA90

    u8 flag00;                          // +0x00
    u8 pad01[3];
    void *field04;                      // +0x04
    void *field08;                      // +0x08
    void *field0C;                      // +0x0C
    void *field10;                      // +0x10
    void *field14;                      // +0x14
    s32 width;                          // +0x18  (0x280)
    void *field1C;                      // +0x1C
    s32 height;                         // +0x20  (0x1E0)
    void *field24;                      // +0x24
    void *field28;                      // +0x28
    void *field2C;                      // +0x2C
    u8 pad30[4];
    u8 flag34;                          // +0x34
    u8 pad35[3];
    void *field38;                      // +0x38
    void *field3C;                      // +0x3C
    void *field40;                      // +0x40
};

void DisplayManagerInit();              // 0x0086DDF0 (LIKELY name)

} // namespace mkdx
