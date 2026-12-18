// ---------------------------------------------------------------------------
// ai.h - rival AI helpers (ai-opponents.md)
//
// cont-ai fragment: the continuation's slice of the ai group. It carries the
// two functions this slice reconstructed (006262C0 rival spawn, 00672E00
// rival data ctor) plus the shared types they need; the five functions the
// parent batch already did (0060AE70, 00664BB0, 00664C20, 00673190,
// 0069E530) keep their declarations here so the group stays one unit.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

// Per-rival AI record selected in the manager at [0x00EAEE98]
// (stride 0x28, indexed by the incoming EAX of ApplyRivalProfile).
class clRivalAIManagerRecord {
public:
    uint8_t pad_0000[0x38];              // +0x00
    void *waypoints;                    // +0x38  0x18-byte entries
    int32_t waypointCount;              // +0x3C
};

// Rival profile record, 0x9C bytes, at clRivalCarDataLayout+0xE8 (three of them,
// ai-opponents.md "Difficulty and rubber-banding"). Offsets below are
// record-relative. cont-ai added +0x60..+0x84: they are the ten dwords that
// 006262C0 copies into the clRivalSpawnParam of each spawned rival.
class clRivalProfile {
public:
    uint8_t pad_0000[0x60];              // +0x00
    int32_t field_60;                   // +0x60
    int32_t field_64;                   // +0x64
    int32_t field_68;                   // +0x68
    int32_t field_6C;                   // +0x6C
    int32_t field_70;                   // +0x70
    int32_t field_74;                   // +0x74
    int32_t field_78;                   // +0x78
    int32_t field_7C;                   // +0x7C
    int32_t field_80;                   // +0x80
    int32_t field_84;                   // +0x84
    float speedScale;                   // +0x88
    float lateralScale2;                // +0x8C
    float lateralScale;                 // +0x90
    int16_t field_94;                   // +0x94
    uint8_t pad_0096[0x9C - 0x96];       // +0x96
};

// Racer-side AI fields used by the line-object helpers. The full racer
// classes (clPlayerCar/clRivalCar/clMakeCarBase) live in their own groups;
// this is the partial view this group touches.
class clRacerAI {
public:
    uint8_t pad_0000[0xCC];              // +0x00
    void *info;                         // +0xCC  racer info object (rank at +0x1D4)
    uint8_t pad_00D0[0xC];               // +0xD0
    uint32_t field_DC;                  // +0xDC
    uint8_t pad_00E0[0xDA8 - 0xE0];      // +0xE0
    void *lineObject;                   // +0xDA8
};

// Rival car, 0xDC8 bytes (allocated by 006262C0, constructed at 0x00664520
// out of batch). It is a clRacerAI for the line-object helpers.
class clRivalCar : public clRacerAI {
};

// Rival AI record initialised by InitRivalRecord (0x40-byte prefix seen).
class clRivalAIRecord {
public:
    int32_t field_00;                   // +0x00
    int32_t field_04;                   // +0x04
    int32_t field_08;                   // +0x08
    int32_t field_0C;                   // +0x0C
    int32_t field_10;                   // +0x10
    uint8_t field_14;                   // +0x14
    uint8_t pad_0015[0x3];               // +0x15
    int32_t field_18;                   // +0x18
    uint8_t field_1C;                   // +0x1C
    uint8_t pad_001D[0x3];               // +0x1D
    int32_t field_20;                   // +0x20
    int32_t field_24;                   // +0x24
    int32_t field_28;                   // +0x28
    int32_t field_2C;                   // +0x2C
    int32_t field_30;                   // +0x30
};

// Rival data singleton [0x00EAEEA4], 0x35C bytes. 00672E00 initialises the
// embedded record, three profile records at +0xE8 (each 0x9C, initialised by
// 0x00606A80) and a fourth 0x9C record at +0x2BC that is cleared word by word.
// NOTE: 00747FEF stores a rank at record[i] + 0x98 for i = 0..7, which runs
// past this 0x35C allocation for i >= 4 - preserved as the guest does it.
class clRivalCarDataLayout {
public:
    int32_t field_00;                   // +0x00
    int32_t field_04;                   // +0x04
    int32_t field_08;                   // +0x08
    int32_t field_0C;                   // +0x0C
    int32_t field_10;                   // +0x10  set to 0x5B8D7F by 00672E00
    uint16_t field_14;                  // +0x14  (16-bit store)
    uint8_t pad_0016[0x36];              // +0x16
    void *lineObject;                   // +0x4C  initialised by 0x00606A80
    uint8_t pad_0050[0xE8 - 0x50];       // +0x50
    clRivalProfile profiles[3];         // +0xE8  0xE8/0x184/0x220
    int32_t stateBlock[0x28];           // +0x2BC fourth 0x9C record; +0x2DC untouched
};

// Line object owned by a racer at +0xDA8 (fields written by ResetLineObject).
class clRacerLineObject {
public:
    virtual void Release(bool deleting);          // slot 0
    virtual bool Validate(int32_t courseParam);   // slot 1
    virtual void Reset();                          // slot 2

    int32_t field_08;                   // +0x08
    int32_t field_0C;                   // +0x0C
    float vector_10[3];                 // +0x10
    float vector_1C[3];                 // +0x1C
    float vector_28[3];                 // +0x28
    float vector_34[3];                 // +0x34
    float vector_40[3];                 // +0x40
    float vector_4C[3];                 // +0x4C
    float field_58;                     // +0x58
    float field_5C;                     // +0x5C
};

