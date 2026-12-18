// ---------------------------------------------------------------------------
// clAttractGameDemoLoader.cpp - attract game-demo loader
// (vtable 0x009BC35C, base 0x009BC42C).
//
// Reconstructed in chunk 3: the deleting destructor and six small slots.
// The 0x006055F0 / 0x0060CA10 / 0x0060CAA0 / 0x00611790 constructors and the
// large slots 3/8 are recorded as deferred in REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clDemoLoaders.h"
namespace mkdx {
void *g_demoSceneRoot;                 // 0x00EC29CC (defined here for the module)
void *g_demoLoaderObjectA;             // 0x00EAF4CC
void *g_demoLoaderObjectB;             // 0x00EAF4D0
int32_t g_menuExitCounter;            // 0x00EB8FE0
uint32_t g_spriteInitFlag;             // 0x00EC3858
void *g_spriteInitOwner;               // 0x00EC3860
void *g_demoLoaderOwner;               // 0x00EAEEB4
void *g_testModeMenuOwner;             // 0x00EAD0C8
void ConstructGameDemoScene();        // 0x006055F0 (also 0x00619E80's target)
void DestroyGameDemoScene(void *scene); // 0x0060CAA0
void DestroyLoaderParts();            // 0x00619EF0
void ReleaseDemoScenePart(void *object); // 0x00611790
void InitSpriteSystem(void *table);   // 0x008C6AED (table pushed)
void CreateDemoSprite(void *owner, int a, void *b, int c); // 0x00868D60
extern void *g_attractHandlerTable[]; // 0x00A91AFC
// 0x00619DD0 - MSVC scalar deleting destructor (slot 0, `ret 4`): installs
// the game-loader vtable, destroys its parts, drops the shared scene object,
// restores the base vtable and the demo flag, then frees on request.
// @lift 00619DD0
// @this esi   (esi = ecx at entry)
// @class clAttractGameDemoLoader
// @branches 2
// @indirect 2
clAttractGameDemoLoader *clAttractGameDemoLoader::Release(bool deleteThis)
{
    DestroyLoaderParts();             // 0x00619EF0
    if (g_demoSceneRoot != nullptr) {  // 0x00EC29CC
        void *scene = g_demoSceneRoot;
        DestroyGameDemoScene(scene);  // 0x0060CAA0
        --g_liveBlockCount;           // 0x00EAF02C
        ::operator delete(scene);     // [0x00943480]
        g_demoSceneRoot = nullptr;    // 0x00EC29CC
    }
    scene = nullptr;                  // +0x08
    g_demoLoaderFlag = 0;             // 0x00EAD0ED
    if (deleteThis & 1) {
        --g_liveBlockCount;           // 0x00EAF02C
        ::operator delete(this);      // [0x00943480]
    }
    return this;
}
// 0x00619E80 - makes sure the shared scene exists, stores it at +0x08 and
// forces the state at +0x04 to 1.
// @lift 00619E80
// @this esi   (esi = ecx at entry)
// @class clAttractGameDemoLoader
// @branches 2
// @indirect 0
void clAttractGameDemoLoader::Activate()
{
    if (g_demoSceneRoot == nullptr)    // 0x00EC29CC
        ConstructGameDemoScene();     // 0x006055F0
    scene = g_demoSceneRoot;          // +0x08
    if (state != 1)                   // +0x04
        state = 1;                    // +0x04
}
// 0x00619EB0 - slot 2: calls the loader's own slot 8, then resets the scene
// counters and releases its +0x08 part; state becomes 2.
// @lift 00619EB0
// @this esi   (esi = ecx at entry)
// @class clAttractGameDemoLoader
// @branches 1
// @indirect 1
bool clAttractGameDemoLoader::Slot2()
{
    CallVtableSlot(this, 8);           // own [vtable+0x20]
    DemoLoaderScene *object = static_cast<DemoLoaderScene *>(scene); // +0x08
    object->field44 = 0;              // +0x44
    object->field40 = 0;              // +0x40
    ReleaseDemoScenePart(*reinterpret_cast<void **>(
        reinterpret_cast<uint8_t *>(object) + 0x08)); // 0x00611790
    object->field00 = 2;              // +0x00
    if (state != 2)                   // +0x04
        state = 2;                    // +0x04
    return true;
}
// 0x00619F80 - slot 4: one-time sprite-system init, creates the demo sprite,
// marks the scene and the global demo flag, state becomes 4.
// @lift 00619F80
// @this edi   (edi = ecx at entry)
// @class clAttractGameDemoLoader
// @branches 2
// @indirect 0
bool clAttractGameDemoLoader::Slot4()
{
    if ((g_spriteInitFlag & 1) == 0) { // 0x00EC3858
        g_spriteInitFlag |= 1;        // 0x00EC3858
        g_spriteInitOwner = nullptr;   // 0x00EC3860
        InitSpriteSystem(reinterpret_cast<void *>(0x00942600)); // 0x008C6AED
    }
    CreateDemoSprite(g_spriteInitOwner, 3,
                     reinterpret_cast<void *>(0x009BC338), 0x1C); // 0x00868D60
    DemoLoaderScene *object = static_cast<DemoLoaderScene *>(scene); // +0x08
    *reinterpret_cast<uint8_t *>(reinterpret_cast<uint8_t *>(object) + 0x44) = 1; // +0x44
    g_demoLoaderFlag = 1;             // 0x00EAD0ED
    if (state != 4)                   // +0x04
        state = 4;                    // +0x04
    return true;
}
// 0x0061A100 - slot 9: releases the two global demo objects.
// @lift 0061A100
// @this none
// @class clAttractGameDemoLoader
// @branches 2
// @indirect 2
void clAttractGameDemoLoader::Slot9()
{
    if (g_demoLoaderObjectA != nullptr) { // 0x00EAF4CC
        --g_liveBlockCount;           // 0x00EAF02C
        ::operator delete(g_demoLoaderObjectA); // [0x00943480]
        g_demoLoaderObjectA = nullptr; // 0x00EAF4CC
    }
    if (g_demoLoaderObjectB != nullptr) { // 0x00EAF4D0
        --g_liveBlockCount;           // 0x00EAF02C
        ::operator delete(g_demoLoaderObjectB); // [0x00943480]
        g_demoLoaderObjectB = nullptr; // 0x00EAF4D0
    }
}
// 0x0061A150 - slot 11: clears the menu exit counter and reports false
// (the stack argument is ignored).
// @lift 0061A150
// @this none
// @class clAttractGameDemoLoader
// @branches 0
// @indirect 0
bool clAttractGameDemoLoader::Slot11(uint32_t arg)
{
    (void)arg;
    g_menuExitCounter = 0;            // 0x00EB8FE0
    return false;
}
// 0x0061A160 - slot 12: when the game state is in mode 8 sets 0xD at
// [+0x10]+0x1C and [+0x14]+0x1C and returns true; otherwise dispatches the
// table entry for the current mode with the float argument and, when it
// reports true, advances the mode counter up to 10.
// @lift 0061A160
// @this none   (the incoming ecx is overwritten with the game state)
// @class clAttractGameDemoLoader
// @branches 3
// @indirect 1
bool clAttractGameDemoLoader::Slot12(float value)
{
    uint8_t *gameState = static_cast<uint8_t *>(g_demoSceneRoot); // 0x00EC29CC
    int32_t mode = *reinterpret_cast<int32_t *>(gameState);        // +0x00
    if (mode == 8) {
        *reinterpret_cast<int32_t *>(
            *reinterpret_cast<uint8_t **>(gameState + 0x10) + 0x1C) = 0xD; // [+0x10]+0x1C
        *reinterpret_cast<int32_t *>(
            *reinterpret_cast<uint8_t **>(gameState + 0x14) + 0x1C) = 0xD; // [+0x14]+0x1C
        return true;
    }
    typedef bool (*ModeHandler)(void *, float);
    ModeHandler handler = reinterpret_cast<ModeHandler>(g_attractHandlerTable[mode]); // 0x00A91AFC
    if (handler(gameState, value)) {
        int32_t count = *reinterpret_cast<int32_t *>(gameState);   // +0x00
        if (count < 0xA)
            *reinterpret_cast<int32_t *>(gameState) = count + 1;
    }
    return false;
}
// 0x0061A610 - returns true when the state at +0x04 is 3.
// @lift 0061A610
// @this ecx
// @class clAttractGameDemoLoader
// @branches 0
// @indirect 0
bool clAttractGameDemoLoader::IsState3()
{
    return state == 3;                // +0x04
}
// 0x0061A620 - returns true when the state at +0x04 is 5.
// @lift 0061A620
// @this ecx
// @class clAttractGameDemoLoader
// @branches 0
// @indirect 0
bool clAttractGameDemoLoader::IsState5()
{
    return state == 5;                // +0x04
}
}
