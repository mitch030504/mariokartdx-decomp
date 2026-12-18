// ---------------------------------------------------------------------------
// clDemoTasks.h - attract demo loader, demo task manager and car loader.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// RTTI clAttractDemoLoader, vtable 0x009BADE4.
class clAttractDemoLoader {
public:
    virtual const char *Name();        // slot 6
    virtual void Slot2(float value);   // 0x0060B400
    void Release(int freeFlag);        // 0x0060B130
    virtual ~clAttractDemoLoader();    // 0x0060B160
    int32_t taskType_04;               // +0x04
    uint32_t field_08;                 // +0x08
    clAttractDemoLoader *next_0C;      // +0x0C
    clAttractDemoLoader *prev_10;      // +0x10
    uint8_t field_14[8];               // +0x14
    int32_t field_1C;                  // +0x1C table index
    uint8_t pad_20[4];                 // +0x20
    void *field_24;                   // +0x24
    void *subObject_28;               // +0x28
};

// RTTI clGameDemoTaskManager, vtable 0x009BAE60.
class clGameDemoTaskManager {
public:
    virtual const char *Name();        // slot 6
    virtual void Slot2(float value);   // 0x0060B790
    void Release(int freeFlag);        // 0x0060B620
    virtual ~clGameDemoTaskManager();  // 0x0060B650
    int32_t taskType_04;               // +0x04
    uint32_t field_08;                 // +0x08
    clGameDemoTaskManager *next_0C;    // +0x0C
    clGameDemoTaskManager *prev_10;    // +0x10
    uint8_t field_14[8];               // +0x14
    char nameBuffer_1C[0x10];          // +0x1C
    int32_t nameSize_2C;              // +0x2C
    int32_t nameCapacity_30;          // +0x30
    int32_t field_38;                 // +0x38
    uint8_t pad_3C[0x0C];              // +0x3C
    void *field_48;                   // +0x48
    void *field_4C;                   // +0x4C
};

// RTTI clGameDemoCarLoader, vtable 0x009BAE80.
class clGameDemoCarLoader {
public:
    void Release(int freeFlag);        // 0x0060C470
    virtual ~clGameDemoCarLoader();    // 0x0060C660
    uint8_t pad_04[0x0C];              // +0x04
    void *subObjects[0x11];            // +0x10 released one by one
};

} // namespace mkdx
