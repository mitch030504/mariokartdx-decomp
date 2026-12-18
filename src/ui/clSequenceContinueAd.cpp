// ---------------------------------------------------------------------------
// clSequenceContinueAd.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceContinueAd.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
namespace {
struct VirtualObject {
    virtual void Release(int mode);
};
} // namespace
// 0x00761E00 - deleting destructor (this in ECX, kept in ESI): vtable
// 0x009F536C, releases +0x28, frees the +0x2C block, installs the base vtable
// 0x009F4D2C, and when bit 0 of the argument is set decrements [0x00EAF02C]
// and frees the object.
// @lift 00761E00
// @this esi
// @class clSequenceContinueAd
// @branches 3
// @indirect 3
void clSequenceContinueAd::Release(bool deleting)
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F3978

    // vtable = 0x009F536C (implicit)
    if (field28 != nullptr) {        // +0x28
        static_cast<VirtualObject *>(field28)->Release(1);
        field28 = nullptr;
    }
    if (field2C != nullptr) {        // +0x2C
        --g_liveBlockCount;          // 0x00EAF02C
        g_sequenceNetState = nullptr;  // 0x00EAEE74
        FreeMemory(field2C);         // [0x00943480]
        field2C = nullptr;
    }
    // vtable = 0x009F4D2C (base, implicit)
    if (deleting) {
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(this);            // [0x00943480]
    }
}
// 0x00761EA0 - builds the +0x28 object: allocates 0x14C bytes, constructs it
// with 0x007DD810 and stores the result (or null on allocation failure).
// @lift 00761EA0
// @this esi
// @class clSequenceContinueAd
// @branches 1
// @indirect 0
void clSequenceContinueAd::InitContinueAd()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F2F4B

    void *block = AllocGuestBlock(0x14C);  // 0x00830CA0
    if (block != nullptr) {
        field28 = fn_007DD810(block);  // 0x007DD810, +0x28
    } else {
        field28 = nullptr;          // +0x28
    }
}
// 0x00761F10 - vtable slot 3: advances the [0x00EAEE6C] scene phase and, on
// phase 2 or 6, stores 0x007BDD30's result into [0x00EAEE58]+0x40.
// @lift 00761F10
// @this none
// @branches 6
// @indirect 0
void clSequenceContinueAd::Slot3()
{
    int32_t state = g_sceneManager->scenePhase;  // 0x00EAEE6C, +0x10
    if (state == -1) {
        if (state == 6) {
            g_sceneManager->scenePhase = -1;
            return;
        }
        g_sceneManager->scenePhase = state + 1;
        return;
    }
    if (state == 2) {
        if (g_sceneManager->sceneB6B != 0)     // +0x6B
            g_sequenceManager->field40 = ComputeNextSelector();  // 0x00EAEE58, +0x40
        return;
    }
    if (state != 6)
        return;

    g_sequenceManager->field40 = ComputeNextSelector();      // 0x00EAEE58, +0x40
    int32_t phase = g_sceneManager->scenePhase;      // +0x10
    if (phase == 6) {
        g_sceneManager->scenePhase = -1;
        return;
    }
    g_sceneManager->scenePhase = phase + 1;
}
}
