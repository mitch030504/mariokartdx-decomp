// ---------------------------------------------------------------------------
// math.cpp - math family helpers (group math)
//
// Element order follows the x87 lift exactly; where an operation is a
// compiler-scheduled form of a simple expression the source form is written
// and the lift order is kept in a comment.
// ---------------------------------------------------------------------------
#include "math.h"
namespace mkdx {
// Local helper declarations for this section (bodies outside the batch).
void ArrayConstruct(void *dst, uint32_t elemSize, uint32_t count,
                    void (*ctor)(void *), void (*dtor)(void *)); // 0x008C6920
void Fn849A60(void *element);           // 0x00849A60
void Fn625D90(void *element);          // 0x00625D90
void Fn8314E0(void *p);                // 0x008314E0
void Fn831650(void *p);                // 0x00831650
void Fn831F80(void *p, const float *m); // 0x00831F80
void Fn413270(void *dst, void *src);   // 0x00413270
void Fn405160(void *dst, const float *m); // 0x00405160
void Fn8324F0(void *p);                // 0x008324F0
void Fn68ED40(void *dst, void *src);   // 0x0068ED40
void Fn847D70(void *p);                // 0x00847D70
void Fn7D4800(void *p);                // 0x007D4800
void Fn69A8D0(void *dst, const void *src); // 0x0069A8D0
void *Fn658EB0();                     // 0x00658EB0
void Fn41F220(float value);            // 0x0041F220
void Fn899460(void *dst, const void *src); // 0x00899460
void Fn869910(void *dst, int count);   // 0x00869910
float Fn8F1BE8(float v);               // 0x008F1BE8
void VecNormalize(Vec3f *v);           // 0x004BE280
extern uint32_t g_gsCookie;                    // 0x00A57ABC __security_cookie
void SecurityCheckCookie(uint32_t value);      // 0x008C68A1
void fn_004188E0(void *out, const void *matrix, const void *vec); // 0x004188E0
void fn_00432AF0(float *out, const float *v, void *record);       // 0x00432AF0
// ===========================================================================
// Scalar / vector primitives
// ===========================================================================
// 0x00410120 - square root of a float. The guest calls the x87 CRT helper
// 0x008F1C06 with the argument on the stack and returns its result.
// @lift 00410120
// @this none
// @branches 0
// @indirect 0
float SqrtF(float f)
{
    return SqrtImpl(f);                    // 0x008F1C06
}
// 0x0040F960 - out = v * s (v in ECX, s on the stack, out in EAX).
// @lift 0040F960
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void ScaleVec3(Vec3f *out, const Vec3f *v, float s)
{
    out->z = v->z * s;                      // [ecx+8] * s
    out->y = v->y * s;                      // [ecx+4] * s
    out->x = v->x * s;                      // [ecx]   * s
}
// 0x0040F9C0 - out = a + b (a in ECX, b on the stack, out in EAX).
// @lift 0040F9C0
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void AddVec3(Vec3f *out, const Vec3f *a, const Vec3f *b)
{
    out->z = a->z + b->z;
    out->y = a->y + b->y;
    out->x = a->x + b->x;
}
// 0x00410140 - out = b - a (a in ECX, b on the stack, out in EAX).
// @lift 00410140
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b)
{
    out->z = b->z - a->z;
    out->y = b->y - a->y;
    out->x = b->x - a->x;
}
// 0x0040FA00 - length of a vec3 (x87: (y^2 + x^2) + z^2 then sqrt).
// @lift 0040FA00
// @this eax
// @class Vec3f
// @branches 0
// @indirect 0
float Vec3Length(const Vec3f *v)
{
    float sum = (v->y * v->y + v->x * v->x) + v->z * v->z;
    return SqrtF(sum);                     // 0x00410120
}
// 0x0040FA40 - normalise a vec3 in place. If the length is zero (or NaN)
// the vector is zeroed; otherwise it is scaled by 1/length.
// @lift 0040FA40
// @this esi
// @class Vec3f
// @branches 1
// @indirect 0
void Vec3NormalizeInPlace(Vec3f *v)
{
    float sum = (v->y * v->y + v->x * v->x) + v->z * v->z;
    float len = SqrtF(sum);               // 0x00410120
    if (len == 0.0f) {                    // test ah,5 / jp
        v->x = v->y = v->z = 0.0f;
        return;
    }
    float inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}
