// clVfxManager.cpp - fx batch B14-fx continuation (cont-particles), group `clVfxManager`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clVfxManager.h"
#include "mkdx/fx/guest/clVfxManager.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 005E3760 clVfxManager__helper_005E3760   [summarized]
// difficulty easy; lifted body 23 lines; this=eax; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005E3760.c   facts: notes/facts/005E3760.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E4FD0 clVfxManager__helper_005E4FD0   [summarized]
// difficulty medium; lifted body 43 lines; this=ebx; 4 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: clVfxState__load_and_register
// guest globals: -
// Lifted body: lift/005E4FD0.c   facts: notes/facts/005E4FD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 008060B0 clVfxManager__helper_008060B0   [summarized]
// difficulty medium; lifted body 64 lines; this=none; 0 field
// offsets; 1 branches; 1 indirect dispatches.
// direct calls: helper_clFrameUnionRival_0040FFC0, std_string_ctor_cstr_00485D90, KEEP_security_check_cookie
// guest globals: 910AC8,943480,A57ABC,EAF02C,EAF268
// Lifted body: lift/008060B0.c   facts: notes/facts/008060B0.md
// ---------------------------------------------------------------------------
// Guest helpers outside this slice, by registered name.
uint8_t clVfxState__load_and_register(void *state);         // 005E2560
void helper_clFrameUnionRival_0040FFC0(void *dst, const void *src, uint32_t count);  // 0040FFC0
void std_string_ctor_cstr_00485D90(void *dst, const void *src);  // 00485D90
// 005E3760 - search the pointer list at +0x14..+0x18 for an element whose
// +0x54 word equals 1. Returns true when one is found, false for an empty
// list or no match.
// @lift 005E3760
// @this eax
// @class clVfxManagerTaskList
// @branches 3
// @indirect 0
bool clVfxManager__find_element_type_1(clVfxManagerTaskList *self)
{
    for (void **it = self->begin_14; it != self->end_18; ++it) {
        const uint8_t *element = reinterpret_cast<const uint8_t *>(*it);
        if (*reinterpret_cast<const uint32_t *>(element + 0x54) == 1)
            return true;
    }
    return false;
}
// 005E4FD0 - walk the two pointer arrays at +0x3A0 and +0x3B0 and combine
// the result of 0x005E2560 over every slot: the byte result is ANDed, so it
// is true only when every call returned true (and trivially true when the
// arrays are empty).
// @lift 005E4FD0
// @this ebx   (ebx = [ebp+8]: the manager)
// @class clVfxManagerStateArrays
// @branches 4
// @indirect 0
bool clVfxManager__update_state_arrays(clVfxManagerStateArrays *self)
{
    uint8_t result = 1;

    for (void **it = self->begin_3A0; it != self->end_3A4; ++it) {
        // One further indirection is proven (eax = *it, esi = *eax): the
        // slot objects start with the state pointer. Slot class not
        // established beyond that.
        void *state = *reinterpret_cast<void **>(*it);
        result = static_cast<uint8_t>(result & clVfxState__load_and_register(state));
    }
    for (void **it = self->begin_3B0; it != self->end_3B4; ++it) {
        void *state = *reinterpret_cast<void **>(*it);
        result = static_cast<uint8_t>(result & clVfxState__load_and_register(state));
    }
    return result != 0;
}
// 008060B0 - build a local string from the guest wide string at 0xEAF268,
// hand it to 0x00485D90 together with the caller's argument, then destroy it
// (heap buffer released through [0x943480] and the live-block counter
// decremented when the capacity check says it is not the small buffer).
// Returns the manager pointer it was given (ESI is untouched).
// @lift 008060B0
// @this ecx
// @branches 2
// @indirect 1
// @delegatedGlobals 0xA57ABC (stack cookie), 0x910AC8 (SEH scope table) - both
//   belong to the compiler's SEH frame, which is omitted from the
//   reconstruction; every other global is referenced by name below.
clVfxManager *clVfxManager__setup_string_task(clVfxManager *self, const char *arg)
{
    // MSVC std::wstring-shaped local at ebp-0x2C: _Bx at +0x00,
    // _Mysize at +0x10, _Myres at +0x14 (SSO capacity 7).
    struct WStringLocal {
        void *buffer_00;      // +0x00
        uint8_t _pad_04[0xC];  // +0x04..0x10
        uint32_t size_10;     // +0x10
        uint32_t capacity_14; // +0x14
    } local = {};

    local.size_10 = 0;
    local.capacity_14 = 7;

    const uint16_t *src = reinterpret_cast<const uint16_t *>(&g_EAF268);
    uint32_t length = 0;
    while (src[length] != 0)
        ++length;

    helper_clFrameUnionRival_0040FFC0(&local, src, length);
    std_string_ctor_cstr_00485D90(&local, arg);

    if (local.capacity_14 >= 8) {
        --g_liveBlockCount;
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(local.buffer_00);
    }
    // SEH epilogue is compiler scaffolding and is omitted from the
    // reconstruction: KEEP_security_check_cookie(cookie ^ frame);
    return self;
}
}
