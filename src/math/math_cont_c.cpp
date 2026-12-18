// ---------------------------------------------------------------------------
// math_cont_c.cpp - continuation of the math group, part C
//
// Three x87 kernels. Every arithmetic step is kept in lift order; where the
// stack choreography has no decidable source form the value is carried in a
// named local and the block is marked uncertain. No semantics are asserted
// beyond what the stores prove.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_cont_c.h"
namespace mkdx {
// External helpers (VA in the comment).
float Fn8F1BE8(float v);              // 0x008F1BE8  x87 helper
float Fn8F1BDC(float v);              // 0x008F1BDC  x87 helper
float SqrtImpl(float v);              // 0x008F1C06
float SqrtF(float v);                 // 0x00410120
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x00410140
// PE .rdata constants (values not dumped).
extern const double kAngleSquaredD;   // 0x00A17890
extern const double kUnitD;           // 0x00A178F0
extern const double kAngleScaleD;     // 0x00A177D8
extern const double kAsinScaleD;      // 0x00A17C68
extern const float kKernelBiasF;      // 0x00A17850
extern const float kKernelEdgeF;      // 0x00A17978
extern const float kKernelStepF;      // 0x00A1797C
extern const float kPredicateKF;      // 0x00996E80
// ===========================================================================
// 0x00424360 - lattice weight kernel
//
// Builds weights over the 5x5 lattice |row| + |col| <= 2, each weight an
// x87 asin-family value scaled by 1/sqrt(angle^2 * 0x00A17890), then
// normalises the vector by its sum and multiplies by the third argument.
// The exact meaning of the two carried x87 values (w0/w1) is not
// established; the loop bounds and the lattice condition are.
// @lift 00424360
// @this none   ([ebp+8] = out floats, [ebp+0xC] = angle, [ebp+0x10] = scale)
// @branches 7
// @indirect 0
// ===========================================================================
void FpuWeightKernel00424360(float *out, float angle, float scale)
{
    int count = 0;                     // ebx
    float total = 0.0f;                // [esp+0x14]
    float w0 = 0.0f;                   // x87 st0 carried between blocks
    float w1 = angle;                  // x87 st1 carried between blocks

    for (int row = -2; row <= 2; ++row) {
        int absRow = row < 0 ? -row : row;          // edi
        for (int col = -2; col <= 2; ++col) {
            if ((col < 0 ? -col : col) + absRow > 2) // cmp eax, 2 / jg
                continue;

            float a = static_cast<float>(row) * w0; // fild row; fmul st(1)
            float b = w1 * static_cast<float>(col); // fimul [esp+0x18]
            float radius2 = a * a + b * b;          // fmul/faddp chain
            float denom = w1 * (w1 + w1);           // fadd st(0),st(0); fmulp
            float value = -(radius2 / denom);       // fdivrp st(1); fchs
            value = Fn8F1BE8(value);                // 0x008F1BE8
            float invScale = 1.0f / SqrtImpl(
                angle * angle * static_cast<float>(kAngleSquaredD)); // 0x008F1C06
            value *= invScale;
            out[count++] = value;                  // [eax + ebx*4 - 4]
            total += value;                        // [esp+0x14] += value
        }
    }

    // Normalise by the accumulated sum and scale (unrolled by 4 in the lift).
    for (int i = 0; i < count; ++i)
        out[i] = out[i] / total * scale;
}
// ===========================================================================
// 0x00431280 - grid ray march
//
// Walks a 2-level grid: [grid+0x00] is a record whose +0x04 points to a table
// header (element count at +0x04), [grid+0x04] is the row table (5 floats per
// element) and the header at +0x00 is the cell table (10 floats per cell).
// Starting from `index`, it takes the plane distance of the point against one
// cell and either steps forward or walks back one cell while the distance is
// unchanged; the result is the distance normalised by grid->+0x08 clamped to
// 1.0. The final clamp's NaN path is not decidable.
// @lift 00431280
// @this none   (eax = index, [ebp+8] = grid, [ebp+0xC] = point)
// @branches 13
// @indirect 0
// ===========================================================================
float GridRayMarch00431280(GridObject *grid, const Vec3f *v, int32_t index)
{
    uint8_t *p = reinterpret_cast<uint8_t *>(grid);
    int32_t count = *reinterpret_cast<int32_t *>(p);          // ecx
    int32_t stride = 0;
    if (count != 0) {
        uint8_t *hdr = *reinterpret_cast<uint8_t **>(count + 4);
        stride = *reinterpret_cast<int32_t *>(hdr + 4);
    }
    uint8_t *rows = *reinterpret_cast<uint8_t **>(p + 4);     // ebx

    int32_t sel = index % stride;                              // idiv esi
    float *row = reinterpret_cast<float *>(rows + sel * 20);   // [ebp-0xC]
    float *cell = nullptr;
    if (count != 0) {
        uint8_t *data = *reinterpret_cast<uint8_t **>(count + 4);
        data = *reinterpret_cast<uint8_t **>(data);
        cell = reinterpret_cast<float *>(data + index * 40);
    }

    float dx = v->x - cell[0];
    float dy = v->y - cell[2];
    float dz = v->z - cell[1];
    float distance = row[1] * dy + row[0] * dx + row[2] * dz;  // [ebp-4]

    for (;;) {
        if (distance == 0.0f) {                                // test ah,1
            int32_t next = 0;
            if (count != 0) {
                next = (index + 1) % stride;                   // idiv esi
                uint8_t *hdr = *reinterpret_cast<uint8_t **>(count + 4);
                uint8_t *data = *reinterpret_cast<uint8_t **>(hdr);
                cell = reinterpret_cast<float *>(data + next * 40);
            }
            // st0 = cell[8], st1 = distance; fcomp keeps only the ordered case
            float plane = cell[8];                            // [ecx+0x20]
            distance = plane + row[3];                        // [edx+0xC]
            break;
        }
        int32_t back = 0;
        if (count != 0) {
            int32_t data = *reinterpret_cast<int32_t *>(count + 4);
            int32_t s = *reinterpret_cast<int32_t *>(data + 4);
            back = (s + index - 1) % s;                        // idiv esi
            back = back % s;                                  // idiv edi (same value)
        }
        float *nextRow = reinterpret_cast<float *>(rows + back * 20);
        uint8_t *hdr = *reinterpret_cast<uint8_t **>(count + 4);
        uint8_t *data = *reinterpret_cast<uint8_t **>(hdr);
        float *nextCell = reinterpret_cast<float *>(data + back * 40);
        float d2 = nextRow[1] * (v->y - nextCell[2])
                 + nextRow[0] * (v->x - nextCell[0])
                 + nextRow[2] * (v->z - nextCell[1]);
        if (d2 != distance) {                                 // fcom st(1)
            distance = nextRow[3];                            // [edx+0xC]
            break;
        }
        // equal: retry the first cell against the same row
        cell = reinterpret_cast<float *>(data + index * 40);
        row = nextRow;
    }

    float t = distance / grid->stride08;                       // +0x08
    if (!(t < 1.0f))                                          // fcom st(1)
        t = 1.0f;
    return t;
}
// ===========================================================================
// 0x004BA3C0 - geometric predicate
//
// Subtracts two points (0x00410140), takes the squared length, and returns a
// bool built from three ordered compares: against the squared limit, against
// the second limit, and against the unit constant 0x00A178F0. The angle
// correction in the middle uses 0x008F1BDC and the constants 0x00A17C68 /
// 0x00996E80 / 0x00A17978 / 0x00A1797C. The return value is the parity of the
// final compare, so the predicate is a tolerance test.
// @lift 004BA3C0
// @this none   (ecx = a, eax = b, [ebp+8] = limit, [ebp+0xC] = limit2)
// @branches 12
// @indirect 0
// ===========================================================================
bool GeometryPredicate004BA3C0(const Vec3f *a, float limit, float limit2,
                               const Vec3f *b)
{
    float diff[4];
    SubVec3(reinterpret_cast<Vec3f *>(diff), a, b);            // 0x00410140
    float len2 = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];

