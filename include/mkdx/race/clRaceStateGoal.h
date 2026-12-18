// ---------------------------------------------------------------------------
// clRaceStateGoal.h - race states 6 (Goal) and 7 (TimeUp) and the Goal helpers
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/0074FD30.c 00750200.c 00750190.c 007503A0.c 0074B880.c
//           0069EFC0.c 006B7E80.c 006B7EC0.c 006B7FF0.c 006A0DC0.c
//           006F4760.c 006F5630.c 006F7980.c 007547B0.c 00754BB0.c;
//           type corpus mkdx_cl_race_state_goal / _time_up; race-flow.md §6.2,
//           §6.7; race-state.md §A1/A2.
//
// Goal and TimeUp share the same three fields (+0x10 float, +0x14 byte,
// +0x18 int) because the factory initialises both with L_00749994.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "cont2_common.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Guest globals touched by the Goal/TimeUp groups.
// ---------------------------------------------------------------------------
extern int32_t g_gameMode;             // 0x00EB8F88
extern int32_t g_courseId;             // 0x00EB8FA4
extern uint8_t g_debugGateMode;        // 0x00EB90A8
extern const uint8_t g_courseModeTable[9]; // 0x00754B98
extern void *g_randomSource;           // 0x009434D0
extern const double g_timeUpLimit;     // 0x00A17C40  240.0
extern const float g_timeUpGlass;      // 0x0098FE1C  300.0f

// Sound-manager slot record walked at [g_soundManager+0x67C], stride 0x14.
struct clSoundSlot {
    void *handle;                      // +0x0000
    void *ownerObject;                 // +0x0004
    int32_t tag;                       // +0x0008  compared with 0x876500
    uint8_t flag;                      // +0x000C
    uint8_t pad_000D[0x3];              // +0x000D
    uint8_t pad_0010[0x4];              // +0x0010
};
struct clSoundManagerGoalView {
    uint8_t pad_0000[0x67C];            // +0x0000
    clSoundSlot slots[5];              // +0x067C
};

// The sound manager [0x00EC2A34] is declared in race_common.h.

// ---------------------------------------------------------------------------
// Views.
// ---------------------------------------------------------------------------

// clRaceScene as reached through [raceBlock+0x48] (only the fields used).
struct clRaceSceneGoalView {
    uint8_t pad_0000[0x7C];             // +0x0000
    int32_t field_7C;                  // +0x007C  compared with 0x1A
};

// The HUD object [[0xEC2A08]+0x190].
struct clRaceHudGoalView {
    uint8_t pad_0000[0x48];             // +0x0000
    int32_t field_48;                  // +0x0048  requested state
};

// [0xEC2A30] object (also used by StartCount): +0x6B4 word.
struct clStartGateGoalView {
    uint8_t pad_0000[0x6B4];            // +0x0000
    uint16_t word_6B4;                 // +0x06B4
};

// [0xEC2A40] -> [..] racer object: the fields the Goal/TimeUp code touches.
struct clGoalRacerView {
    uint8_t pad_0000[0x29];             // +0x0000
    uint8_t flag_29;                   // +0x0029
    uint8_t pad_002A[0x1A];             // +0x002A
    uint8_t flag_44;                   // +0x0044
    uint8_t pad_0045[0x305];            // +0x0045
    uint8_t gateFlags[0x40];            // +0x034A  gate/flag bytes (+0x34A)
    uint8_t pad_038A[0x2];              // +0x038A
    int32_t field_38C;                 // +0x038C
    uint8_t pad_0390[0x8];              // +0x0390
    int32_t field_398;                 // +0x0398
};

