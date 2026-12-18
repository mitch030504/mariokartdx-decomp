// ---------------------------------------------------------------------------
// math_rest2_f.cpp - B01-math continuation (cont-rest2), part F
//
// 0x008328F0 - camera state update. Exact for the control flow and the field
// effects; the angle cleanup is written as the lift's ordered x87 steps, and
// the NaN-report calls are kept because the guest calls two global function
// pointers when an angle is NaN.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_f.h"
namespace mkdx {
namespace {

// PE .rdata constants read by the function (values not dumped).
const double kNearDouble = 0;        // 0x00A178D0
const float kNegOneF = 0;            // 0x00992668
const double kAngleScaleD = 0;      // 0x00A17868
const double kPitchScaleD = 0;      // 0x00A17C68

// The two globals hold function pointers used only on the NaN path. Their
// signatures are inferred from the pushed arguments, not established.
void ReportNaN(uint32_t line, const char *expr, const char *fmt, void *where)
{
    typedef void (*ReportFn)(uint32_t, const char *, const char *, void *);
    ReportFn report = *reinterpret_cast<ReportFn *>(0x009434CC);
    report(line, expr, fmt, where);
    ReportFn report2 = *reinterpret_cast<ReportFn *>(0x00943658);
    report2(0x41000, reinterpret_cast<const char *>(0x00A10334), fmt, nullptr);
}

} // namespace
// ===========================================================================
// 0x008328F0 - camera state update
//
// this: EDI on entry. No stack arguments, no return value.
// @lift 008328F0
// @this edi
// @class CameraState
// @branches 9
// @indirect 4
// @extra 0x9F0 0x9FC
// ===========================================================================
void CameraUpdate008328F0(CameraState *self)
{
    // 0x00832916..0x0083295A: delta = position - target; its length.
    Vec4f delta;
    delta.w = 1.0f;
    SubVec3(reinterpret_cast<Vec3f *>(&delta), &self->position9F0,
            &self->target9FC);                        // 0x00410140
    float len = SqrtF(delta.x * delta.x + delta.y * delta.y
                      + delta.z * delta.z);         // 0x00410120

    // 0x0083295F: compare against the double constant; equal (ordered) path.
    if (len == static_cast<float>(kNearDouble)) {
        Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&delta)); // 0x0040FA40
        delta.x *= static_cast<float>(kNearDouble);
        delta.y *= static_cast<float>(kNearDouble);
        delta.z *= static_cast<float>(kNearDouble);
        Vec3f sum;
        AddVec3(&sum, reinterpret_cast<Vec3f *>(&delta),
                reinterpret_cast<Vec3f *>(&delta)); // 0x0040F9C0
        self->target9FC = sum;                       // three stores to [ebx]
    }

    // 0x008329C0..0x008329F1: second vector { delta.x, 0.0f, delta.z } and
    // its normalisation; the resulting length goes to +0xF10.
    Vec4f axis;
    axis.x = delta.x;
    axis.y = 0.0f;                                    // the lift stores y, then fldz
    axis.z = delta.z;
    axis.w = delta.w;
    Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&axis)); // 0x0040FA40
    self->lengthF10 = axis.x;                          // fstp [edi+0xf10] (the st0 result)

    // 0x008329ED..0x00832A0A: normalise the third vector and fold it:
    // value = v.x * 0 + 0 * v.y + v.z   (the lift's x87 order).
    Vec4f third;
    Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&third)); // 0x0040FA40
    float value = third.x * 0.0f + 0.0f * third.y + third.z;

    // 0x00832A14..0x00832A42: clamp to [-1, 1] and take acos.
    float clamped = value;
    if (!(clamped == 1.0f) && !(clamped == kNegOneF))
        clamped = 1.0f;                               // NOTE: the lift keeps the unordered path
    self->angleF08 = AcosX87(clamped);                 // 0x008F1BD6

    // 0x00832A63..: NaN check on the new angle.
    if (self->angleF08 != self->angleF08)
        ReportNaN(0x2DB, reinterpret_cast<const char *>(0x00A101B4),
                  reinterpret_cast<const char *>(0x00A102E0), &self->angleF08);

    // 0x00832AA8..0x00832AD2: cross product of two rows; if its y
    // component is exactly zero the angle is scaled.
    Vec3f cross;
    Vec3CrossOut(&cross, reinterpret_cast<const Vec3f *>(&axis),
                 reinterpret_cast<const Vec3f *>(&third)); // 0x004122B0
    if (cross.y == 0.0f)
        self->angleF08 *= static_cast<float>(kAngleScaleD);

    // 0x00832AD8..0x00832B26: second fold, clamp, acos -> +0xF04.
    float value2 = axis.x * third.x + axis.y * third.y + axis.z * third.z;
    float clamped2 = value2;
    if (clamped2 == 1.0f)
        clamped2 = clamped2;
    if (!(clamped2 == 1.0f) && !(clamped2 == kNegOneF))
        clamped2 = 1.0f;
    self->angleF04 = AcosX87(clamped2);                 // 0x008F1BD6

    // 0x00832B3B..: NaN check on the second angle.
    if (self->angleF04 != self->angleF04)
        ReportNaN(0x2DE, reinterpret_cast<const char *>(0x00A101B4),
                  reinterpret_cast<const char *>(0x00A102E0), &self->angleF04);

    // 0x00832B80..0x00832B99: scale if the last vector's component is zero.
    if (third.x == 0.0f)
        self->angleF04 *= static_cast<float>(kAngleScaleD);

    // 0x00832B9F..0x00832BC2: remaining stores and the cookie check.
    self->valueF0C = third.z;                          // fstp [edi+0xf0c]
    self->scaledF1C = self->fieldA14 * static_cast<float>(kPitchScaleD);
    SecurityCheckCookie(g_gsCookie);                   // 0x008C68A1
}
}
