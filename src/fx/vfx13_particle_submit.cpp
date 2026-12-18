// vfx13_particle_submit.cpp - B14-fx continuation 13, group `vfx`.
// 004CE8D0 vfx::helper: the 0x30-stride record submit path. It accumulates the
// live record counts, dispatches each through vtable slot 0x30, then builds
// the same local block as 004CF510 and calls the final helper 005C7010.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/vfx10.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The 0x18-byte local block (same layout as 004CF510's).
struct VfxSubmitLocal {
    uint8_t visible;          // [ebp-0x28]
    uint8_t _pad_29[0x3];
    uint32_t slot;            // [ebp-0x24]
    uint32_t count6;          // [ebp-0x20]
    uint32_t count14;         // [ebp-0x1C]
    uint32_t virt30;          // [ebp-0x18]
    uint8_t field100;         // [ebp-0x14]
    uint8_t _pad_15[0x3];
    uint32_t fieldE8;         // [ebp-0x10]
};

} // namespace
// ---------------------------------------------------------------------------
// 004CE8D0 vfx_particle_submit_004CE8D0   [reconstructed]
// ESI = owner (live-in; the first access is [esi+0xBC]), [ebp+8] = arg8,
// [ebp+0xC] = argC (a frame-state-like object with +0x114/+0x118); ret 8.
//
// 1. guard: owner->limit_BC > 0 and owner->sub_08->+0x2C != 0;
// 2. walk the 0x30-stride records at owner->records_C0 .. +count_D4*0x30:
//    for each record with count (+0x18) > 0 call vtable slot 0x30 with
//    (ECX = owner, argC, arg8, count, runningCount); a zero result ends the
//    whole function; otherwise runningCount += count;
// 3. fill the local block (visibility byte, argC+0x114, 8, owner+0xA8) and
//    call slot 0x2C; when its byte is non-zero call slot 0x30 with
//    (argC, arg8, 0, 0) and keep the result, else 0;
// 4. 005C7010(ECX = owner, stack: arg8, &cells[field_B8*0x80 + field_B4],
//    argC, sub_04, &local, field_118*owner+0x108 + owner+0x104);
//    then the cell's +0x74 byte is cleared.
// @lift 004CE8D0
// @this esi   (esi = the incoming ecx, the owner)
// @class VfxParticleSubmitOwner
// @branches 7
// @indirect 3
void vfx_particle_submit_004CE8D0(VfxParticleSubmitOwner *owner, void *arg8,
                                  VfxDrawFrameState *argC)
{
    if (owner->limit_BC <= 0)                                       // +0xBC
        return;
    if (owner->sub_08->field_2C == 0)                               // +0x08 -> +0x2C
        return;

    uint32_t slot = argC->slot_114;                                 // +0x114
    uint8_t *record = owner->records_C0;                            // +0xC0
    uint8_t *end = record + owner->count_D4 * 0x30;                 // +0xD4
    int32_t running = 0;                                           // [ebp-4]
    for (; record != end; record += 0x30) {
        int32_t count = *reinterpret_cast<int32_t *>(record + 0x18); // +0x18
        if (count <= 0)
            continue;
        uintptr_t *vtable = reinterpret_cast<uintptr_t *>(owner->vtable_00); // +0x00
        uint32_t result = reinterpret_cast<uint32_t (*)(void *, void *,
                                                        void *, int32_t,
                                                        int32_t)>(
            vtable[0x30 / 4])(owner, argC, arg8, count, running);
        if (result == 0)
            return;
        running += count;
    }

    // 005E955: local block.
    uint8_t *flags = reinterpret_cast<uint8_t *>(owner->sub_04->flags_F8);
    uint8_t visible = flags[owner->sub_04->flags_F8->offset_8C +
                            owner->sub_04->flags_F8->offset_9C];
    VfxSubmitLocal local;
    local.visible = visible;                                       // [ebp-0x28]
    local.slot = slot;                                             // [ebp-0x24]
    local.count6 = 8;                                              // [ebp-0x20]
    local.count14 = owner->field_A8;                               // [ebp-0x1C] +0xA8
    uintptr_t *vtable = reinterpret_cast<uintptr_t *>(owner->vtable_00);
    if (reinterpret_cast<uint8_t (*)(void *)>(
            vtable[0x2C / 4])(owner) != 0) {
        local.virt30 = reinterpret_cast<uint32_t (*)(void *, void *, void *,
                                                     int32_t, int32_t)>(
            vtable[0x30 / 4])(owner, argC, arg8, 0, 0);            // [ebp-0x18]
    } else {
        local.virt30 = 0;
    }
    local.field100 = owner->sub_04->field_100;                     // [ebp-0x14] +0x100
    local.fieldE8 =
        *reinterpret_cast<uint32_t *>(owner->records_C0 + 4) + 0xE8; // [ebp-0x10]

    // 004CE9DA: the cell at field_B8*0x80 + field_B4.
    uintptr_t *cell = reinterpret_cast<uintptr_t *>(
        reinterpret_cast<uint8_t *>(owner->cells_B4) +              // +0xB4
        *reinterpret_cast<uint32_t *>(owner->field_B8) * 0x80);     // +0xB8
    int32_t drawOffset = argC->scale_118 * static_cast<int32_t>(owner->field_108) +
                         static_cast<int32_t>(owner->field_104);    // +0x118 +0x108 +0x104
    guest::network__member_005C7010(arg8, cell, argC, owner->sub_04, &local,
                                    drawOffset);
    *reinterpret_cast<uint8_t *>(cell + 0x74 / 4) = 0;              // +0x74
}
}
