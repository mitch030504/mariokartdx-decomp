// vfx2_0089.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 0089 range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 00899530 vfx__helper_00899530   [reconstructed]
// Register convention: EAX = destination, EDX = 4x4 matrix, [ebp+8] = source
// 4-float row, ret 4. Four times: writes destination columns 0, 1 and 3 as the
// dot product of the source row with matrix columns 0, 1 and 3; column 2 is
// never written. Source and destination advance by one 4-float row.
// @lift 00899530
// @branches 1
// @indirect 0
void vfx__helper_00899530(float *dst, const float *src, const float *matrix)
{
    float *out = dst;
    const float *row = src;
    for (int i = 0; i < 4; ++i) {
        out[0] = row[0] * matrix[0] + row[1] * matrix[4] +
                 row[2] * matrix[8] + row[3] * matrix[12];
        out[1] = row[0] * matrix[1] + row[1] * matrix[5] +
                 row[2] * matrix[9] + row[3] * matrix[13];
        out[3] = row[0] * matrix[3] + row[1] * matrix[7] +
                 row[2] * matrix[11] + row[3] * matrix[15];
        row += 4;
        out += 4;
    }
}
// ---------------------------------------------------------------------------
// 00899210 vfx_mode_dispatch   [reconstructed]
// EAX = value returned unchanged, three float stack arguments (ret 0xC).
// Each argument is compared with 0.0 through fucompp: the matching per-mode
// update runs only when the value is exactly zero (unordered/NaN and non-zero
// values skip). Updates: 008990F0([ebp+0x10]), 00898F90([ebp+8]),
// 00899040([ebp+0xC]).
// @lift 00899210
// @branches 3
// @indirect 0
uint32_t vfx_mode_dispatch(uint32_t eax_in, float a8, float aC, float a10)
{
    if (a10 == 0.0f)
        guest::vfx_type_update_008990F0(a10);
    if (a8 == 0.0f)
        guest::vfx_type_update_00898F90(a8);
    if (aC == 0.0f)
        guest::vfx_type_update_00899040(aC);
    return eax_in;
}
}
