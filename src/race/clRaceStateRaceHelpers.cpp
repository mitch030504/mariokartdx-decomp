// ---------------------------------------------------------------------------
// clRaceStateRaceHelpers.cpp - small helpers of the race group reached from
// the race states: mode setter, course-table lookups, count scaling and the
// course-id selection.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x005F7E20 race_mode_setter_005F7E20
// 0x0069E490 lookup_0069E490
// 0x0069E4F0 resolve_0069E4F0
// 0x006A0AF0 count_scale_006A0AF0
// 0x0076A5E0 race_mode_slot_0076A5E0
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x005F7E20 - store `value` at object+8 unless the mode object [0xEAEEB4]
// exists and is in the (2, 2) configuration. ret 8; object in EAX, value on
// the stack.
// @lift 005F7E20
// @this none
// @branches 3
// @indirect 0
void race_mode_setter_005F7E20(void *object, uint32_t value)
{
    void *mode = g_raceGlobalB4;                           // 0x00EAEEB4
    if (mode != nullptr &&
        *reinterpret_cast<uint32_t *>(static_cast<char *>(mode) + 0x20) == 2 &&
        *reinterpret_cast<uint32_t *>(static_cast<char *>(mode) + 0x24) == 2)
        return;
    *reinterpret_cast<uint32_t *>(static_cast<char *>(object) + 8) = value;
}
// 0x0069E490 - find `key` (in EDI) in the two five-entry tables at
// [0x00A8F4F8]: each table is {base, 5 slots} and a slot matches when its
// pointed-to first dword equals the key. Returns the table base or null.
// @lift 0069E490
// @this none
// @branches 5
// @indirect 0
void *lookup_0069E490(void *key)
{
    for (int table = 0; table < 2; ++table) {
        uint8_t *base = reinterpret_cast<uint8_t *>(
            reinterpret_cast<uint32_t *>(g_lookupTable)[table]); // 0x00A8F4F8
        for (int slot = 0; slot < 5; ++slot) {
            if (base == nullptr)
                break;
            void *entry = *reinterpret_cast<void **>(base + 4 + slot * 4);
            if (entry == nullptr)
                break;
            if (*reinterpret_cast<void **>(entry) == key)
                return base;
        }
    }
    return nullptr;
}
// 0x0069E4F0 - resolve `index` through the table found by lookup(key): the
// slot whose first dword equals the key gives an array, and element `index`
// of that array is returned. Returns 0x16 when nothing matches.
// @lift 0069E4F0
// @this none
// @branches 4
// @indirect 0
int32_t resolve_0069E4F0(void *key, int32_t index)
{
    uint8_t *table = reinterpret_cast<uint8_t *>(lookup_0069E490(key)); // 0x0069E490
    if (table != nullptr && *reinterpret_cast<void **>(table + 4) != nullptr) {
        uint32_t slot = 0;
        void *entry = *reinterpret_cast<void **>(table + 4);
        while (*reinterpret_cast<void **>(entry) != key) {
            entry = *reinterpret_cast<void **>(table + 8 + slot * 4);
            ++slot;
            if (entry == nullptr)
                break;
        }
        if (entry != nullptr) {
            void *array = *reinterpret_cast<void **>(table + 4 + slot * 4);
            return *reinterpret_cast<int32_t *>(
                static_cast<char *>(array) + 4 + index * 4);
        }
    }
    return 0x16;
}
// 0x006A0AF0 - scale the dword at [EAX] by 1/1000.0 (0x00A179B0) and return
// it as a float in ST0; zero when the dword is zero.
// @lift 006A0AF0
// @this none
// @branches 1
// @indirect 0
float count_scale_006A0AF0(const int32_t *value)
{
    if (*value == 0)
        return 0.0f;
    return static_cast<float>(*value) / static_cast<float>(kMilliseconds1000);
}
// 0x0076A5E0 - choose the course entry for the current mode. In modes
// 3/4/6/8 the entry is [0x00A79CA0][courseId]; otherwise it is
// [0x00A79CA0][resolve(courseGlobal, g_raceGlobal90 != 0)]. Writes the entry
// to *out and returns the HUD category (0x11 or 0x43).
// @lift 0076A5E0
// @this none
// @branches 5
// @indirect 0
int32_t race_mode_slot_0076A5E0(int32_t *out)
{
    int32_t mode = g_gameMode;                             // 0x00EB8F88
    if (mode != 4 && mode != 6 && mode != 3 && mode != 8) {
        int32_t selector = *reinterpret_cast<int32_t *>(0x00EB8FAC); // g_raceGlobalAC
        uint32_t flag = g_raceGlobal90 != 0 ? 1u : 0u;     // 0x00EB8F90
        int32_t index = resolve_0069E4F0(reinterpret_cast<void *>(selector), static_cast<int32_t>(flag)); // 0x0069E4F0
        *out = static_cast<int32_t>(g_courseTable[index]); // 0x00A79CA0
    } else {
        *out = g_courseTable[g_courseId];                  // 0x00A79CA0, 0x00EB8FA4
    }
    if (*out >= 9)
        return 0x11;
    return (*out < 7) ? 0x43 : 0x11;
}
}
