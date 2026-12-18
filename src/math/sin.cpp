// ---------------------------------------------------------------------------
// sin.cpp - 0x004BE1C0
// ---------------------------------------------------------------------------
#include "sin.h"
namespace mkdx {
// 0x004BE1C0 - computes sin(x) then cos(x) through the two x87 wrappers.
// Arguments: [ebp+8] = x, [ebp+0xC] = sine out, [ebp+0x10] = cosine out.
// @lift 004BE1C0
// @this none
// @branches 0
// @indirect 0
void SinCos(float x, float *sinOut, float *cosOut)
{
    *sinOut = SinX87(x);   // 0x00415590
    *cosOut = CosX87(x);   // 0x00415570
}
}
