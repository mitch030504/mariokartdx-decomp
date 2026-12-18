// ---------------------------------------------------------------------------
// UpdateInfo.h - the 0x009B41E8 update-record family and the four-slot ring
// owner (group UpdateInfo of the B09-core partition).
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md. Class names are
// layout mirrors named by role (the symbol map files these under "UpdateInfo");
// the vtable constants in the bodies are the only identity evidence.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
#include "mkdx/core/Pimpl.h"   // SlotPool: the ring methods are shared
namespace mkdx {
// Sub-object constructor of the 0x9B41E8 base (0x004C1F70).
void Sub4C1F70(void *object);          // 0x004C1F70
// Ring insert used by the slot owner (same protocol as 0x005DA3E0).
void Sub5D5190(void *owner, void *lock, void *slot);  // 0x005D5190
void Sub5D52E0(void *owner, void *lock, void *slot);  // 0x005D52E0
void Sub5D5430(void *owner, void *lock, void *slot);  // 0x005D5430
void Sub5D5580(void *owner, void *lock, void *slot);  // 0x005D5580
void Sub5E8FB0();                      // 0x005E8FB0
// Polymorphic view of an update entry (the object whose 16-bit id plus the
// base at +0x8C gives the address): slot 3 of its vtable is dispatched here.
struct Updatable {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Dispatch();           // vtable +0x0C
};
// ---------------------------------------------------------------------------
// UpdateListWalker - the 0x005E8300/0x005E8FB0 walker: [owner+4] holds the
// list object (count +0x10, entries +0x14), +0x18 is the 16-bit id array and
// +0xCC the base added to each id.
// ---------------------------------------------------------------------------
struct UpdateListWalker {
    void Run();                        // 0x005E8300 (this from [ebp+8], ret 4)
    void RunLimited();                 // 0x005E8FB0 (this in ECX)

    u32 field04;                       // +0x04
    u16 ids[0x60];                     // +0x18  (only the base is named)
    u32 fieldCC;                       // +0xCC
};
// ---------------------------------------------------------------------------
// SlotRingOwner - owns four 0x34-byte slot rings (index/count/cur at
// +0x98..+0xAC, parallel u32 array at +0xAC, ring lock at +0xE4). The four
// acquire functions 0x004DCAB0/0x004DCFC0/0x004DD200/0x004DD2B0 are
// byte-identical apart from their addresses.
// ---------------------------------------------------------------------------
struct SlotRingOwner : SlotPool {
    void AcquireSlotA(u32 value);       // 0x004DCAB0
    void AcquireSlotB(u32 value);       // 0x004DCFC0
    void AcquireSlotC(u32 value);       // 0x004DD200
    void AcquireSlotD(u32 value);       // 0x004DD2B0
    void AcquireSlotE(u32 value);       // 0x004DCC40

    u32 field04;                        // +0x04
    u8 fieldB0;                         // +0xB0
    u8 padB1[15];
    u32 fieldC0;                        // +0xC0
    u32 fieldC4;                        // +0xC4
    u32 fieldC8;                        // +0xC8
    u32 fieldD0;                        // +0xD0
    u32 fieldD4;                        // +0xD4
    u8 field98b;                        // +0x98
    u8 pad99[3];
    u32 field9C;                        // +0x9C
    u32 fieldA0;                        // +0xA0
    u32 fieldA4;                        // +0xA4
    u32 fieldA8;                        // +0xA8
    u32 fieldAC;                        // +0xAC
    u32 fieldE4;                        // +0xE4
};
// ---------------------------------------------------------------------------
// UpdateIterator - walks the update list ([+0x94] -> +4 -> entry pointers,
// count +0x98, base +0x8C, 16-bit id array at +0x0C).
// ---------------------------------------------------------------------------
struct UpdateIterator : SlotRingOwner {
    void DispatchRange();              // 0x005E8D30 (this in ESI)
    void RunAcquires(u32 param);        // 0x004DCEC0 (this in ESI)

    u16 ids[0x40];                     // +0x0C
    u32 field8C;                       // +0x8C
    u32 field94;                       // +0x94
    u32 field98;                       // +0x98 (u32 view: SlotRingOwner::field98b is the byte)
};
// ---------------------------------------------------------------------------
// UpdateInfoBase - vtable 0x009B41E8; the record is at least 0xE8 bytes and is
// almost entirely float state (0x004BF2E0 writes it all).
// ---------------------------------------------------------------------------
struct UpdateInfoBase {
    void Construct();                   // 0x004BF2D0 (this in ECX)
    void Init();                        // 0x004BF2E0 (this in EAX)
    void Destroy(bool deleting);        // 0x004BF410 (this in ECX)

