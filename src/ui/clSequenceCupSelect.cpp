// ---------------------------------------------------------------------------
// clSequenceCupSelect.cpp - cup select sequence (selectors 23/24) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x00762230 - deleting destructor (slot 0).
// @lift 00762230
// @this esi   (esi = ecx at entry)
// @class clSequenceCupSelect
// @branches 2
// @indirect 2
clSequenceCupSelect *clSequenceCupSelect::Release(bool deleteThis)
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
// 0x007622B0 - builds the 0x350-byte object at +0x28 (ctor 0x007E0D80); if the
// selector that led here was 0x30 or 0x3A, asks the owner at [0xEAEE70] to
// switch to mode 5. The previous selector is -1 when the manager is absent.
// @lift 007622B0
// @this esi   (esi = ecx at entry)
// @class clSequenceCupSelect
// @branches 5
// @indirect 0
void clSequenceCupSelect::Init()
{
    void *memory = AllocGuestBlock(0x350);                   // 0x00830CA0
    field28 = memory != nullptr                             // +0x28
        ? ConstructCupSelectObject(memory)                  // 0x007E0D80
        : nullptr;
    int32_t previous = g_sequenceManager != nullptr          // 0x00EAEE58
        ? g_sequenceManager->previousSelector                // +0x44
        : -1;
    if (g_titleSelectOwner != nullptr &&                    // 0x00EAEE70
        (previous == 0x30 || previous == 0x3A))
        NotifyCCSelectOwner(5);                             // 0x00800E60
}
}
