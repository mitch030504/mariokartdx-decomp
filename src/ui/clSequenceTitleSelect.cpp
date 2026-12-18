// ---------------------------------------------------------------------------
// clSequenceTitleSelect.cpp - title/award select sequence (selector 47)
// from the lift. The pair at 0x00769610/0x00769690 is a deleting destructor
// and an Init, despite the symbol-map dtor names.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00769610 - deleting destructor (slot 0).
// @lift 00769610
// @this esi   (esi = ecx at entry)
// @class clSequenceTitleSelect
// @branches 2
// @indirect 2
clSequenceTitleSelect *clSequenceTitleSelect::Release(bool deleteThis)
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
// 0x00769690 - builds the 0x1D0-byte object at +0x28 (ctor 0x007F8E80), then
// notifies the owner at [0xEAEE70] if it exists.
// @lift 00769690
// @this esi   (esi = ecx at entry)
// @class clSequenceTitleSelect
// @branches 2
// @indirect 0
void clSequenceTitleSelect::Init()
{
    void *memory = AllocGuestBlock(0x1D0);                  // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructTitleSelectObject(memory)               // 0x007F8E80
        : nullptr;
    if (g_titleSelectOwner != nullptr)                       // 0x00EAEE70
        NotifyTitleSelectOwner();                           // 0x00800D20
}
}