    union {
        void *vtable;                   // +0x00
        u32 field00;                    // +0x00
    };
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C
    u32 field10;                        // +0x10
    u32 field14;                        // +0x14
    float field18f;                     // +0x18
    u32 field1C;                        // +0x1C
    u8 field20;                         // +0x20
    u8 pad21[3];
    float field24f;                     // +0x24
    float field28f;                     // +0x28
    float field2Cf;                     // +0x2C
    float field30f;                     // +0x30
    float field34f;                     // +0x34
    float field38f;                     // +0x38
    float field3Cf;                     // +0x3C
    float field40f;                     // +0x40
    float field44f;                     // +0x44
    float field48f;                     // +0x48
    float field4Cf;                     // +0x4C
    float field50f;                     // +0x50
    float field54f;                     // +0x54
    float field58f;                     // +0x58
    float field5Cf;                     // +0x5C
    float field60f;                     // +0x60
    float field64f;                     // +0x64
    float field68f;                     // +0x68
    float field6Cf;                     // +0x6C
    float field70f;                     // +0x70
    float field74f;                     // +0x74
    float field78f;                     // +0x78
    float field7Cf;                     // +0x7C
    float field80f;                     // +0x80
    float field84f;                     // +0x84
    float field88f;                     // +0x88
    float field8Cf;                     // +0x8C
    float field90f;                     // +0x90
    float field94f;                     // +0x94
    float field98f;                     // +0x98
    float field9Cf;                     // +0x9C
    float fieldA0f;                     // +0xA0
    float fieldA4f;                     // +0xA4
    float fieldA8f;                     // +0xA8
    float fieldACf;                     // +0xAC
    float fieldB0f;                     // +0xB0
    float fieldB4f;                     // +0xB4
    float fieldB8f;                     // +0xB8
    float fieldBCf;                     // +0xBC
    union { float fieldC0f; void *fieldC0p; }; // +0xC0
    float fieldC4f;                     // +0xC4
    float fieldC8f;                     // +0xC8
    float fieldCCf;                     // +0xCC
    float fieldD0f;                     // +0xD0
    float fieldD4f;                     // +0xD4
    float fieldD8f;                     // +0xD8
    float fieldDCf;                     // +0xDC
    float fieldE0f;                     // +0xE0
    float fieldE4f;                     // +0xE4
    void InitRecord(); // recovered from UpdateInfo.cpp
};
// Constants of the scaled-word helper 0x0076A6F0.
extern float g_minValue;              // 0x00992668 (lower clamp bound)
extern double g_scaleA;               // 0x00A17A00
extern double g_scaleB;               // 0x00A177D8 (second multiplier)
// 0x0076A6F0 - clamp to [g_minValue, 1.0], scale, truncate, store a word.
void UpdateScaledWord(float value);
// ---------------------------------------------------------------------------
// The three record samplers 0x005D52E0 / 0x005D5430 / 0x005D5580: each reads
// a range pair from the source, draws a value with the xorshift state, writes
// the 16.16 fixed-point result into a ring slot and runs the matching record
// filler. this = the source in ESI, the state in ECX, the slot on the stack.
// ---------------------------------------------------------------------------
// xorshift128 state with a byte enable at +0x10 (exact offsets from the lift).
struct XorShiftState {
    u32 s0;                           // +0x00
    u32 s1;                           // +0x04
    u32 s2;                           // +0x08
    u32 s3;                           // +0x0C
    u8 enabled;                       // +0x10
};
// Source object of the samplers and fillers. Every offset is exact from the
// lifts; the roles are inferred (LIKELY). The fields overlap by design: the
// three samplers read different windows of the same block, and the low byte
// of +0x4C/+0x50 is read as a flag.
struct CameraSampleSource {
    u8 field0C;                       // +0x0C  bit 0 copied into the record
    u8 pad0D[0x2F];
    s32 field3C;                      // +0x3C  range B center of sampler 0/2
    s32 field40;                      // +0x40  range B amplitude of 0/2, center of 1
    s32 field44;                      // +0x44  range A center of 0/2, amplitude of 1
    s32 field48;                      // +0x48  range A amplitude of 0/2, center of 1
    u32 field4C;                      // +0x4C  low byte: flag of sampler 0/2; range A amplitude of 1
    u32 field50;                      // +0x50  low byte: flag of sampler 1
    u8 pad54[0x28];
    s32 field7C;                      // +0x7C  gate of 0x005DA3E0
    s32 field80;                      // +0x80  gate of filler 0
    u8 pad84[0x08];
    s32 field8C;                      // +0x8C  count of filler 0
    s32 field90;                      // +0x90  period of filler 0
    s32 field98;                      // +0x98  length of filler 0, gate of filler 1
    u8 pad9C[0x08];
    s32 fieldA4;                      // +0xA4  count of filler 1
    s32 fieldA8;                      // +0xA8  period of filler 1, override of sampler 0
    s32 fieldB0;                      // +0xB0  length of filler 1
    s32 fieldC0;                      // +0xC0  override of sampler 1
    u8 padC4[0x24];
    s32 fieldE8;                      // +0xE8  gate of filler 2
    u8 padEC[0x08];
    s32 fieldF4;                      // +0xF4  count of filler 2
    s32 fieldF8;                      // +0xF8  period of filler 2
    s32 field100;                     // +0x100  length of filler 2
    u8 pad104[0x0C];
    s32 field110;                     // +0x110  override of sampler 2
};
// Range helpers of 0x005E7C30 (outside the reconstructed set for now).
void Sub5E8120(void *self, u32 arg0, u32 *list, u32 zero);   // 0x005E8120 (self in EAX)
void UpdateRangeProcess(void *owner, u32 start, u32 count);   // 0x004C4210
void UpdateRecordPair(void *list, void *record, void *next, u32 *index);  // 0x004C6C30
// Per-type sub-record initializers of 0x004C4210 (outside the batch; named by
// the cursor stride each one consumes, role not established).
void InitSub18(void *cursor);                                            // 0x005DBAE0
void InitSub58(void *cursor, void *object, void *ownerPart);              // 0x005DAEE0
void InitSub4C(void *cursor, void *object, void *ownerPart);              // 0x004C83A0 (this = cursor)
void InitSub38(void *cursor, void *object);                               // 0x005DA940
float SampleSub(void *objectPart, float value);                           // 0x004C3FD0
void InitSub78(void *cursor, void *object);                               // 0x005DAA70
void InitSub20(void *cursor, void *ownerPart);                            // 0x005DB140
void UpdateRangeAcquire(u32 index, void *owner, u32 zero);    // 0x004C6AA0 (index in EAX)
void UpdateListRun(UpdateListWalker *walker);                 // 0x005E8300 (alias of Run)
// 0x004C6AA0 / 0x004DD070 - per-record acquire dispatch (owner, start, index
// on the stack; the twins differ only in stride and type table).
void AcquireRange164(void *owner, u32 start, u32 index);      // 0x004C6AA0
void AcquireRangeF8(void *owner, u32 start, u32 index);       // 0x004DD070
void Sample0(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng);  // 0x005D52E0
void Sample1(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng);  // 0x005D5430
void Sample2(CameraSampleSource *src, PoolSlot *record, XorShiftState *rng);  // 0x005D5580
// Record fillers: EAX = record, EDX = source (outside this batch).
void RecordFill0(PoolSlot *record, CameraSampleSource *source);  // 0x005DA760
void RecordFill1(PoolSlot *record, CameraSampleSource *source);  // 0x005DA7E0
void RecordFill2(PoolSlot *record, CameraSampleSource *source);  // 0x005DA860
// YUY2 -> ARGB converter 0x00871170: final state written for the next call.
extern u32 g_yuvWidth;                // 0x00A79B10
extern u32 g_yuvHeight;               // 0x00A79B14
extern u32 g_yuvStride;               // 0x00A79B18
// 0x00871170 - converts width*height YUY2 pairs into two ARGB pixels each,
// writing bottom-up from two destination pointers.
void ConvertYuy2ToArgb(u8 *dst, u32 unused, const u8 *src, u32 stride, u32 width, u32 height);
// ---------------------------------------------------------------------------
// UpdateColorSource - the 0x194 block read by 0x005E9E10 (this in EDI, output
// buffer on the stack, ret 4). The update-record class at vtable 0x009B41E8 is
// only 0xE8 bytes, so this is a different (larger) owner object; field roles are
// LIKELY, named by the way the three state variants use them.
// ---------------------------------------------------------------------------
struct UpdateColorSource {
    void Build(u8 *out);              // 0x005E9E10 (this in EDI)