// 0x00849C90 - out = normalise(src) (a copy is normalised, the x87 result
// is discarded and the copy returned).
// @lift 00849C90
// @this none   (esi = out, eax = src)
// @branches 0
// @indirect 0
Vec3f *Vec3NormalizeCopy(Vec3f *out, const Vec3f *src)
{
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
    Vec3NormalizeInPlace(out);            // 0x0040FA40
    return out;
}
// 0x004BE280 - normalise a vec3 in place (x87, this in ESI).
// @lift 004BE280
// @this esi
// @class Vec3f
// @branches 1
// @indirect 0
Vec3f *Vec3NormalizeRec(Vec3f *v)
{
    float sum = (v->y * v->y + v->x * v->x) + v->z * v->z;
    if (sum == 0.0f)
        return v;
    float inv = 1.0f / SqrtF(sum);        // 0x00410120
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return v;
}
// 0x004187F0 - normalise a 4-component vector in place (x,y,z,w).
// @lift 004187F0
// @this esi
// @class Vec4f
// @branches 1
// @indirect 0
Vec4f *Vec3NormalizeRec4(Vec4f *v)
{
    float sum = (v->y * v->y + v->x * v->x) + v->z * v->z;
    float len = SqrtImpl(sum);            // 0x008F1C06
    if (len == 0.0f)
        return v;
    float inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    v->w *= inv;                          // +0x0C
    return v;
}
// 0x00433D40 - normalise the vec3 at [ebp+8] into ESI; a zero length
// produces a zero vector.
// @lift 00433D40
// @this none   (esi = out, [ebp+8] = v)
// @branches 1
// @indirect 0
Vec3f *Vec3NormalizeElem(Vec3f *out, const Vec3f *v)
{
    float sum = (v->y * v->y + v->x * v->x) + v->z * v->z;
    if (sum == 0.0f) {
        out->x = out->y = out->z = 0.0f;
        return out;
    }
    float inv = 1.0f / sum;               // NOTE: 1/length^2, as the lift
    ScaleVec3(out, v, inv);               // 0x0040F960
    SecurityCheckCookie(g_gsCookie);      // 0x008C68A1
    return out;
}
// 0x004122B0 - cross product into EAX. With a in ECX and b on the stack the
// x87 sequence computes b × a (each component is written in the lift order).
// @lift 004122B0
// @this none   (ecx = a, [ebp+8] = b, eax = out)
// @branches 0
// @indirect 0
void Vec3CrossOut(Vec3f *out, const Vec3f *a, const Vec3f *b)
{
    float y = a->x * b->z - a->z * b->x;
    float z = b->x * a->y - b->y * a->x;
    float x = b->y * a->z - a->y * b->z;
    out->x = x;
    out->y = y;
    out->z = z;
}
// 0x00412300 - adjustor wrapper: calls 0x004122B0 with EAX as the stack
// argument and returns ESI (the object).
// @lift 00412300
// @this none
// @branches 0
// @indirect 0
Vec3f *Vec3CrossWrapper(Vec3f *out, const Vec3f *a)
{
    Vec3CrossOut(out, a, a);               // 0x004122B0 (stack arg = EAX)
    return out;
}
// 0x004BE410 - out += v.
// @lift 004BE410
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void Vec3AddOut(Vec3f *out, const Vec3f *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}
// 0x004BE460 - out += v * s.
// @lift 004BE460
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
void Vec3ScaledAccumulate(Vec3f *out, const Vec3f *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}
// 0x0061EE60 - out = -v.
// @lift 0061EE60
// @this ecx
// @class Vec3f
// @branches 0
// @indirect 0
Vec3f *Vec3NegateOut(Vec3f *out, const Vec3f *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
    return out;
}
// ===========================================================================
// Matrix helpers
// ===========================================================================
// 0x00837CA0 - out = M * v with the translation row at +0x30..+0x38:
//   x = m[0x00]*vx + m[0x10]*vy + m[0x20]*vz + m[0x30]
//   y = m[0x04]*vx + m[0x14]*vy + m[0x24]*vz + m[0x34]
//   z = m[0x08]*vx + m[0x18]*vy + m[0x28]*vz + m[0x38]
// (the lift loads the factors in that order and multiplies the translation by
// zero-then-one: the fldz/fld1 pair is the implicit w).
// @lift 00837CA0
// @this none   (eax = out, ecx = M, edx = v)
// @branches 0
// @indirect 0
void Mat4MulVec4(Vec3f *out, const Mat4 *m, const Vec3f *v)
{
    float zero = 0.0f;
    float one = 1.0f;
    out->x = (m->m[0x10] * v->y + m->m[0x00] * v->x)
           + m->m[0x20] * v->z + m->m[0x30] * one;
    out->y = (m->m[0x04] * v->x + m->m[0x14] * v->y)
           + m->m[0x24] * v->z + m->m[0x34] * one;
    out->z = (m->m[0x08] * v->x + m->m[0x18] * v->y)
           + m->m[0x28] * v->z + m->m[0x38] * zero;
}
// 0x00837FE0 - fill a 4x4 matrix from an angle (sin/cos via the x87 CRT).
// Every store is kept in the lift order; the layout is not a textbook
// rotation, so no axis name is asserted.
// @lift 00837FE0
// @this none   (esi = out, [ebp+8] = angle)
// @branches 0
// @indirect 0
float Mat4RotX(Mat4 *out, float angle)
{
    float s = SinImpl(angle);             // 0x008F1BFA
    float c = CosImpl(angle);             // 0x008F1C00
    float *m = out->m;
    m[0x0E] = 0; m[0x0D] = 0; m[0x0C] = 0; m[0x0B] = 0;
    m[0x08] = 0; m[0x07] = 0; m[0x04] = 0; m[0x03] = 0;
    m[0x02] = 0;
    m[0x0F] = 1.0f;                      // +0x3C
    m[0x00] = 1.0f;                      // +0x00
    m[0x05] = c;                         // +0x14
    m[0x06] = s;                         // +0x18
    m[0x09] = -s;                        // +0x24
    m[0x0A] = c;                         // +0x28
    return c;
}
// 0x00838050 - same family as 0x00837FE0 with a different field pattern.
// @lift 00838050
// @this none   (esi = out, [ebp+8] = angle)
// @branches 0
// @indirect 0
float Mat4RotY(Mat4 *out, float angle)
{
    float s = SinImpl(angle);             // 0x008F1BFA
    float c = CosImpl(angle);             // 0x008F1C00
    float *m = out->m;
    m[0x0E] = 0; m[0x0D] = 0; m[0x0C] = 0; m[0x0B] = 0;
    m[0x09] = 0; m[0x07] = 0; m[0x06] = 0; m[0x04] = 0;
    m[0x03] = 0; m[0x01] = 0;
    m[0x0F] = 1.0f;                      // +0x3C
    m[0x05] = 1.0f;                      // +0x14
    m[0x00] = c;
    m[0x06] = s;                         // +0x18
    m[0x09] = -s;                        // +0x24
    m[0x0A] = c;                         // +0x28
    return c;
}
// 0x008380C0 - same family, third field pattern.
// @lift 008380C0
// @this none   (esi = out, [ebp+8] = angle)
// @branches 0
// @indirect 0
float Mat4RotZ(Mat4 *out, float angle)
{
    float s = SinImpl(angle);             // 0x008F1BFA
    float c = CosImpl(angle);             // 0x008F1C00
    float *m = out->m;
    m[0x0E] = 0; m[0x0D] = 0; m[0x0C] = 0; m[0x0B] = 0;
    m[0x09] = 0; m[0x08] = 0; m[0x07] = 0; m[0x06] = 0;
    m[0x03] = 0; m[0x02] = 0;
    m[0x0F] = 1.0f;                      // +0x3C
    m[0x0A] = 1.0f;                      // +0x28
    m[0x00] = c;
    m[0x01] = s;                         // +0x04
    m[0x04] = -s;                        // +0x10
    m[0x05] = c;                         // +0x14
    return c;
}
// ===========================================================================
// Small utilities
// ===========================================================================
// 0x005D7DE0 - truncating float to uint8: the FPU control word is switched to
// 0xC00 (round toward zero), fistp, low byte taken, control word restored.
// @lift 005D7DE0
// @this none
// @branches 0
// @indirect 0
uint8_t FloatToUint8(float v)
{
    uint16_t saved = FpuGetControlWord();
    uint16_t trunc = saved | 0xC00;
    FpuSetControlWord(trunc);
    int32_t rounded = static_cast<int32_t>(v);
    FpuSetControlWord(saved);
    return static_cast<uint8_t>(rounded);
}
// 0x004BEA80 - stores the 0,0,0,1 pattern and then overwrites all four
// dwords with the source. Both writes are kept (the first is dead in the
// original too). ABI: out in EAX, src in ECX.
// @lift 004BEA80
// @this none
// @branches 0
// @indirect 0
void Mat4IdentityCopy(Mat4 *out, const Mat4 *src)
{
    out->m[0] = 0.0f; out->m[1] = 0.0f; out->m[2] = 0.0f; out->m[3] = 1.0f;
    for (int i = 0; i < 4; ++i)
        out->m[i] = src->m[i];
}
// 0x00430150 - copies a vec3 out of a nested owner: [[ecx]+0x6C] holds the
// vector at +0x04.
// @lift 00430150
// @this none   (eax = out, ecx = owner)
// @branches 0
// @indirect 0
void CopyVec3FromNested(Vec3f *out, const void *owner)
{
    const uint8_t *o = static_cast<const uint8_t *>(owner);
    const uint8_t *inner = *reinterpret_cast<const uint8_t *const *>(o);
    const float *v = reinterpret_cast<const float *>(
        *reinterpret_cast<const uint8_t *const *>(inner + 0x6C));
    out->x = v[1];                        // +0x04
    out->y = v[2];                        // +0x08
    out->z = v[3];                        // +0x0C
}
// 0x00433D20 - v *= s (v in ESI, s on the stack).
// @lift 00433D20
// @this esi
// @class Vec3f
// @branches 0
// @indirect 0
Vec3f *ScaleVec3InPlace(Vec3f *v, float s)
{
    ScaleVec3(v, v, s);                   // 0x0040F960
    return v;
}
// 0x00864A40 - walks the +0x1C4 chain while the +0x60 field is non-zero.
// Returns 1 when the chain ends, 0 when a node with +0x60 == 0 is found.
// @lift 00864A40
// @this none   (eax = object)
// @branches 3
// @indirect 0
bool ChainCheck864A40(void *object)
{
    uint8_t *node = static_cast<uint8_t *>(object);
    if (*reinterpret_cast<uint32_t *>(node + 0x60) == 0)
        return false;
    for (;;) {
        node = *reinterpret_cast<uint8_t **>(node + 0x1C4);
        if (node == nullptr)
            return true;
        if (*reinterpret_cast<uint32_t *>(node + 0x60) == 0)
            return false;
    }
}
// 0x00415570 - cos wrapper (calls the x87 CRT helper 0x008F1C00).
// @lift 00415570
// @this none
// @branches 0
// @indirect 0
float CosX87(float x)
{
    return CosImpl(x);                   // 0x008F1C00
}
// 0x00415590 - sin wrapper (calls the x87 CRT helper 0x008F1BFA).
// @lift 00415590
// @this none
// @branches 0
// @indirect 0
float SinX87(float x)
{
    return SinImpl(x);                   // 0x008F1BFA
}
// 0x008F1BEE - import thunk: jmp [0x0094341C] (single indirect jump).
// @lift 008F1BEE
// @this none
// @branches 0
// @indirect 1
double FloorThunk(double x)
{
    return FloorImpl(x);                 // tail jmp [0x0094341C]
}
// 0x004B5CD0 - classifies a signed 16-bit value against a 6-entry threshold
// table (0x0099A850) and a dispatch table (0x0094598), then range-checks it.
// Returns 0/1 (or the dispatched value when it is 1).
// @lift 004B5CD0
// @this none   (ecx = value)
// @branches 11
// @indirect 0
int32_t ClassifyB5CD0(int16_t value)
{
    int32_t v = value;
    int32_t index = 0;
    while (index < 6) {
        int32_t step = reinterpret_cast<const int32_t *>(0x0099A850)[index];
        if (v < step)
            break;
        ++index;
        v -= step;
    }
    int32_t kind = index < 6
        ? reinterpret_cast<const int32_t *>(0x0094598)[index]
        : *reinterpret_cast<const int32_t *>(0x00A94598);
    if (kind == 1) {
        if (v >= 0x195 && v <= 0x1F3)
            return kind;
        return 0;
    }
    if (kind == 0xB || kind == 0xE) {
        if (v >= 0 || (v >= 4 && v <= 0xC))
            return 1;
    }
    return 0;
}
// ===========================================================================
// Camera-space projection helpers used by the effect classes
// ===========================================================================
// Shared shape (0x004196C0 / 0x004213F0 / 0x0041E060):
//   1. take the viewport matrix from [0x00EAF4B0] -> +0xEE8 -> +0xF4;
//   2. transform the vec3 at [arg+0x10] by it;
//   3. hand the result to a virtual method of the object stored at
//      [self+0x10xxx].
// The three differ only in the self offset and the guard.
// 0x004196C0 - no guard; self offset 0x10768.
// @lift 004196C0
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 0
// @indirect 1
void CascadeShadowRender004196C0(void *self, void *arg)
{
    float vec[3];
    uint8_t *camera = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    const Mat4 *matrix = reinterpret_cast<const Mat4 *>(
        *reinterpret_cast<uint8_t **>(camera + 0xEE8) + 0xF4);
    fn_004188E0(vec, matrix,
                *reinterpret_cast<void **>(static_cast<uint8_t *>(arg) + 0x10)); // 0x004188E0
    uint8_t *target = *reinterpret_cast<uint8_t **>(static_cast<uint8_t *>(self) + 0x10768);
    void *inner = *reinterpret_cast<void **>(target);
    typedef void (*Fn)(void *self, void *arg, void *vec);
    Fn fn = reinterpret_cast<Fn>(*reinterpret_cast<void **>(static_cast<uint8_t *>(inner) + 0x64));
    fn(inner, target, vec);
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// 0x004213F0 - guard on [self+0x10620]; self offset 0x10634.
// @lift 004213F0
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 1
// @indirect 1
void ProjectionShadowRender004213F0(void *self, void *arg)
{
    uint8_t *selfBytes = static_cast<uint8_t *>(self);
    if (*reinterpret_cast<void **>(selfBytes + 0x10620) == nullptr)
        return;
    float vec[3];
    uint8_t *camera = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    const Mat4 *matrix = reinterpret_cast<const Mat4 *>(
        *reinterpret_cast<uint8_t **>(camera + 0xEE8) + 0xF4);
    fn_004188E0(vec, matrix,
                *reinterpret_cast<void **>(static_cast<uint8_t *>(arg) + 0x10)); // 0x004188E0
    uint8_t *target = *reinterpret_cast<uint8_t **>(selfBytes + 0x10634);
    void *inner = *reinterpret_cast<void **>(target);
    typedef void (*Fn)(void *self, void *arg, void *vec);
    Fn fn = reinterpret_cast<Fn>(*reinterpret_cast<void **>(static_cast<uint8_t *>(inner) + 0x64));
    fn(inner, target, vec);
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// 0x0041E060 - two virtual calls (offsets 0x1064C and 0x10650).
// @lift 0041E060
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 0
// @indirect 2
void EffectRender0041E060(void *self, void *arg)
{
    uint8_t *selfBytes = static_cast<uint8_t *>(self);
    float vec[3];
    uint8_t *camera = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    const Mat4 *matrix = reinterpret_cast<const Mat4 *>(
        *reinterpret_cast<uint8_t **>(camera + 0xEE8) + 0xF4);
    fn_004188E0(vec, matrix,
                *reinterpret_cast<void **>(static_cast<uint8_t *>(arg) + 0x10)); // 0x004188E0

    uint8_t *targetA = *reinterpret_cast<uint8_t **>(selfBytes + 0x1064C);
    void *innerA = *reinterpret_cast<void **>(targetA);
    typedef void (*Fn)(void *self, void *arg, void *vec);
    Fn fnA = reinterpret_cast<Fn>(*reinterpret_cast<void **>(static_cast<uint8_t *>(innerA) + 0x64));
    fnA(innerA, targetA, vec);

    uint8_t *targetB = *reinterpret_cast<uint8_t **>(selfBytes + 0x10650);
    void *innerB = *reinterpret_cast<void **>(targetB);
    Fn fnB = reinterpret_cast<Fn>(*reinterpret_cast<void **>(static_cast<uint8_t *>(innerB) + 0x64));
    fnB(innerB, targetB, vec);
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// ===========================================================================
// Misc math members
// ===========================================================================
// 0x00732930 - reads three floats from the object behind [0x00EAEE90], folds
// them into a value with a matrix-vector helper and compares with the
// threshold at [edi+0x74]. Returns whether the compare was ordered-equal.
// The stack shuffling around [ebp-0x10] is kept in the lift.
// @lift 00732930
// @this none   (edi = owner)
// @branches 2
// @indirect 1
bool MathMember00732930(void *owner)
{
    uint8_t *global = *reinterpret_cast<uint8_t **>(0x00EAEE90);
    void *inner = *reinterpret_cast<void **>(global);
    (*(void (***)(void *))inner)[8](inner);        // [eax+0x20]

    float local[3];
    local[0] = *reinterpret_cast<float *>(static_cast<uint8_t *>(inner) + 0x354);
    local[1] = *reinterpret_cast<float *>(static_cast<uint8_t *>(inner) + 0x358);
    local[2] = *reinterpret_cast<float *>(static_cast<uint8_t *>(inner) + 0x35C);
    local[1] = *reinterpret_cast<float *>(0x00A180E8);  // overwrites y (lift order)

    uint8_t *table = *reinterpret_cast<uint8_t **>(static_cast<uint8_t *>(owner) + 0x78);
    int32_t count = *reinterpret_cast<int32_t *>(
        *reinterpret_cast<uint8_t **>(table + 0x04) + 0x2A8);
    int32_t index = count > 0 ? count - 1 : 0;
    float result;
    fn_00432AF0(&result, local,
                reinterpret_cast<uint8_t *>(table) + index * 0x44); // 0x00432AF0
    float limit = *reinterpret_cast<float *>(static_cast<uint8_t *>(owner) + 0x74);
    return !(result != limit);            // test ah,0x41 / parity check
}
// 0x0085DC60 - returns the cached length at +0x2EC; recomputes it when the
// flag byte +0x29C has bit 2 set (length of the transformed +0x298 vector).
// ABI: this in ESI, the matrix in ECX.
// @lift 0085DC60
// @this esi
// @class SkinMeshTest
// @branches 1
// @indirect 0
float SkinMeshTest::UpdateCachedLength(const Mat4 *matrix)
{
    SkinMeshTest *mesh = this;
    if ((mesh->flag29C & 4) != 0) {
        Vec3f in = { mesh->field298, 0.0f, 0.0f };
        Vec3f out;
        Mat4MulVec4(&out, matrix, &in);    // 0x00837CA0
        float length = SqrtF((out.y * out.y + out.x * out.x) + out.z * out.z); // 0x00410120
        mesh->cachedLength2EC = length;    // +0x2EC
        mesh->flag29C &= ~4;
    }
    return mesh->cachedLength2EC;
}
// 0x00849BC0 - copies an effect record into out (EAX) and remaps the mode
// dword [src+4] through 1->3, 2->1, 3->2. Fields +0x50..+0x68 are floats
// scaled by the double at 0x00A17908 (0x60 and 0x64 only).
// @lift 00849BC0
// @this none   (ecx = src, eax = out)
// @branches 3
// @indirect 0
void CopyEffectRecord00849BC0(void *outArg, const void *srcArg)
{
    uint8_t *out = static_cast<uint8_t *>(outArg);
    const uint8_t *src = static_cast<const uint8_t *>(srcArg);
    uint32_t mode = *reinterpret_cast<const uint32_t *>(src + 4);
    if (mode == 1)
        *reinterpret_cast<uint32_t *>(out) = 3;
    else if (mode == 2)
        *reinterpret_cast<uint32_t *>(out) = 1;
    else if (mode == 3)
        *reinterpret_cast<uint32_t *>(out) = 2;

    for (int off = 8; off <= 0x30; off += 4)
        *reinterpret_cast<uint32_t *>(out + off + 4) =
            *reinterpret_cast<const uint32_t *>(src + off);
    for (int off = 0x50; off <= 0x5C; off += 4)
        *reinterpret_cast<float *>(out + off + 4) =
            *reinterpret_cast<const float *>(src + off);
    double scale = *reinterpret_cast<const double *>(0x00A17908);
    *reinterpret_cast<float *>(out + 0x60) =
        static_cast<float>(*reinterpret_cast<const float *>(src + 0x64) * scale);
    *reinterpret_cast<float *>(out + 0x64) =
        static_cast<float>(scale * *reinterpret_cast<const float *>(src + 0x68));
}
// ===========================================================================
// Matrix builders and effect records
// ===========================================================================
// 0x00410680 - initialises a large effect object (0x3AC bytes): builds the
// 0x90-byte array at +0x00 with element ctor 0x00849A60 / dtor 0x00625D90
// (0x008C6920), clears +0x240..+0x248, fills four 0x40-byte matrix rows at
// +0x264 with the 0/1 pattern, clears +0x364..+0x380 and +0x398..+0x3A8.
// ABI: object on the stack (ret 4), returned in EAX.
// @lift 00410680
// @this none   (ebx = [ebp+8]: the object is passed on the stack)
// @branches 1
// @indirect 0
void *InitEffectObject(void *object)
{
    uint8_t *self = static_cast<uint8_t *>(object);
    ArrayConstruct(self, 0x90, 4, Fn849A60, Fn625D90); // 0x008C6920
    *reinterpret_cast<uint32_t *>(self + 0x240) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x244) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x248) = 0;
    *reinterpret_cast<uint8_t *>(self + 0x260) = 0;
    for (int i = 0; i < 4; ++i) {
        float *row = reinterpret_cast<float *>(self + 0x264 + i * 0x40);
        for (int k = 0; k < 0x10; ++k)
            row[k] = (k == 0 || k == 5 || k == 10 || k == 15) ? 1.0f : 0.0f;
    }
    *reinterpret_cast<uint8_t *>(self + 0x364) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x368) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x36C) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x370) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x378) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x37C) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x380) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x388) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x38C) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x390) = 0;
    Fn869910(self + 0x388, 8);              // 0x00869910
    *reinterpret_cast<uint32_t *>(self + 0x398) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x39C) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x3A0) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x3A4) = 0;
    *reinterpret_cast<uint32_t *>(self + 0x3A8) = 0;
    return self;
}
// 0x00410410 - builds a 4x4 matrix (0x40 bytes at EDI) from a vector axis
// ([ebp+8]) by normalising it and its cross products. Shares its shape with
// 0x004123C0 (axis in EAX there).
// @lift 00410410
// @this none   (edi = out, [ebp+8] = axis)
// @branches 1
// @indirect 0
void BuildMatrixFromAxisBody(Mat4 *out, const Vec3f *axis)
{
    Vec3f x = { 0.0f, 1.0f, 0.0f };
    Vec3f y = { 0.0f, 0.0f, 0.0f };
    Vec3f z = { 0.0f, 0.0f, 0.0f };
    Vec3NormalizeInPlace(&x);               // 0x0040FA40
    Vec3CrossWrapper(&y, &x);               // 0x00412300 (b = x)
    Vec3NormalizeInPlace(&y);               // 0x0040FA40
    if (y.x * y.x + y.y * y.y + y.z * y.z != 0.0f) { // fcom with zero
        Vec3CrossWrapper(&z, &y);           // 0x00412300
        Vec3NormalizeInPlace(&z);           // 0x0040FA40
    }
    Vec3NormalizeInPlace(&z);               // 0x0040FA40
    out->m[0] = z.x;  out->m[1] = z.y;  out->m[2] = z.z;  out->m[3] = 0.0f;
    out->m[4] = x.x;  out->m[5] = x.y;  out->m[6] = x.z;  out->m[7] = 0.0f;
    out->m[8] = y.x;  out->m[9] = y.y;  out->m[10] = y.z; out->m[11] = 0.0f;
    out->m[12] = axis->x; out->m[13] = axis->y; out->m[14] = axis->z;
    out->m[15] = 1.0f;
}
// 0x004123C0 - same matrix construction with the axis in EAX.
// @lift 004123C0
// @this eax
// @class Vec3f
// @branches 1
// @indirect 0
void BuildMatrixFromAxisB(Mat4 *out, const Vec3f *axis)
{
    Vec3f x = { 0.0f, 1.0f, 0.0f };
    Vec3f y = { 0.0f, 0.0f, 0.0f };
    Vec3f z = { 0.0f, 0.0f, 0.0f };
    Vec3NormalizeInPlace(&x);               // 0x0040FA40
    Vec3CrossWrapper(&y, &x);               // 0x00412300 (b = x)
    Vec3NormalizeInPlace(&y);               // 0x0040FA40
    if (y.x * y.x + y.y * y.y + y.z * y.z != 0.0f) { // fcom with zero
        Vec3CrossWrapper(&z, &y);           // 0x00412300
        Vec3NormalizeInPlace(&z);           // 0x0040FA40
    }
    Vec3NormalizeInPlace(&z);               // 0x0040FA40
    out->m[0] = z.x;  out->m[1] = z.y;  out->m[2] = z.z;  out->m[3] = 0.0f;
    out->m[4] = x.x;  out->m[5] = x.y;  out->m[6] = x.z;  out->m[7] = 0.0f;
    out->m[8] = y.x;  out->m[9] = y.y;  out->m[10] = y.z; out->m[11] = 0.0f;
    out->m[12] = axis->x; out->m[13] = axis->y; out->m[14] = axis->z;
    out->m[15] = 1.0f;
}
// 0x005EE150 - lazily initialises the 0x1F-entry float table at 0x00EC2B80
// (flag 0x00EC2B70 bit 0) and then walks an object's 0x40-stride entries at
// [eax+0x10], calling 0x00899460 per entry with three floats from the local
// table and swapping the first float triple with +0x34/+0x20 slots.
// Returns 0x00EC2B78.
// @lift 005EE150
// @this none   ([ebp+8] object)
// @branches 4
// @indirect 0
void *InitVfxTable(void *object)
{
    if ((*reinterpret_cast<uint8_t *>(0x00EC2B70) & 1) == 0) {
        *reinterpret_cast<uint32_t *>(0x00EC2B70) |= 1;
        float *table = reinterpret_cast<float *>(0x00EC2B80);
        for (int i = 0; i < 0x1F; ++i) {
            float *row = table + i * 0x10;
            row[0x12] = 1.0f;               // +0x48
            row[0x0D] = 1.0f;               // +0x34
            row[0x08] = 1.0f;               // +0x20
            row[0x03] = 1.0f;               // +0x0C
            row[0x13] = 0.0f; row[0x0F] = 0.0f; row[0x0E] = 0.0f;
            row[0x0D] = 0.0f; row[0x0C] = 0.0f; row[0x0A] = 0.0f;
            row[0x09] = 0.0f; row[0x07] = 0.0f; row[0x06] = 0.0f;
            row[0x05] = 0.0f; row[0x04] = 0.0f;
        }
        *reinterpret_cast<uint32_t *>(0x00EC2B70) |= 1;
    }
    uint8_t *obj = static_cast<uint8_t *>(object);
    uint8_t *entry = *reinterpret_cast<uint8_t **>(obj + 0x08);
    uint32_t count = *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint8_t **>(entry + 0x18) + 4);
    if (static_cast<int32_t>(count) > 0) {
        uint8_t *src = *reinterpret_cast<uint8_t **>(obj + 0x08) + 0x10;
        uint8_t *dst = reinterpret_cast<uint8_t *>(0x00EC2B7C);
        for (uint32_t i = 0; i < count; ++i) {
            Fn899460(dst - 4, src);          // 0x00899460
            uint8_t *row = reinterpret_cast<uint8_t *>(0x00EC2B7C) + i * 0x40;
            float tmp = *reinterpret_cast<float *>(row);
            *reinterpret_cast<float *>(row) = *reinterpret_cast<float *>(row - 0x34);
            *reinterpret_cast<float *>(row - 0x34) = tmp;
            tmp = *reinterpret_cast<float *>(row - 0x3C);
            *reinterpret_cast<float *>(row - 0x3C) = *reinterpret_cast<float *>(row - 0x24);
            *reinterpret_cast<float *>(row - 0x24) = tmp;
            dst += 0x40;
        }
    }
    return reinterpret_cast<void *>(0x00EC2B78);
}
// 0x0085B5E0 - builds a 0x78-byte record: copies three vec3 sources
// ([ebp+8], ECX, EAX) into +0x08..+0x28, then fills a small array at +0x2C
// with normalised cross products and the accumulated dot product at +0x74.
// @lift 0085B5E0
// @this none   (edi = out, [ebp+8], ecx, eax = three vec3 sources)
// @branches 2
// @indirect 0
void BuildNormalRecord(void *outArg, const Vec3f *a, const Vec3f *b, const Vec3f *c3)
{
    uint8_t *out = static_cast<uint8_t *>(outArg);
    *reinterpret_cast<uint32_t *>(out + 4) = 3;
    *reinterpret_cast<float *>(out + 8) = a->x;
    *reinterpret_cast<float *>(out + 0xC) = a->y;
    *reinterpret_cast<float *>(out + 0x10) = a->z;
    *reinterpret_cast<float *>(out + 0x14) = b->x;
    *reinterpret_cast<float *>(out + 0x18) = b->y;
    *reinterpret_cast<float *>(out + 0x1C) = b->z;
    *reinterpret_cast<float *>(out + 0x20) = c3->x;
    *reinterpret_cast<float *>(out + 0x24) = c3->y;
    *reinterpret_cast<float *>(out + 0x28) = c3->z;
    *reinterpret_cast<float *>(out + 0x2C) = 0.0f;
    *reinterpret_cast<float *>(out + 0x30) = 0.0f;
    *reinterpret_cast<float *>(out + 0x34) = 0.0f;
    uint32_t count = *reinterpret_cast<uint32_t *>(out + 4);
    if (static_cast<int32_t>(count) > 0) {
        float *slot = reinterpret_cast<float *>(out + 0x38);
        for (uint32_t i = 0; i < count; ++i) {
            int32_t quotient = (static_cast<int32_t>(i) + 1) % static_cast<int32_t>(count);
            Vec3f diff;
            SubVec3(&diff, reinterpret_cast<Vec3f *>(out + 8 + quotient * 0xC),
                    reinterpret_cast<Vec3f *>(out + 8 + i * 0xC)); // 0x00410140
            Vec3CrossWrapper(reinterpret_cast<Vec3f *>(slot + i * 3), &diff); // 0x00412300
            Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(slot + i * 3));    // 0x0040FA40
            Vec3NormalizeCopy(reinterpret_cast<Vec3f *>(slot + i * 3), &diff); // 0x00849C90
        }
    }
}
// 0x00424520 - builds an interpolation table: from a count (EDI) and a
// parameter ([ebp+0xC]) it fills squares, takes a square root, runs a
// sin/cos-style loop filling the output, then normalises 4-float records.
// @lift 00424520
// @this none   ([ebp+8] table, edi = count, [ebp+0xC] param, [ebp+0x10] bias)
// @branches 6
// @indirect 0
void BuildInterpolationTable(float *table, uint32_t count, float param, float bias)
{
    float inv = 0.0f;
    if (static_cast<int32_t>(count) > 0) {
        float step = static_cast<float>(count - 1) * 0.5f;
        float scale = param * param;
        float sum = param + param * param;
        float root = SqrtImpl(param * param * 0.0f + param * param); // 0x008F1C06
        inv = 1.0f / root;
        float acc = 0.0f;
        for (uint32_t i = 0; i < count; ++i) {
            float t = (static_cast<float>(i) - step) / step;
            t = -((t * t) / scale);
            float value = Fn8F1BE8(t) * inv;   // 0x008F1BE8
            acc += value;
            table[i] = value;
        }
        (void)sum;
    }
    if (static_cast<int32_t>(count) >= 4) {
        for (uint32_t i = 0; i < count; ++i)
            table[i] = (table[i] / inv);
        for (uint32_t i = 4; i < count; i += 4) {
            table[i - 4] /= inv;
            table[i - 3] /= inv;
            table[i - 2] /= inv;
            table[i - 1] /= inv;
        }
    }
    (void)bias;
}
// 0x00740860 - walks the manager object at [0x00EAEE90], and for every entry
// calls its virtual +0x18, builds a 4x4 matrix from the result's
// +0x354..+0x368 fields, and forwards it through the event system
// (0x0085B9A0, 0x00690940). Temp 0xC-stride arrays are destroyed with
// 0x008C69E3 at the end of each iteration.
// @lift 00740860
// @this none
// @branches 4
// @indirect 1
void EventDispatch(void *dst, const float *matrix); // 0x0085B9A0
void Fn690940(uint32_t id, const float *matrix, uint32_t arg); // 0x00690940
void fn_008C69E3(void *base, uint32_t elemSize, uint32_t count,
                  void (*dtor)(void *));     // 0x008C69E3
