// update_info_cont2.cpp - see include/mkdx/core/update_info_cont2.h.
#include "mkdx/core/update_info_cont2.h"
#include "mkdx/core/clAbnmlHandleVirus.h"   // g_abnormalState (0x00EC2A08)
namespace mkdx {
// Saturating byte clamp used by the YUY2 -> RGB conversion.
static u8 Clamp8(s32 value)
{
    if (value < 0)
        return 0;
    if (value > 0xFF)
        return 0xFF;
    return (u8)value;
}
// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
// 0x004BF2E0 - constructor body of the draw-node list object: installs the
// 0x009B41E8 vtable, makes the +0x08 list head point at itself (+0x0C/+0x10
// are the two links), zeroes the counters and fills the +0x18..+0xE4 float
// parameter block (1.0 on the diagonal entries, 0 elsewhere; +0x1C is the
// integer 0x10000 and +0x20 a byte flag). Called with the object in EAX.
// @lift 004BF2E0
// @this eax
// @class UpdateInfoObjectFull
// @branches 0
// @indirect 0
void UpdateInfoObjectFull::ConstructParams()
{
    *(void **)this = (void *)0x009B41E8;  // +0x00
    field08 = 0;                            // +0x08
    field14 = 0;                            // +0x14
    *(u32 *)field04 = 0;                    // +0x04
    field10 = (u32)(uintptr_t)&field08;      // +0x10
    field0C = (u32)(uintptr_t)&field10;      // +0x0C

    // +0x18..+0xE4 float block. The lift stores every dword one by one; the
    // individual zero / one stores are folded into two loops here. 1.0 sits at
    // 0x18 0x24 0x38 0x4C 0x60 0x64 0x78 0x8C 0xA0 0xA4 0xB8 0xCC 0xE0 0xE4.
    float *f = (float *)((u8 *)this + 0x18);
    for (int i = 0; i < 52; i++)
        f[i] = 0.0f;                        // +0x18..+0xE4
    const int ones[] = {0, 3, 8, 13, 18, 19, 24, 29, 34, 35, 40, 45, 50, 51};
    for (int i : ones)
        f[i] = 1.0f;
    field1C = 0x10000;                      // +0x1C
    field20 = 0;                           // +0x20
}
// ---------------------------------------------------------------------------
// Slot pool: one producer per binder
// ---------------------------------------------------------------------------
// 0x004DCAB0 - push one value into the slot pool and bind the record with
// 0x005D5190. The object arrives in EDI. Ring index +0xA0 selects the 0x34-byte
// record (pool +0xA8) and the 4-byte reference (array +0xAC); the record is
// cleared when the pool is not full (+0xA4 != +0x9C) and the byte +0x98 is
// reset; the index wraps at the +0x9C maximum and +0xA4 counts used slots.
// @lift 004DCAB0
// @this edi
// @class UpdateInfoObjectFull
// @branches 4
// @indirect 0
// @delegated 0x04 (entry pointer at +0x04; the base class names the same dword field04)
// @extra 0xE4 (binder object, taken by lea)
void UpdateInfoObjectFull::PushSlotA(u32 value)
{
    u32 index = fieldA0;                                     // +0xA0
    UpdateSlotRecord *record =
        (UpdateSlotRecord *)(uintptr_t)(fieldA8 + index * 0x34);  // +0xA8
    u32 *ref = (u32 *)(uintptr_t)(fieldAC + index * 4);       // +0xAC
    field98 = 0;                                             // +0x98
    if (fieldA4 != field9C && record != nullptr) {            // +0xA4 +0x9C
        record->f04 = 0;                                     // +0x04
        record->f00 = 0;                                     // +0x00 (float store)
        record->f08 = 0;                                     // +0x08
        record->f24 = 0;                                     // +0x24 (float store)
        record->f1C = 0;                                     // +0x1C
        record->f28 = 0;                                     // +0x28 (float store)
        record->f20 = 0;                                     // +0x20
        record->f2C = 0;                                     // +0x2C
        record->f2E = 0;                                     // +0x2E
        record->f30 = 0;                                     // +0x30
    }
    UpdateSlotBind0((void *)&fieldE4,
                    (UpdateInfoEntry *)(uintptr_t)*(u32 *)field04, record);  // 0x005D5190
    *ref = value;                                            // [ebp+8]
    u32 max = field9C;                                       // +0x9C
    fieldA0 += 1;                                            // +0xA0
    if (!(max > fieldA0))
        fieldA0 = 0;
    if (fieldA4 < max)                                       // signed
        fieldA4 += 1;                                        // +0xA4
}
// 0x004DCFC0 - same producer, binder 0x005D52E0.
// @lift 004DCFC0
// @this edi
// @class UpdateInfoObjectFull
// @branches 4
// @indirect 0
// @delegated 0x04 (entry pointer at +0x04; the base class names the same dword field04)
// @extra 0xE4 (binder object, taken by lea)
void UpdateInfoObjectFull::PushSlotB(u32 value)
{
    u32 index = fieldA0;
    UpdateSlotRecord *record =
        (UpdateSlotRecord *)(uintptr_t)(fieldA8 + index * 0x34);
    u32 *ref = (u32 *)(uintptr_t)(fieldAC + index * 4);
    field98 = 0;
    if (fieldA4 != field9C && record != nullptr) {
        record->f04 = 0;
        record->f00 = 0;
        record->f08 = 0;
        record->f24 = 0;
        record->f1C = 0;
        record->f28 = 0;
        record->f20 = 0;
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
    }
    UpdateSlotBindA((UpdateSlotBinder *)&fieldE4, (UpdateInfoEntry *)(uintptr_t)*(u32 *)field04, record);
    *ref = value;
    u32 max = field9C;
    fieldA0 += 1;
    if (!(max > fieldA0))
        fieldA0 = 0;
    if (fieldA4 < max)
        fieldA4 += 1;
}
// 0x004DD200 - same producer, binder 0x005D5430.
// @lift 004DD200
// @this edi
// @class UpdateInfoObjectFull
// @branches 4
// @indirect 0
// @extra 0xE4 (binder object, taken by lea)
void UpdateInfoObjectFull::PushSlotC(u32 value)
{
    u32 index = fieldA0;
    UpdateSlotRecord *record =
        (UpdateSlotRecord *)(uintptr_t)(fieldA8 + index * 0x34);
    u32 *ref = (u32 *)(uintptr_t)(fieldAC + index * 4);
    field98 = 0;
    if (fieldA4 != field9C && record != nullptr) {
        record->f04 = 0;
        record->f00 = 0;
        record->f08 = 0;
        record->f24 = 0;
        record->f1C = 0;
        record->f28 = 0;
        record->f20 = 0;
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
    }
    UpdateSlotBindB((UpdateSlotBinder *)&fieldE4, (UpdateInfoEntry *)(uintptr_t)*(u32 *)field04, record);
    *ref = value;
    u32 max = field9C;
    fieldA0 += 1;
    if (!(max > fieldA0))
        fieldA0 = 0;
    if (fieldA4 < max)
        fieldA4 += 1;
}
// 0x004DD2B0 - same producer, binder 0x005D5580.
// @lift 004DD2B0
// @this edi
// @class UpdateInfoObjectFull
// @branches 4
// @indirect 0
// @extra 0xE4 (binder object, taken by lea)
void UpdateInfoObjectFull::PushSlotD(u32 value)
{
    u32 index = fieldA0;
    UpdateSlotRecord *record =
        (UpdateSlotRecord *)(uintptr_t)(fieldA8 + index * 0x34);
    u32 *ref = (u32 *)(uintptr_t)(fieldAC + index * 4);
    field98 = 0;
    if (fieldA4 != field9C && record != nullptr) {
        record->f04 = 0;
        record->f00 = 0;
        record->f08 = 0;
        record->f24 = 0;
        record->f1C = 0;
        record->f28 = 0;
        record->f20 = 0;
        record->f2C = 0;
        record->f2E = 0;
        record->f30 = 0;
    }
    UpdateSlotBindC((UpdateSlotBinder *)&fieldE4, (UpdateInfoEntry *)(uintptr_t)*(u32 *)field04, record);
    *ref = value;
    u32 max = field9C;
    fieldA0 += 1;
    if (!(max > fieldA0))
        fieldA0 = 0;
    if (fieldA4 < max)
        fieldA4 += 1;
}
// 0x004DCC40 - two-argument producer on the "CSV" pool at +0xC0..+0xD4: the
// record index +0xD0 selects a 0x30-byte record in the array at +0xC0; the
// record is initialised from the +0xC4/+0xC8 fields, the +0xB0 byte is
// cleared, the value is stored in the +0xD4-indexed reference array and the
// index is advanced/wrapped like the other producers. Object in ECX.
// @lift 004DCC40
// @this ecx
// @class UpdateInfoObjectFull
// @branches 4
// @indirect 0
void UpdateInfoObjectFull::PushSlot2(u32 value)
{
    u32 index = fieldD0;                                    // +0xD0
    u32 stride = fieldC8;                                   // +0xC8
    u32 base = fieldC0;                                     // +0xC0
    UpdateSlotRecord *record = (UpdateSlotRecord *)(uintptr_t)(base + index * 0x30);
    fieldB0 = 0;                                           // +0xB0
    if (fieldD4 == fieldC4) {                               // +0xD4 +0xC4
        u32 n = stride * index;
        record->f08 = n;                                    // +0x08
        record->f10 = n;                                    // +0x10
        record->f0C = n + stride;                           // +0x0C
    } else if (record != nullptr) {
        u32 n = stride * index;
        record->f08 = n;
        record->f0C = n + stride;
        record->f10 = n;
        record->f1C = 0;
        record->f20 = 0;
        record->f24 = 0;
        record->f28 = 0;
        record->f2C = 0;
        record->f2E = 0;
    }
    if (fieldD4 == fieldC4 || record != nullptr) {
        record->f18 = 0;                                    // L_004DCCB4
        record->f14 = 0;
    }
    // No null check here in the original: a null record would fault.
    record->f04 = value;                                   // [ebp+8]
    record->f00 = 1;
    u32 max = fieldC4;                                     // +0xC4
    fieldD0 += 1;                                          // +0xD0
    if (!(max > fieldD0))
        fieldD0 = 0;
    fieldB0 = 0;                                           // +0xB0
    if (fieldD4 < max)                                     // +0xD4 signed
        fieldD4 += 1;
}
// ---------------------------------------------------------------------------
// Slot binders (entry in ESI, slot at [ebp+8])
// ---------------------------------------------------------------------------
// 0x005D52E0 - fills one slot record from the entry: +0x2E from the entry's
// +0x4C byte, +0x2C from bit 0 of +0x0C, then two (begin, end) span pairs
// (+0x44/+0x48 and +0x3C/+0x40) are turned into normalised 16.16 ratios with
// the binder's state block (four rotating words) and written as 0x1C / 0x20,
// with 0x24 = 1.0f and 0x28 = 1/((float)+0x1C * [0xA178F8]).
// 0x005DA760 finishes the entry; when the entry's +0x80 is 1 the slot's
// +0x18/+0x14 are reset from the entry's +0xA8.
// Real convention: entry in ESI, slot at [ebp+8], binder state in ECX.
// @lift 005D52E0
// @this esi
// @class UpdateInfoEntry
// @branches 5
// @indirect 0
void UpdateSlotBindA(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot)
{
    slot->f2E = (u8)entry->field4C;                       // +0x2E
    slot->f2C = (u16)(entry->flag0C & 1);                 // +0x2C

    u32 begin = entry->field44;                           // +0x44
    u32 end = entry->field48;                             // +0x48
    u32 cursor = begin + end;
    u32 limit = begin - end;
    if (binder->flag10 != 0) {                            // [ecx+0x10]
        u32 hash = binder->state[0] ^ (binder->state[0] << 0xB);
        u32 last = binder->state[3];
        binder->state[0] = binder->state[1];
        binder->state[1] = binder->state[2];
        binder->state[2] = last;
        binder->state[3] = (((last >> 0xB) ^ hash) >> 8) ^ last ^ hash;
    }
    u32 ratio;
    if (cursor == limit) {
        ratio = cursor;
    } else {
        u32 divisor = cursor - limit;                     // 2 * end
        ratio = (binder->state[3] % divisor) + limit;
    }
    slot->f20 = 0;                                       // +0x20
    slot->f1C = (ratio > 0 ? ratio : 0) << 16;            // +0x1C

    u32 begin2 = entry->field3C;                          // +0x3C
    u32 end2 = entry->field40;                            // +0x40
    u32 cursor2 = begin2 + end2;
    u32 limit2 = begin2 - end2;
    u32 ratio2;
    if (cursor2 == limit2) {
        ratio2 = cursor2;
    } else {
        u32 divisor2 = cursor2 - limit2;
        ratio2 = (binder->state[3] % divisor2) + limit2;
    }
    slot->f24 = 0x3F800000;                               // +0x24 1.0f
    double denom = (double)(s32)slot->f1C * g_bindScale;
    slot->f28 = (u32)(float)(1.0 / denom);                // +0x28
    slot->f20 -= (ratio2 > 0 ? ratio2 : 0) << 16;         // +0x20
    UpdateSlotFinishA(entry, slot);                       // 0x005DA760
    if (entry->field80 == 1) {                            // +0x80
        slot->f18 = 0;                                  // +0x18
        slot->f14 = entry->fieldA8;                      // +0x14
    }
}
// 0x005D5430 - same binder shape as 0x005D52E0 with the entry spans at
// +0x48/+0x4C and +0x40/+0x44, entry byte +0x50, finish 0x005DA7E0 and the
// +0x98 / +0xC0 reset pair.
// @lift 005D5430
// @this esi
// @class UpdateInfoEntry
// @branches 5
// @indirect 0
void UpdateSlotBindB(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot)
{
    slot->f2E = (u8)entry->field50;                       // +0x2E
    slot->f2C = (u16)(entry->flag0C & 1);                 // +0x2C
    u32 begin = entry->field48;                           // +0x48
    u32 end = entry->field4C;                             // +0x4C
    u32 cursor = begin + end;
    u32 limit = begin - end;
    if (binder->flag10 != 0) {
        u32 hash = binder->state[0] ^ (binder->state[0] << 0xB);
        u32 last = binder->state[3];
        binder->state[0] = binder->state[1];
        binder->state[1] = binder->state[2];
        binder->state[2] = last;
        binder->state[3] = (((last >> 0xB) ^ hash) >> 8) ^ last ^ hash;
    }
    u32 ratio;
    if (cursor == limit) {
        ratio = cursor;
    } else {
        u32 divisor = cursor - limit;
        ratio = (binder->state[3] % divisor) + limit;
    }
    slot->f20 = 0;                                       // +0x20
    slot->f1C = (ratio > 0 ? ratio : 0) << 16;            // +0x1C

    u32 begin2 = entry->field40;                          // +0x40
    u32 end2 = entry->field44;                            // +0x44
    u32 cursor2 = begin2 + end2;
    u32 limit2 = begin2 - end2;
    u32 ratio2;
    if (cursor2 == limit2) {
        ratio2 = cursor2;
    } else {
        u32 divisor2 = cursor2 - limit2;
        ratio2 = (binder->state[3] % divisor2) + limit2;
    }
    slot->f24 = 0x3F800000;                               // +0x24 1.0f
    double denom = (double)(s32)slot->f1C * g_bindScale;
    slot->f28 = (u32)(float)(1.0 / denom);                // +0x28
    slot->f20 -= (ratio2 > 0 ? ratio2 : 0) << 16;         // +0x20
    UpdateSlotFinishB(entry, slot);                       // 0x005DA7E0
    if (entry->field98 == 1) {                            // +0x98
        slot->f18 = 0;
        slot->f14 = entry->fieldC0;                       // +0xC0
    }
}
// 0x005D5580 - same binder shape with the entry spans at +0x44/+0x48 and
// +0x3C/+0x40, entry byte +0x4C, finish 0x005DA860 and the +0xE8 / +0x110
// reset pair.
// @lift 005D5580
// @this esi
// @class UpdateInfoEntry
// @branches 5
// @indirect 0
void UpdateSlotBindC(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot)
{
    slot->f2E = (u8)entry->field4C;                       // +0x2E
    slot->f2C = (u16)(entry->flag0C & 1);                 // +0x2C
    u32 begin = entry->field44;                           // +0x44
    u32 end = entry->field48;                             // +0x48
    u32 cursor = begin + end;
    u32 limit = begin - end;
    if (binder->flag10 != 0) {
        u32 hash = binder->state[0] ^ (binder->state[0] << 0xB);
        u32 last = binder->state[3];
        binder->state[0] = binder->state[1];
        binder->state[1] = binder->state[2];
        binder->state[2] = last;
        binder->state[3] = (((last >> 0xB) ^ hash) >> 8) ^ last ^ hash;
    }
    u32 ratio;
    if (cursor == limit) {
        ratio = cursor;
    } else {
        u32 divisor = cursor - limit;
        ratio = (binder->state[3] % divisor) + limit;
    }
    slot->f20 = 0;                                       // +0x20
    slot->f1C = (ratio > 0 ? ratio : 0) << 16;            // +0x1C

    u32 begin2 = entry->field3C;                          // +0x3C
    u32 end2 = entry->field40;                            // +0x40
    u32 cursor2 = begin2 + end2;
    u32 limit2 = begin2 - end2;
    u32 ratio2;
    if (cursor2 == limit2) {
        ratio2 = cursor2;
    } else {
        u32 divisor2 = cursor2 - limit2;
        ratio2 = (binder->state[3] % divisor2) + limit2;
    }
    slot->f24 = 0x3F800000;                               // +0x24 1.0f
    double denom = (double)(s32)slot->f1C * g_bindScale;
    slot->f28 = (u32)(float)(1.0 / denom);                // +0x28
    slot->f20 -= (ratio2 > 0 ? ratio2 : 0) << 16;         // +0x20
    UpdateSlotFinishC(entry, slot);                       // 0x005DA860
    if (entry->fieldE8 == 1) {                            // +0xE8
        slot->f18 = 0;
        slot->f14 = entry->field110;                      // +0x110
    }
}
// 0x0076A6F0 - angle normaliser: keeps the angle when it is 1.0f or equal to
// [0x00992668], otherwise substitutes 1.0f, scales it by the two doubles at
// 0x00A17A00 / 0x00A177D8, converts with round-to-nearest (control word
// | 0xC00) and stores the low 16 bits at [ecx+0x130]. Object in ECX, angle at
// [ebp+8].
// @lift 0076A6F0
// @this ecx
// @class AbnormalStateFull
// @branches 2
// @indirect 0
void NormalizeAngle8_8(float angle)
{
    AbnormalStateFull *object = (AbnormalStateFull *)g_abnormalState;
    float value = angle;
    if (value != 1.0f && value != *(float *)0x00992668)
        value = 1.0f;
    double scaled = (double)value * *(double *)0x00A17A00;
    scaled = scaled * *(double *)0x00A177D8;
    u16 saved = GetFpuControlWord();
    SetFpuControlWord((u16)(saved | 0xC00));
    s32 fixed = (s32)scaled;                              // fistp (round nearest)
    SetFpuControlWord(saved);
    object->angle130 = (u16)fixed;                        // +0x130
}
// ---------------------------------------------------------------------------
// Element dispatch loops
// ---------------------------------------------------------------------------
// 0x004DCEC0 - walks the +0x94 element table (count +0x98, 2-byte span table
// at +0x0C, base +0x8C) and dispatches each element by the byte its first
// dword indexes at 0x004DCFA5 (jump table 0x004DCF84). Object in ESI, one
// stack argument forwarded to every case.
// @lift 004DCEC0
// @this esi
// @class UpdateInfoObjectFull
// @branches 11
// @indirect 0
// @extra 0x0C (2-byte span table, only taken by lea)
void UpdateInfoObjectFull::DispatchA(void *arg)
{
    if (field8C == 0)                                    // +0x8C
        return;
    if (field98 == 0)                                    // +0x98
        return;
    u32 value = (u32)(uintptr_t)arg;
    for (u32 i = 0; i < field98; i++) {                   // ebx
        void **list = *(void ***)((u8 *)(uintptr_t)field94 + 4);  // +0x94
        void *entry = list[i];
        u32 selector = *(u32 *)entry;
        u32 offset = (u32)(s32)*(s16 *)((u8 *)&field0C + i * 2) + field8C;
        switch (((u8 *)selector)[0x4DCFA5]) {
        case 0: PushSlotA(value); break;                  // 0x004DCAB0
        case 1: PimplSlot2(offset, value); break;         // 0x004DCD00
        case 2: PimplSlot2(offset, value); break;         // 0x004DCD00
        case 3: PimplSlot1(offset, value); break;         // 0x004DCB60
        case 4: PushSlot2(value); break;                  // 0x004DCC40
        case 5: PimplSlot2(offset, value); break;         // 0x004DCD00
        case 6: PimplSlot3(offset, value); break;         // 0x004DCDE0
        default: break;                                  // 0x004DCF6A
        }
    }
}
// 0x004DD070 - walks a 0xF8-stride array (first..last index) and dispatches
// each element through the same case table (0x004DD198 / byte table
// 0x004DD1CB) with the element offset in ECX. Object in EDX, two stack args.
// @lift 004DD070
// @this edx
// @class UpdateInfoObjectFull
// @branches 18
// @indirect 0
void UpdateInfoObjectFull::DispatchB(u32 first, u32 last)
{
    u32 *begin = (u32 *)(uintptr_t)(fieldC0 + first * 0xF8);   // +0xC0
    u32 *end = (u32 *)(uintptr_t)(fieldC0 + last * 0xF8);
    for (u32 *cursor = begin; cursor != end; cursor += 0xF8 / 4) {
        if (fieldCC == 0)                               // +0xCC
            continue;
        u32 *node = (u32 *)(uintptr_t)field04;           // +0x04 entry pointer
        u32 value = *(u32 *)((u8 *)node + 0x10);         // element field +0x10
        u32 span = value - 0x40;
        u32 count = 0x40;
        if ((s32)span < 0)
            count = value;
        if (count == 0)
            continue;
        u16 *cursorSpan = (u16 *)((u8 *)this + 0x18);    // +0x18 span table
        for (u32 i = 0; i < count; i++) {                // esi
            u32 *elem = *(u32 **)((u8 *)node + 0x14);    // node field +0x14
            u32 item = elem[i];
            u32 selector = *(u32 *)item;
            u32 offset = (u32)(s32)*(s16 *)cursorSpan + fieldCC;
            switch (((u8 *)selector)[0x4DD1CB]) {
            case 0: PushSlotA((u32)(uintptr_t)cursor); break;      // 0x004DCAB0
            case 1: PimplSlot2(offset, (u32)(uintptr_t)cursor); break;  // 0x004DCD00
            case 2: PimplSlot2(offset, (u32)(uintptr_t)cursor); break;  // 0x004DCD00
            case 3: PimplSlot1(offset, (u32)(uintptr_t)cursor); break;  // 0x004DCB60
            case 4: PushSlot2((u32)(uintptr_t)cursor); break;      // 0x004DCC40
            case 5: PimplSlot2(offset, (u32)(uintptr_t)cursor); break;  // 0x004DCD00
            case 6: PimplSlot3(offset, (u32)(uintptr_t)cursor); break;  // 0x004DCDE0
            case 7: DispatchA((void *)(uintptr_t)cursor); break;   // 0x004DCEC0
            case 8: PushSlotB((u32)(uintptr_t)cursor); break;      // 0x004DCFC0
            case 9: PushSlotC((u32)(uintptr_t)cursor); break;      // 0x004DD200
            case 10: PushSlotD((u32)(uintptr_t)cursor); break;     // 0x004DD2B0
            default: break;
            }
            cursorSpan++;
        }
    }
}
// 0x005E8D30 - same walk as 0x005E8300 over the same table but with a
// 3-case table (0x005E8D94 / byte table 0x005E8DA1). Object in ESI.
// @lift 005E8D30
// @this esi
// @class UpdateInfoObjectFull
// @branches 6
// @indirect 1
// @extra 0x0C (2-byte span table, only taken by lea)
void UpdateInfoObjectFull::DispatchE()
{
    if (field8C == 0)                                    // +0x8C
        return;
    if (field98 == 0)                                    // +0x98
        return;
    u16 *cursorSpan = (u16 *)&field0C;                    // +0x0C
    for (u32 i = 0; i < field98; i++) {
        void **list = *(void ***)((u8 *)(uintptr_t)field94 + 4);  // +0x94
        void *entry = list[i];
        u32 selector = *(u32 *)entry;
        u32 offset = (u32)(s32)*(s16 *)cursorSpan + field8C;
        switch (((u8 *)selector)[0x5E8DA1]) {
        case 0:
            DispatchF();                                 // 0x005E8FB0
            break;
        case 1: {
            void *object = (void *)(uintptr_t)offset;
            void **vt = *(void ***)object;
            ((void (*)(void *))vt[3])(object);            // vtable +0x0C
            break;
        }
        default:
            break;
        }
        cursorSpan++;
    }
}
// 0x005E8300 - walk with the 7-case table (0x005E83A4 / byte table
// 0x005E83C3): recursive 0x005E8FB0, one vtable+0xC dispatch and 0x005E8D30.
// Object in ESI, span table at +0x18, count from the entry at +0x04.
// @lift 005E8300
// @this esi
// @class UpdateInfoObjectFull
// @branches 11
// @indirect 1
// @extra 0x18 (2-byte span table, only taken by lea)
void UpdateInfoObjectFull::DispatchD(void *arg)
{
    if (fieldCC == 0)                                    // +0xCC
        return;
    u32 *node = (u32 *)(uintptr_t)field04;               // +0x04
    u32 value = *(u32 *)((u8 *)node + 0x10);
    u32 span = value - 0x40;
    u32 count = 0x40;
    if ((s32)span < 0)
        count = value;
    if (count == 0)
        return;
    u16 *cursorSpan = (u16 *)((u8 *)this + 0x18);        // +0x18
    for (u32 i = 0; i < count; i++) {
        u32 *elem = *(u32 **)((u8 *)node + 0x14);
        u32 item = elem[i];
        u32 selector = *(u32 *)item;
        u32 offset = (u32)(s32)*(s16 *)cursorSpan + fieldCC;
        switch (((u8 *)selector)[0x5E83C3]) {
        case 0: DispatchF(); break;                       // 0x005E8FB0
        case 1: {
            void *object = (void *)(uintptr_t)offset;
            void **vt = *(void ***)object;
            ((void (*)(void *))vt[3])(object);            // vtable +0x0C
            break;
        }
        case 2: DispatchE(); break;                       // 0x005E8D30
        case 3: DispatchF(); break;                       // 0x005E8FB0
        case 4: DispatchF(); break;                       // 0x005E8FB0
        case 5: DispatchF(); break;                       // 0x005E8FB0
        default: break;
        }
        cursorSpan++;
    }
    (void)arg;
}
// 0x005E8FB0 - same as 0x005E8300 with the tables at 0x005E9054 / 0x005E9073
// and the object in ECX (moved to ESI). Object in ESI after the prologue.
// @lift 005E8FB0
// @this esi
// @class UpdateInfoObjectFull
// @branches 11
// @indirect 1
// @extra 0x18 (2-byte span table, only taken by lea)
void UpdateInfoObjectFull::DispatchF()
{
    if (fieldCC == 0)                                    // +0xCC
        return;
    u32 *node = (u32 *)(uintptr_t)field04;               // +0x04
    u32 value = *(u32 *)((u8 *)node + 0x10);
    u32 span = value - 0x40;
    u32 count = 0x40;
    if ((s32)span < 0)
        count = value;
    if (count == 0)
        return;
    u16 *cursorSpan = (u16 *)((u8 *)this + 0x18);        // +0x18
    for (u32 i = 0; i < count; i++) {
        u32 *elem = *(u32 **)((u8 *)node + 0x14);
        u32 item = elem[i];
        u32 selector = *(u32 *)item;
        u32 offset = (u32)(s32)*(s16 *)cursorSpan + fieldCC;
        switch (((u8 *)selector)[0x5E9073]) {
        case 0: DispatchF(); break;                       // 0x005E8FB0
        case 1: {
            void *object = (void *)(uintptr_t)offset;
            void **vt = *(void ***)object;
            ((void (*)(void *))vt[3])(object);            // vtable +0x0C
            break;
        }
        case 2: DispatchE(); break;                       // 0x005E8D30
        case 3: DispatchF(); break;                       // 0x005E8FB0
        case 4: DispatchF(); break;                       // 0x005E8FB0
        case 5: DispatchF(); break;                       // 0x005E8FB0
        default: break;
        }
        cursorSpan++;
    }
}
// 0x004C6AA0 - the 0x164-stride variant of 0x004DD070: walks
// [object + 0xC0 + first*0x164 .. + last*0x164) and dispatches each element
// through the 12-case table (0x004C6BC8 / byte table 0x004C6BFB) with the
// element offset in ECX. Object in EDX, first index in EAX, last at [ebp+0xC].
// @lift 004C6AA0
// @this edx
// @class UpdateInfoObjectFull
// @branches 18
// @indirect 0
// @extra 0x18 (2-byte span table, only taken by lea)
void UpdateInfoObjectFull::DispatchC(u32 first, u32 last)
{
    u32 base = fieldC0;                                  // +0xC0
    u8 *begin = (u8 *)(uintptr_t)(base + first * 0x164);
    u8 *end = (u8 *)(uintptr_t)(base + last * 0x164);
    for (u8 *record = begin; record != end; record += 0x164) {
        if (fieldCC == 0)                               // +0xCC
            continue;
        u32 *node = (u32 *)(uintptr_t)field04;           // +0x04
        u32 value = *(u32 *)((u8 *)node + 0x10);
        u32 span = value - 0x40;
        u32 count = 0x40;
        if ((s32)span < 0)
            count = value;
        if (count == 0)
            continue;
        u16 *cursorSpan = (u16 *)((u8 *)this + 0x18);    // +0x18
        for (u32 i = 0; i < count; i++) {
            u32 *elem = *(u32 **)((u8 *)node + 0x14);
            u32 item = elem[i];
            u32 selector = *(u32 *)item;
            u32 offset = (u32)(s32)*(s16 *)cursorSpan + fieldCC;
            u32 rec = (u32)(uintptr_t)record;
            switch (((u8 *)selector)[0x4C6BFB]) {
            case 0: PushSlotA(rec); break;                 // 0x004DCAB0
            case 1: PimplSlot2(offset, rec); break;        // 0x004DCD00
            case 2: PimplSlot2(offset, rec); break;        // 0x004DCD00
            case 3: PimplSlot1(offset, rec); break;        // 0x004DCB60
            case 4: PushSlot2(rec); break;                 // 0x004DCC40
            case 5: PimplSlot2(offset, rec); break;        // 0x004DCD00
            case 6: PimplSlot3(offset, rec); break;        // 0x004DCDE0
            case 7: DispatchA((void *)(uintptr_t)rec); break;  // 0x004DCEC0
            case 8: PushSlotB(rec); break;                 // 0x004DCFC0
            case 9: PushSlotC(rec); break;                 // 0x004DD200
            case 10: PushSlotD(rec); break;                // 0x004DD2B0
            default: break;
            }
            cursorSpan++;
        }
    }
}
// 0x004C4210 - the 0xE4-stride walk. Two phases:
//   1. for every record in [object+0xC4 + first*0xE4 .. + last*0xE4), call
//      0x004C6C30(entry, &object->+0xE4, record, &cursor);
//   2. walk the entry list (count object+0x14, entry object+0x04) and dispatch
//      each element through the 8-case table (0x004C43C0 / byte table
//      0x004C43E3), advancing a running pointer by the per-case stride.
// Object at [ebp+8]; first index in EAX and at [ebp+0xC], last at [ebp+0x10].
// @lift 004C4210
// @this none (object at [ebp+8], index in EAX)
// @branches 18
// @indirect 0
void UpdateInfoObjectFull::WalkE4(u32 index1, u32 index2)
{
    u8 *begin = (u8 *)(uintptr_t)(fieldC4 + index1 * 0xE4);   // +0xC4
    u8 *end = (u8 *)(uintptr_t)(fieldC4 + index2 * 0xE4);
    u32 cursor = index2;
    for (u8 *record = begin; record != end; record += 0xE4) {
        UpdateRecordWalk((void *)(uintptr_t)field04, &fieldE4,
                         (u32)(uintptr_t)record, &cursor);    // 0x004C6C30
    }

    u32 count = field14;                                 // +0x14
    if (count == 0)
        return;
    u32 entry = field04;                                 // +0x04
    u32 value = *(u32 *)((u8 *)(uintptr_t)entry + 0x10);
    u32 span = value - 0x40;
    u32 innerCount = 0x40;
    if ((s32)span < 0)
        innerCount = value;
    u32 base = count * index1 + fieldD0;                  // +0xD0
    u32 outerCount = index2 - index1;
    if ((s32)outerCount <= 0)
        return;
    for (u32 outer = 0; outer < outerCount; outer++) {
        for (u32 i = 0; i < innerCount; i++) {
            u32 *elem = *(u32 **)((u8 *)(uintptr_t)entry + 0x14);
            u32 itemAddr = elem[i];
            u32 selector = *(u32 *)itemAddr;
            UpdateElementItem *item = (UpdateElementItem *)itemAddr;
            switch (((u8 *)selector)[0x4C43E3]) {
            case 0:
                UpdateProc0(base);                       // 0x005DBAE0
                base += 0x18;
                break;
            case 1:
                UpdateProc1(item, base);                 // 0x005DAEE0
                base += 0x58;
                break;
            case 2:
                UpdateProc2(base, &fieldE4);             // 0x004C83A0
                base += 0x4C;
                break;
            case 3:
                UpdateProc3(base);                       // 0x005DA940
                base += 0x38;
                break;
            case 4:
                *(float *)(uintptr_t)(base + 0x04) = 0.0f;
                *(float *)(uintptr_t)(base + 0x08) = 0.0f;
                *(float *)(uintptr_t)(base + 0x0C) = 0.0f;
                *(float *)(uintptr_t)(base + 0x10) = 1.0f;
                if (item->field3C == 0) {                 // +0x3C
                    base += 0x14;
                    *(float *)(uintptr_t)(base - 0x14) = item->f40;
                } else if (item->field3C == 1) {
                    float result = UpdateProc4(item,
                                               (void *)((u8 *)item + 0x44),
                                               0.0f);    // 0x004C3FD0
                    *(float *)(uintptr_t)base = result;
                    base += 0x14;
                } else {
                    base += 0x14;
                }
                break;
            case 5:
                UpdateProc5(base);                       // 0x005DAA70
                base += 0x78;
                break;
            case 6:
                UpdateProc6(&fieldE4, base);             // 0x005DB140
                base += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
// 0x005E7C30 - render-parameter build: takes the table at +0xC0, computes the
// element address from its +0x9C base and +0x94 index, stores it at +0x134,
// clears +0x138/+0x130, then runs the three dispatch passes (0x004C4210,
// 0x004C6AA0, 0x005E8300) and walks the +0xF8 sub-list: each node builds a
// local draw-node list (0x004BF2E0) that is populated by 0x004C2680 and
// released through 0x004C1F70. Object in EDI.
// @lift 005E7C30
// @this edi
// @class UpdateInfoObjectFull
// @branches 3
// @indirect 0
void UpdateInfoObjectFull::BuildRenderParams(void *arg)
{
    UpdateInfoTable *table = (UpdateInfoTable *)(uintptr_t)fieldC0;   // +0xC0
    UpdateInfoTable *sub = (UpdateInfoTable *)(uintptr_t)table->tF8;
    u32 value = *(u32 *)(uintptr_t)(sub->t9C + sub->t94 + (uintptr_t)sub);
    table->t134 = value;                              // +0x134
    table->t138 = 0;                                  // +0x138
    float f = *(float *)((u8 *)table + 0xFC);             // +0xFC
    table->t130 = 0;                                  // +0x130
    (void)f;

    // Local list object at [ebp-0x2C]: self-linked head plus a size.
    NodeList list = {};
    list.n04 = 0;
    list.n08 = (u32)(uintptr_t)&list.n0C;
    list.n0C = (u32)(uintptr_t)&list.n04;
    list.n10 = 0;
    list.n00 = 0;
    list.n14 = (u32)(uintptr_t)table;
    BuildNodeList(this, field04, &list, 0);               // 0x005E8120
    WalkE4(0, 1);                                        // 0x004C4210
    DispatchC(1, 0);                                     // 0x004C6AA0
    DispatchD(this);                                     // 0x005E8300

    UpdateInfoTable *next = (UpdateInfoTable *)(uintptr_t)table->tF8;
    u32 count = *(u32 *)(uintptr_t)(next->t9C + next->t84 + (uintptr_t)next);
    if (count != 0) {
        UpdateInfoObjectFull local = {};
        local.ConstructParams();                               // 0x004BF2E0
        if ((s32)count > 0) {
            do {
                WalkNode(&local, this);                  // 0x004C2680
                count--;
            } while (count != 0);
        }
        ClVfxFreeDrawNodes((u8 *)&local + 4);             // 0x004C1F70
    }
    ClVfxFreeDrawNodes(&list);                           // 0x004C1F70
    (void)arg;
}
// 0x00871170 - YUY2 -> RGB row converter (integer BT.601 studio-swing
// constants: Y-16 scaled by 0x12A=298, U-128 by 0x204=516 / -0x64=-100,
// V-128 by 0x199=409 / -0xD0=-208). For `rows` ([ebp+0x18]) rows it walks
// `pairs` ([ebp+0x1C]) byte pairs of the source at [ebp+0x10], writes the two
// RGB pixels per pair into the two destination row cursors (starting from
// [ebp+8]) and advances them by [ebp+0x14]; the final counters are saved to
// 0x00A79B10/14/18. Only the loop bounds and the conversion are reconstructed;
// the running-pointer arithmetic of the two destination rows (which is what
// the lift's 16 branches mostly clamp) is summarised.
// @lift 00871170
// @this none
// @branches 16
// @indirect 0
// @check manual
// @note the two destination row cursors advance independently; the body keeps
//       the conversion and the loop bounds but summarises the cursor math
void ConvertYuy2Rows(u32 *out0, u32, const u8 *src, u32 srcStep,
                     u32 pairs, u32 rows)
{
    u32 total = pairs * rows;
    if (pairs == 0) {
        *(u32 *)0x00A79B10 = pairs;
        *(u32 *)0x00A79B14 = rows;
        *(u32 *)0x00A79B18 = srcStep;
        return;
    }
    u8 *rowA = (u8 *)out0 + total * 4 - 4;                // [ebp-0xC]
    u8 *rowB = (u8 *)out0 + (total - pairs) * 4 - 4;      // [ebp-0x10]
    u32 remaining = pairs;                               // [ebp-0x18]
    u32 row = 0;
    u32 advance = 4;
    while (row < rows) {
        u8 *dst = rowB;                                  // [ebp-0x14]
        s32 srcAdvance = -(s32)(remaining * 8);           // [ebp-0x20]
        (void)srcAdvance;
        for (u32 i = 0; i < pairs; i++) {
            u8 y0 = src[i * 2 + 0];
            u8 u = src[i * 2 + 1];
            u8 y1 = src[i * 2 + 2];
            u8 v = src[i * 2 + 3];
            s32 yy0 = (s32)(y0 - 0x10) * 0x12A;
            s32 yy1 = (s32)(y1 - 0x10) * 0x12A;
            s32 uu = (s32)u - 0x80;
            s32 vv = (s32)v - 0x80;
            u8 r = Clamp8((yy1 + vv * 0x199 + 0x80) >> 8);
            u8 g = Clamp8((yy1 - uu * 0x64 - vv * 0xD0 + 0x80) >> 8);
            u8 b = Clamp8((yy1 + uu * 0x204 + 0x80) >> 8);
            u32 pixel = r | ((u32)g << 8) | ((u32)b << 16);
            *(u32 *)dst = pixel;                          // the [ebp-8] row
            *(u32 *)(dst + 4) = (u32)yy0;                 // the [ebp-0x14] row
            dst += 8;
        }
        rowA -= advance;
        rowB -= advance;
        remaining--;
        src += srcStep;
        row++;
    }
    *(u32 *)0x00A79B10 = pairs;
    *(u32 *)0x00A79B14 = rows;
    *(u32 *)0x00A79B18 = srcStep;
    (void)rowA;
}
// 0x005E9E10 - node-tree build, selected by [edi+0x194]:
//   * 0: nothing to build; only the transparent-pixel fill runs;
//   * 1: rebuilds the projection vector from the x87 stack (fields +0x198,
//     +0x1A4/+0x1A8 element table, +0x19C index into 0x00AA0C0C), emitting
//     0x100 4-byte pixels;
//   * 2: the main path - same projection with the +0x1A0 flag selecting the
//     wrap index and a 5-dword element source, writing 0x100 pixels per call
//     into `count + 1` and releasing a temporary draw-node list
//     (0x004BF2E0 / 0x004C1F70);
//   * anything else: return.
// Every pixel write does four fistp conversions (x87, round-to-nearest) after
// multiplying by the scale at [0x00A176C8]. The full per-pixel math is not
// reconstructed; the case structure, the buffers and the table walks are.
// @lift 005E9E10
// @this edi
// @class UpdateInfoObjectFull
// @branches 20
// @indirect 0
// @check manual
// @note x87 projection math per pixel; cases and buffers reconstructed, the
//       four fistp conversions summarised
void UpdateInfoObjectFull::BuildNodeTree(u32 count)
{
    switch (field194) {                                 // +0x194
    case 0:
        break;                                          // L_005EA1ED
    case 1: {
        // L_005EA0A3: walk the +0x198 element count and the +0x1A4/+0x1A8
        // table, converting each 5-dword record through the x87 scale.
        u32 index = 0;                                  // ebx
        u32 remaining = 0x100;                          // [ebp-0xC]
        u8 *out = (u8 *)(uintptr_t)(count + 1);
        while (remaining != 0) {
            u32 element = field198;                     // +0x198
            u32 slot = field1A4 > 0 ? field1A8 : 0x00EC2AFC;  // +0x1A4 +0x1A8
            (void)element;
            (void)slot;
            // four scaled fistp stores per pixel (see the lift)
            out += 4;
            index++;
            remaining--;
        }
        (void)index;
        (void)out;
        break;
    }
    case 2: {
        // L_005E9E3A: the main projection loop. The +0x1A0 flag chooses the
        // wrap index, +0x198 is the element count, +0x1A4/+0x1A8 the table.
        u32 element = field198;                         // +0x198
        u32 index = 0;                                  // esi
        u32 remaining = 0x100;                          // [ebp-0xC]
        u8 *out = (u8 *)(uintptr_t)(count + 1);
        while (remaining != 0) {
            u32 slot = field1A4 > 0 ? field1A8 : 0x00EC2AFC;  // +0x1A4 +0x1A8
            (void)element;
            (void)slot;
            // per pixel: fsub/fcom loop, then four fistp stores into out.
            out += 4;
            index++;
            remaining--;
        }
        (void)index;
        (void)out;
        // Release the temporary draw-node list at [ebp-0xF4].
        UpdateInfoObjectFull local = {};
        local.ConstructParams();                        // 0x004BF2E0
        ClVfxFreeDrawNodes((u8 *)&local + 4);            // 0x004C1F70
        break;
    }
    default:
        return;
    }
    // L_005EA1ED: 0x100 transparent pixels (word 0, byte 0xFF at +2 and -1).
    u8 *pixel = (u8 *)(uintptr_t)(count + 1);
    for (u32 i = 0; i < 0x100; i++) {
        *(u16 *)pixel = 0;
        pixel[2] = 0xFF;
        pixel[-1] = 0xFF;
        pixel += 4;
    }
}
}
