// ---------------------------------------------------------------------------
// clRaceStateCont3.h - B21-race continuation 3: the last deferred live-path
// helpers of the race state machine.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007541F0.c, lift/00753570.c, lift/00753740.c; the type corpus
//           entries mkdx_cl_race_state_test_run (vtable 0x009F43A0),
//           mkdx_cl_race_state_race (vtable 0x009F4360) and
//           mkdx_cl_race_block; docs/plans/re/race-flow.md, race-state.md.
//
// Layout comments (+0xNN) are byte offsets in the guest object. Where the
// evidence does not decide a field's meaning the name is neutral and the
// comment says so; nothing is invented to fill a gap.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>

namespace mkdx {

struct clRaceBlock;
struct clRaceScene;
struct clRacerList;
struct clRacerStatus;

// ---------------------------------------------------------------------------
// Race globals (addresses are the GVA operands of the lifts).
// ---------------------------------------------------------------------------
extern void *g_guestDelete;       // 0x00943480  guest operator delete (called through the pointer)
extern void *g_raceGlobal60;      // 0x00EAEE60  task-owner singleton (role not established)
extern void *g_raceGlobal64;      // 0x00EAEE64  second task-owner singleton
extern int32_t g_liveBlockCount;  // 0x00EAF02C  live guest-block counter (decremented before every free)
extern uint8_t g_autoKartMode;    // 0x00EB90A8  auto-kart / battle-style flag (race-flow.md §1.1, name LIKELY)
extern void *g_object_EBBB78;     // 0x00EBBB78  singleton released through vtable slot 0
extern uint16_t g_word_EBBB7C;    // 0x00EBBB7C  companion word of the singleton above
extern void *g_object_EBBC40;     // 0x00EBBC40  singleton released through vtable slot 0
extern uint16_t g_word_EBBC44;    // 0x00EBBC44  companion word of the singleton above
extern void *g_cell_EC2A40;       // 0x00EC2A40  holder: its first dword is the object with +0x344/+0x348
extern void *g_manager_EC2A34;    // 0x00EC2A34  manager indexed at +0x678 / +0x6E0 (role not established)
extern void *g_raceData;          // 0x00EAEE7C  clRaceData (8-byte wrapper, +4 = settings)
extern int32_t g_gameMode;        // 0x00EB8F88  game mode (race-flow.md §1.1)
extern int32_t g_courseId;        // 0x00EB8FA4  course id
extern int32_t g_cupId;           // 0x00EB8FAC  cup id
extern int32_t g_raceField90;     // 0x00EB8F90  selector flag beside the cup id (role not established)
extern int32_t g_idTableA[];      // 0x00A79CA0  id table A (contents only; meaning not established)
extern int32_t g_idTableB[];      // 0x00A79B64  id table B
extern int32_t g_idTableC[];      // 0x00A79B6C  id table C (== table B offset by two entries)

// ---------------------------------------------------------------------------
// clRaceStateInterface - common prefix of every race state (type corpus
// mkdx_cl_race_state_interface, CONFIRMED).
// ---------------------------------------------------------------------------
struct clRaceStateInterface {
    void *vtable;            // +0x0000
    void *owner;             // +0x0004  clRaceManager
    clRaceBlock *race_block; // +0x0008  == owner+0x48
    int32_t state_id;        // +0x000C
};

// ---------------------------------------------------------------------------
// clRaceStateRace - state 5 (type corpus mkdx_cl_race_state_race).
// ---------------------------------------------------------------------------
struct clRaceStateRace : clRaceStateInterface {
    int32_t follow_player;          // +0x0010  racer index this state follows; -1 = none (corpus CONFIRMED)
    uint8_t goal_reached;            // +0x0014  latched when the followed racer reaches the goal
    uint8_t pad_0015[0x3];           // +0x0015
    int32_t lap_index;              // +0x0018  refreshed from [[raceScene+0xCC]+0x1D4]
    float remaining_time_s;         // +0x001C  clRaceBlock+0x1C / 1000.0
    uint8_t time_warning_latched;   // +0x0020  one-shot time-low latch
    uint8_t pad_0021[0x3];           // +0x0021
};

// ---------------------------------------------------------------------------
// clRaceStateTestRun - state 10 (type corpus mkdx_cl_race_state_test_run,
// vtable 0x009F43A0: slot 0 0x7541A0, slot 1 0x7541F0, slot 2 0x7545F0,
// slot 3 0x754640, slot 4 0x625D90).
// ---------------------------------------------------------------------------
struct clTestRunOwnedObject {
    int32_t field_00;  // +0x0000
    int32_t field_04;  // +0x0004
    uint8_t field_08;  // +0x0008
    // +0x0009..0x000C are never written by the guest: NOT ESTABLISHED.
};

struct clRaceStateTestRun : clRaceStateInterface {
    uint32_t timer_ms;                  // +0x0010  millisecond timer
    uint32_t timer_min;                 // +0x0014  lower clamp
    uint32_t timer_max;                 // +0x0018  upper clamp
    uint8_t timer_dirty;                // +0x001C
    uint8_t pad_001D[0x3];              // +0x001D
    uint32_t display_packed;            // +0x0020  packed M:S:ms
    uint32_t display_prev;              // +0x0024
    uint32_t display_prev2;             // +0x0028
    uint32_t last_sync;                 // +0x002C  compared with [[race_block]+0xCC]+0x1E4
    clTestRunOwnedObject *owned_object; // +0x0030  owned 0xC-byte object

