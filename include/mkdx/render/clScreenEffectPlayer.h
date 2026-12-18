// ---------------------------------------------------------------------------
// clScreenEffectPlayer.h - screen effect player task (group clScreenEffectPlayer).
//
// RTTI  : clScreenEffectPlayer, vtable 0x009D89B0, 7 slots, base xelib::clTaskBase
//         (vtable 0x00A101D0), size 0x8C (corpus). The +0x1C block is an MSVC
//         std::string; +0x78/+0x7C/+0x80 are owned pointer blocks.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
namespace xelib {
struct EffectBitset;
struct ScreenTaskManagerEntry {
    void *head;                               // +0x00
    void *tail;                               // +0x04
    u8 flag;                                  // +0x08
    u8 pad[3];                                // +0x09
};
struct ScreenTaskManager {
    void *vtable;                             // +0x00
    s32 typeCount;                            // +0x04
    ScreenTaskManagerEntry *listsA;           // +0x08
};
extern ScreenTaskManager *g_taskManager;       // 0x00EC3740
class clScreenEffectPlayer {
public:
    const char *Name();                       // 0x00690D00
    void *Release(bool deleteThis);           // 0x00690E60 (slot 0)
    ~clScreenEffectPlayer();                  // 0x00690E90
    void Update();                            // 0x00690F90

    void *vtable;                             // +0x00 (0x009D89B0)
    s32 taskType;                             // +0x04
    s32 taskState;                            // +0x08
    void *taskPrev;                           // +0x0C
    void *taskNext;                           // +0x10
    u8 pad14[0x8];                            // +0x14
    char nameBuffer[16];                      // +0x1C
    u32 nameSize;                             // +0x2C
    u32 nameCapacity;                         // +0x30
    u8 pad34[0x4];                            // +0x34
    void *field38;                            // +0x38  matrix block copied by Update
    u8 pad3C[0x38];                           // +0x3C..+0x74
    f32 field74;                              // +0x74  set to 1.0 by Update
    void *object78;                           // +0x78
    u32 *array7C;                             // +0x7C
    u32 *mask80;                              // +0x80
    u32 maskBitsPerWord84;                    // +0x84
    u32 field88;                              // +0x88
};
extern const char kScreenEffectDefaultName[];  // 0x009D8960
extern GuestPtr g_screenConfig;               // 0x00EAF4B0
extern const f32 g_effectValue;               // 0x00993134
// Entry of the +0x7C pool: +0x00 bitset, +0x08/+0x09 flags.
struct EffectEntry {
    struct EffectBitset *bitset;              // +0x00
    u8 pad04[0x4];                            // +0x04
    u8 flag08;                                // +0x08
    u8 flag09;                                // +0x09
};
struct EffectBitset {
    u8 pad00[0x48];                           // +0x00..+0x48
    u32 *bits;                                // +0x48
    u32 wordCount;                            // +0x4C
};
}
