// ---------------------------------------------------------------------------
// ModelElement.h - ModelElement array builder (group ModelElement, 1 function)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

extern uint32_t g_modelStride;      // 0x00EC2AF4 (element stride multiplier)

class ModelElement {
public:
    bool Build(uint32_t count);     // 0x0089F080 (this in EDI)

    uint32_t field08;      // +0x08  owner/source pointer for sub-objects
    uint8_t pad0C[0x64];    // +0x0C
    uint8_t *field70;      // +0x70  element array (after the 0x10-byte header)
    uint32_t field74;      // +0x74  bytes per allocation step
};

} // namespace mkdx::shape
