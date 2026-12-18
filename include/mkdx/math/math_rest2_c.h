// ---------------------------------------------------------------------------
// math_rest2_c.h - B01-math continuation (cont-rest2), part C
//
// 0x0041B3C0 - a large effect render entry. The owner object arrives as the
// only stack argument (ret 4); no register holds it, so @this none and the
// body works through byte offsets.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "rest2_common.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// One virtual dispatch of the post-loop sequence: the object pointer lives at
// self + objectOffset, `slot` is the byte offset of the method in its vtable.
// Only objects and slots are tabulated; the pushed argument words of each
// site are not reconstructed (see the .cpp).
struct EffectPass {
    uint32_t objectOffset;
    uint32_t slot;
};

// 0x0041B3C0 - effect render entry (block level).
void EffectRender0041B3C0(void *self);

// Guest helpers called directly by 0x0041B3C0 (stubs: not in this slice).
void EffectVecSetup00418890(void *vec);       // 0x00418890
void *EffectMatrixFetch0041D980(float *out);  // 0x0041D980
void EffectTruncate0040F3E0(void);            // 0x0040F3E0

// Already reconstructed elsewhere in the batch:
Vec4f *Vec3NormalizeRec4(Vec4f *v);           // 0x004187F0
void Mat4Mul(float *out, const float *a, const float *b); // 0x004188E0
void SecurityCheckCookie(uint32_t cookie);    // 0x008C68A1
void ArrayConstruct(void *dst, uint32_t elemSize, uint32_t count,
                    void *ctor, void *dtor);  // 0x008C6920
void fn_008C69E3(void *dst, uint32_t elemSize, uint32_t count,
                 void *dtor);               // 0x008C69E3

extern void *g_rendererSingleton;   // 0x00EAF4B0
extern void *g_objEAF49C;           // 0x00EAF49C
extern void *g_objEC29C0;           // 0x00EC29C0
extern void *g_worldSingleton;      // 0x00EAF4B8
extern uint32_t g_gsCookie;         // 0x00A57ABC

} // namespace mkdx
