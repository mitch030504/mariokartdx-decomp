// ---------------------------------------------------------------------------
// clTrophyAnimationTask.h - trophy animation task (vtable 0x009EEED0).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Fields are the ones the reconstructed bodies touch, named by offset only.
// The large members 0x00613AA0 / 0x006B29D0 / 0x00724890 are deferred.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern const char kTrophyTaskName[];    // 0x009EEEA0

class clTrophyAnimationTask {
public:
    virtual void Slot0();
    virtual void Slot1();

    clTrophyAnimationTask *Release(bool deleteThis); // 0x00724510 (slot 0)
    const char *Name();                // 0x00724350
    void PollState();                  // 0x00724CE0
    void CheckPanel();                 // 0x00725400

    uint8_t pad04[0x18];              // +0x04
    char nameBuffer[0x10];             // +0x1C
    uint32_t nameSize;                 // +0x2C
    uint32_t nameCapacity;             // +0x30
    uint8_t pad34[0x24];              // +0x34
    void *field58;                    // +0x58  embedded object (vptr)
    uint8_t pad5C[0x18];              // +0x5C
    uint8_t field74;                   // +0x74
    uint8_t pad75[0x03];              // +0x75
    uint32_t field78;                  // +0x78
    uint8_t pad7C[0x0C];              // +0x7C
    uint8_t field88;                   // +0x88
    uint8_t pad89[0x67];              // +0x89
    uint8_t fieldF0;                   // +0xF0
    uint8_t padF1[0x17];              // +0xF1
    void *field108;                    // +0x108
    uint8_t pad10C[0x08];             // +0x10C
    uint8_t field114;                  // +0x114
    uint8_t pad115[0x03];             // +0x115
    uint32_t field118;                 // +0x118
    uint32_t field11C;                 // +0x11C
};

// 0x0068ED40 - copies the 0x66-byte state record at ECX to the record at EAX
// (dwords +0x00..+0x60, then the two bytes +0x64/+0x65).
void CopyTrophyState(void *destination, const void *source);

} // namespace mkdx
