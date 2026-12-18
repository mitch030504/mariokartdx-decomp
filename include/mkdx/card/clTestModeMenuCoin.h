// ---------------------------------------------------------------------------
// clTestModeMenuCoin.h - TestMode coin/credit menu entry
// (vtable 0x00A0FDF4, 5 slots, base clTestModeMenuTask).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

void TestModeMenuInit(void *self);              // 0x00807100 (this in ECX)
void TestModeMenuLayout(void *self, int size);  // 0x00807290 (this in EAX)

struct clTestModeMenuCoin : clTestModeMenuTask {
    static clTestModeMenuCoin *Create();   // 0x0082D7E0
    void Configure();                     // 0x00810220 (vtable slot 3)
    void BuildMenu();                     // 0x0080F2C0

    uint32_t entry_index;    // +0x0010
    uint32_t coin_count_1;   // +0x0014
    uint32_t coin_count_2;   // +0x0018
    uint32_t coin_count_3;   // +0x001C
    uint32_t coin_flag;      // +0x0020
    float anim_timer;        // +0x0024
    float anim_speed;        // +0x0028
    float anim_phase;        // +0x002C
    uint32_t max_entries;    // +0x0030
    uint8_t enabled;         // +0x0034
    uint8_t _reserved_0035[0x3]; // +0x0035..0x0038
    void Update();           // 0x0080F370 (vtable slot 2)

    uint8_t _reserved_0038[0x8];   // +0x0038..0x0040
    uint8_t _reserved_0040[0x40];  // +0x0040..0x0080
    uint8_t flag_80;         // +0x0080
    uint8_t _reserved_0081[0x48F]; // +0x0081..0x0510
    uint32_t ptr_510;        // +0x0510  pointer pair (read together)
    uint32_t ptr_518;        // +0x0518
    uint8_t _reserved_51C[0x1C];    // +0x051C..0x0538
    uint32_t ptr_538;        // +0x0538
    uint32_t ptr_540;        // +0x0540
    uint8_t _reserved_544[0x83C];   // +0x0544..0x0D80
    uint32_t ptr_D80;        // +0x0D80
    uint32_t ptr_D88;        // +0x0D88
    uint8_t _reserved_D8C[0x1C];    // +0x0D8C..0x0DA8
    uint32_t ptr_DA8;        // +0x0DA8
    uint32_t ptr_DB0;        // +0x0DB0
};

// Helpers of the update (outside this batch).
void clTestModeMenuBookkeeping__draw(void *buffer, int32_t length); // 0x00807BF0
void Sprite__vtable_init_004B9240(uint32_t *object); // 0x004B9240
void asset_testmode_bin_00600F20(void *object);      // 0x00600F20

// Runtime formatter used by the update (function pointer at 0x94366C).
extern int (*g_formatText)(char *buffer, const char *format, ...); // 0x0094366C
