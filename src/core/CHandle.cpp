// CHandle.cpp - see include/mkdx/core/CHandle.h.
//
// Group CHandle of the B09-core partition. Names are LIKELY role names (the
// symbol map only says "CHandle"); every offset is the lift's.
#include "mkdx/core/CHandle.h"
namespace mkdx {
void *g_engine;
void *g_renderGlobal;
void (*g_vfnA6214C)();
void (*g_vfnA62148)();
void *g_dispatchA621D8[1];
// ---------------------------------------------------------------------------
// Guest globals used by this file (definitions live in the runtime).
// ---------------------------------------------------------------------------
void *g_sequenceManager;
void *g_playdata;
void *g_sceneManager;
void *g_netService;
void *g_usbDongle;
void *g_cardService;
void *g_raceSettings;
void *g_netGlobalA;
void *g_displayConfig;
void *g_cardVendor;
void *g_bootGateObject;
void *g_errorQueue;
void *g_globalEC3758;
u8 g_eventMode;
u32 g_chandleTypeId;
u8 g_soundEnabled;
u32 g_displayState;
void (*g_modeTable[256])(void *);
void (*g_modeSlotA6214C)();
void (*g_modeSlotA62148)();
void (*g_modeSlotA62150)();
void (*g_modeSlotA62154)();
void (*g_modeSlotA6215C)();
void (*g_modeSlotA62164)();
void (*g_modeSlotA62168)();
void (*g_modeSlotA6216C)();
void (*g_modeSlotA62184)();
void (*g_modeSlotA62194)();
void (*g_modeSlotA6219C)();
void (*g_modeSlotA621BC)();
// ---------------------------------------------------------------------------
// 0x008F0790 - acquire a CHandle.
//
// Checks the handle tag (magic, audio enable, type id, valid byte, target)
// and then asks the target twice: slot 2 must return false ("not busy"), and
// slot 37 fills the local word.  When slot 37 succeeds and the hidden owner
// register (EDI) is non-null, the owner is told with 0x008EFBE0.
// Non-standard ABI: this in EAX (moved to ESI), the second argument in EDI,
// the first argument on the stack (ret 4).
// @lift 008F0790
// @this esi
// @class CHandle
// @branches 8
// @indirect 2
// ---------------------------------------------------------------------------
s32 CHandleAcquire(CHandle *handle, void *owner)
{
    if (handle->magic != kCHandleMagic)                 // +0x0C
        return (s32)kCHandleError;
    if (g_soundEnabled == 0)                            // 0x00EAF507
        return (s32)kCHandleError;
    if (handle->target_type != g_chandleTypeId)         // +0x08, 0x00EAFA0C
        return (s32)kCHandleError;
    if (handle->valid != 0)                             // +0x10
        return (s32)kCHandleError;
    if (handle->target == nullptr)                      // +0x04
        return (s32)kCHandleError;

    CHandleTarget *target = (CHandleTarget *)handle->target;
    CHandleTargetVtable *vtbl = (CHandleTargetVtable *)target->targetVtable;
    if (vtbl->isLive(target))                         // slot 2
        return (s32)kCHandleError;

    u32 value = 0;
    s32 result = vtbl->acquire(target, &value);       // slot 37
    if (result == 0 && owner != nullptr)
        Sub8EFBE0(owner, &value);                       // 0x008EFBE0
    return result;
}
// ---------------------------------------------------------------------------
// 0x004B6660 - notify an owner about a handle.
//
// If the owner argument (EDI) is non-null the owner is passed straight
// through; otherwise the address just past the handle (+0x14, outside the
// 0x14-byte handle) is passed instead.  In both cases the target's slot 2 is
// consulted first and 0x008F1390 does the notification.
// Non-standard ABI: this in ESI, first argument in EDI, other arguments on
// the stack (ret 8).
// @lift 004B6660
// @this esi
// @class CHandle
// @branches 5
// @indirect 2
// ---------------------------------------------------------------------------
void CHandleNotifyOwner(CHandle *handle, void *arg8, void *argC, void *owner)
{
    if (owner != nullptr) {
        if (handle->target == nullptr)                  // +0x04
            return;
        CHandleTarget *target = (CHandleTarget *)handle->target;
        CHandleTargetVtable *vtbl = (CHandleTargetVtable *)target->targetVtable;
        if (vtbl->isLive(target))                     // slot 2
            return;
        Sub8F1390(handle, arg8, argC, owner);
    } else {
        if (handle->target == nullptr)                  // +0x04
            return;
        CHandleTarget *target = (CHandleTarget *)handle->target;
        CHandleTargetVtable *vtbl = (CHandleTargetVtable *)target->targetVtable;
        if (vtbl->isLive(target))                     // slot 2
            return;
        // The 4th argument is the owner record at handle+0x14.
        Sub8F1390(handle, arg8, argC, (void *)((u8 *)handle + 0x14));
    }
}
// ---------------------------------------------------------------------------
// 0x007C4840 - probe the play-data handle table for a free slot.
//
// Walks three 0x14-byte CHandle records against the 7-entry index pattern
// {0,1,2,10,11,3,4}; the dword read from g_playdata+0xF5C must reach 2.
// Returns whether the running value is 2.  The nested loops and the two
// loop limits (7 and 4) are kept exactly as lifted.
// @lift 007C4840
// @this none
// @branches 10
// @indirect 0
// ---------------------------------------------------------------------------
bool FindFreeHandleSlot()
{
    const u32 kProbe[7] = {0, 1, 2, 10, 11, 3, 4};
    const u32 kTwo = 2;

    u32 value = 2;                       // EAX, compared with EDI (2)
    u32 entryIndex = 0;                  // EDX
    u32 found = 2;                       // [ebp-0x28]
    u32 entry = 0;                       // [ebp-0x24]

    do {
        if (value != kTwo)
            break;
        u32 count = (entryIndex != 0) ? 1u : 0u;
        u32 limitA = count * 4 + 3;      // 7
        u32 limitB = count + count + 2;  // 4
        bool stop = false;
        for (u32 outer = 0; outer < limitA && !stop; ++outer) {
            if (value != kTwo) {        // [ebp-0x30] loop guard
                stop = true;
                break;
            }
            for (u32 inner = 0; inner < limitB; ++inner) {
                if (value != kTwo)
                    { stop = true; break; }
                u32 probe = kProbe[inner] + entry;
                u32 slot = inner + probe * 4;
                value = ((u32 *)g_playdata)[0xF5C / 4 + slot];
                if ((s32)entryIndex >= 6) {   // dead in this loop (edx <= 2)
                    value = found;
                } else if ((s32)value >= (s32)kTwo) {
                    value = found;
                } else {
                    found = value;
                }
            }
        }
        entry += 0x14;
        ++entryIndex;
    } while ((s32)entry <= 0x28);
    StackCookieCheck();     // 0x008C68A1, ECX = frame cookie
    return value == kTwo;
}
// ---------------------------------------------------------------------------
// 0x007C4B80 - refresh one card handle.
//
// Probes the table, passes the probe result to the service slot at +0x14,
// probes again and (when the table owner exists) constructs a new CHandle,
// then sends the completion id.  this arrives in EAX.
// @lift 007C4B80
// @this esi
// @class CardHandleOwner
// @branches 3
// @indirect 2
// ---------------------------------------------------------------------------
void CardHandleRefresh(void *owner)
{
    CardHandleOwner *self = (CardHandleOwner *)owner;
    void *service = self->field64;                        // +0x64

    bool found = FindFreeHandleSlot();
    CardServiceSlot *slot = *(CardServiceSlot **)((u8 *)service + 0x14);
    slot->slot5(&self->field64, 0xEABA7103, found ? 1 : 0);

    if (!FindFreeHandleSlot() && g_netGlobalA != nullptr) // 0x00EC2A34
        ForwardToSub4B75D0(g_netGlobalA, 0x14);           // ECX = 0, EDX = 0x10

    void *serviceAgain = self->field64;                   // +0x64
    CardServiceSlot *slot2 = *(CardServiceSlot **)((u8 *)serviceAgain + 0x14);
    slot2->slot5(&self->field64, 0xC9207D7E, 1);
}
// ---------------------------------------------------------------------------
// 0x0076A420 - bind a handle from the global handle table.
//
// Builds a stack CHandle (magic 0x00876500, live vtable 0x009B3708), looks up
// entry index*0x54+0x3C in the 0x00EC2A34 table, and either reports -1 or the
// entry's +0x50 link, notifies the owner, registers the handle and destroys
// the temporary.  Returns the registration result.
// Non-standard ABI: the object is ECX only (stored, never dereferenced here),
// the key on the stack, the index in [ebp+0xC].
// @lift 0076A420
// @this none
// @branches 5
// @indirect 1
// ---------------------------------------------------------------------------
s32 CHandleTableBind(void *object, void *key, s32 index)
{
    if (g_netGlobalA == nullptr)                          // 0x00EC2A34
        return -1;

    s32 slot = (index != -1) ? index : 0;
    if (!CHandleSlotCheck(slot, g_netGlobalA))           // ECX = slot, EBX = table
        return -1;

    HandleTableEntry *entry =
        (HandleTableEntry *)((u8 *)g_netGlobalA + 0x3C + (u32)slot * 0x54);

    CHandle tmp;
    tmp.vtable = (void *)kCHandleVtableBase;              // 0x009B3700
    tmp.target = nullptr;
    tmp.target_type = 0;
    tmp.magic = kCHandleMagic;                            // 0x00876500
    tmp.valid = 0;
    tmp.vtable = (void *)kCHandleVtableLive;              // 0x009B3708

    s32 link;
    if (entry->handle08 != nullptr) {                     // +0x08
        CHandleTarget *target = (CHandleTarget *)entry->handle08;
        CHandleTargetVtable *vtbl = (CHandleTargetVtable *)target->targetVtable;
        link = vtbl->isLive(target) ? -1 : (s32)(intptr_t)entry->slot50;
    } else {
        link = (s32)(intptr_t)entry->slot50;              // +0x50
    }

    CHandleNotifyOwner((CHandle *)object, (void *)(intptr_t)link, key, nullptr);
    void *result = CHandleSlotBind(g_netGlobalA, &tmp);
    CHandleDtor(&tmp);                                   // 0x00486450
    StackCookieCheck();                                 // 0x008C68A1
    return (s32)(intptr_t)result;
}
// ---------------------------------------------------------------------------
// 0x007839F0 - release one display/handle object.
//
// The object arrives on the stack (ret 4).  It logs the six debug strings of
// its first member, flags the scene state, releases the embedded CHandle at
// +0x13C (target refcount at [target+0x1C], type id gate), then unwinds the
// sub-objects at +0xEC/+0x20/+0x18/+0x10/+0x08 and the base.
// @lift 007839F0
// @this none
// @branches 9
// @indirect 0
// ---------------------------------------------------------------------------
void DisplayObjectRelease(void *object)
{
    u8 *self = (u8 *)object;
    if (g_globalEC3758 != nullptr) {                      // 0x00EC3758
        u8 *entry = *(u8 **)self;                         // [ebx]
        if (entry != nullptr) {
            void *text = *(void **)(entry + 0x08);        // +0x08
            if (text != nullptr) {
                static const u32 kDebugStrings[6] = {
                    0x009F7204, 0x009F721C, 0x009F7234,
                    0x009F7250, 0x009F726C, 0x009F7288};
                for (int i = 0; i < 6; ++i)
                    DebugStringMember(text, (const char *)kDebugStrings[i]);
                DebugFlush();                            // 0x00403270
                DebugStringFlush(*(void **)(entry + 0x08)); // 0x00886790
            }
        }
    }

    if (g_sceneManager != nullptr) {                      // 0x00EAEE6C
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        if (scene != nullptr)
            scene->flagEC4 = 1;                           // +0x0EC4
    }

    CHandle *handle = (CHandle *)(self + 0x13C);
    handle->vtable = (void *)kCHandleVtableBase;          // 0x009B3700 at +0x13C
    void *target = handle->target;                        // +0x140
    if (target != nullptr && g_soundEnabled &&           // 0x00EAF507
        handle->target_type == g_chandleTypeId) {        // +0x144, 0x00EAFA0C
        CHandleTarget *ref = (CHandleTarget *)target;
        if (ref->refCount != 0)                          // +0x1C
            --ref->refCount;
    }
    handle->target = nullptr;                            // +0x140
    handle->valid = 0;                                   // +0x14C

    Sub8494D0(self + 0xEC);                              // 0x008494D0
    Sub606C50(self + 0x20);                              // 0x00606C50
    Sub606C50(self + 0x18);
    Sub606C50(self + 0x10);
    Sub606C50(self + 0x08);
    Sub60D900(self);                                    // 0x0060D900
}
// ---------------------------------------------------------------------------
// 0x006FD7F0 - flush the pending card-event strings.
//
// this in EAX.  Its +0x0C member owns the service record; each of the five
// string/log pointers +0x18..+0x2C is flushed, then the HTTP request path
// pair at +0x1150/+0x1154 is reconciled (assign when they differ).
// @lift 006FD7F0
// @this edi
// @class CardEvent
// @branches 1
// @indirect 0
// ---------------------------------------------------------------------------
void CardEventFlush(void *event)
{
    CardEvent *self = (CardEvent *)event;
    CardEventData *data = self->field0C;                  // +0x0C

    Sub707380((s32)(intptr_t)data->field18);              // +0x18
    Sub707380((s32)(intptr_t)data->field1C);              // +0x1C
    Sub7053A0(data->field20);                             // +0x20
    Sub711A30();                                         // ESI = data->field24

    HttpRequestPath *http = data->field2C;                // +0x2C
    if (http->field1150 != http->field1154) {             // +0x1150/+0x1154
        u32 pending = http->field1154;
        Sub713230(pending, (u32)(intptr_t)self);          // 0x00713230
        u32 next = http->field1154;
        Sub7132A0(next, (u32)(intptr_t)self, (u32)(intptr_t)data);
        http->field1154 = next;
    }
}
// ---------------------------------------------------------------------------
// 0x005FFE30 - saturating counters.
//
// Increments the counter at +0x3A8 and the counter at +0x30, clamping each
// to 0x05F5E0FF.  this in ECX.
// @lift 005FFE30
// @this ecx
// @class CounterObject
// @branches 2
// @indirect 0
// ---------------------------------------------------------------------------
void ClampCounters(void *counterObject)
{
    CounterObject *self = (CounterObject *)counterObject;
    u32 value = self->counter3A8 + 1;                     // +0x3A8
    if ((s32)value > 0x05F5E0FF)
        value = 0x05F5E0FF;
    self->counter3A8 = value;

    u32 other = self->counter30 + 1;                      // +0x30
    self->counter30 = other;
    if ((s32)other > 0x05F5E0FF)
        self->counter30 = 0x05F5E0FF;
}
// ---------------------------------------------------------------------------
// 0x006F7C40 - push one render gate through five slots.
//
// Only when +0x68 == 1.  Five labels (0x009ECD5C + 8*i) are read through the
// member at +0x4C (+0x108, slot 0x5C) into a local array, then pushed back
// through slot 0x7C with the caller's index as the equality flag.
// Non-standard ABI: this in ESI, one stack argument (ret 4).
// @lift 006F7C40
// @this esi
// @class FadeObject
// @branches 8
// @indirect 6
// ---------------------------------------------------------------------------
void FadeObjectUpdate(FadeObject *self, u32 index)
{
    if (self->field68 != 1)                              // +0x68
        return;

    FadeMember *member = self->field4C;                   // +0x4C
    u32 values[5];
    for (int i = 0; i < 5; ++i) {
        void *slotOwner = *(void **)&member->field108;   // +0x108
        values[i] = slotOwner != nullptr
            ? ((u32(*)(void *, const char *)) * (void **)((u8 *)*(void **)slotOwner + 0x5C))(
                  slotOwner, (const char *)(0x009ECD5C + 8 * i))
            : 0xFFFFFFFF;
    }
    for (int i = 0; i < 5; ++i) {
        void *slotOwner = *(void **)&member->field108;   // +0x108
        if (slotOwner != nullptr)
            ((void (*)(void *, u32, u32)) * (void **)((u8 *)*(void **)slotOwner + 0x7C))(
                slotOwner, values[i], index == (u32)i);
    }
    StackCookieCheck();                                 // 0x008C68A1
}
// ---------------------------------------------------------------------------
// 0x00763950 - allocate and initialise the node at +0x34.
//
// Only when the scene state word is 4 or 0: allocate a 0x1E4-byte node
// (0x00830CA0), run its constructor (0x007E2A00) and store it at +0x34,
// clearing +0x40.  SEH scope 0x008F2F4B is present in the lift.  this in ECX.
// @lift 00763950
// @this esi
// @class CHandleStep
// @branches 3
// @indirect 0
// ---------------------------------------------------------------------------
void CHandleMember_00763950(CHandleStep *self)
{
    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14; // 0x00EAEE6C
    if (scene->state1098 == 4 || scene->state1098 == 0) { // +0x1098
        void *block = OperatorNew(0x1E4);                 // 0x00830CA0
        void *node = nullptr;
        if (block != nullptr)
            node = NodeInit(block);                      // 0x007E2A00
        self->counter34 = (u32)(uintptr_t)node;           // +0x34
        self->counter40 = 0;                             // +0x40
    }
}
// 0x007D58B0 - sets the mode at +0x10A0 to 3, flags +0xEC0, calls the slot at
// [0x00A6214C] (this in ECX), then resets the three state words.
// @lift 007D58B0
// @this esi   (esi = [[0x00EAEE6C]+0x14])
// @class EngineSub
// @branches 0
// @indirect 1
// @delegatedGlobals 0xEAEE6C
void EngineSub::SetMode3()
{
    field10A0 = 3;                                      // +0x10A0
    fieldEC0 = 1;                                       // +0xEC0
    g_vfnA6214C();                                      // [0x00A6214C], ECX = this
    field1098 = 1;                                      // +0x1098
    field1088 = 0;                                      // +0x1088
    field1090 = 0;                                      // +0x1090
}
// 0x007D5DB0 - same as 0x007D58B0 with mode 2 and the slot at [0x00A62148].
// @lift 007D5DB0
// @this esi   (esi = [[0x00EAEE6C]+0x14])
// @class EngineSub
// @branches 0
// @indirect 1
// @delegatedGlobals 0xEAEE6C
void EngineSub::SetMode2()
{
    field10A0 = 2;                                      // +0x10A0
    fieldEC0 = 1;                                       // +0xEC0
    g_vfnA62148();                                      // [0x00A62148], ECX = this
    field1098 = 1;                                      // +0x1098
    field1088 = 0;                                      // +0x1088
    field1090 = 0;                                      // +0x1090
}
// 0x00786F00 - clears +0x89 when set, otherwise raises +0x88 and zeroes the
// float at +0x84.
// @lift 00786F00
// @this eax
// @class EngineSub
// @branches 1
// @indirect 0
// @extra 0x84
void EngineSub::ResetMarker()
{
    if (field89 != 0) {                                 // +0x89
        field89 = 0;                                    // +0x89
        return;
    }
    field88 = 1;                                        // +0x88
    field84f = 0.0f;                                    // +0x84
}
// 0x0075E2F0 - if the slot state is 4 it records 9 at +0xC4 and clears +0x34;
// otherwise it re-checks the singleton state and calls 0x00790F40 when that
// state is 4 or 0.
// @lift 0075E2F0
// @this ecx
// @class EngineSub
// @branches 3
// @indirect 0
// @delegated 0x14
void EngineSub::CheckSlotState()
{
    u32 sub = fieldC0;                                  // +0xC0
    u32 state = *(u32 *)(sub + 0xC0);
    if (*(u32 *)(state + 0x8C) == 4) {
        fieldC4 = 9;                                    // +0xC4
        field34 = 0;                                    // +0x34
        return;
    }
    u32 engine = *(u32 *)((u8 *)g_engine + 0x14);        // [0x00EAEE6C]+0x14
    u32 value = *(u32 *)(engine + 0x1098);
    if (value == 4 || value == 0)
        Sub790F40();                                    // 0x00790F40
}
// 0x00763900 - advances the counter at +0x38 once it passed 0x3C, dispatching
// the singleton's mode through the table at 0x00A621D8 (function called with
// this = the singleton sub-object in ECX), then sets +0x40 = 7.
// @lift 00763900
// @this edi
// @class EngineSub
// @branches 2
// @indirect 1
void EngineSub::AdvanceCounter()
{
    if ((s32)field38 > 0x3C) {                           // +0x38
        u32 engine = *(u32 *)((u8 *)g_engine + 0x14);    // [0x00EAEE6C]+0x14
        s32 mode = *(s32 *)(engine + 0x10A0);
        if (mode != -1) {
            void (*fn)() = (void (*)())((void **)g_dispatchA621D8)[mode];
            fn();                                       // ECX = engine
            *(u32 *)(engine + 0x1098) = 3;
            *(u32 *)(engine + 0x1088) = 3;
        }
        field40 = 7;                                    // +0x40
    }
    ++field38;                                          // +0x38
}
// 0x0075A7E0 - the same state check as 0x0075E2F0 on the second slot pointer
// (+0x34 -> +0xC4): state 4 records 0xD at +0x3C; otherwise, when the
// singleton state is 4 or 0, it flags the state object and calls 0x00790F40.
// @lift 0075A7E0
// @this ecx
// @class EngineSub
// @branches 3
// @indirect 0
// @delegated 0x14
void EngineSub::CheckSubState()
{
    u32 state = fieldC4;                                // +0xC4
    if (*(u32 *)(state + 0x8C) == 4) {
        field3C = 0xD;                                  // +0x3C
        return;
    }
    u32 engine = *(u32 *)((u8 *)g_engine + 0x14);        // [0x00EAEE6C]+0x14
    u32 value = *(u32 *)(engine + 0x1098);
    if (value == 4 || value == 0) {
        *(u8 *)(state + 0x90) = 1;
        u32 sub = field34;                              // +0x34
        u32 again = *(u32 *)(sub + 0xC4);                // +0xC4 (reloaded)
        (void)again;                                    // ESI at the call below
        Sub790F40();                                    // 0x00790F40
    }
}
// 0x007FC410 - notification path: 0x007B65C0 is polled first; -1 parks the
// object at +0x470 = 0xA, otherwise 0x007FB330 is called, two flags are set
// and the +0x480/+0x481 pair is updated (a set +0x481 is cleared, else +0x480
// is raised and the float at +0x47C zeroed). this arrives in EAX.
// @lift 007FC410
// @this esi   (esi = eax at entry)
// @class EngineSub
// @branches 2
// @indirect 0
// @extra 0x47C
void EngineSub::NotifySubsystem()
{
    s32 result = Sub7B65C0();                            // 0x007B65C0
    if (result == -1) {
        field470 = 0xA;                                 // +0x470
        return;
    }
    Sub7FB330(1);                                       // 0x007FB330 (EAX = 2)
    fieldEC2 = 1;                                       // +0xEC2
    fieldEBD = 1;                                       // +0xEBD
    if (field481 != 0) {                                 // +0x481
        field481 = 0;                                   // +0x481
        return;
    }
    field480 = 1;                                       // +0x480
    field47Cf = 0.0f;                                    // +0x47C
}
// 0x005F9D10 - increments the frame counter at [[[0x00EC2A08]+0x190]+0x3C]
// +0x7AC and clamps it to 0x3E7. No this register: the objects are reached
// from the render global, so their offsets stay in comments.
// @lift 005F9D10
// @this none
// @branches 1
// @indirect 0
void BumpCounter()
{
    u32 base = *(u32 *)((u8 *)g_renderGlobal + 0x190);   // [0x00EC2A08]+0x190
    u32 object = *(u32 *)(base + 0x3C);                  // +0x3C
    u32 value = *(u32 *)(object + 0x7AC) + 1;            // +0x7AC (inc)
    if ((s32)value > 0x3E7)
        value = 0x3E7;
    *(u32 *)(object + 0x7AC) = value;
}
}
