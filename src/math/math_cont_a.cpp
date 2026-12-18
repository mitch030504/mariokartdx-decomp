// ---------------------------------------------------------------------------
// math_cont_a.cpp - continuation of the math group, part A
//
// Element order and x87 order follow the lift exactly. Constants read from
// the PE are declared extern when their value was not dumped; every one keeps
// its address in the comment.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_cont_a.h"
namespace mkdx {
// External helpers of this part (VA in the comment).
void Mat4Mul(float *out, const float *a, const float *b);   // 0x004188E0
void Vec3NormalizeInPlace(Vec3f *v);                        // 0x0040FA40
Vec3f *Vec3NormalizeCopy(Vec3f *out, const Vec3f *src);      // 0x00849C90
Vec3f *Vec3CrossWrapper(Vec3f *out, const Vec3f *a);        // 0x00412300
void Vec3CrossOut(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x004122B0
void Mat4MulInPlace(float *a, float *b);                    // 0x005E3EB0
void Fn405D10(int32_t mode, void *owner, float a, float b, float c, float d); // 0x00405D10
void Fn849D50(float *out, const float *matrix, const float *v); // 0x00849D50
void SecurityCheckCookie(uint32_t cookie);                 // 0x008C68A1
extern uint32_t g_gsCookie;                                // 0x00A57ABC
// PE .rdata constants (values not dumped).
extern const float kAngleScale;       // 0x0099269C
extern const double kAngleScaleD;     // 0x00A177D8
extern const float kFieldA94FD0;      // 0x00A94FD0
extern const double kNearScale;       // 0x00A18258
extern const float kClipEpsilon;      // 0x00990B4C
// ===========================================================================
// Matrix / vector helpers
// ===========================================================================
// 0x008379F0 - builds the identity 4x4 with the vec3 as its translation
// column (slots 12..14) and multiplies it into the out matrix in place.
// ABI: v in ECX, out at [ebp+8] (EAX).
// @lift 008379F0
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void Vec3ToHomogeneous(Vec3f *v, float *outMatrix)
{
    float m[16];
    m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
    m[12] = v->x; m[13] = v->y; m[14] = v->z; m[15] = 1.0f;
    Mat4MulInPlace(m, outMatrix);           // 0x005E3EB0
}
// 0x00837BC0 - transforms the vec3 by the 4x4 matrix (translation row at
// +0x30) and stores the w component in the spare stack slot:
//   out.xyz = M * v;  the 4th dot product (w) is written to the local and
//   only its absolute value is compared against the clip constant 0x00990B4C.
// When |w| is non-zero the xyz result is divided by w; otherwise the three
// components are set to w. ABI: matrix in EAX, v in ECX, out in EDX.
// @lift 00837BC0
// @this none   (eax = M, ecx = v, edx = out)
// @branches 1
// @indirect 0
void Vec3TransformPerspective(Vec3f *out, const float *matrix, const Vec3f *v)
{
    const float *m = matrix;
    out->x = (m[0x10] * v->y + m[0x00] * v->x) + m[0x20] * v->z + m[0x30];
    out->y = (m[0x04] * v->x + m[0x14] * v->y) + m[0x24] * v->z + m[0x34];
    out->z = (m[0x08] * v->x + m[0x18] * v->y) + m[0x28] * v->z + m[0x38];
    float w = (m[0x0C] * v->x + m[0x1C] * v->y) + m[0x2C] * v->z + m[0x3C];
    float aw = w < 0.0f ? -w : w;
    if (!(aw > kClipEpsilon)) {             // fcomp [0x990B4C]; test ah,0x41 / jne
        out->x = out->y = out->z = w;
        return;
    }
    float inv = 1.0f / w;                    // fdivrp st(1)
    out->x *= inv;
    out->y *= inv;
    out->z *= inv;
}
// 0x00899460 - 4x4 matrix product: for each row i of A (the [ebp+0xC]
// operand) it dots with the four columns of B (EDX) and stores 16 floats into
// [ebp+8]. B is read column-wise: b[0x10], b[0x20], b[0x30] for column 0.
// @lift 00899460
// @this none   (edx = B, [ebp+8] = out, [ebp+0xC] = A)
// @branches 1
// @indirect 0
void MatrixProduct4x4EDX(float *out, const float *a, const float *b)
{
    float tmp[16];
    for (int i = 0; i < 4; ++i) {
        tmp[i * 4 + 0] = b[0x10 / 4] * a[i * 4 + 1] + b[0] * a[i * 4 + 0]
                      + b[0x20 / 4] * a[i * 4 + 2] + b[0x30 / 4] * a[i * 4 + 3];
        tmp[i * 4 + 1] = b[0x14 / 4] * a[i * 4 + 1] + b[4 / 4] * a[i * 4 + 0]
                      + b[0x24 / 4] * a[i * 4 + 2] + b[0x34 / 4] * a[i * 4 + 3];
        tmp[i * 4 + 2] = b[8 / 4] * a[i * 4 + 0] + b[0x18 / 4] * a[i * 4 + 1]
                      + b[0x28 / 4] * a[i * 4 + 2] + b[0x38 / 4] * a[i * 4 + 3];
        tmp[i * 4 + 3] = b[0xC / 4] * a[i * 4 + 0] + b[0x1C / 4] * a[i * 4 + 1]
                      + b[0x2C / 4] * a[i * 4 + 2] + b[0x3C / 4] * a[i * 4 + 3];
    }
    for (int i = 0; i < 16; ++i)
        out[i] = tmp[i];                    // rep movsd
}
// ===========================================================================
// Rotation matrix builders (12-float 3x4 at ESI)
//
// Each takes the angle at [ebp+8] and writes a 3x4 matrix. A zero (or NaN)
// angle produces the identity diagonal; otherwise sin/cos via 0x00415590 /
// 0x00415570 fill the standard rotation (axis named from the field pattern).
// ===========================================================================
// 0x00898D80 - rotation about X. @this none (esi = out, [ebp+8] = angle)
// @lift 00898D80
// @this none
// @branches 1
// @indirect 0
void RotationXMatrix00898D80(float angle, float *out)
{
    if (angle != 0.0f && angle == angle) {
        float s = SinX87(angle);            // 0x00415590
        float c = CosX87(angle);            // 0x00415570
        out[0x00] = 1.0f;
        out[0x04] = 0.0f; out[0x08] = 0.0f; out[0x0C] = 0.0f; out[0x10] = 0.0f;
        out[0x14] = c; out[0x18] = s;
        out[0x1C] = 0.0f; out[0x20] = 0.0f;
        out[0x24] = -s; out[0x28] = c;
        out[0x2C] = 0.0f;
        return;
    }
    out[0x00] = 1.0f; out[0x04] = 0.0f; out[0x08] = 0.0f;
    out[0x0C] = 0.0f; out[0x10] = 0.0f; out[0x14] = 1.0f;
    out[0x18] = 0.0f; out[0x1C] = 0.0f; out[0x20] = 0.0f;
    out[0x24] = 0.0f; out[0x28] = 1.0f; out[0x2C] = 0.0f;
}
// 0x00898E30 - rotation about Y.
// @lift 00898E30
// @this none
// @branches 1
// @indirect 0
void RotationYMatrix00898E30(float angle, float *out)
{
    if (angle != 0.0f && angle == angle) {
        float s = SinX87(angle);            // 0x00415590
        float c = CosX87(angle);            // 0x00415570
        out[0x00] = c;
        out[0x04] = 0.0f;
        out[0x08] = -s;
        out[0x0C] = 0.0f;
        out[0x10] = 0.0f;
        out[0x14] = 1.0f;
        out[0x18] = 0.0f;
        out[0x1C] = 0.0f;
        out[0x20] = s;
        out[0x24] = 0.0f;
        out[0x28] = c;
        out[0x2C] = 0.0f;
        return;
    }
    out[0x00] = 1.0f; out[0x04] = 0.0f; out[0x08] = 0.0f;
    out[0x0C] = 0.0f; out[0x10] = 0.0f; out[0x14] = 1.0f;
    out[0x18] = 0.0f; out[0x1C] = 0.0f; out[0x20] = 0.0f;
    out[0x24] = 0.0f; out[0x28] = 1.0f; out[0x2C] = 0.0f;
}
// 0x00898EE0 - rotation about Z.
// @lift 00898EE0
// @this none
// @branches 1
// @indirect 0
void RotationZMatrix00898EE0(float angle, float *out)
{
    if (angle != 0.0f && angle == angle) {
        float s = SinX87(angle);            // 0x00415590
        float c = CosX87(angle);            // 0x00415570
        out[0x00] = c;
        out[0x04] = s;
        out[0x08] = 0.0f;
        out[0x0C] = 0.0f;
        out[0x10] = -s;
        out[0x14] = c;
        out[0x18] = 0.0f;
        out[0x1C] = 0.0f;
        out[0x20] = 0.0f;
        out[0x24] = 0.0f;
        out[0x28] = 1.0f;
        out[0x2C] = 0.0f;
        return;
    }
    out[0x00] = 1.0f; out[0x04] = 0.0f; out[0x08] = 0.0f;
    out[0x0C] = 0.0f; out[0x10] = 0.0f; out[0x14] = 1.0f;
    out[0x18] = 0.0f; out[0x1C] = 0.0f; out[0x20] = 0.0f;
    out[0x24] = 0.0f; out[0x28] = 1.0f; out[0x2C] = 0.0f;
}
// ===========================================================================
// 0x00882320 - car frame orthonormal build
//
// Copies the 4x4 input to the stack, then produces a 3x3 basis at stride
// 0x10 in the output: row 0 is the stored first triple, row 1 the normalised
// cross of rows 0/2, row 2 the stored third triple (the lift stores the
// un-normalised triple here, so the original does too).
// @lift 00882320
// @this none   ([ebp+8] = out, ebx = in)
// @branches 0
// @indirect 0
void CarFrameOrthonormalBuild(float *out, const float *in)
{
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = in[i];                       // rep movsd
    float r0[3] = { m[0], m[1], m[2] };
    float r2[3] = { m[8], m[9], m[10] };
    float r1[3] = { m[8], m[9], m[10] };
    Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(r1),
                      reinterpret_cast<const Vec3f *>(r2)); // 0x00849C90
    Vec3f crossed;
    Vec3CrossWrapper(&crossed, reinterpret_cast<const Vec3f *>(r0)); // 0x00412300
    Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(r1),
                      &crossed);           // 0x00849C90
    Vec3CrossWrapper(&crossed, reinterpret_cast<const Vec3f *>(r1)); // 0x00412300
    out[0] = r0[0]; out[1] = r0[1]; out[2] = r0[2];
    out[4] = r1[0]; out[5] = r1[1]; out[6] = r1[2];
    out[8] = r2[0]; out[9] = r2[1]; out[10] = r2[2];
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// ===========================================================================
// 0x0067C0D0 - car orientation update (clPlayerCar helper, LIKELY)
//
// Only runs for modes 0/1/2 with state 2 and an empty accumulator: it builds a
// horizontal direction from the cached dir vector, normalises it, crosses it
// with the input, flips state 2 -> 1 when the cross z is exactly zero, then
// clamps the accumulator against 0xBB8.
// @lift 0067C0D0
// @this edi
// @class PlayerCarState
// @branches 8
// @indirect 0
void PlayerCarUpdate(PlayerCarState *car, const Vec3f *v)
{
    int32_t mode = car->mode1C0;            // +0x1C0
    if (mode != 0 && mode != 1 && mode != 2)
        return;
    if (car->state17C != 2)                 // +0x17C
        return;
    if (car->accum188 != 0)                 // +0x188
        return;

    float cachedY = car->dirY;             // +0xE8 read, then overwritten by fldz
    Vec3f a = { car->dirX, 0.0f, car->dirZ }; // +0xE4/+0xE8/+0xEC
    (void)cachedY;
    Vec3NormalizeInPlace(&a);               // 0x0040FA40
    Vec3f b = { v->x, 0.0f, v->z };
    Vec3NormalizeInPlace(&b);               // 0x0040FA40
    Vec3f cross;
    Vec3CrossOut(&cross, &b, &a);           // 0x004122B0
    car->state17C = (cross.z == 0.0f) ? 1 : 0; // fcomp / jp

    int32_t value = car->field190;          // +0x190
    if (value >= 0xBB8) {
        value = car->field18C;             // +0x18C
        if (value <= 0xBB8)
            value = 0xBB8;
    }
    car->accum188 = value;                 // +0x188
    car->flag194 = 0;                      // +0x194
}
// ===========================================================================
// 0x0040F600 - math subsystem entry update
//
// Indexes the 0x1A8-stride entry at +0xEEC of the [0x00EAF4B0] singleton,
// stores a basis built from the entry's first three floats and a scaled
// vector from the owner (+0x5E64), and hands a sin/cos pair to 0x00405D10.
// @lift 0040F600
// @this esi
// @class MathSubsystem
// @branches 0
// @indirect 0
void MathSubsystemUpdate(void *owner)
{
    MathSubsystem *s = *reinterpret_cast<MathSubsystem **>(0x00EAF4B0);
    uint8_t *entry = reinterpret_cast<uint8_t *>(s) + s->entryCountEEC * 0x1A8;
    float angle = Fn8F1C0C();               // 0x008F1C0C (x87 helper)

    Vec3f scaled;
    ScaleVec3(&scaled, reinterpret_cast<const Vec3f *>(
        static_cast<uint8_t *>(owner) + 0x5E64), kAngleScale); // 0x0040F960
    Vec3f diff;
    const Vec3f zero = { 0.0f, 0.0f, 0.0f };
    SubVec3(&diff, &scaled, &zero);         // 0x00410140

    s->m350 = diff.x;
    s->m354 = diff.y;
    s->m358 = diff.z;
    s->m35C = *reinterpret_cast<float *>(entry + 0x00);
    s->m360 = *reinterpret_cast<float *>(entry + 0x04);
    s->m364 = *reinterpret_cast<float *>(entry + 0x04); // stored twice (lift)
    s->m368 = 0.0f;
    s->m36C = 1.0f;
    s->m370 = 0.0f;
    s->m378 = 1.0f;
    s->m37C = 0.0f;
    s->m380 = kFieldA94FD0;                 // 0x00A94FD0
    s->flag4E4 = 1;                        // +0x4E4

    float ca = angle * static_cast<float>(kAngleScaleD);  // 0x00A177D8
    float sa = -angle * static_cast<float>(kAngleScaleD);
    Fn405D10(2, s, sa, ca, sa, ca);         // 0x00405D10 (mode in EAX, s in EDX)
}
// ===========================================================================
// Effect render members
//
// Both project the matrix at [arg+0x10] through the viewport matrix
// ([0x00EAF4B0] -> +0xEE8 -> +0xF4) and dispatch the result to virtual
// methods of the effect object. The exact stack choreography is kept in the
// lift; the calls below name each dispatch by its vtable offset.
// ===========================================================================
// 0x0041F4E0 - one projected dispatch at [self+0x10630], a second transform
// through 0x00849D50 and a callback dispatch at [self+0x1063C].
// @lift 0041F4E0
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 0
// @indirect 2
void EffectLensFlareRender0041F4E0(void *self, void *arg)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *a = static_cast<uint8_t *>(arg);
    uint8_t *root = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    const float *viewport = reinterpret_cast<const float *>(
        *reinterpret_cast<uint8_t **>(root + 0xEE8) + 0xF4);

