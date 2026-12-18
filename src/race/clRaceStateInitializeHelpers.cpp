// ---------------------------------------------------------------------------
// clRaceStateInitializeHelpers.cpp - race-scene sync helper and the MSVC
// vector reserve reached from clRaceStateInitialize::Leave.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00625EF0 sync_race_scene_00625EF0
// 0x008915C0 VectorReserve
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x00625EF0 - per-frame sync of the eight racers with the race scene. For
// each racer with a camera block (+0xCC) it recomputes the smoothed camera
// value (clamped to the previous one, rounded up by 0.5), copies a 0x40-byte
// matrix, updates the racer through 0x00658C30/0x0064EE00 and, when the
// racer's gate byte +0x348 is set, latches +0x1C8 in its camera object and
// lets it update itself with 1.0 before refreshing the app camera manager.
// @lift 00625EF0
// @this none   (race scene at [ebp+8]; racer in EBX)
// @branches 6
// @indirect 1
void sync_race_scene_00625EF0(void *scene)
{
    char *sceneBytes = static_cast<char *>(scene);
    char *racerSlot = sceneBytes + 4;                      // [ebp+8] + 4
    int count = 8;                                        // [esp+0x10]
    float smoothed = 0.0f;                                // [esp+0xF4]
    do {
        void *racer = *reinterpret_cast<void **>(racerSlot);
        racerSlot += 4;
        if (racer == nullptr)
            continue;
        char *r = static_cast<char *>(racer);
        if (*reinterpret_cast<uint32_t *>(r + 0xCC) == 0)
            continue;

        float matrixOut[0x10];                            // [esp+0xC0]
        race_scene_query_00741260(g_raceGlobal84,
            *reinterpret_cast<void **>(r + 0x320), matrixOut); // 0x00741260

        float threshold = *reinterpret_cast<float *>(&matrixOut[0x10]); // [esp+0x1C]
        float value = 0.0f;                               // [esp+0x34] after 0x008745D0
        helper_008745D0(&value, matrixOut, threshold);    // 0x008745D0
        if (value != kCameraSentinel) {                    // 0x00A17F38 = -1000.0
            float rounded = value + static_cast<float>(kHalfDouble);
            if (rounded > threshold)
                smoothed = rounded;                       // [esp+0xF4]
        }

        float matrixCopy[0x10];
        for (int i = 0; i < 0x10; ++i)                     // rep movsd 0x10 dwords
            matrixCopy[i] = matrixOut[i + 0x10];

        racer_update_00658C30(racer, matrixCopy);          // 0x00658C30
        racer_update_0064EE00(racer, nullptr, 1.0f);       // 0x0064EE00

        if (*reinterpret_cast<uint8_t *>(r + 0x348) != 0) {
            void *cameraCell = *reinterpret_cast<void **>(r + 0xD4);
            void *cameraObject = *reinterpret_cast<void **>(cameraCell);
            *reinterpret_cast<uint32_t *>(static_cast<char *>(cameraObject) + 0x1C8) = 1;
            void **vtable = *reinterpret_cast<void ***>(r);
            typedef void (*SlotFn)(void *, float);
            reinterpret_cast<SlotFn>(vtable[0x44 / 4])(r, 1.0f); // indirect, slot 17
            AppCameraManagerUpdate(g_attractLoader);      // 0x00EAF4B0, 0x008324F0
        }
    } while (--count != 0);
    (void)smoothed;                                       // written back to the guest stack slot only
    SecurityCheckCookie(g_gsCookie);                      // 0x008C68A1
}
// 0x008915C0 - MSVC std::vector reserve: vector in EAX, requested extra
// capacity in ECX. Grows to max(requested + size, old + old/2) bounded by the
// 0x3FFFFFFF element limit and reallocates through 0x00856EE0; throws
// length_error (0x008B2BC6) when the request cannot fit.
// @lift 008915C0
// @this none   (vector in EAX, count in ECX)
// @branches 4
// @indirect 0
void VectorReserve(IntVector *vector, uint32_t requested)
{
    uint32_t size = (reinterpret_cast<uintptr_t>(vector->end) -
                     reinterpret_cast<uintptr_t>(vector->begin)) >> 2;
    if (requested > 0x3FFFFFFFu - size)                    // lift 008915D3..008915D7
        throw_length_error_008B2BC6(reinterpret_cast<void *>(0x0099C72C));
    uint32_t needed = requested + size;
    uint32_t capacity = (reinterpret_cast<uintptr_t>(vector->capacity) -
                         reinterpret_cast<uintptr_t>(vector->begin)) >> 2;
    if (needed > capacity) {
        uint32_t half = capacity >> 1;
        uint32_t grown = (half <= 0x3FFFFFFFu - capacity) ? capacity + half : 0;
        if (grown < needed)
            grown = needed;
        vector_reallocate_00856EE0(vector, grown);        // 0x00856EE0
    }
}
}
