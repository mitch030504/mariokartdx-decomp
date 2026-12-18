// ---------------------------------------------------------------------------
// clGameDemoTask_C06.cpp - demo task C06 from the lift (vtable 0x009BB8E4).
//
// The four bodies are one instance of the shared demo-task template: a
// deleting destructor, a two-argument slot-7 setup, a slot-15 poll that maps
// the scene result 2/4 to state 6, and a slot-16 start that clears the scene
// flag. The scene argument global is 0x00A95824.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
void *g_demoSceneArg_C06;              // 0x00A95824  LIKELY: argument object for the scene slots
// 0x006150A0 - MSVC scalar deleting destructor (slot 0, `ret 4`): installs the
// C06 vtable, runs the base teardown, then frees when the flag's bit 0 is set.
// @lift 006150A0
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C06
// @branches 1
// @indirect 1
clGameDemoTask_C06 *clGameDemoTask_C06::Release(bool deleteThis)
{
    DestroyGameDemoTaskBase(this);     // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x006150E0 - slot 7: stores the scene handler pair at +0x50/+0x54 (running
// the matching base update when each is non-null), clears +0x38 and starts the
// scene object's +0x14 slot with (global, 1); state +0x3C becomes 1.
// @lift 006150E0
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C06
// @branches 2
// @indirect 1
void clGameDemoTask_C06::Slot7(DemoSceneHandler *sceneHandler, void *second)
{
    handler = sceneHandler;            // +0x50
    if (sceneHandler != nullptr)
        UpdateGameDemoTaskA(this);     // 0x00613DA0 (object in EDI)
    field54 = second;                  // +0x54
    if (second != nullptr)
        UpdateGameDemoTaskB(this);     // 0x00613E10 (object in EDI)
    field38 = 0;                       // +0x38
    handler->object58.SceneSlot5(g_demoSceneArg_C06, 1);  // [0x00A95824], [vtable+0x14]
    state = 1;                         // +0x3C
}
// 0x00615130 - slot 15: polls the scene object's +0x20 slot; when it reports
// 2 or 4 the task state becomes 6 (the finished value the phase machine reads).
// @lift 00615130
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C06
// @branches 2
// @indirect 1
void clGameDemoTask_C06::Slot15()
{
    uint8_t result = handler->object58.SceneSlot8(g_demoSceneArg_C06); // [vtable+0x20]
    if (result == 2 || result == 4)
        state = 6;                     // +0x3C
}
// 0x00615160 - slot 16: stops the scene object (+0x14 slot, value 0) and sets
// the flag at +0x18.
// @lift 00615160
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C06
// @branches 0
// @indirect 1
void clGameDemoTask_C06::Slot16()
{
    handler->object58.SceneSlot5(g_demoSceneArg_C06, 0);   // [vtable+0x14]
    flag18 = 1;                        // +0x18
}
}
