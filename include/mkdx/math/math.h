// ---------------------------------------------------------------------------
// math.h - math family helpers (group math, 95 functions)
//
// Shared vector/matrix primitives. Vec3f comes from vec3.h (corpus
// mkdx_vec3f). Functions are declared as they are reconstructed; the VA is
// in the comment and in MAPPING.tsv.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "vec3.h"
#include "runtime_support.h"

namespace mkdx {

// 4x4 float matrix, row-major, translation in the last row (+0x30..+0x38).
struct Mat4 {
    float m[16];        // +0x00..+0x40
};

// x87 transcendental imports (IAT thunks, see 00415570 / 00415590).
float CosImpl(float x);          // 0x008F1C00
float SinImpl(float x);          // 0x008F1BFA
float SqrtImpl(float x);         // 0x008F1C06
float FloorImpl(float x);        // 0x0094341C (jumped to by 008F1BEE)
uint16_t FpuGetControlWord();     // fnstcw
void FpuSetControlWord(uint16_t cw); // fldcw
void fn_00432AF0(float *out, const float *v, void *record); // 0x00432AF0

// Object owning the cached length recomputed by 0x0085DC60 (clSkinMeshTest
// per the partition; only the fields the function touches are modelled).
class SkinMeshTest {
public:
    float UpdateCachedLength(const Mat4 *matrix);  // 0x0085DC60

    uint8_t pad00[0x298];
    float field298;              // +0x298
    uint8_t flag29C;             // +0x29C  bit 2: cached length is stale
    uint8_t pad29D[0x4F];
    float cachedLength2EC;       // +0x2EC
};

// ---------------------------------------------------------------------------
// Function declarations (VA in the comment)
// ---------------------------------------------------------------------------
float SqrtF(float f);                                    // 0x00410120
void ScaleVec3(Vec3f *out, const Vec3f *v, float s);     // 0x0040F960
void AddVec3(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x0040F9C0
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x00410140
float Vec3Length(const Vec3f *v);                        // 0x0040FA00
void Vec3NormalizeInPlace(Vec3f *v);                     // 0x0040FA40
Vec3f *Vec3NormalizeCopy(Vec3f *out, const Vec3f *src);  // 0x00849C90
Vec3f *Vec3NormalizeRec(Vec3f *v);                       // 0x004BE280
Vec4f *Vec3NormalizeRec4(Vec4f *v);                      // 0x004187F0
Vec3f *Vec3NormalizeElem(Vec3f *v);                      // 0x00433D40
void Vec3CrossOut(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x004122B0
Vec3f *Vec3CrossWrapper(Vec3f *out, const Vec3f *a);     // 0x00412300
void Vec3AddOut(Vec3f *out, const Vec3f *v);             // 0x004BE410
void Vec3ScaledAccumulate(Vec3f *out, const Vec3f *v, float s); // 0x004BE460
Vec3f *Vec3NegateOut(Vec3f *out, const Vec3f *v);        // 0x0061EE60
void Mat4MulVec4(Vec3f *out, const Mat4 *m, const Vec3f *v); // 0x00837CA0
float Mat4RotX(Mat4 *out, float angle);                  // 0x00837FE0
float Mat4RotY(Mat4 *out, float angle);                  // 0x00838050
float Mat4RotZ(Mat4 *out, float angle);                  // 0x008380C0
void Mat4Mul(Mat4 *out, const Mat4 *a, const Mat4 *b);   // 0x004188E0
uint8_t FloatToUint8(float v);                           // 0x005D7DE0
void Mat4IdentityCopy(Mat4 *out, const Mat4 *src);       // 0x004BEA80
void CopyVec3FromNested(Vec3f *out, const void *owner);  // 0x00430150
Vec3f *ScaleVec3InPlace(Vec3f *v, float s);              // 0x00433D20
bool ChainCheck864A40(void *object);                     // 0x00864A40
float CosX87(float x);                                  // 0x00415570
float SinX87(float x);                                  // 0x00415590
double FloorThunk(double x);                            // 0x008F1BEE
int32_t ClassifyB5CD0(int16_t value);                    // 0x004B5CD0
void CascadeShadowRender004196C0(void *self, void *arg); // 0x004196C0
void ProjectionShadowRender004213F0(void *self, void *arg); // 0x004213F0
void EffectRender0041E060(void *self, void *arg);        // 0x0041E060
bool MathMember00732930(void *self);                     // 0x00732930
void CopyEffectRecord00849BC0(void *out, const void *src); // 0x00849BC0

} // namespace mkdx
