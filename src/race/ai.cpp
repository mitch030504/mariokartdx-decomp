// ---------------------------------------------------------------------------
// ai.cpp - rival AI helpers, reconstructed from the lift.
// cont-ai fragment: 00672E00 (rival data ctor) and 006262C0 (rival spawn).
// The other five functions of the ai group are in the parent batch.
// ---------------------------------------------------------------------------
#include "ai.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
// 0x0060AE70 - scale one rival's waypoint entry (0x18-byte stride) by its
// profile: speed float at entry+4, lateral distances at entry+0xA/+0xC and
// the copied 16-bit value at entry+0xE. The record index arrives in EAX.
// @lift 0060AE70
// @this ebx   (profile = [ebp+0xC]; slot = [ebp+8], record index in EAX)
// @class clRivalProfile
// @branches 3
// @indirect 0
// @extra 0x88,0x8C,0x90 (read with rdf32: float loads are not matched by the checker's integer access regex)
void ApplyRivalProfile(int32_t recordIndex, int32_t slot, clRivalProfile *profile)
{
    clRivalAIManagerRecord *record = reinterpret_cast<clRivalAIManagerRecord *>(
        static_cast<char *>(g_rivalAIManager) + recordIndex * 0x28);
    if (record->waypointCount <= 0)
        return;

    int32_t done = 0;
    int32_t offset = 0;
    do {
        int16_t selector = *reinterpret_cast<int16_t *>(
            static_cast<char *>(record->waypoints) + offset);
        if (selector == slot) {
            float *speed = reinterpret_cast<float *>(
                static_cast<char *>(record->waypoints) + offset + 4);
            *speed *= profile->speedScale;                       // +0x88
            *reinterpret_cast<int16_t *>(
                static_cast<char *>(record->waypoints) + offset + 0xE) = profile->field_94; // +0x94
            int16_t *lateral = reinterpret_cast<int16_t *>(
                static_cast<char *>(record->waypoints) + offset + 0xA);
            *lateral = static_cast<int16_t>(FloatToInt(*lateral * profile->lateralScale)); // +0x90
            int16_t *lateral2 = reinterpret_cast<int16_t *>(
                static_cast<char *>(record->waypoints) + offset + 0xC);
            *lateral2 = static_cast<int16_t>(FloatToInt(*lateral2 * profile->lateralScale2)); // +0x8C
        }
        ++done;
        offset += 0x18;
    } while (done < record->waypointCount);
}
// 0x00664BB0 - lazily create the racer's line object and validate it for the
// current course (course parameter +0x128). On a failed validation the line
// object is released and cleared; returns whether it is usable.
// @lift 00664BB0
// @this edi
// @class clRacerAI
// @branches 4
// @indirect 2
bool EnsureRacerLineObject(clRacerAI *racer)
{
    if (racer->lineObject == nullptr) {                   // +0xDA8
        void *object = ::operator new(0x60);
        if (object != nullptr)
            object = RivalLineObjectCtor(object);        // 0x00433930, this in ESI
        else
            object = nullptr;
        racer->lineObject = object;
    }

    void *settings = g_raceSettings;                      // 0x00EAEE7C
    void *raceData = *reinterpret_cast<void **>(static_cast<char *>(settings) + 4);
    int32_t courseParam = *reinterpret_cast<int32_t *>(static_cast<char *>(raceData) + 0x28);

    clRacerLineObject *line = static_cast<clRacerLineObject *>(racer->lineObject);
    if (line->Validate(courseParam + 0x128))              // vtable slot 1
        return true;

    if (racer->lineObject != nullptr) {
        line->Release(true);                             // vtable slot 0
        racer->lineObject = nullptr;
    }
    return false;
}
// 0x00664C20 - reset the racer's line object: clear its cached vectors and
// fields, notify it, clear the info object's 0x4DC dword and (when the global
// compare value is above the limit) force its 0x5C field.
// @lift 00664C20
// @this esi
// @class clRacerAI
// @branches 2
// @indirect 1
void ResetRacerLineObject(clRacerAI *racer)
{
    clRacerLineObject *line = static_cast<clRacerLineObject *>(racer->lineObject);
    if (line == nullptr)
        return;

    racer->field_DC = 0;                                 // +0xDC
    line->field_08 = -1;
    line->field_0C = -1;
    float *vector = &line->vector_10[0];
    for (int i = 0; i < 20; ++i)                          // +0x10..+0x5C
        vector[i] = 0.0f;
    line->Reset();                                       // vtable slot 2

    void *info = racer->info;                             // +0xCC
    void *inner = *static_cast<void **>(info);
    *reinterpret_cast<int32_t *>(static_cast<char *>(inner) + 0x4DC) = 0;

    if (g_lineCompareValue > kLineCompareLimit)           // 0x00EAFF44 vs 0x00A17F38
        line->field_5C = kLineResetValue;                 // 0x00948D5C
}
// 0x00673190 - initialise a rival record: sentinels, the derived 8-byte
// field, zeroed counters, line-object init and the tail initialiser.
// @lift 00673190
// @this esi
// @class clRivalAIRecord
// @branches 1
// @indirect 0
// @extra 0x00 (the lift accesses [esi] with no offset expression)
void InitRivalRecord(clRivalAIRecord *record)
{
    record->field_00 = -1;
    record->field_04 = -1;

    int32_t a = record->field_10;
    int32_t b = record->field_0C;
    int32_t value;
    if (a < 0)
        value = a;
    else
        value = (b > 0) ? b : 0;                          // setle/dec/and
    record->field_08 = value;

    record->field_14 = 0;
    record->field_18 = 0;
    record->field_1C = 0;
    record->field_20 = 0;
    record->field_24 = 0;
    record->field_28 = 0;
    record->field_2C = 0x16;
    record->field_30 = 0;

    LineObjectInit(reinterpret_cast<char *>(record) + 0x4C);  // 0x00606A80
    InitRivalRecordTail(record);                         // 0x006731F0 (tail call)
}
// 0x0069E530 - look the id up in 20 rows of 4 entries (table 0xA8F4A8..0xA8F4F8)
// and return the entry index 0..3, or 6 when nothing matches.
// @lift 0069E530
// @this none
// @branches 4
// @indirect 0
int32_t LookupRivalDifficulty(int32_t id)
{
    for (void **row = g_rivalDifficultyTable; row < g_rivalDifficultyTable + 20; ++row) {
        void *record = *row;
        int32_t index = 0;
        int32_t *entry = static_cast<int32_t *>(record) + 1;   // record + 4
        do {
            if (record != nullptr && *entry == id)
                return index;
            ++index;
            ++entry;
        } while (index < 4);
    }
    return 6;
}
extern char kErrorText[];               // 0x00EAB8A0  sprintf buffer
extern const char kAllocFailFormat[];   // 0x00A10178
extern const char kAllocFailCaption[];  // 0x00A10168
// 0x00672E00 - clRivalCarDataLayout constructor (0x35C bytes). Initialises the
// embedded rival record prefix, the three 0x9C profile records at +0xE8, and
// clears the fourth 0x9C record at +0x2BC word by word; ends with the rival
// record initialiser. this arrives in EAX and is returned in EAX.
// @lift 00672E00
// @this esi   (this arrives in EAX, moved to ESI at 00672E06)
// @class clRivalCarDataLayout
// @branches 1
// @indirect 0
// @extra 0x4C,0xE8 (lea targets passed to 0x606A80, not memory accesses in the lift)
// @delegated 0x2C0,0x2C4,0x2C8,0x2CC,0x2D0,0x2D4,0x2D8,0x2E0,0x2E4,0x2E8,0x2EC,0x2F0,0x2F4,0x2F8,0x2FC,0x300,0x304,0x308,0x30C,0x310,0x314,0x318,0x31C,0x320,0x324,0x328,0x32C,0x330,0x334,0x338,0x33C,0x340,0x344,0x348,0x34C,0x350,0x354,0x358 (word-wise clear of stateBlock; +0x2DC is not written)
void clRivalCarDataCtor(clRivalCarDataLayout *data)
{
    data->field_08 = 0;                       // +0x08
    data->field_0C = 0;                       // +0x0C
    data->field_10 = 0x5B8D7F;                // +0x10
    data->field_14 = 0;                       // +0x14 (16-bit store)

    LineObjectInit(&data->lineObject);       // 0x606A80 on +0x4C
    for (int32_t i = 0; i < 3; ++i)           // +0xE8, +0x184, +0x220
        LineObjectInit(&data->profiles[i]);

    int32_t *words = data->stateBlock;        // +0x2BC
    for (int32_t i = 0; i < 8; ++i)           // +0x2BC..+0x2D8
        words[i] = 0;
    for (int32_t i = 9; i < 0x28; ++i)        // +0x2E4..+0x358
        words[i] = 0;
    words[9] = 0;                            // +0x2E0 stored again (00672F27)

    InitRivalRecord(reinterpret_cast<clRivalAIRecord *>(data)); // 0x673190
}
// 0x006262C0 - create the rival cars. count comes in ECX, the owner object on
// the stack (ret 4). Allocates the per-rival object array, and for each rival
// builds the spawn record from the mode-specific source, allocates and
// constructs a clRivalCar (0xDC8 bytes), ensures its line object and inserts
// it into the owner's first free racer slot.
// @lift 006262C0
// @this none   (ECX is the loop count, argument 1 is the owner at [ebp+8])
// @branches 17
// @indirect 4
void CreateRivalCars(clRivalSpawnOwner *owner, int32_t count)
{
    clRaceMap *raceMap = g_raceMap;                    // 0x00EAEE84, snapshot

    // count * 4 with the mul/seto overflow guard: on overflow the requested
    // size becomes 0xFFFFFFFF (00626309-0062631B).
    uint32_t arrayBytes = static_cast<uint32_t>(count) * 4u;
    if (static_cast<uint32_t>(count) > 0x3FFFFFFFu)
        arrayBytes = 0xFFFFFFFFu;
    g_rivalCarObjects = static_cast<void **>(::operator new(arrayBytes)); // 0x00830CA0 -> [0x00EAEE8C]

    if (count <= 0)
        return;

    clRivalSpawnParam param;
    int32_t index = 0;                                 // ebx
    int32_t profileOffset = 0;                          // [ebp-0xEC], += 0x9C
    int32_t tableOffset = 0;                            // [ebp-0xE8], += 0x14
    void **spawnSlot = &owner->spawned[0];              // [ebp-0xF0] = owner + 0x24

    do {
        param.carIndex = index;                        // +0x00
        param.field_08 = 0;                            // +0x08
        param.field_0C = 0;                            // +0x0C
        param.field_10 = 0;                            // +0x10
        param.field_14 = 0;                            // +0x14
        param.field_18 = 1;                            // +0x18
        param.field_1C = 1;                            // +0x1C
        param.field_20 = 1;                            // +0x20
        param.field_24 = 0;                            // +0x24
        param.field_28 = 0;                            // +0x28
        // NOTE: param.field_04 has no initialiser in the guest either.

        const int32_t mode = g_gameMode;                // 0x00EB8F88
        if (mode == 1) {
            clRivalProfile *profile = reinterpret_cast<clRivalProfile *>(
                reinterpret_cast<char *>(g_rivalData) + profileOffset + 0xE8); // 0x00EAEEA4
            clRivalProfile copy = *profile;             // the 0x27-dword rep movsd
            if (copy.speedScale < kProfileHeightLimit)  // +0x88 vs 0x00A178A8
                profile->speedScale = kProfileDefaultScale; // +0x88 = 0.94 (0x00A178A0)
            param.field_04 = copy.field_60;             // +0x04
            param.field_08 = copy.field_68;             // +0x08
            param.field_0C = copy.field_70;             // +0x0C
            param.field_10 = copy.field_74;             // +0x10
            param.field_14 = copy.field_78;             // +0x14
            param.field_18 = copy.field_7C;             // +0x18
            param.field_1C = copy.field_80;             // +0x1C
            param.field_20 = copy.field_84;             // +0x20
            param.field_24 = copy.field_64;             // +0x24
            param.field_28 = copy.field_6C;             // +0x28
        } else {
            clRivalSpawnSource *source =
                static_cast<clRivalSpawnSource *>(g_rivalSpawnSource); // 0x00EAEEB4
            if (mode == 9 || (source != nullptr &&
                              (source->mode_20 == 1 || source->mode_20 == 2))) {
                // NOTE: mode 9 reaches +0x20 through source without a null
                // check (00626491); preserved.
                const void *table;
                if (source->mode_20 == 2)           // +0x20
                    table = reinterpret_cast<char *>(source->array_1C) + tableOffset + 0x120; // +0x1C
                else if (index <= 5)
                    table = reinterpret_cast<const char *>(0x00996FA0) + tableOffset; // per-kart template
                else
                    table = reinterpret_cast<const void *>(0x00996FA0);               // index > 5 reads entry 0
                const int32_t *entry = static_cast<const int32_t *>(table);
                param.field_04 = entry[0];              // +0x04
                param.field_08 = entry[1];              // +0x08
                param.field_0C = entry[2];              // +0x0C
                param.field_10 = entry[3];              // +0x10
                param.field_14 = entry[4];              // +0x14
            } else {
                char *settings = reinterpret_cast<char *>(g_raceSettings); // 0x00EAEE7C
                void *raceData = *reinterpret_cast<void **>(settings + 4);
                void *course = *reinterpret_cast<void **>(static_cast<char *>(raceData) + 0x28);
                param.field_04 = reinterpret_cast<int32_t>(g_racerObjects[index]); // 0x00EAEDA8
                if (course != nullptr) {
                    param.field_0C = *reinterpret_cast<uint8_t *>(static_cast<char *>(course) + 0x2B5);
                    param.field_10 = *reinterpret_cast<uint8_t *>(static_cast<char *>(course) + 0x2B6);
                    param.field_14 = *reinterpret_cast<uint8_t *>(static_cast<char *>(course) + 0x2B7);
                } else {
                    param.field_0C = g_itemSlotId1;     // 0x00EB8FE4
                    param.field_10 = g_itemSlotId2;     // 0x00EB8FE8
                    param.field_14 = g_itemSlotId3;     // 0x00EB8FEC
                }
            }
        }

        ++g_liveBlockCount;                            // 0x00EAF02C
        void *memory = ::malloc(0xDC8);                 // [0x00943374]
        if (memory == nullptr) {
            ChangeDisplaySettingsW(nullptr, 0);         // [0x0094365C]
            ::sprintf(kErrorText, kAllocFailFormat, 0xDC8, g_liveBlockCount); // [0x009434CC]
            MessageBoxA(nullptr, kErrorText, kAllocFailCaption, 0x51000);     // [0x00943658]
        }

        clRivalCar *car =
            memory != nullptr ? clRivalCarCtor(memory, &param) : nullptr; // 0x00664520
        *spawnSlot = car;

        if (raceMap != nullptr) {                      // [ebp-0xF8]
            if (EnsureRacerLineObject(car))             // 0x00664BB0
                ResetRacerLineObject(car);             // 0x00664C20
        }

        for (int32_t slot = 0; slot < 8; ++slot) {      // owner + 0x04
            if (owner->slots[slot] == nullptr) {
                owner->slots[slot] = *spawnSlot;
                break;
            }
        }

        profileOffset += 0x9C;
        tableOffset += 0x14;
        ++index;
        ++spawnSlot;
    } while (index < count);

    // /GS epilogue (compiler-generated): cookie at 0x00A57ABC is checked
    // against the frame pointer by 0x008C68A1.
    SecurityCheckCookie(g_securityCookie ^ reinterpret_cast<uint32_t>(&param));
}
}
// Win32/CRT imports reached through the IAT (the guest calls them indirectly;
// the declarations are local to this fragment, the IAT slots are in comments).
using HWND = void *;
extern "C" void *malloc(size_t size);                                   // [0x00943374]
extern "C" int sprintf(char *buffer, const char *format, ...);          // [0x009434CC]
extern "C" int MessageBoxA(HWND window, const char *text,
                           const char *caption, unsigned int type);    // [0x00943658] (__stdcall)
extern "C" int ChangeDisplaySettingsW(void *devMode,
                                     unsigned long flags);             // [0x0094365C] (__stdcall)
