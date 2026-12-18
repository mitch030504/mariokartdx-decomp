// vfx13_angle_wrap.cpp - B14-fx continuation 13, group `vfx`.
// 004C1FC0 angle_delta_wrap: a three-float x87 leaf re-examined from the real
// opcodes (the lift elides the two fxch instructions).
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C1FC0 angle_delta_wrap_004C1FC0   [reconstructed from the opcodes]
// [ebp+8] = a, [ebp+0xC] = b, [ebp+0x10] = c; returns a float in st(0);
// `ret` with no immediate, so the caller pops the arguments.
//
// The lift drops the `fxch st(1)` at 0x4C1FCF and 0x4C1FFB, which is what made
// this function resisted. With the real instruction stream:
//   1. t = b - a  (DE EA = fsubrp st,st(2), verified semantics
//      st(2) := st(0) - st(2), pop);
//   2. m = (b > a) ? a : b:  the fcom/fnstsw/test ah,0x41/jp pair takes the
//      branch when b <= a or unordered, and the branch keeps b while the
//      fall-through keeps a;
//   3. n = c - m;
//   4. return (n >= 0) ? c : m   (test ah,0x1/jne: C0 set means n < 0, and
//      unordered also has C0 set, so a NaN n returns m).
// In short: m = min(a, b) (NaN selects b) and the result is max(c, m) with
// NaN in c selecting m.
// @lift 004C1FC0
// @branches 2
// @indirect 0
float angle_delta_wrap_004C1FC0(float a, float b, float c)
{
    // 004C1FCd: DE EA fsubrp st(2); 004C1FCF fxch st(1) (lift-elided).
    // 004C1FD9: fcom st(1) against 0.0; 004C1FE2 jp.
    float m = (b > a) ? a : b;   // NaN compares false, so b is kept
    float n = c - m;            // 004C1FF9 fsubrp st(2); 004C1FFB fxch
    // 004C2003 fcomp st(3); 004C2009 test ah,1; 004C200C jne.
    return (n >= 0.0f) ? c : m;  // NaN n is false -> m
}
}
