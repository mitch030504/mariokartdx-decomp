// ---------------------------------------------------------------------------
// sin.h - trigonometric wrappers (group sin, 1 function)
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

float SinX87(float x);   // 0x00415590
float CosX87(float x);   // 0x00415570

// 0x004BE1C0 - fills the sine and the cosine of x.
void SinCos(float x, float *sinOut, float *cosOut);

} // namespace mkdx