    void Init();                        // 0x007541F0 (slot 1)
};

// ---------------------------------------------------------------------------
// clRaceData - 8-byte wrapper (type corpus mkdx_cl_race_data).
// ---------------------------------------------------------------------------
struct clRaceDataSettings {
    uint8_t pad_0000[0x10];  // +0x0000
    int32_t laps;           // +0x0010
    int32_t time_limit_s;   // +0x0014
};

struct clRaceData {
    void *vtable;                   // +0x0000
    clRaceDataSettings *settings;   // +0x0004
};

// ---------------------------------------------------------------------------
// clRaceScene - only +0x48 is touched here (the GO flag of race-flow.md
// §6.2).
// ---------------------------------------------------------------------------
struct clRaceScene {
    uint8_t pad_0000[0x48];  // +0x0000
    uint8_t goFlag;         // +0x0048
};

// ---------------------------------------------------------------------------
// clRaceBlock - embedded in clRaceManager at +0x48 (type corpus
// mkdx_cl_race_block; +0x00 holds the racer-list pointer, which the corpus
// leaves reserved).
// ---------------------------------------------------------------------------
struct clRaceBlock {
    clRacerList *racer_list;  // +0x0000
    void *rank_a;             // +0x0004
    void *rank_b;             // +0x0008
    void *rank_c;             // +0x000C
    void *frame_bitmap;       // +0x0010
    uint32_t frame_bitmap_n;  // +0x0014
    uint32_t frame_bitmap_used; // +0x0018
    int32_t remaining_ms;     // +0x001C  Timer B
    int32_t remaining_min_ms; // +0x0020
    int32_t remaining_max_ms; // +0x0024
    uint8_t remaining_dirty;  // +0x0028
    uint8_t pad_0029[0x3];     // +0x0029
    int32_t elapsed_ms;       // +0x002C  Timer A
    int32_t elapsed_min_ms;   // +0x0030
    int32_t elapsed_max_ms;   // +0x0034
    uint8_t elapsed_dirty;    // +0x0038
    uint8_t pad_0039[0xF];     // +0x0039
    clRaceScene *scene;       // +0x0048
};

// ---------------------------------------------------------------------------
// clRacerList - the object at [clRaceBlock+0x00]. It owns a vtable and, at
// +0x04, two 0x10-byte groups of three racer-like objects. +0x78 is the racer
// count. The names are descriptive: only the offsets and the vtable slots are
// proven.
// ---------------------------------------------------------------------------
struct clRacerGroup {
    void *members[3];     // +0x0000
    uint8_t reserved_0C[4]; // +0x000C  never accessed: NOT ESTABLISHED
};

struct clRacerList {
    void *vtable;           // +0x0000
    clRacerGroup groups[2]; // +0x0004
    uint8_t pad_0024[0x54];  // +0x0024
    int32_t racerCount;     // +0x0078
};

// ---------------------------------------------------------------------------
// Racer fields used here (offsets from the lift; the type corpus calls
// [racer+0xEC]/[racer+0xF0] the flag bit array and its modulus).
// ---------------------------------------------------------------------------
struct clRacerStatus {
    uint8_t pad_0000[0x1D4];  // +0x0000
    int32_t rank;            // +0x01D4
    uint8_t pad_01D8[0xC];    // +0x01D8
    int32_t lap;             // +0x01E4
};

struct clRacerView {
    uint8_t pad_0000[0xCC];  // +0x0000
    clRacerStatus *status;  // +0x00CC
    uint8_t pad_00D0[0x1C];  // +0x00D0
    uint32_t *bitmap;       // +0x00EC  flag bit array
    uint32_t modulus;       // +0x00F0  bits per word
    uint8_t pad_00F4[0x234]; // +0x00F4
    int32_t progress;       // +0x0328  progress scalar (race-state.md rank algorithm)
    uint8_t pad_032C[0x1C];  // +0x032C
    uint8_t gateFlag;       // +0x0348
    uint8_t pad_0349[0x3];   // +0x0349
};

// Per-racer camera cell at [racer+0xC40]. +0x04 is an array of 0x10-byte
// entries, +0x94 its count.
struct clCameraEntry {
    int32_t field_00;   // +0x0000
    uint8_t pad_04[0xC]; // +0x0004
};

struct clRacerCameraCell {
    void *field_00;              // +0x0000
    clCameraEntry entries[9];    // +0x0004  (0x90 bytes)
    int32_t entryCount;          // +0x0094
    uint8_t pad_0098[0x10];       // +0x0098
    int32_t field_A8;            // +0x00A8
    int32_t field_AC;            // +0x00AC
    uint8_t pad_00B0[0xC];        // +0x00B0
    int32_t field_BC;            // +0x00BC
    uint8_t pad_00C0[0x4];        // +0x00C0
    int32_t field_C4;            // +0x00C4
};

// Task-owner chain used by the two singletons: [global] -> +0x0C node, the
// node's +0x44 slot holds an owned racer reference.
struct clTaskNode {
    uint8_t pad_0000[0x44]; // +0x0000
    void *released;        // +0x0044
};

struct clTaskOwner {
    uint8_t pad_0000[0xC]; // +0x0000
    clTaskNode *task;     // +0x000C
};

struct clRacerReference {
    void *racer;  // +0x0000
    float value;  // +0x0004
};

// ---------------------------------------------------------------------------
// Vtable helpers. Slots are addressed by their byte offset so the source keeps
// the number the lift shows.
// ---------------------------------------------------------------------------
inline void *InvokeSlotPtr(void *object, size_t slotByte)
{
    void **vtable = *static_cast<void ***>(object);
    typedef void *(*Fn)(void *);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}

inline int32_t InvokeSlotInt(void *object, size_t slotByte)
{
    void **vtable = *static_cast<void ***>(object);
    typedef int32_t (*Fn)(void *);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}

inline void *InvokeSlotIndex(void *object, size_t slotByte, int32_t index)
{
    void **vtable = *static_cast<void ***>(object);
    typedef void *(*Fn)(void *, int32_t);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object, index);
}

