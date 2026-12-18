// ---------------------------------------------------------------------------
// fragments.cpp - mid-function extents that cannot stand alone.
//
// These two VAs are entries inside larger functions (the partition catalog
// classes them as covered): they inherit the caller's frame, registers and a
// live x87 stack, so there is no prologue to reconstruct and no way to emit a
// compilable standalone function without inventing the caller. They are
// documented here with the caller-frame facts the lift proves, and they are
// not annotated @lift (the checker only sees whole functions).
//
// Target: MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// ---------------------------------------------------------------------------
#include "mkdx/race/clMakeCarBase.h"
namespace mkdx {
// @fragment 0064FFD1
// Parent: the giant 0x0064FE29 extent (owned by the giant pass).
// Ends: falls into 0x00650039 (no return of its own).
// Caller frame (from the lift):
//   ESI  - pointer to a state object; float at +0x24 is compared and written
//   EBX  - clMakeCarBase; float at +0x8B8 is read (m_floats_8A4[5])
//   x87  - st0/st1 live on entry; the extent consumes and rewrites them
//   [esp+0x10], [esp+0x3C] - caller stack slots used for the compare results
// Flow: st0 vs [esi+0x24] -> conditional fchs -> vs [esp+0x3C]; when ordered
// also [esi+0x24] * [ebx+0x8B8] vs st1 and [ebx+0x8B8] vs st2; the final value
// is stored at [esi+0x24] before the jump to 0x00650039.
// Standalone reconstruction: impossible (inherited x87 stack + caller slots).
// @fragment 0065527B
// Parent: shared tail of the giant extents 0x0064EE00 / 0x0064FB91 / ...
// Ends: this extent actually contains the epilogue (ret 0xC); it is listed as
// a fragment because it has no prologue and depends on the parent frame.
// Caller frame (from the lift):
//   EBX  - clMakeCarBase (fields +0xCC, +0xD0, +0xC3C, +0xEC/+0xF0,
//          +0x890/+0x894/+0x898, +0x818, +0xC00, +0x354, +0x20, +0xC78)
//   [ebp+0xC] - delta float
//   [esp+0x1170] - stack cookie of the parent frame (0xA57ABC ^ esp)
// Flow: 0x0064BBF0 on ebx+0x9FC; when +0xD0 and +0xC3C == 5, 0x00677210 on
// the +0xD0 list; clears flag bit 8%[+0xF0]; forwards delta to the three
// blocks +0x890/+0x894/+0x898 (0x66EB40/0x66EC40/0x66ED70); decays +0x818
// and +0xC00; 0x671940; 0x405B40(+0x354, +0x20); +0xC78 = 0; cookie check and
// ret 0xC.
// Standalone reconstruction: not emitted - the function boundary belongs to
// the giant pass, this file only records the facts.
}
