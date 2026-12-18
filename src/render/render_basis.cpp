// B12-render continuation 5: vector-basis helper.
#include "mkdx/render/VfxCurve.h"
namespace render {
// Out-of-batch math helper (tools/externals.tsv).
float VectorLength(float x); // 0x00410120 square root of the argument
// @lift 008997A0
// @this esi
// @class render::Vec3Block
// @branches 0
// @indirect 0
// @extra 0x00   (the +0x00 member is read as [_r_esi], with no offset in the lift)
// @cc custom 2 (input in ESI, output Vec4f in EDI)
//
// Writes the lengths of the three consecutive vec3s (stride 0x10) at ESI into
// the first three floats at EDI and 1.0 into the fourth. Each length is
// sqrt(x*x + y*y + z*z) as the x87 stack sums it, rounded to float before the
// sqrt call.
void Vec3BlockLengths(const Vec3Block* in, Vec4f* out)
{
    out->x = VectorLength(in->ax * in->ax + in->ay * in->ay + in->az * in->az); // 008997A6-C8
    out->y = VectorLength(in->bx * in->bx + in->by * in->by + in->bz * in->bz); // 008997CF-F1
    out->z = VectorLength(in->cx * in->cx + in->cy * in->cy + in->cz * in->cz); // 008997F9-81B
    out->w = 1.0f;                                                              // 0089982A
}
}
