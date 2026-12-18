// ---------------------------------------------------------------------------
// pimpl_cont2.h - continuation of the `Pimpl` group.
//
// pimpl.h (batch) declares the pimpl-style objects whose vtables are
// 0x00A0F7D0 / 0x00A0F824 / 0x009BA930 / 0x009B4EBC and the four deleting
// destructors. This continuation adds the pool managers behind the two
// 0x005F5xxx objects and their slot-push helpers.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/pimpl.h"

namespace mkdx {

// Pool owner reached as the [ebp+8] argument of 0x004DCB60 / 0x004DCD00 /
// 0x004DCDE0 (three parallel pools in one object).
class PimplPoolOwner {
public:
    u32 field08;               // +0x08  binder host
    u32 field18;               // +0x18  byte flag of pool A
    u32 field1C;               // +0x1C  byte flag of pool B
    u8 pad20[8];
    u32 field28;               // +0x28  pool A records
    u32 field2C;               // +0x2C  pool A capacity
    u32 field30;               // +0x30  pool A stride
    u32 field34;               // +0x34  pool B stride
    u32 field38;               // +0x38  pool A index
    u32 field3C;               // +0x3C  pool A used
    u32 field40;               // +0x40  pool B used
    u8 pad44[4];
    u32 field48;               // +0x48  pool C index
    u32 field4C;               // +0x4C  pool C used
    u8 pad50[4];
    u32 field54;               // +0x54  binder A (only taken by lea)
    u32 field58;               // +0x58  binder B (only taken by lea)
    u8 pad5C[8];
    u32 field50;              // +0x50
    u32 field5A;              // +0x5A
    u32 field5E;              // +0x5E
    u32 field62;              // +0x62
    u32 field66;              // +0x66
    u32 field68;              // +0x68
    u32 field64;               // +0x64  binder C (only taken by lea)
    u32 field70;              // +0x70  lock of 0x005F5C30
    u8 pad68[0x614];
    u32 field67C;              // +0x67C
    u32 field680;              // +0x680
    u32 field684;              // +0x684
    u32 field688;              // +0x688
    u32 field690;              // +0x690 lock
};

// One 0x60-byte pool record written by the three slot-push helpers.
class PimplPoolRecord {
public:
    float f00;                 // +0x00 (float)
    u32 f04;                   // +0x04
    u32 f08;                   // +0x08
    u32 f0C;                   // +0x0C
    u32 f10;                   // +0x10
    u32 f14;                   // +0x14
    u32 f18;                   // +0x18
    u32 f1C;                   // +0x1C
    u32 f20;                   // +0x20
    float f24;                 // +0x24 (float)
    float f28;                 // +0x28 (float)
    u16 f2C;                   // +0x2C
    u8 f2CByte;                // +0x2C (byte view used by the binder)
    u8 f2D;                    // +0x2D
    u8 f2E;                    // +0x2E
    u8 pad2F[1];
    u32 f30;                   // +0x30
    u32 f34;                   // +0x34
    u32 f38;                   // +0x38
    u32 f3C;                   // +0x3C
    u32 f40;                   // +0x40
    u32 f44;                   // +0x44
    u32 f48;                   // +0x48
    u32 f4C;                   // +0x4C
    u32 f50;                   // +0x50
    u32 f54;                   // +0x54
    u32 f58;                   // +0x58
    u16 f5C;                   // +0x5C
    u8 f5E;                    // +0x5E
};

// Pool push helpers (each pushes one record into its pool and advances the
// ring). Object at [ebp+8], value at [ebp+0xC] (and the forwarded stack
// argument for the two-argument ones).
void PimplPoolPushA(u32 owner, u32 value);  // 0x004DCB60
void PimplPoolPushB(u32 owner, u32 value);  // 0x004DCD00
void PimplPoolPushC(u32 owner, u32 value);  // 0x004DCDE0

// Lock helpers (IAT slots, function pointers, not code).
extern void (*g_iat9431C0)(void *lock, int timeout);   // 0x009431C0
extern void (*g_iat943180)(void *lock);                // 0x00943180
// 0x00853610 - thread base vtable init (batch: thread.cpp ThreadSync ctor).
void ThreadObjectInit(void *self);

// 0x005DA3E0 - binds one pool record to its owner (host in ESI, binder in
// ECX, record on the stack).
void PimplBindA(u32 host, void *binder, PimplPoolRecord *record);
// 0x005DA530 - same for the pool C owner.
void PimplBindB(u32 host, void *binder, PimplPoolRecord *record);

// 0x005F5040 - constructor body of the 0x690-byte object (vtable 0x009B4EBC):
// two 0x2EC-byte and two 0x48-byte buffers cleared, lock at +0x68C, four
// counters at +0x67C..+0x688.
void PimplObjectCtorA(PimplPoolOwner *self);

// 0x005F5390 - copies 0xBB dwords from +0x14 to +0x300 and 0x12 dwords from
// +0x634 to +0x5EC under the +0x690 lock.
void PimplObjectCopy(PimplPoolOwner *self);

// 0x005F5C30 - flush: under the +0x70 lock copies the pending fields
// (+0x5E/+0x62/+0x66/+0x5A) to +0x50/+0x54/+0x58/+0x68, then, when the
// object at [0x00EC3728] has a non-null first dword, copies it with
// 0x005F5390, and releases the lock.
void PimplObjectFlush(PimplPoolOwner *self);

// Task-manager list view of the pimpl objects (vtable -> clTaskBase
// 0x00A101D0): +0x04 list index, +0x0C previous, +0x10 next.
class PimplTaskObject {
public:
    u8 pad00[4];
    u32 field04;               // +0x04
    u8 pad08[4];
    u32 field0C;               // +0x0C
    u32 field10;               // +0x10
};

// 0x00820730 / 0x00821630 - teardown of the two pimpl task objects: install
// the 0x00A0F7D0 / 0x00A0F824 vtable, run the sub-init (0x008208B0 /
// 0x00821940), install the clTaskBase vtable 0x00A101D0 and unlink the object
// from the task manager's per-type list.
void PimplObjectTeardownA(PimplTaskObject *self);   // 0x00820730 (object in ECX)
void PimplObjectTeardownB(PimplTaskObject *self);   // 0x00821630 (object in ECX)
void PimplASubInit(void *self);                     // 0x008208B0
void PimplBSubInit(void *self);                     // 0x00821940

// 0x005DF750 - camera parameter solve: reads the 0x7C flag and the
// +0x88/+0x8C/+0x94 values of `params` (EDX) and fills the 4 dwords at
// `out` (EAX): +8 = +0x94 * +0x88, +4 = 0, +0xC = 0,
// +0x10 = +0x88 / +0x8C + [0x00A17A70], +0 = 1.0 - that when +0x88 < +0x8C
// else 0.
class PimplCameraParams {
public:
    u8 pad00[0x7C];
    u32 field7C;               // +0x7C
    u8 pad80[8];
    u32 field88;               // +0x88
    u32 field8C;               // +0x8C
    u32 field90[1];
    u32 field94;               // +0x94
};
class PimplCameraOut {
public:
    u32 o00;                   // +0x00
    u32 o04;                   // +0x04
    u32 o08;                   // +0x08
    u32 o0C;                   // +0x0C
    u32 o10;                   // +0x10
};
void CameraParamsCompute(PimplCameraParams *params, PimplCameraOut *out);

} // namespace mkdx