    float world[3];
    Mat4Mul(world, viewport,
            reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0

    uint8_t *draw = *reinterpret_cast<uint8_t **>(s + 0x10630);
    void *drawVt = *reinterpret_cast<void **>(draw);
    typedef void (*DrawFn)(void *self, float *world);
    DrawFn drawFn = reinterpret_cast<DrawFn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(drawVt) + 0x64));
    drawFn(drawVt, world);                              // call [ecx+0x64]

    // second transform: the translation row of the arg matrix, projected
    uint8_t *m = *reinterpret_cast<uint8_t **>(a + 0x10);
    float v[3] = { *reinterpret_cast<float *>(m + 0x30),
                   *reinterpret_cast<float *>(m + 0x34),
                   *reinterpret_cast<float *>(m + 0x38) };
    float projected[3];
    Fn849D50(projected, viewport, v);                   // 0x00849D50

    // angle pair for the callback: (x + 1) * kNearScale, (y - 1) * kAngleScaleD
    float pair[2];
    pair[0] = (projected[0] + 1.0f) * static_cast<float>(kAngleScaleD);
    pair[1] = (projected[1] - 1.0f) * static_cast<float>(kNearScale);

    uint8_t *cb = *reinterpret_cast<uint8_t **>(s + 0x1063C);
    void *cbVt = *reinterpret_cast<void **>(cb);
    typedef void (*CbFn)(void *self, float x, float y, float *pair);
    CbFn cbFn = reinterpret_cast<CbFn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(cbVt) + 0x6C));
    cbFn(cbVt, pair[0], pair[1], pair);                 // call [eax+0x6C]
    SecurityCheckCookie(g_gsCookie);                   // 0x008C68A1
}
// 0x00426D50 - two projected transforms (viewport +0x34 and +0xF4), three
// direct dispatches ([self+0x10644], [self+0x10648], [self+0x1064C]), a 0x40
// byte copy of the +0x34 viewport row into a local, one dispatch at
// [self+0x10650] and one at [self+0x10680] slot 0x84.
// @lift 00426D50
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 0
// @indirect 5
void EffectWaterRippleRender00426D50(void *self, void *arg)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *a = static_cast<uint8_t *>(arg);
    uint8_t *root = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    uint8_t *viewport = *reinterpret_cast<uint8_t **>(root + 0xEE8);

    float projectedA[3];
    Mat4Mul(projectedA, reinterpret_cast<const float *>(viewport + 0x34),
            reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0
    float projectedB[3];
    Mat4Mul(projectedB, reinterpret_cast<const float *>(viewport + 0xF4),
            reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0

    uint8_t *targetA = *reinterpret_cast<uint8_t **>(s + 0x10644);
    void *vtA = *reinterpret_cast<void **>(targetA);
    typedef void (*Fn)(void *self, float *value);
    Fn fnA = reinterpret_cast<Fn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtA) + 0x64));
    fnA(vtA, projectedB);                               // call [ecx+0x64]

    uint8_t *targetB = *reinterpret_cast<uint8_t **>(s + 0x10648);
    void *vtB = *reinterpret_cast<void **>(targetB);
    Fn fnB = reinterpret_cast<Fn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtB) + 0x64));
    fnB(vtB, projectedA);                               // call [ecx+0x64]

    uint8_t *targetC = *reinterpret_cast<uint8_t **>(s + 0x1064C);
    void *vtC = *reinterpret_cast<void **>(targetC);
    Fn fnC = reinterpret_cast<Fn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtC) + 0x64));
    fnC(vtC, *reinterpret_cast<float **>(a + 0x10));      // call [ecx+0x64]

    float local[16];
    uint8_t *targetD = *reinterpret_cast<uint8_t **>(s + 0x10650);
    for (int i = 0; i < 16; ++i)
        local[i] = reinterpret_cast<float *>(viewport + 0x34)[i]; // rep movsd
    void *vtD = *reinterpret_cast<void **>(targetD);
    Fn fnD = reinterpret_cast<Fn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtD) + 0x64));
    fnD(vtD, local);                                   // call [ecx+0x64]

    uint8_t *targetE = *reinterpret_cast<uint8_t **>(s + 0x10680);
    uint32_t param = *reinterpret_cast<uint8_t *>(s + 0x1068C);
    void *vtE = *reinterpret_cast<void **>(targetE);
    typedef void (*FnE)(void *self, uint32_t param);
    FnE fnE = reinterpret_cast<FnE>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtE) + 0x84));
    fnE(vtE, param);                                   // call [ecx+0x84]
    SecurityCheckCookie(g_gsCookie);                   // 0x008C68A1
}
}
