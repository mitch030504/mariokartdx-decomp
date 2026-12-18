// ---------------------------------------------------------------------------
// clGameDemoTask_C16.h - one of the 24 clGameDemoTask_Cxx objects
// (group alias_of_clGameDemoTask_C16)
//
// Two tail-call forwarders with the same guard: the byte at +0x44 must be set,
// the state at +0x38 must be 2, and the object at +0x4C must exist.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clGameDemoBaseTask.h"

namespace mkdx {

void RunC16HandlerA(void *object);      // 0x00613600
void RunC16HandlerB(void *object);      // 0x00613640

// The fields at +0x30..+0x88 belong to clGameDemoBaseTask (the C16 object is
// a demo task); this class only adds the C16-specific methods.
class clGameDemoTask_C16 : public clGameDemoBaseTask {
public:
    clGameDemoTask_C16 *Release(bool deleteThis);  // 0x00617440 (slot 0, vtable 0x009BBE04)
    void Slot8();                                  // 0x00617620
    void Slot9();                                  // 0x00617650
    void Slot10();                                 // 0x00617680
    void RunHandlerA();                // 0x006120C0
    void RunHandlerB();                // 0x006120E0
};

} // namespace mkdx
