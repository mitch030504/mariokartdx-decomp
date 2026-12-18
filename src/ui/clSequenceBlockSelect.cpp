// ---------------------------------------------------------------------------
// clSequenceBlockSelect.cpp - block select sequence (selector 60) from the
// lift, plus the shared menu-scene phase advance (0x00763E30).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x0075E770 - MSVC scalar deleting destructor (slot 0).
// @lift 0075E770
// @this esi   (esi = ecx at entry)
// @class clSequenceBlockSelect
// @branches 2
// @indirect 2
clSequenceBlockSelect *clSequenceBlockSelect::Release(bool deleteThis)
{
    if (field28 != nullptr) {                              // +0x28
        static_cast<Releasable *>(field28)->Release(true); // vtable slot 0
        field28 = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x0075E7F0 - builds the 0x38C-byte object at +0x28 (ctor 0x007D5EB0).
// @lift 0075E7F0
// @this esi   (esi = ecx at entry)
// @class clSequenceBlockSelect
// @branches 1
// @indirect 0
void clSequenceBlockSelect::Init()
{
    void *memory = AllocGuestBlock(0x38C);                  // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructBlockSelectObject(memory)               // 0x007D5EB0
        : nullptr;
}
// 0x0075F320 - releases +0x28 through its vtable and clears it.
// @lift 0075F320
// @this esi   (esi = ecx at entry)
// @class clSequenceBlockSelect
// @branches 1
// @indirect 1
void clSequenceBlockSelect::ReleaseSubObject()
{
    if (field28 != nullptr) {                              // +0x28
        static_cast<Releasable *>(field28)->Release(true); // vtable slot 0
        field28 = nullptr;
    }
}
// 0x00763E30 - shared menu-scene phase advance.
// Phase -1 waits; phase 6 hands over to the successor selector and advances
// (wrapping to -1 when it reaches 6 again); other phases just increment.
// @lift 00763E30
// @this none
// @branches 4
// @indirect 0
void AdvanceMenuScene()
{
    clSceneManager *scene = reinterpret_cast<clSceneManager *>(g_sceneManager);                // 0x00EAEE6C
    if (scene->scenePhase == -1) {                          // +0x10
        if (scene->scenePhase == 6)
            scene->scenePhase = -1;
        else
            ++scene->scenePhase;
        return;
    }
    if (scene->scenePhase != 6)
        return;
    int32_t next = ComputeNextSelector(scene);              // 0x007BDD30
    g_sequenceManager->pendingSelector = next;              // 0x00EAEE58 +0x40
    scene = g_sceneManager;
    if (scene->scenePhase != 6) {
        ++scene->scenePhase;
        return;
    }
    scene->scenePhase = -1;
}
}
