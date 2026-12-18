// vfx6_vec3.cpp - B14-fx continuation 6, group `vfx`.
// Vec3 helpers reconstructed from lift/<VA>.c.
#include "mkdx/fx/vfx6.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004BF780 vec3_basis_interpolate   [reconstructed]
// Register ABI: ECX = vec3 A, EAX = vec3 B, EDI = radius, ESI = k.
// Stack: [ebp+8] = vec3 out_a, [ebp+0xC] = vec3 out_b, [ebp+0x10] = k.
//  - delta = A - B; len2 = delta . delta; v = radius;
//  - if (v*v > len2): scale = sqrt(v*v) + k - radius; continue only when
//    scale > 0 (a NaN scale continues: the compare sets C0);
//  - else if ((k+radius)^2 < v*v) return 0; scale = sqrt(v*v) - k - radius
//    (the jp idiom is "not less than", so NaN continues);
//  - normalize (delta, 1.0) and write delta*scale to both outputs; return 1.
// The sqrt is guest 0x00410120 (the registry names it
// fn_3_component_vector_arithmetic; here it consumes a squared length and the
// result is used as a length).
// @lift 004BF780
// @this ecx
// @class Vec3Fields
// @branches 3
// @indirect 0
int32_t vec3_basis_interpolate_004BF780(Vec3Fields *out_a, Vec3Fields *out_b,
                                        const Vec3Fields *a, const Vec3Fields *b,
                                        const float *radius, const float *k)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float len2 = dx * dx + dy * dy + dz * dz;

    float v = *radius;
    float scale;
    if (v * v > len2) {
        const float root = guest::fn_3_component_vector_arithmetic_00410120(v * v);
        scale = root + *k - *radius;
        // The original returns when 0 >= scale; a NaN scale falls through.
        if (!(scale > 0.0f) && scale == scale)
            return 0;
    } else {
        float s = *k + *radius;
        // jp after `test ah,5` is "not less than": NaN falls through.
        if (s * s < v * v)
            return 0;
        const float root = guest::fn_3_component_vector_arithmetic_00410120(v * v);
        scale = root - *k - *radius;
    }

    float dir[4] = {dx, dy, dz, 1.0f};
    guest::vec3_normalize(reinterpret_cast<Vec3Fields *>(dir));

    out_a->x = dir[0] * scale;
    out_a->y = dir[1] * scale;
    out_a->z = dir[2] * scale;
    out_b->x = dir[0] * scale;
    out_b->y = dir[1] * scale;
    out_b->z = dir[2] * scale;
    return 1;
}
// ---------------------------------------------------------------------------
// 004BF540 vec3_lerp_004BF540   [reconstructed]
// Register ABI: ECX = vec4 A, EDX = vec3 B, EDI = vec3 C. Stack (ret 0):
// [ebp+8] = vec3 out_point, [ebp+0xC] = vec4 out_dir, [ebp+0x10] = limit,
// [ebp+0x14..0x1C] = plane coefficients (by value). The argument slots
// [ebp+0x14..0x20] are reused as scratch after being read.
//  - dot = A.xyz . B; plane = A.xyz . (px,py,pz); t = dot - plane;
//  - u = |t|; if (!(limit >= u)) return 0;
//  - out_point = B - A.xyz * u;
//  - out_dir = (B - C, w = 1), normalized (vec3_normalize, ESI = out_dir);
//  - out_dir.xyz *= limit - |t|; return 1.
// The two sign fixes are the jp idiom ("not less than"): the value is negated
// only when it is strictly negative, and a NaN is left alone.
// @lift 004BF540
// @this ecx
// @class VfxVec4
// @branches 3
// @indirect 0
int32_t vec3_lerp_004BF540(const VfxVec4 *a, const Vec3Fields *b,
                          const Vec3Fields *c, Vec3Fields *out_point,
                          VfxVec4 *out_dir, float limit, float plane_x,
                          float plane_y, float plane_z)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    float plane = a->x * plane_x + plane_y * a->y + a->z * plane_z;
    float t = dot - plane;

    float u = t < 0.0f ? -t : t;
    if (!(limit >= u))
        return 0;

    float ax = a->x * u;
    float ay = a->y * u;
    float az = a->z * u;
    float aw = a->w;             // copied to the scratch slot, never used
    (void)aw;

    out_point->x = b->x - ax;
    out_point->y = b->y - ay;
    out_point->z = b->z - az;

    out_dir->x = b->x - c->x;
    out_dir->y = b->y - c->y;
    out_dir->z = b->z - c->z;
    out_dir->w = 1.0f;
    guest::vec3_normalize(reinterpret_cast<Vec3Fields *>(out_dir));

    float u2 = t < 0.0f ? -t : t;
    float scale = limit - u2;
    out_dir->x *= scale;
    out_dir->y *= scale;
    out_dir->z *= scale;
    return 1;
}
}
