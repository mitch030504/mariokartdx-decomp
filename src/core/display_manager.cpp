// display_manager.cpp - see include/mkdx/core/display_manager.h.
#include "mkdx/core/display_manager.h"
namespace mkdx {
// 0x0086CA90 - constructor: clears the state block, sets the 640x480 default
// extent and initialises the display backend. `this` arrives in ESI.
// @lift 0086CA90
// @this esi
// @class DisplayManager
// @branches 0
// @indirect 0
// @extra 0x00 (the flag store is `[esi] = al`, with no explicit +0 offset)
DisplayManager::DisplayManager()
{
    flag00 = 0;
    field04 = nullptr;
    field08 = nullptr;
    field0C = nullptr;
    field10 = nullptr;
    field14 = nullptr;
    width = 0x280;
    height = 0x1E0;
    field1C = (void *)0xFFFFFFFF;
    field24 = (void *)0xFFFFFFFF;
    field28 = nullptr;
    field2C = (void *)0xFFFFFFFF;
    flag34 = 0;
    field38 = nullptr;
    field3C = nullptr;
    field40 = nullptr;
    DisplayManagerInit();               // 0x0086DDF0
}
}
