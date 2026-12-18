// ---------------------------------------------------------------------------
// clSequenceKingTeresaStamp.cpp - King Teresa stamp sequence from the lift.
//
// The symbol map labels 0x00763EB0 dtor and 0x00763F30 dtor_delete; the lift
// shows the opposite roles (Release body / Init).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceKingTeresaStamp.h"
#include "mkdx/ui/ui_externs.h"
namespace mkdx {
StampOwner *g_stampOwner;              // 0x00EAEE70
// Global keys consulted by the stamp-table walk (roles by evidence only).
extern uint8_t g_stampFlag;            // 0x00EAF507
extern void *g_stampKey;               // 0x00EAFA0C
extern uint32_t g_securityCookie;      // 0x00A57ABC
// 0x00763EB0 - destructor body: release +0x28 through slot 0, restore the
// clSequenceBase vtable, free when the flag byte has bit 0.
// @lift 00763EB0
// @this esi   (esi = ecx at entry)
// @class clSequenceKingTeresaStamp
// @branches 2
// @indirect 2
clSequenceKingTeresaStamp *clSequenceKingTeresaStamp::Release(bool deleteThis)
{
    if (field28 != nullptr) {                      // +0x28
        void *object = field28;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        field28 = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x00763F30 - Init: allocate the 0xF8-byte object at +0x28 (0x007E6AE0) and
// notify the shared owner at [0xEAEE70].
// @lift 00763F30
// @this esi   (esi = ecx at entry)
// @class clSequenceKingTeresaStamp
// @branches 2
// @indirect 0
void clSequenceKingTeresaStamp::Init()
{
    void *memory = AllocGuestBlock(0xF8);           // 0x00830CA0
    field28 = memory != nullptr                    // +0x28
        ? ConstructKingTeresaStampObject(memory)    // 0x007E6AE0
        : nullptr;
    if (g_stampOwner != nullptr)                    // 0x00EAEE70
        UpdateStampTable();                        // 0x00800D20
}
// 0x00800D20 - walks the owner's five 0x14-byte entries against the static
// table at 0x00997030; per entry it either feeds a sound object or updates
// the race-settings sound slot.
// NOTE: the field meanings (owner +0x80 counter, entry +0x00/+0x04/+0x08/
// +0x0C, the 0x876500 tag) are not established; they are named by shape.
// @lift 00800D20
// @this none
// @class StampOwner
// @branches 13
// @indirect 2
void UpdateStampTable()
{
    StampOwner *owner = g_stampOwner;              // 0x00EAEE70
    if (g_raceSettings != nullptr)                  // 0x00EC2A34
        RaceSettings_Init004B7D00(0);               // 0x004B7D00
    owner->field80 = 3;                            // +0x80
    const int32_t values[5] = { 0x60, 0xA, 0xB, 0xC, 0xD };
    for (int i = 0; i < 5; ++i) {
        StampEntry *entry = &owner->entries[i];     // owner + 0x20 + i*0x14
        uint8_t *record = static_cast<uint8_t *>(kStampRecordTable) // 0x00A61FD8
            + (i + owner->field80 * 5) * 8;
        if (entry->field08 == reinterpret_cast<void *>(0x876500)  // +0x08
            && g_stampFlag != 0                     // 0x00EAF507
            && entry->field04 == g_stampKey         // 0x00EAFA0C
            && entry->field0C == 0                  // +0x0C
            && entry->field00 != nullptr) {         // +0x00
            void *object = entry->field00;
            void **vt = *reinterpret_cast<void ***>(object);
            bool first = reinterpret_cast<bool (*)(void *)>(vt[0x08 / 4])(object);
            if (!first && reinterpret_cast<bool (*)(void *)>(
                    vt[0x2C / 4])(object)) {
                StampSound008F0CD0(reinterpret_cast<uint8_t *>(entry) - 4,
                                   *reinterpret_cast<int32_t *>(record + 4),
                                   static_cast<float>(
                                       *reinterpret_cast<int32_t *>(record)));
                continue;
            }
        }
        void *settings = g_raceSettings;             // 0x00EC2A34
        if (settings == nullptr)
            continue;
        if (*reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(settings) + 0xC1C) != 0) {
            RaceSettings_Play004B7C40(settings, values[i], 0.0f); // 0x004B7C40
        } else {
            settings = static_cast<uint8_t *>(settings) + 0x678;
        }
        if (settings == nullptr)
            continue;
        void *soundObject = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(settings) + 0x04);
        if (soundObject != nullptr)
            SoundStop008EFBE0(reinterpret_cast<uint8_t *>(entry) - 4); // 0x008EFBE0
        StampSound008F0CD0(reinterpret_cast<uint8_t *>(entry) - 4,
                           *reinterpret_cast<int32_t *>(record + 4),
                           static_cast<float>(*reinterpret_cast<int32_t *>(record)));
    }
    __security_check_cookie(g_securityCookie ^ reinterpret_cast<uint32_t>(&owner)); // 0x008C68A1
}
}
