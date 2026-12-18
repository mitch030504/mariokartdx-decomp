// vfx9_billboard_frame.cpp - B14-fx continuation 9, group `vfx`.
// 004BED50: selector-driven billboard frame build.
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004BED50 vfx_billboard_frame_45   [reconstructed]
// Mixed-ABI helper with two selectors:
//  - ECX == 0: build a 4x4 matrix from the EAX axis vector and the [ebp+0x10]
//    vector, run it through 00899530 with [ebp+0xC], query 00899460 and copy
//    the matrix into out+0x90;
//  - ECX == 1: the same three matrix calls, then out+0x90 gets its fourth
//    column (+0x30..+0x3C) written from the [ebp+0x14] vector and 1.0;
//  - any other selector returns immediately.
// The stack matrix is initialised to the identity in both paths (the original
// fills two distinct frame slots; here one local).
// Stack ABI (ret 0x50): [ebp+8] = out matrix, [ebp+0xC] = first vec4,
// [ebp+0x10] = second vec4, [ebp+0x14] = third vec4, [ebp+0x18] = scratch
// written by 00899460. EAX = axis vec3 source, ECX = selector.
// The matrix helpers take the matrix in EAX and the three floats on the
// stack (memory order x, y, z), written as ordinary leading arguments here.
// @lift 004BED50
// @this esi   (esi = the [ebp+0x14] vec4)
// @class VfxVec4
// @branches 2
// @indirect 0
void vfx_billboard_frame_004BED50(float *out, const VfxVec4 *a,
                                  const VfxVec4 *b, VfxVec4 *cvec,
                                  uint32_t selector /* ECX */,
                                  const float *axis /* EAX */)
{
    float m[16] = {1.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 1.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 1.0f};

    if (selector == 0) {
        uint32_t query_out = 0;
        guest::vfx__helper_00899280(m, axis[0], axis[1], axis[2]);
        guest::vfx_type_update_008991A0(m, b->x, b->y, b->z);
        uint32_t ret = guest::vfx__helper_00899530(a, m);
        // EDX = &query_out; stack: ret, ret
        guest::geometry_query_leaf(&query_out, ret, ret);
        // The vec4 is stored into the translation column before the copy.
        m[12] = cvec->x;
        m[13] = cvec->y;
        m[14] = cvec->z;
        m[15] = cvec->w;
        for (int i = 0; i < 16; ++i)
            out[0x90 / 4 + i] = m[i];
    } else if (selector == 1) {
        guest::vfx__helper_00899280(m, axis[0], axis[1], axis[2]);
        guest::vfx_type_update_008991A0(m, b->x, b->y, b->z);
        guest::vfx__helper_00899530(a, m);
        out[(0x90 + 0x30) / 4] = cvec->x;                         // +0x30
        out[(0x90 + 0x34) / 4] = cvec->y;                         // +0x34
        out[(0x90 + 0x38) / 4] = cvec->z;                         // +0x38
        out[(0x90 + 0x3C) / 4] = 1.0f;                            // +0x3C
    }
}
}
