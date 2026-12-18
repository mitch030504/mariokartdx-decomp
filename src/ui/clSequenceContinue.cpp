// ---------------------------------------------------------------------------
// clSequenceContinue.cpp - continue sequence (credit screen) and the shared
// scene-state helpers it uses.
//
// Reconstructed in chunk 3: the array clear, the destructor pair, the screen
// release, the phase update, and the two scene-record helpers. The
// 0x00760D70 / 0x007BE620 / 0x007BF260 / 0x00718190 bodies are recorded as
// deferred in REPORT.md (SEH-heavy scene code).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
void ContinueScreenTick();                        // 0x007BE620
int32_t ContinueScreenInit(void *network);       // 0x00718190 (network in EAX)
void ContinueScreenRelease();                     // 0x00760CD0
void SetupContinueOwner(void *owner);              // 0x006F4140
void UpdateContinueOwner();                       // 0x006F53A0
int SubmitContinueRequest(void *record, uint32_t size); // 0x008ECDF0
void **g_continueArrayOwner;                      // 0x00EAEEC4
void *g_continueOwner;                            // 0x00EAEEB8
int32_t g_continueCursor;                         // 0x00A7AF28
ContinuePhaseTable g_continuePhaseTable;           // 0x00A7A0E0
uint8_t g_continueFlag;                           // 0x00EAF507
int32_t g_continueMode;                           // 0x00EAFA0C
int32_t g_continueState;                          // 0x00EB8F8C
// 0x00676710 - clears the 50 dwords of [0xEAEEC4]->object at +0xCC..+0x194
// to 6 (the range end is computed once, the loop stops on equality).
// @lift 00676710
// @this none
// @class clSequenceContinue
// @branches 2
// @indirect 0
void ClearContinueArray()
{
    ContinueArrayOwner *owner =
        *reinterpret_cast<ContinueArrayOwner **>(g_continueArrayOwner); // 0x00EAEEC4
    for (int32_t *entry = owner->entries; entry != owner->entries + 50; ++entry)
        *entry = 6;
}
// 0x00760CA0 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00760CA0
// @this esi   (esi = ecx at entry)
// @class clSequenceContinue
// @branches 1
// @indirect 1
clSequenceContinue *clSequenceContinue::Release(bool deleteThis)
{
    this->~clSequenceContinue();       // 0x00760CD0
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x00760CD0 - destructor body: releases +0x30 through its vtable slot 0
// (argument 1), the menu-net helper at +0x2C, the state object at +0x28, then
// restores the base vtable.
// @lift 00760CD0
// @this esi   (esi = ecx at entry)
// @class clSequenceContinue
// @branches 3
// @indirect 2
clSequenceContinue::~clSequenceContinue()
{
    if (field30 != nullptr) {                              // +0x30
        static_cast<Releasable *>(field30)->Release(true); // [vtable+0x00]
        field30 = nullptr;                                 // +0x30
    }
    if (field2C != nullptr) {                               // +0x2C
        ReleaseSequenceNetSlots(field2C);                   // 0x00765BA0
        field2C = nullptr;                                 // +0x2C
    }
    if (field28 != nullptr) {                               // +0x28
        --g_liveBlockCount;
        g_sequenceNetState = nullptr;                      // 0x00EAEE74
        ::operator delete(field28);
        field28 = nullptr;                                 // +0x28
    }
}
// 0x00761000 - releases the +0x30 screen (vtable slot 0, argument 1) after
// updating the owner at [0xEAEEB8] and, when the screen still exists, drops the
// cursor to -1 if the [0xEC3750] network query says the screen is still in use.
// @lift 00761000
// @this esi   (esi = ecx at entry)
// @class clSequenceContinue
// @branches 5
// @indirect 2
void clSequenceContinue::ReleaseScreen()
{
    SetupContinueOwner(g_continueOwner);              // 0x006F4140 (owner in ECX)
    UpdateContinueOwner();                            // 0x006F53A0
    if (field30 != nullptr) {                         // +0x30
        if (!CallVtableSlotBool(field30, 14)) {        // [vtable+0x38]
            bool keepCursor = false;
            if (g_network != nullptr)                 // 0x00EC3750
                keepCursor = ContinueScreenInit(g_network) > 1; // 0x00718190 (network in EAX)
            if (!keepCursor)
                g_continueCursor = -1;                // 0x00A7AF28
        }
    }
    g_continueState = 0;                              // 0x00EB8F8C
    if (field30 != nullptr) {                         // +0x30
        static_cast<Releasable *>(field30)->Release(true); // [vtable+0x00]
        field30 = nullptr;                            // +0x30
    }
    struct MenuRootWords { uint8_t pad00[0x164]; uint16_t field164; }; // 0x00EC2A08
    reinterpret_cast<MenuRootWords *>(g_menuRoot)->field164 = 0;
}
// 0x00761070 - slot 3: ticks the screen when none is owned, dispatches the
// phase handler selected by +0x40, then runs the generic menu phase machine
// (manager phase at [0xEAEE6C]+0x10, successor written to [0xEAEE58]+0x40).
// @lift 00761070
// @this esi   (esi = ecx at entry)
// @class clSequenceContinue
// @branches 5
// @indirect 1
void clSequenceContinue::UpdatePhase()
{
    if (field30 == 0)                                 // +0x30
        ContinueScreenTick();                         // 0x007BE620
    typedef void (*PhaseHandler)(clSequenceContinue *);
    reinterpret_cast<PhaseHandler>(g_continuePhaseTable.handler[field40])(this); // 0x00A7A0E0, +0x40
    int32_t *phase = reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(static_cast<void *>(g_sceneManager)) + 0x10); // 0x00EAEE6C +0x10
    if (*phase == -1) {
        if (*phase == 6)
            *phase = -1;
        else
            *phase = *phase + 1;
        return;
    }
    if (*phase != 6)
        return;
    int32_t next = ComputeNextSelector(g_sceneManager); // 0x007BDD30
    *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(static_cast<void *>(g_sequenceManager)) + 0x40) = next; // +0x40
    int32_t again = *phase;
    if (again == 6)
        *phase = -1;
    else
        *phase = again + 1;
}
// 0x008F0970 - reads a continue scene record: when its +0x0C magic matches
// 0x876500, the language byte is set, +0x08 matches the mode, +0x10 is clear
// and +0x04 exists, asks the +0x04 interface (slot 2) and, when it accepts,
// calls slot 27 with the output pointer. `out` is zeroed on every refusal.
// @lift 008F0970
// @this esi   (custom ABI: record in ESI, out pointer in EDI)
// @class ContinueSceneRecord
// @branches 6
// @indirect 2
int32_t ReadContinueSceneRecord(ContinueSceneRecord *record, int32_t *out)
{
    if (record->field0C != 0x876500 || g_continueFlag == 0) { // +0x0C, 0x00EAF507
        *out = 0;
        return 0;
    }
    if (record->field08 != g_continueMode || record->field10 != 0 || record->field04 == nullptr) { // +0x08, +0x10, +0x04
        *out = 0;
        return 0;
    }
    if (!CallVtableSlotBool(record->field04, 2)) {     // [vtable+0x08]
        *out = 0;
        return 0;
    }
    return CallVtableSlot(record->field04, 27,
                          static_cast<int>(reinterpret_cast<intptr_t>(out))); // [vtable+0x6C]
}
// 0x008F0B50 - submits a 0x14-byte request record {0x72756370, 4, +0x04
// interface, 0, 0x2508} through 0x008ECDF0; returns 0x80000019 when the record
// gate (same checks as 0x008F0970) refuses.
// @lift 008F0B50
// @this esi   (custom ABI: record in ESI)
// @class ContinueSceneRecord
// @branches 6
// @indirect 1
int32_t SubmitContinueSceneRecord(ContinueSceneRecord *record)
{
    if (record->field0C != 0x876500 || g_continueFlag == 0) // +0x0C, 0x00EAF507
        return static_cast<int32_t>(0x80000019);
    if (record->field08 != g_continueMode || record->field10 != 0 || record->field04 == nullptr) // +0x08, +0x10, +0x04
        return static_cast<int32_t>(0x80000019);
    if (!CallVtableSlotBool(record->field04, 2))       // [vtable+0x08]
        return static_cast<int32_t>(0x80000019);
    struct RequestRecord {
        uint32_t magic;                            // +0x00  0x72756370
        uint32_t size;                             // +0x04  4
        void *object;                              // +0x08  the +0x04 interface
        uint32_t unknown;                          // +0x0C  never written
        uint32_t tail;                             // +0x10  0x2508
    };
    RequestRecord request = { 0x72756370u, 4u, record->field04, 0u, 0x2508u };
    return SubmitContinueRequest(&request, 0x14);      // 0x008ECDF0 (record in EDI, size on the stack)
}
}
