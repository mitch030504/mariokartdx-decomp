// ---------------------------------------------------------------------------
// clRaceStateStartCount.cpp - race state 4 (READY/1/2/3/GO) initialisation.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x007538E0 clRaceStateStartCount::Init
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
#include "mkdx/race/cont2_common.h"
#include "mkdx/race/clRaceStateStartCount.h"
namespace mkdx {
// Marks one racer's bitmap word: the lift divides edx:eax = 0 by the racer's
// +0xF0 modulus, so the word and bit are both 0, then ORs 1 into +0xEC[word].
static void MarkRacerBit(void *racerObject)
{
    char *racer = static_cast<char *>(racerObject);
    uint32_t modulus = *reinterpret_cast<uint32_t *>(racer + 0xF0);
    uint32_t word = 0u / modulus;                          // lift: div [esi+0xf0]
    uint32_t bit = 0u % modulus;
    uint32_t *bitmap = *reinterpret_cast<uint32_t **>(racer + 0xEC);
    bitmap[word] |= 1u << bit;
}
uint8_t g_autoKartMode = 0;   // 0x00EB90A8
void *g_startGate = nullptr;  // 0x00EC2A30
void *g_sceneObjectA = nullptr; // 0x00EBBC40
uint16_t g_sceneWordA = 0;      // 0x00EBBC44
void *g_sceneObjectB = nullptr; // 0x00EBBB78
uint16_t g_sceneWordB = 0;      // 0x00EBBB7C
namespace {

// Mark bit `flagBit` in every racer's flag array: the eight-slot loop at
// 0x007538F8 (Init, bit 0 set) and 0x00752524 (Leave, bit 5 cleared).
void ForEachRacerBits(clRacerSlots *slots, uint32_t flagBit, bool set)
{
    for (int i = 0; i < 8; i++) {
        clRacerBitsView *racer = static_cast<clRacerBitsView *>(slots->racers[i]);
        if (racer == nullptr) continue;
        if (set) RacerBitsSet(racer->bitmap, racer->modulus, flagBit);
        else RacerBitsClear(racer->bitmap, racer->modulus, flagBit);
    }
}

} // namespace
// @lift 007538E0
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateStartCount
// @branches 15
// @indirect 2
// @extra 0x28 (float accesses via rdf32/wrf32, not matched by the integer access regex)
void clRaceStateStartCount::Init()
{
    clRacerSlots *slots =
        static_cast<clRaceBlockView *>(this->raceBlock)->racerSlots;
    ForEachRacerBits(slots, 0, true);            // 0x007538F8: set bit 0

    initialize_helper_00626050(slots, 1);        // 0x0075399F
    initialize_helper_006260C0(slots);           // 0x007539A9

    // Pre-roll choice (race-state.md §A1): short, long, or the 3000 ms default.
    uint32_t preRoll;
    if (static_cast<int32_t>(m_count_high) < 3000) {
        preRoll = m_count_high;                 // 0x007539B1..B9
    } else if (static_cast<int32_t>(m_count_low) > 3000) {
        preRoll = m_count_low;                  // 0x007539BB..C3
    } else {
        preRoll = 3000;                         // 0x007539C5
    }
    m_count = preRoll;                          // 0x007539CA
    flag_1C = 0;                                // 0x007539CD
    flag_24 = 0;                                // 0x007539D4

    // Time limit: settings seconds -> ms, clamped to the race block bounds.
    clRaceBlockView *block = static_cast<clRaceBlockView *>(this->raceBlock);
    clRaceDataSettingsView *settings =
        reinterpret_cast<clRaceSettingsView *>(g_raceSettings)->settings;
    int32_t ms = settings->time_limit_s * 1000;  // 0x007539E7
    if (ms > block->remaining_max_ms) {          // 0x007539F2
        ms = block->remaining_max_ms;
    } else if (ms < block->remaining_min_ms) {   // 0x007539FA
        ms = block->remaining_min_ms;
    }
    block->remaining_ms = ms;                   // 0x007539FE
    block->remaining_dirty = 0;                 // 0x00753A01

    if (g_startGate != nullptr) {               // 0x00753A05
        static_cast<clStartGateHud *>(g_startGate)->word_6B4 = 0x0101;
    }
    if (g_autoKartMode != 0) {                   // 0x00753A19
        m_timer = g_float60;                    // 0x00992374 = 60.0f
    }
    // 0x00753A2B: fcomp(0.0, m_timer); jne when m_timer > 0.
    if (!(m_timer > 0.0f)) {
        clRaceSceneGo *scene = static_cast<clRaceSceneGo *>(block->scene);
        if (scene != nullptr) scene->goFlag = 1; // 0x00753A41
    }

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
    config_byte = g_autoKartMode;                // 0x00753A89
    helper_00749430();                          // 0x00753A8C
}
// @lift 00753AB0
// @this esi   (esi = ecx at entry)
// @class clRaceStateStartCount
// @branches 9
// @indirect 0
// @extra 0x28 (float accesses via rdf32/wrf32, not matched by the integer access regex)
void clRaceStateStartCount::Update(float deltaTime)
{
    if (config_byte != 0) {                      // 0x00753AB7
        void *hud = *reinterpret_cast<void **>(
            reinterpret_cast<uint8_t *>(g_raceManager) + 0x90);
        if (hud != nullptr && start_count_helper_006A9F40(hud)) {
            config_byte = 0;                    // 0x00753AD5
        }
    }
    // 0x00753AD9: fcom(0.0, m_timer); jp when m_timer <= 0 (or unordered).
    if (m_timer > 0.0f) {
        m_timer -= deltaTime;                   // 0x00753AE5..F1
        if (!(m_timer > 0.0f)) {                 // 0x00753AF4..FB
            clRaceBlockView *block =
                static_cast<clRaceBlockView *>(this->raceBlock);
            clRaceSceneGo *scene = static_cast<clRaceSceneGo *>(block->scene);
            if (scene != nullptr) scene->goFlag = 1;  // 0x00753B07
        }
    } else {
        // 0x00753B0D: drop the compared value.
    }
    if (flag_24 != 0) goto callHelper;           // 0x00753B13
    {
        uint8_t result = start_count_helper_00753B40(this);  // 0x00753B16
        if (result != 0) return;                 // 0x00753B1D
        if (flag_24 == result) return;           // 0x00753B1F..22
    }
callHelper:
    start_count_helper_00753CA0(this, deltaTime); // 0x00753B2C
}
}
// ---------------------------------------------------------------------------
// clRaceStateStartCount.cpp - race state 4 (Init 0x007538E0, Update 0x00753AB0)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007538E0.c, lift/00753AB0.c; race-state.md §A1;
//           race-flow.md §6.2; type corpus mkdx_cl_race_state_start_count.
// ---------------------------------------------------------------------------
