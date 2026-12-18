// vfx10_curve_frame.cpp - B14-fx continuation 10, group `vfx`.
// 005DBAE0: selector-driven billboard frame build for the curve-quad owner.
#include "mkdx/fx/vfx10.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005DBAE0 vfx_curve_billboard_frame   [reconstructed]
// ECX = owner, EAX = out (two vec2 zeros followed by a vec4 and its
// normalized vec3). The selector is `owner->field_4C * 4 + owner->field_3C`
// and indexes the 6-entry jump table at 0x5DBBD0 (read from the image):
//   [0]=g_5DBB02 [1]=g_5DBB68 [2]=g_5DBBC8 [3]=g_5DBBC8 [4]=g_5DBB2E [5]=g_5DBB94
// so selectors 2 and 3 return without writing. Selectors 0/1 copy the vec4 at
// owner+0x50; selectors 4/5 fetch it from 004D4490(&owner->block_60, 0.0f).
// Every active path then normalizes the three floats at out+2 with
// 004BE280 (vec3_normalize, vector pointer in ESI, returns it in EAX).
// @lift 005DBAE0
// @this ecx   (owner; out travels in EAX)
// @class VfxCurveQuadOwner
// @delegatedGlobals 0x5DBB02 0x5DBB2E 0x5DBB68 0x5DBB94 0x5DBBC8 0x5DBBD0
//   (jump-table targets and the table itself: code labels, reached only through
//   the table, never referenced by name in C)
// @branches 6
// @indirect 0   (the jump-table dispatch_jmp is not counted by the checker)
void vfx_curve_billboard_frame(VfxCurveQuadOwner *owner, float *out)
{
    uint32_t sel = owner->field_4C * 4 + owner->field_3C;  // +0x4C +0x3C
    switch (sel) {
    case 0:
    case 1:
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = owner->vec_50[0];  // +0x50
        out[3] = owner->vec_50[1];  // +0x54
        out[4] = owner->vec_50[2];  // +0x58
        out[5] = owner->vec_50[3];  // +0x5C
        guest::vec3_normalize(out + 2);
        break;
    case 4:
    case 5: {
        out[0] = 0.0f;
        out[1] = 0.0f;
        // ECX = &owner->block_60, stack argument 0.0f; the helper returns a
        // pointer to the four floats (EAX is read as a vec4 afterwards).
        const VfxVec4 *v = static_cast<const VfxVec4 *>(
            guest::render_object_helper_004D4490(&owner->block_60, 0.0f));
        out[2] = v->x;
        out[3] = v->y;
        out[4] = v->z;
        out[5] = v->w;
        guest::vec3_normalize(out + 2);
        break;
    }
    default:  // selectors 2 and 3
        break;
    }
}
}
