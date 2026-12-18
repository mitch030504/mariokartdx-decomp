// ---------------------------------------------------------------------------
// ModelAnim.h - the model animation track object (catalog group model_anim).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// No RTTI name is available for this class: the catalog calls the group
// model_anim (track_select / track_value / track_offset / key_index_ratio /
// key_lerp), and the same names are kept here as descriptive names (LIKELY).
// Field roles come from the memory operations only; every offset is exact.
//
// The `this` register differs per method (EAX or ECX, or the stack), which is
// recorded in each @this annotation.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/shape_common.h"

namespace mkdx::shape {

// One 0x14-byte key entry of the array at keyBase.
struct ModelKey {
    uint32_t field_00;   // +0x00
    uint32_t field_04;   // +0x04
    uint32_t field_08;   // +0x08
    float frameCount;    // +0x0C truncated to int when summed, read as the last key's length
    uint32_t field_10;   // +0x10
};

class ModelAnim {
public:
    int32_t trackValue(int32_t frame);        // 0x008A3250
    int32_t trackOffset();                   // 0x008A3390
    int32_t trackSelect();                   // 0x008A3400
    int32_t keyIndexRatio(int32_t value);     // 0x008A3720
    int32_t keyLerp(int32_t frame, int32_t bound); // 0x008A3790

    // ---- fields proven by the five lifts above (offsets exact) ----
    uint8_t reserved_04[0x34];    // +0x04..0x38
    int32_t baseA;               // +0x38
    int32_t baseB;               // +0x3C
    int32_t frameIndex;          // +0x40
    int32_t frameOffset;         // +0x44
    int32_t baseC;               // +0x48
    uint8_t reserved_4C[0x1C];    // +0x4C..0x68
    int32_t trackCount;          // +0x68
    uint8_t reserved_6C[0x8];     // +0x6C..0x74
    int32_t elementStride;       // +0x74
    int32_t elementBase;         // +0x78
    uint8_t interpolateFlag;     // +0x7C
    uint8_t reserved_7D[0x3];     // +0x7D..0x80
    int32_t elementCount;        // +0x80
    int32_t elementOffset;       // +0x84
    uint8_t reserved_88[0x4];     // +0x88..0x8C
    int32_t blendWeight;         // +0x8C low byte tested as a flag, dword used as a multiplier
    int32_t bias;                // +0x90
    int32_t keyCount;            // +0x94
    uintptr_t keyBase;           // +0x98 base of the 0x14-byte key array; used as an integer in trackSelect
    int32_t extraA;              // +0x9C
    int32_t extraB;              // +0xA0
};

} // namespace mkdx::shape
