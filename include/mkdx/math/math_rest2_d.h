// ---------------------------------------------------------------------------
// math_rest2_d.h - B01-math continuation (cont-rest2), part D
//
// 0x004165D0 - a second large effect/camera render entry (ret 4, owner at
// [ebp+8]). Reconstructed at block level: the four collection walks and the
// ordered dispatch sequence are preserved; the per-record x87 algebra is
// summarised by the fields it reads. No RTTI in the lift.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "rest2_common.h"

namespace mkdx {

// One virtual dispatch of the post-walk sequence (see math_rest2_c.h for the
// same shape).
struct EffectPass2 {
    uint32_t objectOffset;
    uint32_t slot;
};

void EffectCameraUpdate004165D0(void *self);   // 0x004165D0

// Stub: direct callee, body outside this slice.
void EffectMatrixBuild00410580(float *out);    // 0x00410580

// Already reconstructed elsewhere in the batch / CRT:
void Mat4Mul(float *out, const float *a, const float *b); // 0x004188E0
float CosImpl(float x);                       // 0x008F1C00
void StackProbe(uint32_t size);               // 0x008C70A0  __chkstk
void ArrayConstruct(void *dst, uint32_t elemSize, uint32_t count,
                    void *ctor, void *dtor);  // 0x008C6920
void fn_008C69E3(void *dst, uint32_t elemSize, uint32_t count,
                 void *dtor);               // 0x008C69E3
void SecurityCheckCookie(uint32_t cookie);    // 0x008C68A1

extern void *g_worldSingleton;      // 0x00EAF4B8
extern uint32_t g_gsCookie;         // 0x00A57ABC

} // namespace mkdx