// ---------------------------------------------------------------------------
// 006262C0 spawn record handed to the clRivalCar ctor (0x00664520)
// ---------------------------------------------------------------------------
// 0x2C bytes on the stack of CreateRivalCars; the ctor reads +0x00, +0x04,
// +0x08, +0x24 and +0x28 directly and copies the rest into its own locals.
struct clRivalSpawnParam {
    int32_t carIndex;                   // +0x00 loop index; the ctor uses it to index [0xEAEE8C]
    int32_t field_04;                   // +0x04 profile+0x60 | [0xEAEDA8 + i*4] | table[0]
    int32_t field_08;                   // +0x08 profile+0x68 | 0
    int32_t field_0C;                   // +0x0C profile+0x70 | clRaceMap+0x2B5 | table[2]
    int32_t field_10;                   // +0x10 profile+0x74 | clRaceMap+0x2B6 | table[3]
    int32_t field_14;                   // +0x14 profile+0x78 | clRaceMap+0x2B7 | table[4]
    int32_t field_18;                   // +0x18 profile+0x7C | 1
    int32_t field_1C;                   // +0x1C profile+0x80 | 1
    int32_t field_20;                   // +0x20 profile+0x84 | 1
    int32_t field_24;                   // +0x24 profile+0x64 | 0
    int32_t field_28;                   // +0x28 profile+0x6C | 0
};

// Owner object of CreateRivalCars (argument 1, [ebp+8]). Only the two pointer
// arrays the function writes are named.
class clRivalSpawnOwner {
public:
    int32_t field_00;                   // +0x00
    void *slots[8];                     // +0x04  8 racer slots; each new car goes to the first null slot
    void *spawned[8];                   // +0x24  spawned[i] = car i (8 = LIKELY racer count)
};

// Object at [0x00EAEEB4], owned by the race mode (deleted by 008013D0).
// Its role is not established; +0x1C is an array pointer and +0x20 a state.
class clRivalSpawnSource {
public:
    uint8_t pad_0000[0x1C];              // +0x00
    void *array_1C;                     // +0x1C
    int32_t mode_20;                    // +0x20
};

// Race map [0x00EAEE84] (clRaceMap, vtable 0x9F08BC). Only the three bytes read
// here are named.
class clRaceMap {
public:
    uint8_t pad_0000[0x2B5];             // +0x00
    uint8_t field_2B5;                  // +0x2B5
    uint8_t field_2B6;                  // +0x2B6
    uint8_t field_2B7;                  // +0x2B7
};

// ---------------------------------------------------------------------------
// Functions of this group.
// ---------------------------------------------------------------------------
void ApplyRivalProfile(int32_t slot, clRivalProfile *profile); // 0x0060AE70
void CreateRivalCars(clRivalSpawnOwner *owner, int32_t count);  // 0x006262C0
bool EnsureRacerLineObject(clRacerAI *racer);                  // 0x00664BB0
void ResetRacerLineObject(clRacerAI *racer);                   // 0x00664C20
void InitRivalRecord(clRivalAIRecord *record);                 // 0x00673190
int32_t LookupRivalDifficulty(int32_t id);                     // 0x0069E530
void clRivalCarDataCtor(clRivalCarDataLayout *data);                 // 0x00672E00 (this in EAX)

// Helpers outside this group.
int32_t FloatToInt(float value);            // 0x008F1A20
void LineObjectInit(void *object);          // 0x00606A80
void *RivalLineObjectCtor(void *object);    // 0x00433930
void InitRivalRecordTail(clRivalAIRecord *record); // 0x006731F0
clRivalCar *clRivalCarCtor(void *object, clRivalSpawnParam *param); // 0x00664520
void SecurityCheckCookie(uint32_t cookie);  // 0x008C68A1 (/GS epilogue)

extern void *g_rivalAIManager;              // 0x00EAEE98
extern float g_lineCompareValue;            // 0x00EAFF44
extern const double kLineCompareLimit;      // 0x00A17F38
extern const float kLineResetValue;         // 0x00948D5C
extern const double kProfileHeightLimit;    // 0x00A178A8
extern const float kProfileDefaultScale;    // 0x00A178A0
extern void *g_rivalDifficultyTable[];      // 0x00A8F4A8 (20 rows, ends 0xA8F4F8)

// cont-ai globals.
extern void **g_rivalCarObjects;            // 0x00EAEE8C  per-rival object array (allocated by CreateRivalCars)
extern void *g_racerObjects[];              // 0x00EAEDA8  per-racer object array read at spawn
extern void *g_rivalSpawnSource;            // 0x00EAEEB4  clRivalSpawnSource (role not established)
extern clRaceMap *g_raceMap;                // 0x00EAEE84  clRaceMap
extern int32_t g_itemSlotId1;               // 0x00EB8FE4  item slot 1 id (menu-selection.md)
extern int32_t g_itemSlotId2;               // 0x00EB8FE8
extern int32_t g_itemSlotId3;               // 0x00EB8FEC
extern uint32_t g_securityCookie;           // 0x00A57ABC  /GS stack cookie

} // namespace mkdx
