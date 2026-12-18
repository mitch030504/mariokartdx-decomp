// ---------------------------------------------------------------------------
// clGameDemoBaseTask.h - base class of the demo tasks (RTTI
// clGameDemoBaseTask, vtable 0x009BB5CC, base xelib::clTaskBase).
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

struct DemoSceneHandler;
// Tail of the base task: the 0x18 bytes at +0x58 as six named pointers.
struct GameDemoTail58 {
    void *field_58;
    void *field_5C;
    void *field_60;
    void *field_64;
    void *field_68;
    void *field_6C;
};

class clGameDemoBaseTask {
public:
    virtual ~clGameDemoBaseTask();            // slot 0 (0x00613920)
    const char *Name();                       // 0x00613680 slot 6
    void Release(int freeFlag);               // 0x006138F0
    virtual void Slot7(uint32_t a, uint32_t b); // 0x00613A70
    void UpdateA();                           // 0x00613DA0
    void UpdateB();                           // 0x00613E10
    void ReleaseHandler();                    // 0x00613E80
    void RunHandlerA();                       // 0x00613E90
    void RunHandlerB();                       // 0x00613EA0
    void SetFlag18();                         // 0x00613FF0

    int32_t taskType_04;                      // +0x04
    uint32_t field_08;                        // +0x08
    clGameDemoBaseTask *next_0C;              // +0x0C
    clGameDemoBaseTask *prev_10;              // +0x10
    uint8_t field_14[4];                      // +0x14
    union { uint8_t field_18; uint8_t flag18; }; // +0x18
    uint8_t pad_19[3];                        // +0x19..0x1C
    char nameBuffer_1C[0x10];                 // +0x1C
    int32_t size_2C;                         // +0x2C
    union { int32_t capacity_30; uint32_t field30; }; // +0x30
    uint8_t pad_34[4];                        // +0x34..0x38
    union { uint32_t field_38; uint32_t field38; }; // +0x38
    union { int32_t field_3C; uint32_t state; };    // +0x3C
    uint8_t pad_40[4];                         // +0x40
    union { void *field_44; void *field44; };  // +0x44  C16: owned object
    union { void *field_48; void *field48; };  // +0x48  C16: helper object
    union { void *field_4C; void *field4C; };  // +0x4C  C16: helper object
    union { void *field_50; DemoSceneHandler *handler; }; // +0x50
    union { void *field_54; void *field54; }; // +0x54
    void *field_58;                           // +0x58
    void *field_5C;                           // +0x5C
    void *field_60;                           // +0x60
    void *field_64;                           // +0x64
    void *field_68;                           // +0x68
    void *field_6C;                           // +0x6C
    uint32_t field_70;                        // +0x70  C16
    union { uint32_t field_74; uint32_t field74; }; // +0x74  C16
    uint32_t field_78;                        // +0x78  C16
    uint8_t pad_7C[0x0C];                      // +0x7C
    union { void *slots_88[8]; void *slots[8]; }; // +0x88  C16: eight handler slots
};
static_assert(sizeof(clGameDemoBaseTask) == 0xA8, "modelled prefix is 0xA8 bytes");

} // namespace mkdx
