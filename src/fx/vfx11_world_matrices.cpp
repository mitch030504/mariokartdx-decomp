// vfx11_world_matrices.cpp - B14-fx continuation 11, group `vfx`.
// 005E3AE0: per-entry world-matrix update of the vfx manager's matrix list.
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E3AE0 vfx_world_matrices_update_005E3AE0   [reconstructed]
// ECX = list owner; ret 0. The frame is 0x40-aligned (`and esp,-0x40`).
//
// For every entry pointer in [owner+0x00, owner+0x04):
// 1. matrix = identity (16 floats at [esp+0x78], the lift writes 1.0 on the
//    diagonal and 0.0 elsewhere with fst/fstp of an (st0=1.0, st1=0.0) pair);
// 2. mat4_mul_vec4(&matrix, entry->transform_08) when nonzero, then the same
//    for entry->transform_04;
// 3. vfx_effect_state_update(&matrix, &state): fills the 12-byte state at
//    [esp+0x6C] and leaves the matrix;
// 4. when owner->byte_10 is set and state.f1 (the lift's st0) is nonzero and
//    not NaN:
//      ratio = state.f0 / state.f1;
//      if (import_94339C((double)ratio) != 0) {
//          scale = diag(1, state.f2, 1, 1);
//          matrix = *mat4_mul(&matrix, &scale);
//      }
// 5. entry->owner_00->matrix_0C is overwritten with the final matrix after
//    the NaN message-box check (0x1B0, string 0x9B4198); when the extent at
//    entry->extent_5C is not NaN its value is also written to the three
//    diagonal entries +0x0C, +0x20 and +0x34 of that matrix.
//
// x87 idioms, verbatim:
//   fucompp + test ah,0x44 + jnp  = "if (!isnan(x))" here: PF is set only for
//     the unordered 0x44 result; the equal case (0x40) has odd parity and the
//     greater/less cases (0x00) even parity, so jnp is taken for 0x40 but not
//     for 0x00 / 0x44. The branch order (jnp before the 0.1 compare) makes the
//     code continue for x != 0 and for NaN, and skip only x == 0; the second
//     compare against the double 0.1 at [0xA17740] tests only parity, i.e. it
//     is a second NaN guard, not a magnitude test (cont-vfx10 described it as
//     "unordered or less", which the flags do not support).
//   fcom m32 + test ah,5 + jp      = "if (!isnan(extent))" (the C0 bit does
//     not affect parity, so "less" is not part of this test).
// @lift 005E3AE0
// @this ecx   (the list owner)
// @class VfxWorldUpdateList
// @branches 9
// @indirect 1
void vfx_world_matrices_update_005E3AE0(VfxWorldUpdateList *self)
{
    // The stack cookie (g_A57ABC) is compiler bookkeeping.
    if (self->begin_00 == self->end_04)
        return;

    for (VfxWorldMatrixEntry **cursor = self->begin_00;
         cursor != self->end_04; ++cursor) {
        VfxWorldMatrixEntry *entry = *cursor;

        float matrix[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        // 005E3B8F/005E3B9F: EAX = &matrix, ECX = entry->transform_08 / _04.
        if (entry->transform_08 != nullptr)                        // +0x08
            guest::mat4_mul_vec4(matrix, entry->transform_08);
        if (entry->transform_04 != nullptr)                        // +0x04
            guest::mat4_mul_vec4(matrix, entry->transform_04);

        // 005E3BB0: ESI = &matrix, EDI = &state.
        VfxMatrixState state;
        guest::vfx_effect_state_update(&matrix, &state);

        if (self->byte_10 != 0) {                                  // +0x10
            float x = state.f1;                                   // [esp+0x70]
            if (x != 0.0f) {
                // 005E3BD8: fcom qword [g_A17740] (0.1) + test ah,5 + jp is
                // a NaN guard; the magnitude is not tested.
                if (x == x) {
                    double ratio = state.f0 / x;                   // [esp+0x6C]
                    // 005E3BFB: call the imported function pointer at
                    // [0x94339C] with the double; it returns an int in EAX.
                    using DoubleToIntFn = int32_t (*)(double);
                    int32_t accepted =
                        reinterpret_cast<DoubleToIntFn>(g_94339C)(ratio);
                    if (accepted != 0) {
                        // Scale matrix diag(1, state.f2, 1, 1) at [esp+0x20];
                        // mat4_mul with ECX = &matrix and EAX = &out.
                        float scale[16] = {1, 0, 0, 0,
                                           0, state.f2, 0, 0,
                                           0, 0, 1, 0,
                                           0, 0, 0, 1};
                        float out[16];
                        const float *product =
                            guest::mat4_mul(&matrix, &scale, out);
                        for (int i = 0; i < 16; ++i)
                            matrix[i] = product[i];
                    }
                }
            }
        }
        // 005E3C84: matrix NaN message box, 0x1B0 pushed, EDX = &matrix.
        guest::matrix_nan_check_messagebox(
            0x1B0, reinterpret_cast<const char *>(g_9B4198), matrix);
        // The destination is entry->owner_00 + 0x0C.
        float *dest = entry_owner_matrix(entry);                    // +0x00 -> +0x0C
        for (int i = 0; i < 16; ++i)
            dest[i] = matrix[i];
        // 005E3C99: fcom extent_5C; jp skips on NaN; otherwise the extent is
        // written over the three diagonal entries.
        if (!(entry->extent_5C != entry->extent_5C)) {             // +0x5C
            dest[0] = entry->extent_5C;
            dest[5] = entry->extent_5C;
            dest[10] = entry->extent_5C;
        }
    }
    // 005E3CDE: KEEP_security_check_cookie(cookie).
}
}
