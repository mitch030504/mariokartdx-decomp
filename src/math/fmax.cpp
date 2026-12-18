// ---------------------------------------------------------------------------
// fmax.cpp - 0x0040F7E0
// ---------------------------------------------------------------------------
#include "fmax.h"
namespace mkdx {
// 0x0040F7E0 - x87 compare of the two arguments; the larger one is returned.
// The compare is `fcom st(1)` + `test ah, 0x41` (C0 = b < a, C2 = unordered);
// both the "less" and the unordered case keep a, so ties and NaN select b/a
// exactly like `b >= a ? b : a`.
// @lift 0040F7E0
// @this none   (both values are stack arguments)
// @branches 1
// @indirect 0
float MaxFloat(float a, float b)
{
    return b >= a ? b : a;
}
}
