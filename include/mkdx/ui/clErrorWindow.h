// ---------------------------------------------------------------------------
// clErrorWindow.h - the error banner task (RTTI clErrorWindow, vtable
// 0x009BAD28, base xelib::clTaskBase).  Its destructor is the same inlined
// task-list unlink prefix as the sequence manager's.
// ---------------------------------------------------------------------------
#pragma once
#include "ui_common.h"
namespace mkdx {
void ReleaseErrorWindowSubObject(void *object);   // 0x005E5CB0
class clErrorWindow {
public:
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual const char *Name();        // slot 6
    virtual ~clErrorWindow();          // 0x00609480
    void Release(int freeFlag);        // 0x00609450

    int32_t taskType_04;               // +0x04
    uint32_t field_08;                 // +0x08
    clErrorWindow *next_0C;            // +0x0C
    clErrorWindow *prev_10;            // +0x10
    uint8_t field_14[8];               // +0x14
    char nameBuffer_1C[0x10];          // +0x1C
    int32_t nameSize_2C;               // +0x2C
    int32_t nameCapacity_30;           // +0x30
    uint8_t pad_34[0x1C];              // +0x34
    void *subObject_50;               // +0x50
};
}
