// vfx3_004C_004D_dispatch.cpp - B14-fx continuation 3, group `vfx`.
// Per-type geometry dispatcher family, reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Family shape (10 instances, one mnemonic sequence - they differ only in
// constants): register ABI, ESI = source record, EDI = argument forwarded to
// the callees, [ebp+8] = owner (EBX). The owner carries three selector dwords;
// each is range-checked against 3 and dispatched through a 4-entry table.
// Table entries were read from the PE image (tools/pe_read.py):
//   selector 1: [matrix case, three-float helper, three-float helper,
//                three-float helper]
//   selector 2: [mode dispatch, mode dispatch, mode dispatch, mode dispatch]
//   selector 3: [translation matrix case, x4]
// The matrix cases call the geometry query leaf with the matrix in EDX and
// two stack copies of EDI; the three-float helper gets the triplet at
// [esp]/[esp+4]/[esp+8] and EAX = EDI.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
namespace {

// The prologue of every instance writes a 4x4 float matrix: all 1.0 except
// the three diagonal scale values (matrix[0]/[5]/[10]) and matrix[15] = 0.
void fill_scale_matrix(float *m, float x, float y, float z)
{
    for (int i = 0; i < 16; ++i)
        m[i] = 1.0f;
    m[0] = x;
    m[5] = y;
    m[10] = z;
    m[15] = 0.0f;
}

// Case 3 writes an identity matrix with the translation in the last row
// (matrix[12..14]); matrix[15] = 1.
void fill_translation_matrix(float *m, float x, float y, float z)
{
    for (int i = 0; i < 16; ++i)
        m[i] = 0.0f;
    m[0] = m[5] = m[10] = m[15] = 1.0f;
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

} // namespace
// ---------------------------------------------------------------------------
// 004C48E0 vfx_type_update_kernel_004C48E0   [reconstructed]
// Owner selectors: +0x1D8 (table 0x4C4A10), +0x164 (0x4C4A20),
// +0xF0 (0x4C4A30). Source triplet: scale matrix +0x04/+0x08/+0x0C, helper
// +0x04/+0x08/+0x0C, mode dispatch +0x34/+0x38/+0x3C, translation
// +0x64/+0x68/+0x6C.
// @lift 004C48E0
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4C4900 0x4C4949 0x4C4983 0x4C49BD 0x4C4A10 0x4C4A20 0x4C4A30
void vfx_type_update_kernel_004C48E0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1D8) {                       // +0x1D8, table 0x4C4A10
    case 0:
        fill_scale_matrix(matrix, src->f04, src->f08, src->f0C);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f04, src->f08, src->f0C);  // EAX = arg
        break;
    }

    switch (owner->field_164) {                       // +0x164, table 0x4C4A20
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_mode_dispatch(src->f34, src->f38, src->f3C);  // EAX = arg
        break;
    }

    switch (owner->field_F0) {                        // +0xF0, table 0x4C4A30
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f64, src->f68, src->f6C);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004C4A40 vfx_type_update_kernel_004C4A40   [reconstructed]
// Same shape as 004C48E0; the only difference is the mode-dispatch callee:
// 008991A0 instead of 00899210. Tables 0x4C4B70/0x4C4B80/0x4C4B90.
// @lift 004C4A40
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4C4A60 0x4C4AA9 0x4C4AE3 0x4C4B1D 0x4C4B70 0x4C4B80 0x4C4B90
void vfx_type_update_kernel_004C4A40(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1D8) {                       // +0x1D8, table 0x4C4B70
    case 0:
        fill_scale_matrix(matrix, src->f04, src->f08, src->f0C);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f04, src->f08, src->f0C);  // EAX = arg
        break;
    }

    switch (owner->field_164) {                       // +0x164, table 0x4C4B80
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_type_update_008991A0(src->f34, src->f38, src->f3C);  // EAX = arg
        break;
    }

    switch (owner->field_F0) {                        // +0xF0, table 0x4C4B90
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f64, src->f68, src->f6C);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004D4DD0 vfx_type_update_kernel_004D4DD0   [reconstructed]
// Owner selectors +0x1D8/+0x164/+0xF0 (tables 0x4D4F04/0x4D4F14/0x4D4F24).
// Source triplet: scale matrix +0x18/+0x1C/+0x20, helper +0x18/+0x1C/+0x20,
// mode dispatch +0x48/+0x4C/+0x50, translation +0x78/+0x7C/+0x80.
// @lift 004D4DD0
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4D4DF0 0x4D4E39 0x4D4E73 0x4D4EAD 0x4D4F04 0x4D4F14 0x4D4F24
void vfx_type_update_kernel_004D4DD0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1D8) {                       // +0x1D8, table 0x4D4F04
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_164) {                       // +0x164, table 0x4D4F14
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_mode_dispatch(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_F0) {                        // +0xF0, table 0x4D4F24
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004D4F40 vfx_type_update_kernel_004D4F40   [reconstructed]
// Same shape as 004D4DD0; mode-dispatch callee 008991A0.
// Tables 0x4D5074/0x4D5084/0x4D5094.
// @lift 004D4F40
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4D4F60 0x4D4FA9 0x4D4FE3 0x4D501D 0x4D5074 0x4D5084 0x4D5094
void vfx_type_update_kernel_004D4F40(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1D8) {                       // +0x1D8, table 0x4D5074
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_164) {                       // +0x164, table 0x4D5084
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_type_update_008991A0(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_F0) {                        // +0xF0, table 0x4D5094
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DB830 vfx_type_update_kernel_004DB830   [reconstructed]
// Owner selectors +0x1F0/+0x17C/+0x108 (tables 0x4DB964/0x4DB974/0x4DB984).
// Source triplets as in 004D4DD0 (+0x18/+0x1C/+0x20, +0x48/+0x4C/+0x50,
// +0x78/+0x7C/+0x80).
// @lift 004DB830
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DB850 0x4DB899 0x4DB8D3 0x4DB90D 0x4DB964 0x4DB974 0x4DB984
void vfx_type_update_kernel_004DB830(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1F0) {                       // +0x1F0, table 0x4DB964
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_17C) {                       // +0x17C, table 0x4DB974
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_mode_dispatch(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_108) {                       // +0x108, table 0x4DB984
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DB9A0 vfx_type_update_kernel_004DB9A0   [reconstructed]
// Same shape as 004DB830; mode-dispatch callee 008991A0.
// Tables 0x4DBAD4/0x4DBAE4/0x4DBAF4.
// @lift 004DB9A0
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DB9C0 0x4DBA09 0x4DBA43 0x4DBA7D 0x4DBAD4 0x4DBAE4 0x4DBAF4
void vfx_type_update_kernel_004DB9A0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_1F0) {                       // +0x1F0, table 0x4DBAD4
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_17C) {                       // +0x17C, table 0x4DBAE4
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_type_update_008991A0(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_108) {                       // +0x108, table 0x4DBAF4
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DBC00 vfx_type_update_kernel_004DBC00   [reconstructed]
// Owner selectors +0x208/+0x194/+0x120 (tables 0x4DBD34/0x4DBD44/0x4DBD54).
// @lift 004DBC00
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DBC20 0x4DBC69 0x4DBCA3 0x4DBCDD 0x4DBD34 0x4DBD44 0x4DBD54
void vfx_type_update_kernel_004DBC00(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_208) {                       // +0x208, table 0x4DBD34
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_194) {                       // +0x194, table 0x4DBD44
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_mode_dispatch(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_120) {                       // +0x120, table 0x4DBD54
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DBD70 vfx_type_update_kernel_004DBD70   [reconstructed]
// Same shape as 004DBC00; mode-dispatch callee 008991A0.
// Tables 0x4DBEA4/0x4DBEB4/0x4DBEC4.
// @lift 004DBD70
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DBD90 0x4DBDD9 0x4DBE13 0x4DBE4D 0x4DBEA4 0x4DBEB4 0x4DBEC4
void vfx_type_update_kernel_004DBD70(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_208) {                       // +0x208, table 0x4DBEA4
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_194) {                       // +0x194, table 0x4DBEB4
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_type_update_008991A0(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_120) {                       // +0x120, table 0x4DBEC4
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DBFD0 vfx_type_update_kernel_004DBFD0   [reconstructed]
// Owner selectors +0x258/+0x1E4/+0x170 (tables 0x4DC104/0x4DC114/0x4DC124).
// @lift 004DBFD0
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DBFF0 0x4DC039 0x4DC073 0x4DC0AD 0x4DC104 0x4DC114 0x4DC124
void vfx_type_update_kernel_004DBFD0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_258) {                       // +0x258, table 0x4DC104
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_1E4) {                       // +0x1E4, table 0x4DC114
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_mode_dispatch(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_170) {                       // +0x170, table 0x4DC124
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
// ---------------------------------------------------------------------------
// 004DC140 vfx_type_update_kernel_004DC140   [reconstructed]
// Same shape as 004DBFD0; mode-dispatch callee 008991A0.
// Tables 0x4DC274/0x4DC284/0x4DC294.
// @lift 004DC140
// @this ebx
// @class VfxGeometryOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0x4DC160 0x4DC1A9 0x4DC1E3 0x4DC21D 0x4DC274 0x4DC284 0x4DC294
void vfx_type_update_kernel_004DC140(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg)
{
    float matrix[16];

    switch (owner->field_258) {                       // +0x258, table 0x4DC274
    case 0:
        fill_scale_matrix(matrix, src->f18, src->f1C, src->f20);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    case 1:
    case 2:
    case 3:
        guest::vfx__helper_00899280(src->f18, src->f1C, src->f20);  // EAX = arg
        break;
    }

    switch (owner->field_1E4) {                       // +0x1E4, table 0x4DC284
    case 0:
    case 1:
    case 2:
    case 3:
        guest::vfx_type_update_008991A0(src->f48, src->f4C, src->f50);  // EAX = arg
        break;
    }

    switch (owner->field_170) {                       // +0x170, table 0x4DC294
    case 0:
    case 1:
    case 2:
    case 3:
        fill_translation_matrix(matrix, src->f78, src->f7C, src->f80);
        guest::geometry_query_leaf(arg, arg, matrix);  // EDX = matrix
        break;
    }
}
}
