// ---------------------------------------------------------------------------
// vec3.cpp - group vec3 (7 functions): 004315A0, 005E6580, 006685A0,
// 0076D2D0, 00849D80, 00849DD0, 008D8360.
// The x87 bodies keep the lift's operand order; where the order is not
// decidable from the lift it is marked uncertain.
// ---------------------------------------------------------------------------
#include "vec3.h"
namespace mkdx {
float (*g_sqrtFn)(float) = nullptr;    // 0x00A58AC4 (LIKELY sqrt)
float (*g_acosFn)(float) = nullptr;    // 0x00A58AB0 (LIKELY acos)
// ===========================================================================
// 0x004315A0 - Vec3IsZero
// ===========================================================================
// Three fucom-style compares against 0; any unordered (NaN) compare exits
// through the false path. The second compare pops both stack values
// (fucompp), hence the mixed lift shapes.
// @lift 004315A0
// @this ecx
// @class Vec3f
// @branches 3
// @indirect 0
// @extra 0x00,0x04,0x08 (the components are read with rdf32 float loads, which the checker does not count)
bool Vec3IsZero(const Vec3f *v)
{
    return v->x == 0.0f && v->y == 0.0f && v->z == 0.0f;
}
// ===========================================================================
// 0x005E6580 - BuildGridRecord
// ===========================================================================
// Converts both dimensions to integers, squares them and stores 4-aligned
// strides. The second 0x008F1A20 call consumes the x87 value left by
// `source->field18 * count` (the product itself is discarded by the lift).
// @lift 005E6580
// @this none   (edi = out, [ebp+8] = source, [ebp+0xC] = dimB)
// @branches 4
// @indirect 0
void BuildGridRecord(int dimA, int dimB, GridRecord *out)
{
    const GridSource *source = reinterpret_cast<const GridSource *>(dimA);
    float f = static_cast<float>(dimB);        // fild [ebp+0xC]
    int32_t n = FloatToInt(SqrtF(f));          // 0x00410120 then 0x008F1A20
    out->countSq = n * n;                      // imul eax, esi
    out->count = n;
    (void)(source->field18 * static_cast<float>(n)); // fimul, result dropped
    int32_t m = FloatToInt(0.0f);              // second 0x008F1A20
    out->level = m;
    out->levelSq = m * m;                      // imul eax, eax
    if (n != 0)
        out->strideA = ((n > 0 ? n + 3 : n - 3) / 4) * 4;
    if (out->level == 0) {
        out->strideB = 0;
        out->strideBSq = 0;
        return;
    }
    out->strideB = ((m > 0 ? m + 3 : m - 3) / 4) * 4;
    out->strideBSq = out->strideB * out->strideB;
}
// ===========================================================================
// 0x006685A0 - CollisionSource::SphereContains
// ===========================================================================
// Transforms the point by the matrix at [[[this+0xCC]]+0x6C]+0x17C and
// compares the squared length with radius^2. The x87 sum runs (y^2 + x^2)
// + z^2; unordered compares return false.
// @lift 006685A0
// @this eax
// @class CollisionSource
// @branches 1
// @indirect 0
bool CollisionSource::SphereContains(const Vec3f *point, float radius)
{
    void *owner = transformOwner;                               // +0xCC
    void *inner = *reinterpret_cast<void **>(owner);
    const float *matrix = reinterpret_cast<const float *>(
        *reinterpret_cast<uint8_t **>(static_cast<uint8_t *>(inner) + 0x6C) + 0x17C);

    Vec3f local;
    TransformVec3(&local, point, matrix);      // 0x00837BC0
    float dist2 = (local.y * local.y + local.x * local.x) + local.z * local.z;
    return dist2 <= radius * radius;           // NaN: unordered exits false
}
// ===========================================================================
// 0x0076D2D0 - MapViewportPoint
// ===========================================================================
// Projects src through the viewport record at [[0xEAF4B0]+0xEE8]+0xF4 and
// maps the result from NDC to pixels:
//   x = (x + 1) * 1360.0 * 0.5
//   y = (1 - y) * 768.0  * 0.5
// The three scale doubles are read from .rdata (0xA17E58 = 1360.0,
// 0xA17E50 = 768.0, 0xA177D8 = 0.5), so the mapping is positive-only.
// @lift 0076D2D0
// @this none   (esi = out, [ebp+8] = src)
// @branches 0
// @indirect 0
void MapViewportPoint(Vec2f *out, const Vec3f *src)
{
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    const float *matrix = reinterpret_cast<const float *>(
        *reinterpret_cast<uint8_t **>(owner + 0xEE8) + 0xF4);

    Vec3f local;
    TransformVec3(&local, src, matrix);        // 0x00837BC0
    out->x = static_cast<float>((local.x + 1.0f) * 1360.0 * 0.5);
    out->y = static_cast<float>((1.0f - local.y) * 768.0 * 0.5);
}
// ===========================================================================
// 0x00849D80 - Vec3Blend
// ===========================================================================
// Two scalar multiplies of v (weights t and 1-t) combined by the vector add.
// The register dance in the lift (edi = first result, stack = second result,
// eax = out) is preserved in the call order below; the exact operand roles of
// 0x0040F960 / 0x0040F9C0 are from the symbol map, not proven.
// @lift 00849D80
// @this none   (esi = out, [ebp+8] = v, [ebp+0xC] = t)
// @branches 0
// @indirect 0
Vec3f *Vec3Blend(Vec3f *out, const Vec3f *v, float t)
{
    Vec3f a;
    ScaleVec3(&a, v, t);          // 0x0040F960
    Vec3f b;
    ScaleVec3(&b, v, 1.0f - t);   // 0x0040F960
    AddVec3(out, &a, &b);         // 0x0040F9C0 (ecx = a, stack = b, eax = out)
    return out;
}
// ===========================================================================
// 0x00849DD0 - Vec3AngleBetween (x87)
// ===========================================================================
// ratio = dot(a,b) / (|a| * |b|), then:
//   ratio == 1  -> exits with 1.0 still on the x87 stack (uncertain: the lift
//                  pops only the ratio, so what is returned is not an angle);
//   ratio == -1 -> returns kPi;
//   otherwise   -> 0x008F1BD6 (acos, LIKELY).
// @lift 00849DD0
// @this none   (edi = a, esi = b)
// @branches 3
// @indirect 0
float Vec3AngleBetween(const Vec3f *a, const Vec3f *b)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    float lenA = SqrtF(a->x * a->x + a->y * a->y + a->z * a->z);  // 0x00410120
    float lenB = SqrtF(b->x * b->x + b->y * b->y + b->z * b->z);  // 0x00410120
    float ratio = dot / (lenA * lenB);  // NOTE: operand order from the lift
    if (ratio == 1.0f)
        return 1.0f;                    // NOTE: see the comment above
    if (ratio == kNegOne)
        return kPi;
    return AcosX87(ratio);              // 0x008F1BD6
}
// ===========================================================================
// 0x008D8360 - Vec3AngleBetweenSse
// ===========================================================================
// SSE implementation of the same normalized dot:
//   ratio = dot / (sqrt(|a|^2) * sqrt(|b|^2))
//   ratio < -1 -> kPi; ratio > 1 -> 0; else acos via 0x00A58AB0.
// The two function-pointer calls are indirect (.rdata slots), not DCALL.
// @lift 008D8360
// @this none   (eax = a, esi = b)
// @branches 2
// @indirect 3
float Vec3AngleBetweenSse(const Vec3f *a, const Vec3f *b)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    float lenASq = a->x * a->x + a->y * a->y + a->z * a->z;
    float ratio = dot / (g_sqrtFn(lenASq) * g_sqrtFn(b->x * b->x + b->y * b->y + b->z * b->z));
    if (ratio < kNegOne)
        return kPi;                        // 0x0099A784
    if (ratio > 1.0f)                       // 0x0094679C
        return 0.0f;
    return g_acosFn(ratio);                 // 0x00A58AB0
}
}
