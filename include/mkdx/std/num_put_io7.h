#pragma once
// ---------------------------------------------------------------------------
// num_put_io7.h - num_put continuation (B04-std cont-io7).
//
// Covers the slot-3 / slot-2 do_put pair of the second num_put facet
// (vftable 0x00944C40) and the two mid-function entry points 0x008BEA1C /
// 0x008BF701 that slice the tails of those rows.
//
// Offsets are guest byte offsets; roles are CONFIRMED only where the body
// shows them, otherwise LIKELY / not established.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "mkdx/std/x87_facsimile.h"
namespace mkdx {
    namespace stdx {
// The facet object: the do_put rows only forward `this` (ecx) to the helpers
// and never read a field through it, so the model has no members.
struct num_put_facet_io7 {
};
// basic_ios/ios_base words read through the fourth stack argument of the
// do_put rows.  +0x14 is the fmtflags word (floatfield 0x3000, fixed 0x2000).
// The roles of +0x18 / +0x1C are not established: the bodies use them as two
// counts (one clamped to 0x24 and handed to "%.*f" as the precision).  The
// sibling num_put body reads +0x20 / +0x24 for width/precision
// (num_put_io4.h), so the exact members differ between readings.
struct basic_ios_io7 {
    void *vptr;        // +0x00
    uint32_t pad04[4]; // +0x04
    uint32_t flags;    // +0x14
    uint32_t field18;  // +0x18
    uint32_t field1C;  // +0x1C
};
// The enclosing frame of 0x008BE976 / 0x008BF65B that the mid-function
// entries 0x008BEA1C / 0x008BF701 read and write.  These are stack slots of
// the do_put body, not fields of an object - the frame-slot ABI of a fragment.
struct NumPutFrameIo7 {
    int32_t countHigh;  // [ebp-0x8]   high word of the remaining count
    uint32_t precision; // [ebp-0x88]  "%.*f" precision
    int32_t counter80;  // [ebp-0x80]  large-value shifts, in tens
    int32_t counter84;  // [ebp-0x84]  small-value shifts, in tens
    bool signFlag;      // [ebp-0x79]  value was negated (slot 2 rows)
    uint32_t countLow;  // ebx         low word of the remaining count
};
// --- guest constants (read-only .rdata doubles) -----------------------------
extern double g_fpHalf;      // 0x00A177D8  0.5
extern double g_fp1e35;      // 0x00A18400  1e35
extern double g_fp1e10;      // 0x00A183F8  1e10
extern double g_fp1eMinus35; // 0x00A183F0  1e-35
// --- out-of-batch callees ----------------------------------------------------
// Builds a printf format in `out` from `modifier` (a length-modifier
// character appended after ".*", or 0) and the ios fmtflags; `self` is the
// facet (ecx on entry to the do_put rows).  Returns `out`.
char *helper_num_put_008B6649(uint32_t self, char *out, uint32_t modifier,
                             uint32_t flags); // 0x008B6649
// MSVCR100 sprintf_s, reached through the import thunk [0x009434C4].
int thunk_sprintf_s_008C6A46(char *buffer, std::size_t sizeOfBuffer,
                            const char *format, ...); // 0x008C6A46
// Emit engines, 11 word arguments: self, a08, a0C, a10, ios, a18, buffer,
// counter80, counter84, countLow, sprintf_s return value.  They differ only
// in the writer they reach (0x008BCAAB for the slot-3/slot-2 rows of vftable
// 0x00944B70, 0x008BD986 for the same slots of 0x00944C40).
void helper_num_put_008BCAAB(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30); // 0x008BCAAB
void helper_num_put_008BD986(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30); // 0x008BD986
// Stack-cookie check (SEH scaffolding; the fs:[0] chain is not modelled).
void __security_check_cookie(); // 0x008C68A1
// --- this continuation ------------------------------------------------------
// Slot 3 / slot 2 of num_put vftable 0x00944C40, thiscall (`this` in ecx,
// ret 0x1C: five argument words, the 8-byte value, then the hidden slot).
uint32_t num_put__vslot3_00944C40(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io7 *ios, uint32_t a18,
                                  double value, uint32_t self);
uint32_t num_put__vslot2_00944C40(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io7 *ios, uint32_t a18,
                                  double value, uint32_t self);
// Mid-function entries.  Standalone entries are impossible: the bodies read and
// write slots of the caller's frame (NumPutFrameIo7), the caller's ebx/ecx/esi
// and the caller's x87 stack, and they end with the caller's leave/ret 0x1C.
// The frame-slot ABI below takes those slots by reference.
//
// Entry x87 state for both: st(0) = value (already sign-adjusted), st(1) = 0.
// 0x008BEA1C is the tail 008BEA1C..008BEB1D of 008BE976 (emit 0x008BCAAB).
// 0x008BF701 is the tail 008BF701..008BF802 of 008BF65B (emit 0x008BD986).
void num_put__member_008BEA1C(X87Stack &x, NumPutFrameIo7 &frame,
                              basic_ios_io7 *ios, uint32_t self, uint32_t a08,
                              uint32_t a0C, uint32_t a10, uint32_t a18);
void num_put__member_008BF701(X87Stack &x, NumPutFrameIo7 &frame,
                              basic_ios_io7 *ios, uint32_t self, uint32_t a08,
                              uint32_t a0C, uint32_t a10, uint32_t a18);
    }
}
