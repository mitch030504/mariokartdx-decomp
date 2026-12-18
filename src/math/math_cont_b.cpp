// ---------------------------------------------------------------------------
// math_cont_b.cpp - continuation of the math group, part B
//
// The six helpers are one template with different source offsets:
//
//   if (!owner->enabled2C) return;
//   t = pos[0] * scale                      (or scaleVec[6] * pos[0])
//   m[16] = matrix
//   axis = { target->axis[0..2] * t }       (three floats on the stack)
//   normalise m rows 0, 1, 2 in place
//   pos[1..3] += axis
//   v = pos[1..3]
//   target[0..2] -= M^T? * v                (three dot products, rows of m)
//
// The x87 shuffle of the three dot products is kept in the lift; the source
// below writes the same products in the same row/component order.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_cont_b.h"
namespace mkdx {
// External helpers (VA in the comment).
Vec3f *Vec3NormalizeRec(Vec3f *v);      // 0x004BE280
// ===========================================================================
// 0x005D87F0 - axis triple at target +0x50, float scale.
// @lift 005D87F0
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper005D87F0(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale)
{
    if (owner->enabled2C == 0)
        return;
    float t = pos[0] * scale;
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis50X * t, out->axis50Y * t, out->axis50Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
// ===========================================================================
// 0x005D8FC0 - axis triple at target +0x50, scale from scaleVec[6].
// @lift 005D8FC0
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper005D8FC0(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec)
{
    if (owner->enabled2C == 0)
        return;
    float t = scaleVec[6] * pos[0];
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis50X * t, out->axis50Y * t, out->axis50Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
// ===========================================================================
// 0x004C5B90 - axis triple at target +0x74, float scale.
// @lift 004C5B90
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper004C5B90(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale)
{
    if (owner->enabled2C == 0)
        return;
    float t = pos[0] * scale;
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis74X * t, out->axis74Y * t, out->axis74Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
// ===========================================================================
// 0x004C6690 - axis triple at target +0x74, scale from scaleVec[6].
// @lift 004C6690
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper004C6690(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec)
{
    if (owner->enabled2C == 0)
        return;
    float t = scaleVec[6] * pos[0];
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis74X * t, out->axis74Y * t, out->axis74Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
// ===========================================================================
// 0x004D8280 - axis triple at target +0x88, float scale.
// @lift 004D8280
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper004D8280(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale)
{
    if (owner->enabled2C == 0)
        return;
    float t = pos[0] * scale;
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis88X * t, out->axis88Y * t, out->axis88Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
// ===========================================================================
// 0x004D9010 - axis triple at target +0x88, scale from scaleVec[6].
// @lift 004D9010
// @this ecx
// @class VfxBillboardSource
// @branches 1
// @indirect 0
// ===========================================================================
void VfxBillboardHelper004D9010(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec)
{
    if (owner->enabled2C == 0)
        return;
    float t = scaleVec[6] * pos[0];
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = matrix[i];
    float axis[3] = { out->axis88X * t, out->axis88Y * t, out->axis88Z * t };
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[0]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[4]));
    Vec3NormalizeRec(reinterpret_cast<Vec3f *>(&m[8]));
    pos[1] += axis[0];
    pos[2] += axis[1];
    pos[3] += axis[2];
    float vx = pos[1], vy = pos[2], vz = pos[3];
    out->outX -= m[0] * vx + m[4] * vy + m[8] * vz;
    out->outY -= m[1] * vx + m[5] * vy + m[9] * vz;
    out->outZ -= m[2] * vx + m[6] * vy + m[10] * vz;
}
}
