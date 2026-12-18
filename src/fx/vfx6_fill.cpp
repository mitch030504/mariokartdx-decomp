// vfx6_fill.cpp - B14-fx continuation 6, group `vfx`.
// Matrix-record fillers reconstructed from lift/<VA>.c.
#include "mkdx/fx/vfx6.h"
namespace mkdx::fx {
namespace {

// Writes one 0x50-byte record: a 4x4 matrix with `diag` on the diagonal and
// `off` elsewhere, followed by a fourth row (off, off, off, diag). This is the
// exact store set of the lifted body.
void fill_matrix_0x50(uint8_t *base, float diag, float off)
{
    float *m = reinterpret_cast<float *>(base);
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col)
            m[row * 4 + col] = row == col ? diag : off;
    }
    m[0x10] = off;
    m[0x11] = off;
    m[0x12] = off;
    m[0x13] = diag;
}

} // namespace
// ---------------------------------------------------------------------------
// 004DA700 vfx_fill_matrix_records_004DA700   [reconstructed]
// Stack ABI (ret 0): [ebp+8] = matrix base, [ebp+0xC] = count,
// [ebp+0x10] = index array; EDI = entry-array base (incoming).
// For each index the 0x50-byte matrix record is filled and two pointers
// (record, record+0x40) are stored at entry[index*0x80] and +4.
// The first loop handles count rounded down to a multiple of four, four
// records per iteration; the tail loop handles the rest and swaps the
// (diagonal, off-diagonal) pair after every record, so its records alternate
// identity / anti-identity.
// The x87 pair is (st0, st1) = (0.0, 1.0) at entry: the first record is an
// identity.
// @lift 004DA700
// @this none
// @branches 4
// @indirect 0
void vfx_fill_matrix_records_004DA700(uint8_t *matrix_base, int32_t count,
                                      const uint32_t *indices,
                                      uint8_t *entry_array)
{
    float lo = 0.0f;   // st0
    float hi = 1.0f;   // st1

    int32_t done = 0;
    if (count >= 4) {
        int32_t blocks = ((count - 4) >> 2) + 1;
        done = blocks * 4;
        for (int32_t b = 0; b < blocks; ++b) {
            for (int32_t j = 0; j < 4; ++j) {
                uint32_t idx = indices[b * 4 + j];
                uint8_t *base = matrix_base + idx * 0x50;
                fill_matrix_0x50(base, hi, lo);
                *reinterpret_cast<uint32_t *>(entry_array + idx * 0x80) =
                    reinterpret_cast<uint32_t>(base);
                *reinterpret_cast<uint32_t *>(entry_array + idx * 0x80 + 4) =
                    reinterpret_cast<uint32_t>(base + 0x40);
            }
        }
    }
    for (int32_t k = done; k < count; ++k) {
        uint32_t idx = indices[k];
        uint8_t *base = matrix_base + idx * 0x50;
        fill_matrix_0x50(base, hi, lo);
        *reinterpret_cast<uint32_t *>(entry_array + idx * 0x80) =
            reinterpret_cast<uint32_t>(base);
        *reinterpret_cast<uint32_t *>(entry_array + idx * 0x80 + 4) =
            reinterpret_cast<uint32_t>(base + 0x40);
        float tmp = hi;
        hi = lo;
        lo = tmp;
    }
}
}
