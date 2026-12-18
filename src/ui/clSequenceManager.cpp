// ---------------------------------------------------------------------------
// clSequenceManager.cpp - sequence-manager members of B19-ui, from the lift.
//
// Every function carries the guest VA it was reconstructed from in `@lift`.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// Bodies outside this batch (constructor, factory, ChangeSequence) are not
// defined here; the header declares them so signatures stay real.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
using xelib::clTaskBase;
using xelib::clTaskManagerEntry;
// Default name assigned to an unnamed task (literal at 0x009F48D0; the bytes
// in the image start with "f:\workspace\rom", i.e. a build-machine path).
const char kDefaultTaskName[] = "f:\\workspace\\rom";
// ===========================================================================
// xelib::clTaskBase
// ===========================================================================
// 0x00754F20 - vtable slot 6. Lazily initialises the name and returns the
// character pointer (SSO buffer or heap block).
// @lift 00754F20
// @this edi   (edi = ecx at entry)
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x2C,0x30 (TaskName::assign / TaskName::c_str internals)
// @extra 0x1C (the lift addresses the member with lea, not rd/wr)
const char *clTaskBase::Name()
{
    if (taskName.empty())
        taskName.assign(kDefaultTaskName);
    return taskName.c_str();
}
// ===========================================================================
// clSequenceManager
// ===========================================================================
// 0x00755010 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00755010
// @this ecx
// @class clSequenceManager
// @branches 1
// @indirect 1
clSequenceManager *clSequenceManager::Release(bool deleteThis)
{
    this->~clSequenceManager();
    if (deleteThis & 1) {
        --g_liveBlockCount;                         // 0x00EAF02C
        ::operator delete(this);                    // [0x00943480]
    }
    return this;
}
// 0x00755040 - destructor body. Tears the sequence object down first, then the
// manager singletons created alongside it, then the base task node.
// @lift 00755040
// @this edi   (edi = ecx at entry)
// @class clSequenceManager
// @branches 11
// @indirect 5
// @delegated 0x2C,0x30 (TaskName::reset)
clSequenceManager::~clSequenceManager()
{
    if (sequence != nullptr) {
        sequence->Leave();          // clSequenceBase vtable +0x08
        delete sequence;            // clSequenceBase vtable +0x00 (arg 1)
    }
    sequence = nullptr;

    if (g_sequenceResource != nullptr) {                       // 0x00EAF014
        DestroySequenceResource(
            static_cast<SequenceResource *>(g_sequenceResource)); // 0x00755CD0
        g_sequenceResource = nullptr;
    }

    if (g_networkOwner != nullptr) {                           // 0x00EAEE78
        ReleaseNetworkOwner(g_networkOwner);                  // 0x007BAA80
        if (g_networkOwner != nullptr) {
            ReleaseNetworkOwner(g_networkOwner);              // 0x007BAA80 again
            --g_liveBlockCount;
            ::operator delete(g_networkOwner);
            g_networkOwner = nullptr;
        }
    }

    ReleaseCloneBattleScene();                                // 0x0075F860

    if (g_sceneManager != nullptr) {                           // 0x00EAEE6C
        g_sceneManager->ReleaseResources();                   // 0x007BD8C0
        --g_liveBlockCount;
        ::operator delete(g_sceneManager);
        g_sceneManager = nullptr;
    }

    // Inlined xelib::clTaskBase::~clTaskBase (0x00755119..0x00755186):
    // release the name string, unlink the node from the task list, restore
    // the base vtable.
    if (taskName.hasHeapStorage()) {               // 0x00755119..0x0075512E
        --g_liveBlockCount;
        ::operator delete(taskName.heapData());
    }
    taskName.reset();                              // 0x0075512E..0x0075513C
    clTaskManagerEntry &entry = g_taskManager->listsA[taskType];
    if (entry.head == this)
        entry.head = taskNext;
    if (entry.tail == this)
        entry.tail = taskPrev;
    if (taskPrev != nullptr)
        taskPrev->taskNext = taskNext;
    if (taskNext != nullptr)
        taskNext->taskPrev = taskPrev;
}
// 0x007551A0 - per-frame update (vtable slot 2). Executes the pending
// selector request if there is one, otherwise updates the live sequence.
// @lift 007551A0
// @this esi
// @class clSequenceManager
// @branches 15
// @indirect 2
void clSequenceManager::Update(float deltaTime)
{
    if (pendingSelector != kNoSelector) {
        // Selector pairs sharing one sequence object just exchange ids.
        if ((pendingSelector == static_cast<int32_t>(SequenceId::QRRead3) &&
             selector == SequenceId::QRRead2) ||
            (pendingSelector == static_cast<int32_t>(SequenceId::Matching) &&
             selector == SequenceId::Matching2)) {
            previousSelector = static_cast<int32_t>(selector);
            selector = static_cast<SequenceId>(pendingSelector);
            pendingSelector = kNoSelector;
            return;
        }

        // While the state gate is held, requests for these selectors are
        // dropped (the pending id stays set for a later frame).
        if ((pendingSelector == static_cast<int32_t>(SequenceId::Title) ||
             pendingSelector == static_cast<int32_t>(SequenceId::Matching) ||
             pendingSelector == static_cast<int32_t>(SequenceId::Matching2)) &&
            g_stateGate != nullptr && QueryStateGate(g_stateGate))
            return;

        ChangeSequence(static_cast<SequenceId>(pendingSelector)); // 0x00755C90
        pendingSelector = kNoSelector;
        return;
    }

    // No request pending: throttle the optional slot-5 callback by the
    // network sync counter, then run the current sequence.
    // NOTE: the original does not null-check `sequence` before the slot-5
    // call (0x00755232); that is preserved.
    if (g_netSyncFlag != 0 && g_netSyncObject != nullptr) {
        int32_t now = QueryNetworkSyncState();       // 0x0071D870
        if (now > 0) {
            if (syncTick > now)
                sequence->Slot5();                   // vtable +0x14
            syncTick = QueryNetworkSyncState();      // second call, same frame
        }
    }

    if (sequence != nullptr)
        sequence->Update(deltaTime);                 // vtable +0x0C
}
// ===========================================================================
// Lifecycle helpers
// ===========================================================================
// 0x00755CD0 - destroy the container at [0x00EAF014] and free it.
// Argument on the stack; no `this`. SEH prologue elided (compiler scaffolding).
// @lift 00755CD0
// @this esi   (esi = [ebp+8]: the resource argument)
// @class SequenceResource
// @branches 1
// @indirect 2
// @extra 0x10 (lea [esi+0x10] is passed to 0x008C69E3)
void DestroySequenceResource(SequenceResource *resource)
{
    if (resource->resourceOwnedObject != nullptr) {
        Releasable *owned = static_cast<Releasable *>(resource->resourceOwnedObject);
        owned->Release(true);                          // vtable slot 0 (arg 1)
        resource->resourceOwnedObject = nullptr;
    }
    DestroySequenceVector(resource->resourceElements, 0x38, 0xA,
                          &DestroySequenceElement);    // 0x008C69E3
    --g_liveBlockCount;
    ::operator delete(resource);
}
// 0x0075F860 - release the clCloneBattleScene singleton ([0x00EBC650] object,
// [0x00EBC654] control block). Strong count zero destroys the object; the
// block is freed when both counts are zero.
// @lift 0075F860
// @this none
// @branches 5
// @indirect 2
void ReleaseCloneBattleScene()
{
    void *object = g_cloneBattleScene;               // 0x00EBC650
    SharedBlock *block = reinterpret_cast<SharedBlock *>(g_cloneBattleSceneRef);      // 0x00EBC654
    g_cloneBattleScene = nullptr;
    g_cloneBattleSceneRef = nullptr;

    if (block == nullptr)
        return;
    if (--block->strongCount != 0)
        return;
    if (object != nullptr)
        static_cast<Releasable *>(object)->Release(true); // vtable slot 0
    if (block->strongCount == 0 && block->weakCount == 0) {
        --g_liveBlockCount;
        ::operator delete(block);
    }
}
// 0x007BD8C0 - release everything held by the scene manager.
// Original ABI: this in ESI, no stack argument.
// @lift 007BD8C0
// @this esi
// @class clSceneManager
// @branches 9
// @indirect 7
// @extra 0x94 (loop base: lea edi, [esi+0x94])
void clSceneManager::ReleaseResources()
{
    if (sceneField8C != nullptr) {
        ReleaseSceneObject(sceneField8C, 0);        // 0x00800B20(data, 0)
        sceneField8C = nullptr;
    }
    if (sceneWholeScene != nullptr) {
        static_cast<Releasable *>(sceneWholeScene)->Release(true);   // +0x14
        sceneWholeScene = nullptr;
    }
    if (sceneCredit != nullptr) {
        static_cast<Releasable *>(sceneCredit)->Release(true);       // +0x20
        sceneCredit = nullptr;
    }
    if (sceneCreditCount != nullptr) {
        static_cast<Releasable *>(sceneCreditCount)->Release(true);  // +0x1C
        sceneCreditCount = nullptr;
    }
    if (sceneRevision != nullptr) {
        static_cast<Releasable *>(sceneRevision)->Release(true);     // +0x24
        sceneRevision = nullptr;
    }
    if (sceneField90 != nullptr) {
        --g_liveBlockCount;
        ::operator delete(sceneField90);
        sceneField90 = nullptr;
    }
    for (int i = 0; i < 4; ++i) {                     // +0x94..+0xA4
        if (sceneArray94[i] != nullptr) {
            --g_liveBlockCount;
            ::operator delete(sceneArray94[i]);
            sceneArray94[i] = nullptr;
        }
    }
    if (sceneField18 != nullptr) {
        static_cast<Releasable *>(sceneField18)->Release(true);      // +0x18
        sceneField18 = nullptr;
    }
}
// 0x00755C90 - destroy the running sequence and build the requested one.
// Original ABI: this in EAX, selector on the stack. Filed under the
// alias_of_clSequenceEventResult group by the partition, but it is a
// clSequenceManager member.
// @lift 00755C90
// @this edi   (edi = eax at entry)
// @class clSequenceManager
// @branches 2
// @indirect 2
void clSequenceManager::ChangeSequence(SequenceId next)
{
    if (sequence != nullptr) {                      // +0x38
        sequence->Leave();                          // vtable +0x08
        delete sequence;                            // vtable +0x00 (arg 1)
    }
    sequence = nullptr;
    CreateSequence(next);                           // 0x00755260
}
}
