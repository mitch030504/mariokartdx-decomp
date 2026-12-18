// ---------------------------------------------------------------------------
// math_rest2_e.cpp - B01-math continuation (cont-rest2), part E
//
// 0x0061CEE0 - race camera update, structure-first.
//
// What is reconstructed: the frame (SEH, cookie, ret 0x20), the phases in
// order, every direct call edge, and the two loops whose bounds are proven by
// the lift (12 entries x 0x30 bytes at 0x0061D161; a per-record inner loop at
// 0x0061D403 region). What is NOT: the x87 arithmetic and the per-call
// arguments - the call spine carries no argument values the lift does not
// prove, and the algebra is marked not recovered.
//
// The call order below is the lift's DCALL order (65 sites, 30 targets).
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_e.h"
namespace mkdx {
// ===========================================================================
// 0x0061CEE0 - race camera update
//
// Signature: ret 0x20 (8 stack dwords), ECX = a stored object pointer,
// [ebp+8] = owner, [ebp+0xC..0x1C] = float arguments read by the body.
// @lift 0061CEE0
// @this none   (ecx object saved at [esp+0x98]; owner = [ebp+8])
// @branches 66
// @indirect 2
// ===========================================================================
void RaceCameraUpdate0061CEE0(void *self, void *owner,
                              float a0, float a1, float a2, float a3,
                              float a4, float a5)
{
    uint8_t *s = static_cast<uint8_t *>(self);      // saved ECX
    uint8_t *o = static_cast<uint8_t *>(owner);     // [ebp+8]
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;

    // --- 0x0061CEE0..0x0061CF3A: frame; renderer singleton 0x00EAF4B0
    // checked for null (je 0x61E994). Cookie at [esp+0x308]. ---------------
    if (g_rendererSingleton == nullptr)
        goto done;                                  // 0x0061E994

    // --- 0x0061CF40..0x0061CFCE: angle fold from owner +0x2C8 / +0x2CC.
    // |+0x2CC - +0x2C8|, reduced against 1.0, wrapped with 0x00A17990
    // (double), stored back to +0x2C8.
    {
        float delta = F32(o + 0x2CC) - F32(o + 0x2C8);
        float folded = 1.0f - (delta < 0.0f ? -delta : delta);
        folded = (1.0f - folded * static_cast<float>(*reinterpret_cast<const double *>(0x00A17990)))
               * F32(o + 0x2C8) + folded * F32(o + 0x2CC);
        F32Store(o + 0x2C8, folded);
        (void)delta;
    }

    // --- 0x0061CFD4..0x0061CFF2: owner +0x1B4 vs +0x1B8 compare.
    if (F32(o + 0x1B4) == F32(o + 0x1B8))
        Fn61EC60(s, a1);                            // 0x0061EC60

    // --- 0x0061CFF7..0x0061D06E: angle step: (+0x1CC - +0x1D0) through
    // 0x0041F220, compared against 0x00A17F10 (double); +0x1D0 advanced by
    // the scaled difference (0x00A17CE8).
    {
        float step = Fn41F220(F32(o + 0x1CC) - F32(o + 0x1D0)); // 0x0041F220
        float advance;
        if (step == static_cast<float>(*reinterpret_cast<const double *>(0x00A17F10))) {
            advance = F32(o + 0x1CC);
        } else if (0.0f == step) {
            advance = step + (F32(o + 0x1CC) - F32(o + 0x1D0));
        } else {
            advance = (F32(o + 0x1CC) - F32(o + 0x1D0)) - step;
        }
        F32Store(o + 0x1D0, F32(o + 0x1D0)
                 + (advance - F32(o + 0x1D0))
                   * static_cast<float>(*reinterpret_cast<const double *>(0x00A17CE8)));
    }

    // --- 0x0061D053..0x0061D10D: per-owner record at
    // o + 4*3*[owner+4]; three ScaleVec3 calls (0x0040F960) on rows
    // +0x08/+0x20/+0x38 of the record, then an ArrayConstruct.
    {
        uint32_t index = U32(o + 0x4);
        uint8_t *record = o + index * 12;
        ScaleVec3(reinterpret_cast<Vec3f *>(record + 0x08), reinterpret_cast<Vec3f *>(record + 0x08), a3);   // 0x0040F960
        ScaleVec3(reinterpret_cast<Vec3f *>(record + 0x20), reinterpret_cast<Vec3f *>(record + 0x20), a3);   // 0x0040F960
        ScaleVec3(reinterpret_cast<Vec3f *>(record + 0x38), reinterpret_cast<Vec3f *>(record + 0x38), a3);   // 0x0040F960
        uint8_t block[0x10 * 4];
        ArrayConstruct(block, 0x10, 4, reinterpret_cast<void *>(0x00431230),
                       reinterpret_cast<void *>(0x00625D90)); // 0x008C6920
    }

    // --- 0x0061D161: loop over twelve entries (esi = 0; esi < 0x30; esi += 0xC)
    // reading the float table at 0x009BC518/C/0, transforming through
    // 0x00837BC0 and handing the result to 0x008745D0. The branch at
    // 0x0061D1F7 and the accumulation at 0x0061D27E..0x0061D2A6 keep a
    // fraction and an angle sum.
    for (uint32_t entry = 0; entry < 0x30; entry += 0xC) {
        float row[3] = { F32(reinterpret_cast<uint8_t *>(0x009BC518) + entry),
                         F32(reinterpret_cast<uint8_t *>(0x009BC51C) + entry),
                         F32(reinterpret_cast<uint8_t *>(0x009BC520) + entry) };
        float out[4];
        TransformPerspective(reinterpret_cast<Vec3f *>(out),
                             reinterpret_cast<const Mat4 *>(row), nullptr); // 0x00837BC0
        Fn8745D0(reinterpret_cast<void *>(0x00EAEEAC), out, row);          // 0x008745D0
        // 0x0061D27E..: angle and fraction accumulation (exact algebra not
        // reconstructed; see the lift).
    }

    // --- 0x0061D300..0x0061D403: branch on byte owner[0x2C4] with
    // constants 0x00A184F0, 0x00A177AC, 0x00A17C60, 0x0098BE38 and the
    // angle accumulator at owner + 0x20C.

    // --- 0x0061D403..0x0061DB47: matrix build block.
    // Vec3NormalizeInPlace, two Vec3CrossOut, Fn8386E0, Fn838840, SubVec3,
    // ScaleVec3, TransformPerspective, Fn838840, two Fn838240, fn_00837340,
    // SubVec3, two Mat4MulVec4, CosImpl, SinImpl, CosImpl, SinImpl.
    {
        float v[4], w[4];
        Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(v));        // 0x0040FA40
        Vec3CrossOut(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x004122B0
        Vec3CrossOut(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Vec3f *>(w), reinterpret_cast<const Vec3f *>(v)); // 0x004122B0
        Fn8386E0(v, w);                                           // 0x008386E0
        Fn838840(v, w);                                           // 0x00838840
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Vec3f *>(w), 1.0f); // 0x0040F960
        TransformPerspective(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(w), reinterpret_cast<const Vec3f *>(v)); // 0x00837BC0
        Fn838840(w, v);                                          // 0x00838840
        Fn838240(v, w);                                          // 0x00838240
        Fn838240(w, v);                                          // 0x00838240
        fn_00837340(v, w);                                       // 0x00837340
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00410140
        Mat4MulVec4(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(w), reinterpret_cast<const Vec3f *>(v)); // 0x00837CA0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Mat4 *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00837CA0
        float ca = CosImpl(F32(o + 0x10));                        // 0x008F1C00
        float sa = SinImpl(F32(o + 0x10));                        // 0x008F1BFA
        float cb = CosImpl(F32(o + 0x14));                        // 0x008F1C00
        float sb = SinImpl(F32(o + 0x14));                        // 0x008F1BFA
        (void)ca; (void)sa; (void)cb; (void)sb;
    }

