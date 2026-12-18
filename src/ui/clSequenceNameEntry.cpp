// ---------------------------------------------------------------------------
// clSequenceNameEntry.cpp - name entry sequence from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceNameEntry.h"
#include "mkdx/ui/clSequenceManager.h"
#include "mkdx/ui/ui_externs.h"
namespace mkdx {
// Shift-JIS "name entry failure" message at 0x009F5AA0.
extern const char kNameEntryFailureText[];
// Cookie and a menu singleton read by the update (compiler / menu plumbing).
extern uint32_t g_securityCookie;     // 0x00A57ABC
extern void *g_menuState;            // 0x00EAF4A4
// 0x00766B60 - destructor body: release +0x28 through slot 0, restore the
// clSequenceBase vtable, free when the flag byte has bit 0.
// @lift 00766B60
// @this esi   (esi = ecx at entry)
// @class clSequenceNameEntry
// @branches 2
// @indirect 2
clSequenceNameEntry *clSequenceNameEntry::Release(bool deleteThis)
{
    if (field28 != nullptr) {                      // +0x28
        void *object = field28;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        field28 = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x00766BE0 - Init: build the 0x1C4-byte object at +0x28 (menu_alloc
// 0x007E89D0 with the flag in DL, then vtable 0x00A0943C, fields, and the
// +0xC0 sub-object 0x007A9BA0).
// @lift 00766BE0
// @this edi   (edi = ecx at entry)
// @class clSequenceNameEntry
// @branches 1
// @indirect 0
void clSequenceNameEntry::Init()
{
    uint8_t *memory = static_cast<uint8_t *>(AllocGuestBlock(0x1C4)); // 0x00830CA0
    if (memory != nullptr) {
        menu_alloc(memory, 1);                     // 0x007E89D0, flag in DL
        *reinterpret_cast<void **>(memory) = reinterpret_cast<void *>(0x00A0943C); // vtable
        *reinterpret_cast<int32_t *>(memory + 0xB8) = 0xF;
        *reinterpret_cast<int32_t *>(memory + 0xB4) = 0;
        memory[0xA4] = 0;
        clMenuAnimationBase_vtable_init(memory + 0xC0); // 0x007A9BA0
        field28 = memory;                          // +0x28
    } else {
        field28 = nullptr;                         // +0x28
    }
}
// 0x00766C90 - slot 3: advances the scene phase machine and appends the
// failure label when the phase is active. `this` is never read.
// @lift 00766C90
// @this none
// @class clSequenceNameEntry
// @branches 4
// @indirect 0
void clSequenceNameEntry::Update(float dt)
{
    (void)dt;
    if (g_sceneManager->scenePhase != -1) {         // 0x00EAEE6C+0x10
        if (g_sceneManager->scenePhase == 6) {
            int32_t next = ComputeNextSelector(g_sceneManager); // 0x007BDD30
            g_sequenceManager->pendingSelector = next; // 0x00EAEE58+0x40
            if (g_sceneManager->scenePhase == 6)
                g_sceneManager->scenePhase = -1;
            else
                ++g_sceneManager->scenePhase;
        }
    } else if (g_sceneManager->scenePhase == 6) {
        g_sceneManager->scenePhase = -1;
    } else {
        ++g_sceneManager->scenePhase;
    }
    (void)g_menuState;                             // 0x00EAF4A4 (read only)
    char buffer[0x44];
    vsprintf_s_64_wrapper(buffer, "%s", kNameEntryFailureText); // 0x0075F540
    screen_label_append(100, 0x14, buffer, 0,         // 0x00849910
                        1.0f, 1.0f, 1.0f, 1.0f);
    __security_check_cookie(g_securityCookie ^ reinterpret_cast<uint32_t>(&dt)); // 0x008C68A1
}
}
