// ---------------------------------------------------------------------------
// clGameDemoTask_C10.cpp - demo task C10 from the lift (vtable 0x009BBAB4).
//
// C10 follows the shared demo-task template and adds a scene-effect helper
// (0x00615F70) that Slot15 runs after its state poll. The helper converts the
// polled integer to a float, compares it against the constant at 0x00A18268
// and, when the value is not below it, pushes a transform into the object at
// [[0xEC29CC] entry +0x2570].
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
void *g_demoSceneArg_C10;              // 0x00A95838  LIKELY: argument object for the scene slots
void *g_demoSceneRoot;                 // 0x00EC29CC  "game state" singleton (race-flow.md:116)
float g_demoThreshold;                 // 0x00A18268  float constant compared by the FPU poll
float g_fpuScale;                      // 0x00992668  float constant passed three times
// The "game state" singleton [0x00EC29CC] (race-flow.md:116): a current index
// at +0x04 and an index table at +0x10. Its entries own a 0x740-byte block at
// +0x2570 (the C10 scene object).
struct DemoGameState {
    uint8_t pad00[0x04];               // +0x00
    int32_t currentIndex;             // +0x04
    uint8_t pad08[0x08];               // +0x08
    void *entries[1];                 // +0x10  index table
};
struct DemoGameStateEntry {
    uint8_t pad00[0x2570];             // +0x00
    uint8_t sceneObject[0x740];        // +0x2570
    uint32_t sceneTail;               // +0x72B0 (0x2570 + 0x740 - 4)  cleared by Slot16
};
// 0x0076D8B0 - FPU transform/geometry routine (symbol map), called with the
// scene object, 1, and three copies of g_fpuScale.
void FpuTransformGeometry(void *object, int arg, float x, float y, float z);
// 0x00615EB0 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00615EB0
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C10
// @branches 1
// @indirect 1
clGameDemoTask_C10 *clGameDemoTask_C10::Release(bool deleteThis)
{
    DestroyGameDemoTaskBase(this);     // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x00615EF0 - slot 7: stores +0x50/+0x54, clears +0x38, starts the scene
// object's +0x14 slot with (global, 1); state +0x3C becomes 1.
// @lift 00615EF0
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C10
// @branches 2
// @indirect 1
void clGameDemoTask_C10::Slot7(DemoSceneHandler *sceneHandler, void *second)
{
    handler = sceneHandler;            // +0x50
    if (sceneHandler != nullptr)
        UpdateGameDemoTaskA(this);     // 0x00613DA0 (object in EDI)
    field54 = second;                  // +0x54
    if (second != nullptr)
        UpdateGameDemoTaskB(this);     // 0x00613E10 (object in EDI)
    field38 = 0;                       // +0x38
    handler->object58.SceneSlot5(g_demoSceneArg_C10, 1);  // [0x00A95838], [vtable+0x14]
    state = 1;                         // +0x3C
}
// 0x00615F40 - slot 15: polls the scene object's +0x20 slot, maps 2/4 to
// state 6, then runs the scene-effect helper.
// @lift 00615F40
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C10
// @branches 2
// @indirect 1
void clGameDemoTask_C10::Slot15()
{
    uint8_t result = handler->object58.SceneSlot8(g_demoSceneArg_C10); // [vtable+0x20]
    if (result == 2 || result == 4)
        state = 6;                     // +0x3C
    RefreshSceneEffect();              // 0x00615F70
}
// 0x00615F70 - scene-effect helper (`this` arrives in ESI, custom ABI):
// reads the scene object's +0x30 slot, converts it to float, compares against
// 0x00A18268 (fcomp + fnstsw/test ah,1 - the C0 bit means "below or
// unordered") and, when not below, calls the transform routine on the game
// state's current +0x2570 object; +0x38 is always or-ed with 1 on that path.
// @lift 00615F70
// @this esi   (custom ABI: caller leaves this in esi)
// @class clGameDemoTask_C10
// @branches 3
// @indirect 1
void clGameDemoTask_C10::RefreshSceneEffect()
{
    int32_t value = static_cast<int32_t>(handler->object58.SceneSlot12(g_demoSceneArg_C10)); // [vtable+0x30]
    if (static_cast<float>(value) >= g_demoThreshold) {   // 0x00A18268, FPU compare
        DemoGameState *root = static_cast<DemoGameState *>(g_demoSceneRoot); // 0x00EC29CC
        int32_t index = root->currentIndex;                   // +0x04
        uint8_t *entry = nullptr;
        if (index != -1)
            entry = static_cast<uint8_t *>(root->entries[index]); // +0x10
        // the guest reads [entry+0x2570] with no null check (index -1 gives 0)
        void *sceneObject = *reinterpret_cast<void **>(entry + 0x2570);
        if (sceneObject != nullptr)
            FpuTransformGeometry(sceneObject, 1, g_fpuScale, g_fpuScale, g_fpuScale); // 0x0076D8B0
        field38 |= 1;                  // +0x38
    }
}
// 0x00615FE0 - slot 16: clears the current scene object's 0x700-byte block at
// +0x38 and its +0x738 tail, stops the scene object (+0x14 slot, value 0) and
// sets the flag at +0x18.
// @lift 00615FE0
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C10
// @branches 2
// @indirect 1
void clGameDemoTask_C10::Slot16()
{
    DemoGameState *root = static_cast<DemoGameState *>(g_demoSceneRoot); // 0x00EC29CC
    int32_t index = root->currentIndex;                       // +0x04
    uint8_t *entry = nullptr;
    if (index != -1)
        entry = static_cast<uint8_t *>(root->entries[index]);  // +0x10
    uint8_t *sceneObject = *reinterpret_cast<uint8_t **>(entry + 0x2570); // no null check in the guest
    if (sceneObject != nullptr) {
        memset(sceneObject + 0x38, 0, 0x700);                  // 0x008C6F7E
        *reinterpret_cast<uint32_t *>(sceneObject + 0x738) = 0;
    }
    handler->object58.SceneSlot5(g_demoSceneArg_C10, 0);           // [0x00A95838], [vtable+0x14]
    flag18 = 1;                                              // +0x18
}
}
