// ---------------------------------------------------------------------------
// asset_positiontexcoord0_psh.h - position -> texcoord weight table builder.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Builds `count` normalized float weights from `spread` into `out`.
void BuildPositionWeights(float spread, float *out, int count); // 0x008AAB40

float VectorArithmetic(float x);        // 0x00410120 (math helper, result in st0)
float CrtExp(float x);                 // 0x008F1BE8 (_CIexp thunk)

} // namespace mkdx
