#include <cstring>
// pimpl_cont4.cpp - see include/mkdx/core/pimpl_cont4.h.
#include "mkdx/core/pimpl_cont4.h"
namespace mkdx {
// 0x00430170 - initialise the owner object in ESI and allocate its 0x14-byte
// listener node. The eight slots at +0x16 get the value 4, the eight dwords
// at +0x38 get the 0xFFFFFFFF sentinel, the node is linked at +0x5C. On
// allocation failure the MSVC new-failure report runs (its exact CRT roles
// are not established) and +0x5C stays null. Returns the object.
// @lift 00430170
// @this esi
// @class PimplInitObject
// @branches 1
// @indirect 4
// @extra 0x8 0x10 (float stores; the checker only matches integer rd/wr accesses)
PimplInitObject *PimplInitObjectCtor(PimplInitObject *self)
{
    g_liveBlockCount++;                          // 0x00EAF02C
    self->field08 = 0.0f;                        // +0x08
    self->field10 = 0.0f;                        // +0x10
    u32 sentinel = 0xFFFFFFFF;
    *reinterpret_cast<u32 *>(self) = 0;           // +0x00 list head
    self->field04 = 0;                           // +0x04
    self->field0C = 0;                           // +0x0C
    self->field14 = 0;                           // +0x14
    self->field38 = sentinel;                    // +0x38
    self->field3C = sentinel;                    // +0x3C
    self->field40 = sentinel;                    // +0x40
    self->field44 = sentinel;                    // +0x44
    self->field48 = sentinel;                    // +0x48
    self->field4C = sentinel;                    // +0x4C
    self->field50 = sentinel;                    // +0x50
    self->field54 = sentinel;                    // +0x54
    self->field58 = 0;                           // +0x58
    self->field5C = 0;                           // +0x5C
    self->field16 = 4;                           // +0x16
    self->field1A = 4;                           // +0x1A
    self->field1E = 4;                           // +0x1E
    self->field22 = 4;                           // +0x22
    self->field26 = 4;                           // +0x26
    self->field2A = 4;                           // +0x2A
    self->field2E = 4;                           // +0x2E
    self->field32 = 4;                           // +0x32
    PimplListenerNode *node = (PimplListenerNode *)g_malloc(0x14);  // 0x00943374
    if (node != nullptr) {
        node->n00 = (u32)(uintptr_t)self;         // +0x00
        node->n04 = 0;                           // +0x04
        node->n08 = 0;                           // +0x08
        node->n0C = 0;                           // +0x0C
        node->n10 = 0;                           // +0x10
        self->field5C = (u32)(uintptr_t)node;     // +0x5C
    } else {
        g_iat94365C(nullptr, nullptr);            // [0x0094365C]
        g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178, 0x14,
                    g_liveBlockCount);           // [0x009434CC]
        g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                    0x51000);                    // [0x00943658]
        self->field5C = 0;                       // +0x5C
    }
    return self;
}
// 0x005DA3E0 - bind one pool record to its owner. host in ESI, binder state
// in ECX, record at [ebp+8]. The binder's rotating hash state is advanced
// twice (once per bound pair) when its +0x10 flag is set; each pair yields a
// value = state % (hi - lo) + lo (or lo when the span is empty) that becomes
// the record's +0x1C (<<16) and is subtracted from +0x20. +0x24 becomes 1.0,
// +0x28 = 1 / (+0x1C * [0xA178F8]), then the camera solve runs and mode 1
// copies the host's +0xA4 into the record's +0x14.
// @lift 005DA3E0
// @this esi   (host; binder in ECX, record at [ebp+8])
// @class PimplBindHost
// @branches 5
// @indirect 0
void PimplBindA(u32 host, void *binder, PimplPoolRecord *record)
{
    PimplBindHost *h = (PimplBindHost *)(uintptr_t)host;
    PimplBinder *b = (PimplBinder *)binder;

    record->f2E = 0;                             // +0x2E
    record->f2CByte = (u8)(h->field0C & 1);       // +0x2C
    u32 hi = h->field44 + h->field48;             // +0x44 + +0x48
    u32 lo = h->field44 - h->field48;             // +0x44 - +0x48
    if (b->field10 != 0) {                        // +0x10
        // Advance the rotating hash state and mix it into +0x0C.
        u32 v = b->field00;                      // +0x00
        u32 x = v << 11;
        x ^= v;
        u32 w = b->field04;                      // +0x04
        b->field00 = w;
        w = b->field08;                          // +0x08
        b->field04 = w;
        u32 z = b->field0C;                      // +0x0C
        u32 r = z >> 11;
        r ^= x;
        r >>= 8;
        r ^= z;
        r ^= x;
        b->field0C = r;
        b->field08 = z;
    }
    u32 span = hi - lo;
    u32 v;
    if (span != 0)                               // div by the span
        v = b->field0C % span + lo;
    else
        v = lo;
    u32 neg = (u32)-(s32)v;
    u32 notSigned = ((s32)neg >= 0) ? 1 : 0;      // setns after neg
    record->f20 = 0;                             // +0x20
    u32 scaled = (notSigned - 1) & v;
    scaled <<= 16;
    record->f1C = scaled;                        // +0x1C

    u32 hi2 = h->field3C + h->field40;            // +0x3C + +0x40
    u32 lo2 = h->field3C - h->field40;            // +0x3C - +0x40
    if (b->field10 != 0) {
        u32 v2 = b->field00;
        u32 x2 = v2 << 11;
        x2 ^= v2;
        u32 w2 = b->field04;
        b->field00 = w2;
        w2 = b->field08;
        b->field04 = w2;
        u32 z2 = b->field0C;
        u32 r2 = z2 >> 11;
        r2 ^= x2;
        r2 >>= 8;
        r2 ^= z2;
        r2 ^= x2;
        b->field0C = r2;
        b->field08 = z2;
    }
    u32 span2 = hi2 - lo2;
    u32 v2;
    if (span2 != 0)
        v2 = b->field0C % span2 + lo2;
    else
        v2 = lo2;
    record->f24 = 1.0f;                          // +0x24
    record->f2D = 1;                             // +0x2D
    float scale = (float)((double)(s32)record->f1C * g_bindScale);
    record->f28 = 1.0f / scale;                   // +0x28
    u32 neg2 = (u32)-(s32)v2;
    u32 notSigned2 = ((s32)neg2 >= 0) ? 1 : 0;    // setns after neg
    record->f20 -= ((notSigned2 - 1) & v2) << 16; // +0x20

    CameraParamsCompute((PimplCameraParams *)(uintptr_t)h,
                        (PimplCameraOut *)(uintptr_t)record);  // 0x005DF750
    if (h->field7C == 1) {                        // +0x7C
        record->f18 = 0;                         // +0x18 (float store of 0.0)
        record->f14 = h->fieldA4;                 // +0x14
    }
}
// 0x005F5310 - wait until the +0x12 flag byte of the object at +0x04 is set.
// Each turn sleeps 8 ms, runs 0x005F5190 under the +0x690 lock and re-reads
// the flag under that object's +0x04 lock. Object in ECX.
// @lift 005F5310
// @this esi   (esi = ecx at entry)
// @class PimplLockObject
// @branches 2
// @indirect 7
void PimplObjectLockWait(PimplLockObject *self)
{
    PimplLockHost *host = (PimplLockHost *)(uintptr_t)self->field04;
    g_iat9431C0((void *)(uintptr_t)host->field04, -1);   // [0x009431C0]
    u8 flag = host->field12;                             // +0x12
    g_iat943180((void *)(uintptr_t)host->field04);       // [0x00943180]
    if (flag == 0) {
        do {
            g_iat94313C(8, 1);                           // [0x0094313C]
            g_iat9431C0((void *)(uintptr_t)self->field690, -1);
            Sub5F5190(self);                             // 0x005F5190
            g_iat943180((void *)(uintptr_t)self->field690);
            host = (PimplLockHost *)(uintptr_t)self->field04;
            g_iat9431C0((void *)(uintptr_t)host->field04, -1);
            flag = host->field12;
            g_iat943180((void *)(uintptr_t)host->field04);
        } while (flag == 0);
    }
}
// 0x005F5560 - constructor of the vtable-0x009B4EF0 object (this at [ebp+8],
// in EDI). Thread base init, inner vtable +0x24, a 0x8C-byte sub-object at
// +0x28 built through 0x00830CA0/0x00853B50, two 64-bit values from the
// [0x00943190] slot into +0x30..+0x3C, lock at +0x6C, then the counters.
// Returns the object.
// @lift 005F5560
// @this edi   (edi = [ebp+8] at entry)
// @class PimplObjectDFull
// @branches 1
// @indirect 2
// @extra 0x6C (lock, only taken by lea)
PimplObjectDFull *PimplObjectDConstruct(PimplObjectDFull *self)
{
    ThreadObjectInit(self);                      // 0x00853610
    *reinterpret_cast<u32 *>(self) = 0x009B4EF0; // +0x00 vtable
    self->field24 = 0x00A11764;                  // +0x24 inner vtable
    self->field28 = 0;                          // +0x28
    void *inner = OperatorNew(0x8C);              // 0x00830CA0
    if (inner != nullptr)
        inner = Sub853B50(inner);                // 0x00853B50 (this in ESI)
    else
        inner = nullptr;
    self->field28 = (u32)(uintptr_t)inner;        // +0x28

    u32 pair[2] = {0, 0};
    ((void (*)(void *))g_iat943190)(pair);        // [0x00943190]
    self->field30 = pair[0];                      // +0x30
    self->field34 = pair[1];                      // +0x34
    pair[0] = 0;
    pair[1] = 0;
    ((void (*)(void *))g_iat943190)(pair);
    self->field38 = pair[0];                      // +0x38
    self->field3C = pair[1];                      // +0x3C

    LockInit(&self->field6C);                    // 0x0084BCC0
    self->field18 = 0;                           // +0x18
    self->field4C = 0;                           // +0x4C
    self->field78 = 0;                           // +0x78
    self->field74 = 0;                           // +0x74
    self->field48 = 1;                           // +0x48
    self->field50 = 0;                           // +0x50
    self->field54 = 0;                           // +0x54
    self->field58 = 0;                           // +0x58
    self->field5A = 0;                           // +0x5A
    self->field5E = 0;                           // +0x5E
    self->field62 = 0;                           // +0x62
    self->field66 = 0;                           // +0x66
    self->field68 = 0;                           // +0x68
    return self;
}
// 0x005F5650 - deleting destructor body of the vtable-0x009B4EF0 object
// (this in ECX, deleting flag at [ebp+8]). Releases +0x74 and +0x70, installs
// the +0x6C inner vtable 0x00A111E8, finalises the +0x24 sub-object, destroys
// the lock at 0x00853550 and, when bit 0 of the flag is set, decrements
// [0x00EAF02C] and frees the object. Returns the object.
// @lift 005F5650
// @this esi   (esi = ecx at entry)
// @class PimplObjectDFull
// @branches 2
// @indirect 3
PimplObjectDFull *PimplObjectDDtor(PimplObjectDFull *self, u8 deleting)
{
    *reinterpret_cast<u32 *>(self) = 0x009B4EF0; // +0x00 vtable
    if (self->field74 != 0)                       // +0x74
        g_iat94347C((void *)(uintptr_t)self->field74);   // [0x0094347C]
    g_iat9431A4((void *)(uintptr_t)self->field70);       // [0x009431A4]
    self->field6C = 0x00A111E8;                   // +0x6C inner vtable
    Sub853C10((u8 *)self + 0x24);                 // 0x00853C10 (this in ECX)
    DestroyLock();                               // 0x00853550 (this in ECX)
    if (deleting & 1) {
        g_liveBlockCount--;                      // 0x00EAF02C
        g_free(self);                            // 0x00943480
    }
    return self;
}
// 0x00607A50 - constructor of the dongle object (vtable 0x009BA930, this at
// [ebp+8], in EDI). Thread base init, lock at +0x48, two 0x644-byte buffers
// at +0x54 and +0x698 cleared, counters +0x14..+0x44 zeroed, then the dongle
// refresh and the mode byte +0xCE0 -> +0xCDC copy. Returns the object.
// @lift 00607A50
// @this edi   (edi = [ebp+8] at entry)
// @class PimplDongleObject
// @branches 0
// @indirect 0
// @extra 0x48 0x54 0x698 (lock and the two buffers, only taken by lea)
PimplDongleObject *PimplDongleConstruct(PimplDongleObject *self)
{
    ThreadObjectInit(self);                      // 0x00853610
    *reinterpret_cast<u32 *>(self) = 0x009BA930; // +0x00 vtable
    LockInit(&self->field48);                     // 0x0084BCC0
    self->field14 = 0;                           // +0x14
    self->field18 = 0;                           // +0x18
    self->field1C = 0;                           // +0x1C
    self->field20 = 0;                           // +0x20
    self->field24 = 0;                           // +0x24
    self->field28 = 0;                           // +0x28
    Memset(self->field54, 0, 0x644);              // 0x008C6F7E, +0x54 buffer
    Memset(self->field698, 0, 0x644);             // +0x698 buffer
    self->field2A = 0;                           // +0x2A
    self->field2E = 0;                           // +0x2E
    self->field32 = 0;                           // +0x32
    self->field36 = 0;                           // +0x36
    self->field38 = 0;                           // +0x38
    self->field3C = 0;                           // +0x3C
    self->field40 = 0;                           // +0x40
    self->field44 = 0;                           // +0x44
    DongleRefresh();                             // 0x00608220
    self->fieldCDC = self->fieldCE0;              // +0xCDC <- +0xCE0
    self->fieldCE8 = 0;                          // +0xCE8
    return self;
}
// 0x00607B70 - per-frame dongle update (object in ECX -> EBX). Sleeps 0x10 ms,
// then waits until the +0x12 flag of the object at +0x04 is set. Each turn,
// under the +0x4C lock: if +0x50 == 1, run the USB refresh, re-check +0x50
// (3 or 4 = 3 + (refresh returned 0)), republish the +0x54 staging buffer into
// +0x698, and release; then re-test the flag.
// @lift 00607B70
// @this ebx   (ebx = ecx at entry)
// @class PimplDongleObject
// @branches 4
// @indirect 10
// @extra 0x54 0x698 (the two buffers, only taken by lea)
void PimplDongleUpdate(PimplDongleObject *self)
{
    g_iat94313C(0x10, 1);                         // [0x0094313C]
    PimplLockHost *host = (PimplLockHost *)(uintptr_t)self->field04;
    g_iat9431C0((void *)(uintptr_t)host->field04, -1);   // [0x009431C0]
    u8 flag = host->field12;                      // +0x12
    g_iat943180((void *)(uintptr_t)host->field04);       // [0x00943180]
    if (flag != 0)
        return;
    for (;;) {
        g_iat9431C0((void *)(uintptr_t)self->field4C, -1);
        g_iat943180((void *)(uintptr_t)self->field4C);
        if (self->field50 == 1) {                 // +0x50
            u8 refreshed = (u8)(uintptr_t)dongle_usb_refresh(self);  // 0x00607C50
            g_iat9431C0((void *)(uintptr_t)self->field4C, -1);
            if (self->field50 == 1)
                self->field50 = (u32)(refreshed == 0 ? 1 : 0) + 3;
            std::memcpy(self->field698, self->field54, 0x644);  // rep movsd 0x191
            g_iat943180((void *)(uintptr_t)self->field4C);
        }
        g_iat94313C(0x10, 1);                     // [0x0094313C]
        host = (PimplLockHost *)(uintptr_t)self->field04;
        g_iat9431C0((void *)(uintptr_t)host->field04, -1);
        flag = host->field12;
        g_iat943180((void *)(uintptr_t)host->field04);
        if (flag != 0)
            break;
    }
}
// 0x008883A0 - commit one patch record into the 0x48-byte ring slot table
// (table in ECX -> EDI, record in EAX). Bails out when the table has no slot
// array, when the merge flag and the record key are both clear, or when the
// next index is past the capacity. Slot +0x00/+0x04 receive the record key and
// handle; when the slot is the published one and the handle matches, the
// published entry's +0x08 counter is bumped, otherwise the published index
// follows the next index and the slot is marked new (+0x08 = 1). Unless the
// merge flag is set, the record's four floats are copied to slot +0x30..+0x3C.
// The +0x44..+0x50 words go to slot +0x40/+0x44/+0x0C, the six +0x0C..+0x20
// floats and the two int -> float conversions (+0x34, +0x38, with the 2^32
// fixup [0xA17688] when negative) are handed to 0x008884E0, and the next index
// advances.
// @lift 008883A0
// @this edi   (edi = ecx at entry; the record arrives in EAX)
// @class PimplPatchTable
// @branches 15
// @indirect 0
void PimplPatchCommit(PimplPatchTable *self, PimplPatchRecord *rec)
{
    u32 base = self->field0C;                     // +0x0C
    if (base == 0)
        return;
    if (self->field28 == 0 && rec->field04 == 0)  // +0x28
        return;
    u32 index = self->field04;                    // +0x04
    if (index >= *reinterpret_cast<u32 *>(self))  // +0x00 capacity
        return;
    PimplPatchSlot *slot = (PimplPatchSlot *)(uintptr_t)(base + index * 0x48);
    if (slot == nullptr)
        return;
    PimplPatchSlot *published =
        (PimplPatchSlot *)(uintptr_t)(base + self->field08 * 0x48);  // +0x08
    if (published == nullptr)
        return;
    slot->field00 = rec->field04;                 // +0x00
    u32 handle = rec->field48;                    // +0x48
    slot->field04 = handle;                       // +0x04
    bool resetSlot;
    if ((s32)self->field04 < 1) {                 // +0x04
        resetSlot = true;
    } else {
        bool merged;
        if (self->field28 != 0 || rec->field04 == 0) {
            merged = true;
        } else {
            u32 head = published->field00;        // [edx]
            if (head == 0)
                merged = true;
            else
                merged = (*(u32 *)(uintptr_t)slot->field00 ==
                          *(u32 *)(uintptr_t)head);
        }
        if (merged && handle == published->field04) {  // [edx+4]
            published->field08++;                // [edx+8]++
            resetSlot = false;
        } else {
            resetSlot = true;
        }
    }
    if (resetSlot) {
        self->field08 = self->field04;            // [edi+8] = [edi+4]
        slot->field08 = 1;                        // [ecx+8]
    }
    if (self->field28 == 0) {
        slot->field30 = rec->field24;             // +0x30
        slot->field34 = rec->field28;             // +0x34
        slot->field38 = rec->field2C;             // +0x38
        slot->field3C = rec->field30;             // +0x3C
    }
    slot->field40 = rec->field4C;                 // +0x40
    slot->field44 = rec->field50;                 // +0x44
    slot->field0C = rec->field44;                 // +0x0C
    float vec[6];
    vec[0] = rec->field0C;
    vec[1] = rec->field10;
    vec[2] = rec->field14;
    vec[3] = rec->field18;
    vec[4] = rec->field1C;
    vec[5] = rec->field20;
    // int -> float of the unsigned value: fild, then + 2^32 when negative.
    float convA = (float)rec->field34;
    if (rec->field34 < 0)
        convA += g_uintToFloatBias;               // 0x00A17688
    float convB = (float)rec->field38;
    if (rec->field38 < 0)
        convB += g_uintToFloatBias;
    float conv[2];
    conv[0] = convA;
    conv[1] = convB;
    Sub8884E0(vec, conv);                        // 0x008884E0
    self->field04++;                             // +0x04
}
// 0x008026F0 - constructor of the 0x1644-byte object at [ebp+8] (EDI).
// Clears the header, installs 0xFFFFFFFF at +0x44 and at [self+0x13E4],
// sets up the 0x1571-element sub-object (0x00738F00), clears the 0x38-byte
// block at +0x13E8, initialises 12 repeated 0x1C-byte entries at +0x1420,
// runs the [0x00EC29FC] receiver's init (0x004018A0) and the local pair
// 0x00854810/0x00854600, then takes +0x44 from the local block and clears
// +0x08..+0x2C. Returns the object.
// @lift 008026F0
// @this edi   (edi = [ebp+8] at entry)
// @class PimplBigObject
// @branches 0
// @indirect 0
PimplBigObject *PimplBigObjectCtor(PimplBigObject *self)
{
    self->field44 = 0xFFFFFFFF;                  // +0x44
    *reinterpret_cast<u32 *>(self) = 0;           // +0x00
    self->field04 = 0;                           // +0x04
    self->field30 = 0;                           // +0x30
    self->field34 = 0;                           // +0x34
    self->field38 = 0;                           // +0x38
    self->field3C = 0;                           // +0x3C
    self->field40 = 0;                           // +0x40
    self->field4C = 0;                           // +0x4C
    self->field50 = 0;                           // +0x50
    self->field54 = 0;                           // +0x54
    self->field58 = 0;                           // +0x58
    self->field5C = 0;                           // +0x5C
    self->field5E = 0;                           // +0x5E
    *reinterpret_cast<u32 *>((u8 *)self + 0x13E4) = 0xFFFFFFFF;
    Sub738F00(0x1571);                           // 0x00738F00 (argument in EAX)
    Memset((u8 *)self + 0x13E8, 0, 0x38);         // 0x008C6F7E
    self->field1420 = 0;
    self->field1430 = 0;
    self->field1434 = 0xF;
    self->field143C = 0;
    self->field144C = 0;
    self->field1450 = 0xF;
    self->field1458 = 0;
    self->field1468 = 0;
    self->field146C = 0xF;
    self->field1474 = 0;
    self->field1484 = 0;
    self->field1488 = 0xF;
    self->field1490 = 0;
    self->field14A0 = 0;
    self->field14A4 = 0xF;
    self->field14AC = 0;
    self->field14BC = 0;
    self->field14C0 = 0xF;
    self->field14C8 = 0;
    self->field14D8 = 0;
    self->field14DC = 0xF;
    self->field14E4 = 0;
    self->field14F4 = 0;
    self->field14F8 = 0xF;
    self->field1500 = 0;
    self->field1510 = 0;
    self->field1514 = 0xF;
    self->field151C = 0;
    self->field152C = 0;
    self->field1530 = 0xF;
    self->field1538 = 0;
    self->field1548 = 0;
    self->field154C = 0xF;
    self->field1554 = 0;
    self->field1564 = 0;
    self->field1568 = 0xF;
    self->field1570 = 0;                        // +0x1570
    self->field157C = 0;                        // +0x157C
    self->field15AC = 0;                        // +0x15AC
    self->field1620 = 0;                        // +0x1620
    void *receiver = *(void **)0x00EC29FC;       // [0x00EC29FC] (g_amUpdater per update.h)
    self->field1624 = 0;                        // +0x1624
    self->field1628 = 0;                        // +0x1628
    self->field162C = 0;                        // +0x162C
    self->field1630 = 0;                        // +0x1630
    self->field1634 = 0;                        // +0x1634
    self->field1638 = 0;                        // +0x1638
    self->field163C = 0;                        // +0x163C
    self->field1640 = 0;                        // +0x1640
    Sub4018A0(receiver);                        // 0x004018A0
    u8 local38[0x24];
    u32 local14;
    Sub854810(&local14, local38, 0);             // 0x00854810 (receiver ECX, arg EDX)
    Sub854600();                                // 0x00854600
    self->field44 = *(u32 *)(local38 + 0x0C);    // [ebp-0x2C]
    self->field08 = 0;                          // +0x08
    self->field0C = 0;                          // +0x0C
    self->field10 = 0;                          // +0x10
    self->field14 = 0;                          // +0x14
    self->field18 = 0;                          // +0x18
    self->field1C = 0;                          // +0x1C
    self->field20 = 0;                          // +0x20
    self->field24 = 0;                          // +0x24
    self->field28 = 0;                          // +0x28
    self->field2C = 0;                          // +0x2C
    return self;
}
}