// [0xEAEE5C] player data, the Goal/TimeUp fields.
struct clPlayDataPlayerGoalView {
    uint8_t pad_0000[0x94];             // +0x0000
    int32_t field_94;                  // +0x0094
    int32_t field_98;                  // +0x0098
    int32_t field_9C;                  // +0x009C
    int32_t field_A0;                  // +0x00A0
    int32_t field_A4;                  // +0x00A4
    int32_t field_A8;                  // +0x00A8
    uint8_t pad_00AC[0xC];              // +0x00AC..0x00B8
    int32_t field_B8;                  // +0x00B8
    int32_t field_BC;                  // +0x00BC
    int32_t field_C0;                  // +0x00C0
    int32_t field_C4;                  // +0x00C4
    uint8_t field_C6;                  // +0x00C6
    uint8_t pad_00C7[0x41];             // +0x00C7..0x0108
    int32_t field_108;                 // +0x0108
    uint8_t field_110[0x78];            // +0x0110  race data base
    float field_188;                   // +0x0188
    uint8_t pad_018C[0xC4];             // +0x018C..0x0250
    int32_t field_250;                 // +0x0250
    int32_t field_254;                 // +0x0254
    uint8_t pad_0258[0x40];             // +0x0258..0x0298
    float field_298;                   // +0x0298
    int32_t field_29C;                 // +0x029C
    uint8_t pad_02A0[0x4];              // +0x02A0
    int32_t field_2A4;                 // +0x02A4
    uint8_t pad_02A8[0xE8];             // +0x02A8..0x0390
    int32_t field_390;                 // +0x0390
    uint8_t pad_0394[0x20];             // +0x0394..0x03B4
    int32_t field_3B4;                 // +0x03B4
    uint8_t pad_03B8[0x48];             // +0x03B8..0x0400
    int32_t field_400;                 // +0x0400
    int32_t field_404;                 // +0x0404
    int32_t field_408;                 // +0x0408
    int32_t field_40C;                 // +0x040C
    int32_t field_410;                 // +0x0410
    int32_t field_414;                 // +0x0414
    uint8_t pad_0418[0x1BBB];           // +0x0418..0x1FD3
    uint8_t modeTable[0x40];            // +0x1FD3  per-mode bytes
    uint8_t pad_2013[0x1A0];            // +0x2013..0x21B3
    uint8_t classTable[0xD];            // +0x21B3  per-class bytes
    int32_t perClass_21C0[8];           // +0x21C0
    int32_t perClass_21EC[8];           // +0x21EC
    int32_t perClass_2218[8];           // +0x2218
    int32_t perClass_2244[8];           // +0x2244
    int32_t field_2264;                 // +0x2264
    int32_t field_2268;                 // +0x2268
    int32_t field_226C;                 // +0x226C
    int32_t field_2270;                 // +0x2270
    int32_t field_2274;                 // +0x2274
    int32_t perSlot_2278[16];           // +0x2278
    uint8_t pad_22B8[0x64];             // +0x22B8..0x231C
    int32_t counts_231C[0x86];          // +0x231C
    int32_t counts_2534[0x1E];          // +0x2534
    int32_t counts_25AC[0x53];          // +0x25AC
    uint8_t pad_26F8[0x7];              // +0x26F8..0x26FF
    uint8_t flag_26FF;                 // +0x26FF
};

// [0xEAEEB8] race-result/timer object used by 0x006F5630 and the state timer.
struct clRaceResultTimerView {
    uint8_t pad_0000[0x4A8];            // +0x0000
    int32_t value_ms;                  // +0x04A8
    int32_t value_min;                 // +0x04AC
    int32_t value_max;                 // +0x04B0
    uint8_t dirty;                     // +0x04B4
};

// Timer triple handed to 0x006F5630 in EAX (built from clRaceBlock +0x2C..).
struct clTimerTriple {
    int32_t value_ms;                  // +0x00
    int32_t value_min;                 // +0x04
    int32_t value_max;                 // +0x08
    uint8_t dirty;                     // +0x0C
    uint8_t dirty2;                    // +0x0D
};

// The object at [0xEAEE6C] used as an output record in the Goal/TimeUp code.
struct clRaceOutputRecord {
    uint8_t pad_0000[0xA4];
    int32_t field_A4;                  // +0x00A4
    int32_t field_A8;                  // +0x00A8
    uint8_t pad_00AC[0x1A];
    uint8_t field_C6;                  // +0x00C6
};

