// ---------------------------------------------------------------------------
// math_rest2_e.h - B01-math continuation (cont-rest2), part E
//
// 0x0061CEE0 - the largest remaining x87 body after the 0x00513300 giant
// (2,138 lifted lines, 65 call sites / 30 targets, 66 branches, two indirect
// jumps, ret 0x20). Structure-first: the call spine and the phases read so
// far are reconstructed; the x87 algebra is NOT. See the .cpp.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "rest2_common.h"
#include "mkdx/math/math.h"

namespace mkdx {

void RaceCameraUpdate0061CEE0(void *self, void *owner,
                              float a0, float a1, float a2, float a3,
                              float a4, float a5);

// Guest helpers with no established role (named by VA only).
void Fn61EC60(void *self, float arg);            // 0x0061EC60
void Fn8745D0(void *object, void *out, void *in); // 0x008745D0
void Fn8386E0(void *out, void *in);              // 0x008386E0
void Fn838840(void *out, void *in);              // 0x00838840
void Fn838240(void *out, void *in);              // 0x00838240
void Fn874160(void *out, void *in);              // 0x00874160
void Fn6383A0(void *out, void *in);              // 0x006383A0
float Transcendental8F1C0C(double a, double b);  // 0x008F1C0C
float Fn41F220(float v);                          // 0x0041F220
Vec3f *TransformPerspective(Vec3f *out, const Mat4 *m, const Vec3f *v); // 0x00837BC0
void fn_00837340(void *a, void *b);                // 0x00837340
void Mat4MulInPlace(float *a, float *b);          // 0x005E3EB0
void fn_008C69E3(void *dst, uint32_t elemSize, uint32_t count, void *dtor); // 0x008C69E3
void SecurityCheckCookie(uint32_t cookie);        // 0x008C68A1
void ArrayConstruct(void *dst, uint32_t elemSize, uint32_t count,
                    void *ctor, void *dtor);       // 0x008C6920
extern void *g_rendererSingleton;                 // 0x00EAF4B0
extern uint32_t g_gsCookie;                       // 0x00A57ABC

} // namespace mkdx
