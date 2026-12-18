// vfx3_005B_005C_sort.cpp - B14-fx continuation 3, group `vfx`.
// Depth-key + sort kernels, reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Three instances of one template (005BB300/005C5610/005CC290): for every
// index in the caller's index array, transform a 4x4 basis by the record's
// source matrix, add the record's tail vector, project it on the camera axes,
// store the depth in the record and finally introsort the index array.
// They differ only in the record stride, the tail/key offsets (always
// stride-0x18 and stride-4) and the introsort callee.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
namespace {

// One transformed component: column k of the source matrix dotted with the
// record basis (matrix_88..94), the order the original multiplies in.
inline float basis_dot(const VfxSortSource *src, const float *basis, int k)
{
    return src->m[k] * basis[0] + src->m[4 + k] * basis[1] +
           src->m[8 + k] * basis[2] + src->m[12 + k] * basis[3];
}

} // namespace
// ---------------------------------------------------------------------------
// 005BB300 sort_records_468_005BB300   [reconstructed]
// Register ABI: EDX = camera, EDI = index array; [ebp+8] = record base,
// [ebp+0xC] = count (signed). Stride 0x1D4, tail +0x1BC..0x1C4, key +0x1D0;
// the camera dwords +0x38..+0x44 are saved to the stack first.
// The x87 sequence keeps a running value on the FPU stack (initialised from
// camera+0x40): after `fsub st(1)` it becomes running - depth. Only the depth
// is stored as the key, so the running value is bookkeeping whose purpose is
// not established; the key itself is the projected depth.
// @lift 005BB300
// @this eax
// @class VfxSortRecord_468
// @branches 2
// @indirect 0
void sort_records_468_005BB300(VfxSortRecord_468 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera)
{
    if (count <= 0)
        goto sort;

    for (int32_t i = 0; i < count; ++i) {
        VfxSortRecord_468 *rec =
            reinterpret_cast<VfxSortRecord_468 *>(
                indices[i] * 0x1D4 + reinterpret_cast<uintptr_t>(records));
        VfxSortSource *src = rec->source_00;              // +0x00
        float basis[4] = {rec->matrix_88, rec->matrix_8C,  // +0x88..+0x94
                          rec->matrix_90, rec->matrix_94};
        float c0 = basis_dot(src, basis, 0);
        float c1 = basis_dot(src, basis, 1);
        float c2 = basis_dot(src, basis, 2);
        float c3 = basis_dot(src, basis, 3);
        c0 += rec->tail_1BC;                             // +0x1BC
        c1 += rec->tail_1C0;                             // +0x1C0
        c2 += rec->tail_1C4;                             // +0x1C4
        float depth = c0 * camera->proj_50 +            // +0x50
                      c1 * camera->proj_60 +            // +0x60
                      c2 * camera->proj_70 +            // +0x70
                      c3 * camera->proj_80;             // +0x80
        rec->key_1D0 = depth;                           // +0x1D0
    }

sort:
    uint32_t *begin = const_cast<uint32_t *>(indices);
    uint32_t *end = begin + count;
    guest::introsort_468_005DBBF0(begin, end, static_cast<uint32_t>(end - begin),
                                 records);
}
// ---------------------------------------------------------------------------
// 005C5610 sort_records_340_005C5610   [reconstructed]
// Same template as 005BB300 with stride 0x154, tail +0x13C..0x144, key
// +0x150 and introsort 005DC810.
// @lift 005C5610
// @this eax
// @class VfxSortRecord_340
// @branches 2
// @indirect 0
void sort_records_340_005C5610(VfxSortRecord_340 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera)
{
    if (count <= 0)
        goto sort;

    for (int32_t i = 0; i < count; ++i) {
        VfxSortRecord_340 *rec =
            reinterpret_cast<VfxSortRecord_340 *>(
                indices[i] * 0x154 + reinterpret_cast<uintptr_t>(records));
        VfxSortSource *src = rec->source_00;              // +0x00
        float basis[4] = {rec->matrix_88, rec->matrix_8C,  // +0x88..+0x94
                          rec->matrix_90, rec->matrix_94};
        float c0 = basis_dot(src, basis, 0);
        float c1 = basis_dot(src, basis, 1);
        float c2 = basis_dot(src, basis, 2);
        float c3 = basis_dot(src, basis, 3);
        c0 += rec->tail_13C;                             // +0x13C
        c1 += rec->tail_140;                             // +0x140
        c2 += rec->tail_144;                             // +0x144
        float depth = c0 * camera->proj_50 +            // +0x50
                      c1 * camera->proj_60 +            // +0x60
                      c2 * camera->proj_70 +            // +0x70
                      c3 * camera->proj_80;             // +0x80
        rec->key_150 = depth;                           // +0x150
    }

sort:
    uint32_t *begin = const_cast<uint32_t *>(indices);
    uint32_t *end = begin + count;
    guest::introsort_340_005DC810(begin, end, static_cast<uint32_t>(end - begin),
                                 records);
}
// ---------------------------------------------------------------------------
// 005CC290 sort_records_308_005CC290   [reconstructed]
// Same template as 005BB300 with stride 0x134, tail +0x11C..0x124, key
// +0x130 and introsort 005DDF90.
// @lift 005CC290
// @this eax
// @class VfxSortRecord_308
// @branches 2
// @indirect 0
void sort_records_308_005CC290(VfxSortRecord_308 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera)
{
    if (count <= 0)
        goto sort;

    for (int32_t i = 0; i < count; ++i) {
        VfxSortRecord_308 *rec =
            reinterpret_cast<VfxSortRecord_308 *>(
                indices[i] * 0x134 + reinterpret_cast<uintptr_t>(records));
        VfxSortSource *src = rec->source_00;              // +0x00
        float basis[4] = {rec->matrix_88, rec->matrix_8C,  // +0x88..+0x94
                          rec->matrix_90, rec->matrix_94};
        float c0 = basis_dot(src, basis, 0);
        float c1 = basis_dot(src, basis, 1);
        float c2 = basis_dot(src, basis, 2);
        float c3 = basis_dot(src, basis, 3);
        c0 += rec->tail_11C;                             // +0x11C
        c1 += rec->tail_120;                             // +0x120
        c2 += rec->tail_124;                             // +0x124
        float depth = c0 * camera->proj_50 +            // +0x50
                      c1 * camera->proj_60 +            // +0x60
                      c2 * camera->proj_70 +            // +0x70
                      c3 * camera->proj_80;             // +0x80
        rec->key_130 = depth;                           // +0x130
    }

sort:
    uint32_t *begin = const_cast<uint32_t *>(indices);
    uint32_t *end = begin + count;
    guest::introsort_308_005DDF90(begin, end, static_cast<uint32_t>(end - begin),
                                 records);
}
}
