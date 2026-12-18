// ---------------------------------------------------------------------------
// clRaceStateTestRunInit.cpp - clRaceStateTestRun::Init (slot 1)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007541F0.c; type corpus mkdx_cl_race_state_test_run
//           (vtable 0x009F43A0: slot 0 0x7541A0, slot 1 0x7541F0).
//
// The earlier continuation named 0x7541F0 a deleting destructor; the vtable
// order and the body (scene hand-off, timer clamp, owned-object creation)
// identify it as Init.
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceStateCont3.h"
namespace mkdx {
// 0x007541F0 - clRaceStateTestRun::Init.
// Marks the racers of both list groups (set flag bit 0, clear flag bit 6),
// records the followed racer's lap as the sync key, clamps Timer B into
// [min, max] around 999000 ms, raises the scene GO flag, releases the two
// singletons, arms the gate object, publishes a racer reference into the two
// task chains, allocates the 0xC-byte owned object and, in auto-kart
// mode, prepares every racer's camera cell.
// @lift 007541F0
// @this ecx
// @class clRaceStateTestRun
// @branches 32
// @indirect 8
// @extra 0x2C 0x30 (reached through ESI = this, not ECX)
// @delegated 0x48 0x1E4 0xC38 (ECX is reused for the scene, the lap status and the camera owner)
void clRaceStateTestRun::Init()
{
    // 0x7541F6..0x7542A7: first pass over both 0x10-byte groups of the racer
    // list; for each non-null member set flag bit 0 of its bit array.
    clRacerList *list = race_block->racer_list;
    for (int group = 0; group < 2; ++group) {
        for (int member = 0; member < 3; ++member) {
            clRacerView *racer =
                static_cast<clRacerView *>(list->groups[group].members[member]);
            if (racer == nullptr)
                continue;
            uint32_t word = 0u / racer->modulus;
            uint32_t bit = 0u % racer->modulus;
            racer->bitmap[word] |= 1u << bit;
        }
    }

    // 0x7542C0..0x75436B: second pass over the same six members, clear flag
    // bit 6 of the bit array.
    clRacerList *list2 = race_block->racer_list;
    for (int group = 0; group < 2; ++group) {
        for (int member = 0; member < 3; ++member) {
            clRacerView *racer =
                static_cast<clRacerView *>(list2->groups[group].members[member]);
            if (racer == nullptr)
                continue;
            uint32_t word = 6u / racer->modulus;
            uint32_t bit = 6u % racer->modulus;
            racer->bitmap[word] &= ~(1u << bit);
        }
    }

    // 0x754371..0x754392: the lap of racer 0 becomes the sync key. No null
    // check exists in the guest; none is added here.
    void *racer0 = InvokeSlotPtr(race_block->racer_list, 0x20);
    clRacerStatus *status = *reinterpret_cast<clRacerStatus **>(
        static_cast<uint8_t *>(racer0) + 0xCC);
    last_sync = static_cast<uint32_t>(status->lap);

    // 0x754395..0x7543B5: Timer B = clamp of 999000 ms into [min, max].
    clRaceBlock *block = race_block;
    int32_t maxMs = block->remaining_max_ms;
    int32_t minMs = block->remaining_min_ms;
    int32_t remaining = maxMs;
    if (maxMs >= 999000) {
        remaining = minMs;
        if (minMs <= 999000)
            remaining = 999000;
    }
    block->remaining_ms = remaining;
    block->remaining_dirty = 0;

    // 0x7543B9..0x7543BF: raise the scene GO flag.
    block->scene->goFlag = 1;

    // 0x7543C3..0x754405: release the two singletons. The companion word is
    // cleared before the null test, exactly as lifted.
    g_word_EBBC44 = 0;
    if (g_object_EBBC40 != nullptr) {
        InvokeRelease(g_object_EBBC40, 1);
        g_object_EBBC40 = nullptr;
    }
    g_word_EBBB7C = 0;
    if (g_object_EBBB78 != nullptr) {
        InvokeRelease(g_object_EBBB78, 1);
        g_object_EBBB78 = nullptr;
    }

    // 0x754405..0x754429: arm the gate object.
    void *gate = *static_cast<void **>(g_cell_EC2A40);
    *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(gate) + 0x344) = 1;
    if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(gate) + 0x348) == 0)
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(gate) + 0x344) = 3;

    race_manager_update_00749430();  // 0x754429

    // 0x75442E..0x754484: first task chain ([0xEAEE60]).
    void *racer = InvokeSlotPtr(race_block->racer_list, 0x20);
    {
        clTaskOwner *taskOwner = static_cast<clTaskOwner *>(g_raceGlobal60);
        clTaskNode *node = taskOwner->task;
        void *released = node->released;            // 0x754444
        if (released != nullptr) {
            g_liveBlockCount--;                    // 0x00EAF02C
            reinterpret_cast<void (*)(void *)>(g_guestDelete)(released);
            node->released = nullptr;
        }
        if (racer != nullptr) {                    // 0x754464
            clRacerReference *ref =
                static_cast<clRacerReference *>(guest_new(8)); // 0x00830CA0
            if (ref != nullptr) {
                ref->racer = racer;
                ref->value = 0.0f;
            } else {
                ref = nullptr;
            }
            node->released = ref;
        }
    }

    // 0x754484..0x7544D4: second task chain ([0xEAEE64]).
    {
        clTaskOwner *taskOwner = static_cast<clTaskOwner *>(g_raceGlobal64);
        clTaskNode *node = taskOwner->task;
        void *released = node->released;            // 0x75449D
        if (released != nullptr) {
            g_liveBlockCount--;                    // 0x00EAF02C
            reinterpret_cast<void (*)(void *)>(g_guestDelete)(released);
            node->released = nullptr;
        }
        if (racer != nullptr) {                    // 0x7544B7
            clRacerReference *ref =
                static_cast<clRacerReference *>(guest_new(8)); // 0x00830CA0
            if (ref != nullptr) {
                ref->racer = racer;
                ref->value = 0.0f;
            } else {
                ref = nullptr;
            }
            node->released = ref;
        }
    }

    // 0x7544D7..0x7544F7: the 0xC-byte owned object. Bytes +9..+0xB are never
    // written by the guest, so the model stops at +8 (NOT ESTABLISHED).
    clTestRunOwnedObject *owned =
        static_cast<clTestRunOwnedObject *>(guest_new(0xC)); // 0x00830CA0
    if (owned != nullptr) {
        owned->field_00 = 0x78;
        owned->field_04 = 0;
        owned->field_08 = 0;
    } else {
        owned = nullptr;
    }
    owned_object = owned;

    // 0x7544FD..0x7545D7: auto-kart mode only.
    if (g_autoKartMode == 0)
        return;

    int count = race_block->racer_list->racerCount; // [eax+0x78]
    if (count <= 0)
        return;

    for (int i = 0; i < count; ++i) {
        clRacerView *racerI = static_cast<clRacerView *>(
            InvokeSlotIndex(race_block->racer_list, 0x18, i)); // 0x75452B
        if (racerI == nullptr)
            continue;

        clRacerCameraCell *cell = *reinterpret_cast<clRacerCameraCell **>(
            reinterpret_cast<uint8_t *>(racerI) + 0xC40);           // 0x754537
        void *cameraOwner = cell->field_00;                          // 0x75453D
        cell->field_C4 = 0x83;                                      // 0x75453F
        cell->field_BC = 3;                                         // 0x754549
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(cameraOwner) + 0xC38) = 1; // 0x754553

        if (g_autoKartMode != 0) {                                  // 0x75455A
            if (cell->field_A8 < 0) {                               // 0x75456A
                int index = 0;
                if (cell->entryCount > 0) {                         // 0x754574
                    int wanted = cell->field_C4;
                    for (; index < cell->entryCount; ++index) {
                        if (cell->entries[index].field_00 == wanted) // 0x754580
                            break;
                    }
                    if (index < cell->entryCount)
                        cell->field_A8 = index;                    // 0x754592
                }
                if (cell->field_A8 < 0)                            // 0x75459F
                    cell->field_A8 = 0;
                cell->field_AC = cell->field_A8;                    // 0x7545B4
            }
        }

        cell = *reinterpret_cast<clRacerCameraCell **>(
            reinterpret_cast<uint8_t *>(racerI) + 0xC40);           // 0x7545BC
        racerCameraUpdate_006CE820(racerI, cell, 1.0f);             // 0x7545C7
        racerFlagApply_0065FEA0(racerI, 1);                         // 0x7545CE
    }
}
}
