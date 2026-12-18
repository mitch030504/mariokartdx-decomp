// vfx6_strip.cpp - B14-fx continuation 6, group `vfx`.
// Curve-vertex strip builders reconstructed from lift/<VA>.c.
//
// Both functions walk a sheared window of a source vertex array: for each of
// `rows` rows they emit `strip_length` vertices, the source index of a row
// starting at row*rows (the row counter starts at 2 and is advanced by `rows`
// after each row, so the first row starts at index 0). Every emitted vertex is
// bounds-checked against the source capacity; a failed check ends the current
// row early. The 1.0 kept on the x87 stack is the w component of every vertex.
#include "mkdx/fx/vfx6.h"
namespace mkdx::fx {
namespace {

// One 4-float output vertex from three source floats and a w value.
inline void write_vertex(float *out, const uint8_t *src, float w)
{
    const float *v = reinterpret_cast<const float *>(src);
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = w;
}

// Scaled variant used by 005E6290.
inline void write_vertex_scaled(float *out, const uint8_t *src,
                                const float *scale, float w)
{
    const float *v = reinterpret_cast<const float *>(src);
    out[0] = v[0] * scale[0];
    out[1] = v[1] * scale[1];
    out[2] = v[2] * scale[2];
    out[3] = w;
}

} // namespace
// ---------------------------------------------------------------------------
// 005E6420 vfx_curve_vertex_build_b_005E6420   [reconstructed]
// Register ABI: ECX = source object, EAX = output vertex pointer (also the
// return value). Stack (ret 8): [ebp+8] = strip length, [ebp+0xC] = rows.
// Source object: +0x00 capacity, +0x10 vertex array base, +0x14 stride.
// For each row, the source index runs continuously from row*rows; the four
// unrolled writes per iteration are the same body at four consecutive indices.
// @lift 005E6420
// @this ecx
// @class VfxCurveVertexSource
// @branches 11
// @indirect 0
float *vfx_curve_vertex_build_b_005E6420(VfxCurveVertexSource *self, float *out,
                                         int32_t strip_length, int32_t rows)
{
    if (rows <= 0)
        return out;

    const float w = 1.0f;
    int32_t row_start = 2;         // [ebp-4]: 2 + row*rows
    int32_t row = rows;            // [ebp-0xC]
    do {
        int32_t i = 0;             // esi
        bool aborted = false;
        if (strip_length >= 4) {
            int32_t col = row_start - 2;   // [ebp-8]
            do {
                if (self->capacity <= col) {
                    aborted = true;
                    break;
                }
                write_vertex(out, self->source + self->stride * col, w);
                out += 4;

                int32_t idx = row_start + i - 1;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex(out, self->source + self->stride * idx, w);
                out += 4;

                idx = row_start + i;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex(out, self->source + self->stride * idx, w);
                out += 4;

                idx = row_start + i + 1;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex(out, self->source + self->stride * idx, w);
                out += 4;

                col += 4;
                i += 4;
            } while (i < strip_length - 3);
        }
        if (!aborted) {
            while (i < strip_length) {
                int32_t idx = row_start + i - 2;
                if (self->capacity <= idx)
                    break;
                write_vertex(out, self->source + self->stride * idx, w);
                out += 4;
                ++i;
            }
        }
        row_start += rows;
    } while (--row != 0);
    return out;
}
// ---------------------------------------------------------------------------
// 005E6290 vfx_curve_vertex_build_005E6290   [reconstructed]
// Register ABI: EDX = source object, ECX = scale vector (4 floats), EAX =
// output vertex pointer. Stack (ret 0xC): [ebp+8] = output pointer (the
// original argument slot is reused as the row counter after EAX takes the
// pointer), [ebp+0xC] = strip length, [ebp+0x10] = rows.
// Source object: +0x00 capacity, +0x08 vertex array base, +0x0C stride.
// Same sheared strip as 005E6420; each vertex is scaled component-wise.
// @lift 005E6290
// @this edx
// @class VfxCurveVertexSourceAlt
// @branches 11
// @indirect 0
float *vfx_curve_vertex_build_005E6290(VfxCurveVertexSourceAlt *self,
                                       const float *scale, float *out,
                                       int32_t strip_length, int32_t rows)
{
    if (rows <= 0)
        return out;

    const float w = 1.0f;
    int32_t row_start = 2;         // [ebp-4]: 2 + row*rows
    int32_t row = rows;            // [ebp-0xC]
    do {
        int32_t i = 0;             // edi
        bool aborted = false;
        if (strip_length >= 4) {
            int32_t col = row_start - 2;   // [ebp-8]
            do {
                if (self->capacity <= col) {
                    aborted = true;
                    break;
                }
                write_vertex_scaled(out, self->source + self->stride * col,
                                    scale, w);
                out += 4;

                int32_t idx = row_start + i - 1;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex_scaled(out, self->source + self->stride * idx,
                                    scale, w);
                out += 4;

                idx = row_start + i;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex_scaled(out, self->source + self->stride * idx,
                                    scale, w);
                out += 4;

                idx = row_start + i + 1;
                if (self->capacity <= idx) {
                    aborted = true;
                    break;
                }
                write_vertex_scaled(out, self->source + self->stride * idx,
                                    scale, w);
                out += 4;

                col += 4;
                i += 4;
            } while (i < strip_length - 3);
        }
        if (!aborted) {
            while (i < strip_length) {
                int32_t idx = row_start + i - 2;
                if (self->capacity <= idx)
                    break;
                write_vertex_scaled(out, self->source + self->stride * idx,
                                    scale, w);
                out += 4;
                ++i;
            }
        }
        row_start += rows;
    } while (--row != 0);
    return out;
}
}
