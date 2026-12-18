// vfx4_normalize.cpp - B14-fx continuation 4, group `vfx`.
// Per-type "build a 0x50-byte attach block" kernels, reconstructed from the
// lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Family shape (5 instances, one mnemonic sequence - they differ only in the
// source-record stride and, for 004DB3F0, three owner selector offsets):
//   EAX = owner (this), cdecl args: out_base, src_base, count, index[],
//   pair[].
// For each i in [0,count): idx = index[i];
//   src  = src_base  + idx*STRIDE  (per-object record, stride below)
//   dst  = out_base  + idx*0x50    (4x4 float matrix + tail vec4)
//   pair = pair[idx]              (per-type constants)
//   - dst matrix from selector 1 (identity / pair->matrix_90 / src->matrix_08)
//   - dst tail   from selector 2 (identity test / pair->vec_D0 / src->vec_0C)
//   - dst row 3  from selector 3 (pair->matrix_90[12..14] / block->vec_30)
//   - src->out0 = dst; src->out1 = dst->tail
// The original keeps two x87 values live across the whole loop (entry
// fld1; fldz -> 0.0/1.0) and rotates them with fxch; the swaps are modelled
// explicitly so the state after each path matches the lift exactly.
#include "mkdx/fx/vfx4.h"
namespace mkdx::fx {
namespace {

void swap_pair(float &st0, float &st1)
{
    float t = st0;
    st0 = st1;
    st1 = t;
}

} // namespace
// ---------------------------------------------------------------------------
// 004D9660 vfx_geometry_normalize_kernel_004D9660   [reconstructed]
// Source-record stride 0x1D4; owner selectors: row 3 at +0x60,
// matrix at +0x64, tail at +0x68.
// @lift 004D9660
// @this eax
// @class VfxNormalizeOwner
// @branches 14
// @indirect 0
// @delegated 0x04 0x08 0x0C (tail writes through eax = dst+0x40)
void vfx_geometry_normalize_kernel_004D9660(VfxNormalizeOwner *owner, uint8_t *out_base,
                                        uint8_t *src_base, int32_t count,
                                        const int32_t *index, VfxNormalizePair *const *pairs)
{
    // x87 st(0)/st(1) live across the loop; entry fld1; fldz -> st0 = 0, st1 = 1.
    float st0 = 0.0f;
    float st1 = 1.0f;

    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t idx = static_cast<uint32_t>(index[i]);
        auto *src = reinterpret_cast<VfxNormalizeSource *>(src_base + idx * 0x1D4u);
        auto *dst = reinterpret_cast<VfxNormalizeDest *>(out_base + idx * 0x50u);
        VfxNormalizePair *pair = pairs[idx];

        // -- matrix fill (selector owner +0x64) ------------------
        switch (owner->field_64) {
        case 0:  // identity from the live st0/st1 pair
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = (k % 5 == 0) ? st1 : st0;
            break;
        case 1:  // full 4x4 from the per-type record
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = pair->matrix_90[k];
            break;
        case 2:  // full 4x4 from the source data block
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = src->matrix_08[k];
            break;
        }

        // -- tail vector (selector owner +0x68) --------------------
        switch (owner->field_68) {
        case 0:
            if (st0 == pair->vec_D0[0] && st0 == pair->vec_D0[1] &&
                st0 == pair->vec_D0[2] && st1 == pair->vec_D0[3]) {
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            } else {
                // not the identity rotation: re-orthonormalize the rows
                guest::vec3_normalize(dst->matrix);
                guest::vec3_normalize(dst->matrix + 4);
                guest::vec3_normalize(dst->matrix + 8);
                st0 = 1.0f;  // fldz
                st1 = 0.0f;  // fld1
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            }
            // fxch; fxch (the two swaps cancel on this path)
            break;
        case 1:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, pair->vec_D0[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, pair->vec_D0[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, pair->vec_D0[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = pair->vec_D0[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        case 2:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, src->vec_0C[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, src->vec_0C[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, src->vec_0C[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = src->vec_0C[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        }

        // -- row 3 (selector owner +0x60) ---------------------------
        auto *block = reinterpret_cast<VfxTypeBlock *>(src->matrix_08);
        bool have_row3 = true;
        switch (owner->field_60) {
        case 0:
            dst->matrix[12] = pair->matrix_90[12];
            dst->matrix[13] = pair->matrix_90[13];
            dst->matrix[14] = pair->matrix_90[14];
            break;
        case 1:
            dst->matrix[12] = block->vec_30[0];
            dst->matrix[13] = block->vec_30[1];
            dst->matrix[14] = block->vec_30[2];
            break;
        default:
            have_row3 = false;  // row 3 keeps whatever the matrix fill wrote
            break;
        }
        if (have_row3)
            dst->matrix[15] = st1;  // fst st(2) after the push

        src->out0 = dst;
        src->out1 = dst->tail;
    }
}
// ---------------------------------------------------------------------------
// 004D9D70 vfx_geometry_normalize_kernel_004D9D70   [reconstructed]
// Source-record stride 0x154; owner selectors: row 3 at +0x60,
// matrix at +0x64, tail at +0x68.
// @lift 004D9D70
// @this eax
// @class VfxNormalizeOwner
// @branches 14
// @indirect 0
// @delegated 0x04 0x08 0x0C (tail writes through eax = dst+0x40)
void vfx_geometry_normalize_kernel_004D9D70(VfxNormalizeOwner *owner, uint8_t *out_base,
                                        uint8_t *src_base, int32_t count,
                                        const int32_t *index, VfxNormalizePair *const *pairs)
{
    // x87 st(0)/st(1) live across the loop; entry fld1; fldz -> st0 = 0, st1 = 1.
    float st0 = 0.0f;
    float st1 = 1.0f;

    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t idx = static_cast<uint32_t>(index[i]);
        auto *src = reinterpret_cast<VfxNormalizeSource *>(src_base + idx * 0x154u);
        auto *dst = reinterpret_cast<VfxNormalizeDest *>(out_base + idx * 0x50u);
        VfxNormalizePair *pair = pairs[idx];

        // -- matrix fill (selector owner +0x64) ------------------
        switch (owner->field_64) {
        case 0:  // identity from the live st0/st1 pair
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = (k % 5 == 0) ? st1 : st0;
            break;
        case 1:  // full 4x4 from the per-type record
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = pair->matrix_90[k];
            break;
        case 2:  // full 4x4 from the source data block
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = src->matrix_08[k];
            break;
        }

        // -- tail vector (selector owner +0x68) --------------------
        switch (owner->field_68) {
        case 0:
            if (st0 == pair->vec_D0[0] && st0 == pair->vec_D0[1] &&
                st0 == pair->vec_D0[2] && st1 == pair->vec_D0[3]) {
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            } else {
                // not the identity rotation: re-orthonormalize the rows
                guest::vec3_normalize(dst->matrix);
                guest::vec3_normalize(dst->matrix + 4);
                guest::vec3_normalize(dst->matrix + 8);
                st0 = 1.0f;  // fldz
                st1 = 0.0f;  // fld1
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            }
            // fxch; fxch (the two swaps cancel on this path)
            break;
        case 1:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, pair->vec_D0[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, pair->vec_D0[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, pair->vec_D0[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = pair->vec_D0[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        case 2:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, src->vec_0C[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, src->vec_0C[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, src->vec_0C[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = src->vec_0C[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        }

        // -- row 3 (selector owner +0x60) ---------------------------
        auto *block = reinterpret_cast<VfxTypeBlock *>(src->matrix_08);
        bool have_row3 = true;
        switch (owner->field_60) {
        case 0:
            dst->matrix[12] = pair->matrix_90[12];
            dst->matrix[13] = pair->matrix_90[13];
            dst->matrix[14] = pair->matrix_90[14];
            break;
        case 1:
            dst->matrix[12] = block->vec_30[0];
            dst->matrix[13] = block->vec_30[1];
            dst->matrix[14] = block->vec_30[2];
            break;
        default:
            have_row3 = false;  // row 3 keeps whatever the matrix fill wrote
            break;
        }
        if (have_row3)
            dst->matrix[15] = st1;  // fst st(2) after the push

        src->out0 = dst;
        src->out1 = dst->tail;
    }
}
// ---------------------------------------------------------------------------
// 004DA310 vfx_geometry_normalize_kernel_004DA310   [reconstructed]
// Source-record stride 0x0CC; owner selectors: row 3 at +0x60,
// matrix at +0x64, tail at +0x68.
// @lift 004DA310
// @this eax
// @class VfxNormalizeOwner
// @branches 14
// @indirect 0
// @delegated 0x04 0x08 0x0C (tail writes through eax = dst+0x40)
void vfx_geometry_normalize_kernel_004DA310(VfxNormalizeOwner *owner, uint8_t *out_base,
                                        uint8_t *src_base, int32_t count,
                                        const int32_t *index, VfxNormalizePair *const *pairs)
{
    // x87 st(0)/st(1) live across the loop; entry fld1; fldz -> st0 = 0, st1 = 1.
    float st0 = 0.0f;
    float st1 = 1.0f;

    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t idx = static_cast<uint32_t>(index[i]);
        auto *src = reinterpret_cast<VfxNormalizeSource *>(src_base + idx * 0x0CCu);
        auto *dst = reinterpret_cast<VfxNormalizeDest *>(out_base + idx * 0x50u);
        VfxNormalizePair *pair = pairs[idx];

        // -- matrix fill (selector owner +0x64) ------------------
        switch (owner->field_64) {
        case 0:  // identity from the live st0/st1 pair
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = (k % 5 == 0) ? st1 : st0;
            break;
        case 1:  // full 4x4 from the per-type record
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = pair->matrix_90[k];
            break;
        case 2:  // full 4x4 from the source data block
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = src->matrix_08[k];
            break;
        }

        // -- tail vector (selector owner +0x68) --------------------
        switch (owner->field_68) {
        case 0:
            if (st0 == pair->vec_D0[0] && st0 == pair->vec_D0[1] &&
                st0 == pair->vec_D0[2] && st1 == pair->vec_D0[3]) {
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            } else {
                // not the identity rotation: re-orthonormalize the rows
                guest::vec3_normalize(dst->matrix);
                guest::vec3_normalize(dst->matrix + 4);
                guest::vec3_normalize(dst->matrix + 8);
                st0 = 1.0f;  // fldz
                st1 = 0.0f;  // fld1
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            }
            // fxch; fxch (the two swaps cancel on this path)
            break;
        case 1:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, pair->vec_D0[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, pair->vec_D0[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, pair->vec_D0[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = pair->vec_D0[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        case 2:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, src->vec_0C[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, src->vec_0C[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, src->vec_0C[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = src->vec_0C[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        }

        // -- row 3 (selector owner +0x60) ---------------------------
        auto *block = reinterpret_cast<VfxTypeBlock *>(src->matrix_08);
        bool have_row3 = true;
        switch (owner->field_60) {
        case 0:
            dst->matrix[12] = pair->matrix_90[12];
            dst->matrix[13] = pair->matrix_90[13];
            dst->matrix[14] = pair->matrix_90[14];
            break;
        case 1:
            dst->matrix[12] = block->vec_30[0];
            dst->matrix[13] = block->vec_30[1];
            dst->matrix[14] = block->vec_30[2];
            break;
        default:
            have_row3 = false;  // row 3 keeps whatever the matrix fill wrote
            break;
        }
        if (have_row3)
            dst->matrix[15] = st1;  // fst st(2) after the push

        src->out0 = dst;
        src->out1 = dst->tail;
    }
}
// ---------------------------------------------------------------------------
// 004DAD70 vfx_geometry_normalize_kernel_004DAD70   [reconstructed]
// Source-record stride 0x134; owner selectors: row 3 at +0x60,
// matrix at +0x64, tail at +0x68.
// @lift 004DAD70
// @this eax
// @class VfxNormalizeOwner
// @branches 14
// @indirect 0
// @delegated 0x04 0x08 0x0C (tail writes through eax = dst+0x40)
void vfx_geometry_normalize_kernel_004DAD70(VfxNormalizeOwner *owner, uint8_t *out_base,
                                        uint8_t *src_base, int32_t count,
                                        const int32_t *index, VfxNormalizePair *const *pairs)
{
    // x87 st(0)/st(1) live across the loop; entry fld1; fldz -> st0 = 0, st1 = 1.
    float st0 = 0.0f;
    float st1 = 1.0f;

    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t idx = static_cast<uint32_t>(index[i]);
        auto *src = reinterpret_cast<VfxNormalizeSource *>(src_base + idx * 0x134u);
        auto *dst = reinterpret_cast<VfxNormalizeDest *>(out_base + idx * 0x50u);
        VfxNormalizePair *pair = pairs[idx];

        // -- matrix fill (selector owner +0x64) ------------------
        switch (owner->field_64) {
        case 0:  // identity from the live st0/st1 pair
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = (k % 5 == 0) ? st1 : st0;
            break;
        case 1:  // full 4x4 from the per-type record
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = pair->matrix_90[k];
            break;
        case 2:  // full 4x4 from the source data block
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = src->matrix_08[k];
            break;
        }

        // -- tail vector (selector owner +0x68) --------------------
        switch (owner->field_68) {
        case 0:
            if (st0 == pair->vec_D0[0] && st0 == pair->vec_D0[1] &&
                st0 == pair->vec_D0[2] && st1 == pair->vec_D0[3]) {
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            } else {
                // not the identity rotation: re-orthonormalize the rows
                guest::vec3_normalize(dst->matrix);
                guest::vec3_normalize(dst->matrix + 4);
                guest::vec3_normalize(dst->matrix + 8);
                st0 = 1.0f;  // fldz
                st1 = 0.0f;  // fld1
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            }
            // fxch; fxch (the two swaps cancel on this path)
            break;
        case 1:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, pair->vec_D0[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, pair->vec_D0[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, pair->vec_D0[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = pair->vec_D0[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        case 2:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, src->vec_0C[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, src->vec_0C[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, src->vec_0C[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = src->vec_0C[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        }

        // -- row 3 (selector owner +0x60) ---------------------------
        auto *block = reinterpret_cast<VfxTypeBlock *>(src->matrix_08);
        bool have_row3 = true;
        switch (owner->field_60) {
        case 0:
            dst->matrix[12] = pair->matrix_90[12];
            dst->matrix[13] = pair->matrix_90[13];
            dst->matrix[14] = pair->matrix_90[14];
            break;
        case 1:
            dst->matrix[12] = block->vec_30[0];
            dst->matrix[13] = block->vec_30[1];
            dst->matrix[14] = block->vec_30[2];
            break;
        default:
            have_row3 = false;  // row 3 keeps whatever the matrix fill wrote
            break;
        }
        if (have_row3)
            dst->matrix[15] = st1;  // fst st(2) after the push

        src->out0 = dst;
        src->out1 = dst->tail;
    }
}
// ---------------------------------------------------------------------------
// 004DB3F0 vfx_geometry_normalize_kernel_004DB3F0   [reconstructed]
// Source-record stride 0x160; owner selectors: row 3 at +0x5C,
// matrix at +0x60, tail at +0x64.
// @lift 004DB3F0
// @this eax
// @class VfxNormalizeOwner
// @branches 14
// @indirect 0
// @delegated 0x04 0x08 0x0C (tail writes through eax = dst+0x40)
void vfx_geometry_normalize_kernel_004DB3F0(VfxNormalizeOwner *owner, uint8_t *out_base,
                                        uint8_t *src_base, int32_t count,
                                        const int32_t *index, VfxNormalizePair *const *pairs)
{
    // x87 st(0)/st(1) live across the loop; entry fld1; fldz -> st0 = 0, st1 = 1.
    float st0 = 0.0f;
    float st1 = 1.0f;

    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t idx = static_cast<uint32_t>(index[i]);
        auto *src = reinterpret_cast<VfxNormalizeSource *>(src_base + idx * 0x160u);
        auto *dst = reinterpret_cast<VfxNormalizeDest *>(out_base + idx * 0x50u);
        VfxNormalizePair *pair = pairs[idx];

        // -- matrix fill (selector owner +0x60) ------------------
        switch (owner->field_60) {
        case 0:  // identity from the live st0/st1 pair
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = (k % 5 == 0) ? st1 : st0;
            break;
        case 1:  // full 4x4 from the per-type record
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = pair->matrix_90[k];
            break;
        case 2:  // full 4x4 from the source data block
            for (int k = 0; k < 16; ++k)
                dst->matrix[k] = src->matrix_08[k];
            break;
        }

        // -- tail vector (selector owner +0x64) --------------------
        switch (owner->field_64) {
        case 0:
            if (st0 == pair->vec_D0[0] && st0 == pair->vec_D0[1] &&
                st0 == pair->vec_D0[2] && st1 == pair->vec_D0[3]) {
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            } else {
                // not the identity rotation: re-orthonormalize the rows
                guest::vec3_normalize(dst->matrix);
                guest::vec3_normalize(dst->matrix + 4);
                guest::vec3_normalize(dst->matrix + 8);
                st0 = 1.0f;  // fldz
                st1 = 0.0f;  // fld1
                dst->tail[0] = st1;
                dst->tail[1] = st1;
                dst->tail[2] = st1;
                dst->tail[3] = st1;
            }
            // fxch; fxch (the two swaps cancel on this path)
            break;
        case 1:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, pair->vec_D0[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, pair->vec_D0[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, pair->vec_D0[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = pair->vec_D0[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        case 2:
            // fstp st(0); fstp st(0): the pair is discarded
            guest::vec3_normalize_copy(dst->matrix, src->vec_0C[0]);
            guest::vec3_normalize_copy(dst->matrix + 4, src->vec_0C[1]);
            guest::vec3_normalize_copy(dst->matrix + 8, src->vec_0C[2]);
            st0 = 1.0f;  // fldz
            st1 = 0.0f;  // fld1
            for (int k = 0; k < 4; ++k)
                dst->tail[k] = src->vec_0C[k];
            swap_pair(st0, st1);  // fxch -> st0 = 0, st1 = 1
            break;
        }

        // -- row 3 (selector owner +0x5C) ---------------------------
        auto *block = reinterpret_cast<VfxTypeBlock *>(src->matrix_08);
        bool have_row3 = true;
        switch (owner->field_5C) {
        case 0:
            dst->matrix[12] = pair->matrix_90[12];
            dst->matrix[13] = pair->matrix_90[13];
            dst->matrix[14] = pair->matrix_90[14];
            break;
        case 1:
            dst->matrix[12] = block->vec_30[0];
            dst->matrix[13] = block->vec_30[1];
            dst->matrix[14] = block->vec_30[2];
            break;
        default:
            have_row3 = false;  // row 3 keeps whatever the matrix fill wrote
            break;
        }
        if (have_row3)
            dst->matrix[15] = st1;  // fst st(2) after the push

        src->out0 = dst;
        src->out1 = dst->tail;
    }
}
}
