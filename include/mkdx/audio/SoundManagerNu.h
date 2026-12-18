// ---------------------------------------------------------------------------
// SoundManagerNu.h - 3D sound-node vector setters
//
// Four wrappers around the sound engine's node update (0x008ED120). They all
// validate a nus3::CHandle and then pass a 3-float vector plus a 4-char tag.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/audio/audio.h"

namespace mkdx {

// Updates one 3D node through the sound engine (target, vector, tag).
void SetNodeVector(void *target, const float *vector, uint32_t tag); // 0x008ED120

} // namespace mkdx