    u32 state194;                     // +0x194  variant selector (0, 1, 3)
    s32 scale198;                     // +0x198  integer scale multiplied into each step
    u32 table19C;                     // +0x19C  index into g_updateTable
    u32 wrap1A0;                      // +0x1A0  wrap flag when the search runs past the end
    u32 count1A4;                     // +0x1A4  record count
    u32 entries1A8;                   // +0x1A8  record array (0x14-byte records)
};
// Global ramp state of 0x005E9E10: a one-shot flag word, the fallback entry and
// the four float slots filled from the x87 stack.
extern u32 g_updateFlags;             // 0x00EC2AF8
extern u32 g_updateFallback;          // 0x00EC2AFC
extern float g_updateScale0;          // 0x00EC2B00
extern float g_updateScale1;          // 0x00EC2B04
extern float g_updateScale2;          // 0x00EC2B08
extern float g_updateScale3;          // 0x00EC2B0C
extern u32 g_updateTable[];           // 0x00AA0C0C  palette objects by index
extern double g_updateStep;          // 0x00A176C8  step limit (double)
// Record init used by 0x005E9E10 (the class method 0x004BF2E0 under a name the
// self-check can resolve).
void UpdateInfoInit(UpdateInfoBase *record);         // 0x004BF2E0
}
