// Pimpl.cpp - continuation of the Pimpl group (the 0x0082xxxx task nodes and
// the 0x005F5xxx device release path); see include/mkdx/core/Pimpl.h.
//
// The nine functions reconstructed by the first continuation (0x005F5040,
// 0x005F5390, 0x005F53E0, 0x005F5650, 0x005F5C30, 0x00607B20, 0x00820660,
// 0x00820700, 0x00820730) are not repeated here.
#include "mkdx/core/Pimpl.h"
#include "mkdx/core/UpdateInfo.h"
#include "mkdx/core/boot.h"
#include "mkdx/core/clTaskManager.h"
namespace mkdx {
void *g_iat94313C;
typedef void (*GuestFn1)(void *);
typedef void (*GuestFn2)(void *, int);
typedef void (*GuestFnAlloc)(u32 size, u32 flags);
typedef u32 (*GuestFnPtrFill)(u32 *outPair);
typedef void (*GuestFnPair)(u32 a, u32 b);
// One xorshift128 step (same state layout as the UpdateInfo samplers).
static void NextRandom(XorShiftState *rng)
{
    u32 t = rng->s0 ^ (rng->s0 << 11);
    rng->s0 = rng->s1;
    rng->s1 = rng->s2;
    rng->s2 = rng->s3;
    rng->s3 = (((rng->s3 >> 11) ^ t) >> 8) ^ rng->s3 ^ t;
}
// One draw in [centre - amplitude, centre + amplitude).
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
// 0x00430170 - constructor of the display-mode list. It counts the block,
// clears the float/flag head, sets the eight descriptor words to 4 and their
// eight partners to -1, allocates the 0x14-byte list node and links it at
// +0x5C. When the allocation fails it resets the display mode, formats the
// failure into the static message buffer and shows a message box. this
// arrives in ESI and is returned in EAX (not modelled: the C++ declaration
// is void).
// @lift 00430170
// @this esi
// @class DisplayModeList
// @branches 1
// @indirect 4
// @extra 0x00, 0x08, 0x10
void DisplayModeList::Build()
{
    ++g_liveBlockCount;                                // 0x00EAF02C
    field08f = 0.0f;                                   // +0x08
    field10f = 0.0f;                                   // +0x10
    field00 = 0;                                       // +0x00
    field04 = 0;                                       // +0x04
    field0C = 0;                                       // +0x0C
    field14 = 0;                                       // +0x14
    field38 = 0xFFFFFFFFu;                             // +0x38
    field3C = 0xFFFFFFFFu;                             // +0x3C
    field40 = 0xFFFFFFFFu;                             // +0x40
    field44 = 0xFFFFFFFFu;                             // +0x44
    field48 = 0xFFFFFFFFu;                             // +0x48
    field4C = 0xFFFFFFFFu;                             // +0x4C
    field50 = 0xFFFFFFFFu;                             // +0x50
    field54 = 0xFFFFFFFFu;                             // +0x54
    field58 = 0;                                       // +0x58
    field5C = 0;                                       // +0x5C
    field16 = 4;                                       // +0x16
    field1A = 4;                                       // +0x1A
    field1E = 4;                                       // +0x1E
    field22 = 4;                                       // +0x22
    field26 = 4;                                       // +0x26
    field2A = 4;                                       // +0x2A
    field2E = 4;                                       // +0x2E
    field32 = 4;                                       // +0x32
    DisplayModeNode *node = (DisplayModeNode *)g_malloc(0x14);  // [0x00943374]
    if (node != nullptr) {
        node->next04 = 0;                              // +0x04
        node->next08 = 0;                              // +0x08
        node->next0C = 0;                              // +0x0C
        node->flag10 = 0;                              // +0x10
        node->owner = (u32)this;                        // +0x00
        field5C = (u32)node;                            // +0x5C
    } else {
        g_changeDisplaySettings(nullptr, 0);            // [0x0094365C]
        char *buffer = (char *)g_messageBuffer;         // [0x00EAB8A0] static message buffer
        g_sprintf(buffer, "malloc fail size(%d), cnt(%d)", 0x14, g_liveBlockCount);  // [0x009434CC]
        g_messageBox(nullptr, buffer, "malloc error!!", 0x51000);  // [0x00943658]
        field5C = 0;                                   // +0x5C
    }
}
// 0x005DA3E0 - ring insert for the SlotPool family (same protocol as the
// UpdateInfo record samplers): clears the record byte at +0x2E, copies bit 0
// of the source +0x0C, draws two random ranges (+0x44/+0x48 and +0x3C/+0x40),
// stores them as 16.16 fixed point at +0x1C/+0x20, derives the reciprocal at
// +0x28, samples the camera axis (0x005DF750 with the record in EAX and the
// source in EDX) and, when the source gate +0x7C is 1, overrides the record
// with +0xA4. this arrives in ESI, the xorshift state in ECX, the record on
// the stack (ret 4).
// @lift 005DA3E0
// @this esi
// @class CameraSampleSource
// @branches 5
// @indirect 0
void RingInsertCameraRecord(void *owner, void *rng, PoolSlot *record)
{
    CameraSampleSource *src = (CameraSampleSource *)owner;
    XorShiftState *random = (XorShiftState *)rng;
    record->e2E = 0;                                   // +0x2E
    record->e2Clo = (u8)(src->field0C & 1);             // +0x2C
    s32 drawA = RandomRange(random, src->field44, src->field48);
    s32 valueA = drawA > 0 ? drawA : 0;
    record->e20 = 0;                                   // +0x20
    record->e1C = (u32)valueA << 16;                    // +0x1C  16.16
    s32 drawB = RandomRange(random, src->field3C, src->field40);
    s32 valueB = drawB > 0 ? drawB : 0;
    record->e24f = 1.0f;                                // +0x24
    record->e2D = 1;                                   // +0x2D
    float scaled = (float)((double)(s32)record->e1C * g_fixedOne);  // [0xA178F8]
    record->e28f = 1.0f / scaled;                       // +0x28
    record->e20 -= (u32)valueB << 16;                   // +0x20
    CameraAxisSample((AxisSample *)record, (CameraAxis *)src);  // 0x005DF750
    if (src->field7C == 1) {                            // +0x7C
        record->e18f = 0.0f;                            // +0x18
        record->e14 = (u32)src->fieldA4;                // +0x14
    }
}
// 0x00607C50 - dongle USB refresh (this in ESI, no stack arguments, returns
// the valid flag in AL). Contract from docs/plans/re/coin-e19-refresh.md and
// boot-hardware-gates.md §2.2: probe the state at +0x70, walk the 12-digit
// UTF-16 serial at +0x498, validate 4/1/1/2/4 against 2710 / {0..4,9} / 02 /
// the commissioned 9999/9/99 branch, compare _mktime64(_localtime64(now))
// and the 5-day (0x69780 s) cache freshness against +0xCE4, then mirror the
// serial into the cached block at +0x54. E19: 0x52 generic, 0x53 shape,
// 0x54 refresh. The /GS cookie epilogue is the only unreconstructed part.
// @lift 00607C50
// @this esi
// @class RenderDevice
// @branches 46
// @indirect 13
bool RenderDevice::RefreshDongle()
{
    ErrorQueue *queue = *(ErrorQueue **)g_errorQueue;  // [0xAAAC3C] (this in EDI for Emit)
    u32 status = Sub8B17B0((u8 *)this + 0x70);          // 0x008B17B0
    u8 valid = 0;                                      // [ebp-0x61]
    u8 changed = 0;                                    // [ebp-0x62]

    if (status != 1 || fieldCE8 != 0) {                 // L_006080A5 / L_006080A7
        if ((s32)status > 0 || fieldCE8 == 0x54) {
            ErrorQueueEmit(queue, 0x54);               // E19-12
            fieldCE8 = 0x54;                           // +0xCE8
            return false;
        }
        if ((s32)status <= 0 || fieldCE8 == 0x52) {
            ErrorQueueEmit(queue, 0x52);               // E19-10
            fieldCE8 = 0x52;                           // +0xCE8
            return false;
        }
        if (fieldCE8 == 0x53) {
            ErrorQueueEmit(queue, 0x53);               // E19-11
            fieldCE8 = 0x53;                           // +0xCE8
        }
        return false;
    }

    // ---- clock and cache freshness ----
    u64 now = 0;                                       // [ebp-0x70] time_t
    g_clockRead((u32)(uintptr_t)&now);                  // 0x009433AC _time64
    g_localtime(&now);                                 // 0x009433A0 _localtime64
    u8 oldCE0 = fieldCE0;                              // [ebp-0x63] +0xCE0
    u32 stamp = fieldCE4;                              // [ebp-0x7C] +0xCE4
    if (stamp != 0) {
        u32 lo = (u32)now - stamp;                      // sub ecx, eax
        u32 hi = (u32)(now >> 32) - ((u32)now < stamp ? 1 : 0);  // sbb
        if ((s32)hi >= 0 && (hi != 0 || lo > 0x69780))
            fieldCE0 = 0;                              // stale: E19-11 later
    }

    // ---- serial scan: length up to the first zero word ----
    u16 *scan = (u16 *)((u8 *)this + 0x498);            // [esi+0x498]
    u16 *endScan = scan + 1;                            // edx = eax + 2
    u16 word;
    do {
        word = *scan++;                                // mov cx, [eax]; add eax, 2
    } while (word != 0);
    u32 length = (u32)(scan - endScan) >> 1;            // sub; sar 1

    if (length == 0xC) {                                // 12 UTF-16 digits
        // Digit set: the descriptor block at 0x9BA8FC ("0123456789").
        u32 digits[6];
        digits[0] = g_dongleDescriptor[0];              // [0x9BA8FC]
        digits[1] = g_dongleDescriptor[1];              // [0x9BA900]
        digits[2] = g_dongleDescriptor[2];              // [0x9BA904]
        digits[3] = g_dongleDescriptor[3];              // [0x9BA908]
        digits[4] = g_dongleDescriptor[4];              // [0x9BA90C]
        *(u16 *)&digits[5] = *(u16 *)&g_dongleDescriptor[5];  // [0x9BA910]
        if (g_wcsspn((const u16 *)((u8 *)this + 0x498), (const u16 *)digits) == 0xC) {
            u16 pattern[0x10];                         // [ebp-0x24] (0x20 bytes)
            // Each wcsncpy_s is preceded by a fill of the whole pattern with
            // the repeated word value (always 0 here, from a zeroed register).
            for (u32 i = 0; i < 8; ++i)
                ((u32 *)pattern)[i] = 0;
            g_wcsncpy_s(pattern, 0x10, (const u16 *)((u8 *)this + 0x498), 4);  // 0x009433BC
            u32 f1 = (u32)g_wtoi(pattern);              // [ebp-0x7C], 0x00943360
            g_wcsncpy_s(pattern, 0x10, (const u16 *)((u8 *)this + 0x4A0), 1);
            u32 f2 = (u32)g_wtoi(pattern);              // [ebp-0x8C]
            g_wcsncpy_s(pattern, 0x10, (const u16 *)((u8 *)this + 0x4A2), 1);
            u32 f3 = (u32)g_wtoi(pattern);              // [ebp-0x78]
            g_wcsncpy_s(pattern, 0x10, (const u16 *)((u8 *)this + 0x4A4), 2);
            u32 f4 = (u32)g_wtoi(pattern);              // ebx and [ebp-0x78]
            g_wtoi((const u16 *)((u8 *)this + 0x4A8));  // 4-digit tail, result unused

            if (f1 != 0xA96)                            // 2710
                valid = 0;
            if (f4 > 3 && f4 != 9 && f4 != 4)
                valid = 0;
            if (f4 != 2)
                valid = 0;
            else if (valid != 0) {
                fieldCE0 = 0;                          // L_00607F81
                fieldCDC = 0;
                goto tail;
            }
            if (fieldCDC == 0) {                       // [esi+0xCDC]
                fieldCE0 = 0;                          // L_00607F81
                fieldCDC = 0;
                goto tail;
            }
            valid = 1;
            if (f1 != 0x270F)                           // 9999
                valid = 0;
            if (f2 != 0)                               // [ebp-0x8C]
                valid = 0;
            if (f3 != 9)                               // [ebp-0x78]
                valid = 0;
            if (f4 != 0x63)                            // 99
                valid = 0;

            // _mktime64 on a tm-shaped request (only the fields the lift
            // initialises are named; the roles follow the standard tm layout).
            u32 request[9];                            // [ebp-0x60]
            request[0] = 0;                            // [ebp-0x60] tm_sec
            request[1] = 0;                            // [ebp-0x5C] tm_min
            request[2] = 0;                            // [ebp-0x58] tm_hour
            request[3] = 1;                            // [ebp-0x54] tm_mday
            request[4] = 0;                            // [ebp-0x50] tm_mon
            request[5] = 0x71;                         // [ebp-0x4C] tm_year
            request[6] = 0;                            // [ebp-0x48] tm_wday
            request[7] = 0;                            // [ebp-0x44] tm_yday
            request[8] = 0;                            // [ebp-0x40] tm_isdst
            u32 converted = (u32)g_mktime64(request);   // 0x009433A4
            if (converted == (u32)-1) {
                valid = 0;
            } else {
                s32 hi32 = (s32)(now >> 32);            // [ebp-0x6C]
                bool ordered = true;
                if (hi32 < 0)
                    ordered = false;
                // The lift's `ja` compares 0 with the low word (0 > low,
                // unsigned): never taken, so nothing follows here.
                if (ordered) {
                    if (stamp != 0) {                  // L_00607F4C
                        u32 lo2 = (u32)now - stamp;     // ebx - [ebp-0x7C]
                        u32 hi2 = (u32)(now >> 32) - ((u32)now < stamp ? 1 : 0);
                        fieldCE4 = hi2;                // [ebp-0x84] stored back
                        if ((s32)hi2 >= 0 && (hi2 != 0 || lo2 > 0x69780))
                            valid = 0;
                    }
                }
            }
            if (valid != 0)
                changed = 1;                           // [ebp-0x62]
        }
    }

tail:                                              // L_00607F8F
    if ((u16)field54 == 0) {                            // cached block empty, +0x54
        // Copy the serial block into the cached block at +0x54 and split the
        // first fields into +0x2A/+0x2E/+0x32/+0x38/+0x3C/+0x40.
        u32 *cache = (u32 *)((u8 *)this + 0x54);
        cache[0] = field498;                            // +0x498
        cache[1] = field49C;                            // +0x49C
        cache[2] = field4A0;                            // +0x4A0
        cache[3] = field4A4;                            // +0x4A4
        cache[4] = field4A8;                            // +0x4A8
        cache[5] = field4AC;                            // +0x4AC
        field2A = cache[0];                            // +0x2A
        field2E = cache[1];                            // +0x2E
        field32 = cache[2];                            // +0x32
        field38 = field60;                            // +0x38
        field3C = field64;                            // +0x3C
        field40 = field68;                            // +0x40
        if (changed != 0 && fieldCE4 == 0) {            // stamp == 0
            fieldCE4 = (u32)now;                       // [ebp-0x70]
            SaveDongleCache(this);                     // 0x00608130
        }
    }
    if (oldCE0 != fieldCE0)                             // valid byte changed
        SaveDongleCache(this);                         // 0x00608130

    // Compare the cached block (+0x54) with the live serial block (+0x498).
    u16 *cached = (u16 *)((u8 *)this + 0x54);           // edi
    u16 *live = (u16 *)((u8 *)this + 0x498);            // eax
    s32 equal = 0;                                     // L_00608048
    for (;;) {
        if (cached[0] != live[0]) {
            equal = -1;                                // L_0060804C
            break;
        }
        if (cached[0] == 0) {
            equal = 0;
            break;
        }
        if (cached[1] != live[1]) {
            equal = -1;
            break;
        }
        cached += 2;
        live += 2;
        if (cached[-1] == 0) {                          // test cx, cx (second word)
            equal = 0;
            break;
        }
    }
    if (equal != 0 || fieldCE8 != 0x53) {
        ErrorQueueEmit(queue, 0x53);
        fieldCE8 = 0x53;                               // +0xCE8
    }
    if (valid == 0 || fieldCE8 == 0x53) {
        ErrorQueueEmit(queue, 0x53);
        fieldCE8 = 0x53;                               // +0xCE8
    }
    CookieCheck(0);                                    // 0x008C68A1 /GS epilogue
    return valid != 0;                                 // xor al, al / mov al, [ebp-0x61]
}
// 0x005F57D0 - vtable slot 1 of the device (vtable 0x009B4EF0+4; the symbol map
// files it as Pimpl__dtor_delete_009B4EF0). It rebuilds the reset/dispatch
// block at [esp+0x54] (vtable 0x009B4EAC), seeds it from +0x1C/+0x20, initialises
// the +0x28 sub-object, samples the QPC/QPF pair and drives the +0x24
// dispatchable through its vtable while keeping the 8 ms frame budget (+0x40)
// and the maximum interval (+0x44). "INTERVAL %lu" is formatted into +0x74.
// The SEH frame (handler 0x0090C533) is compiler scaffolding for the local
// block and is not reconstructed.
// @lift 005F57D0
// @this ebx
// @class RenderDevice
// @extra 0x24, 0x28, 0x38, 0x50, 0x5A
// @branches 23
// @indirect 28
void RenderDevice::Shutdown()
{
    // The 0x48-byte local block at [esp+0x54] (vftable 0x009B4EAC). Offsets are
    // relative to the block base.
    struct ResetBlock {
        void *resetVtable;             // +0x00
        u32 r04;                   // +0x04
        u32 r08;                   // +0x08
        u32 r0C;                   // +0x0C
        u32 r10;                   // +0x10
        u32 r14;                   // +0x14
        u32 r18;                   // +0x18
        u32 r1C;                   // +0x1C
        u32 r20;                   // +0x20
        u32 r24;                   // +0x24
        u32 r28;                   // +0x28
        u32 r2C;                   // +0x2C
        u32 r30;                   // +0x30
        u32 r34;                   // +0x34
        u32 r38;                   // +0x38
        u32 r3C;                   // +0x3C
        u32 r40;                   // +0x40
        u32 r44;                   // +0x44
    };
    ResetBlock block = {};
    u64 freq = 0;                                       // [esp+0x24]
    u64 timerA = 0;                                     // [esp+0x2C]
    u64 timerB = 0;                                     // [esp+0x34]
    u64 timerC = 0;                                     // [esp+0x3C]
    u64 timerD = 0;                                     // [esp+0x44]
    u64 timerE = 0;                                     // [esp+0x4C]
    u32 scratch10 = 0;                                  // [esp+0x10] byte flag, then this+0x6C
    u32 scratch14 = 0;                                  // [esp+0x14] low byte, then error code
    u32 ticks = 0;                                      // frame budget derived from scratch14
    void *sub = (u8 *)this + 0x24;                       // [esp+0x20] &field24

    block.resetVtable = (void *)0x009B4EAC;                   // [esp+0x54]
    block.r04 = 0;                                  // [esp+0x58]
    block.r08 = 0;                                  // [esp+0x5C]
    block.r18 = 0;                                  // [esp+0x6C]
    block.r1C = 0;                                  // [esp+0x70]
    block.r20 = 0;                                  // [esp+0x74]
    block.r2C = 0;                                  // [esp+0x80]
    block.r30 = 0x2000;                             // [esp+0x84]
    block.r34 = 0x2000;                             // [esp+0x88]
    block.r44 = 0;                                  // [esp+0x98]
    if ((s32)field1C < 0x10)                             // [ebx+0x1C]
        block.r04 = field1C;
    if ((s32)field20 < 6)                                // [ebx+0x20]
        block.r08 = field20;
    u32 sub28 = *(u32 *)((u8 *)this + 0x28);             // [ebx+0x28]
    block.r0C = 1;                                  // [esp+0x60]
    block.r10 = 0;                                  // [esp+0x64]
    block.r14 = 0;                                  // [esp+0x68]
    block.r24 = 1;                                  // [esp+0x78]
    block.r28 = 1;                                  // [esp+0x7C]
    if (sub28 != 0) {
        u32 *s = (u32 *)sub28;
        s[0x0C / 4] = 1;                                // [eax+0x0C]
        s[0x24 / 4] = 1;                                // [eax+0x24]
        s[0x28 / 4] = 1;                                // [eax+0x28]
        s[0x04 / 4] = block.r04;                    // [eax+4] = esi (clamped +0x1C)
        s[0x08 / 4] = block.r08;                    // [eax+8] = edx (clamped +0x20)
        s[0x10 / 4] = 0;                                // [eax+0x10]
        s[0x14 / 4] = 0;                                // [eax+0x14]
        s[0x18 / 4] = 0;                                // [eax+0x18]
        s[0x1C / 4] = 0;                                // [eax+0x1C]
        s[0x20 / 4] = 0;                                // [eax+0x20]
        s[0x2C / 4] = 0;                                // [eax+0x2C]
        s[0x30 / 4] = 0x2000;                           // [eax+0x30]
        s[0x34 / 4] = 0x2000;                           // [eax+0x34]
    }

    ((u32 (*)(void *))g_iat943190)(&timerA);             // 0x00943190 QueryPerformanceCounter
    field30 = (u32)timerA;                              // +0x30
    field34 = (u32)(timerA >> 32);                       // +0x34
    field44 = 0;                                        // +0x44
    void *handle = (void *)field04;                      // +0x04
    ((void (*)(void *, u32))g_iat9431C0)(*(void **)((u8 *)handle + 4), (u32)-1);  // [0x9431C0]
    scratch10 = *(u8 *)((u8 *)handle + 0x12);            // [esp+0x10] = cl
    ((void (*)(void *, u32))g_iat943180)(*(void **)((u8 *)handle + 4), scratch10);  // [0x943180]
    if ((u8)scratch10 != 0)
        goto L_005F5B79;

L_005F5909:                                             // retry loop
    sub = (u8 *)this + 0x24;
    if (!((bool (*)(void *))((u32 *)*(void **)sub)[0x0C / 4])(sub))  // [[field24]+0xC]
        goto L_005F5A11;

    ((u32 (*)(void *))g_iat943190)(&timerD);             // [esp+0x44]
    ((u32 (*)(void *))g_iat943190)(&timerA);             // [esp+0x2C]
    ((u32 (*)(void *))g_iat94318C)(&freq);               // [esp+0x24] QueryPerformanceFrequency
    double ratio;
    if (((u32)freq | (u32)(freq >> 32)) != 0) {
        // x87: fild freq; fild timerD; fdiv -> timerD/freq;
        //      fild [ebx+0x30]; fdivrp -> field30_64/freq; fsubrp -> difference
        ratio = (double)(s64)timerD / (double)(s64)freq
              - (double)(s64)(((u64)field34 << 32) | field30) / (double)(s64)freq;
    } else {
        ratio = 0.0;                                    // fldz
    }
    // fmul [0xA179B0] (1000.0) then fistp qword with the round-to-zero control
    // word; only the low dword is kept.
    scratch14 = (u32)(s64)(ratio * g_intervalScale);
    ticks = scratch14 >= 8 ? 0 : 8 - scratch14;
    field40 = ticks;                                    // +0x40
    if (field44 > scratch14)                            // [ebx+0x44]
        ;                                               // keep the maximum
    else
        field44 = scratch14;
    ((void (*)(u32, u32))g_iat94313C)(ticks, 1);         // [0x94313C]
    ((u32 (*)(void *))g_iat943190)(&timerB);             // [esp+0x34]
    field30 = (u32)timerB;                              // +0x30
    field34 = (u32)(timerB >> 32);                       // +0x34
    ((void (*)(void *, u32))g_iat9431C0)((void *)field70, (u32)-1);   // Wait [0x9431C0]
    if (field48 != 0)                                   // +0x48
        field48 = 0;
    if (field74 != 0) {                                 // +0x74
        // Formatter: buffer +0x74, format 0x009B4E4C "INTERVAL %lu", arg +0x40.
        ((int (*)(void *, void *, u32))g_iat943450)((void *)field74, (void *)0x009B4E4C, field40);
    }
    ((void (*)(void *))g_iat943180)((void *)field70);    // [0x943180]
    goto L_005F5AEC;

L_005F5A11:
    ((void (*)(u32, u32))g_iat94313C)(0x3E8, 1);         // [0x94313C]
    ((void (*)(void *, u32))g_iat9431C0)((void *)field70, (u32)-1);   // Wait [0x9431C0]
    ((u32 (*)(void *))g_iat943190)(&timerE);             // [esp+0x4C]
    ((u32 (*)(void *))g_iat94318C)(&freq);               // [esp+0x2C] frequency
    if (((u32)freq | (u32)(freq >> 32)) != 0) {
        // x87: the same ratio with timerE and [ebx+0x38], then
        //      fcomp [0x99A708] (30.9); CF set -> L_005F5B48
        double r = (double)(s64)timerE / (double)(s64)freq
                 - (double)(s64)(((u64)field34 << 32) | field38) / (double)(s64)freq;
        if (r < g_intervalThreshold)
            goto L_005F5B48;
    }

    ((void (*)(void *))g_iat943180)((void *)field70);    // [0x943180]
    sub = (u8 *)this + 0x24;
    if (!((bool (*)(void *))((u32 *)*(void **)sub)[0x10 / 4])(sub)) {  // [[field24]+0x10]
        // [[field24]+0x14] with [esp+0x14] = 0x61
        scratch14 = 0x61;
        ((void (*)(void *, u32))((u32 *)*(void **)sub)[0x14 / 4])(sub, scratch14);
        goto L_005F5B1B;
    }
    if (Sub854050() != 0) {                              // 0x00854050
        if (Sub8542B0() != 0)                            // 0x008542B0
            goto L_005F5ACB;
    }
    scratch14 = 0x61;
    ((void (*)(void *, u32))((u32 *)*(void **)sub)[0x14 / 4])(sub, scratch14);
    goto L_005F5B1B;

L_005F5ACB:
    ((u32 (*)(void *))g_iat943190)(&timerC);             // [esp+0x3C]
    field30 = (u32)timerC;                              // +0x30
    field34 = (u32)(timerC >> 32);                       // +0x34

L_005F5AEC:
    if (field4B == 1) {                                  // +0x4B
        if (Sub5F5C80((u8 *)this + 0x50) != 0)           // 0x005F5C80, arg &field50
            goto L_005F5B13;
    }
    // L_005F5B06
    scratch14 = Sub5F5D00(this, (u8 *)this + 0x5A);      // 0x005F5D00 (this, &field5A)
    if (scratch14 == 0)
        scratch14 = 0;
L_005F5B13:
    if (scratch14 != 0)
        goto L_005F5B66;

L_005F5B1B:
    handle = (void *)field04;                        // +0x04
    ((void (*)(void *, u32))g_iat9431C0)(*(void **)((u8 *)handle + 4), (u32)-1);  // [0x9431C0]
    scratch10 = (u8) * (u8 *)((u8 *)handle + 0x12);       // [esp+0x10] = dl
    ((void (*)(void *, u32))g_iat943180)(*(void **)((u8 *)handle + 4), scratch10);  // [0x943180]
    if ((u8)scratch10 == 0)
        goto L_005F5909;
    goto L_005F5B60;

L_005F5B48:
    if (scratch14 == 0)
        scratch14 = 0x61;
    ((void (*)(void *))g_iat943180)((void *)field70);    // [0x943180]

L_005F5B60:
    if (scratch14 == 0)
        goto L_005F5B79;

L_005F5B66:
    // Error emit: this = *[0xAAAC3C], code = scratch14.
    ErrorQueueEmit(*(ErrorQueue **)g_errorQueue, scratch14);  // 0x006095C0

L_005F5B79:
    ((void (*)(void *, u32))g_iat9431C0)((void *)field70, (u32)-1);   // Wait [0x9431C0]
    scratch10 = (u32)((u8 *)this + 0x6C);                // [esp+0x10] = this + 0x6C
    block.r44 = 1;                                  // [esp+0x98]
    if (scratch14 != 0) {
        ((void (*)(void *, u32))g_iat9431C0)((void *)field70, (u32)-1);   // Wait
        field18 = scratch14;                            // [ebx+0x18]
        ((void (*)(void *))g_iat943180)((void *)field70);  // [0x943180]
    }
    sub = (u8 *)this + 0x24;
    ((void (*)(void *))((u32 *)*(void **)sub)[0x14 / 4])(sub);   // [[field24]+0x14]
    ((void (*)(void *))g_iat943180)(*(void **)(scratch10 + 4));      // [0x943180]
}
// 0x00820920 - vtable slot 2 of the device (vtable 0x00A0F7D0+8; the symbol map
// files it as Pimpl__vslot2_00A0F7D0). A switch on +0x24 selects one of four
// emitters that append 0x48-byte keyframe entries through 0x008883A0:
//   0: a 16 x 8 grid (0x55 x 0x60 steps) over a 0x550 x 0x300 area, with a
//      byte ramp at command +0x9C;
//   1: a 0x18 x 0x0E grid (0x3C steps) after transforming the block at +0x58;
//   2: one entry with colour 0xFFFFFFFF;
//   3: a column of entries at Fibonacci-like offsets until the table is full,
//      advancing the object's +0x28 value.
// The x87 chains only produce 0.0/1.0 or integer-counter floats; they are
// folded to those values and the stack slots are named in comments.
// @lift 00820920
// @this edi
// @class RenderDevice
// @branches 14
// @indirect 0
void RenderDevice::EmitSlot2()
{
    CameraCommand cmd = {};

    switch (field24) {                                  // +0x24
    case 0: {                                           // L_00820952
        cmd.c58 = 0x010101;                          // [esp+0x78]
        cmd.c5C = 0x010101;                          // [esp+0x7C]
        cmd.c60 = 0x01000001;                        // [esp+0x80]
        cmd.c64 = 0x0101;                            // [esp+0x84]
        cmd.c68 = 0x010001;                          // [esp+0x88]
        cmd.c6C = 0;                                // [esp+0x8C]
        cmd.c9C = 0x33221100;                        // [esp+0xBC]
        cmd.cA0 = 0x77665544;                        // [esp+0xC0]
        cmd.cA4 = 0xBBAA9988;                        // [esp+0xC4]
        cmd.cA8 = 0xFFEEDDCC;                        // [esp+0xC8]
        Sub8899D0(&cmd);                                // 0x008899D0
        // x87: fld1, fldz -> st0 = 1.0, st1 = 0.0 (reloaded per row at L_00820A10)
        for (s32 row = 0; row < 0x300; row += 0x60) {    // [esp+0x10], do/while
            float rowValue = (float)row;                 // fild [esp+0x10] -> [esp+0x1C]
            u8 f0 = (u8)cmd.c58;                     // [esp+0x16] = [&cmd+0x58]
            u8 f1 = (u8)(cmd.c58 >> 8);              // [esp+0x15] = [&cmd+0x59]
            u8 f2 = (u8)(cmd.c58 >> 16);             // [esp+0x17] = [&cmd+0x5A]
            u32 rampIndex = 0;                          // esi, reset per row
            for (s32 column = 0; column < 0x550; column += 0x55) {  // [esp+0x18]
                u8 ramp = ((u8 *)&cmd.c9C)[rampIndex];      // [esp+esi+0xBC]
                cmd.cf0C = 0.0f;                          // [esp+0x2C] = x87 st1
                cmd.cf10 = 1.0f;                          // [esp+0x30] = x87 st0
                cmd.cf14 = 1.0f;                          // [esp+0x34] = x87 st0
                cmd.cf18 = 0.0f;                          // [esp+0x38] = x87 st1
                cmd.cf1C = (float)column;                 // fild [esp+0x18]
                cmd.cf20 = rowValue;                      // fld [esp+0x1C]
                cmd.c4Cb = (u8)((s8)f0 * (s8)ramp);     // imul cl, [esp+0x6C]
                cmd.c4D = (u8)((s8)f1 * (s8)ramp);     // [esp+0x6D]
                cmd.c4E = (u8)((s8)f2 * (s8)ramp);     // [esp+0x6E]
                cmd.c08 = 1;                         // [esp+0x28]
                cmd.c34 = 0x55;                      // [esp+0x54]
                cmd.c38 = 0x60;                      // [esp+0x58]
                cmd.c4F = 0xFF;                       // [esp+0x6F]
                ((KeyframeList *)*(void **)field20)->AppendCommand(&cmd);  // 0x008883A0
                ++rampIndex;
            }
        }
        break;
    }
    case 1: {                                           // L_00820ACF
        Sub8899D0(&cmd);                                // 0x008899D0
        void *state = g_sequenceState;                   // [0xEC29C8]
        cmd.c34 = *(u32 *)((u8 *)state + 0x28);      // [esp+0x54]
        cmd.c38 = *(u32 *)((u8 *)state + 0x2C);      // [esp+0x58]
        Sub410180((u8 *)&cmd + 0x58);                    // 0x00410180 (ecx = &[esp+0x78])
        Sub41D9C0((u8 *)&cmd + 0x58);                    // 0x0041D9C0 (eax = &[esp+0x78])
        cmd.cf0C = *(float *)((u8 *)&cmd + 0x58);         // [esp+0x78]
        cmd.cf10 = *(float *)((u8 *)&cmd + 0x5C);         // [esp+0x7C]
        cmd.cf14 = *(float *)((u8 *)&cmd + 0x68);         // [esp+0x88]
        cmd.cf18 = *(float *)((u8 *)&cmd + 0x6C);         // [esp+0x8C]
        cmd.cf1C = *(float *)((u8 *)&cmd + 0x78);         // [esp+0x98]
        cmd.cf20 = *(float *)((u8 *)&cmd + 0x7C);         // [esp+0x9C]
        cmd.c08 = 1;                                // [esp+0x28]
        cmd.c4C = 0xFFB4B4B4;                        // [esp+0x6C]
        ((KeyframeList *)*(void **)field20)->AppendCommand(&cmd);  // 0x008883A0
        s32 rowStep = -0x24;                             // [esp+0x10]
        u32 rows = 0x0E;                                 // [esp+0x18]
        do {
            // L_00820B70: x87 st0 = 1.0, st1 = 0.0 (reloaded at L_00820B90)
            s32 colStep = -0x28;                         // [esp+0x0C]
            u32 cols = 0x18;                             // esi
            do {                                        // L_00820B94
                cmd.cf0C = 0.0f;                         // [esp+0x2C] = x87 st1
                cmd.cf18 = 0.0f;                         // [esp+0x38] = x87 st1
                cmd.cf10 = 1.0f;                         // [esp+0x30] = x87 st0
                cmd.cf14 = 1.0f;                         // [esp+0x34] = x87 st0
                cmd.c08 = 1;                        // [esp+0x28] = ebx
                cmd.c34 = 0x3B;                     // [esp+0x54]
                cmd.c38 = 0x3A;                     // [esp+0x58]
                cmd.c4C = 0xFF000000;                // [esp+0x6C]
                cmd.cf1C = (float)colStep;                // fild [esp+0x0C]
                cmd.cf20 = (float)rowStep;                // fld [esp+0x1C]
                ((KeyframeList *)*(void **)field20)->AppendCommand(&cmd);  // 0x008883A0
                colStep += 0x3C;
                --cols;                             // sub esi, ebx
            } while (cols != 0);
            rowStep += 0x3C;
        } while (--rows != 0);
        break;
    }
    case 2: {                                           // L_00820C0F
        Sub8899D0(&cmd);                                // 0x008899D0
        void *state = g_sequenceState;                   // [0xEC29C8]
        cmd.c34 = *(u32 *)((u8 *)state + 0x28);      // [esp+0x54]
        cmd.c38 = *(u32 *)((u8 *)state + 0x2C);      // [esp+0x58]
        Sub410180((u8 *)&cmd + 0x58);                    // 0x00410180 (ecx = &[esp+0x78])
        Sub41D9C0((u8 *)&cmd + 0x58);                    // 0x0041D9C0 (eax = &[esp+0x78])
        cmd.cf0C = *(float *)((u8 *)&cmd + 0x58);         // [esp+0x78]
        cmd.cf10 = *(float *)((u8 *)&cmd + 0x5C);         // [esp+0x7C]
        cmd.cf14 = *(float *)((u8 *)&cmd + 0x68);         // [esp+0x88]
        cmd.cf18 = *(float *)((u8 *)&cmd + 0x6C);         // [esp+0x8C]
        cmd.cf1C = *(float *)((u8 *)&cmd + 0x78);         // [esp+0x98]
        cmd.cf20 = *(float *)((u8 *)&cmd + 0x7C);         // [esp+0x9C]
        cmd.c08 = 1;                                // [esp+0x28]
        cmd.c4C = 0xFFFFFFFF;                        // [esp+0x6C]
        ((KeyframeList *)*(void **)field20)->AppendCommand(&cmd);  // 0x008883A0
        break;
    }
    default: {                                          // L_00820CAE (case 3)
        u32 offsets[11] = {0, 1, 2, 3, 5, 8, 0xD, 0x15, 0x22, 0x37, 0x59};  // [esp+0x78..0xA0]
        u32 columnOffset = 0;                           // [esp+0x0C]
        u32 rowIndex = 0;                               // [esp+0x10]
        // x87: fld1, fldz -> first pass st0 = 0.0, st1 = 1.0; the swap at
        // L_00820D30 alternates the two slots on every pass.
        for (;;) {                                      // L_00820D32
            u32 position = offsets[rowIndex]
                         + *(u32 *)((u8 *)this + 0x28)       // [edi+0x28]
                         + columnOffset;                       // esi
            cmd.c00 = 0x00A14764;                   // [esp+0x20]
            cmd.c04 = 0;                            // [esp+0x24] = edx
            cmd.cf0C = 0.0f;                             // [esp+0x2C] = x87 st0
            cmd.cf10 = 1.0f;                             // [esp+0x30] = x87 st1
            cmd.cf14 = 0.0f;                             // [esp+0x34] = st0
            cmd.cf18 = 0.0f;                             // [esp+0x38] = st0
            cmd.cf1C = 0.0f;                             // [esp+0x3C] = st0
            cmd.cf20 = 0.0f;                             // [esp+0x40] = st0
            cmd.c24 = 0.0f;                        // [esp+0x44] = st0
            cmd.c28 = 0.0f;                        // [esp+0x48] = st0
            cmd.c2C = 1.0f;                        // [esp+0x4C] = st1
            cmd.c30f = 1.0f;                        // [esp+0x50] = st1
            cmd.c34 = 1;                            // [esp+0x54] = ebx
            cmd.c38 = 1;                            // [esp+0x58] = ebx
            cmd.c3Cf = 0.0f;                        // [esp+0x5C] = st0
            cmd.c40f = 0.0f;                        // [esp+0x60] = st0
            cmd.c44 = 0;                            // [esp+0x64] = edx
            cmd.c48 = 1;                            // [esp+0x68] = ebx
            cmd.c4C = 0xFFFFFFFF;                    // [esp+0x6C]
            cmd.c50 = 0;                            // [esp+0x70] = edx
            // [0xEC29C8]+0x28 is the running sequence value compared with the
            // computed position (jle L_00820E20).
            if (*(s32 *)((u8 *)g_sequenceState + 0x28) <= (s32)position)
                goto L_00820E20;
            if ((s32)position >= 0) {
                cmd.cf0C = 0.0f;                        // [esp+0x2C] = x87 st0
                cmd.cf18 = 0.0f;                        // [esp+0x38] = x87 st0
                cmd.cf10 = 1.0f;                        // [esp+0x30] = x87 st1
                cmd.cf14 = 1.0f;                        // [esp+0x34] = x87 st1
                cmd.c08 = 1;                       // [esp+0x28]
                cmd.cf1C = (float)(s32)position;         // fild [esp+0x1C]
                cmd.c34 = 1;                       // [esp+0x54] = ebx
                cmd.c38 = *(u32 *)((u8 *)g_sequenceState + 0x2C);  // [esp+0x58] = edx
                cmd.c4C = 0xFFFFFFFF;               // [esp+0x6C]
                cmd.cf20 = 1.0f;                        // [esp+0x40] = x87 st1
                ((KeyframeList *)*(void **)field20)->AppendCommand(&cmd);  // 0x008883A0
            }
            ++rowIndex;                                 // [esp+0x10] += ebx
            if (rowIndex < 0xB)
                continue;
            if (*(s32 *)((u8 *)g_sequenceState + 0x28) <= (s32)position)
                goto L_00820E20;
            columnOffset += 0x90;                       // [esp+0x0C]
            rowIndex = 0;
        }
    L_00820E20:
        field28 += 0xA;                                 // +0x28
        if ((s32)field28 < 0)
            break;
        field28 -= 0x90;                                // +0x28
        break;
    }
    }
    CookieCheck(0);                                  // 0x008C68A1 /GS epilogue
}
// 0x008883A0 - appends one 0x48-byte entry built from a command block to the
// keyframe array. this arrives in ECX (held in EDI); the command block is a
// non-standard register argument in EAX and there are no stack arguments.
// The entry is only appended while the cursor is below the capacity; when the
// previous entry carries the same key the run counter is bumped, otherwise
// the previous-index field is resynchronised and a new run starts. The two
// dwords at command +0x34/+0x38 are converted to float as unsigned values
// (fild + conditional 2^32 add), then 0x008884E0 consumes the entry, six
// floats and the converted pair.
// @lift 008883A0
// @this edi   (this = ecx at entry)
// @class KeyframeList
// @extra 0x00
// @branches 15
// @indirect 0
void KeyframeList::AppendCommand(CameraCommand *command)
{
    KeyframeEntry *base = array0C;                      // +0x0C
    if (base == nullptr)
        return;
    if (flag28 == 0 && command->c04 == 0)           // +0x28, [eax+4]
        return;
    u32 index = count04;                               // +0x04
    if (index >= capacity00)                            // +0x00
        return;
    KeyframeEntry *entry = &base[index];
    if (entry == nullptr)
        return;
    KeyframeEntry *prev = &base[field08];               // +0x08
    if (prev == nullptr)
        return;
    entry->field00 = command->c04;                  // [ecx], [eax+4]
    u32 key = command->c48;                         // [eax+0x48]
    entry->field04 = key;                               // [ecx+4]

    if ((s32)index >= 1) {                              // cmp [edi+4], 1
        bool same = true;
        if (flag28 == 0 && entry->field00 != 0 && prev->field00 != 0) {
            if (*(u32 *)entry->field00 != *(u32 *)prev->field00)
                same = false;                          // [[ecx]] vs [[edx]]
        }
        if (same && key == prev->field04) {
            ++prev->repeat08;                          // inc [edx+8]
        } else {
            field08 = index;                           // [edi+8] = [edi+4]
            entry->repeat08 = 1;                       // [ecx+8] = 1
        }
    }

    if (flag28 == 0) {
        entry->field30 = command->c24;             // [ecx+0x30]
        entry->field34 = command->c28;             // [ecx+0x34]
        entry->field38 = command->c2C;             // [ecx+0x38]
        entry->field3C = command->c30f;             // [ecx+0x3C]
    }
    entry->field40 = command->c4C;                  // [ecx+0x40]
    entry->field44 = command->c50;                  // [ecx+0x44]
    entry->field0C = command->c44;                  // [ecx+0x0C]

    float vec6[6];
    vec6[0] = command->cf0C;                             // [eax+0x0C]
    vec6[1] = command->cf10;                             // [eax+0x10]
    vec6[2] = command->cf14;                             // [eax+0x14]
    vec6[3] = command->cf18;                             // [eax+0x18]
    vec6[4] = command->cf1C;                             // [eax+0x1C]
    vec6[5] = command->cf20;                             // [eax+0x20]
    float pair2[2];
    u32 raw0 = command->c34;                        // [eax+0x34]
    float f0 = (float)(s32)raw0;
    if ((s32)raw0 < 0)
        f0 += g_uintToFloat;                            // [0xA17688] 2^32
    pair2[0] = f0;
    u32 raw1 = command->c38;                        // [eax+0x38]
    float f1 = (float)(s32)raw1;
    if ((s32)raw1 < 0)
        f1 += g_uintToFloat;                            // [0xA17688] 2^32
    pair2[1] = f1;
    Sub8884E0(entry, vec6, pair2, raw1);                // 0x008884E0
    ++count04;                                         // inc [edi+4]
}
void *g_iat943180;
void *g_iat9431A4;
void *g_iat9431C0;
void *g_iat94347C;
void *g_soundQueue;
// 0x005F5390 - flushes the device: copies the staging blocks into place and
// re-locks the handle. The device arrives on the stack (ret 4).
// @lift 005F5390
// @this ebx   (ebx = [ebp+8]: the device)
// @class RenderDevice
// @branches 0
// @indirect 2
void FlushDevice(RenderDevice *device)
{
    ((GuestFn2)g_iat9431C0)((void *)device->field690, -1);   // +0x690
    u32 *src = (u32 *)((u8 *)device + 0x14);
    u32 *dst = (u32 *)((u8 *)device + 0x300);
    for (u32 n = 0xBB; n != 0; --n)
        *dst++ = *src++;
    src = (u32 *)((u8 *)device + 0x634);
    dst = (u32 *)((u8 *)device + 0x5EC);
    for (u32 n = 0x12; n != 0; --n)
        *dst++ = *src++;
    ((GuestFn1)g_iat943180)((void *)device->field690);       // +0x690
}
// 0x005F53E0 - deleting destructor for the 0x009B4EBC device.
// @lift 005F53E0
// @this esi
// @class RenderDevice
// @branches 1
// @indirect 2
// @extra 0x00
void RenderDevice::Destroy(bool deleting)
{
    vtable = (void *)0x009B4EBC;                             // +0x00
    ((GuestFn1)g_iat9431A4)((void *)field690);               // +0x690
    field68C = 0x00A111E8;                                   // +0x68C
    DestroyLock();                                          // 0x00853550 (this in ECX)
    if (deleting & 1) {
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_free(this);                                       // [0x00943480]
    }
}
// 0x005F5650 - deleting destructor for the 0x009B4EF0 device.
// @lift 005F5650
// @this esi   (esi = ecx at entry)
// @class RenderDevice
// @branches 2
// @indirect 3
// @extra 0x00
void RenderDevice::DestroyAlt(bool deleting)
{
    vtable = (void *)0x009B4EF0;                             // +0x00
    if (field74 != 0)                                       // +0x74
        ((GuestFn1)g_iat94347C)((void *)field74);
    field6C = 0x00A111E8;                                   // +0x6C
    ((GuestFn1)g_iat9431A4)((void *)field70);                // +0x70
    Sub853C10((u8 *)this + 0x24);
    DestroyLock();                                          // 0x00853550 (this in ECX)
    if (deleting & 1) {
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_free(this);                                       // [0x00943480]
    }
}
// 0x005F5C30 - snapshots the pending device state into the live slots and
// hands the handle back to the driver.
// @lift 005F5C30
// @this esi
// @class RenderDevice
// @branches 1
// @indirect 2
void RenderDevice::Refresh()
{
    ((GuestFn2)g_iat9431C0)((void *)field70, -1);           // +0x70
    field50 = field5E;                                     // +0x50 <- +0x5E
    field54 = field62;                                     // +0x54 <- +0x62
    field58w = field66w;                                   // +0x58 <- +0x66
    field68 = field5A;                                     // +0x68 <- +0x5A
    void *queued = *(void **)g_soundQueue;                  // [0x00EC3728]
    if (queued != nullptr)
        FlushDevice((RenderDevice *)queued);               // 0x005F5390
    ((GuestFn1)g_iat943180)((void *)field70);               // +0x70
}
// 0x00607B20 - deleting destructor for the 0x009BA930 device.
// @lift 00607B20
// @this esi   (esi = ecx at entry)
// @class RenderDevice
// @branches 1
// @indirect 2
// @extra 0x00
void RenderDevice::DestroySmall(bool deleting)
{
    vtable = (void *)0x009BA930;                             // +0x00
    ((GuestFn1)g_iat9431A4)((void *)field4C);               // +0x4C
    field48 = 0x00A111E8;                                   // +0x48
    DestroyLock();                                          // 0x00853550 (this in ECX)
    if (deleting & 1) {
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_free(this);                                       // [0x00943480]
    }
}
// 0x00820660 - returns the address of the render switch block.
// @lift 00820660
// @this none
// @branches 0
// @indirect 0
void *RenderGlobal()
{
    return (void *)0x00A0F7AC;                              // [0x00A0F7AC]
}
// 0x00820730 - releases a task-list node: runs its base cleanup, unlinks it
// from the per-type list and rewires its neighbours.
// @lift 00820730
// @this esi   (esi = ecx at entry)
// @class ListOwner
// @branches 4
// @indirect 0
// @extra 0x00
void ListOwner::ReleaseOwnerNode()
{
    vtable = (void *)0x00A0F7D0;                             // +0x00
    Sub8208B0(this);                                       // 0x008208B0
    u32 type = field04;                                    // +0x04
    TaskListEntry *list = &((clTaskManager *)(uintptr_t)g_taskManager)->listsA[type];    // [0x00EC3740] + 8
    vtable = (void *)0x00A101D0;                             // +0x00 base vtable
    if (list->head == (void *)this)
        list->head = (void *)field10;                       // +0x10
    if (list->tail == (void *)this)
        list->tail = (void *)field0C;                       // +0x0C
    if (field0C != 0)
        ((ListOwner *)field0C)->field10 = field10;
    if (field10 != 0)
        ((ListOwner *)field10)->field0C = field0C;
}
// 0x00820700 - deleting destructor wrapper around 0x00820730.
// @lift 00820700
// @this esi   (esi = ecx at entry)
// @class ListOwner
// @branches 1
// @indirect 1
void ListOwner::DestroyOwnerNode(bool deleting)
{
    this->ReleaseOwnerNode();
    if (deleting & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        g_free(this);                                      // [0x00943480]
    }
}
// 0x005F5040 - constructor of the 0x009B4EBC device: base construction,
// vtable, lock, the four staging blocks cleared and the state counters reset.
// @lift 005F5040
// @this edi   (edi = [ebp+8]: the device; ret 4)
// @class RenderDevice
// @branches 0
// @indirect 0
// @extra 0x00
void RenderDevice::InitLarge()
{
    Sub853610();                                            // 0x00853610
    vtable = (void *)0x009B4EBC;                             // +0x00
    LockInit((u8 *)this + 0x68C);                            // 0x0084BCC0
    Memset((u8 *)this + 0x14, 0, 0x2EC);
    Memset((u8 *)this + 0x300, 0, 0x2EC);
    Memset((u8 *)this + 0x5EC, 0, 0x48);
    Memset((u8 *)this + 0x634, 0, 0x48);
    field67C = 0;                                           // +0x67C
    field680 = 0x3C;                                        // +0x680
    field684 = 0;                                           // +0x684
    field688 = 0;                                           // +0x688
}
// 0x00821560 - returns the static block at 0x00A0F7EC.
// @lift 00821560
// @this none
// @branches 0
// @indirect 0
void *TaskNodeBVtableBlock()
{
    return (void *)0x00A0F7EC;
}
// 0x00821630 - vtable init and unlink of the 0x00A0F824 task node from the
// per-type list in the task manager (same list protocol as the 0x00820730
// node). The MSVC/SEH frame is compiler scaffolding and is not reconstructed.
// @lift 00821630
// @this esi   (esi = ecx at entry)
// @class TaskNodeB
// @branches 4
// @indirect 0
// @extra 0x00
void TaskNodeB::Unlink()
{
    vtable = (void *)0x00A0F824;                             // +0x00
    Sub821940(this);                                       // 0x00821940
    field00 = 0x00A101D0;                                   // +0x00 base vtable
    u32 type = field04;                                     // +0x04
    TaskListEntry *list = &((clTaskManager *)(uintptr_t)g_taskManager)->listsA[type];     // [0x00EC3740] + 8
    if (list->head == (void *)this)
        list->head = (void *)field10;                        // +0x10
    if (list->tail == (void *)this)
        list->tail = (void *)field0C;                        // +0x0C
    if (field0C != 0)
        ((TaskNodeB *)field0C)->field10 = field10;
    if (field10 != 0)
        ((TaskNodeB *)field10)->field0C = field0C;
}
// 0x00821600 - deleting-destructor wrapper around 0x00821630. The lift leaves
// EAX = this on return; the C++ declaration is void, so that is not modelled.
// @lift 00821600
// @this esi   (esi = ecx at entry)
// @class TaskNodeB
// @branches 1
// @indirect 1
void TaskNodeB::Destroy(bool deleting)
{
    Unlink();                                              // 0x00821630
    if (deleting & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        g_free(this);                                      // [0x00943480]
    }
}
// 0x005F5310 - waits out the pending staging buffer of the 0x009B4EBC device
// and releases the 0x690 handle. The byte at [staging+0x12] is sampled before
// the release call and tested after it, exactly as in the lift; the loop
// re-samples it after each release. this arrives in ECX.
// @lift 005F5310
// @this esi   (esi = ecx at entry)
// @class RenderDevice
// @branches 2
// @indirect 7
void RenderDevice::ReleasePending()
{
    void *staging = (void *)field04;                        // +0x04
    ((GuestFn2)g_iat9431C0)(*(void **)((u8 *)staging + 4), -1);
    u8 busy = *(u8 *)((u8 *)staging + 0x12);
    ((GuestFn1)g_iat943180)(*(void **)((u8 *)staging + 4));
    if (busy != 0)
        return;
    for (;;) {
        ((GuestFnAlloc)g_iat94313C)(8, 1);                  // [0x0094313C]
        ((GuestFn2)g_iat9431C0)((void *)field690, -1);      // +0x690
        Sub5F5190(this);                                   // 0x005F5190
        ((GuestFn1)g_iat943180)((void *)field690);          // +0x690
        staging = (void *)field04;                          // +0x04
        ((GuestFn2)g_iat9431C0)(*(void **)((u8 *)staging + 4), -1);
        busy = *(u8 *)((u8 *)staging + 0x12);
        ((GuestFn1)g_iat943180)(*(void **)((u8 *)staging + 4));
        if (busy == 0)
            continue;
        return;
    }
}
// 0x004DCB60 - acquire the next slot of sub-pool A. index = cursorA38,
// next = cursorA3C, slot = baseA28 + index*0x60. When next has reached
// countA2C only the ring extents are written; otherwise the slot is fully
// reset and inserted through 0x005DA3E0 with the caller's argument at
// slot+0x34. Both cursors then advance and wrap at countA2C.
// @lift 004DCB60
// @this ebx   (ebx = [ebp+8]: the pool)
// @class SlotPool
// @branches 4
// @indirect 0
// @extra 0x54
void SlotPool::AcquireA(u32 param)
{
    u32 index = cursorA38;                                   // +0x38
    u32 next = cursorA3C;                                    // +0x3C
    PoolSlot *slot = (PoolSlot *)(baseA28 + index * 0x60);   // +0x28
    flagA18 = 0;                                             // +0x18
    if (next == countA2C) {                                  // +0x2C
        u32 stride = strideA30;                              // +0x30
        u32 size = stride * index;
        slot->e38 = size;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e3C = size + stride;
    } else if (slot != nullptr) {
        u32 stride = strideA30;                              // +0x30
        slot->e00f = 0.0f;
        u32 size = stride * index;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
        slot->e38 = size;
        slot->e3C = size + stride;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e4C = 0;
        slot->e50 = 0;
        slot->e54 = 0;
        slot->e58 = 0;
        slot->e5Cw = 0;
        slot->e5E = 0;
        Sub5DA3E0((void *)field08, &lockA54, slot);           // +0x08 +0x54
        slot->e34 = param;
    }
    ++cursorA38;                                             // +0x38
    if (countA2C <= cursorA38)                                // +0x2C
        cursorA38 = 0;
    flagA18 = 0;                                             // +0x18
    if (cursorA3C < countA2C)                                 // +0x3C +0x2C
        ++cursorA3C;
}
// 0x004DCD00 - same ring acquire for sub-pool B (base +0x2C, count +0x30,
// stride +0x34, cursors +0x3C/+0x40, lock +0x58). Here the insert and the
// argument store run in both paths.
// @lift 004DCD00
// @this ebx   (ebx = [ebp+8]: the pool)
// @class SlotPool
// @branches 4
// @indirect 0
// @extra 0x58
void SlotPool::AcquireB(u32 param)
{
    u32 index = cursorB3C;                                   // +0x3C
    u32 next = cursorB40;                                    // +0x40
    PoolSlot *slot = (PoolSlot *)(baseB2C + index * 0x60);   // +0x2C
    flagB1C = 0;                                             // +0x1C
    if (next == countB30) {                                  // +0x30
        u32 stride = strideB34;                              // +0x34
        u32 size = stride * index;
        slot->e38 = size;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e3C = size + stride;
    } else if (slot != nullptr) {
        u32 stride = strideB34;                              // +0x34
        slot->e00f = 0.0f;
        u32 size = stride * index;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
        slot->e38 = size;
        slot->e3C = size + stride;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e4C = 0;
        slot->e50 = 0;
        slot->e54 = 0;
        slot->e58 = 0;
        slot->e5Cw = 0;
        slot->e5E = 0;
    }
    Sub5DA3E0((void *)field08, &lockB58, slot);               // +0x08 +0x58
    slot->e34 = param;
    ++cursorB3C;                                             // +0x3C
    if (countB30 <= cursorB3C)                                // +0x30
        cursorB3C = 0;
    flagB1C = 0;                                             // +0x1C
    if (cursorB40 < countB30)                                 // +0x40 +0x30
        ++cursorB40;
}
// 0x004DCDE0 - the same ring acquire on sub-pool C (base +0x38, count +0x3C,
// stride +0x40, cursors +0x48/+0x4C, lock +0x64) with its own insert helper
// 0x005DA530 instead of 0x005DA3E0.
// @lift 004DCDE0
// @this ebx   (ebx = [ebp+8]: the pool)
// @class SlotPool
// @branches 4
// @indirect 0
// @extra 0x64
void SlotPool::AcquireC(u32 param)
{
    u32 index = cursorC48;                                   // +0x48
    u32 next = cursorC4C;                                    // +0x4C
    PoolSlot *slot = (PoolSlot *)(baseC38 + index * 0x60);   // +0x38
    flagC28 = 0;                                             // +0x28
    if (next == countC3C) {                                  // +0x3C
        u32 stride = strideC40;                              // +0x40
        u32 size = stride * index;
        slot->e38 = size;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e3C = size + stride;
    } else if (slot != nullptr) {
        u32 stride = strideC40;                              // +0x40
        slot->e00f = 0.0f;
        u32 size = stride * index;
        slot->e04 = 0;
        slot->e08 = 0;
        slot->e1C = 0;
        slot->e24f = 0.0f;
        slot->e20 = 0;
        slot->e28f = 0.0f;
        slot->e2Cw = 0;
        slot->e2E = 0;
        slot->e30 = 0;
        slot->e38 = size;
        slot->e3C = size + stride;
        slot->e40 = size;
        slot->e44 = 0;
        slot->e48 = 0;
        slot->e4C = 0;
        slot->e50 = 0;
        slot->e54 = 0;
        slot->e58 = 0;
        slot->e5Cw = 0;
        slot->e5E = 0;
    }
    Sub5DA530((void *)field08, &lockC64, slot);               // +0x08 +0x64
    slot->e34 = param;
    ++cursorC48;                                             // +0x48
    if (countC3C <= cursorC48)                                // +0x3C
        cursorC48 = 0;
    flagC28 = 0;                                             // +0x28
    if (cursorC4C < countC3C)                                 // +0x4C +0x3C
        ++cursorC4C;
}
// 0x005F5560 - constructor of the 0x009B4EF0 device: base construction,
// vtable, a 0x8C-byte block allocated through the guest operator new, two
// timestamp pairs sampled through [0x00943190], the lock at +0x6C, then the
// state counters cleared. The this pointer arrives on the stack (ret 4).
// @lift 005F5560
// @this edi   (edi = [ebp+8]: the device; ret 4)
// @class RenderDevice
// @branches 1
// @indirect 2
// @extra 0x00, 0x6C
void RenderDevice::InitAlt()
{
    Sub853610();                                        // 0x00853610
    vtable = (void *)0x009B4EF0;                         // +0x00
    field24 = 0x00A11764;                               // +0x24
    field28 = 0;                                        // +0x28
    void *block = OperatorNew(0x8C);                     // 0x00830CA0
    u32 sub = 0;
    if (block != nullptr)
        sub = Sub853B50(block);                          // 0x00853B50 (block in ESI)
    field28 = sub;                                      // +0x28
    u32 stamp[2];
    stamp[0] = 0;
    stamp[1] = 0;
    ((GuestFnPtrFill)g_iat943190)(stamp);                // [0x00943190]
    field30 = stamp[0];                                 // +0x30
    field34 = stamp[1];                                 // +0x34
    stamp[0] = 0;
    stamp[1] = 0;
    ((GuestFnPtrFill)g_iat943190)(stamp);                // [0x00943190]
    field38 = stamp[0];                                 // +0x38
    field3C = stamp[1];                                 // +0x3C
    LockInit(&field6C);                                 // +0x6C, 0x0084BCC0
    field18 = 0;                                        // +0x18
    field4C = 0;                                        // +0x4C
    *(u8 *)&field78 = 0;                                // +0x78
    field74 = 0;                                        // +0x74
    field48 = 1;                                        // +0x48
    field50 = 0;                                        // +0x50
    field54 = 0;                                        // +0x54
    field58w = 0;                                       // +0x58
    field5A = 0;                                        // +0x5A
    field5E = 0;                                        // +0x5E
    field62 = 0;                                        // +0x62
    field66w = 0;                                       // +0x66
    field68 = 0;                                        // +0x68
}
// 0x00607A50 - constructor of the 0x009BA930 device: base construction,
// vtable, the lock at +0x48, two 0x644-byte regions cleared, the small state
// fields reset, 0x00608220 called, and the two trailing counters initialised.
// this arrives on the stack (ret 4).
// @lift 00607A50
// @this edi   (edi = [ebp+8]: the device; ret 4)
// @class RenderDevice
// @branches 0
// @indirect 0
// @extra 0x00, 0x48, 0x54, 0x698
void RenderDevice::InitSmall()
{
    Sub853610();                                        // 0x00853610
    vtable = (void *)0x009BA930;                         // +0x00
    LockInit(&field48);                                 // +0x48, 0x0084BCC0
    field14 = 0;                                        // +0x14
    field18 = 0;                                        // +0x18
    field1C = 0;                                        // +0x1C
    field20 = 0;                                        // +0x20
    field24 = 0;                                        // +0x24
    field28b = 0;                                       // +0x28
    Memset(&field54, 0, 0x644);                          // +0x54, 0x008C6F7E
    Memset(&field698, 0, 0x644);                         // +0x698, 0x008C6F7E
    field2A = 0;                                        // +0x2A
    field2E = 0;                                        // +0x2E
    field32 = 0;                                        // +0x32
    field36w = 0;                                       // +0x36
    field38 = 0;                                        // +0x38
    field3C = 0;                                        // +0x3C
    field40 = 0;                                        // +0x40
    field44w = 0;                                       // +0x44
    Sub608220();                                        // 0x00608220
    fieldCDC = fieldCE0;                                // +0xCDC <- +0xCE0
    fieldCE8 = 0;                                       // +0xCE8
}
// 0x00607B70 - commits the staging region to the live region: waits on the
// buffer flag, and when the device state at +0x50 is 1 it runs
// 0x00607C50, updates the state and copies 0x644 bytes from +0x54 to +0x698.
// The byte flag is sampled from [staging+0x12] before the release call and
// tested after it (same protocol as 0x005F5310). The exact stack-slot
// identities of the two byte temporaries are not established; they are kept
// as named locals. this arrives in ECX.
// @lift 00607B70
// @this ebx   (ebx = ecx at entry)
// @class RenderDevice
// @branches 4
// @indirect 10
// @extra 0x54, 0x698
void RenderDevice::FlushSmall()
{
    ((GuestFnAlloc)g_iat94313C)(0x10, 1);                // [0x0094313C]
    void *staging = (void *)field04;                     // +0x04
    ((GuestFn2)g_iat9431C0)(*(void **)((u8 *)staging + 4), -1);
    u8 busy = *(u8 *)((u8 *)staging + 0x12);
    ((GuestFn1)g_iat943180)(*(void **)((u8 *)staging + 4));
    if (busy != 0)
        return;
    for (;;) {
        ((GuestFn2)g_iat9431C0)((void *)field4C, -1);    // +0x4C
        ((GuestFn1)g_iat943180)((void *)field4C);        // +0x4C
        if (field50 == 1) {                             // +0x50
            Sub607C50();                                // 0x00607C50 (this in ESI)
            ((GuestFn2)g_iat9431C0)((void *)field4C, -1); // +0x4C
            if (field50 == 1) {                         // +0x50
                u32 state = (busy == 0) ? 1u : 0u;
                field50 = state + 3;                   // +0x50
            }
            u32 *src = &field54;                       // +0x54
            u32 *dst = &field698;                      // +0x698
            for (u32 n = 0x191; n != 0; --n)
                *dst++ = *src++;
            ((GuestFn1)g_iat943180)((void *)field4C);   // +0x4C
        }
        ((GuestFnAlloc)g_iat94313C)(0x10, 1);            // [0x0094313C]
        staging = (void *)field04;                       // +0x04
        ((GuestFn2)g_iat9431C0)(*(void **)((u8 *)staging + 4), -1);
        busy = *(u8 *)((u8 *)staging + 0x12);
        ((GuestFn1)g_iat943180)(*(void **)((u8 *)staging + 4));
        if (busy != 0)
            return;
    }
}
// 0x005DF750 - samples one camera axis. Non-standard ABI: EDX = the axis,
// EAX = the output struct. The interpolation weight is
// (1 / limit) * count + epsilon; the position is the complement when
// count < limit, else zero. The x87 sequence rounds the weight to float
// between the two products, which the double casts preserve.
// @lift 005DF750
// @this edx   (edx = the axis object; eax = output)
// @class CameraAxis
// @branches 2
// @indirect 0
void CameraAxisSample(AxisSample *out, CameraAxis *axis)
{
    if (axis->field7C != 0)                             // +0x7C
        return;
    out->field08 = axis->field94 * axis->field88;       // +0x94 * +0x88
    out->field04 = 0;
    out->field0C = 0;
    float inv = 1.0f / (float)axis->field8C;            // +0x8C
    float t = (float)((double)inv * (double)axis->field88 + g_epsilon); // +0x88
    out->ratio = t;
    if (axis->field88 < axis->field8C)                  // +0x88, +0x8C
        out->pos = (float)(1.0 - (double)t);
    else
        out->pos = 0.0f;
}
}
#include "mkdx/core/boot.h"   // ErrorQueue / clock imports shared with the boot group
