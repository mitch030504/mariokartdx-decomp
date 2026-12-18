// ---------------------------------------------------------------------------
// math_cont_a.h - continuation of the math group, part A
//
// Small scalar/vector/matrix helpers and the first two effect render members.
// The classes here are minimal overlays: only the offsets the reconstructed
// functions actually touch are declared, with the role recovered from the
// lift (CONFIRMED when a store/load proves it, LIKELY otherwise).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// The process-wide math singleton at [0x00EAF4B0] as seen by 0x0040F600:
// an array of 0x1A8-byte entries indexed by +0xEEC, a 4x4 basis at +0x350,
// a dirty flag at +0x4E4 and a few derived scalars at +0x378..+0x380.
struct MathSubsystem {
    uint8_t pad000[0x350];
    float m350;                 // +0x350  first row of the stored basis
    float m354;                 // +0x354
    float m358;                 // +0x358
    float m35C;                 // +0x35C  second row
    float m360;                 // +0x360
    float m364;                 // +0x364
    float m368;                 // +0x368  third row
    float m36C;                 // +0x36C
    float m370;                 // +0x370
    uint8_t pad374[0x04];
    float m378;                 // +0x378  handed to the update below
    float m37C;                 // +0x37C
    float m380;                 // +0x380
    uint8_t pad384[0x160];
    uint8_t flag4E4;            // +0x4E4
    uint8_t pad4E5[0xA07];
    uint32_t entryCountEEC;     // +0xEEC  entry count, stride 0x1A8
};

// The car object of 0x0067C0D0 (EDI). It caches a 3-float direction at
// +0xE4, a state at +0x17C, a clamped value at +0x188 and counters around
// +0x18C..+0x194, with a mode selector at +0x1C0.
struct PlayerCarState {
    uint8_t pad00[0xE4];
    float dirX;                 // +0xE4
    float dirY;                 // +0xE8
    float dirZ;                 // +0xEC
    uint8_t padF0[0x8C];
    int32_t state17C;           // +0x17C
    uint8_t pad180[0x08];
    int32_t accum188;          // +0x188
    int32_t field18C;          // +0x18C
    int32_t field190;          // +0x190
    uint8_t flag194;           // +0x194
    uint8_t pad195[0x2B];
    int32_t mode1C0;           // +0x1C0
};

// Cross-group helpers (VA in the comment).
void ScaleVec3(Vec3f *out, const Vec3f *v, float s);     // 0x0040F960
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x00410140
float Fn8F1C0C();                                       // 0x008F1C0C
void Fn405D10(int32_t mode, void *owner, float a, float b, float c, float d); // 0x00405D10
void Fn849D50(float *out, const float *matrix, const float *v); // 0x00849D50
void SecurityCheckCookie(uint32_t cookie);              // 0x008C68A1
extern uint32_t g_gsCookie;                             // 0x00A57ABC

// Functions reconstructed in this part.
void Vec3ToHomogeneous(Vec3f *v, float *outMatrix);     // 0x008379F0
void Vec3TransformPerspective(Vec3f *out, const float *matrix, const Vec3f *v); // 0x00837BC0
void MatrixProduct4x4EDX(float *out, const float *a, const float *b); // 0x00899460
void RotationXMatrix00898D80(float angle, float *out); // 0x00898D80
void RotationYMatrix00898E30(float angle, float *out); // 0x00898E30
void RotationZMatrix00898EE0(float angle, float *out); // 0x00898EE0
void CarFrameOrthonormalBuild(float *out, const float *in); // 0x00882320
void PlayerCarUpdate(PlayerCarState *car, const Vec3f *v); // 0x0067C0D0
void MathSubsystemUpdate(void *owner);                  // 0x0040F600
void EffectLensFlareRender0041F4E0(void *self, void *arg); // 0x0041F4E0
void EffectWaterRippleRender00426D50(void *self, void *arg); // 0x00426D50

} // namespace mkdx
