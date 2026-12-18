// ---------------------------------------------------------------------------
// math_rest_f.h - remaining math batch, part F
//
// 0x0041C0D0 reuses the queue layout of math_rest_e.h (EffectQueue,
// EffectRecord, EffectCamera, EffectRenderRoot). This header adds only the
// globals and helper declarations it needs beyond that.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/math_rest_e.h"

namespace mkdx {

// ===== external helpers (VA in the comment) ================================

float CosImpl(float x);                               // 0x008F1C00  x87 cosine
void EffectTruncate0040F3E0(float value, uint32_t a, uint32_t b, uint32_t c); // 0x0040F3E0
void Fn847640(void);                                  // 0x00847640
void SecurityCheckCookie(uint32_t cookie);            // 0x008C68A1

// ===== globals and constants ==============================================

extern uint32_t g_stackCookie;      // 0x00A57ABC  __security_cookie
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
extern void *g_objEAF49C;           // 0x00EAF49C  render-state object (G_PRENDERSTATE)
extern void *g_d3dRegistryA8;       // 0x00EABAA8  D3D10 resource/effect registry (LIKELY)
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x04, +0x08)

extern const double g_cosScaleA177D8; // 0x00A177D8  cosine angle scale
extern const double g_cosScaleA17908; // 0x00A17908  cosine angle scale

} // namespace mkdx
