// ---------------------------------------------------------------------------
// clRaceStateRaceFollow.cpp - clRaceStateRace follow-target helper
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00753740.c; type corpus mkdx_cl_race_state_race
//           (follow_player +0x10 CONFIRMED) and mkdx_cl_race_block;
//           docs/plans/re/race-state.md (rank algorithm).
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceStateCont3.h"
namespace mkdx {
// 0x00753740 - called from clRaceStateRace::Update (0x00752D66) with self in
// EDI. If the followed racer has not yet set flag bit 2, scans the racer list
// and re-selects the follow target: a racer with rank 2 that is at least 25
// progress units away becomes the target (through the handle pool), otherwise
// the current target handle is stopped and reset to -1.
// @lift 00753740
// @this edi
// @class clRaceStateRace
// @branches 13
// @indirect 3
void race_updateFollowTarget_00753740(clRaceStateRace *self)
{
    clRacerList *list = *reinterpret_cast<clRacerList **>(self->race_block);

    // 0x753743..0x753775: leave once the followed racer has flag bit 2.
    void *racer0 = InvokeSlotPtr(list, 0x20); // virtual slot 0x20
    {
        clRacerView *view = static_cast<clRacerView *>(racer0);
        uint32_t word = 2u / view->modulus;
        uint32_t bit = 2u % view->modulus;
        if ((view->bitmap[word] & (1u << bit)) != 0)
            return;
    }

    // 0x75377B..0x7537A1: the reference racer and the scan bound.
    racer0 = InvokeSlotPtr(list, 0x20);
    void *targetRacer = racer0; // [ebp-4]
    if (racer0 == nullptr)
        return;
    int32_t count = list->racerCount; // [eax+0x78], [ebp-8]
    if (count <= 0)
        return;

    int32_t found = -1; // ebx
    for (int32_t i = 0; i < count; ++i) {
        void *racer = InvokeSlotIndex(list, 0x18, i); // virtual slot 0x18
        if (racer == nullptr)
            continue;
        clRacerView *view = static_cast<clRacerView *>(racer);
        if (view->gateFlag != 0) // +0x348
            continue;

        bool useSharedTail = true;
        if (racerRank_0065F0C0(targetRacer) == 1) {
            clRacerStatus *status = view->status; // +0xCC
            if (status == nullptr)
                continue;
            if (status->rank != 2) // +0x1D4
                continue;
            int32_t delta = view->progress - // +0x328 both sides
                static_cast<clRacerView *>(targetRacer)->progress;
            uint32_t magnitude = delta < 0
                ? 0u - static_cast<uint32_t>(delta)
                : static_cast<uint32_t>(delta);
            if (static_cast<int32_t>(magnitude) >= 0x19) {
                useSharedTail = false;
                if (self->follow_player != found)
                    continue;
                if (g_manager_EC2A34 != nullptr) {
                    // 0x4B75D0: ECX and EDX are arguments too (both 0 here).
                    self->follow_player =
                        handleInit_004B75D0(g_manager_EC2A34, 0x6E7, 0, 0);
                } else {
                    self->follow_player = found;
                }
            }
        }
        if (!useSharedTail)
            continue;

        // Shared tail: release the previous target handle.
        if (self->follow_player == found)
            continue;
        soundSlotStop_0076A540(self->follow_player, 0); // slot in EAX, arg on the stack
        self->follow_player = found;
    }
}
}
