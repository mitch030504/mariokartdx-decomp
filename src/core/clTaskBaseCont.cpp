// clTaskBaseCont.cpp - see include/mkdx/core/clTaskBaseCont.h.
//
// Continuation of the clTaskBase group (cont-task5-cltask, B09-core). Each
// function carries its @lift VA and the measured shape annotations; the
// reconstruction keeps the guest's exact compare signedness, field widths and
// uninitialised values.
#include "mkdx/core/clTaskBaseCont.h"
#include <new>
namespace mkdx {
// ---------------------------------------------------------------------------
// Shared helpers.
// ---------------------------------------------------------------------------
// Inserts a freshly allocated 0x1C-byte update record at kind/kinds into one
// of the update-queue lists: the list keeps (head, tail) at container +
// headOffset, the record links through +0x08 (previous) and +0x0C (next).
// Returns the new record, or null when the allocation failed. The guest skips
// the insertion entirely when the queue root is null (the record is still
// stored); the caller passes a null container in exactly that case.
static u32 *RegisterUpdateRecord(u32 *record, u32 *container, u32 headOffset,
                                 u32 kind, u32 aux, u32 owner, u32 handler,
                                 u32 tailValue)
{
    record[0] = kind;
    record[1] = aux;
    record[2] = 0;
    record[3] = 0;
    record[4] = owner;
    record[5] = handler;
    record[6] = tailValue;

    if (container == nullptr)
        return record;
    u32 *head = (u32 *)((u8 *)container + headOffset);
    u32 *tail = head + 1;
    if (*head == 0)
        *head = (u32)record;
    if (*tail != 0) {
        *(u32 *)(*tail + 0x0C) = (u32)record;
        record[2] = *tail;
    }
    *tail = (u32)record;
    return record;
}
// Byte swap used by the record decoder 0x008D4580 (big-endian words).
static u32 ByteSwap(u32 v)
{
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
}
static u16 ByteSwap16(u16 v)
{
    return (u16)((v >> 8) | (v << 8));
}
// Adds delta to a non-null pointer field (0x0085AB10).
static void RelocateField(u32 *field, u32 delta)
{
    if (*field != 0)
        *field += delta;
}
// Next node of the map-style inorder walk used by DeferredQueue::Purge
// (0x0084A090): the classic left-most / climb-while-right successor with the
// colour byte at +0x35 acting as the nil test.
static DeferredEntry *NextDeferredEntry(DeferredEntry *node)
{
    if (node->color35 != 0)
        return node;
    DeferredEntry *parent = (DeferredEntry *)node->parent08;
    if (parent->color35 != 0) {
        DeferredEntry *right = (DeferredEntry *)node->right04;
        if (right->color35 != 0)
            return right;
        for (;;) {
            if (node != (DeferredEntry *)right->parent08)
                return right;
            node = right;
            right = (DeferredEntry *)right->right04;
            if (right->color35 != 0)
                return right;
        }
    }
    DeferredEntry *left = (DeferredEntry *)parent->left00;
    node = parent;
    while (left->color35 == 0) {
        node = left;
        left = (DeferredEntry *)node->left00;
    }
    return node;
}
// One bit of the event-bitmap word array: the guest divides the event id by
// the divisor at +0xF0 and shifts 1 by the remainder (shl masks to 5 bits).
static bool EventBitSet(const u32 *bits, u32 event, u32 divisor)
{
    u32 index = event / divisor;
    u32 mask = 1u << ((event % divisor) & 0x1F);
    return (bits[index] & mask) != 0;
}
// Virtual call through the object's vtable; the object arrives in ecx.
static u8 CallSlotByte(void *object, u32 slot)
{
    void **vtable = *(void ***)object;
    return ((u8 (*)(void))vtable[slot / 4])();
}
// Same, with one stack argument (the guest pushes it before the call).
static u8 CallSlotByteArg(void *object, u32 slot, u32 arg)
{
    void **vtable = *(void ***)object;
    return ((u8 (*)(u32))vtable[slot / 4])(arg);
}
// ---------------------------------------------------------------------------
// 00604CF0 - every-31st-tick phase dispatcher.
//
// The tick counter at +0x120 is bumped and wraps after 0x1E; the dispatch only
// happens on the tick where it wraps to zero. The phase byte at +0x11C picks
// which 0x80-byte state block is cleared (+0x08 or +0x88), and the selector at
// +0x04 then picks one of five handlers for that phase (0..4).
// ---------------------------------------------------------------------------
// @lift 00604CF0
// @this edi
// @class clTaskBase
// @branches 20
// @indirect 0
void clTaskBase::DispatchPhaseHandler()
{
    if (++field120 > 0x1E)
        field120 = 0;
    if (field120 != 0)
        return;

    if (field11Cb == 0) {
        Memset((u8 *)this + 0x08, 0, 0x80);
        switch (field04) {
        case 0: Sub604DD0(this); break;
        case 1: Sub604E80(this); break;
        case 2: Sub604F30(this); break;
        case 3: Sub605010(this); break;
        case 4: Sub6050F0(this); break;
        }
    } else {
        Memset((u8 *)this + 0x88, 0, 0x80);
        switch (field04) {
        case 0: Sub604E20(this); break;
        case 1: Sub604ED0(this); break;
        case 2: Sub604F80(this); break;
        case 3: Sub605070(this); break;
        case 4: CheckLobbyState(); break;
        }
    }
}
// ---------------------------------------------------------------------------
// 007C5920 - copies a task node's state into this object.
//
// The destination arrives in esi (the guest returns it), the source in edi.
// A 16-byte prefix is copied bytewise, then the dword fields up to +0x88, the
// two embedded sub-objects at +0x90 and +0xF8 (through the memberwise copy
// 0x0068ED40) and the tail words +0x160..+0x184. Float slots are copied with
// their exact x87 load/store width.
// ---------------------------------------------------------------------------
// @lift 007C5920
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
void clTaskBase::CopyStateFrom(const clTaskBase &src)
{
    u8 *dst = (u8 *)this;
    const u8 *s = (const u8 *)&src;

    for (int i = 0; i < 0x10; ++i)
        dst[i] = s[i];

    field10 = src.field10;
    field14 = src.field14;
    field18 = src.field18;
    field1C = src.field1C;
    field20 = src.field20;
    field24 = src.field24;
    field28 = src.field28;
    field2C = src.field2C;
    field30 = src.field30;
    field34 = src.field34;
    field38 = src.field38;
    field3C = src.field3C;
    field40 = src.field40;
    field44 = src.field44;
    field48 = src.field48;
    field4C = src.field4C;
    field50 = src.field50;
    field54 = src.field54;
    field58 = src.field58;
    field5C = src.field5C;
    field60 = src.field60;
    field64 = src.field64;
    field68 = src.field68;
    field6C = src.field6C;
    *(float *)(dst + 0x70) = *(const float *)(s + 0x70);
    field74 = src.field74;
    field78 = src.field78;
    field7C = src.field7C;
    field80 = src.field80;
    field84 = src.field84;
    field88 = src.field88;
    *(float *)(dst + 0x8C) = *(const float *)(s + 0x8C);

    Sub68ED40((void *)(s + 0x90), dst + 0x90);
    Sub68ED40((void *)(s + 0xF8), dst + 0xF8);

    field160 = src.field160;
    field164 = src.field164;
    field168 = src.field168;
    *(float *)(dst + 0x16C) = *(const float *)(s + 0x16C);
    field170 = src.field170;
    field174 = src.field174;
    field178 = src.field178;
    *(float *)(dst + 0x17C) = *(const float *)(s + 0x17C);
    field180 = src.field180;
    field184 = src.field184;
}
// ---------------------------------------------------------------------------
// 006A6B10 - lazily creates the two effect sub-objects and runs their state
// handshake.
//
// Once +0xF40 says the objects exist, the handshake checks byte +0x91 of the
// +0xF3C object: when set, both flags clear and either the countdown
// (+0x964, dispatched with selector 7 through 0x00724FF0) resets the node to
// state 0x10, or the +0x884 sub-object is notified and the node drops to
// state 0x0D. The SEH frame of the lift is compiler scaffolding, not source.
// ---------------------------------------------------------------------------
// @lift 006A6B10
// @this edi
// @class clTaskBase
// @branches 8
// @indirect 0
void clTaskBase::EnsureEffectObjects()
{
    if (fieldF40b == 0) {
        if (fieldF18 == 0) {
            void *mem = OperatorNew(0x90);
            fieldF18 = mem ? Sub6BF620(mem) : 0;
        }
        if (fieldF3C == 0) {
            void *mem = OperatorNew(0x1AC);
            fieldF3C = mem ? (u32)Sub6C2030(mem) : 0;
        }
        *(u8 *)(fieldF3C + 0x90) = 1;
        *(u32 *)(fieldF3C + 0xBC) = fieldF18;
        fieldF40b = 1;
        fieldF2Eb = 1;
    }

    if (fieldF40b != 0 && *(u8 *)(fieldF3C + 0x91) != 0) {
        fieldF40b = 0;
        fieldF2Eb = 0;
        s32 result = Sub6A32B0((void *)field97C);
        if (result != 0) {
            u32 count = field964;
            Sub724FF0(7, (u32)(result - 1), count);
            *(float *)((u8 *)this + 0x984) = 0.0f;
            field7C = 0x10;
            field988b = 1;
            return;
        }
        field7C = 0x0D;
        field975b = 1;
        Sub6BCA30((u8 *)this + 0x884);
    }
}
// ---------------------------------------------------------------------------
// 00611BA0 - allocates and registers the three update records.
//
// Each record is a 0x1C-byte entry {kind, 0, prev, next, owner, handler, tail}
// linked into one of three lists of the update-queue root ([0x00EAF4B4]+4):
// +0x200 (kind 4), +0x480 (kind 9) and +0x680 (kind 0x0D). The record
// pointers are stored at +0x54/+0x58/+0x5C and +0x38 is set to 1.
// ---------------------------------------------------------------------------
// @lift 00611BA0
// @this esi
// @class clTaskBase
// @branches 12
// @indirect 0
void clTaskBase::RegisterUpdateRecords()
{
    u32 *root = (u32 *)g_updateQueueRoot;
    u32 *container = root ? (u32 *)*(u32 *)((u8 *)root + 0x04) : nullptr;

    u32 *record = (u32 *)OperatorNew(0x1C);
    field54 = record ? (u32)RegisterUpdateRecord(record, container, 0x200, 0x04, 0, (u32)this, 0x006120A0, 1) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field58 = record ? (u32)RegisterUpdateRecord(record, container, 0x480, 0x09, 0, (u32)this, 0x006120C0, 1) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field5C = record ? (u32)RegisterUpdateRecord(record, container, 0x680, 0x0D, 0, (u32)this, 0x006120E0, 1) : 0;
    field38 = 1;
}
// ---------------------------------------------------------------------------
// 007444D0 - constructor of the task-pool owner.
//
// Initialises four resource blocks at the front, constructs five arrays of
// 0x40 elements (0x1C bytes each, element ctor 0x00405720 with argument
// 0x00404710) at +0x70/+0x770/+0xF70/+0x1670/+0x1D70, initialises five more
// blocks from +0x2470 and allocates the single-node list at +0x2524. The
// object pointer arrives on the stack ([ebp+8]) and is returned in eax.
// ---------------------------------------------------------------------------
// @lift 007444D0
// @this esi
// @class TaskPoolOwner
// @branches 1
// @indirect 0
// @extra 0x00
void TaskPoolOwner::InitPool()
{
    block0Capacity = 0xF;
    block0Size = 0;
    block0Data = 0;

    block1Capacity = 0xF;
    block1Size = 0;
    block1Data = 0;

    block2Capacity = 0xF;
    block2Size = 0;
    block2Data = 0;

    block3Capacity = 0xF;
    block3Size = 0;
    block3Data = 0;

    u8 *p = (u8 *)this;
    ArrayConstruct(p + 0x70, 0x1C, 0x40, (void (*)(void *))0x00405720, (void *)0x00404710);
    ArrayConstruct(p + 0x770, 0x1C, 0x40, (void (*)(void *))0x00405720, (void *)0x00404710);
    ArrayConstruct(p + 0xF70, 0x1C, 0x40, (void (*)(void *))0x00405720, (void *)0x00404710);
    ArrayConstruct(p + 0x1670, 0x1C, 0x40, (void (*)(void *))0x00405720, (void *)0x00404710);
    ArrayConstruct(p + 0x1D70, 0x1C, 0x40, (void (*)(void *))0x00405720, (void *)0x00404710);

    tail0Capacity = 0xF;
    tail0Size = 0;
    tail0Data = 0;
    tail1Capacity = 0xF;
    tail1Size = 0;
    tail1Data = 0;
    tail2Capacity = 0xF;
    tail2Size = 0;
    tail2Data = 0;
    tail3Capacity = 0xF;
    tail3Size = 0;
    tail3Data = 0;
    tail4Capacity = 0xF;
    tail4Size = 0;
    tail4Data = 0;
    tail5Capacity = 0xF;
    tail5Size = 0;
    tail5Data = 0;

    Sub60DA30(this);

    u32 *node = (u32 *)OperatorNew(4);
    if (node != nullptr) {
        node[0] = (u32)this;
        listNode = (u32)node;
    } else {
        listNode = 0;
    }
}
// ---------------------------------------------------------------------------
// 007B7850 - boot-state flag update.
//
// Runs the boot manager's per-frame handshake: while the boot singleton's
// +0x14 gate is clear it polls the platform check and arms the node through
// 0x007B8240; once the gate is set it dispatches on the command id at +0x10
// (0, -0xC8/-0xC9, other) programming +0x130/+0x178 and the +0x17D/+0x17E
// handshake bytes. The tail re-runs the boot-state update unless a pending
// device object is in state 1. The SEH frame of the lift is scaffolding.
// ---------------------------------------------------------------------------
// @lift 007B7850
// @this ebx
// @class clTaskBase
// @branches 16
// @indirect 0
void clTaskBase::UpdateBootFlags()
{
    BootStateNode *boot = (BootStateNode *)g_bootSingleton;

    if (boot->gate14b == 0) {
        if (Sub6CAF80((void *)g_bootManagerA) != 0) {
            Sub7B8240(this);
        } else {
            u32 sub = *(u32 *)(g_bootManagerB + 0x14);
            bool run;
            if (sub == 0)
                run = field17Eb != 0;
            else if ((s32)Sub7FB820((void *)sub) <= 0)
                run = true;
            else
                run = field17Eb != 0;
            if (run)
                Sub7B8240(this);
        }
    } else {
        u32 id = boot->command10;
        if (id == 0) {
            LogEnabled((void *)0x009FC57C, 3);
            field130 = 0x16;
            field178 = 0;
            if (field17Db != 0) {
                u32 object = *(u32 *)(*(u32 *)(g_deviceContext + 0x190) + 0x3C);
                u32 *counter = (u32 *)(object + 0x3B8);
                if (++*counter > 0x5F5E0FF)
                    *counter = 0x5F5E0FF;
                field17Db = 0;
            }
        } else if (id == 0xFFFFFF38 || id == 0xFFFFFF37) {
            if ((s32)boot->indexFC < 2)
                boot->stateF0 = 0x0A;
            field130 = 0x16;
            field178 = 0;
            if (field17Db != 0) {
                clTaskBase *object = (clTaskBase *)(*(u32 *)(g_deviceContext + 0x190) + 0x38);
                object->BumpWorkCounter();
                field17Db = 0;
            }
        } else {
            Sub773940((u8 *)this + 0x38, 8);
            Memset((u8 *)boot + 0x20, 0, 0xD0);
            if ((s32)boot->indexFC < 2)
                boot->stateF0 = 0x0A;
            field130 = 9;
            u32 object = *(u32 *)(g_bootManagerB + 0x14);
            if (object != 0) {
                *(u8 *)(object + 0xEC2) = 1;
                *(u16 *)(object + 0x480) = 1;
            }
            field178 = 0;
        }
    }

    u32 pending = g_devicePending;
    if (pending == 0 || *(u32 *)(pending + 0xDBC) != 1)
        UpdateBootState();
}
// ---------------------------------------------------------------------------
// 0078BA10 - constructor of the task node with vtable 0x009F9814.
//
// Installs the clTaskBase base (vtable 0x00A101D0, kind 3) and links the node
// into the task-manager list at +0x24/+0x28, then installs the derived
// vtable and initialises the state fields, the +0x3C sub-object (0x00402A20,
// then the UI asset loader with vtable 0x009F6368) and the 0x1C-byte update
// record (kind 0x23, handler 0x0078C630) appended to the update queue's
// +0x1180 list.
// ---------------------------------------------------------------------------
// @lift 0078BA10
// @this esi
// @class clTaskBase
// @branches 6
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9F9814()
{
    vtable = (void *)0x00A101D0;
    field04 = 3;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0x24 / 4] == 0)
        root[0x24 / 4] = (u32)this;
    u32 prev = root[0x28 / 4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[0x28 / 4] = (u32)this;

    vtable = (void *)0x009F9814;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;

    u32 sub = (u32)this + 0x3C;
    Sub402A20((void *)sub);
    fieldC4 = 2;
    *(float *)((u8 *)this + 0xDC) = 0.0f;
    fieldB4 = 0;
    fieldB8 = 0;
    fieldBC = 0;
    fieldC0 = 3;
    fieldC8 = 0xFFFFFFFF;
    fieldCC = 1;
    fieldD0 = 1;
    fieldD4 = 0;
    fieldD8 = 0;
    fieldE0 = 0;
    fieldE4 = 0;
    *(u16 *)&fieldE8 = 0;
    UiAssetLoader((void *)0x009F6368, (void *)sub);

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field38 = record ? (u32)RegisterUpdateRecord(record, container, 0x1180, 0x23, 0, (u32)this, 0x0078C630, 0) : 0;
}
// ---------------------------------------------------------------------------
// 0084A090 - purges the deferred-release queue.
//
// Releases the pair word at +0x18 through [0x9431C0] on entry and
// [0x943180] on exit, then walks the map from [this+4]'s first element while
// the count at +0x10 is non-zero. An element whose counter (+0x2C) is not
// positive asks its payload object (+0x28) whether it can go (vtable slot
// +8); if not, the counter is decremented and, below -2, the payload's slot
// +4 and slot 0 (with argument 1) run and the element is erased. Otherwise
// the walk advances to the inorder successor.
// ---------------------------------------------------------------------------
// @lift 0084A090
// @this edi
// @class DeferredQueue
// @branches 15
// @indirect 5
// @extra 0x14, 0x18
void DeferredQueue::Purge()
{
    if ((s32)count10 <= 0)
        return;

    ((void (*)(u32, s32))g_releaseTwo)(field18, -1);

    DeferredEntry *header = (DeferredEntry *)header04;
    DeferredEntry *entry = (DeferredEntry *)header->left00;
    DeferredEntry *iterator = entry;

    while (count10 != 0 && entry != header) {
        if (entry->count2C <= 0) {
            void **vt = *(void ***)entry->object28;
            u8 canGo = ((u8 (*)(void))vt[2])();
            if (canGo == 0 && --entry->count2C < -2) {
                ((void (*)(void))vt[1])();
                if (entry->object28 != 0) {
                    void **vt2 = *(void ***)entry->object28;
                    ((void (*)(u32))vt2[0])(1);
                }
                Sub84AC30(&iterator);
                u32 removed;
                Sub84A760(this, &removed, entry);
                --count10;
                entry = iterator;
                continue;
            }
        }
        entry = NextDeferredEntry(entry);
        iterator = entry;
    }

    ((void (*)(u32))g_releaseOne)(field18);
}
// ---------------------------------------------------------------------------
// 0069E7D0 - initialises the large task record.
//
// Eight vector-like triples at the front and four more from +0x428 get
// {data 0, size 0, capacity 0xF}; the blocks from +0x568 and the tail counters
// are cleared, the two sub-objects at +0x2714/+0x2728 are constructed, and the
// state words from +0x26EC are programmed (handle -1, word 1, limits 8/3/2).
// The record pointer arrives on the stack ([ebp+8]) and is returned in eax.
// ---------------------------------------------------------------------------
// @lift 0069E7D0
// @this edi
// @class TaskRecordOwner
// @branches 0
// @indirect 0
// @extra 0x00
void TaskRecordOwner::InitRecord()
{
    field10 = 0;
    field14 = 0xF;
    field00 = 0;

    field30 = 0xF;
    field2C = 0;
    field1C = 0;

    field4C = 0xF;
    field48 = 0;
    field38 = 0;

    field68 = 0xF;
    field64 = 0;
    field54 = 0;

    field84 = 0xF;
    field80 = 0;
    field70 = 0;

    Sub46ED10((u8 *)this + 0x110);

    field42C = 0xF;
    field428 = 0;
    field418 = 0;

    field448 = 0xF;
    field444 = 0;
    field434 = 0;

    field4D4 = 0xF;
    field4D0 = 0;
    field4C0 = 0;

    field4F0 = 0xF;
    field4EC = 0;
    field4DC = 0;

    field568 = 0;
    field56C = 0;
    field570 = 0;
    field578 = 0;
    field57C = 0;
    field580 = 0;
    field588 = 0;
    field58C = 0;
    field590 = 0;
    field598 = 0;
    field59C = 0;
    field5A0 = 0;
    field5A4 = 0;

    *(u16 *)&field1F58 = 0;
    *(u8 *)&field1FD2 = 0;
    field2270 = 0;
    field2274 = 0;
    field22C8 = 0;
    field26EC = 0xFFFFFFFF;
    field26F0 = 0;
    field26F4 = 0;
    field26F8 = 0;
    field26FC = 0;
    *(u16 *)&field2700 = 1;
    *(u8 *)&field2702 = 0;
    field2704 = 0;
    field2708 = 0;
    field270C = 0;

    u32 *subA = (u32 *)((u8 *)this + 0x2714);
    subA[0] = 0;
    subA[1] = 0;
    subA[2] = 0;
    Sub6A0480(subA);

    field2724 = 0xFFFFFFFF;
    u32 *subB = (u32 *)((u8 *)this + 0x2728);
    subB[0] = 0;
    subB[1] = 0;
    subB[2] = 0;
    Sub6A0540(subB);

    field2738 = 0xFFFFFFFF;
    field273C = 0;
    field2740 = 0;
    field2744 = 0;
    field276C = 0xFFFFFFFF;
    field274C = 8;
    field2754 = 0;
    field2758 = 0;
    field275C = 3;
    field2760 = 0;
    field2764 = 0;
    field2768 = 0;
    field2770 = 2;
    *(u8 *)&field2774 = 0;
    field2778 = 0;
    field277C = 0;
    field2780 = 0;
    field2788 = 0xFFFFFFFF;
    field2784 = 0xFFFFFFFF;

    Sub69EB90(this);
}
// ---------------------------------------------------------------------------
// 0060DB60 - constructor of the task node with vtable 0x009BAFEC.
//
// Installs the clTaskBase base (vtable 0x00A101D0, kind 0x0D) and links into
// the task-manager list at +0x9C/+0xA0, installs the derived vtable, builds
// the embedded task pool at +0x2C, allocates and constructs the 0x10428-byte
// buffer at +0x25A4 and initialises the sub-objects at +0x25A8, +0xC76E8,
// +0xC782C and +0xC7874 plus their state words.
// ---------------------------------------------------------------------------
// @lift 0060DB60
// @this edi
// @class clTaskBase
// @branches 3
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9BAFEC()
{
    vtable = (void *)0x00A101D0;
    field04 = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0x9C / 4] == 0)
        root[0x9C / 4] = (u32)this;
    u32 prev = root[0xA0 / 4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[0xA0 / 4] = (u32)this;

    vtable = (void *)0x009BAFEC;
    field1C = 0;
    field20 = 0;
    field24 = 0;
    field28w = 0;

    ((TaskPoolOwner *)((u8 *)this + 0x2C))->InitPool();

    field2554 = 0;
    field2558 = 0;
    field255C = 0;
    field2560 = 0;
    field2564 = 0;
    field2568 = 0;
    field256C = 0;
    field2570 = 0;
    field2574 = 0;
    field25A0 = 0;

    void *buffer = OperatorNew(0x10428);
    if (buffer != nullptr)
        buffer = (void *)new (buffer) BigBuffer();
    field25A4 = (u32)buffer;
    Sub744DE0(buffer);
    Sub76B9A0((u8 *)this + 0x25A8);
    TextureChildInit((u8 *)this + 0xC76E8);
    Sub68DD50((u8 *)this + 0xC782C);
    new ((u8 *)this + 0xC7874) NamedBlock();

    fieldC7844 = 0;
    fieldC7848 = 0;
    fieldC784C = 0;
    fieldC7850 = 0;
    fieldC7854 = 0;
    fieldC7858 = 0;
    fieldC785C = 0;
    fieldC7860 = 0;
    fieldC7864 = 0;
    fieldC7868 = 0;
    *(u16 *)&fieldC78EC = 0;
    *(u8 *)&fieldC78EE = 0;

    field2578 = 0;
    field257C = 0;
    field2580 = 0;
    field2584 = 0;
    field2588 = 0;
    field258C = 0;
    field2590 = 0;
    field2594 = 0;
    field2598 = 0;
    field259C = 0;
}
// ---------------------------------------------------------------------------
// 00671C30 - per-frame entry gate that starts the selected level.
//
// Arms a byte of the 0x58-byte entry table (when the entry index is <= 5),
// then only proceeds when the +0xC40 holder is idle (-1 at +0xC4), three
// event bits (9, 2, 0xB of the bitmap at +0xEC, indexed with the +0xF0
// divisor) are clear and the +0xD0 sub-object's +0x10 word has bit 1 clear.
// A vtable chain on this node and on the +0x50 object then decides, and the
// tail re-checks two event bits before SelectLevel + the 0xE8 task request.
// ---------------------------------------------------------------------------
// @lift 00671C30
// @this esi
// @class clTaskBase
// @branches 16
// @indirect 4
void clTaskBase::TryStartSelectedLevel(u32 id)
{
    u32 *entryTable = (u32 *)g_raceEntryTable;
    if (*entryTable != 0) {
        u32 index = field320;
        if (index <= 5)
            *(u8 *)(*entryTable + index * 0x58 + 0x231) = 1;
    }

    u32 holder = fieldC40;
    if (*(u32 *)(holder + 0xC4) != 0xFFFFFFFF)
        return;

    u32 *eventBits = (u32 *)fieldEC;
    if (EventBitSet(eventBits, 9, fieldF0) ||
        EventBitSet(eventBits, 2, fieldF0) ||
        EventBitSet(eventBits, 0xB, fieldF0))
        return;

    u32 sub = *(u32 *)(fieldD0 + 0x04);
    if (((*(u32 *)(sub + 0x10) >> 1) & 1) != 0)
        return;

    if (CallSlotByte(this, 0x74) == 0)
        return;

    void *candidate = Sub672730(this);
    if (candidate != 0) {
        u32 arg = *(u32 *)((u8 *)candidate + 0x50);
        if (CallSlotByteArg((void *)g_eventOwner, 0x30, arg) != 0) {
            if (CallSlotByte(candidate, 0x70) == 0) {
                if (CallSlotByte(candidate, 0x58) != 0)
                    return;
            }
        }
    }

    if (EventBitSet(eventBits, 2, fieldF0) ||
        EventBitSet(eventBits, 0xB, fieldF0))
        return;
    ((clTaskBase *)fieldC40)->SelectLevel(id);
    Sub668D00(this, 0xE8);
}
// ---------------------------------------------------------------------------
// 00882080 - returns one scaled component of the float vector at +0x34.
//
// index selects the component (0..6, -1 aliases 0); anything else reads
// component 1. Every case computes component * the scale at +0x38. The guest
// dispatches through the 8-entry table at 0x882140 and leaves the result on
// the x87 stack; the object arrives in eax and the index in ecx.
// ---------------------------------------------------------------------------
// @lift 00882080
// @this eax
// @class clTaskBase
// @branches 9
// @indirect 0
float clTaskBase::GetScaledComponent(u32 index)
{
    const float *components = (const float *)field34;
    float scale = *(float *)((u8 *)this + 0x38);

    switch (index) {
    case 0xFFFFFFFF:
    case 0: return components[0] * scale;
    case 1: return components[1] * scale;
    case 2: return components[2] * scale;
    case 3: return components[3] * scale;
    case 4: return components[4] * scale;
    case 5: return components[5] * scale;
    case 6: return components[6] * scale;
    default: return components[1] * scale;
    }
}
// ---------------------------------------------------------------------------
// 00672280 - start-condition gate for the race task.
//
// Returns false while the +0xC40 holder is busy (-1 at +0xC4), while one of
// its three floats (+0xB0, +0xBC signed, +0xB4) is not positive, or while the
// 0x672750 check fails. A vtable chain on +0xC44 and the QuerySlot result
// then decide whether the +0xD0 sub-object's state block runs the 0x76A1C0
// request; the +0xC44 object's slot 0x80 result is finally committed to it.
// ---------------------------------------------------------------------------
// @lift 00672280
// @this esi
// @class clTaskBase
// @branches 17
// @indirect 4
bool clTaskBase::CheckStartCondition()
{
    clTaskBase *holder = (clTaskBase *)fieldC40;
    if (*(u32 *)((u8 *)holder + 0xC4) == 0xFFFFFFFF)
        return false;
    if (*(float *)((u8 *)holder + 0xB0) <= 0.0f)
        return false;
    if (*(s32 *)((u8 *)holder + 0xBC) <= 0)
        return false;
    if (*(float *)((u8 *)holder + 0xB4) <= 0.0f)
        return false;
    if (!Sub672750())
        return false;

    bool runBlock;
    if (fieldC40 != 0 && *(u32 *)(fieldC40 + 0xA8) != 0xFFFFFFFF &&
        fieldC44 != 0 && ((u32 (*)(void))(*(void ***)fieldC44)[0x80 / 4])() == 2) {
        runBlock = true;
    } else if (QuerySlot() == 1) {
        runBlock = true;
    } else {
        runBlock = (QuerySlot() == 4);
    }

    if (runBlock) {
        u32 object = *(u32 *)(fieldD0 + 0x04);
        u32 value = object ? *(u32 *)(object + 0x08) : 0;
        if (*(u32 *)(value + 0x12C) == 1)
            value = *(u32 *)(value + 0x128);
        else
            value = *(u32 *)(value + 0x124);
        if (value != 0x2B)
            Sub76A1C0(field38C, 9, (u8 *)this + 0xB08);
    }

    clTaskBase *c44 = (clTaskBase *)fieldC44;
    if (*(u32 *)((u8 *)c44 + 0x44) == 0x0B)
        ((void (*)(u32, u32))(*(void ***)c44)[0x88 / 4])(1, 0);

    clTaskBase *c44b = (clTaskBase *)fieldC44;
    ((u32 (*)(void))(*(void ***)c44b)[0x80 / 4])();

    u32 sub = *(u32 *)(fieldD0 + 0x04);
    if (sub != 0) {
        sub = *(u32 *)(sub + 0x08);
        if (Sub67B590((void *)sub, (u8 *)this + 0xB3C)) {
            clTaskBase *c44c = (clTaskBase *)fieldC44;
            *(u32 *)((u8 *)c44c + 0x5C) = ((u32 (*)(void))(*(void ***)c44c)[0x80 / 4])();
            *(float *)((u8 *)this + 0x830) = 0.0f;
        }
    }
    return true;
}
// ---------------------------------------------------------------------------
// 007B6660 - constructor of the task node with vtable 0x009FC60C.
//
// Installs the clTaskBase base (vtable 0x00A101D0, kind 0) and links into the
// task-manager list at +0x00/+0x04, installs the derived vtable, builds the
// +0x38 sub-object, initialises the +0x98 sub-object (vtables 0x009DAB14 then
// 0x009FB488, UI asset loader) and the state words +0x128..+0x170, appends the
// kind-0x22 update record (aux 6, handler 0x007B69F0) and primes the boot
// singleton before 0x007B6A10.
// ---------------------------------------------------------------------------
// @lift 007B6660
// @this esi
// @class clTaskBase
// @branches 7
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9FC60C()
{
    vtable = (void *)0x00A101D0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0] == 0)
        root[0] = (u32)this;
    u32 prev = root[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[1] = (u32)this;

    vtable = (void *)0x009FC60C;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;

    ((clTaskBase *)((u8 *)this + 0x38))->InitSlotObject((u8 *)this + 0x38);

    Sub9FC60C *sub = (Sub9FC60C *)((u8 *)this + 0x98);
    sub->field04f = 0.0f;
    sub->vtable = 0x009DAB14;
    sub->field08b = 0;
    Sub402A20((u8 *)sub + 0x0C);
    sub->sub84 = 0;
    sub->sub88 = 0;
    sub->vtable = 0x009FB488;
    sub->sub8Cb = 0;
    UiAssetLoader((void *)0x009FB480, (u8 *)sub + 0x0C);

    field128 = 0;
    field12Cb = 0;
    field170 = 0x0F;
    field16C = 0;
    field15C = 0;

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field128 = record ? (u32)RegisterUpdateRecord(record, container, 0x1130, 0x22, 6, (u32)this, 0x007B69F0, 0) : 0;

    u32 boot = g_bootSingleton;
    if ((s32)*(u32 *)(boot + 0xFC) < 2)
        *(u32 *)(boot + 0xF0) = 0x0A;
    field17Eb = 0;
    Sub7B6A10(this);
}
// ---------------------------------------------------------------------------
// 008D4580 - validates and decodes a source record.
//
// The 32-bit word at +0x04 is read big-endian (byte swap) and its check value
// is derived with the 0x24924925 magic sequence - the same division-by-14
// decoded in 0x008D4720: expected = value + 2*(value/14) + 2, minus 2 when the
// remainder is zero. The big-endian word at +0x08 must equal it, otherwise
// the function returns 0x80000009. On success it fills the pair (value, 1,
// decoded +0x08, 0, 0), the two size words (0x60) and the output record
// (source pointer, aux, four byte-swapped 16-bit words from +0x1C and zeroed
// tail fields).
// ---------------------------------------------------------------------------
// @lift 008D4580
// @this edi
// @class SourceRecord
// @branches 3
// @indirect 0
// @extra 0x1C
s32 ParseRecord(void *out, const SourceRecord *src, u32 aux, u32 unused1,
                u32 unused2, u32 *outPair, u32 *outSizeA, u32 *outSizeB)
{
    (void)unused1;
    (void)unused2;

    // The guest ORs the low byte of each dword back in after the swap; the
    // byte is already part of the swapped value, so the OR is a no-op.
    u32 value = ByteSwap(src->s04) | src->s03;
    u32 quotient = value / 14;
    u32 expected = value + 2 * quotient + 2;
    if (value - 14 * quotient == 0)
        expected -= 2;
    u32 check = ByteSwap(src->s08) | src->s07;
    if (check != expected)
        return 0x80000009;

    u32 check2 = ByteSwap(src->s08) | src->s0B;
    outPair[0] = value;
    outPair[1] = 1;
    outPair[2] = check2;
    outPair[3] = 0;
    outPair[4] = 0;

    *outSizeA = 0x60;

    u32 *record = (u32 *)out;
    *outSizeB = 0x60;
    record[0x10 / 4] = value;
    record[0] = (u32)src;
    record[0x14 / 4] = 0;
    record[0x18 / 4] = 0;
    record[0x0C / 4] = 0;
    record[0x08 / 4] = 0;
    record[0x04 / 4] = aux;
    u32 *words = record + 0x20 / 4;
    for (int i = 0; i < 4; ++i)
        words[i] = ByteSwap16(src->words1C[i]);
    record[0x3C / 4] = 0;
    for (int i = 0x40 / 4; i <= 0x58 / 4; ++i)
        record[i] = 0;
    record[0x5C / 4] = 0;
    return 0;
}
// ---------------------------------------------------------------------------
// 0085AB10 - relocates the pointer fields of a task node by delta.
//
// Both pointer arrays (+0x38 and +0x3C) are shifted by delta and each non-null
// entry is visited while the array's next slot is non-zero: the first array's
// entries have their non-null fields +0x20..+0x3C and +0x48 shifted too; the
// second array's entries are shifted and then relocated recursively (the
// incoming ecx is carried along as tag). ret 8 - two stack arguments.
// ---------------------------------------------------------------------------
// @lift 0085AB10
// @this esi
// @class clTaskBase
// @branches 17
// @indirect 0
void clTaskBase::RelocatePointers(u32 delta, u32 tag)
{
    if (field38 != 0) {
        field38 += delta;
        u32 *array = (u32 *)field38;
        if (array[0] != 0) {
            for (u32 i = 0; array[i] != 0; ++i) {
                u32 entry = array[i];
                entry = entry ? entry + delta : 0;
                array[i] = entry;
                if (entry == 0)
                    continue;
                u32 *fields = (u32 *)entry;
                RelocateField(&fields[0x20 / 4], delta);
                RelocateField(&fields[0x24 / 4], delta);
                RelocateField(&fields[0x28 / 4], delta);
                RelocateField(&fields[0x2C / 4], delta);
                RelocateField(&fields[0x30 / 4], delta);
                RelocateField(&fields[0x34 / 4], delta);
                RelocateField(&fields[0x38 / 4], delta);
                RelocateField(&fields[0x3C / 4], delta);
                RelocateField(&fields[0x48 / 4], delta);
            }
        }
    }

    if (field3C != 0) {
        field3C += delta;
        u32 *array = (u32 *)field3C;
        if (array[0] != 0) {
            for (u32 i = 0; array[i] != 0; ++i) {
                u32 entry = array[i] ? array[i] + delta : 0;
                array[i] = entry;
                ((clTaskBase *)entry)->RelocatePointers(delta, tag);
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 007D1490 - constructor of the task node with vtable 0x00A04C34.
//
// Base clTaskBase install (vtable 0x00A101D0, kind 0) and task-manager list
// link at +0x00/+0x04, derived vtable, then the float state (zeros, ones,
// the 0xD8 byte argument) and the two update records: kind 9 (handler
// 0x007D1EF0) on the +0x480 list stored at +0x3C, kind 4 (handler 0x007D1FB0)
// on the +0x200 list stored at +0x38.
// ---------------------------------------------------------------------------
// @lift 007D1490
// @this esi
// @class clTaskBase
// @branches 10
// @indirect 0
// @extra 0x00
void clTaskBase::Init_A04C34(u8 flags)
{
    vtable = (void *)0x00A101D0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0] == 0)
        root[0] = (u32)this;
    u32 prev = root[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[1] = (u32)this;

    vtable = (void *)0x00A04C34;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;

    u8 *p = (u8 *)this;
    *(float *)(p + 0x48) = 0.0f;
    *(float *)(p + 0x44) = 0.0f;
    *(float *)(p + 0x40) = 0.0f;
    *(float *)(p + 0x54) = 0.0f;
    *(float *)(p + 0x50) = 0.0f;
    *(float *)(p + 0x4C) = 0.0f;
    *(float *)(p + 0x90) = 0.0f;
    *(float *)(p + 0x8C) = 0.0f;
    *(float *)(p + 0x88) = 0.0f;
    *(float *)(p + 0x84) = 0.0f;
    *(float *)(p + 0x7C) = 0.0f;
    *(float *)(p + 0x78) = 0.0f;
    *(float *)(p + 0x74) = 0.0f;
    *(float *)(p + 0x70) = 0.0f;
    *(float *)(p + 0x68) = 0.0f;
    *(float *)(p + 0x64) = 0.0f;
    *(float *)(p + 0x60) = 0.0f;
    *(float *)(p + 0x5C) = 0.0f;
    *(float *)(p + 0x94) = 1.0f;
    *(float *)(p + 0x80) = 1.0f;
    *(float *)(p + 0x6C) = 1.0f;
    *(float *)(p + 0x58) = 1.0f;
    *(float *)(p + 0xD4) = 1.0f;
    *(float *)(p + 0xC0) = 1.0f;
    *(float *)(p + 0xAC) = 1.0f;
    *(float *)(p + 0x98) = 1.0f;
    *(float *)(p + 0xD0) = 0.0f;
    *(float *)(p + 0xCC) = 0.0f;
    *(float *)(p + 0xC8) = 0.0f;
    *(float *)(p + 0xC4) = 0.0f;
    *(float *)(p + 0xBC) = 0.0f;
    *(float *)(p + 0xB8) = 0.0f;
    *(float *)(p + 0xB4) = 0.0f;
    *(float *)(p + 0xB0) = 0.0f;
    *(float *)(p + 0xA8) = 0.0f;
    *(float *)(p + 0xA4) = 0.0f;
    *(float *)(p + 0xA0) = 0.0f;
    *(float *)(p + 0x9C) = 0.0f;
    *(u8 *)&fieldD8 = flags;
    fieldD9w = 0;
    fieldDC = 0;
    *(float *)(p + 0xE8) = 0.0f;
    *(float *)(p + 0xE4) = 0.0f;
    *(float *)(p + 0xE0) = 0.0f;
    *(float *)(p + 0xF4) = 0.0f;
    *(float *)(p + 0xF0) = 0.0f;
    *(float *)(p + 0xEC) = 0.0f;
    *(u8 *)&fieldF8 = 0;
    *(u8 *)&field100 = 0;
    *(float *)(p + 0xFC) = 1.0f;

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field3C = record ? (u32)RegisterUpdateRecord(record, container, 0x480, 0x09, 0, (u32)this, 0x007D1EF0, 0) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field38 = record ? (u32)RegisterUpdateRecord(record, container, 0x200, 0x04, 0, (u32)this, 0x007D1FB0, 0) : 0;
}
// ---------------------------------------------------------------------------
// 006ED960 - advances the motion state of the effect node.
//
// Builds the lookup at +0x22C/+0x238, derives the ratio +0x218/+0x21C and
// stores the three-word result at +0x1F8..+0x200, copies a 16-dword transform
// block, reads the +0x1F0 float of the +0x70 object's +0xCC chain, writes the
// scaled vector to +0x94..+0x9C and issues the vtable +0xD4 call. When the
// timer pair has run out (slot +0x1C0 with argument 2) it advances +0x218 by
// the frame delta and clamps it to +0x21C.
// ---------------------------------------------------------------------------
// @lift 006ED960
// @this ebx
// @class clTaskBase
// @branches 2
// @indirect 3
void clTaskBase::UpdateEffectMotion(float delta)
{
    u32 buffer[16];
    Sub40F9C0((u8 *)this + 0x22C, buffer, (u8 *)this + 0x238);

    float ratio = *(float *)((u8 *)this + 0x218) / *(float *)((u8 *)this + 0x21C);
    u32 *pair = (u32 *)Sub849D80(buffer, ratio, (u8 *)this + 0x204);
    field1F8 = pair[0];
    field1FC = pair[1];
    field200 = pair[2];

    u32 matrix = *(u32 *)(field70 + 0xCC);
    u32 outer = *(u32 *)matrix;
    u32 inner = *(u32 *)(outer + 0x6C);
    u32 block[16];
    Sub837A60(inner + 0x1BC, block);
    Sub8379F0(matrix + 0x618, block);

    u32 owner = *(u32 *)(field70 + 0xCC);
    u32 vt = *(u32 *)owner;
    u32 obj = *(u32 *)(vt + 0x6C);
    float base = *(float *)(obj + 0x1F0);
    // The guest gets the three words back in eax and the x87 result in the
    // stack slot modelled here as outValue (the callee also stores it there).
    float outValue = 0.0f;
    u32 *vec = (u32 *)Sub837BC0((u32)((u8 *)this + 0x1F8), &outValue, base);
    field94 = vec[0];
    *(u32 *)((u8 *)this + 0x98) = vec[1];
    *(u32 *)((u8 *)this + 0x9C) = vec[2];

    float scaled = outValue * *(float *)((u8 *)this + 0xB8);
    // 0x006EDAA0: virtual slot 0xD4 called on this with the scaled float,
    // this + 0xA0 and three zero floats; the exact stack order of the float
    // arguments is not fully established (NOTE).
    ((void (*)(void *, float, void *, float, float, float))*(u32 *)(*(u32 *)this + 0xD4))(
        this, scaled, (u8 *)this + 0xA0, 0.0f, 0.0f, 0.0f);

    if (*(float *)((u8 *)this + 0x21C) <= *(float *)((u8 *)this + 0x218))
        ((void (*)(void *, u32))*(u32 *)(*(u32 *)this + 0x1C0))(this, 2);

    float limit = *(float *)((u8 *)this + 0x21C);
    float current = *(float *)((u8 *)this + 0x218) + delta;
    if (current > limit)
        current = limit;
    *(float *)((u8 *)this + 0x218) = current;
}
// ---------------------------------------------------------------------------
// 0069D6B0 - constructor of the task node with vtable 0x009D9E68.
//
// Base clTaskBase install (vtable 0x00A101D0, kind 8, +8 = 2) and list link
// at +0x60/+0x64, derived vtable, state words +0x1C..+0x28 and +0x42C/+0x430,
// the global word 0x00EB8FD0 cleared, then three update records: kind 4
// (handler 0x0069DB90) at +0x1C, kind 9 (0x0069DC00) at +0x20 and kind 0x17
// (0x0069DC70) at +0x24; finally 0x00697780 runs.
// ---------------------------------------------------------------------------
// @lift 0069D6B0
// @this esi
// @class clTaskBase
// @branches 14
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9D9E68()
{
    vtable = (void *)0x00A101D0;
    field04 = 8;
    field08 = 2;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0x60 / 4] == 0)
        root[0x60 / 4] = (u32)this;
    u32 prev = root[0x64 / 4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[0x64 / 4] = (u32)this;

    vtable = (void *)0x009D9E68;
    field1C = 0;
    field20 = 0;
    field24 = 0;
    field28 = 0;
    field42C = 0;
    *(u8 *)&field430 = 0;
    *(u32 *)0x00EB8FD0 = 0;  // global word, not part of the declared vocabulary

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field1C = record ? (u32)RegisterUpdateRecord(record, container, 0x200, 0x04, 0, (u32)this, 0x0069DB90, 0) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field20 = record ? (u32)RegisterUpdateRecord(record, container, 0x480, 0x09, 0, (u32)this, 0x0069DC00, 0) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field24 = record ? (u32)RegisterUpdateRecord(record, container, 0xB80, 0x17, 0, (u32)this, 0x0069DC70, 0) : 0;
    Sub697780(this);
}
// ---------------------------------------------------------------------------
// 007AD940 - constructor of the task node with vtable 0x009FAE64.
//
// Base install (vtable 0x00A101D0, kind 3) and list link at +0x24/+0x28 of the
// task-manager root, derived vtable, the +0x3C sub-object (0x00402A20 plus UI
// asset loader with vtable 0x009F6368), two heap children stored at
// +0x138/+0x13C, two 0x40-byte cleared blocks at +0xB8/+0xF8 and the kind-0x22
// update record (aux 5, handler 0x007AE130) inserted at +0x1128 and stored at
// +0x38. Two 0x4B9xxx helpers finish the setup.
// ---------------------------------------------------------------------------
// @lift 007AD940
// @this esi
// @class clTaskBase
// @branches 9
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9FAE64()
{
    vtable = (void *)0x00A101D0;
    field04 = 3;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0x24 / 4] == 0)
        root[0x24 / 4] = (u32)this;
    u32 prev = root[0x28 / 4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[0x28 / 4] = (u32)this;

    vtable = (void *)0x009FAE64;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    Sub402A20((u8 *)this + 0x3C);
    *(u16 *)&fieldB6 = 0;

    u32 *listNode = (u32 *)OperatorNew(4);
    if (listNode != nullptr) {
        void *sub = OperatorNew(0x60);
        if (sub != nullptr)
            sub = Sub4B84E0(sub);
        listNode[0] = (u32)sub;
    }
    field138 = (u32)listNode;

    void *item = OperatorNew(0x58);
    if (item != nullptr)
        item = Sub4B9C80(item);
    field13C = (u32)item;

    Memset((u8 *)this + 0xB8, 0, 0x40);
    field140 = 0;
    field144 = 0;
    *(u16 *)&fieldB4 = 0;
    Memset((u8 *)this + 0xF8, 0, 0x40);
    UiAssetLoader((void *)0x009F6368, (u8 *)this + 0x3C);

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field38 = record ? (u32)RegisterUpdateRecord(record, container, 0x1128, 0x22, 5, (u32)this, 0x007AE130, 0) : 0;

    Sub4B9EB0(field13C, *(u32 *)0x00A785BC, 0xFFFFFFFF);
    Sub4B8AB0(*(u32 *)field138, 0x009B3D54);
}
// ---------------------------------------------------------------------------
// 00601AF0 - constructor of the task node with vtable 0x009B5AA4.
//
// Base install (vtable 0x00A101D0, kind 0) and task-manager list link at
// +0x00/+0x04, derived vtable, then the standard xelib sub-object triples at
// +0x00/+0x1C/+0x38/+0x54, the +0x70 block, the +0xA7C pair, the +0xAD4
// array, a 0x10000-byte buffer at +0xAEC, a 0x34-byte block at +0x3C, a
// 0xA00-byte block at +0x7C, a 0x48-byte block at +0xA8C and the +0xB90
// block; a 4-byte heap node at +0xAE4 and a 0x58-byte child at +0xB8C? (the
// lift's +0xB8C is a field) finish the setup. The +0xEC2A08 device flags
// decide whether the boot singleton is primed or 0x00601360 runs.
// ---------------------------------------------------------------------------
// @lift 00601AF0
// @this ebx
// @class clTaskBase
// @branches 8
// @indirect 0
// @extra 0x00
void clTaskBase::Init_9B5AA4()
{
    vtable = (void *)0x00A101D0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0] == 0)
        root[0] = (u32)this;
    u32 prev = root[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[1] = (u32)this;

    vtable = (void *)0x009B5AA4;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;

    field38 = 0;
    field70 = 0;
    *(u16 *)&field74 = 0x100;
    field78 = 0;
    fieldA7C = 0xFFFFFFFF;
    fieldA80 = 0;
    fieldAD4 = 0;
    fieldAD8 = 0;
    fieldADC = 0;
    fieldAE0 = 0;
    fieldAE4 = 0;
    *(u8 *)&fieldAE8 = 0;
    Sub4B8DE0((u8 *)this + 0xAEC, 0x10000);

    Memset((u8 *)this + 0x3C, 0, 0x34);
    fieldB90 = 0;
    fieldB94 = 0;
    fieldB98 = 0;
    fieldB9C = 0;
    fieldBA0 = 0;
    fieldBA4 = 0;
    *(u16 *)&fieldBA8 = 0;
    fieldBAC = 0;
    fieldBB0 = 0;
    fieldBB4 = 0;
    fieldBB8 = 0;
    fieldBBC = 0;
    fieldBC0 = 0;
    fieldBC4 = 0;
    fieldBC8 = 0;
    *(u8 *)&fieldBCC = 0;
    fieldBD0 = 0;
    *(u8 *)&fieldBD4 = 0;
    fieldBD8 = 0;

    Memset((u8 *)this + 0x7C, 0, 0xA00);
    fieldA84 = 0;
    fieldA88 = 0;
    Memset((u8 *)this + 0xA8C, 0, 0x48);
    *(u8 *)0x00A5C33E = 0;  // global byte, not part of the declared vocabulary

    u32 *node = (u32 *)OperatorNew(4);
    if (node != nullptr) {
        void *sub = OperatorNew(0x58);
        node[0] = sub ? (u32)Sub4B9C80(sub) : 0;
    }
    fieldAE4 = (u32)node;

    Sub4B9EB0(*(u32 *)node, *(u32 *)0x00A943E8, 0xFFFFFFFF);
    Sub4B8AB0(*(u32 *)fieldB8C, 0x009B3D54);

    u32 device = g_deviceContext;
    fieldB90 = 0;
    if (*(u8 *)(device + 0x198) != 0 && *(u8 *)(device + 0x194) != 0 &&
        *(u8 *)(device + 0x195) != 0) {
        u32 boot = g_bootSingleton;
        if ((s32)*(u32 *)(boot + 0xFC) < 2)
            *(u32 *)(boot + 0xF0) = 0x0A;
    } else {
        ((clTaskBase *)g_bootSingleton)->InitStateBand();
    }
}
// ---------------------------------------------------------------------------
// 00610710 - steps the slot state machine by a float value.
//
// State 0 walks the slot array at +0x2558/+0x255C: for each live slot it runs
// the +0x1C/+0x54 virtual chain, then for each element the +0xA8 count of the
// owner drives the +0x70/+0xAC calls whose results are pushed to 0x00746700
// (with the +0x25A4 object), and the two 0x60F570/0x60F870 helpers close the
// element. State 1 forwards the value to the +0x25A4 object, state 2 reports
// true and any other state reports false. The +0x20 state advances up to 3.
// ---------------------------------------------------------------------------
// @lift 00610710
// @this ebx
// @class clTaskBase
// @branches 20
// @indirect 6
bool clTaskBase::StepStateMachine(float value)
{
    switch (field20) {
    case 0: {
        if ((s32)field2558 <= 0)
            break;
        for (s32 i = 0; i < (s32)field2558; ++i) {
            u32 node = *(u32 *)(field255C + i * 4);
            if (node != 0) {
                u32 inner = *(u32 *)node;
                bool skip = false;
                if (inner != 0) {
                    if (((u32 (*)(void))(*(void ***)inner)[0x1C / 4])() == 0)
                        skip = true;
                    else if (*(u32 *)node != 0)
                        ((void (*)(void))(*(void ***)*(u32 *)node)[0x54 / 4])();
                }
                if (!skip && *(u32 *)(node + 4) != 0)
                    ((void (*)(void))(*(void ***)*(u32 *)(node + 4))[0x54 / 4])();
            }

            s32 limit = 0;
            u32 entry = *(u32 *)(field255C + i * 4);
            if (entry != 0) {
                u32 owner = *(u32 *)entry;
                if (owner != 0)
                    limit = (s32)((u32 (*)(void))(*(void ***)owner)[0xA8 / 4])();
            }
            u32 ecxValue = (u32)this;
            for (s32 k = 0; k < limit; ++k) {
                u32 holder = *(u32 *)(field255C + i * 4);
                u32 object = *(u32 *)holder;
                u32 aux;
                if (object != 0)
                    aux = ((u32 (*)(u32))(*(void ***)object)[0x70 / 4])((u32)k);
                else
                    aux = 0;
                holder = *(u32 *)(field255C + i * 4);
                object = *(u32 *)holder;
                u32 res;
                if (object != 0)
                    res = ((u32 (*)(u32))(*(void ***)object)[0xAC / 4])((u32)k);
                else
                    res = 0;
                Sub746700((u8 *)this + 0x25A4, res, aux, (u32)k, 1, 0, 6, 1);
                ecxValue = aux;
            }
            Sub60F570((void *)ecxValue, (u32)i);
            Sub60F870((void *)ecxValue, (u32)i);
        }
        break;
    }
    case 1: {
        u32 object = field25A4;
        if (*(u8 *)(object + 8) == 0)
            Sub7461C0((void *)object);
        Sub745FA0((void *)object, value);
        if (*(u8 *)(object + 8) == 0)
            return false;
        break;
    }
    case 2:
        return true;
    default:
        return false;
    }

    if ((s32)field20 < 3)
        ++field20;
    return false;
}
// ---------------------------------------------------------------------------
// 00854CE0 - applies the pending step count of a scale list.
//
// Repeats the element walk field0C times (the "all but the last" flag turns on
// once one step is left): every live element's node chain gets the float
// argument or 1.0 through vtable slot +8 depending on the node's +0x08 mode
// and the flag; +0x1C counts the visited nodes.
// ---------------------------------------------------------------------------
// @lift 00854CE0
// @this edi
// @class ScaleList
// @branches 14
// @indirect 3
void ScaleList::ApplyStep(float delta)
{
    s32 remaining = (s32)field0C;
    field1C = 0;
    u8 lastStep = 0;
    if (remaining <= 0)
        return;

    const float one = 1.0f;
    for (; remaining > 0; --remaining) {
        if (remaining <= 1)
            lastStep = 1;
        for (s32 i = 0; i < (s32)field04; ++i) {
            u32 *element = (u32 *)(field08 + i * 0xC);
            if (*(u8 *)((u8 *)element + 8) != 0)
                continue;
            u32 node = element[0];
            if (node == 0)
                continue;
            for (; node != 0; node = *(u32 *)(node + 0x10)) {
                if (*(u8 *)(node + 0x19) == 0) {
                    u32 mode = *(u32 *)(node + 8);
                    if (mode == 0) {
                        if (lastStep != 0)
                            ((void (*)(float))(*(void ***)node)[8 / 4])(delta);
                    } else if (mode == 1) {
                        if (lastStep != 0)
                            ((void (*)(float))(*(void ***)node)[8 / 4])(one);
                    } else if (mode == 2) {
                        ((void (*)(float))(*(void ***)node)[8 / 4])(one);
                    }
                }
                ++field1C;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 006A6E40 - lazily creates the three sub-objects at +0xF14/+0xF18/+0xF1C.
//
// The +0xF2D byte gates the creation (0xAC-byte 0x6BF1E0 object, 0x90-byte
// 0x6BF620 object, 0x220-byte 0x6C01A0 object); the first is wired to the
// second (+0xA8 pointer, +0x90 byte) and the flags are armed. Once the +0x91
// byte of the first is set, the request out-slots are filled by 0x00676340;
// a hit moves the node to state 0x16, otherwise the sub-state is cleared and
// the node drops to 0x13.
// ---------------------------------------------------------------------------
// @lift 006A6E40
// @this esi
// @class clTaskBase
// @branches 12
// @indirect 0
void clTaskBase::EnsureSubObjects()
{
    if (fieldF2Db == 0) {
        if (fieldF14 == 0) {
            void *mem = OperatorNew(0xAC);
            fieldF14 = mem ? (u32)Sub6BF1E0(mem) : 0;
        }
        if (fieldF18 == 0) {
            void *mem = OperatorNew(0x90);
            fieldF18 = mem ? Sub6BF620(mem) : 0;
        }
        if (fieldF1C == 0) {
            void *mem = OperatorNew(0x220);
            fieldF1C = mem ? (u32)Sub6C01A0(mem) : 0;
        }
        *(u32 *)(fieldF14 + 0xA8) = fieldF18;
        *(u8 *)(fieldF14 + 0x90) = 1;
        *(u16 *)&fieldF2Db = 0x0101;
        fieldF2Fb = 1;
    }

    if (*(u8 *)(fieldF14 + 0x91) != 0) {
        u32 owner = fieldF0C;
        u32 requestA = 0;
        u32 requestB = 0;
        bool found = Sub676340(owner, &requestA, &requestB);
        fieldF2Db = 0;
        fieldF2Fb = 0;
        if (found) {
            field7C = 0x16;
            return;
        }
        fieldF2Eb = 0;
        field977b = 1;
        u32 state = *(u32 *)(field95C + 0x8C);
        if (state == 0xFFFFFFFF || state == 0x0F)
            *(u32 *)(field95C + 0x8C) = 0;
        field7C = 0x13;
    }
}
// ---------------------------------------------------------------------------
// 00603320 - readiness gate of the task.
//
// With +0x58 already 2 it reports the 0x186 message (0x9B5874/-1 or
// 0x9B5934/0xFFFF0000 depending on the +0xAD8 signed word) and succeeds.
// Otherwise a zero +0xAD8 arms the node (0x58 = 2, 0x5C = 1, 0x70 = 0); else
// the device flags at +0x198/+0x195 select the argument passed to 0x601450
// with the boot singleton, and on success the same arming runs with the
// 0x9B5874 message. A 0x384-tick timeout on +0x70 emits 0x45/0x46 through
// 0x6095C0, clears the device +0x195 flag and moves to state 3.
// ---------------------------------------------------------------------------
// @lift 00603320
// @this ebx
// @class clTaskBase
// @branches 10
// @indirect 0
bool clTaskBase::CheckReadyState()
{
    u32 device = g_deviceContext;

    if (field58 == 2) {
        if ((s32)fieldAD8 > 0)
            Sub604470(this, 0x186, 0x009B5874, 0x3E, 0xFFFFFFFF);
        else
            Sub604470(this, 0x186, 0x009B5934, 0x42, 0xFFFF0000);
        return true;
    }

    if (fieldAD8 == 0) {
        field58 = 2;
        field5C = 1;
        field70 = 0;
        return true;
    }

    u8 al = *(u8 *)(device + 0x198);
    u32 flag;
    if (al != 0 && *(u8 *)(device + 0x195) != 0)
        flag = 0;
    else
        flag = (al == 0) ? 1 : 0;
    u8 result = Sub601450(g_bootSingleton, flag);
    if (result != 0) {
        if (field58 != 2) {
            Sub604470(this, 0x186, 0x009B5874, 0x3E, 0xFFFFFFFF);
            field58 = 2;
            field5C = 1;
            field70 = 0;
            return true;
        }
    }

    if (field70 > 0x384 && field58 == 1) {
        u32 manager = *(u32 *)0x00AAAC3C;
        (void)manager;
        if (*(u8 *)(device + 0x198) != 0) {
            Sub6095C0(0x45);
            *(u8 *)(device + 0x195) = 0;
        } else {
            Sub6095C0(0x46);
            *(u8 *)(device + 0x195) = 0;
        }
        field58 = 3;
    }

    Sub602190(this, 0x0F);
    return false;
}
// ---------------------------------------------------------------------------
// 007CE220 - constructor of the task node with vtable 0x00A04938.
//
// Base install (vtable 0x00A101D0, kind 0) and list link at +0x00/+0x04,
// derived vtable, the float state (zeros then ones) and two update records:
// kind 9 (handler 0x007CE660) at +0x3C and kind 4 (handler 0x007CE710) at
// +0x38.
// ---------------------------------------------------------------------------
// @lift 007CE220
// @this esi
// @class clTaskBase
// @branches 10
// @indirect 0
// @extra 0x00
void clTaskBase::Init_A04938()
{
    vtable = (void *)0x00A101D0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    u32 *root = (u32 *)(g_taskManager + 0x08);
    if (root[0] == 0)
        root[0] = (u32)this;
    u32 prev = root[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    root[1] = (u32)this;

    vtable = (void *)0x00A04938;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;

    u8 *p = (u8 *)this;
    *(float *)(p + 0x48) = 0.0f;
    *(float *)(p + 0x44) = 0.0f;
    *(float *)(p + 0x40) = 0.0f;
    *(float *)(p + 0x54) = 0.0f;
    *(float *)(p + 0x50) = 0.0f;
    *(float *)(p + 0x4C) = 0.0f;
    *(float *)(p + 0x60) = 0.0f;
    *(float *)(p + 0x5C) = 0.0f;
    *(float *)(p + 0x58) = 0.0f;
    *(float *)(p + 0x6C) = 0.0f;
    *(float *)(p + 0x68) = 0.0f;
    *(float *)(p + 0x64) = 0.0f;
    *(float *)(p + 0xA8) = 0.0f;
    *(float *)(p + 0xA4) = 0.0f;
    *(float *)(p + 0xA0) = 0.0f;
    *(float *)(p + 0x9C) = 0.0f;
    *(float *)(p + 0x94) = 0.0f;
    *(float *)(p + 0x90) = 0.0f;
    *(float *)(p + 0x8C) = 0.0f;
    *(float *)(p + 0x88) = 0.0f;
    *(float *)(p + 0x80) = 0.0f;
    *(float *)(p + 0x7C) = 0.0f;
    *(float *)(p + 0x78) = 0.0f;
    *(float *)(p + 0x74) = 0.0f;
    *(float *)(p + 0xAC) = 1.0f;
    *(float *)(p + 0x98) = 1.0f;
    *(float *)(p + 0x84) = 1.0f;
    *(float *)(p + 0x70) = 1.0f;

    u32 *queueRoot = (u32 *)g_updateQueueRoot;
    u32 *container = queueRoot ? (u32 *)*(u32 *)((u8 *)queueRoot + 0x04) : nullptr;
    u32 *record = (u32 *)OperatorNew(0x1C);
    field3C = record ? (u32)RegisterUpdateRecord(record, container, 0x480, 0x09, 0, (u32)this, 0x007CE660, 0) : 0;
    record = (u32 *)OperatorNew(0x1C);
    field38 = record ? (u32)RegisterUpdateRecord(record, container, 0x200, 0x04, 0, (u32)this, 0x007CE710, 0) : 0;
}
}
