// ---------------------------------------------------------------------------
// math_cont_c.h - continuation of the math group, part C
//
// Three x87 kernels whose control flow is fully recovered but whose exact
// algebra is only partly decidable: a lattice weight kernel (0x00424360), a
// grid ray march (0x00431280) and a geometric predicate (0x004BA3C0).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/vec3.h"

namespace mkdx {

// Grid record of 0x00431280 ([ebp+8]): count at +0x00, table at +0x04,
// element stride at +0x08.
struct GridObject {
    int32_t count;          // +0x00
    uint8_t *table;         // +0x04
    float stride08;        // +0x08
};

void FpuWeightKernel00424360(float *out, float angle, float scale); // 0x00424360
float GridRayMarch00431280(GridObject *grid, const Vec3f *v, int32_t index); // 0x00431280
bool GeometryPredicate004BA3C0(const Vec3f *a, float limit, float limit2,
                               const Vec3f *b);          // 0x004BA3C0

} // namespace mkdx
