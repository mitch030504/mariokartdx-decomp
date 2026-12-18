// ---------------------------------------------------------------------------
// clGameDemoTask_C13.h - demo task variant C13 (group clGameDemoTask_C13)
// RTTI vtable 0x009BBBF4.
// ---------------------------------------------------------------------------
#pragma once

#include "game_demo_task_base.h"

namespace mkdx {

class clGameDemoTask_C13 : public GameDemoTaskBase {
public:
    void Release(bool deleting);       // 0x00616550 (vtable slot 0)
    void SetHandlers(void *a, void *b); // 0x00616590 (slot 7)
    void CheckState();                 // 0x006165E0 (slot 15)
    void Begin();                      // 0x00616610 (slot 16)
};

} // namespace mkdx
