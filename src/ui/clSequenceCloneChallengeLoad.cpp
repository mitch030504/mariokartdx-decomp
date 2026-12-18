// ---------------------------------------------------------------------------
// clSequenceCloneChallengeLoad.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceCloneChallengeLoad.h"
#include "mkdx/ui/clSequenceManager.h"
#include "mkdx/ui/clSequenceModeSelect.h"
#include "mkdx/ui/seh_model.h"
namespace mkdx {
// 0x0075FBA0 - deleting destructor (this in ECX, kept in ESI): vtable
// 0x009F4FC0; the +0x28 slot holds an embedded object (vtable 0x009DAB14)
// whose +0x84 and +0xC sub-objects are destroyed; then the base vtable
// 0x009F4D2C and the optional free.
// @lift 0075FBA0
// @this esi
// @class clSequenceCloneChallengeLoad
// @branches 1
// @indirect 1
// @extra 0x28
void clSequenceCloneChallengeLoad::Release(bool deleting)
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x009140D5

    // vtable = 0x009F4FC0 (implicit)
    *reinterpret_cast<void **>(&field28) = reinterpret_cast<void *>(0x009DAB14);  // +0x28
    fn_0060D900(reinterpret_cast<uint8_t *>(&field28) + 0x84);  // 0x0060D900
    fn_00402CD0(reinterpret_cast<uint8_t *>(&field28) + 0x0C);  // 0x00402CD0
    // vtable = 0x009F4D2C (base, implicit)
    if (deleting) {
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(this);            // [0x00943480]
    }
}
// 0x0075FC40 - vtable slot 1: tears down the +0x484 block of the whole-scene
// object ([0x00EAEE6C]+0x14) through 0x007B3A70.
// @lift 0075FC40
// @this none
// @branches 0
// @indirect 0
void clSequenceCloneChallengeLoad::InitScene()
{
    uint8_t *scene = static_cast<uint8_t *>(g_sceneManager->sceneWholeScene);  // 0x00EAEE6C, +0x14
    fn_007B3A70(scene + 0x484);       // 0x007B3A70
}
// 0x0075FC60 - vtable slot 3: the clone-challenge load state machine.
// First path (+0xC0 == -1): services the whole-scene object's +0xE14/+0xE20
// latch, its +0x482 and +0x3F4 pending requests (virtual calls through the
// embedded objects at +0xDF8/+0x450/+0x3CC), then either sets +0xC0 to 0x1C
// when the [0x00EAEE5C] selection reports a live entry, or to 0x15.
// Second path: once +0xBC reaches 0x78, tears down the +0xD94 block and
// publishes +0xC0 to [0x00EAEE58]+0x40; +0xBC is incremented either way.
// @lift 0075FC60
// @this edi
// @class clSequenceCloneChallengeLoad
// @branches 10
// @indirect 3
void clSequenceCloneChallengeLoad::UpdateLoad()
{
    uint32_t seh_cookie = *reinterpret_cast<uint32_t *>(0x00A57ABC);  // SEH cookie
    uint8_t *scene = static_cast<uint8_t *>(g_sceneManager->sceneWholeScene);  // 0x00EAEE6C, +0x14
    if (fieldC0 != -1) {             // +0xC0
        if (fieldBC >= 0x78) {       // +0xBC
            fn_007A3590(scene + 0xD94);  // 0x007A3590
            g_sequenceManager->field40 = reinterpret_cast<void *>(fieldC0);  // 0x00EAEE58 +0x40
        }
        ++fieldBC;                  // +0xBC
        fn_008C68A1(seh_cookie ^ reinterpret_cast<uint32_t>(&seh_cookie));  // 0x008C68A1
        return;
    }

    uint8_t *s = scene;
    if (s[0xE14] != 0 && s[0xE20] == 0) {
        *reinterpret_cast<int32_t *>(s + 0xE24) = 5;
        void **embedded = reinterpret_cast<void **>(s + 0xDF8);
        void *vtbl = *embedded;
        void (*method)(void *, uint32_t, int) =
            *reinterpret_cast<void (**)(void *, uint32_t, int)>(
                static_cast<uint8_t *>(vtbl) + 0x14);
        method(embedded, *reinterpret_cast<uint32_t *>(0x00A9C6DC), 1);  // 0x00A9C6DC
        s[0xE20] = 1;
    }
    if (s[0x482] != 0) {
        void **embedded = reinterpret_cast<void **>(s + 0x450);
        void *vtbl = *embedded;
        void (*method)(void *, uint32_t, int) =
            *reinterpret_cast<void (**)(void *, uint32_t, int)>(
                static_cast<uint8_t *>(vtbl) + 0x14);
        method(embedded, 0x7EAE8651u, 2);
        *reinterpret_cast<uint16_t *>(s + 0x480) = 0;
        s[0x482] = 0;
    }
    if (s[0x3F4] != 0) {
        uint32_t selector = s[0x3F5] != 0 ? 0x528FBE34u : 0x699ECEE9u;
        void **embedded = reinterpret_cast<void **>(s + 0x3CC);
        void *vtbl = *embedded;
        void (*method)(void *, uint32_t, int) =
            *reinterpret_cast<void (**)(void *, uint32_t, int)>(
                static_cast<uint8_t *>(vtbl) + 0x14);
        method(embedded, selector, 3);
        *reinterpret_cast<uint16_t *>(s + 0x3F4) = 0;
    }

    ModeSelectGlobal *sel = g_eaee5c;  // 0x00EAEE5C
    int32_t count = *reinterpret_cast<int32_t *>(
        reinterpret_cast<uint8_t *>(sel) + 0x108);  // +0x108
    if (count != -1 && count > 0 &&
        *reinterpret_cast<int32_t *>(reinterpret_cast<uint8_t *>(sel) + 0xD4) >= 2) {
        uint8_t scratch[0xA0];
        fn_00606A80(scratch);        // 0x00606A80
        fn_00606A80(scratch);        // 0x00606A80
        fn_00674970(static_cast<void *>(scratch), 0, g_eaeea4);  // 0x00674970, [0x00EAEEA4]
        if (*reinterpret_cast<int32_t *>(scratch + 0x48) != -1) {  // [ebp-0x58]
            fieldC0 = 0x1C;         // +0xC0
            fn_008C68A1(seh_cookie ^ reinterpret_cast<uint32_t>(&seh_cookie));  // 0x008C68A1
            return;
        }
    }
    fieldC0 = 0x15;                 // +0xC0
    fn_008C68A1(seh_cookie ^ reinterpret_cast<uint32_t>(&seh_cookie));  // 0x008C68A1
    ++fieldBC;                      // +0xBC
}
}