// The small 0x0x14-byte start-gate object walked by 0x006B7E80/0x006B7EC0.
struct clStartGateObject {
    uint8_t pad_0000[0x4];
    float field_04;                    // +0x0004
    uint8_t flag_08;                   // +0x0008
    uint8_t pad_0009[0x5B];             // +0x0009
    void *field_64;                    // +0x0064
    uint8_t pad_0068[0x26A];            // +0x0068
    uint8_t flag_2D2;                  // +0x02D2
    uint8_t pad_02D3[0x5];              // +0x02D3
    void *field_2D8;                   // +0x02D8
    void *field_2DC;                   // +0x02DC
};

// [0xEC3840] object: the fields 0x006B7FF0 writes through the racer record.
struct clFinishRecordView {
    uint8_t pad_0000[0xB4];
    int32_t field_B4;                  // +0x00B4
    int32_t field_B8;                  // +0x00B8
    int32_t field_BC;                  // +0x00BC
    int32_t field_C0;                  // +0x00C0
    void *field_C4;                    // +0x00C4
    int32_t field_C8;                  // +0x00C8
    uint8_t pad_00CC[0x100];
    int32_t field_1CC;                 // +0x01CC
    uint8_t pad_01D0[0x8];              // +0x01D0
    int32_t field_1D8;                 // +0x01D8
    uint8_t pad_01DC[0x2C];
    int32_t field_208;                 // +0x0208
    uint8_t pad_020C[0x38];
    uint8_t gateEntry[4];              // +0x0244  per-gate byte
    uint8_t pad_0248[0x9];
    uint8_t flag_251;                  // +0x0251
};

// ---------------------------------------------------------------------------
// Direct callees of the Goal/TimeUp group (reconstructed here or elsewhere).
// ---------------------------------------------------------------------------
void recordPlayerStats(clPlayDataPlayerGoalView *player, int32_t rank); // 0x0069EFC0
void initGateTracking(clStartGateObject *gate);                        // 0x006B7E80
void checkGoalGates(clStartGateObject *gate, void *finishRecord);      // 0x006B7EC0
void assignFinishOrder(void *racer, clFinishRecordView *record);       // 0x006B7FF0
int32_t sumClassCoins();                                              // 0x0074B880
uint8_t modeIndexHelper(void *modeBlock);                              // 0x006A0DC0
void weightedRandomSelect(void *object);                               // 0x006F4760
void goalHelper_006F5630(clTimerTriple *timer, clRaceResultTimerView *result,
                         int32_t gameMode);                          // 0x006F5630
uint8_t goalHelper_006F7980(void *self, int32_t kind);                 // 0x006F7980

// Out-of-slice callees.
void helper_004889B0(void *object);                                    // 0x004889B0
void helper_00494E10(void *object);                                    // 0x00494E10
void helper_004B7D00(void *manager, int32_t value);                    // 0x004B7D00
void helper_00486450(void *object);                                    // 0x00486450
void helper_004886F0(void *object);                                    // 0x004886F0
void helper_00421770(void *out, uint32_t color);                       // 0x00421770
void helper_0060AF30(void *object, float value);                       // 0x0060AF30
void helper_00626180(void *object);                                    // 0x00626180
int32_t helper_008F12A0();                                            // 0x008F12A0
void helper_008F0790(void *object, int32_t code);                      // 0x008F0790
void helper_004B7890(void *object, void *record);
void helper_0068D2A0(void *object, int32_t a, int32_t b, int32_t c, int32_t d);
uint8_t helper_006F7880(void *object);
int32_t helper_00847830(void *object, void *callback, int32_t id, int32_t kind);
void helper_006F77E0(void *object);
void helper_006F7C40(void *object, int32_t kind);
void helper_006F5710(void *object, int32_t a, int32_t b);
void helper_006F7980(void *object, int32_t kind);
void helper_0069F170(void *player, int32_t rank);
void helper_006F60F0(void *object);
int32_t helper_0064A5B0(void *object, void *out);
void helper_0064A6B0(void *array);
void helper_006A0D30(void *modePtr, int32_t value);
int32_t helper_006A0AA0(void *out, void *time);
float helper_006A0AF0(void *time);
void helper_006A0A60(void *time, float value);
int32_t helper_00674520(void *object);
void helper_0046C410(void *object);
void helper_004047D0(void *dst, void *src, int32_t count, int32_t flag);
void helper_004750C0(void *dst, void *src);
void helper_005F4C20(void *record);
void helper_008F1A20();
void *helper_007B8780(void *object, int32_t value);

