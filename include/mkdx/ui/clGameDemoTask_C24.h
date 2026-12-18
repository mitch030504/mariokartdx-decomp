// ---------------------------------------------------------------------------
// clGameDemoTask_C24.h - demo task variant C24 (group clGameDemoTask_C24)
// RTTI vtable 0x009BC17C.
// ---------------------------------------------------------------------------
#pragma once

#include "game_demo_task_base.h"

namespace mkdx {

class clGameDemoTask_C24 : public GameDemoTaskBase {
public:
    void Release(bool deleting);       // 0x00619690 (vtable slot 0)
    void SetHandlers(void *a, void *b); // 0x006196D0 (slot 7)
    void CheckState();                 // 0x00619720 (slot 15)
    void Begin();                      // 0x00619750 (slot 16)
};

} // namespace mkdx
