// ---------------------------------------------------------------------------
// DeviceContext.h - reconstructed glue sources, group "DeviceContext"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Owner type in the validated type corpus: ml::gfx::DeviceContext

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x1EC  (enabled_1EC)
//   +0x1F0  (mode_1F0)
//   +0x1F4  (flags_1F4)
//   +0x1F8  (count_1F8)
//   +0x1FC  (flag_1FC)
//   +0x200  (handle_200)
//   +0x204  (flag_204)
//   +0x208  (flag_208)
//   +0x20C  (mode_20C)
//   +0x210  (scale_210)
//   +0x214  (state_table_214)
//   +0x218
//   +0x21C
//   +0x220
//   +0x224
//   +0x228
//   +0x22C
//   +0x230
//   +0x234
//   +0x238
//   +0x23C
//   +0x240
//   +0x244
//   +0x248
//   +0x24C
//   +0x250
//   +0x254
//   +0x258
//   +0x25C
//   +0x260
//   +0x264
//   +0x268
//   +0x26C
//   +0x270
//   +0x274
//   +0x278
//   +0x27C
//   +0x280
//   +0x284
//   +0x288
//   +0x28C
//   +0x290
//   +0x294
//   +0x298
//   +0x29C
//   +0x2A0
//   +0x2A4
//   +0x2A8
//   +0x2AC
//   +0x2B0
//   +0x2B4  (viewport_2B4)
//   +0x2B8
//   +0x2BC
//   +0x2C0
//   +0x2C4  (depth_range_2C4)
//   +0x2C8
//   +0x2CC  (matrix_2CC)
//   +0x2D0
//   +0x2D4
//   +0x2D8
//   +0x2DC
//   +0x2E0
//   +0x2E4
//   +0x2E8
//   +0x2EC
//   +0x2F0
//   +0x2F4
//   +0x2F8
//   +0x2FC
//   +0x300
//   +0x304
//   +0x308
//   +0x30C  (matrix_30C)
//   +0x310
//   +0x314
//   +0x318
//   +0x31C
//   +0x320
//   +0x324
//   +0x328
//   +0x32C
//   +0x330
//   +0x334
//   +0x338
//   +0x33C
//   +0x340
//   +0x344
//   +0x348
//   +0x34C  (matrix_34C)
//   +0x350
//   +0x354
//   +0x358
//   +0x35C
//   +0x360
//   +0x364
//   +0x368
//   +0x36C
//   +0x370
//   +0x374
//   +0x378
//   +0x37C
//   +0x380
//   +0x384
//   +0x388
//   +0x38C  (vector_38C)
//   +0x390
//   +0x394
//   +0x398
//   +0x39C  (float_39C)
//   +0x3A0  (ready_3A0)

// Reconstructed functions.
uint32_t sub_008A77A0(uint32_t in_esi);

} // namespace glue
} // namespace mkdx
