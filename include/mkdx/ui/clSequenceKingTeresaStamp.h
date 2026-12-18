// ---------------------------------------------------------------------------
// clSequenceKingTeresaStamp.h - King Teresa stamp sequence (vtable 0x009F5704)
// plus the owner object at [0x00EAEE70] and its 5-entry table at +0x20.
//
// The symbol map labels 0x00763EB0 dtor and 0x00763F30 dtor_delete; the lift
// shows a destructor body and an Init (it allocates and notifies).
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clSequenceBase.h"

namespace mkdx {

// One 0x14-byte entry of the owner's table; meanings by shape only.
struct StampEntry {
    void *field00;                    // +0x00
    void *field04;                    // +0x04
    void *field08;                    // +0x08  compared with 0x876500
    uint8_t field0C;                  // +0x0C
    uint8_t pad0D[7];                 // +0x0D
    int32_t field14;                  // +0x14 (next entry's +0x00)
};

// Owner object at [0x00EAEE70] (shared with the title-select sequence).
struct StampOwner {
    uint8_t pad00[0x20];             // +0x00
    StampEntry entries[5];          // +0x20
    int32_t field80;                 // +0x80  table count/index, set to 3
};

extern StampOwner *g_stampOwner;       // 0x00EAEE70

// 0x00800D20 - walks the owner's 5 entries against the static table at
// 0x00997030 and updates the stamp sound/state.
void UpdateStampTable();

// Out-of-chunk helpers.
void *ConstructKingTeresaStampObject(void *memory);  // 0x007E6AE0
void RaceSettings_Init004B7D00(int32_t arg);         // 0x004B7D00
void RaceSettings_Play004B7C40(void *settings, int32_t id, float value); // 0x004B7C40
void SoundStop008EFBE0(void *object);                 // 0x008EFBE0
void StampSound008F0CD0(void *thisPtr, int32_t arg1, float arg2); // 0x008F0CD0

// Static record table walked by UpdateStampTable (address only).
extern uint8_t kStampRecordTable[];   // 0x00A61FD8

} // namespace mkdx
