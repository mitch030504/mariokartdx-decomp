// vfx13_matrix_source.cpp - B14-fx continuation 13, group `vfx`.
// 005DAA70 vfx_hash_table_register: composes the render matrix of one effect
// record into the output ESI from the source fields at [ebp+8].
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005DAA70 vfx_matrix_compose_005DAA70   [reconstructed]
// EBX = source ([ebp+8]), ESI = output (a live-in register, not a stack
// argument); ret with no immediate, so the caller owns the argument. The x87
// stack carries (top first) 1.0 and 0.0 through the body; they are written as
// the literals below.
//
// 1. when source+0x40 is 0, fill the output's +0x10..0x1C from source+0x44:
//    0 -> (0,0,1,1), 1 -> (1,0,0,1), other -> (0,1,0,1);
// 2. when source+0x6C is 0 copy source+0x70..0x7C to out+0x30..0x3C; when it is
//    1 the values come from 004D4490(source+0x80, float, &[ebp-0x1C]);
// 3. out+0x40..0x4C is source+0x8C..0x98 (or 004D4490(source+0x9C, ...) when
//    source+0x88 is 1), scaled by the double at 0xA17908;
// 4. out+0x20..0x2C from source+0x50/+0x54..0x60 or 004D4490(source+0x64,...);
// 5. a 4x4 matrix is built at [ebp-0x5C..-0x20], passed to 008991A0, and the
//    out+0x10..0x18 vector is transformed by it (+0x1C = 1.0);
// 6. the same blocks run again when source+0x40 is 1 and when it is 2;
// 7. out+0x64..0x70 = 0.0 x4 and out+0x74 = 1.0.
// @lift 005DAA70
// @this ebx   (ebx = [ebp+8]; ESI is the output and is live-in)
// @class VfxMatrixSource
// @branches 20
// @indirect 0
void vfx_matrix_compose_005DAA70(VfxMatrixSource *source,
                                 VfxRenderMatrixOut *out)
{
    // ---- 005DAA7E: the +0x40 switch -------------------------------------
    if (source->kind_40 == 0) {                                     // +0x40
        uint32_t mode = source->mode_44;                           // +0x44
        if (mode == 0) {
            out->vec0_10[0] = 0.0f;
            out->vec0_10[1] = 0.0f;
            out->vec0_10[2] = 1.0f;
            out->vec0_10[3] = 1.0f;
        } else if (mode == 1) {
            out->vec0_10[0] = 1.0f;
            out->vec0_10[1] = 0.0f;
            out->vec0_10[2] = 0.0f;
            out->vec0_10[3] = 1.0f;
        } else {
            out->vec0_10[0] = 0.0f;
            out->vec0_10[1] = 1.0f;
            out->vec0_10[2] = 0.0f;
            out->vec0_10[3] = 1.0f;
        }

        // 005DAAEB: the +0x6C state selects the out+0x30 row.
        if (source->state_6C == 0) {
            out->vec2_30[0] = source->vecD_70[0];                   // +0x70
            out->vec2_30[1] = source->vecD_70[1];                   // +0x74
            out->vec2_30[2] = source->vecD_70[2];                   // +0x78
            out->vec2_30[3] = source->vecD_70[3];                   // +0x7C
        }
        if (source->state_6C == 1) {
            uint32_t scratch[4];
            guest::render_object_helper_004D4490(&source->vecE_80, 1.0f,
                                                 scratch);         // +0x80
            out->vec2_30[0] = scratch[0];
            out->vec2_30[1] = scratch[1];
            out->vec2_30[2] = scratch[2];
            out->vec2_30[3] = scratch[3];
        }
    }

    // ---- 005DAB3E: the +0x88 state selects the out+0x40 row -------------
    double scale = *reinterpret_cast<double *>(&g_A17908);         // 0xA17908
    if (source->state_88 == 0) {                                    // +0x88
        out->vec3_40[0] = source->vecF_8C[0];                       // +0x8C
        out->vec3_40[1] = source->vecF_8C[1];                       // +0x90
        out->vec3_40[2] = source->vecF_8C[2];                       // +0x94
        out->vec3_40[3] = source->vecF_8C[3];                       // +0x98
        for (int i = 0; i < 3; ++i)
            out->vec3_40[i] = static_cast<float>(out->vec3_40[i] * scale);
    }
    if (source->state_88 == 1) {                                    // +0x88
        uint32_t scratch[4];
        guest::render_object_helper_004D4490(&source->vecG_9C, 0.0f,
                                             scratch);             // +0x9C
        for (int i = 0; i < 4; ++i)
            out->vec3_40[i] = static_cast<float>(scratch[i] * scale);
    }

    // ---- 005DAC4E: the +0x50 state selects the out+0x20 row -------------
    if (source->vecA_48 != 0) {                                     // +0x48
        if (source->sel_50 == 0) {                                  // +0x50
            out->vec1_20[0] = source->vecB_54[0];                   // +0x54
            out->vec1_20[1] = source->vecB_54[1];                   // +0x58
            out->vec1_20[2] = source->vecB_54[2];                   // +0x5C
            out->vec1_20[3] = source->vecB_54[3];                   // +0x60
        }
        if (source->sel_50 == 1) {
            uint32_t scratch[4];
            guest::render_object_helper_004D4490(&source->vecC_64, 1.0f,
                                                 scratch);         // +0x64
            out->vec1_20[0] = scratch[0];
            out->vec1_20[1] = scratch[1];
            out->vec1_20[2] = scratch[2];
            out->vec1_20[3] = scratch[3];
        }
    }

    // ---- 005DACA4: the 4x4 matrix and the vector transform --------------
    float basis[16];                                               // [ebp-0x5C..-0x20]
    basis[0] = 1.0f;
    basis[1] = 1.0f;
    basis[2] = 1.0f;
    basis[3] = 1.0f;
    basis[4] = 1.0f;
    basis[5] = 1.0f;
    basis[6] = 1.0f;
    basis[7] = 1.0f;
    basis[8] = 1.0f;
    basis[9] = 1.0f;
    basis[10] = 1.0f;
    basis[11] = 1.0f;
    basis[12] = 0.0f;
    basis[13] = 0.0f;
    basis[14] = 0.0f;
    basis[15] = 0.0f;
    guest::vfx_type_update_008991A0(basis);

    // 005DACF3: out+0x10..0x18 = basis * out+0x10..0x18, then +0x1C = 1.
    float x = out->vec0_10[0];
    float y = out->vec0_10[1];
    float z = out->vec0_10[2];
    out->vec0_10[0] = basis[0] * x + basis[4] * y + basis[8] * z;
    out->vec0_10[1] = basis[1] * x + basis[5] * y + basis[9] * z;
    out->vec0_10[2] = basis[2] * x + basis[6] * y + basis[10] * z;
    out->vec0_10[3] = 1.0f;

    // ---- 005DAD5F: the same two rows again for kind 1 and kind 2 --------
    if (source->kind_40 == 1) {                                     // +0x40
        if (source->state_6C == 0) {
            out->vec2_30[0] = source->vecD_70[0];                   // +0x70
            out->vec2_30[1] = source->vecD_70[1];                   // +0x74
            out->vec2_30[2] = source->vecD_70[2];                   // +0x78
            out->vec2_30[3] = source->vecD_70[3];                   // +0x7C
        }
        if (source->state_6C == 1) {
            uint32_t scratch[4];
            guest::render_object_helper_004D4490(&source->vecE_80, 0.0f,
                                                 scratch);         // +0x80
            out->vec2_30[0] = scratch[0];
            out->vec2_30[1] = scratch[1];
            out->vec2_30[2] = scratch[2];
            out->vec2_30[3] = scratch[3];
        }
        if (source->vecA_48 != 0) {                                 // +0x48
            if (source->sel_50 == 0) {                              // +0x50
                out->vec1_20[0] = source->vecB_54[0];               // +0x54
                out->vec1_20[1] = source->vecB_54[1];               // +0x58
                out->vec1_20[2] = source->vecB_54[2];               // +0x5C
                out->vec1_20[3] = source->vecB_54[3];               // +0x60
            }
            if (source->sel_50 == 1) {
                uint32_t scratch[4];
                guest::render_object_helper_004D4490(&source->vecC_64, 1.0f,
                                                     scratch);     // +0x64
                out->vec1_20[0] = scratch[0];
                out->vec1_20[1] = scratch[1];
                out->vec1_20[2] = scratch[2];
                out->vec1_20[3] = scratch[3];
            }
        }
    }

    if (source->kind_40 == 2) {                                     // +0x40
        if (source->state_6C == 0) {
            out->vec2_30[0] = source->vecD_70[0];                   // +0x70
            out->vec2_30[1] = source->vecD_70[1];                   // +0x74
            out->vec2_30[2] = source->vecD_70[2];                   // +0x78
            out->vec2_30[3] = source->vecD_70[3];                   // +0x7C
        }
        if (source->state_6C == 1) {
            uint32_t scratch[4];
            guest::render_object_helper_004D4490(&source->vecE_80, 0.0f,
                                                 scratch);         // +0x80
            out->vec2_30[0] = scratch[0];
            out->vec2_30[1] = scratch[1];
            out->vec2_30[2] = scratch[2];
            out->vec2_30[3] = scratch[3];
        }
        if (source->vecA_48 != 0) {                                 // +0x48
            if (source->sel_50 == 0) {                              // +0x50
                out->vec1_20[0] = source->vecB_54[0];               // +0x54
                out->vec1_20[1] = source->vecB_54[1];               // +0x58
                out->vec1_20[2] = source->vecB_54[2];               // +0x5C
                out->vec1_20[3] = source->vecB_54[3];               // +0x60
            }
            if (source->sel_50 == 1) {
                uint32_t scratch[4];
                guest::render_object_helper_004D4490(&source->vecC_64, 1.0f,
                                                     scratch);     // +0x64
                out->vec1_20[0] = scratch[0];
                out->vec1_20[1] = scratch[1];
                out->vec1_20[2] = scratch[2];
                out->vec1_20[3] = scratch[3];
            }
        }
    }

    // ---- 005DAEBC: the final row ---------------------------------------
    out->vec4_64[0] = 0.0f;
    out->vec4_64[1] = 0.0f;
    out->vec4_64[2] = 0.0f;
    out->vec4_64[3] = 0.0f;
    out->field_74 = 1.0f;                                          // +0x74
}
}