    // fucompp(1.0, limit): the ordered case takes the sqrt of the length
    float root = len2;
    if (limit == limit)                                       // jp only on NaN
        root = SqrtF(len2);                                   // 0x00410120
    if (root != root || limit != limit)                        // fcompp + jp
        return false;

    if (limit2 != limit2) {                                    // jnp -> true
        if (root == static_cast<float>(kUnitD))                // fcomp [0xA178F0]
            return true;
        float angleA = Fn8F1BDC(diff[0]);                      // 0x008F1BDC
        float scaledA = angleA * static_cast<float>(kAsinScaleD);
        float angleB = Fn8F1BDC(diff[2]);                      // 0x008F1BDC
        float scaledB = angleB * static_cast<float>(kAsinScaleD);
        float delta = scaledA - scaledB;
        float turn = delta;
        while (turn == kKernelBiasF) {                         // fcom st(1) loop
            turn = turn + kKernelBiasF;
        }
        float span = limit2 * static_cast<float>(kAngleScaleD);
        if (turn == kKernelEdgeF)
            turn = static_cast<float>(kUnitD);
        float edge = turn - kKernelStepF;                      // fsub
        float step = kKernelStepF;
        float result;
        if (edge != 0.0f) {                                    // fcom st(1)
            result = span / edge;
        } else {
            result = span / step;
        }
        if (result == 1.0f)
            return true;
        return !(result != result);
    }
    return true;
}
}
