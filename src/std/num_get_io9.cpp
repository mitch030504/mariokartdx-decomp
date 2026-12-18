// ---------------------------------------------------------------------------
// num_get_io9.cpp - three superset entries of the num_get do_get rows
// (B04-std cont-io9).
//
// Each row is the cont-io8 fragment preceded by seven instructions, so the
// reconstruction is that prefix plus a call to the cont-io8 row by name.
// Exact extent relations (measured, not guessed):
//
//   0x008B55EB  lift extent ends at 0x008B585D (falls through to 0x008B5860)
//               0x008B5600  lift extent [0x008B5600,0x008B5865)
//               calls(008B55EB) = calls(008B5600) - {0x008C6F0F} + {0x008B5860}
//               branches 43 = 2 (prefix) + 41 (0x008B5600)
//   0x008BC7BF  lift extent ends at 0x008BCAA2 (falls through to 0x008BCAA5)
//               0x008BC7D4  lift extent [0x008BC7D4,0x008BCAA5)
//               calls(008BC7BF) = calls(008BC7D4) - {0x008C6F0F} + {0x008BCAA5}
//               branches 42 = 2 + 40
//   0x008BD69A  lift extent ends at 0x008BD97D (falls through to 0x008BD980)
//               0x008BD6AF  lift extent [0x008BD6AF,0x008BD980)
//               calls(008BD69A) = calls(008BD6AF) - {0x008C6F0F} + {0x008BD980}
//               branches 42 = 2 + 40
//
// The 0x008C6F0F call is the shared cookie check that the cont-io8 rows
// include after the fallthrough point; the 0x008B5860 / 0x008BCAA5 /
// 0x008BD980 targets are the fallthrough entries themselves.  Straight-line
// code, so executing one or the other is the same instruction sequence.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io9.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// 0x008B55EB - superset entry of the 0x008B5600 row (narrow do_get)
// ===========================================================================
// @lift 008B55EB
// @this esi
// @class NumGetParserIo8
// @delegated 0x4 0x5
// @branches 43
// @indirect 1
// @coveredBy 008B5600
// @tailTargets 0x008B5860
void num_get__member_008B55EB(NumGetFrameB5600 &f, NumGetParserIo8 &p)
{
    // 0x008B55EB-FD: a digit was accepted and nothing has been stored yet -
    // emit a leading '0' through the output cursor.
    if (f.flag49 != 0 && f.slot58 == 0) {   // 0x008B55EF je / 0x008B55F5 jne
        *f.out50++ = '0';                  // 0x008B55F7-FD
    }
    // 0x008B5600-5D: the cont-io8 reconstruction of this row's tail.
    num_get__member_008B5600(f, p);
}
// ===========================================================================
// 0x008BC7BF - superset entry of the 0x008BC7D4 row (2-byte do_get)
// ===========================================================================
// @lift 008BC7BF
// @this esi
// @class NumGetParserIo8
// @delegated 0x4 0x6
// @branches 42
// @indirect 1
// @coveredBy 008BC7D4
// @tailTargets 0x008BCAA5
void num_get__member_008BC7BF(NumGetFrameBC7D4 &f, NumGetParserIo8 &p)
{
    // 0x008BC7BF-D1: same leading-zero prefix; the counter is the digit
    // limit [ebp-0x60] instead of [ebp-0x58].
    if (f.flag49 != 0 && f.limit60 == 0) {  // 0x008BC7C3 je / 0x008BC7C9 jne
        *f.out50++ = '0';                  // 0x008BC7CB-D1
    }
    // 0x008BC7D4-A2: the cont-io8 reconstruction of this row's tail.
    num_get__member_008BC7D4(f, p);
}
// ===========================================================================
// 0x008BD69A - superset entry of the 0x008BD6AF row (2-byte do_get)
// ===========================================================================
// @lift 008BD69A
// @this esi
// @class NumGetParserIo8
// @delegated 0x4 0x6
// @branches 42
// @indirect 1
// @coveredBy 008BD6AF
// @tailTargets 0x008BD980
void num_get__member_008BD69A(NumGetFrameBC7D4 &f, NumGetParserIo8 &p)
{
    // 0x008BD69A-AC: same prefix as 0x008BC7BF.
    if (f.flag49 != 0 && f.limit60 == 0) {  // 0x008BD69E je / 0x008BD6A4 jne
        *f.out50++ = '0';                  // 0x008BD6A6-AC
    }
    // 0x008BD6AF-7D: the cont-io8 reconstruction of this row's tail.
    num_get__member_008BD6AF(f, p);
}
    }
}
