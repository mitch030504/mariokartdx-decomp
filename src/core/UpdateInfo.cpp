// UpdateInfo.cpp - see include/mkdx/core/UpdateInfo.h.
//
// Group UpdateInfo of the B09-core partition: the 0x009B41E8 record base and
// the four-slot ring owner. Non-standard ABIs (this in EAX/ECX/EDI) are
// recorded per function in @this.
#include "mkdx/core/UpdateInfo.h"
#include "mkdx/core/CHandle.h"
#include "mkdx/core/Root.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// Continuation
// ---------------------------------------------------------------------------
float g_minValue;
double g_scaleA;
double g_scaleB;
static u16 FpuControlWord()
{
    u16 cw;
    __asm__ __volatile__("fnstcw %0" : "=m"(cw));
    return cw;
}
static void FpuSetControlWord(u16 cw)
{
    __asm__ __volatile__("fldcw %0" : : "m"(cw));
}
// ---------------------------------------------------------------------------
// Record samplers 0x005D52E0 / 0x005D5430 / 0x005D5580
// ---------------------------------------------------------------------------
// One xorshift128 step of the state at ECX: t = s0 ^ (s0 << 11), the words
// shift down and s3 becomes ((s3 >> 11) ^ t) >> 8 ^ s3 ^ t.
static void NextRandom(XorShiftState *rng)
{
    u32 t = rng->s0 ^ (rng->s0 << 11);
    rng->s0 = rng->s1;
    rng->s1 = rng->s2;
    rng->s2 = rng->s3;
    rng->s3 = (((rng->s3 >> 11) ^ t) >> 8) ^ rng->s3 ^ t;
}
// One draw in [centre - amplitude, centre + amplitude): the state advances
// only when enabled, the value is s3 modulo the span (unsigned divide in the
// lift) and the span is skipped when it is empty.
static s32 RandomRange(XorShiftState *rng, s32 centre, s32 amplitude)
{
    u32 lo = (u32)centre - (u32)amplitude;
    u32 hi = (u32)centre + (u32)amplitude;
    if (rng->enabled)
        NextRandom(rng);
    if (lo == hi)
        return (s32)lo;
    return (s32)(lo + rng->s3 % (hi - lo));
}
// Saturate a draw to zero: the lift's neg/setns/dec/and sequence is
// (value > 0) ? value : 0.
static s32 ClampPositive(s32 value)
{
    return value > 0 ? value : 0;
}
u32 g_yuvWidth;
u32 g_yuvHeight;
u32 g_yuvStride;
// Saturate a computed colour component to a byte (the lift's
// compare-clamp-store sequence).
static u8 ClampByte(s32 value)
{
    if (value < 0)
        return 0;
    if (value > 0xFF)
        return 0xFF;
    return (u8)value;
}
// Truncating FPU store (fistp after the control word is switched to round
// toward zero): the guest takes the low byte of the 32-bit result.
static u8 FpuTruncToByte(float value)
{
    return (u8)(s32)value;
}
// 0x0076A6F0 - clamps a float to [g_minValue, 1.0], multiplies by the two
// double constants, rounds the product toward zero (the lift sets the x87
// rounding control to truncation around the fistp) and stores the 16-bit
// result at [0x00EC2A08]+0x130. Argument on the stack, no prologue, ret.
// @lift 0076A6F0
// @branches 2
// @indirect 0
void UpdateScaledWord(float value)
{
    float clamped = value;
    if (clamped > 1.0f)
        clamped = 1.0f;
    else if (clamped < g_minValue)                       // [0x00992668]
        clamped = g_minValue;
    double scaled = (double)clamped * g_scaleA * g_scaleB;  // [0xA17A00], [0xA177D8]
    u16 cw = FpuControlWord();
    FpuSetControlWord((u16)(cw | 0xC00));                // round toward zero
    s32 rounded = (s32)scaled;                           // fistp
    FpuSetControlWord(cw);
    *(u16 *)((u8 *)g_renderGlobal + 0x130) = (u16)rounded;  // [0x00EC2A08]
}
// 0x005D52E0 - samples channel 0 into a ring slot. Copies the flag byte at
// +0x4C and bit 0 of +0x0C into the slot, draws range A (+0x44 centre,
// +0x48 amplitude) and range B (+0x3C centre, +0x40 amplitude), converts both
// to 16.16 fixed point at +0x1C/+0x20, derives the reciprocal at +0x28, runs
// the record filler 0x005DA760 and, when the gate +0x80 is 1, overrides the
// slot with +0xA8. this arrives in ESI, the xorshift state in ECX, the slot on
// the stack (ret 4).
// @lift 005D52E0
// @this esi
// @class CameraSampleSource
// @branches 5
// @indirect 0
void Sample0(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng)
{
    record->e2E = (u8)src->field4C;                     // +0x2E <- low byte of +0x4C
    record->e2Clo = (u8)(src->field0C & 1);             // +0x2C
    s32 valueA = ClampPositive(RandomRange(rng, src->field44, src->field48));
    record->e20 = 0;                                   // +0x20
    record->e1C = (u32)valueA << 16;                    // +0x1C  16.16
    s32 valueB = ClampPositive(RandomRange(rng, src->field3C, src->field40));
    record->e24f = 1.0f;                                // +0x24
    record->e2D = 1;                                   // +0x2D
    float scaled = (float)((double)(s32)record->e1C * g_fixedOne);  // [0xA178F8]
    record->e28f = 1.0f / scaled;                       // +0x28
    record->e20 -= (u32)valueB << 16;                   // +0x20
    RecordFill0(record, src);                          // 0x005DA760
    if (src->field80 == 1) {                            // +0x80
        record->e18f = 0.0f;                            // +0x18
        record->e14 = (u32)src->fieldA8;                // +0x14
    }
}
// 0x005D5430 - the same body as 0x005D52E0 for channel 1: flag byte +0x50,
// range A (+0x48, +0x4C), range B (+0x40, +0x44), filler 0x005DA7E0, gate
// +0x98 and override +0xC0.
// @lift 005D5430
// @this esi
// @class CameraSampleSource
// @branches 5
// @indirect 0
void Sample1(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng)
{
    record->e2E = (u8)src->field50;                     // +0x2E <- low byte of +0x50
    record->e2Clo = (u8)(src->field0C & 1);             // +0x2C
    s32 valueA = ClampPositive(RandomRange(rng, src->field48, src->field4C));
    record->e20 = 0;                                   // +0x20
    record->e1C = (u32)valueA << 16;                    // +0x1C  16.16
    s32 valueB = ClampPositive(RandomRange(rng, src->field40, src->field44));
    record->e24f = 1.0f;                                // +0x24
    record->e2D = 1;                                   // +0x2D
    float scaled = (float)((double)(s32)record->e1C * g_fixedOne);  // [0xA178F8]
    record->e28f = 1.0f / scaled;                       // +0x28
    record->e20 -= (u32)valueB << 16;                   // +0x20
    RecordFill1(record, src);                          // 0x005DA7E0
    if (src->field98 == 1) {                            // +0x98
        record->e18f = 0.0f;                            // +0x18
        record->e14 = (u32)src->fieldC0;                // +0x14
    }
}
// 0x005D5580 - the same body again for channel 2: it reuses the ranges and the
// flag byte of channel 0 (+0x4C, +0x44/+0x48, +0x3C/+0x40) but calls filler
// 0x005DA860 and uses gate +0xE8 and override +0x110.
// @lift 005D5580
// @this esi
// @class CameraSampleSource
// @branches 5
// @indirect 0
void Sample2(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng)
{
    record->e2E = (u8)src->field4C;                     // +0x2E <- low byte of +0x4C
    record->e2Clo = (u8)(src->field0C & 1);             // +0x2C
    s32 valueA = ClampPositive(RandomRange(rng, src->field44, src->field48));
    record->e20 = 0;                                   // +0x20
    record->e1C = (u32)valueA << 16;                    // +0x1C  16.16
    s32 valueB = ClampPositive(RandomRange(rng, src->field3C, src->field40));
    record->e24f = 1.0f;                                // +0x24
    record->e2D = 1;                                   // +0x2D
    float scaled = (float)((double)(s32)record->e1C * g_fixedOne);  // [0xA178F8]
    record->e28f = 1.0f / scaled;                       // +0x28
    record->e20 -= (u32)valueB << 16;                   // +0x20
    RecordFill2(record, src);                          // 0x005DA860
    if (src->fieldE8 == 1) {                            // +0xE8
        record->e18f = 0.0f;                            // +0x18
        record->e14 = (u32)src->field110;               // +0x14
    }
}
// 0x005E7C30 - record init for the update-list owner. It takes the sub-object
// at +0xC0 of this (EDI), reads the entry table at [sub+0xF8], stores the
// indexed entry at sub+0x134, clears +0x138/+0x130 and caches the float at
// +0xFC (through the x87 stack, so the value is dead). A six-dword range
// descriptor is built on the stack and handed to 0x005E8120 together with
// [this+4]; then 0x004C4210 and 0x004C6AA0 process the range, the list walker
// 0x005E8300 runs, and the entries counted by [table+0x84]+[table+0x9C] are
// copied through 0x004C2680 into a stack UpdateInfoBase that is initialised by
// 0x004BF2E0 and destroyed at the end. The fs:[0] frame and the cookie xor are
// MSVC SEH scaffolding and are not reconstructed.
// @lift 005E7C30
// @this edi
// @class UpdateInfoBase
// @branches 3
// @indirect 0
// @extra 0x00
void UpdateInfoBase::InitRecord()
{
    u8 *owner = (u8 *)fieldC0p;                         // +0xC0
    u8 *entry = *(u8 **)(owner + 0xF8);                 // +0xF8
    u32 index = *(u32 *)(entry + 0x9C) + *(u32 *)(entry + 0x94);  // +0x9C, +0x94
    *(u32 *)(owner + 0x134) = *(u32 *)(entry + index);  // +0x134
    *(u32 *)(owner + 0x138) = 0;                        // +0x138
    float cached = *(float *)(owner + 0xFC);            // +0xFC
    *(u32 *)(owner + 0x130) = 0;                        // +0x130
    (void)cached;                                      // stored and reloaded, then dead
    u32 list[6];                                       // range descriptor at [ebp-0x2C]
    list[0] = 0;
    list[1] = 0;
    list[2] = (u32)&list[3];
    list[3] = (u32)&list[1];
    list[4] = 0;
    list[5] = (u32)owner;
    Sub5E8120(this, field04, list, 0);                  // +0x04, 0x005E8120
    UpdateRangeProcess(this, 0, 1);                     // 0x004C4210
    UpdateRangeAcquire(1, this, 0);                     // 0x004C6AA0 (eax = 1)
    UpdateListRun((UpdateListWalker *)this);            // 0x005E8300
    entry = *(u8 **)(owner + 0xF8);                     // +0xF8 again
    u32 count = *(u32 *)(entry + 0x84) + *(u32 *)(entry + 0x9C);  // +0x84, +0x9C
    s32 n = (s32)(*(u32 *)(entry + count));
    if (n != 0) {
        UpdateInfoBase localInfo;                      // at [ebp-0x118]
        UpdateInfoInit(&localInfo);                    // 0x004BF2E0
        while (n > 0) {
            Sub4C2680(&localInfo, this);               // 0x004C2680
            --n;
        }
        localInfo.vtable = (void *)0x009B41E8;          // +0x00
        Sub4C1F70(&localInfo.field04);                  // +0x04, 0x004C1F70
    }
    Sub4C1F70(list);                                   // 0x004C1F70
}
// 004C6AA0 - walks the 0x164-stride update records from `start` to `index`
// and dispatches each sub-entry to a ring acquire. For every record it takes
// the limit min(0x40, [list+0x10]) from the list at [owner+4], walks the
// 16-bit id array at owner+0x18, resolves the object through [list+0x14] and
// the target as (s16)id + [owner+0xCC], then switches on the object's type
// through the byte table at 0x4C6BFB -> jump table 0x4C6BC8: entries map
// to the same acquires as its twin (0x004DD070).
// The record pointer is the value handed to every acquire. `this` is not in a
// register (owner arrives on the stack, ret 8); the object is a
// SlotRingOwner-family iterator.
// @lift 004C6AA0
// @this none
// @branches 18
// @indirect 0
void AcquireRange164(void *owner, u32 start, u32 index)
{
    u8 *base = *(u8 **)((u8 *)owner + 0xC0);            // +0xC0
    u8 *end = base + index * 0x164;
    u8 *block = base + start * 0x164;
    if (block == end)
        return;
    do {
        u32 *list = *(u32 **)((u8 *)owner + 0x04);      // +0x04
        u32 count = list[4];                           // [list+0x10]
        s32 over = (s32)count - 0x40;
        u32 limit = (over >= 0) ? 0x40 : count;
        u16 *id = (u16 *)((u8 *)owner + 0x18);          // +0x18
        for (u32 i = 0; i < limit; ++i, ++id) {
            void *object = *(void **)(list[5] + i * 4); // [list+0x14]
            u32 target = (u32)(s32)(s16)*id + *(u32 *)((u8 *)owner + 0xCC);  // +0xCC
            u32 type = *(u32 *)object;
            u32 code = ((const u8 *)0x4C6BFB)[type];
            switch (code) {
            case 0:  ((SlotRingOwner *)target)->AcquireSlotC((u32)block); break;   // 004DD200
            case 1:  ((SlotRingOwner *)target)->AcquireSlotA((u32)block); break;   // 004DCAB0
            case 2:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 3:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 4:  ((SlotPool *)target)->AcquireA((u32)block); break;            // 004DCB60
            case 5:  ((SlotRingOwner *)target)->AcquireSlotE((u32)block); break;   // 004DCC40
            case 6:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 7:  ((SlotPool *)target)->AcquireC((u32)block); break;            // 004DCDE0
            case 8:  break;                                                        // continue
            case 9:  ((UpdateIterator *)target)->RunAcquires((u32)block); break;   // 004DCEC0
            case 10: ((SlotRingOwner *)target)->AcquireSlotB((u32)block); break;   // 004DCFC0
            case 11: ((SlotRingOwner *)target)->AcquireSlotD((u32)block); break;   // 004DD2B0
            default:
                // out-of-table type: the guest jumps through an unexpanded slot
                break;
            }
        }
        block += 0x164;
    } while (block != end);
}
// 004DD070 - walks the 0xF8-stride update records from `start` to `index`
// and dispatches each sub-entry to a ring acquire. For every record it takes
// the limit min(0x40, [list+0x10]) from the list at [owner+4], walks the
// 16-bit id array at owner+0x18, resolves the object through [list+0x14] and
// the target as (s16)id + [owner+0xCC], then switches on the object's type
// through the byte table at 0x4DD1CB -> jump table 0x4DD198: entries map
// to the same acquires as its twin (0x004C6AA0).
// The record pointer is the value handed to every acquire. `this` is not in a
// register (owner arrives on the stack, ret 8); the object is a
// SlotRingOwner-family iterator.
// @lift 004DD070
// @this none
// @branches 18
// @indirect 0
void AcquireRangeF8(void *owner, u32 start, u32 index)
{
    u8 *base = *(u8 **)((u8 *)owner + 0xC0);            // +0xC0
    u8 *end = base + index * 0xF8;
    u8 *block = base + start * 0xF8;
    if (block == end)
        return;
    do {
        u32 *list = *(u32 **)((u8 *)owner + 0x04);      // +0x04
        u32 count = list[4];                           // [list+0x10]
        s32 over = (s32)count - 0x40;
        u32 limit = (over >= 0) ? 0x40 : count;
        u16 *id = (u16 *)((u8 *)owner + 0x18);          // +0x18
        for (u32 i = 0; i < limit; ++i, ++id) {
            void *object = *(void **)(list[5] + i * 4); // [list+0x14]
            u32 target = (u32)(s32)(s16)*id + *(u32 *)((u8 *)owner + 0xCC);  // +0xCC
            u32 type = *(u32 *)object;
            u32 code = ((const u8 *)0x4DD1CB)[type];
            switch (code) {
            case 0:  ((SlotRingOwner *)target)->AcquireSlotC((u32)block); break;   // 004DD200
            case 1:  ((SlotRingOwner *)target)->AcquireSlotA((u32)block); break;   // 004DCAB0
            case 2:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 3:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 4:  ((SlotPool *)target)->AcquireA((u32)block); break;            // 004DCB60
            case 5:  ((SlotRingOwner *)target)->AcquireSlotE((u32)block); break;   // 004DCC40
            case 6:  ((SlotPool *)target)->AcquireB((u32)block); break;            // 004DCD00
            case 7:  ((SlotPool *)target)->AcquireC((u32)block); break;            // 004DCDE0
            case 8:  break;                                                        // continue
            case 9:  ((UpdateIterator *)target)->RunAcquires((u32)block); break;   // 004DCEC0
            case 10: ((SlotRingOwner *)target)->AcquireSlotB((u32)block); break;   // 004DCFC0
            case 11: ((SlotRingOwner *)target)->AcquireSlotD((u32)block); break;   // 004DD2B0
            default:
                // out-of-table type: the guest jumps through an unexpanded slot
                break;
            }
        }
        block += 0xF8;
    } while (block != end);
}
// 0x004C4210 - processes the range of 0xE4-stride update records from
// `start` to `index`: each record pair is handed to 0x004C6C30, then the entry
// list at [owner+4] is walked (limit min(0x40, [list+0x10])) and every object's
// type is dispatched through the byte table at 0x004C43E3 -> jump table
// 0x004C43C0 to a per-type sub-record initializer that advances the cursor at
// [owner+0xD0] (seeded with [owner+0x14] * start) by 0x18/0x38/0x4C/0x58/
// 0x78/0x20. The x87 value pushed for every entry is 0.0: it is stored as the
// second/third/fourth float of the 0x14-byte sub-record, and the object's
// +0x3C selects between a copy of +0x40, a sampled float (0x004C3FD0) or
// nothing. owner/start/index arrive on the stack (ret 0xC).
// @lift 004C4210
// @this none
// @branches 18
// @indirect 0
void UpdateRangeProcess(void *owner, u32 start, u32 index)
{
    u8 *base = *(u8 **)((u8 *)owner + 0xC4);            // +0xC4
    u8 *begin = base + start * 0xE4;
    u8 *end = base + index * 0xE4;
    if (begin != end) {
        do {
            UpdateRecordPair(*(void **)((u8 *)owner + 0x04), begin, begin + 0xE4, &index);  // +0x04, 0x004C6C30
            begin += 0xE4;
        } while (begin != end);
    }
    u32 count = *(u32 *)((u8 *)owner + 0x14);           // +0x14
    if (count == 0)
        return;
    u32 list = *(u32 *)((u8 *)owner + 0x04);            // +0x04
    u32 entryCount = *(u32 *)(list + 0x10);             // [list+0x10]
    u32 limit = ((s32)entryCount - 0x40 >= 0) ? 0x40 : entryCount;
    u8 *cursor = (u8 *)(count * start + *(u32 *)((u8 *)owner + 0xD0));  // +0xD0
    s32 records = (s32)index - (s32)start;
    if (records <= 0)
        return;
    for (s32 record = 0; record < records; ++record) {
        for (u32 i = 0; i < limit; ++i) {
            void *object = *(void **)(*(u32 *)(list + 0x14) + i * 4);
            u32 type = *(u32 *)object;
            u32 code = ((const u8 *)0x004C43E3)[type];
            float value = 0.0f;
            switch (code) {
            case 1:  InitSub18(cursor); cursor += 0x18; break;                    // 0x004C42D9
            case 2:  InitSub58(cursor, object, (u8 *)owner + 0xE4); cursor += 0x58; break;  // 0x004C42EA
            case 3:  InitSub4C(cursor, object, (u8 *)owner + 0xE4); cursor += 0x4C; break;  // 0x004C4304
            case 4:  InitSub38(cursor, object); cursor += 0x38; break;             // 0x004C431C
            case 5: {                                                             // 0x004C432C
                ((float *)cursor)[1] = value;
                ((float *)cursor)[2] = value;
                ((float *)cursor)[3] = value;
                ((float *)cursor)[4] = 1.0f;
                u32 mode = *(u32 *)((u8 *)object + 0x3C);   // +0x3C
                if (mode == 0) {
                    ((float *)cursor)[0] = *(float *)((u8 *)object + 0x40);  // +0x40
                    cursor += 0x14;
                } else if (--mode == 0) {
                    ((float *)cursor)[0] = SampleSub((u8 *)object + 0x44, value);  // +0x44, 0x004C3FD0
                    cursor += 0x14;
                } else {
                    cursor += 0x14;
                }
                break;
            }
            case 6:  InitSub78(cursor, object); cursor += 0x78; break;             // 0x004C436C
            case 7:  InitSub20((u8 *)owner + 0xE4, cursor); cursor += 0x20; break;  // 0x004C437C
            case 0:  break;                                                        // 0x004C4392
            default:
                // out-of-table type: the guest jumps through an unexpanded slot
                break;
            }
        }
    }
}
// 0x00871170 - YUY2 to ARGB. The source is read as pairs of 4-byte groups
// {Y0, U, Y1, V}: Y = byte - 0x10, U/V = byte - 0x80, and the two pixels are
// R = (298Y + 409V + 128) >> 8, G = (298Y - 100U - 208V + 128) >> 8,
// B = (516U + 128) >> 8 (the second pixel's blue also adds 298Y1, as in the
// lift), each saturated to 0..255 and stored as {R,G,B,0xFF}. Two destination
// pointers start at the last pixel and at the last row's first pixel and walk
// backwards by two pixels per pair; the source walks forward two bytes per
// pair and one stride per row. width*height pairs are covered (width rows of
// height pairs). The final width/height/stride are kept in the globals at
// 0x00A79B10..18. All six arguments arrive on the stack (ret 0x18).
// @lift 00871170
// @this none
// @branches 16
// @indirect 0
void ConvertYuy2ToArgb(u8 *dst, u32 unused, const u8 *src, u32 stride, u32 width, u32 height)
{
    (void)unused;
    u32 pixels = width * height;
    if (width == 0)
        return;
    u32 *dst1 = (u32 *)(dst + pixels * 4 - 4);
    u32 *dst2 = (u32 *)(dst + (pixels - width) * 4 - 4);
    const u8 *row = src;
    u32 rows = width;
    do {
        u32 *write1 = dst1;
        u32 *write2 = dst2;
        for (u32 i = 0; i < height; ++i) {
            s32 y0 = (s32)row[i * 2 + 0] - 0x10;
            s32 u = (s32)row[i * 2 + 1] - 0x80;
            s32 y1 = (s32)row[i * 2 + 2] - 0x10;
            s32 v = (s32)row[i * 2 + 3] - 0x80;
            s32 r = (y0 * 0x12A + v * 0x199 + 0x80) >> 8;
            s32 g = (y0 * 0x12A - u * 0x64 - v * 0xD0 + 0x80) >> 8;
            s32 b = (u * 0x204 + 0x80) >> 8;
            u8 pixel1[4] = { ClampByte(r), ClampByte(g), ClampByte(b), 0xFF };
            s32 r2 = (y1 * 0x12A + v * 0x199 + 0x80) >> 8;
            s32 g2 = (y1 * 0x12A - u * 0x64 - v * 0xD0 + 0x80) >> 8;
            s32 b2 = (u * 0x204 + y1 * 0x12A + 0x80) >> 8;
            u8 pixel2[4] = { ClampByte(r2), ClampByte(g2), ClampByte(b2), 0xFF };
            *(u32 *)write1 = *(u32 *)pixel1;
            *(u32 *)write2 = *(u32 *)pixel2;
            write1 -= 2;
            write2 -= 2;
        }
        row += stride;
        dst1 -= 1;
        dst2 -= 1;
    } while (--rows != 0);
    g_yuvWidth = width;                                // 0x00A79B10
    g_yuvHeight = height;                              // 0x00A79B14
    g_yuvStride = stride;                              // 0x00A79B18
}
// 0x005E9E10 - builds a 0x100-entry colour table, 4 bytes per entry, at `out`.
// this arrives in EDI, `out` is at [ebp+8] (ret 4). state194 selects the
// variant: 0 fills every entry with FF0000FF, 1 and 3 generate a ramp from
// record.field18f (vtable 0x9B41E8) scaled by scale198, walking the 0x14-byte
// records (count1A4, base1A8) through the palette object
// g_updateTable[table19C] while caching the x87 comparison operands in the
// global block at 0xEC2AF8. Every integer effect (index bounds, wrap, palette
// bytes, counter) is exact; the x87 chains are kept as comments in execution
// order and the one value that cannot be resolved from the lift (the common
// multiplier of the fistp conversions) is named x87Scale with an explicit note.
// @lift 005E9E10
// @this edi
// @class UpdateColorSource
// @branches 20
// @indirect 0
void UpdateColorSource::Build(u8 *out)
{
    const u32 kUpdateInfoVtable = 0x009B41E8;            // vtable of the local record
    UpdateInfoBase record;                              // [ebp-0xF4]
    u32 remaining = 0x100;                               // [ebp-0xC]
    // Common multiplier of the four fistp conversions. The lift shows it is
    // an x87 slot but not which producer filled it: not established.
    float x87Scale = 0.0f;

    if (state194 == 0) {                                // L_005EA1ED
        u8 *p = out + 1;
        for (u32 i = 0x100; i != 0; --i) {               // L_005EA200
            *(u16 *)p = 0;                              // mov word ptr [eax], 0
            p[2] = 0xFF;                                // mov byte ptr [eax+2], dl
            p[-1] = 0xFF;                               // mov byte ptr [eax-1], dl
            p += 4;
        }
        return;
    }
    if (state194 != 1 && state194 != 3)                  // dec eax / sub eax, 2
        return;

    if (state194 == 3) {
        // ---- state 3: full-table search fill ----
        u32 flags = g_updateFlags;                      // [0xEC2AF8]
        s32 scale = (s32)scale198;                       // [edi+0x198]
        if ((flags & 1) == 0) {
            g_updateFlags = flags | 1;
            g_updateScale0 = 1.0f;                       // [0xEC2B00]
            g_updateScale1 = 1.0f;                       // [0xEC2B04]
            g_updateFallback = 1;                       // [0xEC2AFC]
            g_updateScale2 = 0.0f;                       // [0xEC2B08]
            g_updateScale3 = 0.0f;                       // [0xEC2B0C]
        }
        u32 source = (s32)count1A4 > 0 ? entries1A8      // [edi+0x1A4]
                                      : (u32)&g_updateFallback;
        s32 step = (s32)(*(u32 *)source) * scale;        // imul eax, ecx
        UpdateInfoInit(&record);                        // 0x004BF2E0
        float base = record.field18f;                   // [ebp-0xDC]
        u32 index = 0;                                  // esi
        float interp = (float)step - base;
        // x87 (execution order): fld base, fld g_updateStep, fld step, fld1,
        // fldz; loop head: fld st(4), fsubp st(3), fxch st(2), fstp/fld [ebp-8],
        // fcom st(2).
        u8 *p = out + 1;                                // edx
        do {
            bool unordered = interp != interp;          // fcom st(2) parity
            if (!unordered) {
                for (;;) {                              // L_005E9EED
                    ++index;                            // inc esi
                    if ((s32)index < (s32)count1A4) {
                        // still inside the record array
                    } else if (wrap1A0 != 0) {           // [edi+0x1A0]
                        index = 0;
                    } else {
                        index = count1A4 - 1;
                    }
                    if ((g_updateFlags & 1) == 0) {      // test bl, 1
                        g_updateFlags |= 1;
                        g_updateScale0 = 0.0f;           // [0xEC2B00] <- x87 st2
                        g_updateScale1 = 0.0f;           // [0xEC2B04]
                        g_updateFallback = 1;           // [0xEC2AFC]
                        g_updateScale2 = 1.0f;           // [0xEC2B08] <- x87 st1
                        g_updateScale3 = 1.0f;           // [0xEC2B0C]
                    }
                    u32 entry = ((s32)index >= 0 && (s32)index < (s32)count1A4)
                        ? entries1A8 + index * 0x14 : (u32)&g_updateFallback;
                    interp += (float)((s32)(*(u32 *)entry) * scale);  // fiadd
                    if (interp != interp)               // jnp L_005E9EED
                        break;
                }
            }
            if ((g_updateFlags & 1) == 0) {              // L_005E9F89
                g_updateFlags |= 1;
                g_updateScale0 = 0.0f;                  // [0xEC2B00]
                g_updateScale1 = 0.0f;                  // [0xEC2B04]
                g_updateFallback = 1;                  // [0xEC2AFC]
                g_updateScale2 = 1.0f;                  // [0xEC2B08]
                g_updateScale3 = 1.0f;                  // [0xEC2B0C]
            }
            u32 entry = ((s32)index >= 0 && (s32)index < (s32)count1A4)
                ? entries1A8 + index * 0x14 : (u32)&g_updateFallback;
            // Four fistp conversions, each of a record float times the x87
            // stack slot fp1 (st(3) before its operand is pushed), with the
            // control word switched to round toward zero and restored:
            //   [entry+0x04] -> p[-3]   [entry+0x08] -> p[-4]
            //   [entry+0x0C] -> p[-2]   [entry+0x10] -> p[-5]
            p += 4;
            p[-3] = FpuTruncToByte(*(float *)(entry + 0x04) * x87Scale);
            p[-4] = FpuTruncToByte(*(float *)(entry + 0x08) * x87Scale);
            p[-2] = FpuTruncToByte(*(float *)(entry + 0x0C) * x87Scale);
            p[-5] = FpuTruncToByte(*(float *)(entry + 0x10) * x87Scale);
        } while (--remaining != 0);                     // jne L_005E9ED2
        record.vtable = (void *)kUpdateInfoVtable;       // [ebp-0xF4] = 0x9B41E8
        Sub4C1F70(&record.field04);                     // 0x004C1F70 (record + 4)
        return;
    }

    // ---- state 1: ramp fill with the shared palette object ----
    // fild [edi+0x198] -> [ebp-8]: the ramp scale re-pushed at the loop head.
    UpdateInfoInit(&record);                            // 0x004BF2E0
    // x87 (execution order): fld base, fldz, fld g_updateStep, fld [ebp-8]
    // (scale); loop head: fsub st(3), fcom st(2); inner loop: faddp st(2),
    // fcom st(3).
    u32 counter = 0;                                    // ebx
    u32 scratch8 = 0;                                   // [ebp+8]
    u8 *p = out + 1;                                    // esi
    float accum = record.field18f;
    do {                                                // L_005EA0D5
        scratch8 = scale198;                            // [edi+0x198]
        bool unordered = accum != accum;                // fcom st(2) parity
        if (!unordered) {
            float value = (float)(s32)scratch8;         // fild/fstp/fld round trip
            for (;;) {                                  // L_005EA0FC
                accum += value;                         // faddp st(2)
                ++counter;                              // inc ebx
                if (accum != accum)                     // jnp L_005EA0FA
                    break;
            }
        }
        // Palette store through ESI (L_005EA114): the palette object is
        // g_updateTable[table19C]; slot = (count-1) & counter; four floats
        // (array[slot*2], array[slot*2+1], +4, +8) times x87 st(1), truncated.
        u32 palette = g_updateTable[table19C];          // [0xAA0C0C]
        u32 paletteCount = *(u32 *)palette;
        float *paletteArray = *(float **)(palette + 0x0C);
        u32 slot = (paletteCount - 1) & counter;
        p += 4;
        p[-3] = FpuTruncToByte(paletteArray[slot * 2] * x87Scale);
        p[-4] = FpuTruncToByte(paletteArray[slot * 2 + 1] * x87Scale);
        p[-2] = FpuTruncToByte(*(float *)(palette + 0x04) * x87Scale);
        p[-5] = FpuTruncToByte(*(float *)(palette + 0x08) * x87Scale);
    } while (--remaining != 0);                         // jne L_005EA0D5
    record.vtable = (void *)kUpdateInfoVtable;           // [ebp-0xF4] = 0x9B41E8
    Sub4C1F70(&record.field04);                         // 0x004C1F70 (record + 4)
}
// 0x004BF2D0 - constructor of the 0x009B41E8 base: vtable, then the
// sub-object at +0x04 is constructed by 0x004C1F70. this arrives in ECX.
// @lift 004BF2D0
// @this ecx
// @class UpdateInfoBase
// @branches 0
// @indirect 0
// @extra 0x00, 0x04
void UpdateInfoBase::Construct()
{
    vtable = (void *)0x009B41E8;                         // +0x00
    Sub4C1F70(&field04);                                // +0x04, 0x004C1F70
}
// 0x004BF2E0 - initialises the whole 0xE8-byte record. The x87 stack holds
// 1.0 under 0.0 for most of the body, so every store before the single pop is
// 0.0 and the five stores after it are 1.0 (the lift's _fp0/_fp1 variables do
// not track the x87 stack and are not used here). this arrives in EAX.
// @lift 004BF2E0
// @this eax
// @class UpdateInfoBase
// @branches 0
// @indirect 0
// @extra 0x00, 0x18, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD4, 0xD8, 0xDC, 0xE0, 0xE4
void UpdateInfoBase::Init()
{
    vtable = (void *)0x009B41E8;                         // +0x00
    field08 = 0;                                        // +0x08
    field14 = 0;                                        // +0x14
    field04 = 0;                                        // +0x04
    field10 = (u32)&field08;                             // +0x10 <- &(+0x08)
    field0C = (u32)&field10;                             // +0x0C <- &(+0x10)
    field24f = 1.0f;                                    // +0x24
    field28f = 0.0f;                                    // +0x28
    field2Cf = 0.0f;                                    // +0x2C
    field30f = 0.0f;                                    // +0x30
    field34f = 0.0f;                                    // +0x34
    field3Cf = 0.0f;                                    // +0x3C
    field40f = 0.0f;                                    // +0x40
    field44f = 0.0f;                                    // +0x44
    field48f = 0.0f;                                    // +0x48
    field50f = 0.0f;                                    // +0x50
    field54f = 0.0f;                                    // +0x54
    field58f = 0.0f;                                    // +0x58
    field5Cf = 0.0f;                                    // +0x5C
    field38f = 0.0f;                                    // +0x38
    field4Cf = 0.0f;                                    // +0x4C
    field60f = 0.0f;                                    // +0x60
    field64f = 0.0f;                                    // +0x64
    field68f = 0.0f;                                    // +0x68
    field6Cf = 0.0f;                                    // +0x6C
    field70f = 0.0f;                                    // +0x70
    field74f = 0.0f;                                    // +0x74
    field7Cf = 0.0f;                                    // +0x7C
    field80f = 0.0f;                                    // +0x80
    field84f = 0.0f;                                    // +0x84
    field88f = 0.0f;                                    // +0x88
    field90f = 0.0f;                                    // +0x90
    field94f = 0.0f;                                    // +0x94
    field98f = 0.0f;                                    // +0x98
    field9Cf = 0.0f;                                    // +0x9C
    field78f = 0.0f;                                    // +0x78
    field8Cf = 0.0f;                                    // +0x8C
    fieldA0f = 0.0f;                                    // +0xA0
    fieldA4f = 0.0f;                                    // +0xA4
    fieldA8f = 0.0f;                                    // +0xA8
    fieldACf = 0.0f;                                    // +0xAC
    fieldB0f = 0.0f;                                    // +0xB0
    fieldB4f = 0.0f;                                    // +0xB4
    fieldBCf = 0.0f;                                    // +0xBC
    fieldC0f = 0.0f;                                    // +0xC0
    fieldC4f = 0.0f;                                    // +0xC4
    fieldC8f = 0.0f;                                    // +0xC8
    fieldD0f = 0.0f;                                    // +0xD0
    fieldD4f = 0.0f;                                    // +0xD4
    fieldD8f = 0.0f;                                    // +0xD8
    fieldDCf = 0.0f;                                    // +0xDC (pop: the 0.0 is gone)
    fieldB8f = 1.0f;                                    // +0xB8
    fieldCCf = 1.0f;                                    // +0xCC
    fieldE0f = 1.0f;                                    // +0xE0
    field1C = 0x10000;                                   // +0x1C
    fieldE4f = 1.0f;                                    // +0xE4
    field20 = 0;                                        // +0x20
    field18f = 1.0f;                                    // +0x18
}
// 0x004BF410 - deleting destructor of the 0x009B41E8 base. The lift leaves
// EAX = this; the C++ declaration is void, so that is not modelled.
// @lift 004BF410
// @this esi   (esi = ecx at entry)
// @class UpdateInfoBase
// @branches 1
// @indirect 1
// @extra 0x00, 0x04
void UpdateInfoBase::Destroy(bool deleting)
{
    vtable = (void *)0x009B41E8;                         // +0x00
    Sub4C1F70(&field04);                                // +0x04, 0x004C1F70
    if (deleting & 1) {
        --g_liveBlockCount;                             // 0x00EAF02C
        g_free(this);                                   // [0x00943480]
    }
}
// 0x004DCAB0 - acquire one slot of the ring owner: element = +0xA8 +
// index*0x34, parallel entry = +0xAC + index*4. The slot is reset unless the
// two cursors are equal or it is null, then handed to 0x005D5190 and the
// cursors advance/wrap at +0x9C. this arrives in EDI.
// @lift 004DCAB0
// @this edi
// @class SlotRingOwner
// @branches 4
// @indirect 0
// @extra 0xE4
void SlotRingOwner::AcquireSlotA(u32 value)
{
    u32 index = fieldA0;                                    // +0xA0
    u32 *entry = (u32 *)(fieldAC + index * 4);               // +0xAC
    PoolSlot *slot = (PoolSlot *)(fieldA8 + index * 0x34);   // +0xA8
    field98b = 0;                                           // +0x98
    if (fieldA4 != field9C && slot != nullptr) {             // +0xA4, +0x9C
        slot->e00f = 0.0f;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
    }
    Sub5D5190((void *)field04, &fieldE4, slot);              // +0x04, +0xE4
    *entry = value;
    u32 count = field9C;                                    // +0x9C
    ++fieldA0;                                              // +0xA0
    if (count <= fieldA0)                                   // +0x9C
        fieldA0 = 0;
    if (fieldA4 < count) {                                  // +0xA4
        ++fieldA4;                                          // +0xA4
    }
}
// 0x004DCFC0 - byte-identical to 0x004DCAB0 apart from its address (a second
// ring owner instance).
// @lift 004DCFC0
// @this edi
// @class SlotRingOwner
// @branches 4
// @indirect 0
// @extra 0xE4
void SlotRingOwner::AcquireSlotB(u32 value)
{
    u32 index = fieldA0;                                    // +0xA0
    u32 *entry = (u32 *)(fieldAC + index * 4);               // +0xAC
    PoolSlot *slot = (PoolSlot *)(fieldA8 + index * 0x34);   // +0xA8
    field98b = 0;                                           // +0x98
    if (fieldA4 != field9C && slot != nullptr) {             // +0xA4, +0x9C
        slot->e00f = 0.0f;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
    }
    Sub5D52E0((void *)field04, &fieldE4, slot);              // +0x04, +0xE4
    *entry = value;
    u32 count = field9C;                                    // +0x9C
    ++fieldA0;                                              // +0xA0
    if (count <= fieldA0)                                   // +0x9C
        fieldA0 = 0;
    if (fieldA4 < count) {                                  // +0xA4
        ++fieldA4;                                          // +0xA4
    }
}
// 0x004DD200 - byte-identical to 0x004DCAB0 apart from its address.
// @lift 004DD200
// @this edi
// @class SlotRingOwner
// @branches 4
// @indirect 0
// @extra 0xE4
void SlotRingOwner::AcquireSlotC(u32 value)
{
    u32 index = fieldA0;                                    // +0xA0
    u32 *entry = (u32 *)(fieldAC + index * 4);               // +0xAC
    PoolSlot *slot = (PoolSlot *)(fieldA8 + index * 0x34);   // +0xA8
    field98b = 0;                                           // +0x98
    if (fieldA4 != field9C && slot != nullptr) {             // +0xA4, +0x9C
        slot->e00f = 0.0f;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
    }
    Sub5D5430((void *)field04, &fieldE4, slot);              // +0x04, +0xE4
    *entry = value;
    u32 count = field9C;                                    // +0x9C
    ++fieldA0;                                              // +0xA0
    if (count <= fieldA0)                                   // +0x9C
        fieldA0 = 0;
    if (fieldA4 < count) {                                  // +0xA4
        ++fieldA4;                                          // +0xA4
    }
}
// 0x004DD2B0 - byte-identical to 0x004DCAB0 apart from its address.
// @lift 004DD2B0
// @this edi
// @class SlotRingOwner
// @branches 4
// @indirect 0
// @extra 0xE4
void SlotRingOwner::AcquireSlotD(u32 value)
{
    u32 index = fieldA0;                                    // +0xA0
    u32 *entry = (u32 *)(fieldAC + index * 4);               // +0xAC
    PoolSlot *slot = (PoolSlot *)(fieldA8 + index * 0x34);   // +0xA8
    field98b = 0;                                           // +0x98
    if (fieldA4 != field9C && slot != nullptr) {             // +0xA4, +0x9C
        slot->e00f = 0.0f;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
    }
    Sub5D5580((void *)field04, &fieldE4, slot);              // +0x04, +0xE4
    *entry = value;
    u32 count = field9C;                                    // +0x9C
    ++fieldA0;                                              // +0xA0
    if (count <= fieldA0)                                   // +0x9C
        fieldA0 = 0;
    if (fieldA4 < count) {                                  // +0xA4
        ++fieldA4;                                          // +0xA4
    }
}
// 0x005E8D30 - walks the update list. For each of count entries it takes the
// entry object's code byte from the table at 0x005E8DA1 and dispatches:
// code 0 calls 0x005E8FB0, code 1 calls vtable slot 3 of the object at
// (16-bit id + base), code 2 does nothing. The 16-bit id array is at +0x0C,
// the base +0x8C, the list at +0x94 (-> +4 -> entry pointers), count +0x98.
// this arrives in ESI.
// @lift 005E8D30
// @this esi
// @class UpdateIterator
// @branches 6
// @indirect 1
// @extra 0x0C
void UpdateIterator::DispatchRange()
{
    if (field8C == 0)                                      // +0x8C
        return;
    if (field98 == 0)                                      // +0x98
        return;
    for (u32 i = 0; i < field98; ++i) {                     // +0x98
        void **slot = (void **)(*(u32 *)(field94 + 4) + i * 4);  // +0x94
        u32 object = *(u32 *)*slot;
        u32 id = (u32)(s32)(s16)ids[i];                     // +0x0C + i*2
        u32 target = id + field8C;                          // +0x8C
        u8 code = *(u8 *)(object + 0x005E8DA1);             // code table in .text
        switch (code) {
        case 0:
            Sub5E8FB0();                                   // 0x005E8FB0
            break;
        case 1:
            ((Updatable *)target)->Dispatch();             // vtable +0x0C
            break;
        case 2:
            break;
        }
    }
}
// 0x004DCC40 - acquire one slot of sub-pool E: element = +0xC0 + index*0x30,
// index +0xD0, cursor +0xD4, count +0xC4, stride +0xC8, busy flag +0xB0.
// Two cursor cases initialise the element differently, then the element is
// stamped with the caller's value and marked in use, and the cursors
// advance/wrap at +0xC4. this arrives in ECX.
// @lift 004DCC40
// @this ecx
// @class SlotRingOwner
// @branches 4
// @indirect 0
void SlotRingOwner::AcquireSlotE(u32 value)
{
    u32 index = fieldD0;                                   // +0xD0
    u32 cursor = fieldD4;                                  // +0xD4
    PoolSlot *slot = (PoolSlot *)(fieldC0 + index * 0x30); // +0xC0
    fieldB0 = 0;                                          // +0xB0
    if (cursor == fieldC4) {                               // +0xC4
        u32 stride = fieldC8;                             // +0xC8
        u32 size = stride * index;
        slot->e08 = size;
        slot->e10 = size;
        slot->e0C = size + stride;
        slot->e18 = 0;
        slot->e14 = 0;
    } else if (slot != nullptr) {
        u32 stride = fieldC8;                             // +0xC8
        u32 size = stride * index;
        slot->e08 = size;
        slot->e0C = size + stride;
        slot->e10 = size;
        slot->e1C = 0;
        slot->e20 = 0;
        slot->e24 = 0;
        slot->e28 = 0;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e18 = 0;
        slot->e14 = 0;
    }
    slot->e04 = value;
    slot->e00 = 1;
    u32 count = fieldC4;                                  // +0xC4
    ++fieldD0;                                            // +0xD0
    if (count <= fieldD0)
        fieldD0 = 0;
    fieldB0 = 0;                                          // +0xB0
    if (fieldD4 < count)                                  // +0xD4
        ++fieldD4;                                        // +0xD4
}
// 0x005E8300 - walks at most the first 0x40 entries of the list at [this+4]
// (limit = min(count, 0x40) with the lift's signed compare), dispatching on
// the entry kind through the byte table at 0x005E83C3: kinds 0/1/5/6 call
// 0x005E8FB0, kind 2 calls vtable slot 3 of (id + base), kind 4 walks the
// list again through 0x005E8D30, kind 3 does nothing. this comes from the
// stack ([ebp+8], ret 4).
// @lift 005E8300
// @this esi   (esi = [ebp+8])
// @class UpdateListWalker
// @branches 11
// @indirect 1
// @extra 0x18
void UpdateListWalker::Run()
{
    if (fieldCC == 0)                                      // +0xCC
        return;
    u32 *owner = (u32 *)field04;                            // +0x04
    u32 count = owner[4];                                  // [owner+0x10]
    s32 over = (s32)count - 0x40;
    u32 limit = 0x40;
    if (over < 0)
        limit = count;
    u16 *id = ids;                                         // +0x18
    for (u32 i = 0; i < limit; ++i) {
        u32 *slot = (u32 *)owner[5];                        // [owner+0x14]
        u32 object = *(u32 *)slot[i];
        u32 target = (u32)(s32)(s16)*id + fieldCC;          // +0xCC
        u8 code = *(u8 *)(object + 0x005E83C3);             // kind table in .text
        switch (code) {
        case 0: case 1: case 5: case 6:
            Sub5E8FB0();                                   // 0x005E8FB0
            break;
        case 2:
            ((Updatable *)target)->Dispatch();             // vtable +0x0C
            break;
        case 4:
            ((UpdateIterator *)target)->DispatchRange();   // 0x005E8D30 (this in ESI)
            break;
        case 3:
            break;
        default:
            // the lift performs a dynamic jump here; not reconstructed
            break;
        }
        ++id;
    }
}
// 0x005E8FB0 - the same walk as 0x005E8300 over the same list, and it is
// itself one of the kind handlers (recursive for kinds 0/1/5/6). this arrives
// in ECX.
// @lift 005E8FB0
// @this esi   (esi = ecx at entry)
// @class UpdateListWalker
// @branches 11
// @indirect 1
// @extra 0x18
void UpdateListWalker::RunLimited()
{
    if (fieldCC == 0)                                      // +0xCC
        return;
    u32 *owner = (u32 *)field04;                            // +0x04
    u32 count = owner[4];                                  // [owner+0x10]
    s32 over = (s32)count - 0x40;
    u32 limit = 0x40;
    if (over < 0)
        limit = count;
    u16 *id = ids;                                         // +0x18
    for (u32 i = 0; i < limit; ++i) {
        u32 *slot = (u32 *)owner[5];                        // [owner+0x14]
        u32 object = *(u32 *)slot[i];
        u32 target = (u32)(s32)(s16)*id + fieldCC;          // +0xCC
        u8 code = *(u8 *)(object + 0x005E9073);             // kind table in .text
        switch (code) {
        case 0: case 1: case 5: case 6:
            Sub5E8FB0();                                   // 0x005E8FB0 (recursive)
            break;
        case 2:
            ((Updatable *)target)->Dispatch();             // vtable +0x0C
            break;
        case 4:
            ((UpdateIterator *)target)->DispatchRange();   // 0x005E8D30 (this in ESI)
            break;
        case 3:
            break;
        default:
            // the lift performs a dynamic jump here; not reconstructed
            break;
        }
        ++id;
    }
}
// 0x004DCEC0 - walks the update list and dispatches each entry's kind
// through the byte table at 0x004DCFA5 into one of the five ring acquires:
// kind 0 -> AcquireSlotA, 1/2/5 -> AcquireSlotB, 3 -> AcquireA,
// 4 -> AcquireSlotE, 6 -> AcquireC, 7 -> nothing. this arrives in ESI, the
// value to store comes from the stack (ret 4).
// @lift 004DCEC0
// @this esi
// @class UpdateIterator
// @branches 11
// @indirect 0
// @extra 0x0C
void UpdateIterator::RunAcquires(u32 param)
{
    if (field8C == 0)                                      // +0x8C
        return;
    if (field98 == 0)                                      // +0x98
        return;
    u16 *id = ids;                                         // +0x0C
    for (u32 i = 0; i < field98; ++i) {                     // +0x98
        void **slot = (void **)(*(u32 *)(field94 + 4) + i * 4);  // +0x94
        u32 object = *(u32 *)*slot;
        u32 target = (u32)(s32)(s16)*id + field8C;          // +0x8C (computed, then discarded)
        (void)target;
        u8 code = *(u8 *)(object + 0x004DCFA5);             // kind table in .text
        switch (code) {
        case 0: AcquireSlotA(param); break;                 // 0x004DCAB0
        case 1: AcquireB(param); break;                     // 0x004DCD00
        case 2: AcquireB(param); break;                     // 0x004DCD00
        case 3: AcquireA(param); break;                     // 0x004DCB60
        case 4: AcquireSlotE(param); break;                 // 0x004DCC40
        case 5: AcquireB(param); break;                     // 0x004DCD00
        case 6: AcquireC(param); break;                     // 0x004DCDE0
        case 7: break;
        default:
            // the lift performs a dynamic jump here; not reconstructed
            break;
        }
        ++id;
    }
}
}
