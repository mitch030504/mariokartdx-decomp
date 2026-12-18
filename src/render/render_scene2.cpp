// B12-render continuation 3: 3x3 matrix concatenation and axis-angle rotation.
#include "mkdx/render/SceneState.h"
#include "mkdx/render/VfxCurve.h"
namespace render {
// Out-of-batch edges (tools/externals.tsv).
float Sin(float x);                                      // 0x00415590
float Cos(float x);                                      // 0x00415570
// @lift 008992E0
// @this ecx
// @class render::Matrix3x3Padded
// @extra 0x0   (m00 is read without a displacement)
// @branches 0
// @indirect 0
// @cc custom 0 (this ECX = right operand M, in/out matrix in EAX; ret)
//
// inout = inout * M for two 3x3 matrices with 0x10 row stride. Every entry of
// inout is read before the first store (the stores at 0x008993C4 reuse the
// same object), so the operation is safe in place. The multiplication order
// is (row of inout) . (column of M); x87 grouping is kept left to right.
void MultiplyMatrix3x3(const Matrix3x3Padded* self, Matrix3x3Padded* inout)
{
    Matrix3x3Padded n = *inout;
    inout->m00 = (self->m00 * n.m00 + self->m10 * n.m01) + self->m20 * n.m02; // 0x008992E6-FA
    inout->m01 = (self->m01 * n.m00 + self->m11 * n.m01) + self->m21 * n.m02; // 0x008992FD-12
    inout->m02 = (self->m12 * n.m01 + self->m02 * n.m00) + self->m22 * n.m02; // 0x00899315-2A
    inout->m10 = (self->m00 * n.m10 + self->m10 * n.m11) + self->m20 * n.m12; // 0x0089932D-42
    inout->m11 = (self->m01 * n.m10 + self->m11 * n.m11) + self->m21 * n.m12; // 0x00899345-5B
    inout->m12 = (self->m12 * n.m11 + self->m02 * n.m10) + self->m22 * n.m12; // 0x0089935E-74
    inout->m20 = (n.m21 * self->m10 + n.m20 * self->m00) + self->m20 * n.m22; // 0x00899377-8C
    inout->m21 = (n.m21 * self->m11 + n.m20 * self->m01) + self->m21 * n.m22; // 0x0089938F-A5
    inout->m22 = (self->m12 * n.m21 + n.m20 * self->m02) + self->m22 * n.m22; // 0x008993A8-BE
}
// @lift 008995E0
// @this esi
// @class render::Vec3
// @extra 0x0   (x is read without a displacement)
// @branches 0
// @indirect 0
// @cc custom 1 (axis in ESI, out in EDI, angle at [ebp+8], ret 4)
//
// Builds the 4x3 rotation matrix for an axis-angle rotation (Rodrigues):
// R = cos*I + (1-cos) v v^T + sin [v]x. The sign pattern of the off-diagonal
// terms is the transpose of the textbook matrix (the stored matrix is R^T,
// LIKELY because the callers use it as a world-to-local rotation). sin and cos
// are rounded to float at their stores, (1-cos) and every v*term product are
// rounded too; the final entries are combined on the x87 stack.
Matrix4x3* BuildAxisAngleRotation(Matrix4x3* out, const Vec3* axis, float angle)
{
    float s = Sin(angle);                                  // 0x008995ED, [ebp-4]
    float co = Cos(angle);                                 // 0x008995FB, [ebp+8]
    float t = 1.0f - co;                                   // 0x0089960D, [ebp+8]
    float ax = axis->x * t;                                // 0x00899619, [ebp-8]
    float ay = axis->y * t;                                // 0x00899623, [ebp-0xC]
    float az = t * axis->z;                                // 0x00899628, [ebp-0x10]
    float bx = axis->x * s;                                // 0x00899635, [ebp-0x14]
    float by = axis->y * s;                                // 0x0089963F, [ebp+8]
    float bz = axis->z * s;                                // 0x00899644, [ebp-4]
    out->m00 = axis->x * ax + co;                          // 0x00899659
    out->m01 = axis->x * ay + bz;                          // 0x0089966D
    out->m02 = axis->x * az - by;                          // 0x00899680
    out->m03 = 0.0f;                                      // 0x00899685
    out->m10 = axis->y * ax - bz;                          // 0x00899691
    out->m11 = axis->y * ay + co;                          // 0x0089969B
    out->m12 = axis->y * az + bx;                          // 0x008996AC
    out->m13 = 0.0f;                                      // 0x008996B1
    out->m20 = axis->z * ax + by;                          // 0x008996C2
    out->m21 = axis->z * ay - bx;                          // 0x008996D0
    out->m22 = axis->z * az + co;                          // 0x008996DA
    out->m23 = 0.0f;                                      // 0x008996DD
    return out;                                           // 0x008996B4
}
}
