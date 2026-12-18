// ---------------------------------------------------------------------------
// clItemMarioCoinObj.h - Mario Coin item object
// (vtable 0x009E764C, 97 slots, base clItemBase; 0x214 bytes).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clItemMarioCoinObj : clItemBase {
    void *Release(bool deleteThis);   // 0x006E8320 (vtable slot 0)
    void InitSubobject();             // 0x006E8360
    void InitializeSlot(uint32_t *owner); // 0x006E8120
    void UpdateAnimation(float delta);    // 0x006E8450

    float world_matrix[0x10];  // +0x01C0  4x4 float matrix
    float scale;              // +0x0200
    float anim_timer;         // +0x0204
    float velocity_x;         // +0x0208
    float velocity_y;         // +0x020C
    float velocity_z;         // +0x0210
};

extern const float g_itemScaleA18478; // 0x00A18478
extern const float g_itemFloatA17BB0; // 0x00A17BB0
extern const float g_itemFloat991618; // 0x00991618
extern const float g_itemParamTable[]; // 0x00A90960  indexed by the manager's +0x220
extern const float g_itemFloatA17E60;  // 0x00A17E60
extern const double g_itemDoubleA18110; // 0x00A18110
extern const double g_itemDoubleA18108; // 0x00A18108
extern const double g_itemDoubleA176A0; // 0x00A176A0
extern const double g_itemDoubleA17A68; // 0x00A17A68
extern const double g_itemDoubleA17F50; // 0x00A17F50
extern const float g_itemFloat99A784;  // 0x0099A784
float thunk_cisin_008F1BFA(float angle); // 0x008F1BFA
void vfx_effect_state_update();         // 0x00837AF0
void clTaskBase__vtable_init_006D2B30(void *self, uint32_t size, void *owner,
                                      uint32_t a, uint32_t b); // 0x006D2B30
void table_dispatch_006D3FF0(void *self, uint32_t a, uint32_t b,
                             uint32_t c);  // 0x006D3FF0

void *SubobjectStateQuery(void *object);          // 0x0068B8E0
void AssetRegister(void *asset, void *table, int index); // 0x0068BAC0
