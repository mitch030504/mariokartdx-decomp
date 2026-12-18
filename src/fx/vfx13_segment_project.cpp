// vfx13_segment_project.cpp - B14-fx continuation 13, group `vfx`.
// 004BF680 vec3_copy (catalog name): projects a point onto the segment
// origin..end and returns the closest point plus end - point, or false when
// the projection parameter is outside [0,1].
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004BF680 vfx_segment_project_004BF680   [reconstructed]
// [ebp+8] = a (float *, also reused as scratch), [ebp+0xC..0x14] = the point,
// ECX = origin (float *), EDX = end (float *), ESI = out point (float *),
// EDI = out delta (float *). Returns AL.
//
// d = end - origin;
// num = a[0]*p[0] + a[1]*p[1] + a[2]*p[2];     (a dotted with the point)
// den = a[0]*o[0] + a[1]*o[1] + a[2]*o[2];     (a dotted with the origin)
// h   = a[0]*d[0] + a[1]*d[1] + a[2]*d[2];
// t   = (num - den) / h;
// if (t < 0.0 || t > 1.0) return false;        (0.0 is the double at 0xA176A0)
// *outPoint = origin + t * d;
// *outDelta = end - *outPoint;
// return true;
// The [0,1] gate is the fcom against 0.0 followed by the fcom of 1.0: both
// jne on C0 (less), so a NaN parameter also returns false.
// @lift 004BF680
// @branches 2
// @indirect 0
bool vfx_segment_project_004BF680(float *a, float px, float py, float pz,
                                  const float *origin, const float *end,
                                  float *outPoint, float *outDelta)
{
    float d0 = end[0] - origin[0];                                  // [ebp-0x10]
    float d1 = end[1] - origin[1];                                  // [ebp-0xC]
    float d2 = end[2] - origin[2];                                  // [ebp-8]

    // 004BF6A2: a dotted with the point.
    float num = a[0] * px + a[1] * py + a[2] * pz;
    // 004BF6BA: a dotted with the origin.
    float den = a[0] * origin[0] + a[1] * origin[1] + a[2] * origin[2];
    float t = (num - den) / (a[0] * d0 + a[1] * d1 + a[2] * d2);

    // 004BF706: fcom 0.0 (the double at 0xA176A0); 004BF715: fcom 1.0.
    float zero = static_cast<float>(*reinterpret_cast<double *>(&g_A176A0));
    if (t < zero || t > 1.0f)
        return false;

    // 004BF737: origin + t*d, then end - point.
    outPoint[0] = origin[0] + d0 * t;
    outPoint[1] = origin[1] + d1 * t;
    outPoint[2] = origin[2] + d2 * t;
    outDelta[0] = end[0] - outPoint[0];
    outDelta[1] = end[1] - outPoint[1];
    outDelta[2] = end[2] - outPoint[2];
    return true;
}
}
