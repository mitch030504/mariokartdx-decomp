// ---------------------------------------------------------------------------
// clPlayerCarGiant.h - entry points of the clPlayerCar giant bodies of this
// slice. The layout is the shared clMakeCarBaseGiant view (clPlayerCar own
// fields start at +0xC98 and are named there by offset).
//
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/race/clMakeCarBaseGiant.h"

namespace mkdx {

struct clPlayerCarGiant : clMakeCarBaseGiant {
};

// Entry points reconstructed in src/race/clPlayerCarGiant.cpp.
uint32_t PlayerCarBodyEntry_00663400(clPlayerCarGiant *self, ...);
uint32_t PlayerCarBodyEntry_00661200(clPlayerCarGiant *self, ...);
uint32_t PlayerCarBodyEntry_006621C0(clPlayerCarGiant *self, ...);

} // namespace mkdx
