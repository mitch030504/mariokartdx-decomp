// ---------------------------------------------------------------------------
// clRaceStatePreStartDemo.cpp - race state 2 (pre-start demo).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00752470 clRaceStatePreStartDemo::Leave (slot 2)
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
#include "mkdx/race/cont2_common.h"
#include "mkdx/race/clRaceStatePreStartDemo.h"
namespace mkdx {
// Clears one racer's bit in its bitmap: the lift divides edx:eax = 5 by the
// racer's +0xF0 modulus, giving word 5/mod and bit 5%mod, then ANDs the
// complement into +0xEC[word].
static void ClearRacerBit(void *racerObject)
{
    char *racer = static_cast<char *>(racerObject);
    uint32_t modulus = *reinterpret_cast<uint32_t *>(racer + 0xF0);
    uint32_t word = 5u / modulus;                          // lift: div [esi+0xf0]
    uint32_t bit = 5u % modulus;
    uint32_t *bitmap = *reinterpret_cast<uint32_t **>(racer + 0xEC);
    bitmap[word] &= ~(1u << bit);
}
// @lift 00752470
// @this none   (this arrives in ecx; esi is reused for the racer objects)
// @class clRaceStatePreStartDemo
// @branches 13
// @indirect 3
void clRaceStatePreStartDemo::Leave()
{
    // 0x75247A: release the attract loader's camera selection.
    clAttractLoaderView *loader =
        static_cast<clAttractLoaderView *>(g_attractLoader);   // 0x00EAF4B0
    if (loader->field_EEC != 0) {
        loader->field_EEC = 0;                              // 0x75248E
        loader->field_EE8 = loader;                        // 0x752494
        if (loader->field_EFC == 0 && loader->field_EF0 > 0.0f) {
            loader->field_EE8 = loader->cameraBlock_D40;
        }
        if (loader->field_F00 != 0) {
            loader->field_EE8 = loader->cameraBlock_9F0;
        }
        helper_008324F0(loader);                            // 0x7524D2
    }

    // 0x7524D7: release the two scene objects.
    g_sceneWordA = 0;
    if (g_sceneObjectA != nullptr) {
        ReleaseObjectSlot0(g_sceneObjectA, 1);
        g_sceneObjectA = nullptr;
    }
    g_sceneWordB = 0;
    if (g_sceneObjectB != nullptr) {
        ReleaseObjectSlot0(g_sceneObjectB, 1);
        g_sceneObjectB = nullptr;
    }

    // 0x752515: clear flag bit 5 on the eight racers.
    clRacerSlots *slots = static_cast<clRacerSlots *>(
        *reinterpret_cast<void **>(raceBlock));
    for (int i = 0; i < 8; i++) {
        clRacerBitsView *racer = static_cast<clRacerBitsView *>(slots->racers[i]);
        if (racer != nullptr) RacerBitsClear(racer->bitmap, racer->modulus, 5);
    }

    // 0x7525DA: hand the racer array to the helper when +0x18 is set.
    if (field_18 != 0) {
        void *racers[8] = {nullptr};
        clRacerList *list =
            static_cast<clRacerList *>(*reinterpret_cast<void **>(raceBlock));
        for (int i = 0; i < 8; i++) racers[i] = list->GetRacer(i);
        helper_0064A6B0(racers);                            // 0x75261A
    }
}
}
// ---------------------------------------------------------------------------
// clRaceStatePreStartDemo.cpp - race state 2, Leave (0x00752470)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00752470.c.
// ---------------------------------------------------------------------------
