// ---------------------------------------------------------------------------
// clRaceManagerRank.h - per-frame rank ordering (0x00430460)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00430460.c (the only ground truth for behaviour), the type
//           corpus entries mkdx_cl_race_state_* / mkdx_cl_race_block and
//           docs/plans/re/race-state.md (rank algorithm) / race-flow.md §6.3.
//
// 0x00430460 is a free function, not a method: it is called with the rank
// object at [clRaceManager+0x4C] and the frame delta on the stack
// (0x00749243 in the race-manager update, and 0x00430445 with dt = 0.0f from
// the rank-object update 0x00430370). It has no `this` register, so the L1
// field check does not apply to it.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "cont2_common.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Constants read from the image by 0x00430460 (values dumped with tools/pe.py).
// ---------------------------------------------------------------------------
extern float g_rankEmptyKey;            // 0x00992308  -100.0f, key of an empty slot
extern float g_rankNoProgress;          // 0x00992668  -1.0f, bonus when racer bit 1 is clear
extern const double g_rankFinishedBias; // 0x00A176C0  10000.0, added to a carried rank
extern const double g_rankOne;          // 0x00A176D0  1.0
extern const double g_rankUpperEdge;    // 0x00A179A8  0.9
extern const double g_rankLowerEdge;    // 0x00A17D78  -0.9
extern const double g_rankWrapEdge;     // 0x00A17D80  0.1

// ---------------------------------------------------------------------------
// One sort entry. 0x00430460 keeps eight of them on the stack at [esp+0x48],
// 8 bytes each: the racer index (int) then the sort key (float). The sort is
// descending on the float key; equal keys are swapped (see the comparator note
// in SELFCHECK-fragment.md).
// ---------------------------------------------------------------------------
struct RankEntry {
    int32_t racerIndex;                // +0x00  -1 = empty slot
    float key;                         // +0x04  sort key, descending
};

// ---------------------------------------------------------------------------
// The rank object [clRaceManager+0x4C] (argument 0).
// +0x10/+0x14 are the throttle fields read at the top of the body, +0x0C the
// mask saved by the previous pass, +0x00 the pointer null-checked at entry.
// ---------------------------------------------------------------------------
struct clRaceRankObject {
    void *racerSource;                 // +0x0000  null-checked at 0x43047D; not dereferenced here
    uint8_t pad_0004[0x8];              // +0x0004..0x000C
    uint32_t rankMask;                 // +0x000C  goal mask of the last ranking pass
    float updateTimer;                 // +0x0010  seconds; reloaded to 60.0 after a pass
    uint8_t frozen;                    // +0x0014  set once the race is over
    uint8_t pad_0015[0x1];              // +0x0015
    // +0x0016: per-racer words. The lift reads a 16-bit word at +0x16 + i*4
    // (0x4308DA) and another at +0x18 + i*4 (0x4308D2); the two ranges overlap,
    // so the region is modelled as raw bytes with the accessors below.
    uint8_t slotWords[0x40];            // +0x0016

    uint16_t finishWord(int slot) const // word at +0x18 + slot*4
    {
        return *reinterpret_cast<const uint16_t *>(slotWords + 2 + slot * 4);
    }
    uint16_t orderWord(int slot) const  // word at +0x16 + slot*4
    {
        return *reinterpret_cast<const uint16_t *>(slotWords + slot * 4);
    }
};

// clRaceManager fields the rank pass reads: +0x38 the active state object,
// +0x44 the fallback state id (type corpus mkdx_cl_race_manager).
struct clRaceManagerRankView {
    uint8_t pad_0000[0x38];             // +0x0000
    void *state;                       // +0x0038
    uint8_t pad_003C[0x8];              // +0x003C
    int32_t fallbackState;             // +0x0044
};

// View of a race-state object (the manager's +0x38): the state id field the
// rank pass compares with 6 is at +0x0C.
struct clRaceManagerStateView {
    uint8_t pad_0000[0xC];              // +0x0000
    int32_t field_0C;                  // +0x000C
};

// ---------------------------------------------------------------------------
// Racer fields read by the rank pass (offsets from the lift; the clRacer
// prefix used by the race-state code in clRaceStateCommon.h stops at +0x37D).
// ---------------------------------------------------------------------------
struct clRacerRankView {
    uint8_t pad_0000[0xCC];             // +0x0000
    void *status;                      // +0x00CC  rank/status object (below)

    // Virtual calls by slot byte offset (the lift calls [vtable+0x78] at
    // 0x430967 and [vtable+0x7C] at 0x430647, both thiscall).
    uint8_t InvokeSlot78();
    uint8_t InvokeSlot7C();

    uint8_t pad_00D0[0x1C];             // +0x00D0
    uint32_t *bitmap;                  // +0x00EC  flag bit array
    uint32_t modulus;                  // +0x00F0  bits per word (32 in practice)
    uint8_t pad_00F4[0x234];            // +0x00F4
    int32_t gateScalar;                // +0x0328  [[+0x3A4]]
    float progress;                    // +0x032C  normalized course progress 0..1
    float rankKey;                     // +0x0330  sort key
    uint8_t pad_0334[0x14];             // +0x0334
    uint8_t flag_348;                  // +0x0348
    uint8_t pad_0349[0x43];             // +0x0349
    int32_t slot;                      // +0x038C  player slot / index
    uint8_t pad_0390[0x14];             // +0x0390
    void *gateObject;                  // +0x03A4  pointer; first dword is the gate scalar
    uint8_t pad_03A8[0x888];            // +0x03A8
    uint8_t flag_C30;                  // +0x0C30
};

// ---------------------------------------------------------------------------
// The object at [racer+0xCC]: rank bookkeeping written by the rank pass and
// read back as the carry-over bonus next pass.
// ---------------------------------------------------------------------------
struct clRacerRankStatus {
    uint8_t pad_0000[0x1C1];            // +0x0000
    uint8_t flag_1C1;                  // +0x01C1  gates the carry-over bonus
    uint8_t pad_01C2[0x12];             // +0x01C2
    int32_t rank;                      // +0x01D4  1-based rank, written at 0x43095A
    int32_t rankCount;                 // +0x01D8  written at 0x430977
    uint8_t pad_01DC[0x8];              // +0x01DC
    int32_t field_1E4;                 // +0x01E4  carry-over base (rank-like; LIKELY)
};

// ---------------------------------------------------------------------------
// Player data [0x00EAEE5C]: the two fields the rank pass touches.
// ---------------------------------------------------------------------------
struct clPlayDataPlayerRankEx {
    uint8_t pad_0000[0x390];            // +0x0000
    int32_t counter_390;               // +0x0390  saturating at 0xFFF
    uint8_t pad_0394[0x1EE4];           // +0x0394
    int32_t perSlot_2278[16];           // +0x2278  indexed by racer slot, wraps at 9999
};

// ---------------------------------------------------------------------------
// Direct callees of 0x00430460 (reconstructed elsewhere or out of slice).
// ---------------------------------------------------------------------------
void RacerPositionGet(clRacerRankStatus *status, float *out3);            // 0x00430150
float RaceLineProgress(clRaceRankObject *line, const float *position, int32_t gate); // 0x00431280

// 0x00430460 - per-frame rank ordering, called from the race-manager update
// with the rank object at [clRaceManager+0x4C] and the frame delta.
void UpdateRankOrder(clRaceRankObject *rank, float deltaTime);

} // namespace mkdx
