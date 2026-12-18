// ---------------------------------------------------------------------------
// clRaceStateRaceMembers.cpp - members of the race-group states reached from
// the race manager: Race::Leave, the racer-bit check, the text flush and
// TestRun::Update.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00752B60 clRaceStateRace::Leave
// 0x00753290 race_racer_bit_check_00753290
// 0x00753860 flush_text_00753860
// 0x00754640 clRaceStateTestRun::Update
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x00752B60 - Leave (slot 2): stop the per-player sound lane of the followed
// player (+0x10), reset it to -1, then release the +0x44 objects of the two
// singletons [0xEAEE60]/[0xEAEE64].
// @lift 00752B60
// @this edi   (ecx = this)
// @class clRaceStateRace
// @branches 7
// @indirect 3
void clRaceStateRace::Leave()
{
    if (followPlayer != -1) {                              // +0x10
        char *sound = reinterpret_cast<char *>(g_soundManager); // 0x00EC2A34
        if (sound != nullptr) {
            char *lane = sound + followPlayer * 0x14;      // 5 dwords per lane
            void *object = *reinterpret_cast<void **>(lane + 0x6E0);
            if (object != nullptr) {
                void **vtable = *reinterpret_cast<void ***>(object);
                if (reinterpret_cast<uint8_t (*)(void *)>(vtable[2])(object) == 0) {
                    if (sound_lane_check_008F0B00(lane + 0x6DC) != 0)
                        sound_lane_stop_008F0EE0(lane + 0x6DC, 0); // 0x008F0EE0
                }
            }
        }
        followPlayer = -1;                                // +0x10
    }

    char *first = static_cast<char *>(*reinterpret_cast<void **>(
        static_cast<char *>(g_raceSingleton60) + 0x0C));   // 0x00EAEE60
    if (*reinterpret_cast<void **>(first + 0x44) != nullptr) {
        --g_liveBlockCount;                               // 0x00EAF02C
        g_objectDeleter(*reinterpret_cast<void **>(first + 0x44)); // [0x00943480]
        *reinterpret_cast<void **>(first + 0x44) = nullptr;
    }
    char *second = static_cast<char *>(*reinterpret_cast<void **>(
        static_cast<char *>(g_raceSingleton64) + 0x0C));   // 0x00EAEE64
    if (*reinterpret_cast<void **>(second + 0x44) != nullptr) {
        --g_liveBlockCount;                               // 0x00EAF02C
        g_objectDeleter(*reinterpret_cast<void **>(second + 0x44)); // [0x00943480]
        *reinterpret_cast<void **>(second + 0x44) = nullptr;
    }
}
// 0x00753290 - scan the race scene racers (count at scene+0x78): return 1 when
// a racer with +0x348 clear has bit 2 set in its bitmap (word 2/mod, bit 2%mod).
// The state object arrives on the stack (ret 4).
// @lift 00753290
// @this none
// @branches 5
// @indirect 1
uint8_t race_racer_bit_check_00753290(void *state)
{
    char *s = static_cast<char *>(state);
    void *raceBlock = *reinterpret_cast<void **>(s + 8);
    void *scene = *reinterpret_cast<void **>(raceBlock);
    int32_t count = *reinterpret_cast<int32_t *>(static_cast<char *>(scene) + 0x78);
    if (count <= 0)
        return 0;
    for (int32_t i = 0; i < count; ++i) {
        void **vtable = *reinterpret_cast<void ***>(scene);
        char *racer = static_cast<char *>(
            reinterpret_cast<void *(*)(void *, int32_t)>(vtable[0x18 / 4])(scene, i));
        if (racer == nullptr)
            continue;
        if (*reinterpret_cast<uint8_t *>(racer + 0x348) != 0)
            continue;
        uint32_t modulus = *reinterpret_cast<uint32_t *>(racer + 0xF0);
        uint32_t word = 2u / modulus;                      // lift: div [esi+0xf0]
        uint32_t bit = 2u % modulus;
        uint32_t *bitmap = *reinterpret_cast<uint32_t **>(racer + 0xEC);
        if ((bitmap[word] & (1u << bit)) != 0)
            return 1;
    }
    return 0;
}
// 0x00753860 - flush one text/sprite object: format the string in a 0x20-byte
// stack buffer (0x006A0B20), draw it with 0x00849910 (white 1.0 vector,
// 0x80, 0x200, 2), then release the string storage when it is heap-backed
// (capacity >= 0x10) and drop the live-block count.
// @lift 00753860
// @this none
// @branches 2
// @indirect 1
void flush_text_00753860()
{
    char *text = static_cast<char *>(g_textObject);       // 0x00EAF4A4
    char buffer[0x20];                                    // [ebp-0x20]
    format_text_006A0B20(buffer);                          // 0x006A0B20
    float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    draw_text_00849910(text, white, 0x80, 0x200, 2);      // 0x00849910
    if (*reinterpret_cast<uint32_t *>(buffer + 0x14) >= 0x10) {
        void *heap = *reinterpret_cast<void **>(buffer);
        --g_liveBlockCount;                               // 0x00EAF02C
        g_objectDeleter(heap);                            // [0x00943480]
    }
    SecurityCheckCookie(g_gsCookie);                      // 0x008C68A1
}
// 0x00754640 - TestRun::Update(dt): converts dt to milliseconds, clamps the
// race time limit and the state timer, repacks the mm:ss:ms display when the
// second changes, and releases the owned object at +0x30 once 0x0064A5B0
// reports it is finished.
// @lift 00754640
// @this esi   (ecx = this)
// @class clRaceStateTestRun
// @branches 10
// @indirect 3
void clRaceStateTestRun::Update(float deltaTime)
{
    int32_t ms = FloatToInt(deltaTime / static_cast<float>(kFrameScale60)
                            * static_cast<float>(kMilliseconds1000)); // 0x008F1A20

    char *raceBlock = static_cast<char *>(this->raceBlock); // +0x08
    char *limit = *reinterpret_cast<char **>(raceBlock);

    // Race time limit: clamp remaining-ms into [+0x30, +0x34].
    int32_t remaining = *reinterpret_cast<int32_t *>(limit + 0x2C) - ms;
    if (remaining > *reinterpret_cast<int32_t *>(limit + 0x34))
        remaining = *reinterpret_cast<int32_t *>(limit + 0x34);
    else if (remaining < *reinterpret_cast<int32_t *>(limit + 0x30))
        remaining = *reinterpret_cast<int32_t *>(limit + 0x30);
    *reinterpret_cast<int32_t *>(limit + 0x2C) = remaining;
    *reinterpret_cast<uint8_t *>(limit + 0x38) = 1;

    // Racer countdown.
    timerMs -= ms;                                        // +0x10
    if (timerMs > timerMax)                               // +0x18
        timerMs = timerMax;
    else if (timerMs < timerMin)                          // +0x14
        timerMs = timerMin;
    timerDirty = 1;                                       // +0x1C

    void *scene = *reinterpret_cast<void **>(raceBlock);
    void **sceneVtable = *reinterpret_cast<void ***>(scene);
    void *sceneData = reinterpret_cast<void *(*)(void *)>(sceneVtable[0x20 / 4])(scene);
    void *cameraBlock = *reinterpret_cast<void **>(static_cast<char *>(sceneData) + 0xCC);
    void *savedId = *reinterpret_cast<void **>(static_cast<char *>(cameraBlock) + 0x1E4);

    if (lastSync != reinterpret_cast<uint32_t>(savedId)) { // +0x2C
        displayPrev2 = displayPrev;                       // +0x28 <- +0x24
        displayPrev = displayPacked;                      // +0x24 <- +0x20
        uint32_t total = timerMs;                          // +0x10
        uint32_t minutes = total / 60000;                  // two magic divides
        uint32_t seconds = (total / 1000) % 60;
        uint32_t millis = total % 1000;
        uint8_t packed[4];
        packed[0] = static_cast<uint8_t>(minutes);         // [ebp+8]
        packed[1] = static_cast<uint8_t>(seconds);         // [ebp+9]
        *reinterpret_cast<uint16_t *>(packed + 2) = static_cast<uint16_t>(millis); // [ebp+0xA]
        displayPacked = *reinterpret_cast<uint32_t *>(packed); // +0x20
        if (static_cast<int32_t>(timerMax) < 0)
            timerMs = timerMs;                            // unchanged (jl)
        else
            timerMs = (static_cast<int32_t>(timerMin) <= 0) ? 0xFFFFFFFFu : 0; // setle/and
        timerDirty = 0;                                   // +0x1C
        lastSync = reinterpret_cast<uint32_t>(savedId);   // +0x2C
    }

    if (ownedObject != nullptr) {                          // +0x30
        void *racers[8];
        for (int i = 0; i < 8; ++i) {
            void *racer = reinterpret_cast<void *(*)(void *, int32_t)>(sceneVtable[0x18 / 4])(scene, i);
            racers[i] = racer;
        }
        if (race_owned_dispatch_0064A5B0(ownedObject, racers) != 0) {
            if (ownedObject != nullptr) {
                --g_liveBlockCount;                       // 0x00EAF02C
                g_objectDeleter(ownedObject);              // [0x00943480]
                ownedObject = nullptr;                    // +0x30
            }
        }
    }
}
}
