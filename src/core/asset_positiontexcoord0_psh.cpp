// asset_positiontexcoord0_psh.cpp - see include/mkdx/core/asset_positiontexcoord0_psh.h.
#include "mkdx/core/asset_positiontexcoord0_psh.h"
namespace mkdx {
// 0x008AAB40 - fills a weight table: w[i] = exp(-i*i / (2*spread)) / kernel
// and then normalizes the whole table by its (trapezoidal) total.
//
// The original is x87 code unrolled by four; this is the same arithmetic
// sequence written as loops. NOTE: the exact stack-slot identities depend on
// the runtime ESP alignment (the lift tracks [esp+N] symbolically through
// `and esp, ~7`), so the mapping of the two double constants onto the
// intermediate values is not established - the operation order is.
// @lift 008AAB40
// @this none
// @branches 11
// @indirect 0
void BuildPositionWeights(float spread, float *out, int count)
{
    double denom = (double)spread + (double)spread;   // [ebp-8]  = 2*sigma^2
    float kernelArg = spread * 6.2831854820251465f;    // 0x00A17890 = 2*pi
    float kernel = VectorArithmetic(kernelArg);        // 0x00410120

    float value = -0.0f / (float)denom;
    value = CrtExp(value);                            // 0x008F1BE8
    out[0] = value / kernel;

    for (int i = 1; i < count; ++i) {
        float t = (float)i;
        t = t * t / (float)denom;
        t = -t;
        t = CrtExp(t);
        out[i] = t / kernel;
    }

    // Trapezoidal total: endpoints once, interior weights twice (the
    // original accumulates pairs with 2.0 at 0x00A176E0).
    double total = (double)out[0];
    for (int i = 1; i < count - 1; ++i)
        total += 2.0 * (double)out[i];
    if (count > 1)
        total += (double)out[count - 1];

    float totalF = (float)total;
    for (int i = 0; i < count; ++i)
        out[i] /= totalF;
}
}
