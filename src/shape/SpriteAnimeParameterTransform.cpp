// ---------------------------------------------------------------------------
// SpriteAnimeParameterTransform.cpp - 2D transform parameter block.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// buildMatrix has the one interesting x87 body of this unit: the rotate/scale
// path computes sin/cos of the rotation and writes the four matrix elements,
// the raw path copies six fields. Every x87 form was PE-checked
// (tools/x87trace.py): all are single-operand loads, stores and multiplies.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeParameterTransform.h"
#include <cstdint>
namespace mkdx::shape {
const double g_degreesToRadiansScale = 0.0;   // value is data, not recovered
const double g_degreesPerTurn = 0.0;          // value is data, not recovered
// The guest CRT trig helpers read the angle from ST(0); modelled with the
// angle as a parameter (names from tools/externals.tsv).
float thunk_cisin(double angle);               // 0x008F1BFA
float thunk_cicos(double angle);               // 0x008F1C00
// ===========================================================================
// Construction
// ===========================================================================
// @lift 0088BC70
// @this eax   (this in EAX, no prologue; ret)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
// @extra 0x3D (written by the 16-bit store at 0x3C, which the checker sees as 0x3C)
void SpriteAnimeParameterTransform::init()
{
    scale_x = 1.0f;
    param_40 = 1;
    rotation = 0.0f;
    color_a = 0x100;
    matrix_m10 = 0.0f;
    color_b = 0x100;
    translate_x = 0.0f;
    color_g = 0x100;
    translate_y = 0.0f;
    color_r = 0x100;
    // vtable 0x00A148A4 (implicit)
    flag_3c = 1;
    flag_3d = 1;
    scale_y = 1.0f;
    param_38 = 0;
    param_34 = 0;
    param_30 = 0;
    param_2c = 0;
}
// @lift 0088BCC0
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::flag3C()
{
    return flag_3c;
}
// ===========================================================================
// Matrix construction (vtable slot 2)
// ===========================================================================
// @lift 0088BCD0
// @this esi   (this arrives in ECX; six out-pointers at [ebp+8..0x1C]; ret 0x18)
// @class SpriteAnimeParameterTransform
// @branches 2
// @indirect 0
void SpriteAnimeParameterTransform::buildMatrix(float *m00, float *m01,
                                                float *m10, float *m11,
                                                float *tx, float *ty)
{
    if (flag_3d != 0) {
        // Raw matrix path: copy the six stored values.
        *m00 = scale_x;
        *m01 = rotation;
        *m10 = matrix_m10;
        *m11 = scale_y;
        *tx = translate_x;
        *ty = translate_y;
        return;
    }

    *tx = translate_x;
    *ty = translate_y;

    // fucomp against 0.0 / test ah,0x44: the trig path runs for every value
    // except exactly 0.0 (NaN included).
    if (rotation != 0.0f) {
        double radians = static_cast<double>(rotation) / g_degreesPerTurn *
                         g_degreesToRadiansScale;
        float sin_r = thunk_cisin(radians);
        float cos_r = thunk_cicos(radians);
        *m00 = cos_r * scale_x;
        *m01 = sin_r * scale_x;
        *m10 = -sin_r * scale_y;
        *m11 = cos_r * scale_y;
        return;
    }

    *m00 = scale_x;
    *m01 = 0.0f;
    *m10 = 0.0f;
    *m11 = scale_y;
}
// ===========================================================================
// Accessors
// ===========================================================================
// @lift 0088BDD0
// @this ecx   (no stack argument; returns a float in ST(0))
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
float SpriteAnimeParameterTransform::scaleX()
{
    return scale_x;
}
// @lift 0088BDE0
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::colorR()
{
    return color_r;
}
// @lift 0088BDF0
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::colorG()
{
    return color_g;
}
// @lift 0088BE00
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::colorB()
{
    return color_b;
}
// @lift 0088BE10
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::colorA()
{
    return color_a;
}
// @lift 0088BE20
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::param2C()
{
    return param_2c;
}
// @lift 0088BE30
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::param30()
{
    return param_30;
}
// @lift 0088BE40
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::param38()
{
    return param_38;
}
// @lift 0088BE50
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::param40()
{
    return param_40;
}
// @lift 0089DA00
// @this ecx   (no stack argument)
// @class SpriteAnimeParameterTransform
// @branches 0
// @indirect 0
uint32_t SpriteAnimeParameterTransform::param34()
{
    return param_34;
}
}
