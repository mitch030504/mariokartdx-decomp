// pimpl_cont2.cpp - see include/mkdx/core/pimpl_cont2.h.
#include <cstring>
#include "mkdx/core/pimpl_cont2.h"
namespace mkdx {
// 0x004DCB60 - push one record into pool A. The owner is [ebp+8], the value
// [ebp+0xC]. The record is field28 + field38*0x60; when the pool is full
// (field3C == field2C) only the span and the bind run, otherwise the record is
// cleared first. field38 is a ring index (wraps at field2C), field3C counts
// used records. Binder at +0x54, host at +0x08.
// @lift 004DCB60
// @this ebx   (ebx = [ebp+8] at entry; the value is at [ebp+0xC])
// @class PimplPoolOwner
// @branches 4
// @indirect 0
// @extra 0x54 (binder object, only taken by lea)
void PimplPoolPushA(u32 owner, u32 value)
{
    PimplPoolOwner *self = (PimplPoolOwner *)(uintptr_t)owner;
    PimplPoolRecord *record =
        (PimplPoolRecord *)(uintptr_t)(self->field28 + self->field38 * 0x60);
    u32 count = self->field3C;                            // +0x3C
    self->field18 = 0;                                   // +0x18
    if (count == self->field2C) {                         // +0x2C
        u32 n = self->field30 * self->field38;            // +0x30
        record->f38 = n;
        record->f40 = n;
        record->f3C = n + self->field30;
        record->f44 = 0;
        record->f48 = 0;
        PimplBindA(self->field08, &self->field54, record);  // 0x005DA3E0
        record->f34 = value;                             // [ebp+0xC]
    } else if (record != nullptr) {
        record->f00 = 0;                                 // +0x00 (float store)
        record->f04 = 0;
        record->f08 = 0;
        record->f1C = 0;
        record->f24 = 0;                                 // float store
        record->f20 = 0;
        record->f28 = 0;                                 // float store
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
        u32 n = self->field30 * self->field38;
        u32 m = n + self->field30;
        record->f38 = n;
        record->f3C = m;
        record->f40 = n;
        record->f44 = 0;
        record->f48 = 0;
        record->f4C = 0;
        record->f50 = 0;
        record->f54 = 0;
        record->f58 = 0;
        record->f5C = 0;
        record->f5E = 0;
        PimplBindA(self->field08, &self->field54, record);  // 0x005DA3E0
        record->f34 = value;
    }
    u32 max = self->field2C;                              // +0x2C
    self->field38 += 1;                                  // +0x38
    if (!((s32)max > (s32)self->field38))
        self->field38 = 0;
    u32 used = self->field3C;                             // +0x3C
    self->field18 = 0;                                   // +0x18
    if ((s32)used < (s32)max)
        self->field3C = used + 1;
}
// 0x004DCD00 - push one record into pool B; same shape with the record span
// taken from +0x34, binder at +0x58, capacity/used at +0x30/+0x40 and the
// byte flag at +0x1C.
// @lift 004DCD00
// @this ebx   (ebx = [ebp+8] at entry; the value is at [ebp+0xC])
// @class PimplPoolOwner
// @branches 4
// @indirect 0
// @extra 0x58 (binder object, only taken by lea)
void PimplPoolPushB(u32 owner, u32 value)
{
    PimplPoolOwner *self = (PimplPoolOwner *)(uintptr_t)owner;
    PimplPoolRecord *record =
        (PimplPoolRecord *)(uintptr_t)(self->field2C + self->field3C * 0x60);
    u32 count = self->field40;                            // +0x40
    self->field1C = 0;                                   // +0x1C
    if (count == self->field30) {                         // +0x30
        u32 n = self->field34 * self->field3C;            // +0x34
        record->f38 = n;
        record->f40 = n;
        record->f3C = n + self->field34;
        record->f44 = 0;
        record->f48 = 0;
        PimplBindA(self->field08, &self->field58, record);  // 0x005DA3E0
        record->f34 = value;
    } else if (record != nullptr) {
        record->f00 = 0;
        record->f04 = 0;
        record->f08 = 0;
        record->f1C = 0;
        record->f24 = 0;
        record->f20 = 0;
        record->f28 = 0;
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
        u32 n = self->field34 * self->field3C;
        u32 m = n + self->field34;
        record->f38 = n;
        record->f3C = m;
        record->f40 = n;
        record->f44 = 0;
        record->f48 = 0;
        record->f4C = 0;
        record->f50 = 0;
        record->f54 = 0;
        record->f58 = 0;
        record->f5C = 0;
        record->f5E = 0;
        PimplBindA(self->field08, &self->field58, record);  // 0x005DA3E0
        record->f34 = value;
    }
    u32 max = self->field30;
    self->field3C += 1;
    if (!((s32)max > (s32)self->field3C))
        self->field3C = 0;
    u32 used = self->field40;
    self->field1C = 0;
    if ((s32)used < (s32)max)
        self->field40 = used + 1;
}
// 0x004DCDE0 - push one record into pool C; record base +0x38, record span
// +0x40, capacity/used at +0x3C/+0x4C, ring index +0x48, byte flag +0x28,
// binder at +0x64.
// @lift 004DCDE0
// @this ebx   (ebx = [ebp+8] at entry; the value is at [ebp+0xC])
// @class PimplPoolOwner
// @branches 4
// @indirect 0
// @extra 0x64 (binder object, only taken by lea)
void PimplPoolPushC(u32 owner, u32 value)
{
    PimplPoolOwner *self = (PimplPoolOwner *)(uintptr_t)owner;
    PimplPoolRecord *record =
        (PimplPoolRecord *)(uintptr_t)(self->field38 + self->field48 * 0x60);
    u32 count = self->field4C;                            // +0x4C
    self->field28 = 0;                                   // +0x28
    if (count == self->field3C) {                         // +0x3C
        u32 n = self->field40 * self->field48;            // +0x40
        record->f38 = n;
        record->f40 = n;
        record->f3C = n + self->field40;
        record->f44 = 0;
        record->f48 = 0;
        PimplBindB(self->field08, &self->field64, record);  // 0x005DA530
        record->f34 = value;
    } else if (record != nullptr) {
        record->f00 = 0;
        record->f04 = 0;
        record->f08 = 0;
        record->f1C = 0;
        record->f24 = 0;
        record->f20 = 0;
        record->f28 = 0;
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
        u32 n = self->field40 * self->field48;
        u32 m = n + self->field40;
        record->f38 = n;
        record->f3C = m;
        record->f40 = n;
        record->f44 = 0;
        record->f48 = 0;
        record->f4C = 0;
        record->f50 = 0;
        record->f54 = 0;
        record->f58 = 0;
        record->f5C = 0;
        record->f5E = 0;
        PimplBindB(self->field08, &self->field64, record);  // 0x005DA530
        record->f34 = value;
    }
    u32 max = self->field3C;
    self->field48 += 1;
    if (!((s32)max > (s32)self->field48))
        self->field48 = 0;
    u32 used = self->field4C;
    self->field28 = 0;
    if ((s32)used < (s32)max)
        self->field4C = used + 1;
}
// 0x005F5040 - constructor body of the 0x690-byte object with vtable
// 0x009B4EBC: thread base init, lock at +0x68C, four buffers cleared
// (+0x14 and +0x300: 0x2EC bytes; +0x5EC and +0x634: 0x48), then the four
// counters +0x67C..+0x688. Returns the object.
// @lift 005F5040
// @this edi   (edi = [ebp+8] at entry)
// @class PimplPoolOwner
// @branches 0
// @indirect 0
void PimplObjectCtorA(PimplPoolOwner *self)
{
    ThreadObjectInit(self);                         // 0x00853610
    *(u32 *)self = 0x009B4EBC;                       // +0x00 vtable
    LockInit((u8 *)self + 0x68C);                    // 0x0084BCC0
    Memset((u8 *)self + 0x14, 0, 0x2EC);             // 0x008C6F7E
    Memset((u8 *)self + 0x300, 0, 0x2EC);
    Memset((u8 *)self + 0x5EC, 0, 0x48);
    Memset((u8 *)self + 0x634, 0, 0x48);
    self->field67C = 0;                             // +0x67C
    self->field680 = 0x3C;                          // +0x680
    self->field684 = 0;                             // +0x684
    self->field688 = 0;                             // +0x688
}
// 0x005F5390 - under the +0x690 lock: copy 0xBB dwords +0x14 -> +0x300 and
// 0x12 dwords +0x634 -> +0x5EC (rep movsd, direction flag clear), then release.
// @lift 005F5390
// @this ebx   (ebx = [ebp+8] at entry)
// @class PimplPoolOwner
// @branches 0
// @indirect 2
void PimplObjectCopy(PimplPoolOwner *self)
{
    g_iat9431C0((void *)(uintptr_t)self->field690, -1);                 // [0x009431C0]
    std::memcpy((u8 *)self + 0x300, (u8 *)self + 0x14, 0xBB * 4);
    std::memcpy((u8 *)self + 0x5EC, (u8 *)self + 0x634, 0x12 * 4);
    g_iat943180((void *)(uintptr_t)self->field690);                     // [0x00943180]
}
// 0x005F5C30 - flush: under the +0x70 lock, publish the pending fields
// (+0x5E/+0x62/+0x66/+0x5A) into +0x50/+0x54/+0x58/+0x68; when the object at
// [0x00EC3728] has a non-null first dword, copy it through 0x005F5390; then
// release the lock. Object arrives in ESI.
// @lift 005F5C30
// @this esi
// @class PimplPoolOwner
// @branches 1
// @indirect 2
void PimplObjectFlush(PimplPoolOwner *self)
{
    g_iat9431C0((void *)(uintptr_t)self->field70, -1);   // [0x009431C0]
    self->field50 = self->field5E;                       // +0x50
    self->field54 = self->field62;                       // +0x54
    *(u16 *)&self->field58 = (u16)self->field66;         // +0x58
    self->field68 = self->field5A;                       // +0x68
    void *owner = *(void **)0x00EC3728;                  // singleton, identity not established
    if (owner != nullptr)
        PimplObjectCopy((PimplPoolOwner *)owner);        // 0x005F5390
    g_iat943180((void *)(uintptr_t)self->field70);       // [0x00943180]
}
// 0x00820730 - teardown of the PimplObjectA task: installs 0x00A0F7D0,
// runs the sub-init 0x008208B0, installs the clTaskBase vtable 0x00A101D0
// and unlinks the object from the task manager's per-type list
// ([0x00EC3740]+0x08, 0xC-byte entries indexed by +0x04) fixing the
// neighbours at +0x0C / +0x10. Object in ECX.
// @lift 00820730
// @this esi   (esi = ecx at entry)
// @class PimplTaskObject
// @branches 4
// @indirect 0
void PimplObjectTeardownA(PimplTaskObject *self)
{
    *(u32 *)self = 0x00A0F7D0;                       // +0x00 vtable
    PimplASubInit(self);                            // 0x008208B0
    u32 index = self->field04;                       // +0x04
    clTaskManager *manager = (clTaskManager *)(uintptr_t)g_taskManager; // 0x00EC3740 (declared as u32 in this TU)
    *(u32 *)self = 0x00A101D0;                       // clTaskBase vtable
    u32 *list = *(u32 **)((u8 *)manager + 8);
    u32 *slot = list + index * 3;
    if (slot[0] == (u32)(uintptr_t)self)
        slot[0] = self->field10;                     // +0x10
    if (slot[1] == (u32)(uintptr_t)self)
        slot[1] = self->field0C;                     // +0x0C
    if (self->field0C != 0)
        *(u32 *)(uintptr_t)(self->field0C + 0x10) = self->field10;
    if (self->field10 != 0)
        *(u32 *)(uintptr_t)(self->field10 + 0x0C) = self->field0C;
}
// 0x00821630 - the same teardown for PimplObjectB (vtable 0x00A0F824,
// sub-init 0x00821940). Object in ECX.
// @lift 00821630
// @this esi   (esi = ecx at entry)
// @class PimplTaskObject
// @branches 4
// @indirect 0
void PimplObjectTeardownB(PimplTaskObject *self)
{
    *(u32 *)self = 0x00A0F824;                       // +0x00 vtable
    PimplBSubInit(self);                            // 0x00821940
    u32 index = self->field04;                       // +0x04
    clTaskManager *manager = (clTaskManager *)(uintptr_t)g_taskManager; // 0x00EC3740 (declared as u32 in this TU)
    *(u32 *)self = 0x00A101D0;                       // clTaskBase vtable
    u32 *list = *(u32 **)((u8 *)manager + 8);
    u32 *slot = list + index * 3;
    if (slot[0] == (u32)(uintptr_t)self)
        slot[0] = self->field10;                     // +0x10
    if (slot[1] == (u32)(uintptr_t)self)
        slot[1] = self->field0C;                     // +0x0C
    if (self->field0C != 0)
        *(u32 *)(uintptr_t)(self->field0C + 0x10) = self->field10;
    if (self->field10 != 0)
        *(u32 *)(uintptr_t)(self->field10 + 0x0C) = self->field0C;
}
// 0x005DF750 - camera parameter solve: returns immediately when the +0x7C
// flag is set; otherwise fills the 4 dwords at `out` (EAX):
//   +0x08 = +0x94 * +0x88, +0x04 = 0, +0x0C = 0,
//   +0x10 = (+0x88 / +0x8C) + [0x00A17A70],
//   +0x00 = 1.0 - +0x10 when +0x88 < +0x8C, else 0.
// Parameters in EDX, output in EAX (no stack arguments).
// @lift 005DF750
// @this edx
// @class PimplCameraParams
// @branches 2
// @indirect 0
void CameraParamsCompute(PimplCameraParams *params, PimplCameraOut *out)
{
    if (params->field7C != 0)                        // +0x7C
        return;
    out->o08 = params->field94 * params->field88;    // +0x08
    out->o04 = 0;                                   // +0x04
    out->o0C = 0;                                   // +0x0C
    float value = (float)(1.0 / (double)params->field8C) * (float)params->field88 +
                  (float)*(double *)0x00A17A70;
    out->o10 = (u32)value;                           // +0x10
    if (params->field88 < params->field8C)
        out->o00 = (u32)(1.0f - value);              // +0x00
    else
        out->o00 = 0;
}
}
