// ---------------------------------------------------------------------------
// math_rest_i.h - remaining math batch, part I
//
// 0x0042DF90: statistics pass over a byte buffer. Owner at [ebp+8] (EBX),
// ret 4. It computes index ranges from owner+0xD00/+0xD04, folds them into
// the sub-object at +0xD38 (flag byte +0x4C, floats +0x50/+0x54/+0x58),
// builds an accumulated histogram and finally rewrites a byte range.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// Sub-object at owner+0xD38.
struct EffectStats {
    uint8_t *field00;     // +0x00  output cursor of the final rewrite
    uint8_t pad04[0x0C];
    uint32_t field10;     // +0x10  pointer used as a base for the index walk
    uint32_t field14;     // +0x14
    uint8_t pad18[0x08];
    uint32_t field20;     // +0x20  index range start
    uint32_t field24;     // +0x24  index range end
    uint8_t pad28[0x24];
    uint8_t flag4C;       // +0x4C  cleared/set by the normalisation
    uint8_t pad4D[0x03];
    float field50;        // +0x50  divisor, then accumulation target
    float field54;        // +0x54
    uint8_t pad58[0x00];
    float field58;        // +0x58
};

// The owner of 0x0042DF90 ([ebp+8], EBX).
struct EffectStatsOwner {
    uint8_t pad00000[0xD00];
    uint8_t *dataD00;      // +0xD00  byte buffer
    uint32_t countD04;     // +0xD04
    uint8_t padD08[0x30];
    EffectStats *statsD38; // +0xD38
    uint8_t padD3C[0xC8];
    int32_t rangeE04;     // +0xE04
    uint8_t arrayE08[0x20]; // +0xE08  4 records of two words (walked to +0xE28)
};

// ===== external helpers (VA in the comment) ================================

uint32_t Fn8F1A20(void);                              // 0x008F1A20  x87 to integer conversion
uint32_t Fn8F1AE0(uint32_t a, uint32_t b, uint32_t c, uint32_t d); // 0x008F1AE0

// ===== globals and constants ==============================================

extern const double g_constA177D8;    // 0x00A177D8
extern const double g_constA178D8;    // 0x00A178D8
extern const float g_constA94C08;     // 0x00A94C08
extern const float g_constA94C0C;     // 0x00A94C0C
extern const float g_constA94C10;     // 0x00A94C10
extern float g_accumEAD0E0;           // 0x00EAD0E0
extern float g_accumEAD0E4;           // 0x00EAD0E4
extern uint8_t g_flagEAD0D3;          // 0x00EAD0D3
extern void *g_indirect9434BC;        // 0x009434BC  indirect call target

} // namespace mkdx
