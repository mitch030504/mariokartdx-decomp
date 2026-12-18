// ---------------------------------------------------------------------------
// cont2_common.h - shared guest views of the B21-race continuation 2 groups
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The race-state code walks the eight racers through clRacerList
// ([0x00EAEE90], vtable +0x18(i)) and touches a flag bit array in each racer:
// base [racer+0xEC], word size [racer+0xF0] (32 in every observed case, so the
// div-based index is word = bit/32, mask = 1 << (bit%32)).
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

extern void *g_playerData;             // 0x00EAEE5C  clPlayData_Player
extern clRaceManager *g_raceManager;   // 0x00EAEE80  clRaceManager
extern uint8_t g_autoKartMode;          // 0x00EB90A8  auto-kart / battle-style flag (race-flow.md §1.1)
extern float g_float60;                 // 0x00992374  shared 60.0f (rank timer reload, forced start countdown)
extern void *g_raceGlobal60;           // 0x00EAEE60
extern void *g_raceGlobal64;           // 0x00EAEE64
extern void *g_sceneObjectA;           // 0x00EBBC40  released through vtable slot 0
extern uint16_t g_sceneWordA;          // 0x00EBBC44
extern void *g_sceneObjectB;           // 0x00EBBB78  released through vtable slot 0
extern uint16_t g_sceneWordB;          // 0x00EBBB7C

// Racer fields used by the bit-array helpers.
struct clRacerBitsView {
    uint8_t pad_0000[0xEC];             // +0x0000
    uint32_t *bitmap;                  // +0x00EC  flag bit array
    uint32_t modulus;                  // +0x00F0  bits per word
};

// The eight racer pointers embedded in the racer list at +0x04.
struct clRacerSlots {
    uint8_t pad_0000[0x4];              // +0x0000
    void *racers[8];                   // +0x0004
};

// The race block embedded in clRaceManager at +0x48 (type corpus
// mkdx_cl_race_block; only the fields these groups touch are named here).
struct clRaceBlockView {
    clRacerSlots *racerSlots;          // +0x0000  [raceBlock] is the racer list storage
    uint8_t pad_0004[0x18];             // +0x0004..0x001C
    int32_t remaining_ms;              // +0x001C  Timer B, countdown
    int32_t remaining_min_ms;          // +0x0020  lower clamp
    int32_t remaining_max_ms;          // +0x0024  upper clamp
    uint8_t remaining_dirty;           // +0x0028
    uint8_t pad_0029[0x3];              // +0x0029..0x002C
    int32_t elapsed_ms;                // +0x002C  Timer A
    int32_t elapsed_min_ms;            // +0x0030
    int32_t elapsed_max_ms;            // +0x0034
    uint8_t elapsed_dirty;             // +0x0038
    uint8_t pad_0039[0xF];              // +0x0039..0x0048
    void *scene;                       // +0x0048  clRaceScene
};

// Race globals shared by several groups (roles are neutral where unproven).
extern void *g_raceGlobalA38;          // 0x00EC2A38
extern void *g_raceGlobalA3C;          // 0x00EC2A3C
extern void *g_raceGlobalA40;          // 0x00EC2A40
extern void *g_raceGlobalA08;          // 0x00EC2A08
extern void *g_raceGlobalE6C;          // 0x00EAEE6C
extern void *g_raceGlobalE88;          // 0x00EAEE88
extern void *g_raceGlobalEB4;          // 0x00EAEEB4
extern void *g_raceGlobalEB8;          // 0x00EAEEB8
extern void *g_raceGlobalEC4;          // 0x00EAEEC4
extern void *g_raceGlobalA4;           // 0x00EAEEA4
extern void *g_demoCancelBlock;         // 0x00EAF4BC
extern uint8_t g_field_EAF507;         // 0x00EAF507
extern void *g_field_EAFA0C;           // 0x00EAFA0C
extern int32_t g_field_8FA8;           // 0x00EB8FA8
extern int32_t g_field_8FAC;           // 0x00EB8FAC
extern int32_t g_field_8FB0;           // 0x00EB8FB0
extern int32_t g_field_8FB4;           // 0x00EB8FB4
extern int32_t g_field_8FBC;           // 0x00EB8FBC
extern int32_t g_field_8FC0;           // 0x00EB8FC0
extern int32_t g_field_8FCC;           // 0x00EB8FCC
extern uint8_t g_field_8FD8;           // 0x00EB8FD8
extern int32_t g_field_8F90;           // 0x00EB8F90
extern int32_t g_coinCounters[16];     // 0x00EB90E8
extern int32_t g_field_9118;           // 0x00EB9118
extern int32_t g_field_911C;           // 0x00EB911C
extern int32_t g_field_9118_end;       // 0x00EB9120
extern void *g_field_EC3840;           // 0x00EC3840
extern void *g_field_EC372C;           // 0x00EC372C
extern int32_t g_mirrorFlag;          // 0x00EB8F8C
extern const float g_raceHudScale;     // 0x00A17C78  16.0f
extern float g_raceHudValueA;          // 0x00A182C4
extern float g_raceHudValueB;          // 0x00A182C8
extern float g_raceHudValueC;          // 0x00A182CC
extern float g_raceHudValueD;          // 0x00A182D0
extern float g_raceHudValueE;          // 0x00A182D4
extern const float g_raceHudValueF;    // 0x0098BEE8  18.0f
extern const float g_raceHudValueG;    // 0x00992264  6.0f
extern const float g_raceHudValueH;    // 0x00A17DA0  36.0f
extern float g_raceHudValueI;          // 0x0098C61C