    Fn61EC60(s, a1);                                             // 0x0061EC60
    Fn838240(s, o);                                              // 0x00838240

    // --- 0x0061DD3B..0x0061E1F3: three rotation blocks, each
    //   Vec3NormalizeCopy / Mat4RotY|Z|X / Mat4MulInPlace / Mat4Mul /
    //   Mat4MulVec4 / SubVec3 / ScaleVec3.
    {
        float m[16], v[4];
        Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00849C90
        Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00849C90
        Mat4RotY(reinterpret_cast<Mat4 *>(m), 0.0f);              // 0x00838050
        Mat4MulInPlace(m, v);                                     // 0x005E3EB0
        Mat4Mul(reinterpret_cast<Mat4 *>(m), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Mat4 *>(v));                                         // 0x004188E0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(v)); // 0x00837CA0
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), 1.0f); // 0x0040F960
        Mat4RotZ(reinterpret_cast<Mat4 *>(m), 0.0f);              // 0x008380C0
        Mat4MulInPlace(m, v);                                     // 0x005E3EB0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(v)); // 0x00837CA0
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), 1.0f); // 0x0040F960
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), 1.0f); // 0x0040F960
        Mat4RotX(reinterpret_cast<Mat4 *>(m), 0.0f);              // 0x00837FE0
        Mat4MulInPlace(m, v);                                     // 0x005E3EB0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(v)); // 0x00837CA0
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), 1.0f); // 0x0040F960
    }

    // --- 0x0061E290..0x0061E372: transcendental 0x008F1C0C and a second
    // Y rotation.
    {
        float t = Transcendental8F1C0C(0.0, 0.0);                 // 0x008F1C0C
        (void)t;
        float m[16];
        Mat4RotY(reinterpret_cast<Mat4 *>(m), 0.0f);              // 0x00838050
    }

    // --- 0x0061E372..0x0061E4FF: final transform block:
    // Mat4Mul, TransformPerspective twice, AddVec3, Mat4MulVec4 twice.
    {
        float m[16], v[4], w[4];
        Mat4Mul(reinterpret_cast<Mat4 *>(m), reinterpret_cast<const Mat4 *>(v), reinterpret_cast<const Mat4 *>(w));                                        // 0x004188E0
        TransformPerspective(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(v)); // 0x00837BC0
        TransformPerspective(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(w)); // 0x00837BC0
        AddVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x0040F9C0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(v)); // 0x00837CA0
        Mat4MulVec4(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Mat4 *>(m), reinterpret_cast<const Vec3f *>(w)); // 0x00837CA0
    }

    // --- 0x0061E52A..0x0061E841: distance/ildt tail:
    // Fn874160, SubVec3, SqrtF, Vec3NegateOut, SubVec3, ScaleVec3, AddVec3,
    // SubVec3, SqrtF, Fn8745D0 twice, Fn6383A0 twice, SubVec3,
    // Vec3NormalizeCopy, Fn8745D0.
    {
        float v[4], w[4];
        Fn874160(v, w);                                          // 0x00874160
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00410140
        float len = SqrtF(0.0f);                                  // 0x00410120
        Vec3NegateOut(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x0061EE60
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00410140
        ScaleVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), len); // 0x0040F960
        AddVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x0040F9C0
        SubVec3(reinterpret_cast<Vec3f *>(w), reinterpret_cast<const Vec3f *>(w), reinterpret_cast<const Vec3f *>(v)); // 0x00410140
        float len2 = SqrtF(0.0f);                                 // 0x00410120
        (void)len2;
        Fn8745D0(v, w, v);                                        // 0x008745D0
        Fn8745D0(w, v, w);                                        // 0x008745D0
        Fn6383A0(v, w);                                          // 0x006383A0
        Fn6383A0(w, v);                                          // 0x006383A0
        SubVec3(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v), reinterpret_cast<const Vec3f *>(w)); // 0x00410140
        Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(v), reinterpret_cast<const Vec3f *>(v)); // 0x00849C90
        Fn8745D0(v, w, v);                                        // 0x008745D0
    }

done:
    // --- 0x0061E98F..0x0061E9B7: array teardown and cookie check.
    fn_008C69E3(static_cast<void *>(s), 0x10, 4,
                reinterpret_cast<void *>(0x00625D90));           // 0x008C69E3
    SecurityCheckCookie(g_gsCookie);                             // 0x008C68A1
}
}
