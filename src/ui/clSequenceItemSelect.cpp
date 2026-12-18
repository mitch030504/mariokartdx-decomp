// ---------------------------------------------------------------------------
// clSequenceItemSelect.cpp - item-select sequence (vtable 0x009F59F8).
//
// Owns one 0x114-byte object at +0x30 and, when leaving, copies the pending
// selection block [0xEB8FE4] into the player object [0xEAEE5C].
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// Pending selection block read on exit (0x00EB8FE4).
struct ItemSelectExitState {
    void *field00;                     // 0x00EB8FE4
    int32_t field04;                   // 0x00EB8FE8
    int32_t field08;                   // 0x00EB8FEC
    uint8_t field0C;                   // 0x00EB8FF0
    uint8_t field0D;                   // 0x00EB8FF1
    uint8_t field0E;                   // 0x00EB8FF2
};
ItemSelectExitState g_itemSelectExitState; // 0x00EB8FE4
// Player object [0xEAEE5C]: the exit fields written by ReleaseSubObject.
struct PlayerExitFields {
    uint8_t pad00[0xBC];               // +0x00
    void *fieldBC;                     // +0xBC
    int32_t fieldC0;                   // +0xC0
    int32_t fieldC4;                   // +0xC4
    int32_t fieldC8;                   // +0xC8
    int32_t fieldCC;                   // +0xCC
    int32_t fieldD0;                   // +0xD0
};
void *ConstructItemSelectObject(void *storage);   // 0x007E2F10
void ItemSelectPhaseAdvance();                    // 0x007BE710
// 0x00765E90 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00765E90
// @this esi   (esi = ecx at entry)
// @class clSequenceItemSelect
// @branches 1
// @indirect 1
clSequenceItemSelect *clSequenceItemSelect::Release(bool deleteThis)
{
    this->~clSequenceItemSelect();     // 0x00765EC0
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x00765EC0 - destructor body: releases +0x30 through its vtable slot 0
// (argument 1), the menu-net helper at +0x2C, the state object at +0x28, then
// restores the base vtable.
// @lift 00765EC0
// @this esi   (esi = ecx at entry)
// @class clSequenceItemSelect
// @branches 3
// @indirect 2
clSequenceItemSelect::~clSequenceItemSelect()
{
    if (field30 != nullptr) {                              // +0x30
        static_cast<Releasable *>(field30)->Release(true); // [vtable+0x00]
        field30 = nullptr;                                 // +0x30
    }
    if (field2C != nullptr) {                               // +0x2C
        ReleaseSequenceNetSlots(field2C);                   // 0x00765BA0
        field2C = nullptr;                                 // +0x2C
    }
    if (field28 != nullptr) {                               // +0x28
        --g_liveBlockCount;
        g_sequenceNetState = nullptr;                      // 0x00EAEE74
        ::operator delete(field28);
        field28 = nullptr;                                 // +0x28
    }
}
// 0x00765F60 - slot 1: allocates the 0x114-byte object and constructs it
// (0x007E2F10) into +0x30; a failed allocation stores null.
// @lift 00765F60
// @this esi   (esi = ecx at entry)
// @class clSequenceItemSelect
// @branches 1
// @indirect 0
void clSequenceItemSelect::Init()
{
    void *memory = AllocGuestBlock(0x114);                 // 0x00830CA0
    field30 = memory != nullptr                           // +0x30
        ? ConstructItemSelectObject(memory)               // 0x007E2F10
        : nullptr;
}
// 0x00765FD0 - releases +0x30 and copies the pending selection block into the
// player object: +0xBC..+0xD0 receive [0xEB8FE4], [0xEB8FE8], [0xEB8FEC] and
// the three bytes [0xEB8FF0..0xEB8FF2].
// @lift 00765FD0
// @this esi   (esi = ecx at entry)
// @class clSequenceItemSelect
// @branches 1
// @indirect 1
void clSequenceItemSelect::ReleaseSubObject()
{
    if (field30 != nullptr) {                              // +0x30
        static_cast<Releasable *>(field30)->Release(true); // [vtable+0x00]
        field30 = nullptr;                                 // +0x30
    }
    PlayerExitFields *player = static_cast<PlayerExitFields *>(g_player); // 0x00EAEE5C
    player->fieldBC = g_itemSelectExitState.field00;      // 0x00EB8FE4 -> +0xBC
    player->fieldC0 = g_itemSelectExitState.field04;      // 0x00EB8FE8 -> +0xC0
    player->fieldC4 = g_itemSelectExitState.field08;      // 0x00EB8FEC -> +0xC4
    player->fieldC8 = g_itemSelectExitState.field0C;      // 0x00EB8FF0 -> +0xC8
    player->fieldCC = g_itemSelectExitState.field0D;      // 0x00EB8FF1 -> +0xCC
    player->fieldD0 = g_itemSelectExitState.field0E;      // 0x00EB8FF2 -> +0xD0
}
// 0x00766060 - slot 3: the generic menu phase machine. Phase -1 stays; phase 6
// asks for the successor selector and stores it at manager+0x40, then the
// phase is reset to -1 (or advanced). When [0xEB8F88] is clear it tail-calls
// 0x007BE710.
// @lift 00766060
// @this none
// @class clSequenceItemSelect
// @branches 5
// @indirect 0
void clSequenceItemSelect::UpdatePhase()
{
    int32_t *phaseField = reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(static_cast<void *>(g_sceneManager)) + 0x10); // 0x00EAEE6C +0x10
    int32_t phase = *phaseField;
    if (phase == -1) {
        if (phase == 6)              // the guest re-tests the -1 value: never true
            *phaseField = -1;
        else
            *phaseField = phase + 1;
        return;
    }
    if (phase != 6)
        return;
    int32_t next = ComputeNextSelector(g_sceneManager);   // 0x007BDD30 (scene manager in EAX)
    *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(static_cast<void *>(g_sequenceManager)) + 0x40) = next; // +0x40
    int32_t again = *phaseField;
    if (again == 6)
        *phaseField = -1;
    else
        *phaseField = again + 1;
    if (g_itemSelectGate == 0)                            // 0x00EB8F88
        ItemSelectPhaseAdvance();                        // 0x007BE710 (tail call)
}
}