// [0xEAEE60] / [0xEAEE64] owner objects: [object+0xC] is a task node whose
// +0x44 pointer is released through the guest free function.
struct clTaskOwnerView {
    uint8_t pad_0000[0xC];              // +0x0000
    void *task;                        // +0x000C
};
struct clTaskNodeView {
    uint8_t pad_0000[0x44];             // +0x0000
    void *released;                    // +0x0044
};

// [0x00943480]: the guest block free function pointer.
extern void *g_guestDelete;            // 0x00943480
void GuestDelete(void *block);         // calls [0x00943480]

// The guest allocator 0x00830CA0 (operator new); the caller checks for null.
void *operator_new(size_t size);

extern uint32_t g_stackCookieSeed;     // 0x00A57ABC  /GS cookie seed
extern const double g_scale1000;       // 0x00A179B0  1000.0
void __security_check_cookie(uint32_t cookie); // 0x008C68A1

// Helpers shared by several race groups (out of slice).
int32_t SoundManagerCue(void *manager, int32_t cue, int32_t a, int32_t b); // 0x004B75D0
void SoundManagerStop(void *manager, int32_t a, int32_t b);            // 0x004B7AC0
uint8_t SoundManagerQuery(void *manager);                              // 0x004B7D70
void helper_00830E90(void *message, int32_t code, int32_t eaxArg);      // 0x00830E90
int32_t FloatToIntTrunc(float value);                                   // 0x008F1A20 (ST0 -> EAX)
void helper_008F0EE0(void *object, int32_t zero);                       // 0x008F0EE0
void helper_00749430();                                               // 0x00749430

// Bit-array accessor: word [base + (bit / modulus)], bit (bit % modulus).
inline void RacerBitsSet(uint32_t *base, uint32_t modulus, uint32_t bit)
{
    base[bit / modulus] |= 1u << (bit % modulus);
}
inline void RacerBitsClear(uint32_t *base, uint32_t modulus, uint32_t bit)
{
    base[bit / modulus] &= ~(1u << (bit % modulus));
}
inline bool RacerBitsTest(const uint32_t *base, uint32_t modulus, uint32_t bit)
{
    return (base[bit / modulus] & (1u << (bit % modulus))) != 0;
}

// Releases an object through its vtable slot 0 with `deleting` as the argument
// (the pattern repeated for the [0xEBBB78]/[0xEBBC40] globals).
inline void ReleaseObjectSlot0(void *object, int32_t deleting)
{
    typedef void (*ReleaseFn)(void *, int32_t);
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<ReleaseFn>(vtable[0])(object, deleting);
}

// Indirect guest virtual calls by vtable byte offset. The lift reaches these
// through `dispatch`, so they carry no direct call edge; the byte offset is
// kept in the source so the slot is still explicit.
inline void *InvokeThisPtr(void *object, size_t slotByte)
{
    typedef void *(*Fn)(void *);
    void **vtable = *reinterpret_cast<void ***>(object);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}
inline uint32_t InvokeThisInt(void *object, size_t slotByte)
{
    typedef uint32_t (*Fn)(void *);
    void **vtable = *reinterpret_cast<void ***>(object);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}
inline uint8_t InvokeThisByte(void *object, size_t slotByte)
{
    typedef uint8_t (*Fn)(void *);
    void **vtable = *reinterpret_cast<void ***>(object);
    return reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}
inline void InvokeThisVoid(void *object, size_t slotByte)
{
    typedef void (*Fn)(void *);
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vtable[slotByte / 4])(object);
}
inline void InvokeThisVoidArg(void *object, size_t slotByte, uint32_t arg)
{
    typedef void (*Fn)(void *, uint32_t);
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vtable[slotByte / 4])(object, arg);
}

} // namespace mkdx
