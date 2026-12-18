// ---------------------------------------------------------------------------
// clRaceManagerRank.cpp - per-frame rank ordering (0x00430460)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00430460.c; docs/plans/re/race-state.md "Rank algorithm";
//           docs/plans/re/race-flow.md §6.3. The type corpus gives
//           clRaceBlock (rank_a/rank_b/rank_c at +4/+8/+0xC) and the racer
//           status fields at +0xCC.
//
// Structure recovered from the lift:
//  1. collect the eight racers, refresh +0x328 (gate scalar), +0x32C
//     (course progress) and +0x330 (sort key = progress + carry bonus),
//     folding the goal-bit set into a mask;
//  2. throttled ranking pass (60 s timer, or when the goal mask changed);
//  3. build eight {racerIndex, key} entries, sort them descending, and write
//     rank i+1 back to [racer+0xCC]+0x1D4.
//
// The x87 work is all scalar float compare/clamp; the rank comparator is the
// fcom/fnstsw/test-ah pair right before each swap (see the sort comment).
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceManagerRank.h"
namespace mkdx {
// Image constants (values read with tools/pe.py at the VAs in the header).
float g_rankEmptyKey = -100.0f;             // 0x00992308
float g_rankNoProgress = -1.0f;             // 0x00992668
const double g_rankFinishedBias = 10000.0;  // 0x00A176C0
const double g_rankOne = 1.0;               // 0x00A176D0
const double g_rankUpperEdge = 0.9;         // 0x00A179A8
const double g_rankLowerEdge = -0.9;        // 0x00A17D78
const double g_rankWrapEdge = 0.1;          // 0x00A17D80
uint32_t g_stackCookieSeed = 0;             // 0x00A57ABC
float g_float60 = 60.0f;                    // 0x00992374
namespace {

inline uint32_t RotateLeft(uint32_t value, int count)
{
    return (value << count) | (value >> (32 - count));
}

// Exchange of two sort entries (the four dword moves at 0x4307DA and the
// repeated copies of the same pattern inside the sort).
inline void SwapRankEntry(RankEntry &a, RankEntry &b)
{
    RankEntry t = a;
    a = b;
    b = t;
}

} // namespace
uint8_t clRacerRankView::InvokeSlot78()
{
    typedef uint8_t (*SlotFn)(clRacerRankView *);
    void **vtable = *reinterpret_cast<void ***>(this);
    return reinterpret_cast<SlotFn>(vtable[0x78 / 4])(this);
}
uint8_t clRacerRankView::InvokeSlot7C()
{
    typedef uint8_t (*SlotFn)(clRacerRankView *);
    void **vtable = *reinterpret_cast<void ***>(this);
    return reinterpret_cast<SlotFn>(vtable[0x7C / 4])(this);
}
// @lift 00430460
// @this none
// @class clRaceManager
// @branches 62
// @indirect 6
void UpdateRankOrder(clRaceRankObject *rank, float deltaTime)
{
    uint32_t frame = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&rank));
    uint32_t cookie = g_stackCookieSeed ^ frame;

    if (rank->racerSource != nullptr) {
        clRacerList *racerList = g_racerList;
        if (racerList != nullptr) {
            uint32_t goalMask = 0;         // [esp+0x30]
            uint8_t allValid = 1;         // [esp+0x1F]
            uint8_t sawBit11 = 0;          // [esp+0x16]
            uint32_t racerBit = 1;         // [esp+0x2C]
            for (int i = 0; i < 8; i++, racerBit = RotateLeft(racerBit, 1)) {
                clRacerRankView *racer =
                    static_cast<clRacerRankView *>(racerList->GetRacer(i));
                if (racer == nullptr) goto nextRacer;
                {
                    // +0x328 = the gate scalar, +0x32C = normalized progress.
                    racer->gateScalar = *static_cast<int32_t *>(racer->gateObject);
                    float position[3];
                    RacerPositionGet(static_cast<clRacerRankStatus *>(racer->status),
                                     position);
                    racer->progress =
                        RaceLineProgress(rank, position, racer->gateScalar);

                    // Carry bonus: -1 when flag bit 1 is clear, else the
                    // previous rank-like value (or 0 without a status object).
                    float bonus;
                    if (RacerBitsTest(racer->bitmap, racer->modulus, 1)) {
                        clRacerRankStatus *status =
                            static_cast<clRacerRankStatus *>(racer->status);
                        bonus = status ? static_cast<float>(status->field_1E4) : 0.0f;
                    } else {
                        bonus = g_rankNoProgress;   // 0x00992668 = -1.0f
                    }
                    // 0x430567: key = old key + bonus, then the lap-boundary
                    // wrap: near progress 0/1 the bonus is folded back by one.
                    float key = racer->rankKey + bonus;
                    if (racer->progress <= static_cast<float>(g_rankWrapEdge) ||
                        racer->progress >= static_cast<float>(g_rankUpperEdge)) {
                        if (bonus < static_cast<float>(g_rankLowerEdge)) {
                            key += static_cast<float>(g_rankOne);
                        } else if (bonus > static_cast<float>(g_rankUpperEdge)) {
                            key -= static_cast<float>(g_rankOne);
                        }
                    }
                    racer->rankKey = key;

                    // Bits 2 and 11 mark the racer in the goal/retire sets.
                    if (RacerBitsTest(racer->bitmap, racer->modulus, 2)) {
                        goalMask |= racerBit;
                        racer->flag_C30 = 1;
                        goto nextRacer;
                    }
                    if (RacerBitsTest(racer->bitmap, racer->modulus, 11)) {
                        sawBit11 = 1;
                        racer->flag_C30 = 1;
                        goto nextRacer;
                    }
                    // vtable slot +0x7C: keeps `allValid` when it returns true.
                    if (racer->InvokeSlot7C()) goto nextRacer;
                    allValid = 0;
                }
            nextRacer:;
            }

            if (rank->frozen == 0) {       // 0x430671
                rank->updateTimer -= deltaTime;
                // 0x43068E: rerank when the timer expired, when the goal mask
                // changed or when the bit-11 racer appeared.
                if (rank->updateTimer <= 0.0f || rank->rankMask != goalMask ||
                    sawBit11) {
                    RankEntry entries[8];  // [esp+0x48]
                    int32_t targetRank = -1;    // [esp+0x18]
                    {
                        uint32_t slotBit = 1;  // [esp+0x24]
                        for (int i = 0; i < 8;
                             i++, slotBit = RotateLeft(slotBit, 1)) {
                            clRacerRankView *racer = static_cast<clRacerRankView *>(
                                racerList->GetRacer(i));
                            if (racer == nullptr) {
                                entries[i].racerIndex = -1;
                                entries[i].key = g_rankEmptyKey;  // 0x00992308
                                continue;
                            }
                            clRacerRankStatus *status =
                                static_cast<clRacerRankStatus *>(racer->status);
                            float key = racer->rankKey;
                            entries[i].racerIndex = i;
                            entries[i].key = key;
                            // 0x4306F8: carry the previous rank only for
                            // racers whose goal bit did not change since the
                            // last pass.
                            if (status->flag_1C1 != 0 &&
                                (slotBit & (rank->rankMask ^ goalMask)) == 0) {
                                int32_t carried = 1;
                                if (status != nullptr) carried = status->rank;
                                entries[i].key =
                                    key + (static_cast<float>(8 - carried) +
                                           static_cast<float>(g_rankFinishedBias));
                            }
                            if (racer->flag_348 != 0) {
                                targetRank = status ? status->rank : 1;
                            }
                        }
                    }

                    // Descending sort of the eight entries. The original is a
                    // comb pass (gap 7 down to 1) with a four-entry pre-pass
                    // while the gap is >= 4, followed by a straight selection
                    // pass. The comparator is `q.key >= cur.key` (equal keys
                    // swap, so equal keys end up in descending racer-index
                    // order after the pass).
                    for (int i = 1, gap = 7; i <= 8; i++, gap--) {
                        RankEntry *cur = &entries[i - 1];
                        if (i >= 8) continue;
                        int j = i;
                        if (gap >= 4) {
                            int blocks = ((4 - i) >> 2) + 1;
                            RankEntry *q = cur + 1;
                            for (int n = blocks; n > 0; n--, q += 4) {
                                if (q[0].key >= cur->key) SwapRankEntry(*cur, q[0]);
                                if (q[1].key >= cur->key) SwapRankEntry(*cur, q[1]);
                                if (q[2].key >= cur->key) SwapRankEntry(*cur, q[2]);
                                if (q[3].key >= cur->key) SwapRankEntry(*cur, q[3]);
                            }
                            j = i + blocks * 4;
                        }
                        for (RankEntry *q = &entries[j]; j < 8; j++, q++) {
                            if (q->key >= cur->key) SwapRankEntry(*cur, *q);
                        }
                    }

                    // Write the ranks back in sorted order.
                    {
                        RankEntry *entry = &entries[0];   // [esp+0x10]
                        uint8_t flag17 = 0;               // [esp+0x17]
                        int32_t rankCount = 1;            // [esp+0x24]
                        for (int pos = 0; pos < 8; pos++, entry++) {
                            int32_t racerIndex = entry->racerIndex;
                            if (racerIndex < 0) continue;
                            clRacerRankView *racer = static_cast<clRacerRankView *>(
                                racerList->GetRacer(racerIndex));
                            clRacerRankStatus *status =
                                static_cast<clRacerRankStatus *>(racer->status);
                            status->rank = pos + 1;       // 0x43095A
                            if (racer->InvokeSlot78()) { // 0x430967 vtable +0x78
                                status->rankCount = rankCount;
                                rankCount++;
                            }
                            if (targetRank < 1) continue;
                            clRaceManagerRankView *manager =
                                reinterpret_cast<clRaceManagerRankView *>(
                                    g_raceManager);
                            if (manager == nullptr) continue;
                            if (manager->state == nullptr) {
                                // 0x4309EE: the fallback state is only read.
                                (void)manager->fallbackState;
                                continue;
                            }
                            if (static_cast<clRaceManagerStateView *>(
                                    manager->state)->field_0C != 6)
                                continue;
                            if (flag17 != 0) {
                                // 0x4309B6: bump the per-slot counter, wrap at
                                // 9999 and clear flag17 when this racer is
                                // behind the target.
                                int32_t slot = racer->slot;
                                int32_t *counter =
                                    &reinterpret_cast<clPlayDataPlayerRankEx *>(
                                        g_playerData)->perSlot_2278[slot];
                                *counter = (*counter + 1) % 9999;
                                int32_t rankNow = 1;
                                clRacerRankStatus *st = static_cast<
                                    clRacerRankStatus *>(racer->status);
                                if (st != nullptr) rankNow = st->rank;
                                if (targetRank > rankNow) continue;
                                flag17 = 0;
                            } else {
                                if (racer->flag_348 == 0) continue;
                                int32_t rankNow = 1;
                                clRacerRankStatus *st = static_cast<
                                    clRacerRankStatus *>(racer->status);
                                if (st != nullptr) rankNow = st->rank;
                                if (targetRank == rankNow) continue;
                                if (st != nullptr) rankNow = st->rank;
                                else rankNow = 1;
                                if (targetRank > rankNow) flag17 = 1;
                                // 0x430A4A: saturating per-frame counter.
                                clPlayDataPlayerRankEx *player =
                                    reinterpret_cast<clPlayDataPlayerRankEx *>(
                                        g_playerData);
                                if (player->counter_390 < 0xFFF) {
                                    player->counter_390++;
                                }
                            }
                        }
                    }
                    rank->updateTimer = g_float60;  // 0x00992374 = 60.0f
                    rank->rankMask = goalMask;
                }

                // 0x430A87: latch the end of the race once nothing is pending.
                if (allValid != 0 || sawBit11 != 0) rank->frozen = 1;
                if (rank->frozen != 0) {
                    for (int i = 0; i < 8; i++) {
                        clRacerRankView *racer =
                            static_cast<clRacerRankView *>(racerList->GetRacer(i));
                        if (racer != nullptr) racer->flag_C30 = 1;
                    }
                }
            }
        }
    }
    __security_check_cookie(cookie ^ frame);
}
}
