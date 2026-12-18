// B12-render continuation 3: cubic curve bases and the float minimum.
// All three bodies are x87 stack code; every store to a stack slot is a
// single-precision rounding point, kept as a float local below. The extended
// intermediates themselves cannot be reproduced in portable C, so the
// expressions are written in the exact x87 grouping and marked accordingly.
#include "mkdx/render/VfxCurve.h"
namespace render {
// @lift 004BEF00
// @branches 0
// @indirect 0
// @cc cdecl 5 (t, p0, p1, m0, m1; returns the basis value in st0)
//
// Cubic Hermite basis: h00*p0 + h01*p1 + h10*m0 + h11*m1 with
// h00 = 2t^3-3t^2+1, h01 = 3t^2-2t^3, h10 = t^3-2t^2+t, h11 = t^3-t^2.
// t^2 and t^3 are rounded to float at their stores (004BEF0B / 004BEF10);
// the basis terms are then combined on the x87 stack (extended precision).
float EvaluateCubicHermiteBasis(float t, float p0, float p1, float m0, float m1)
{
    float t2 = t * t;                          // 0x004BEF09, stored [ebp-4]
    float t3 = t2 * t;                         // 0x004BEF0E, stored [ebp+8]
    double h00 = g_hermite2 * t3 - g_hermite3 * t2 + g_hermite1; // 0x004BEF1E-2F
    double h01 = g_hermite3 * t2 - g_hermite2 * t3;              // 0x004BEF3A
    double h10 = t + (t3 - g_hermite2 * t2);                     // 0x004BEF49-4D
    double h11 = t3 - t2;                                        // 0x004BEF58
    // x87 accumulates left to right; the final value is returned unrounded.
    return static_cast<float>(h00 * p0 + h01 * p1 + h10 * m0 + h11 * m1);
}
// @lift 004BEF70
// @branches 0
// @indirect 0
// @cc cdecl 5 (t, p0, p1, p2, p3; returns the basis value in st0)
//
// Cubic Bezier basis: u = 1-t; (1-t)^3*p0 + 3(1-t)^2 t*p1 +
// 3(1-t)t^2*p2 + t^3*p3. u and the shared 3ut term are rounded to float at
// their stores (004BEF7C / 004BEF8C); the rest stays on the x87 stack.
float EvaluateCubicBezierBasis(float t, float p0, float p1, float p2, float p3)
{
    float u = 1.0f - t;                        // 0x004BEF7A, stored [ebp+8]
    float ut3 = u * t * g_hermite3;            // 0x004BEF84/86, stored [ebp+8]
    // Exact x87 grouping: ((p0*u)*u)*u, then + ((ut3*p1)*u),
    // then + ((ut3*p2)*t), then + (((p3*t)*t)*t).
    double acc = ((p0 * u) * u) * u;           // 0x004BEF91-96
    acc = acc + ((ut3 * p1) * u);              // 0x004BEF9B-A4
    acc = acc + ((ut3 * p2) * t);              // 0x004BEFA6-AB
    double d = ((p3 * t) * t) * t;             // 0x004BEFAD-B6
    return static_cast<float>(d + acc);        // 0x004BEFB6
}
// @lift 004C2030
// @branches 1
// @indirect 0
// @cc cdecl 2 (a, b; returns the chosen value in st0)
//
// IEEE single-precision minimum as the compiler lowers fminf: compute a-b,
// then test the x87 C0 flag against 0.0f (0x00946774). C0 set (a-b negative or
// unordered) returns a, otherwise b. The difference is rounded to float at
// 004C2041 before the compare.
float MinFloat(float a, float b)
{
    float diff = a - b;                       // 0x004C203D-41
    // C0 clear <=> diff >= 0 (in C: !(diff >= 0.0f), true for NaN too).
    return !(diff >= g_floatZero) ? a : b;    // 0x004C2047-52
}
}