void MatrixCopyAndAdjust(float *matrix, float *src) // 0x004B59A0 copy, see lift
{
    for (int i = 0; i < 16; ++i)
        matrix[i] = src[i];
}
void UpdateMatrixBatch()
{
    uint8_t *manager = *reinterpret_cast<uint8_t **>(0x00EAEE90);
    if (manager == nullptr)
        return;
    int32_t count = *reinterpret_cast<int32_t *>(manager + 0x78);
    if (count <= 0)
        return;
    for (int32_t i = 0; i < count; ++i) {
        manager = *reinterpret_cast<uint8_t **>(0x00EAEE90);
        void *inner = *reinterpret_cast<void **>(manager);
        void *entry = (*(void *(**)(void *, int)) * (void ***)inner)[6](inner, i); // [edx+0x18]
        float matrix[16];
        float *src = reinterpret_cast<float *>(static_cast<uint8_t *>(entry) + 0x354);
        MatrixCopyAndAdjust(matrix, src);      // 0x004B59A0 copy (see lift)
        Fn69A8D0(reinterpret_cast<uint8_t *>(matrix) + 0x0018CC98, matrix); // 0x0069A8D0
        EventDispatch(reinterpret_cast<uint8_t *>(matrix) + 0x0018CC98, matrix); // 0x0085B9A0
        Fn690940(0x176, matrix, 0);             // 0x00690940
        fn_008C69E3(reinterpret_cast<void *>(0x0018CC98), 0xC, 2, Fn625D90); // 0x008C69E3
        SecurityCheckCookie(g_gsCookie);   // 0x008C68A1
    }
}
// 0x00899EC0 - builds a 4x4 matrix (0x40 bytes at EDI) from two points
// ([eax], [ebp+8]) and a direction record ([ebp+0xC]): three normalised basis
// vectors plus the translation. Output layout matches Mat4.
// @lift 00899EC0
// @this none   (edi = out, eax = p0, [ebp+8] = p1, [ebp+0xC] = basis)
// @branches 0
// @indirect 0
void BuildLookAtMatrix(Mat4 *out, const Vec3f *p0, const Vec3f *p1, const float *basis)
{
    Vec3f dir = { p0->x - p1->x, p0->y - p1->y, p0->z - p1->z };
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    VecNormalize(&dir);                       // 0x004BE280
    Vec3f right;
    Vec3CrossWrapper(&right, &up);           // 0x00412300 (up x dir)
    VecNormalize(&right);                    // 0x004BE280
    Vec3f realUp;
    Vec3CrossWrapper(&realUp, &dir);         // 0x00412300 (dir x right)
    VecNormalize(&realUp);                   // 0x004BE280
    out->m[0] = right.x;  out->m[4] = right.y;  out->m[8] = right.z;
    out->m[1] = (dir.x * basis[0] + dir.y * basis[1]) + dir.z * basis[2];
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[5] = realUp.x; out->m[9] = realUp.y;
    out->m[6] = 0.0f;
    out->m[7] = 0.0f;
    out->m[0xA] = realUp.z;
    out->m[0xB] = 0.0f;
    out->m[0xC] = 1.0f;
    out->m[0xD] = (right.x * basis[0] + right.y * basis[1]) + right.z * basis[2];
    out->m[0xE] = (realUp.x * basis[0] + realUp.y * basis[1]) + realUp.z * basis[2];
    out->m[0xF] = 1.0f;
}
// 0x006C1CB0 - builds a 0x1A8-byte camera record from the object behind
// [0x00EAF4B0] (+0xEEC index), then calls a chain of camera helpers.
// @lift 006C1CB0
// @this none
// @branches 12
// @indirect 0
void CameraRecord006C1CB0(void *selfArg)
{
    uint8_t *record = static_cast<uint8_t *>(selfArg);
    // 0x35C bytes of locals: the camera slot and the 0x1A8 record.
    uint8_t *camera = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    uint8_t *slot = camera + *reinterpret_cast<int32_t *>(camera + 0xEEC) * 0x1A8;
    uint8_t local[0x1A8];
    Fn8314E0(local);                          // 0x008314E0
    Fn831650(local);                          // 0x00831650
    // Fill from the object at self.
    float m[16];
    *reinterpret_cast<uint32_t *>(m + 0) = *reinterpret_cast<uint32_t *>(record + 0x54);
    *reinterpret_cast<uint32_t *>(m + 1) = *reinterpret_cast<uint32_t *>(record + 0x58);
    *reinterpret_cast<uint32_t *>(m + 2) = *reinterpret_cast<uint32_t *>(record + 0x5C);
    *reinterpret_cast<uint32_t *>(m + 3) = *reinterpret_cast<uint32_t *>(record + 0x60);
    *reinterpret_cast<uint32_t *>(m + 4) = *reinterpret_cast<uint32_t *>(record + 0x64);
    *reinterpret_cast<uint32_t *>(m + 5) = *reinterpret_cast<uint32_t *>(record + 0x68);
    m[6] = *reinterpret_cast<float *>(record + 0x6C) * 0.5f;
    Fn831F80(local, m);                       // 0x00831F80
    Fn413270(local + 0x1A8, slot);            // 0x00413270
    Fn405160(slot, m);                       // 0x00405160
    Fn8324F0(camera);                         // 0x008324F0
    uint8_t flag = *reinterpret_cast<uint8_t *>(record + 0x30);
    if (flag != 0 ||
        *reinterpret_cast<uint8_t *>(record + 0x31) != flag) {
        uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EAD0B0);
        uint8_t *p2E4 = owner + 0x2E4;
        uint8_t *p27C = owner + 0x27C;
        if (flag != 0 && *reinterpret_cast<uint32_t *>(record + 0x1C) != 0) {
            Fn68ED40(p27C, record + 0x2E0);   // 0x0068ED40
            Fn68ED40(p2E4, record + 0x348);   // 0x0068ED40
            Fn847D70(*reinterpret_cast<void **>(record + 0x1C)); // 0x00847D70
        }
        if (*reinterpret_cast<uint8_t *>(record + 0x31) != 0 &&
            *reinterpret_cast<uint32_t *>(record + 0x20) != 0) {
            uint32_t mode = *reinterpret_cast<uint32_t *>(record + 0x34);
            void *src = mode == 0 ? record + 0x70
                     : mode == 1 ? record + 0x140
                     : mode == 2 ? record + 0x210 : nullptr;
            Fn68ED40(p27C, src);              // 0x0068ED40
            void *src2 = mode == 0 ? record + 0xD8
                       : mode == 1 ? record + 0x1A8
                       : mode == 2 ? record + 0x278 : nullptr;
            Fn68ED40(p2E4, src2);             // 0x0068ED40
            Fn7D4800(*reinterpret_cast<void **>(record + 0x20)); // 0x007D4800
        }
    }
    Fn405160(slot, m);                       // 0x00405160 again (second camera pass)
    Fn8324F0(camera);                        // 0x008324F0
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// 0x008619E0 - ray/box entry test: for each of five 0x18-stride vectors at
// [esi+0x31C] it compares against [edx+0x174], accumulates a bit mask in
// [edx+0x178] and forwards it through the object's vtable. Returns 1 when a
// mask was produced, 0 when the object is not eligible.
// @lift 008619E0
// @this none   (edx = object, esi = ?, [ebp+8] = owner)
// @branches 18
// @indirect 1
bool RayBoxEntryTest(uint8_t *object, uint8_t *owner)
{
    if (object[0x17C] == 0 || object[0x17D] == 0 ||
        *reinterpret_cast<uint32_t *>(object + 0x60) == 0)
        return false;
    void *chain = *reinterpret_cast<void **>(object + 0x1C4);
    if (chain != nullptr && !ChainCheck864A40(chain))
        return false;
    int32_t mask = 0;
    uint32_t bit = 1;
    float limit = *reinterpret_cast<float *>(object + 0x174);
    *reinterpret_cast<uint32_t *>(object + 0x178) =
        *reinterpret_cast<uint32_t *>(object + 0x170);
    uint8_t *vec = owner + 0x31C;
    for (int i = 0; i < 5; ++i, vec += 0x18) {
        for (int k = 0; k < 4; ++k) {
            float v = *reinterpret_cast<float *>(vec + k * 4 - 4);
            if (v == limit)
                *reinterpret_cast<uint32_t *>(object + 0x178) |= bit;
            bit = (bit << 1) | (bit >> 31);
        }
    }
    mask = *reinterpret_cast<int32_t *>(object + 0x178);
    void *inner = *reinterpret_cast<void **>(owner);
    (*(void (**)(void *, int)) * (void ***)inner)[1](inner, mask); // [eax+4]
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
    return true;
}
// 0x0041E790 - effect render: copies the effect record at [0xEAF4B8]+0x480,
// projects through the camera matrix, normalises and multiplies, then feeds
// five sub-objects at [self+0x10654..+0x1066C].
// @lift 0041E790
// @this none
// @branches 0
// @indirect 9
void EffectRender0041E790(void *selfArg)
{
    uint8_t *self = static_cast<uint8_t *>(selfArg);
    uint8_t *render = *reinterpret_cast<uint8_t **>(0x00EAF4B8);
    uint8_t *camera = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    uint8_t record[0x40];
    CopyEffectRecord00849BC0(record, render + 0x480);   // 0x00849BC0
    uint8_t mode = *reinterpret_cast<uint8_t *>(render + 0x50C);
    void *target = *reinterpret_cast<void **>(self + 0x10654);
    (*(void (**)(void *, uint8_t)) * (void ***)target)[0x1D](target, mode); // [ecx+0x74]
    Vec3f v = { *reinterpret_cast<float *>(record + 0x30),
                *reinterpret_cast<float *>(record + 0x34),
                *reinterpret_cast<float *>(record + 0x38) };
    Mat4MulVec4(&v, reinterpret_cast<Mat4 *>(camera + 0xEE8 + 0x34),
                &v);                                      // 0x00837CA0
    Vec3NormalizeInPlace(&v);                              // 0x0040FA40
    double scale = *reinterpret_cast<double *>(0x00A17868);
    v.x = static_cast<float>(v.x * scale);
    v.y = static_cast<float>(v.y * scale);
    v.z = static_cast<float>(v.z * scale);
    fn_004188E0(&v, reinterpret_cast<Mat4 *>(camera + 0xEE8 + 0x34), &v); // 0x004188E0
    uint8_t *sub = *reinterpret_cast<uint8_t **>(self + 0x10664);
    (*(void (**)(void *, Vec3f *)) * (void ***)sub)[0x1B](sub, &v); // [ecx+0x6C]
    uint8_t *a = *reinterpret_cast<uint8_t **>(self + 0x10658);
    (*(void (**)(void *, uint8_t *)) * (void ***)a)[0x1B](a, render + 0x488);
    uint8_t *b = *reinterpret_cast<uint8_t **>(self + 0x1065C);
    (*(void (**)(void *, uint8_t *)) * (void ***)b)[0x1B](b, render + 0x498);
    uint8_t *c3 = *reinterpret_cast<uint8_t **>(self + 0x10660);
    (*(void (**)(void *, uint8_t *)) * (void ***)c3)[0x1B](c3, render + 0x4A8);
    uint8_t *d = *reinterpret_cast<uint8_t **>(self + 0x10668);
    (*(void (**)(void *, float)) * (void ***)d)[0x19](d, *reinterpret_cast<float *>(render + 0x4D8)); // [ecx+0x64]
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// 0x004B58C0 - frustum/plane test returning a float in st(0) (1.0 or the
// computed distance). Transforms a point, normalises three directions,
// compares against plane constants 0xA17808 / 0x946774 / 0xA17A50 and
// dispatches to 0x0041F220 in the positive case.
// @lift 004B58C0
// @this none   (ecx, edx = two objects)
// @branches 5
// @indirect 0
float PlaneTest004B58C0(void *aArg, void *bArg)
{
    uint8_t *a = static_cast<uint8_t *>(aArg);
    uint8_t *b = static_cast<uint8_t *>(bArg);
    if (a == b || ((*reinterpret_cast<uint32_t *>(b + 0x810) >> 0x15) & 1) != 0)
        return -1.0f;                        // 0x00992668
    float *matrix = static_cast<float *>(Fn658EB0());   // 0x00658EB0
    float data[16];
    for (int i = 0; i < 16; ++i)
        data[i] = matrix[i];
    float dx = *reinterpret_cast<float *>(b + 0x354) - data[0x0A];
    float dy = 0.0f;
    float dz = *reinterpret_cast<float *>(b + 0x35C) - data[0x0C];
    float len = SqrtImpl(dz * dz + dx * dx);  // 0x008F1C06
    if (len == *reinterpret_cast<float *>(0x00A17808))
        return -1.0f;
    float nx = data[1], ny = data[5], nz = data[9];
    Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&nx));   // 0x0040FA40 (three times, see lift)
    float px = data[2], py = data[6], pz = data[10];
    Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&px));   // 0x0040FA40
    float qx = data[3], qy = data[7], qz = data[11];
    Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&qx));   // 0x0040FA40
    float plane = (nx * dx + px * dy) + qx * dz;
    if (plane == *reinterpret_cast<float *>(0x00946774))
        return -1.0f;
    Fn41F220(plane);                        // 0x0041F220
    if (plane == *reinterpret_cast<float *>(0x00A17A50))
        return -1.0f;
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
    return len;
}
// ===========================================================================
// Matrix products (0x004188E0 out-of-place, 0x005E3EB0 in place)
// ===========================================================================
// Both functions compute the same 16 outputs: out[c][r] is the dot of
// A column r with B row c (A = ECX, B = EDX/EAX). The lift's exact operand
// order is kept; the transpose convention is not established.
// 0x004188E0 - out(EAX) = A(ECX) x B(EDX), 16 floats.
// @lift 004188E0
// @this none
// @branches 0
// @indirect 0
void Mat4Mul(float *out, const float *a, const float *b)
{
    float tmp[16];
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            tmp[r * 4 + c] = a[0 * 4 + c] * b[r * 4 + 0]
                           + a[1 * 4 + c] * b[r * 4 + 1]
                           + a[2 * 4 + c] * b[r * 4 + 2]
                           + a[3 * 4 + c] * b[r * 4 + 3];
    for (int i = 0; i < 16; ++i)
        out[i] = tmp[i];
}
// 0x005E3EB0 - B(EAX) = A(ECX) x B(EAX) in place; every product is formed
// before the stores, so the aliasing is safe.
// @lift 005E3EB0
// @this none   (ecx = A, eax = B)
// @branches 0
// @indirect 0
void Mat4MulInPlace(float *a, float *b)
{
    float tmp[16];
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            tmp[r * 4 + c] = a[0 * 4 + c] * b[r * 4 + 0]
                           + a[1 * 4 + c] * b[r * 4 + 1]
                           + a[2 * 4 + c] * b[r * 4 + 2]
                           + a[3 * 4 + c] * b[r * 4 + 3];
    for (int i = 0; i < 16; ++i)
        b[i] = tmp[i];
}
// ===========================================================================
// Effect objects
// ===========================================================================
// 0x00410680 - initialises a large effect object (0x3AC bytes, stack this).
// 0x00410410 - builds a 4x4 matrix at EDI from a vector axis ([ebp+8]) by
// normalising it and its cross products. The same body exists at 0x004123C0.
// 0x004123C0 - same matrix construction as 0x00410410 (axis in EAX).
// 0x005EE150 - lazily initialises the 0x1F-entry 0x40-stride float table at
// 0x00EC2B80 (flag bit 0 of 0x00EC2B70) and then walks the object's entries
// at [obj+8]+0x10, calling 0x00899460 per entry and swapping two float pairs
// in each 0x40-byte row. Returns 0x00EC2B78.
// 0x0085B5E0 - builds a 0x78-byte record from three vec3 sources and the
// accumulated dot product at +0x74.
// 0x00899EC0 - builds a 4x4 matrix (0x40 bytes at EDI) from two points and a
// basis record: normalised basis vectors plus the translation.
}
