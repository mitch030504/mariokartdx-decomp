// ---------------------------------------------------------------------------
// clGameDemoTask_C25.cpp - demo task C25 from the lift (vtable 0x009BC1C4).
//
// Same template as C06 (see clGameDemoTask_C06.cpp); the scene argument
// global is 0x00A95884.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
void *g_demoSceneArg_C25;              // 0x00A95884  LIKELY: argument object for the scene slots
// 0x00619770 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00619770
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C25
// @branches 1
// @indirect 1
clGameDemoTask_C25 *clGameDemoTask_C25::Release(bool deleteThis)
{
    DestroyGameDemoTaskBase(this);     // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x006197B0 - slot 7: stores +0x50/+0x54, clears +0x38, starts the scene
// object's +0x14 slot with (global, 1); state +0x3C becomes 1.
// @lift 006197B0
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C25
// @branches 2
// @indirect 1
void clGameDemoTask_C25::Slot7(DemoSceneHandler *sceneHandler, void *second)
{
    handler = sceneHandler;            // +0x50
    if (sceneHandler != nullptr)
        UpdateGameDemoTaskA(this);     // 0x00613DA0 (object in EDI)
    field54 = second;                  // +0x54
    if (second != nullptr)
        UpdateGameDemoTaskB(this);     // 0x00613E10 (object in EDI)
    field38 = 0;                       // +0x38
    handler->object58.SceneSlot5(g_demoSceneArg_C25, 1);  // [0x00A95884], [vtable+0x14]
    state = 1;                         // +0x3C
}
// 0x00619800 - slot 15: polls the scene object's +0x20 slot; result 2 or 4
// sets state 6.
// @lift 00619800
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C25
// @branches 2
// @indirect 1
void clGameDemoTask_C25::Slot15()
{
    uint8_t result = handler->object58.SceneSlot8(g_demoSceneArg_C25); // [vtable+0x20]
    if (result == 2 || result == 4)
        state = 6;                     // +0x3C
}
// 0x00619830 - slot 16: stops the scene object (+0x14 slot, value 0) and sets
// the flag at +0x18.
// @lift 00619830
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C25
// @branches 0
// @indirect 1
void clGameDemoTask_C25::Slot16()
{
    handler->object58.SceneSlot5(g_demoSceneArg_C25, 0);   // [vtable+0x14]
    flag18 = 1;                        // +0x18
}
}
