// vfx_cont_0069.cpp - B14-fx continuation, group `vfx`.
// Functions in the 0069 range (effects table / vfx manager glue),
// reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 006906F0 vfx_dtor_helper_006906F0   [reconstructed]
// Walks the 389-entry effect definition table (stride 0x34) starting at the
// +0x28 byte of the first record (0xA95998); for every record whose +0x28
// byte is 0 it clears the two handle dwords in the caller's arrays
// (caller+0x4*i and caller+0x614+0x4*i). Then releases the vfx pool twice
// (005E49C0, 005E4E60), flushes the asset map [0xEC2B58] if present
// (005E7030), and finally zeroes caller+0xC2C and caller+0xC30 when any
// handle was cleared.
// @lift 006906F0
// @branches 4
// @indirect 0
void vfx_dtor_helper_006906F0(void *self)
{
    clVfxManager *manager = reinterpret_cast<clVfxManager *>(g_PVFXMANAGER);  // 0xEAD0C0
    uint8_t cleared = 0;                        // bl
    uint32_t *handles = reinterpret_cast<uint32_t *>(self);  // eax
    const uint8_t *def = reinterpret_cast<const uint8_t *>(g_A95998);  // 0xA95998

    do {
        if (def[0] == 0) {
            handles[0] = 0;
            handles[0x614 / 4] = 0;
            cleared = 1;
        }
        def += 0x34;
        ++handles;
    } while (reinterpret_cast<uintptr_t>(def) < g_A9A89C);  // 0xA9A89C, signed jl

    guest::calls_only_clVfx__calls_only_clVfx(manager->pool);   // +0x38
    guest::uses_crt_005E4E60(manager->pool);                     // +0x38
    if (g_EC2B58)                                               // 0xEC2B58
        guest::calls_only_Base__vtable_init_005E84F0_005E7030(reinterpret_cast<void *>(
            *reinterpret_cast<uintptr_t *>(g_EC2B58)));

    if (cleared) {
        *reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(self) + 0xC2C) = 0;
        *reinterpret_cast<uint8_t *>(reinterpret_cast<uint8_t *>(self) + 0xC30) = 0;
    }
}
}
