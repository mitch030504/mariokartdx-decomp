// ---------------------------------------------------------------------------
// clMarioCoinScene.h - Mario Coin presentation scene (vtable 0x00A085D4,
// 23 slots, base clMenuSceneBase). 0xC0 + 0xD8 == 0x198 allocation.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// clMarioCoinAnimation (vtable 0x009FA8A4) is an embedded menu animation;
// only the members touched by this batch are named.
struct clMarioCoinAnimation : clMenuAnimationBase {
    void Advance();        // 0x007A3FA0
    void CleanupState();   // 0x007A4050
    void Update();         // 0x007A40F0
    uint32_t field_8C;     // +0x008C  handler index
    uint8_t _reserved_0090[0x8];   // +0x0090..0x0098
    int32_t field_98;     // +0x0098  parameter value pushed to the interface
    uint8_t _reserved_009C[0x28];  // +0x009C..0x00C4
    uint8_t flag_C4;       // +0x00C4  gates the interface notifications
    uint8_t _reserved_00C5[0x3];   // +0x00C5..0x00C8
    uint32_t counter_C8;   // +0x00C8  bumped on every handled update
    uint8_t _reserved_00CC[0xC];   // +0x00CC..0x00D8
};

// Per-state handler table indexed by field_8C.
extern void (*g_animHandlerTable[])(clMarioCoinAnimation *); // 0x00A786F0

struct clMarioCoinScene : clMenuSceneBase {
    void *Release(bool deleteThis);   // 0x007E76C0 (scalar deleting dtor)
    ~clMarioCoinScene();              // 0x007E76F0
    void AdvanceAnimation();          // 0x007E7900 (vtable slot 7)
    void CleanupAnimation();          // 0x007E7910 (vtable slot 8)
    bool CheckBootFlag();             // 0x007E7980 (vtable slot 9)
    const char *GetString();          // 0x007E7680 (vtable slot 6)
    void SetParam(float value);       // 0x007E79A0 (vtable slot 18)
    bool IsShown();                   // 0x007E7920 (vtable slot 11)
    void ResetTable();                // 0x007B8800
    int FindRow(uint32_t value);       // 0x007BBE80
    int FindRowOrMinus1(uint32_t value); // 0x007BBEF0
    bool HasLiveEntry();              // 0x007BBF60

    uint8_t string_buffer[16]; // +0x00A4  SSO buffer of the scene string
    uint32_t string_size;     // +0x00B4
    uint32_t string_capacity; // +0x00B8
    clMarioCoinAnimation animation;  // +0x00C0  embedded 0xD8-byte animation
};

bool QueryMenuSceneFlag(void *self, void *sceneField); // 0x007FB6C0
void RegisterCoinEntry(int index, int type, uint32_t base); // 0x007E48D0
void RaceStatePlayerListInsert(void *value, void *list);    // 0x0047B310
// Animation subobject services called from the scene (outside this batch).
void DestroyParamMap(void *paramMap);      // 0x0060D900
void DestroyAnimationSub(void *subobject);  // 0x00402CD0
void NotifyStateBegin(void *self);                     // 0x007B5690
void CHandleInit(void *self, uint32_t size);           // 0x004B75D0

