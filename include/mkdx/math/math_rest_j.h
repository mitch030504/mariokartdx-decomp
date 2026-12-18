// ---------------------------------------------------------------------------
// math_rest_j.h - remaining math batch, part J
//
// 0x00831860: camera basis/matrix update. Owner at [ebp+8] (EBX), ret 4.
// It repairs NaNs in three 3-float triples, orthogonalises them, then fills
// the global camera matrix block at 0x00EC2148 and copies two 4x4 matrices
// back into the owner (+0x34 and +0x74).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// The owner of 0x00831860 ([ebp+8], EBX).
struct CameraState {
    float dir00;          // +0x00  first triple
    float dir04;          // +0x04
    float dir08;          // +0x08
    float up0C;           // +0x0C  second triple
    float up10;           // +0x10
    float up14;           // +0x14
    float side18;         // +0x18  third triple
    float side1C;         // +0x1C
    float side20;         // +0x20
    uint8_t pad24[0x10];
    float mat34[16];      // +0x34  copy destination
    uint8_t pad74unused[0x00];
    float mat74[16];      // +0x74  copy destination
};

// ===== external helpers (VA in the comment) ================================

bool Fn831490(float *out, const Vec3f *vector);        // 0x00831490  boolean + out vector
void Fn838840(void *table, uint32_t index);            // 0x00838840
void Fn838440(float *out, const float *a, const float *b); // 0x00838440
void Fn837340(void *out = nullptr);                   // 0x00837340  fills a 3-float vector
void SecurityCheckCookie(uint32_t cookie);            // 0x008C68A1

// ===== globals and constants ==============================================

extern uint32_t g_stackCookie;        // 0x00A57ABC  __security_cookie
extern const float g_cameraConst992698; // 0x00992698  y component written on NaN repair
extern const double g_cameraScaleA17CD8; // 0x00A17CD8
extern const double g_cameraLimitA17F30; // 0x00A17F30
extern const double g_cameraLimitA180A8; // 0x00A180A8
extern const float g_cameraScaleEAF470; // 0x00EAF470
extern const float g_cameraScaleEAF478; // 0x00EAF478
extern float g_cameraMatrix[0x2F];    // 0x00EC2148  global matrix block (elements up to +0xB8)
extern int32_t g_cameraIndexA5C810;   // 0x00A5C810  clamped to [0,8)
extern float g_cameraWeightA5C814;    // 0x00A5C814

} // namespace mkdx
