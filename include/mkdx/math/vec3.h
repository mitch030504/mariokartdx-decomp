// ---------------------------------------------------------------------------
// vec3.h - 3-component vector helpers (group vec3, 7 functions)
//
// Vec3f is the corpus mkdx_vec3f (0xC bytes, x/y/z at +0x00/+0x04/+0x08).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

struct Vec3f {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
};

struct Vec4f {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
    float w;    // +0x0C
};

struct Vec2f {
    float x;
    float y;
};

// 0x14-byte record table row + 0x18-byte record filled by BuildGridRecord.
struct GridSource {
    uint8_t pad00[0x18];
    float field18;      // +0x18 float multiplied by the rounded dimension
};

struct GridRecord {
    int32_t count;      // +0x00
    int32_t countSq;    // +0x04
    int32_t level;      // +0x08
    int32_t levelSq;    // +0x0C
    int32_t pad10;      // +0x10 (untouched)
    int32_t strideA;    // +0x14
    int32_t strideB;    // +0x18
    int32_t strideBSq;  // +0x1C
};

// Object holding the transform whose matrix is reached through +0xCC.
class CollisionSource {
public:
    bool SphereContains(const Vec3f *point, float radius); // 0x006685A0

    void *transformOwner;   // +0xCC
};

// ---------------------------------------------------------------------------
// Cross-group math helpers (VA in the comment; bodies outside this group)
// ---------------------------------------------------------------------------
void ScaleVec3(Vec3f *out, const Vec3f *v, float s);   // 0x0040F960
void AddVec3(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x0040F9C0
float SqrtF(float f);                                 // 0x00410120
void TransformVec3(Vec3f *out, const Vec3f *src, const float *matrix); // 0x00837BC0
int32_t FloatToInt(float f);                           // 0x008F1A20
float AcosX87(float f);                                // 0x008F1BD6
int32_t CostumeRowIndex(int index);                    // 0x007865E0

// .rdata function pointers used by the SSE angle helper (LIKELY roles).
extern float (*g_sqrtFn)(float);   // 0x00A58AC4
extern float (*g_acosFn)(float);   // 0x00A58AB0

constexpr float kPi = 3.1415927410125732f;   // 0x0099A784
constexpr float kNegOne = -1.0f;             // 0x00992668

// ---------------------------------------------------------------------------
// Functions of this group
// ---------------------------------------------------------------------------
bool Vec3IsZero(const Vec3f *v);                       // 0x004315A0
void BuildGridRecord(int dimA, int dimB, GridRecord *out); // 0x005E6580
Vec3f *Vec3Blend(Vec3f *out, const Vec3f *v, float t); // 0x00849D80
float Vec3AngleBetween(const Vec3f *a, const Vec3f *b); // 0x00849DD0
float Vec3AngleBetweenSse(const Vec3f *a, const Vec3f *b); // 0x008D8360
void MapViewportPoint(Vec2f *out, const Vec3f *src);   // 0x0076D2D0

} // namespace mkdx
