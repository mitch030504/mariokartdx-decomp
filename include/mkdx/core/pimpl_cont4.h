// ---------------------------------------------------------------------------
// pimpl_cont4.h - continuation of the `Pimpl` group.
//
// pimpl.h (batch) covers the pimpl-style objects and their deleting
// destructors; pimpl_cont2.h covers the pool managers behind the two
// 0x005F5xxx objects. This continuation adds the object initialisers, the
// pool-record binder, the per-frame lock wait and the dongle object.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/pimpl_cont2.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x00430170 - initialiser of the owner object (this in ESI).
//
// The object starts with an intrusive list head (+0x00 next, +0x04/+0x0C/
// +0x10 bookkeeping, +0x08/+0x10 floats) and eight 4-byte slots at +0x16 with
// stride 4, eight 0xFFFFFFFF sentinels at +0x38, and a +0x5C pointer to the
// 0x14-byte listener node it allocates.
// ---------------------------------------------------------------------------
class PimplInitObject {
public:
    u32 field04;              // +0x04
    float field08;            // +0x08
    u32 field0C;              // +0x0C
    float field10;            // +0x10
    u8 field14;               // +0x14
    u32 field16;              // +0x16
    u32 field1A;              // +0x1A
    u32 field1E;              // +0x1E
    u32 field22;              // +0x22
    u32 field26;              // +0x26
    u32 field2A;              // +0x2A
    u32 field2E;              // +0x2E
    u32 field32;              // +0x32
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
    u32 field54;              // +0x54
    u32 field58;              // +0x58
    u32 field5C;              // +0x5C  listener node
};

// The 0x14-byte listener node allocated by 0x00430170: back pointer + four
// zeroed counters.
class PimplListenerNode {
public:
    u32 n00;                  // +0x00  owner
    u32 n04;                  // +0x04
    u32 n08;                  // +0x08
    u32 n0C;                  // +0x0C
    u32 n10;                  // +0x10
};

// 0x00430170 - initialise the owner and allocate its listener node.
// Returns the object.
PimplInitObject *PimplInitObjectCtor(PimplInitObject *self);   // this in ESI

// ---------------------------------------------------------------------------
// 0x005DA3E0 - binds one 0x60-byte pool record to its owner.
//
// Call convention (from the 0x004DCB60 family): host in ESI, binder state in
// ECX, record on the stack ([ebp+8]). The binder keeps a four-dword rotating
// hash state (+0x00..+0x0C) and a +0x10 byte flag; the host supplies the
// two +0x44/+0x48 record bounds, the +0x3C/+0x40 span pair, the +0x7C mode
// flag and the +0xA4 value copied into the record when the mode is 1.
// ---------------------------------------------------------------------------
class PimplBindHost {
public:
    u8 pad00[0x0C];
    u32 field0C;              // +0x0C
    u8 pad10[0x2C];
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u8 pad4C[0x30];
    u32 field7C;              // +0x7C
    u8 pad80[0x24];
    u32 fieldA4;              // +0xA4
};

// Rotating hash state used by the binder (four dwords + a byte flag).
class PimplBinder {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u8 field10;               // +0x10
};

// 0x005DA3E0 - see above.
void PimplBindA(u32 host, void *binder, PimplPoolRecord *record);

// ---------------------------------------------------------------------------
// 0x005F5310 - waits until the +0x12 byte of the object at +0x04 is set,
// sleeping 8 ms per turn and taking the +0x690 lock around each check.
// ---------------------------------------------------------------------------
class PimplLockObject {
public:
    u32 field04;              // +0x04  object owning the +0x04 lock and +0x12 flag
    u8 pad08[0x688];
    u32 field690;             // +0x690 lock
};

// The object waited on: a lock at +0x04 and the flag byte at +0x12.
class PimplLockHost {
public:
    u32 field04;              // +0x04  lock
    u8 pad08[0x0A];
    u8 field12;               // +0x12  flag
};

// 0x0094313C - two-argument wait slot (called with (8, 1) each turn).
extern void (*g_iat94313C)(int a, int b);   // 0x0094313C

// 0x005F5310 - see above (object in ECX).
void PimplObjectLockWait(PimplLockObject *self);

// 0x005F5190 - per-turn work run under the +0x690 lock (object on the stack).
void Sub5F5190(void *object);

// ---------------------------------------------------------------------------
// 0x005F5560 / 0x005F5650 - constructor and deleting destructor of the object
// with vtable 0x009B4EF0.
//
// +0x24 is an inner vtable (0x00A11764), +0x28 a 0x8C-byte sub-object, +0x6C
// a lock, +0x70/+0x74 two handles released by the destructor, +0x30..+0x3C
// two 64-bit values from [0x00943190], and +0x48..+0x78 counters/flags.
// ---------------------------------------------------------------------------
class PimplObjectDFull {
public:
    u32 field04;              // +0x04  lock-host object
    u8 pad08[0x10];
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24  inner vtable
    u32 field28;              // +0x28  0x8C-byte sub-object
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u8 field4B;               // +0x4B
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
    u32 field54;              // +0x54
    u16 field58;              // +0x58
    u32 field5A;              // +0x5A
    u32 field5E;              // +0x5E
    u32 field62;              // +0x62
    u16 field66;              // +0x66
    u32 field68;              // +0x68
    u32 field6C;              // +0x6C  lock / inner vtable slot
    u32 field70;              // +0x70
    u32 field74;              // +0x74
    u8 field78;               // +0x78
};

