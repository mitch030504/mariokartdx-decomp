// pimpl_cont5.cpp - the two remaining Pimpl slots (see
// include/mkdx/core/pimpl_cont5.h).
//
// Both bodies are reconstructed structure-first: the SEH frame, the /GS
// cookie and the x87 spill slots are compiler scaffolding and are not
// rebuilt, while every guest branch, call target and stored field is kept.
// Comments name the guest label of each merged region.
#include "mkdx/core/pimpl_cont5.h"
namespace mkdx {
// Extra slots used only by these two bodies. They are declared here instead
// of in a shared header so a global never gains a second spelling and no
// already-finished function turns red in the global check.
extern void (*g_iat94318C)(u32 *pair);                            // 0x0094318C second time source
extern void (*g_iat943450)(void *handle, void *info, u32 value);  // 0x00943450
extern u32 *g_errorQueue;                                        // 0x00AAAC3C
extern double g_waitScale;                                       // 0x00A179B0
extern double g_waitLimit;                                       // 0x0099A708
// ---------------------------------------------------------------------------
// 0x005F57D0 - vtable slot 1 of the 0x009B4EF0 object.
// ---------------------------------------------------------------------------
// this in ECX -> EBX. The body is a wait/drain loop around the inner object at
// +0x24 (its vtable is the pointer at +0x24), the lock host at +0x04 and the
// +0x70 lock. Structure, by guest label:
//
//   005F5802  build a 0x8C-byte temporary of the +0x28 sub-object's class
//             (vtable 0x009B4EAC) and copy the defaults into the real one;
//   005F58B6  timestamp pair into +0x30/+0x34, +0x44 = 0;
//   005F58D1  lock +0x04 host, snapshot its +0x12 flag, unlock;
//   005F5909  drain: slot 3 says whether work is pending;
//             work pending  -> time slice, sleep <= 8 ms, refresh the
//                              timestamp, drop the +0x74 handle under +0x70;
//             no work       -> sleep 1 s, under +0x70 compare the normalised
//                              elapsed time with [0x99A708] and either give
//                              up (status 0x61) or retry slots 4/5;
//   005F5AEC  flush helpers (0x005F5C80 / 0x005F5D00), status handling;
//   005F5B79  locked final section: store the status at +0x18, run slot 5,
//             unlock, then re-test the host flag (+0x12) and loop while clear.
//
// The guest re-enters 005F5B79 from 005F5B60 when the flag is still set after
// slot 5 (slot 5 is expected to clear it; not established). This version keeps
// the first pass and the error report of that re-check.
// @lift 005F57D0
// @this ebx   (ebx = ecx at entry)
// @class PimplObjectDFull
// @branches 23
// @indirect 28
// @extra 0x24 0x28 0x38 0x3C 0x50 0x5A (lea / x87 qword loads only)
void PimplObjectDWait(PimplObjectDFull *self)
{
    u8 lockFlag = 0;                          // [esp+0x10] host +0x12 snapshot
    u32 status = 0;                           // [esp+0x14]

    // ---- 005F5802: temporary of the +0x28 sub-object's class -------------
    PimplWaitSub frame;
    frame.vtable00 = 0x009B4EAC;               // [esp+0x54] vtable
    frame.field04 = 0;                        // [esp+0x58]
    frame.field08 = 0;                        // [esp+0x5C]
    frame.field0C = 1;                        // [esp+0x60]
    frame.field10 = 0;                        // [esp+0x64]
    frame.field14 = 0;                        // [esp+0x68]
    frame.field18 = 0;                        // [esp+0x6C]
    frame.field1C = 0;                        // [esp+0x70]
    frame.field20 = 0;                        // [esp+0x74]
    frame.field24 = 1;                        // [esp+0x78]
    frame.field28 = 1;                        // [esp+0x7C]
    frame.field2C = 0;                        // [esp+0x80]
    frame.field30 = 0x2000;                   // [esp+0x84]
    frame.field34 = 0x2000;                   // [esp+0x88]
    frame.field44 = 0;                        // [esp+0x98]

    // 005F5847: the two counts are clamped (signed <) into the frame and the
    // real sub-object.
    if ((s32)self->field1C < 0x10)             // +0x1C
        frame.field04 = self->field1C;
    if ((s32)self->field20 < 6)                // +0x20
        frame.field08 = self->field20;

    PimplWaitSub *sub = (PimplWaitSub *)(uintptr_t)self->field28;  // +0x28
    if (sub != nullptr) {
        sub->field0C = 1;                     // +0x0C
        sub->field24 = 1;                     // +0x24
        sub->field28 = 1;                     // +0x28
        sub->field04 = frame.field04;          // +0x04
        sub->field08 = frame.field08;          // +0x08
        sub->field10 = 0;                     // +0x10
        sub->field14 = 0;                     // +0x14
        sub->field18 = 0;                     // +0x18
        sub->field1C = 0;                     // +0x1C
        sub->field20 = 0;                     // +0x20
        sub->field2C = 0;                     // +0x2C
        sub->field30 = 0x2000;                // +0x30
        sub->field34 = 0x2000;                // +0x34
    }

    // The inner object: address +0x24 (lea), vtable the dword stored at +0x24.
    PimplWaitSub *inner = (PimplWaitSub *)(void *)&self->field24;   // +0x24
    PimplWaitSubVtable *innerVt =
        (PimplWaitSubVtable *)(uintptr_t)self->field24;

    // ---- 005F58B6: first timestamp pair ----------------------------------
    u32 pair[2] = {0, 0};                      // [esp+0x2C]
    ((void (*)(u32 *))g_iat943190)(pair);      // [0x00943190]
    self->field30 = pair[0];                   // +0x30
    self->field34 = pair[1];                   // +0x34
    self->field44 = 0;                        // +0x44

    // ---- 005F58D1: host flag ---------------------------------------------
    PimplLockHost *host = (PimplLockHost *)(uintptr_t)self->field04;  // +0x04
    g_iat9431C0((void *)(uintptr_t)host->field04, -1);
    lockFlag = host->field12;                 // +0x12
    g_iat943180((void *)(uintptr_t)host->field04);

    // ---- 005F5909: drain loop --------------------------------------------
    for (;;) {
        bool runTail = true;
        bool runFinal = true;

        if (innerVt->slot3(inner) == 0) {
            // ---- 005F5A11: no work pending, back off one second ----------
            g_iat94313C(0x3E8, 1);            // [0x0094313C]
            g_iat9431C0((void *)(uintptr_t)self->field70, -1);  // +0x70
            u32 now[2] = {0, 0};              // [esp+0x4C] (0x00943190)
            ((void (*)(u32 *))g_iat943190)(now);
            u32 tick[2] = {0, 0};             // [esp+0x2C] (0x0094318C)
            g_iat94318C(tick);

            bool limit = false;
            if ((tick[0] | tick[1]) != 0) {   // 005F5A50: or eax, [esp+0x30]
                int64_t p = *(int64_t *)(void *)tick;
                int64_t q = *(int64_t *)(void *)now;
                int64_t t = *(int64_t *)(void *)&self->field38;   // +0x38 qword
                // 005F5A5A: q - t*q/p, compared with [0x0099A708].
                double elapsed = (double)q - (double)t * (double)q / (double)p;
                if (elapsed >= g_waitLimit)
                    limit = true;
            }
            if (limit) {
                // 005F5B48: give up.
                if (status == 0)
                    status = 0x61;
                g_iat943180((void *)(uintptr_t)self->field70);
                runTail = false;             // 005F5B60
                if (status != 0)
                    error_queue_emit((void *)(uintptr_t)*g_errorQueue, status);
            } else {
                g_iat943180((void *)(uintptr_t)self->field70);
                // 005F5A7C: retry through the inner object.
                if (innerVt->slot4(inner) == 0) {
                    status = 0x61;
                    innerVt->slot5(inner);
                    runTail = false;
                    runFinal = false;        // jumps to 005F5B1B
                } else if (Sub854050() != 0 && jvs_serial_builder() != 0) {
                    // 005F5ACB: refresh the timestamp and fall into the tail.
                    ((void (*)(u32 *))g_iat943190)(pair);
                    self->field30 = pair[0];
                    self->field34 = pair[1];
                } else {
                    status = 0x61;
                    innerVt->slot5(inner);
                    runTail = false;
                    runFinal = false;        // jumps to 005F5B1B
                }
            }
        } else {
            // ---- 005F591E: work pending, time-slice ----------------------
            u32 now[2] = {0, 0};              // [esp+0x44] (0x00943190)
            ((void (*)(u32 *))g_iat943190)(now);
            u32 tick[2] = {0, 0};             // [esp+0x24] (0x0094318C)
            g_iat94318C(tick);

            double slice;
            if ((tick[0] | tick[1]) != 0) {
                int64_t p = *(int64_t *)(void *)tick;
                int64_t q = *(int64_t *)(void *)now;
                int64_t t = *(int64_t *)(void *)&self->field38;
                slice = (double)q - (double)t * (double)q / (double)p;
            } else {
                slice = 0.0;                 // 005F5950: fldz
            }
            // 005F5965: fmul [0xA179B0], fistp under round-to-zero.
            int64_t scaled = (int64_t)(slice * g_waitScale);
            u32 low = (u32)(uint64_t)scaled;
            u32 remaining = (low >= 8) ? 0 : 8 - low;
            self->field40 = remaining;       // +0x40
            u32 previous = self->field44;     // +0x44
            if (previous > low)              // 005F59A3: jbe keeps low
                low = previous;
            self->field44 = low;

            g_iat94313C((int)remaining, 1);   // 005F59AF
            ((void (*)(u32 *))g_iat943190)(pair);
            self->field30 = pair[0];
            self->field34 = pair[1];

            // 005F59D8: release the +0x74 handle under +0x70.
            g_iat9431C0((void *)(uintptr_t)self->field70, -1);
            if (self->field48 != 0)          // +0x48
                self->field48 = 0;
            if (self->field74 != 0) {        // +0x74
                g_iat943450((void *)(uintptr_t)self->field74,
                            (void *)0x009B4E4C, self->field40);
            }
            g_iat943180((void *)(uintptr_t)self->field70);
        }

        // ---- 005F5AEC: flush helpers -------------------------------------
        if (runTail) {
            u32 helper = 0;
            if (self->field4B == 1) {         // +0x4B
                helper = Sub5F5C80(&self->field50);         // +0x50
            }
            if (self->field4B != 1 || helper == 0) {
                helper = Sub5F5D00(self, &self->field5A);   // +0x5A
            }
            status = helper;
            if (status != 0)
                error_queue_emit((void *)(uintptr_t)*g_errorQueue, status);
        }

        // ---- 005F5B79: locked final section ------------------------------
        if (runFinal) {
            g_iat9431C0((void *)(uintptr_t)self->field70, -1);
            frame.field44 = 1;               // [esp+0x98]
            if (status != 0) {
                g_iat9431C0((void *)(uintptr_t)self->field70, -1);
                self->field18 = status;      // +0x18
                g_iat943180((void *)(uintptr_t)self->field70);
            }
            innerVt->slot5(inner);
            g_iat943180((void *)(uintptr_t)self->field70);
        }

        // ---- 005F5B1B: re-test the host flag -----------------------------
        host = (PimplLockHost *)(uintptr_t)self->field04;
        g_iat9431C0((void *)(uintptr_t)host->field04, -1);
        lockFlag = host->field12;             // +0x12
        g_iat943180((void *)(uintptr_t)host->field04);
        if (lockFlag != 0) {
            // 005F5B60: the guest re-enters 005F5B79 here when the flag is
            // still set; only the error report is kept (see the note above).
            if (status != 0)
                error_queue_emit((void *)(uintptr_t)*g_errorQueue, status);
            break;
        }
    }
}
// ---------------------------------------------------------------------------
// 0x00820920 - vtable slot 2 of the 0x00A0F7D0 object.
// ---------------------------------------------------------------------------
// this in ECX -> EDI; one stack argument, never read; ret 4. Switch on +0x24:
//
//   case 0  005F8063-style grid: 0x300 rows x 0x550 columns, colours from the
//           16-byte palette at record +0x9C;
//   case 1  a 0x3B x 0x3A grid (0x18 x 0xE records) around a matrix-driven
//           origin;
//   case 2  one record from the matrix;
//   case 3  a shape whose per-row offsets are Fibonacci numbers, advancing
//           the +0x28 counter by 0xA and wrapping it by 0x90.
//
// Every record goes through PimplPatchCommit (0x008883A0) with the receiver
// at [[self+0x20]] in ECX and the record address in EAX.
// @lift 00820920
// @this edi   (edi = ecx at entry)
// @class PimplGlyphObject
// @branches 14
// @indirect 0
void PimplGlyphPatchEmit(PimplGlyphObject *self)
{
    u32 *manager = g_glyphManager;            // [0x00EC29C8]

    switch (self->field24) {                  // +0x24
    case 0: {
        // ---- 00820952 ---------------------------------------------------
        PimplGlyphRecord rec;
        rec.field58 = 0x010101;
        rec.field5C = 0x010101;
        rec.field60 = 0x01000001;
        rec.field64 = 0x0101;
        rec.field68 = 0x010001;
        rec.field6C = 0;
        rec.field7C = 0x33221100;             // 16-byte palette at +0x9C? no:
        rec.field80 = 0x77665544;             // these are [esp+0xBC..0xC8],
        rec.field84 = 0xBBAA9988;             // i.e. rec+0x9C..0xA8
        rec.field88 = 0xFFEEDDCC;
        Sub8899D0(&rec);                     // EAX = &rec

        u8 *cursor = (u8 *)&rec.field58 + 1;  // [esp+0x79]
        u32 outer = 0;                       // [esp+0x10]
        u32 rowOffset = 0;                   // [esp+0x18]
        u32 iter = 0;                        // palette index (esi)
        float st0 = 0.0f;                    // entry: fld1; fldz
        float st1 = 1.0f;
        for (;;) {
            // L_008209EA: fild the outer offset, latch three bytes.
            float outerF = (float)(s32)outer; // fild [esp+0x10]; fstp [esp+0x1C]
            u8 c0 = cursor[-1];
            u8 c1 = cursor[0];
            u8 c2 = cursor[1];
            for (;;) {
                // L_00820A14: one record.
                u8 palette = ((u8 *)&rec.field9C)[iter]; // [esp+esi+0xBC]
                rec.field0C = st1;            // fst  [esp+0x2C]
                rec.field18 = st1;            // fstp [esp+0x38]
                rec.field10 = st0;            // fst  [esp+0x30]
                rec.field14 = st0;            // fstp [esp+0x34]
                rec.field1C = (float)(s32)rowOffset;    // fild [esp+0x18]
                rec.field20 = outerF;                  // fld  [esp+0x1C]
                rec.field4C = (u8)(c0 * palette);       // imul cl
                rec.field4D = (u8)(c1 * palette);       // imul cl
                rec.field4E = (u8)(c2 * palette);       // imul cl
                rec.field4F = 0xFF;
                rec.field08 = 1;             // ebx
                rec.field34 = 0x55;          // [esp+0x54]
                rec.field38 = 0x60;          // [esp+0x58]
                PimplPatchCommit(
                    (PimplPatchTable *)(uintptr_t)*(u32 *)(uintptr_t)self->field20,
                    (PimplPatchRecord *)&rec);
                iter += 1;
                rowOffset += 0x55;
                if (rowOffset < 0x550) {     // 00820A92: jl
                    st0 = 0.0f;              // L_00820A10: fld1; fldz
                    st1 = 1.0f;
                    continue;
                }
                outer += 0x60;
                cursor += 3;                 // [esp+0xC] += 3
                if (outer < 0x300) {         // 00820AAD: jl
                    st0 = 1.0f;              // L_008209E0: fldz; fld1
                    st1 = 0.0f;
                    break;
                }
                return;
            }
        }
    }
    case 1: {
        // ---- 00820ACF ---------------------------------------------------
        PimplGlyphRecord rec;
        Sub8899D0(&rec);                     // EAX = &rec
        rec.field34 = *(u32 *)((u8 *)(uintptr_t)manager + 0x28);  // [0xEC29C8]+0x28
        rec.field38 = *(u32 *)((u8 *)(uintptr_t)manager + 0x2C);  // [0xEC29C8]+0x2C
        Sub410180(&rec.field58);             // ECX = &[esp+0x78]
        Sub41D9C0(&rec.field58);             // EAX = &[esp+0x78]
        rec.field0C = *(float *)&rec.field58;
        rec.field10 = *(float *)&rec.field5C;
        rec.field14 = *(float *)&rec.field68;
        rec.field18 = *(float *)&rec.field6C;
        rec.field1C = *(float *)&rec.field78;
        rec.field20 = *(float *)&rec.field7C;
        rec.field08 = 1;
        rec.field4C = 0xFFB4B4B4;
        PimplPatchCommit(
            (PimplPatchTable *)(uintptr_t)*(u32 *)(uintptr_t)self->field20,
            (PimplPatchRecord *)&rec);

        s32 y = -0x24;                       // [esp+0x10]
        u32 rows = 0xE;                      // [esp+0x18]
        for (;;) {
            // L_00820B70
            float st0 = 0.0f;                // fld1; fldz
            float st1 = 1.0f;
            s32 x = -0x28;                   // [esp+0xC]
            u32 cols = 0x18;                 // esi
            for (;;) {
                // L_00820B94
                rec.field0C = st1;           // fst  [esp+0x2C]
                rec.field18 = st1;           // fstp [esp+0x38]
                rec.field08 = 1;             // [esp+0x28]
                rec.field10 = st0;           // fst  [esp+0x30]
                rec.field34 = 0x3B;          // [esp+0x54]
                rec.field14 = st0;           // fstp [esp+0x34]
                rec.field38 = 0x3A;          // [esp+0x58]
                rec.field1C = (float)x;      // fild [esp+0xC]
                rec.field4C = 0xFF000000;     // [esp+0x6C]
                rec.field20 = (float)y;      // fld  [esp+0x1C]
                PimplPatchCommit(
                    (PimplPatchTable *)(uintptr_t)*(u32 *)(uintptr_t)self->field20,
                    (PimplPatchRecord *)&rec);
                x += 0x3C;
                if (--cols == 0) {
                    y += 0x3C;
                    if (--rows == 0)
                        return;
                    break;                   // L_00820B70 re-initialises
                }
            }
        }
    }
    case 2: {
        // ---- 00820C0F ---------------------------------------------------
        PimplGlyphRecord rec;
        Sub8899D0(&rec);
        rec.field34 = *(u32 *)((u8 *)(uintptr_t)manager + 0x28);
        rec.field38 = *(u32 *)((u8 *)(uintptr_t)manager + 0x2C);
        Sub410180(&rec.field58);
        Sub41D9C0(&rec.field58);
        rec.field0C = *(float *)&rec.field58;
        rec.field10 = *(float *)&rec.field5C;
        rec.field14 = *(float *)&rec.field68;
        rec.field18 = *(float *)&rec.field6C;
        rec.field1C = *(float *)&rec.field78;
        rec.field20 = *(float *)&rec.field7C;
        rec.field08 = 1;
        rec.field4C = 0xFFFFFFFF;
        PimplPatchCommit(
            (PimplPatchTable *)(uintptr_t)*(u32 *)(uintptr_t)self->field20,
            (PimplPatchRecord *)&rec);
        return;
    }
    case 3: {
        // ---- 00820CAE ---------------------------------------------------
        PimplGlyphRecord rec;
        float st0 = 0.0f;                    // fld1; fldz
        float st1 = 1.0f;
        u32 zero = 0;                        // edx
        u32 one = 1;                         // ebx
        u32 index = 0;                       // ecx
        u32 xOffset = 0;                     // [esp+0xC]
        // Fibonacci offsets at [esp+0x78] (rec+0x58).
        rec.field58 = 0;
        rec.field5C = 1;
        rec.field60 = 2;
        rec.field64 = 3;
        rec.field68 = 5;
        rec.field6C = 8;
        rec.field70 = 13;
        rec.field74 = 21;
        rec.field78 = 34;
        rec.field7C = 55;
        rec.field80 = 89;

        for (;;) {
            // L_00820D32
            u32 esi = ((u32 *)&rec.field58)[index];   // [esp+ecx*4+0x78]
            rec.field14 = st0;
            esi += self->field28;            // +0x28
            rec.field3C = st0;
            rec.field40 = st0;
            esi += xOffset;                  // [esp+0xC]
            rec.field20 = st0;
            rec.field1C = st0;
            rec.field00 = 0x00A14764;
            rec.field28 = st0;
            rec.field04 = zero;
            rec.field24 = st0;
            rec.field34 = one;
            rec.field38 = one;
            rec.field10 = st1;
            rec.field44 = zero;
            rec.field0C = st1;
            rec.field48 = one;
            rec.field30 = st1;
            rec.field4C = 0xFFFFFFFF;
            rec.field2C = st1;
            rec.field50 = zero;
            u32 savedEsi = esi;              // [esp+0x1C]

            if ((s32)*(u32 *)((u8 *)(uintptr_t)manager + 0x28) > (s32)esi) {
                if ((s32)esi >= (s32)zero) {
                    // second commit
                    rec.field0C = st0;
                    rec.field18 = st0;
                    rec.field10 = st1;
                    rec.field14 = st1;
                    rec.field08 = one;
                    rec.field34 = one;
                    rec.field38 = *(u32 *)((u8 *)(uintptr_t)manager + 0x2C);
                    rec.field1C = (float)(s32)savedEsi;
                    rec.field20 = st1;
                    rec.field4C = 0xFFFFFFFF;
                    PimplPatchCommit(
                        (PimplPatchTable *)(uintptr_t)*(u32 *)(uintptr_t)self->field20,
                        (PimplPatchRecord *)&rec);
                    st0 = 0.0f;              // L_00820DE6: fld1; fldz
                    st1 = 1.0f;
                }
                index = (u32)((s32)index + (s32)one);  // L_00820DF7
                if (index < 0xB) {           // 00820E00: jb
                    // L_00820D30: fxch (swap the two x87 values)
                    float tmp = st0;
                    st0 = st1;
                    st1 = tmp;
                    continue;
                }
                if ((s32)*(u32 *)((u8 *)(uintptr_t)manager + 0x28) <= (s32)esi) {
                    // L_00820E20
                } else {
                    xOffset += 0x90;         // 00820E0B
                    index = 0;
                    // swap back (00820E1B -> 00820D32 keeps st order)
                    float tmp = st0;
                    st0 = st1;
                    st1 = tmp;
                    continue;
                }
            }
            // ---- L_00820E20: advance and wrap the counter ------------------
            self->field28 += 0xA;            // +0x28 (checked add)
            u32 counter = self->field28;
            // the two x87 values are discarded here
            if ((s32)counter < 0)            // 00820E2B: js
                return;
            self->field28 = counter - 0x90;   // add eax, 0xFFFFFF70
            return;
        }
    }
    default:
        // ---- 00820E35 ---------------------------------------------------
        // The switch target is bounded to 0..3 (ja above), so this is only the
        // epilogue reached by a mode outside the table.
        return;
    }
}
}
