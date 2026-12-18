// ---------------------------------------------------------------------------
// clSequenceCloneChallenge.cpp - clone challenge sequence (selector 34) from
// the lift: deleting destructor and the slot-3 trampoline.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceEventNotice.h"
#include "mkdx/ui/clSequenceManager.h"
#include "mkdx/ui/ui_externs.h"
namespace mkdx {
extern uint32_t g_securityCookie; // 0x00A57ABC (GS cookie; declared locally, compiler boilerplate)
// 0x0075F9B0 - MSVC scalar deleting destructor (slot 0): destroys the
// embedded sub-object at +0x28 (0x007DAF10), restores the base vtable, frees
// when the flag byte has bit 0.
// @lift 0075F9B0
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneChallenge
// @branches 1
// @indirect 1
// @extra 0x28 (the embedded sub-object address, reached with lea)
clSequenceCloneChallenge *clSequenceCloneChallenge::Release(bool deleteThis)
{
    DestroyCloneChallengeSub28(&field28);                  // +0x28, 0x007DAF10
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x0075FA30 - vtable slot 3 trampoline: the embedded object at +0x28 gets
// itself (this+0x28) as `this` and jumps to its slot 7.
// @lift 0075FA30
// @this ecx
// @class clSequenceCloneChallenge
// @branches 0
// @indirect 1
// @extra 0x28 (the embedded sub-object address, reached with lea)
void clSequenceCloneChallenge::JumpToSub28()
{
    Releasable *sub = reinterpret_cast<Releasable *>(&field28); // +0x28
    sub->Slot7();
}
// 0x0075FA40 - vtable slot 3: when player input is locked it dispatches the
// +0x28 sub-object's slot 0x44; at sub phase 7 it requests selector 0x25;
// then it formats the cancel message and appends it as a screen label.
// @lift 0075FA40
// @this esi   (esi = ecx after the prologue stores)
// @class clSequenceCloneChallenge
// @branches 3
// @indirect 1
void clSequenceCloneChallenge::DrawCancelLabel(float dt)
{
    (void)dt;
    uint32_t cookie = g_securityCookie;                          // 0x00A57ABC
    uint32_t ready = 0;
    if (g_gameInput->field_0C != 0)                              // 0x00EAEE60+0x0C
        ready = (g_cameraState->view->flags80 >> 10) & 1;       // [[0x00EC29F4]+0x10]+0x80
    if (player_input_locked(ready)) {                            // 0x006CAF80
        using SlotFn = void (*)(void *self);
        void **subVtable = *reinterpret_cast<void ***>(&field28); // +0x28
        reinterpret_cast<SlotFn>(subVtable[0x44 / 4])(&field28); // [sub vtable+0x44]
    }
    if (*reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(field64) + 0x10) == 7)       // +0x64 -> +0x10
        g_sequenceManager->pendingSelector = 0x25;              // 0x00EAEE58+0x40
    uint32_t *owner = *reinterpret_cast<uint32_t **>(0x00EAF4A4);
    (void)owner;                                               // read, not used further
    char buffer[0x44];
    vsprintf_s_64_wrapper(buffer, "%s", kCloneChallengeCancelText); // 0x0075F540
    screen_label_append(100, 0x14, buffer, 0,                    // 0x00849910
                        1.0f, 1.0f, 1.0f, 1.0f);
    __security_check_cookie(cookie ^ reinterpret_cast<uint32_t>(&dt)); // 0x008C68A1
}
}