// 0x005F5560 - constructor body (object at [ebp+8], EDI). Returns the object.
PimplObjectDFull *PimplObjectDConstruct(PimplObjectDFull *self);

// 0x005F5650 - deleting destructor body (object in ECX, deleting flag on the
// stack). Returns the object.
PimplObjectDFull *PimplObjectDDtor(PimplObjectDFull *self, u8 deleting);

// 0x00853B50 - constructor of the +0x28 sub-object (this in ESI).
void *Sub853B50(void *object);
// 0x00853C10 - finaliser of the +0x24 sub-object (this in ECX).
void Sub853C10(void *object);

// 0x0094347C - release slot used on +0x74 by the destructor.
extern void (*g_iat94347C)(void *p);        // 0x0094347C
// 0x009431A4 - release slot used on +0x70 by the destructor.
extern void (*g_iat9431A4)(void *p);        // 0x009431A4

// MSVC allocation-failure report slots (same entities as in
// condition_resource_cont2.h, redeclared so this header stands alone). Their
// exact CRT roles are not established.
extern int (*g_iat94365C)(void *, void *);             // 0x0094365C
extern int (*g_iat9434CC)(void *, void *, int, int);   // 0x009434CC
extern int (*g_iat943658)(int, void *, void *, int);   // 0x00943658

// ---------------------------------------------------------------------------
// 0x00607A50 - constructor of the dongle object (vtable 0x009BA930, this at
// [ebp+8], 0xCF0 bytes): thread base, lock at +0x48, two 0x644-byte buffers
// (+0x54, +0x698), counters +0x14..+0x44 and the +0xCDC/+0xCE0 mode byte.
// ---------------------------------------------------------------------------
class PimplDongleObject {
public:
    u8 pad00[0x04];
    u32 field04;              // +0x04  lock host object
    u8 pad08[0x0C];
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24
    u8 field28;               // +0x28
    u32 field2A;              // +0x2A
    u32 field2E;              // +0x2E
    u32 field32;              // +0x32
    u16 field36;              // +0x36
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u16 field44;              // +0x44
    u32 field48;              // +0x48  lock (only taken by lea)
    u32 field4C;              // +0x4C  lock
    u32 field50;              // +0x50  refresh state
    u8 field54[0x644];         // +0x54  buffer 1 (only taken by lea)
    u8 field698[0x644];        // +0x698 buffer 2 (only taken by lea)
    u8 fieldCDC;              // +0xCDC
    u8 fieldCE0;              // +0xCE0
    u32 fieldCE8;             // +0xCE8
};

// 0x00607A50 - constructor (object at [ebp+8], EDI). Returns the object.
PimplDongleObject *PimplDongleConstruct(PimplDongleObject *self);

// 0x00607B70 - per-frame dongle update (object in ECX): waits until the +0x12
// flag of the object at +0x04 is set, then, under the +0x4C lock, runs the USB
// refresh when +0x50 == 1, republishes the +0x54 staging buffer into +0x698 and
// re-checks the flag, sleeping 0x10 ms per turn.
void PimplDongleUpdate(PimplDongleObject *self);

// 0x00607C50 - dongle USB refresh (symbol-map name dongle_usb_refresh).
void *dongle_usb_refresh(void *self);

// ---------------------------------------------------------------------------
// 0x008883A0 - commits one patch record into the 0x48-byte ring slot table.
//
// this (ECX) is the table: +0x00 capacity, +0x04 next index, +0x08 published
// index, +0x0C slot array base, +0x28 merge flag. The record (EAX) carries a
// key at +0x04, a handle at +0x48, floats +0x0C..+0x20 and +0x24..+0x30,
// integers +0x34/+0x38, and +0x44..+0x50 words copied into the slot.
// ---------------------------------------------------------------------------
class PimplPatchTable {
public:
    u8 pad00[0x04];
    u32 field04;              // +0x04  next index
    u32 field08;              // +0x08  published index
    u32 field0C;              // +0x0C  slot array base
    u8 pad10[0x18];
    u8 field28;               // +0x28  merge flag
};

// One 0x48-byte ring slot.
class PimplPatchSlot {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u8 pad10[0x20];
    float field30;            // +0x30
    float field34;            // +0x34
    float field38;            // +0x38
    float field3C;            // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
};

// The record consumed by 0x008883A0 (EAX at entry).
class PimplPatchRecord {
public:
    u32 field04;              // +0x04  slot key
    float field0C;            // +0x0C
    float field10;            // +0x10
    float field14;            // +0x14
    float field18;            // +0x18
    float field1C;            // +0x1C
    float field20;            // +0x20
    float field24;            // +0x24
    float field28;            // +0x28
    float field2C;            // +0x2C
    float field30;            // +0x30
    s32 field34;              // +0x34
    s32 field38;              // +0x38
    u32 field44;              // +0x44
    u32 field48;              // +0x48  handle
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
};