inline void InvokeRelease(void *object, int32_t deleting)
{
    void **vtable = *static_cast<void ***>(object);
    typedef void (*Fn)(void *, int32_t);
    reinterpret_cast<Fn>(vtable[0])(object, deleting);
}

// ---------------------------------------------------------------------------
// Reconstructed entry points.
// ---------------------------------------------------------------------------
void race_updateFinalLapHud_00753570(clRaceStateRace *self);       // 0x00753570 (ABI: self on the stack)
void race_updateFollowTarget_00753740(clRaceStateRace *self);      // 0x00753740 (ABI: this in EDI)

// ---------------------------------------------------------------------------
// Out-of-slice callees. The comment gives the register ABI the lift shows;
// only the arguments the callee provably reads are modelled.
// ---------------------------------------------------------------------------
void *guest_new(uint32_t size);                                   // 0x00830CA0  cdecl
void race_manager_update_00749430();                              // 0x00749430  no arguments
void racerCameraUpdate_006CE820(void *racer, void *cameraCell, float value); // 0x006CE820  this=EDI(racer), stack=(cameraCell, value)
void racerFlagApply_0065FEA0(void *racer, uint8_t flag);           // 0x0065FEA0  this=EDI(racer), stack=(flag)
void soundSlotEvent_004B7D00(void *owner, int32_t slot, int32_t arg); // 0x004B7D00  owner=ECX, slot=EAX, arg=stack
void hudSlotCommand_004B7AC0(void *owner, int32_t a, int32_t b, int32_t slot); // 0x004B7AC0  stack=(owner, a, b), slot=EDI
uint32_t resolveHudCategory_0076A5E0(uint32_t *value);             // 0x0076A5E0  value pointer in ESI; returns the HUD category
int32_t resolve_0069E4F0(int32_t value, int32_t flag);             // 0x0069E4F0  cdecl
int32_t racerRank_0065F0C0(void *racer);                           // 0x0065F0C0  racer in EAX
int32_t handleInit_004B75D0(void *owner, int32_t id, int32_t reg_ecx, int32_t reg_edx); // 0x004B75D0  ECX/EDX are arguments too
void soundSlotStop_0076A540(int32_t slot, int32_t arg);            // 0x0076A540  slot=EAX, arg=stack

} // namespace mkdx
