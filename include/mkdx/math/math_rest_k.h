// ---------------------------------------------------------------------------
// math_rest_k.h - remaining math batch, part K
//
// 0x008330E0: closest-point / distance routine between two points and a
// direction. All five inputs arrive on the stack (cdecl, no popped bytes),
// so there is no `this` register.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// ===== external helpers (VA in the comment) ================================

float MaxFloat(float a, float b);            // 0x0040F7E0  returns the larger

// ===== globals and constants ==============================================

extern const float g_collisionRadiusA17E28; // 0x00A17E28  squared-length limit

} // namespace mkdx