// 0x00A17688 - float 2^32, added after fild when the source integer was
// negative (the guest int -> float conversion of an unsigned value).
extern float g_uintToFloatBias;  // 0x00A17688

// 0x008883A0 - see above.
void PimplPatchCommit(PimplPatchTable *self, PimplPatchRecord *rec);

// 0x008884E0 - leaf taking the six-float vector (EDX) and the two converted
// floats (ESI); role not established.
void Sub8884E0(float *vec, float *converted);

// 0x00608220 - dongle refresh helper (reconstructed in this continuation as
// DongleRefresh; symbol-map name asset_dongle_bin_00608220).
void DongleRefresh();

// ---------------------------------------------------------------------------
// 0x008026F0 - constructor of the 0x1644-byte object at [ebp+8] (this in EDI):
// a 0x1571-element sub-object, 12 repeated 0x1C-byte entries at +0x1420 (each
// {byte +0x00, dword +0x10 = 0, dword +0x14 = 0xF}), a 0x38-byte block at
// +0x13E8, and the tail counters +0x1570..+0x1640.
// ---------------------------------------------------------------------------
class PimplBigObject {
public:
    u32 field00;              // +0x00 (only written through a raw cast)
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24
    u32 field28;              // +0x28
    u32 field2C;              // +0x2C
    u32 field30;              // +0x30
    u16 field34;              // +0x34
    u16 pad36;                // +0x36
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u8 field40;               // +0x40
    u8 pad41[3];
    u32 field44;              // +0x44
    u32 pad48;
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
    u32 field54;              // +0x54
    u32 field58;              // +0x58
    u16 field5C;              // +0x5C
    u8 field5E;               // +0x5E
    u8 pad5F[0x1389];          // up to +0x13E8
    u8 field13E8[0x38];        // +0x13E8 (only taken by lea)
    u8 field1420;            // +0x1420
    u8 pad1421[0x13];
    u32 field1430;            // +0x1430
    u32 field1434;            // +0x1434
    u8 field143C;            // +0x143C
    u8 pad143D[0x13];
    u32 field144C;            // +0x144C
    u32 field1450;            // +0x1450
    u8 field1458;            // +0x1458
    u8 pad1459[0x13];
    u32 field1468;            // +0x1468
    u32 field146C;            // +0x146C
    u8 field1474;            // +0x1474
    u8 pad1475[0x13];
    u32 field1484;            // +0x1484
    u32 field1488;            // +0x1488
    u8 field1490;            // +0x1490
    u8 pad1491[0x13];
    u32 field14A0;            // +0x14A0
    u32 field14A4;            // +0x14A4
    u8 field14AC;            // +0x14AC
    u8 pad14AD[0x13];
    u32 field14BC;            // +0x14BC
    u32 field14C0;            // +0x14C0
    u8 field14C8;            // +0x14C8
    u8 pad14C9[0x13];
    u32 field14D8;            // +0x14D8
    u32 field14DC;            // +0x14DC
    u8 field14E4;            // +0x14E4
    u8 pad14E5[0x13];
    u32 field14F4;            // +0x14F4
    u32 field14F8;            // +0x14F8
    u8 field1500;            // +0x1500
    u8 pad1501[0x13];
    u32 field1510;            // +0x1510
    u32 field1514;            // +0x1514
    u8 field151C;            // +0x151C
    u8 pad151D[0x13];
    u32 field152C;            // +0x152C
    u32 field1530;            // +0x1530
    u8 field1538;            // +0x1538
    u8 pad1539[0x13];
    u32 field1548;            // +0x1548
    u32 field154C;            // +0x154C
    u8 field1554;            // +0x1554
    u8 pad1555[0x13];
    u32 field1564;            // +0x1564
    u32 field1568;            // +0x1568
    u32 field1570;            // +0x1570
    u32 field157C;            // +0x157C
    u32 field15AC;            // +0x15AC
    u32 field1620;            // +0x1620
    u32 field1624;            // +0x1624
    u32 field1628;            // +0x1628
    u32 field162C;            // +0x162C
    u32 field1630;            // +0x1630
    u32 field1634;            // +0x1634
    u32 field1638;            // +0x1638
    u32 field163C;            // +0x163C
    u32 field1640;            // +0x1640
};

// 0x008026F0 - constructor (object at [ebp+8], EDI). Returns the object.
PimplBigObject *PimplBigObjectCtor(PimplBigObject *self);

// 0x00738F00 - sub-object setup called with 0x1571 in EAX.
void Sub738F00(u32 value);
// 0x004018A0 - call with its receiver from [0x00EC29FC].
void Sub4018A0(void *receiver);
// 0x00854810 - local-object constructor: receiver ECX, pointer argument EDX,
// one stack argument.
void Sub854810(void *self, void *arg, u32 zero);
// 0x00854600 - follow-up call; its receiver is whatever 0x00854810 left in
// ECX (not established).
void Sub854600();

} // namespace mkdx
