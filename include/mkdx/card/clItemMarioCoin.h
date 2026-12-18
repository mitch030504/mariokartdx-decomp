// ---------------------------------------------------------------------------
// clItemMarioCoin.h - Mario Coin item (vtable 0x009E77F4, 97 slots,
// base clItemRollUp; 0x1E4 bytes).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

void RollUpInit();                             // 0x006D9E20 (clItemRollUp vslot 17)
void SpawnEffect(const char *name, int zero, void *self, int id); // 0x006D62E0
void InitTaskBase(void *self, int size, int arg, int a, int b); // 0x006D2B30
void InitExtra(void *self, int a, int b);       // 0x006D3FF0
void DestroySubobject(void *p);                 // 0x0068B9F0
void DestroyVfxInstance(void *vfx);             // 0x004C1AE0
int ItemStateQuery(void *item);                // 0x006726A0
void ItemCallback(uint32_t id);                // 0x0067BDD0
void TableDispatch006D3D00(void *self, float value); // 0x006D3D00 (thiscall)
void clItemMarioCoinObj__vtable_init_006E8120(void *item, uint32_t owner); // 0x006E8120

// clItemRollUp adds no storage below +0x1C0 in the corpus view.
struct clItemRollUp : clItemBase {
};

struct clItemMarioCoin : clItemRollUp {
    clItemMarioCoin(int arg);         // 0x006E86C0 (object and argument on the stack)
    void *Release(bool deleteThis);   // 0x006E8770 (scalar deleting dtor)
    ~clItemMarioCoin();               // 0x006E87A0
    void Init();                      // 0x006E89D0
    void Update();                    // 0x006E8C10
    void CreateSlots(float value);    // 0x006E88C0 (vtable slot 16 = 0x40)

    uint8_t field_E2;        // +0x00E2
    uint8_t _reserved_00E3[0x21]; // +0x00E3..0x0104
    uint32_t field_104;      // +0x0104
    uint8_t _reserved_0108[0xB8]; // +0x0108..0x01C0
    float field_1C0;         // +0x01C0
    float field_1C4;         // +0x01C4
    uint32_t field_1C8;      // +0x01C8
    uint32_t field_1CC;      // +0x01CC
    uint32_t slots_1D0[5];   // +0x01D0..0x01E4
};
