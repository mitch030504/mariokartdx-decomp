// ---------------------------------------------------------------------------
// clSequenceCloneBattle.cpp - clone-battle sequence (vtable 0x009F4F3C).
//
// The sequence owns no fields; its destructor drops the shared clone-battle
// scene pair [0xEBC650]/[0xEBC654], and slot 7 forwards straight into the
// scene's own slot 7.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x0075F620 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 0075F620
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneBattle
// @branches 1
// @indirect 1
clSequenceCloneBattle *clSequenceCloneBattle::Release(bool deleteThis)
{
    this->~clSequenceCloneBattle();    // 0x0075F650
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x0075F650 - destructor body: clears the clone-battle scene pair and drops
// one strong reference; at zero it releases the object and, when both counts
// are zero, frees the shared block. Then restores the base vtable.
// @lift 0075F650
// @this edi   (edi = ecx at entry)
// @class clSequenceCloneBattle
// @branches 5
// @indirect 2
clSequenceCloneBattle::~clSequenceCloneBattle()
{
    SharedBlock *ref = static_cast<SharedBlock *>(g_cloneBattleSceneRef); // 0x00EBC654
    Releasable *object = static_cast<Releasable *>(g_cloneBattleScene);    // 0x00EBC650
    g_cloneBattleScene = nullptr;      // 0x00EBC650
    g_cloneBattleSceneRef = nullptr;    // 0x00EBC654
    if (ref != nullptr) {
        --ref->strongCount;            // +0x00
        if (ref->strongCount == 0) {
            if (object != nullptr)
                object->Release(true); // [vtable+0x00], argument 1
            if (ref->strongCount == 0 && ref->weakCount == 0) { // +0x00/+0x04
                --g_liveBlockCount;    // 0x00EAF02C
                ::operator delete(ref); // [0x00943480]
            }
        }
    }
}
// 0x0075F6F0 - tail jump: loads the global clone-battle scene and jumps to its
// vtable slot 7 (+0x1C). No return value of its own.
// @lift 0075F6F0
// @this none
// @class clSequenceCloneBattle
// @branches 0
// @indirect 1
void clSequenceCloneBattle::ForwardToScene()
{
    CallVtableSlot(g_cloneBattleScene, 7); // 0x00EBC650, [vtable+0x1C]
}
}