// Racer fields used by the Goal-gate helpers.
struct clRacerGoalView {
    uint8_t pad_0000[0xCC];             // +0x0000
    void *status;                      // +0x00CC
    uint8_t pad_00D0[0x1C];             // +0x00D0
    uint32_t *bitmap;                  // +0x00EC
    uint32_t modulus;                  // +0x00F0
    uint8_t pad_00F4[0x250];            // +0x00F4
    int32_t field_344;                 // +0x0344
    uint8_t flag_348;                  // +0x0348
    uint8_t pad_0349[0x43];             // +0x0349
    int32_t field_38C;                 // +0x038C
    uint8_t pad_0390[0x8];              // +0x0390
    int32_t field_398;                 // +0x0398
    uint8_t pad_039C[0x894];            // +0x039C
    uint8_t flag_C30;                  // +0x0C30
};

// The auxiliary record returned by 0x00674520 and consumed by 0x007503A0.
struct clRaceAuxRecord {
    uint8_t pad_0000[0x40];             // +0x0000
    int32_t field_40;                  // +0x0040
    int32_t field_44;                  // +0x0044
    int32_t field_48;                  // +0x0048
    int32_t field_4C;                  // +0x004C
    int32_t field_50;                  // +0x0050
    int32_t field_54;                  // +0x0054
    uint8_t pad_0058[0x8];              // +0x0058
    int32_t field_60;                  // +0x0060
    int32_t field_64;                  // +0x0064
    int32_t field_68;                  // +0x0068
    int32_t field_6C;                  // +0x006C
    int32_t field_70;                  // +0x0070
    int32_t field_74;                  // +0x0074
    int32_t field_78;                  // +0x0078
    int32_t field_7C;                  // +0x007C
    int32_t field_80;                  // +0x0080
    int32_t field_84;                  // +0x0084
    float field_88;                    // +0x0088
    float field_8C;                    // +0x008C
    float field_90;                    // +0x0090
    int32_t field_94;                  // +0x0094
};

// The Goal UI object driven by 0x006F7980 (256+ bytes; only the fields the
// lift touches are named).
struct clRaceStateGoalUi {
    uint8_t pad_0000[0x38];             // +0x0000
    int32_t field_38;                  // +0x0038
    int32_t field_3C;                  // +0x003C
    int32_t field_40;                  // +0x0040
    int32_t field_44;                  // +0x0044
    int32_t field_48;                  // +0x0048
    int32_t field_4C;                  // +0x004C
    int32_t field_50;                  // +0x0050
    int32_t field_54;                  // +0x0054
    int32_t field_58;                  // +0x0058
    uint8_t pad_005C[0xC];              // +0x005C..0x0068
    int32_t field_68;                  // +0x0068
    uint8_t pad_006C[0x4];              // +0x006C
    float field_70;                    // +0x0070
    float field_74;                    // +0x0074
    float field_78;                    // +0x0078
    float field_7C;                    // +0x007C
    uint8_t field_80[0x88];             // +0x0080
};

// clRaceStateGoal / clRaceStateTimeUp are declared canonically in
// clRaceStateCommon.h (included through cont2_common.h).
} // namespace mkdx
