// ---------------------------------------------------------------------------
// math_cont_d.h - continuation of the math group, part D
//
// Two effect-render members that project through the viewport matrix and
// dispatch to a row of virtual methods on the effect object.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/vec3.h"

namespace mkdx {

void EffectDeferredRender0041CD30(void *self, void *arg); // 0x0041CD30
void EffectRender0041EF00(void *self, void *arg);         // 0x0041EF00

} // namespace mkdx
