// ---------------------------------------------------------------------------
// clBaseDemoLoader.h - base demo loader (vtable 0x009BC42C)
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern uint8_t g_demoLoaderFlag;        // 0x00EAD0ED

class clBaseDemoLoader {
public:
    clBaseDemoLoader();                // 0x0061A600
    clBaseDemoLoader *Release(bool deleteThis); // 0x0061A5C0 (slot 0)

    int32_t state;                     // +0x04
    void *scene;                       // +0x08
};

} // namespace mkdx
