// vfx3_004C_curve.cpp - B14-fx continuation 3, group `vfx`.
// Curve-billboard element walks in the 004C/004D range, reconstructed from
// the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Five instances of one template: the walk reads an entry list, a per-row
// selector array and a strided element array, then dispatches each element's
// type id through a byte table into an 8-entry handler table. Only the owner
// offsets, the element stride and the two table addresses differ.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CCD80 vfx_curve_billboard_004CCD80   [reconstructed]
// Per-element type walk of a curve-billboard owner. Owner fields (this
// instance): entry list pointer 08, entry count +0x18,
// row limit +0x28, row selector array +0x24, element array
// +0x20, vertex base +0x50. Element stride 0x1D4;
// type-id byte table 0x4CCF1D; 8-entry jump table 0x4CCEFC.
// Type id -> case index (read from the PE byte table): ids 14..20 -> cases
// 1..7, ids 4/5/6/13/21 -> 8 (past the 8-entry table in the original, not
// established), every other id -> 0 (default). Each case advances the
// vertex cursor by its own amount; the amounts are identical in all five
// instances (0x18/0x58/0x4C/0x38/0x14/0x78/0x20).
// @lift 004CCD80
// @this ebx
// @class VfxCurveWalkOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4CCE0F 0x4CCE27 0x4CCE3C 0x4CCE51 0x4CCE66 0x4CCE7C 0x4CCE81 0x4CCED3 0x4CCEFC 0x4CCF1D
void vfx_curve_billboard_004CCD80(VfxCurveWalkOwner *self, void *arg)
{
    uint32_t count = static_cast<uint32_t>(self->field_18);                 // +0x18
    if (count == 0)
        return;

    uint8_t *entry = static_cast<uint8_t *>(self->entry_08);  // +0x08
    uint32_t entry_count =
        *reinterpret_cast<uint32_t *>(entry + 0x10);  // entry +0x10
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;

    uint32_t rows = static_cast<uint32_t>(self->field_28);                   // +0x28
    if (static_cast<int32_t>(rows) <= 0)
        return;

    for (uint32_t row = 0; row < rows; ++row) {
        uint32_t sel = reinterpret_cast<const uint32_t *>(self->field_24)[row];          // +0x24
        uint8_t *out = count * sel + reinterpret_cast<uint8_t *>(self->field_50);  // +0x18, +0x50
        uint8_t *element = sel * 0x1D4 + reinterpret_cast<uint8_t *>(self->field_20);  // +0x20
        float scale = 1.0f - *reinterpret_cast<float *>(element + 0x18);

        for (uint32_t i = 0; i < limit; ++i) {
            uint8_t *item = reinterpret_cast<uint8_t **>(entry + 0x14)[i];
            uint32_t type_id = *reinterpret_cast<uint32_t *>(item);
            uint32_t case_index =
                reinterpret_cast<const uint8_t *>(&g_4CCF1D)[type_id];  // 0x4CCF1D

            switch (case_index) {
            case 1:
                guest::vfx_curve_billboard_quad(out, &scale);  // ECX = arg
                out += 0x18;
                break;
            case 2:
                guest::vfx_curve_object_004DB320(item, &scale, out);  // ESI = out
                out += 0x58;
                break;
            case 3:
                guest::vfx_curve_object_004D9C40(out, item, &scale);  // ESI = out
                out += 0x4C;
                break;
            case 4:
                guest::vfx_curve_object_004DA660(out, item, &scale, arg);  // ESI = out
                out += 0x38;
                break;
            case 5:
                guest::calls_only_vfx_curve_eval_004D9CB0(&scale);  // ECX = item, EDX = arg
                out += 0x14;
                break;
            case 6:
                out += 0x78;
                break;
            case 7:
                if (*reinterpret_cast<uint32_t *>(element + 0x98) == 1) {
                    uint32_t block[4];
                    guest::render_object_helper_004D4490(element + 0xAC, scale,
                                                         block);  // EDI = block
                    *reinterpret_cast<uint32_t *>(out) = block[0];
                    *reinterpret_cast<uint32_t *>(out + 4) = block[1];
                    *reinterpret_cast<uint32_t *>(out + 8) = block[2];
                    *reinterpret_cast<uint32_t *>(out + 0xC) = block[3];
                    *reinterpret_cast<float *>(out) +=
                        *reinterpret_cast<float *>(out + 0x10);
                    *reinterpret_cast<float *>(out + 4) +=
                        *reinterpret_cast<float *>(out + 0x14);
                    *reinterpret_cast<float *>(out + 8) +=
                        *reinterpret_cast<float *>(out + 0x18);
                }
                out += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 004CD850 vfx_curve_billboard_004CD850   [reconstructed]
// Per-element type walk of a curve-billboard owner. Owner fields (this
// instance): entry list pointer 08, entry count +0x18,
// row limit +0x28, row selector array +0x24, element array
// +0x20, vertex base +0x50. Element stride 0x154;
// type-id byte table 0x4CD9ED; 8-entry jump table 0x4CD9CC.
// Type id -> case index (read from the PE byte table): ids 14..20 -> cases
// 1..7, ids 4/5/6/13/21 -> 8 (past the 8-entry table in the original, not
// established), every other id -> 0 (default). Each case advances the
// vertex cursor by its own amount; the amounts are identical in all five
// instances (0x18/0x58/0x4C/0x38/0x14/0x78/0x20).
// @lift 004CD850
// @this ebx
// @class VfxCurveWalkOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4CD8DF 0x4CD8F7 0x4CD90C 0x4CD921 0x4CD936 0x4CD94C 0x4CD951 0x4CD9A3 0x4CD9CC 0x4CD9ED
void vfx_curve_billboard_004CD850(VfxCurveWalkOwner *self, void *arg)
{
    uint32_t count = static_cast<uint32_t>(self->field_18);                 // +0x18
    if (count == 0)
        return;

    uint8_t *entry = static_cast<uint8_t *>(self->entry_08);  // +0x08
    uint32_t entry_count =
        *reinterpret_cast<uint32_t *>(entry + 0x10);  // entry +0x10
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;

    uint32_t rows = static_cast<uint32_t>(self->field_28);                   // +0x28
    if (static_cast<int32_t>(rows) <= 0)
        return;

    for (uint32_t row = 0; row < rows; ++row) {
        uint32_t sel = reinterpret_cast<const uint32_t *>(self->field_24)[row];          // +0x24
        uint8_t *out = count * sel + reinterpret_cast<uint8_t *>(self->field_50);  // +0x18, +0x50
        uint8_t *element = sel * 0x154 + reinterpret_cast<uint8_t *>(self->field_20);  // +0x20
        float scale = 1.0f - *reinterpret_cast<float *>(element + 0x18);

        for (uint32_t i = 0; i < limit; ++i) {
            uint8_t *item = reinterpret_cast<uint8_t **>(entry + 0x14)[i];
            uint32_t type_id = *reinterpret_cast<uint32_t *>(item);
            uint32_t case_index =
                reinterpret_cast<const uint8_t *>(&g_4CD9ED)[type_id];  // 0x4CD9ED

            switch (case_index) {
            case 1:
                guest::vfx_curve_billboard_quad(out, &scale);  // ECX = arg
                out += 0x18;
                break;
            case 2:
                guest::vfx_curve_object_004DB320(item, &scale, out);  // ESI = out
                out += 0x58;
                break;
            case 3:
                guest::vfx_curve_object_004D9C40(out, item, &scale);  // ESI = out
                out += 0x4C;
                break;
            case 4:
                guest::vfx_curve_object_004DA660(out, item, &scale, arg);  // ESI = out
                out += 0x38;
                break;
            case 5:
                guest::calls_only_vfx_curve_eval_004D9CB0(&scale);  // ECX = item, EDX = arg
                out += 0x14;
                break;
            case 6:
                out += 0x78;
                break;
            case 7:
                if (*reinterpret_cast<uint32_t *>(element + 0x98) == 1) {
                    uint32_t block[4];
                    guest::render_object_helper_004D4490(element + 0xAC, scale,
                                                         block);  // EDI = block
                    *reinterpret_cast<uint32_t *>(out) = block[0];
                    *reinterpret_cast<uint32_t *>(out + 4) = block[1];
                    *reinterpret_cast<uint32_t *>(out + 8) = block[2];
                    *reinterpret_cast<uint32_t *>(out + 0xC) = block[3];
                    *reinterpret_cast<float *>(out) +=
                        *reinterpret_cast<float *>(out + 0x10);
                    *reinterpret_cast<float *>(out + 4) +=
                        *reinterpret_cast<float *>(out + 0x14);
                    *reinterpret_cast<float *>(out + 8) +=
                        *reinterpret_cast<float *>(out + 0x18);
                }
                out += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 004CE370 vfx_curve_billboard_004CE370   [reconstructed]
// Per-element type walk of a curve-billboard owner. Owner fields (this
// instance): entry list pointer 08, entry count +0x14,
// row limit +0x24, row selector array +0x20, element array
// +0x1C, vertex base +0x4C. Element stride 0xCC;
// type-id byte table 0x4CE50D; 8-entry jump table 0x4CE4EC.
// Type id -> case index (read from the PE byte table): ids 14..20 -> cases
// 1..7, ids 4/5/6/13/21 -> 8 (past the 8-entry table in the original, not
// established), every other id -> 0 (default). Each case advances the
// vertex cursor by its own amount; the amounts are identical in all five
// instances (0x18/0x58/0x4C/0x38/0x14/0x78/0x20).
// @lift 004CE370
// @this ebx
// @class VfxCurveWalkOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4CE3FF 0x4CE417 0x4CE42C 0x4CE441 0x4CE456 0x4CE46C 0x4CE471 0x4CE4C3 0x4CE4EC 0x4CE50D
void vfx_curve_billboard_004CE370(VfxCurveWalkOwner *self, void *arg)
{
    uint32_t count = static_cast<uint32_t>(self->field_14);                 // +0x14
    if (count == 0)
        return;

    uint8_t *entry = static_cast<uint8_t *>(self->entry_08);  // +0x08
    uint32_t entry_count =
        *reinterpret_cast<uint32_t *>(entry + 0x10);  // entry +0x10
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;

    uint32_t rows = static_cast<uint32_t>(self->field_24);                   // +0x24
    if (static_cast<int32_t>(rows) <= 0)
        return;

    for (uint32_t row = 0; row < rows; ++row) {
        uint32_t sel = reinterpret_cast<const uint32_t *>(self->field_20)[row];          // +0x20
        uint8_t *out = count * sel + reinterpret_cast<uint8_t *>(self->field_4C);  // +0x14, +0x4C
        uint8_t *element = sel * 0xCC + reinterpret_cast<uint8_t *>(self->field_1C);  // +0x1C
        float scale = 1.0f - *reinterpret_cast<float *>(element + 0x18);

        for (uint32_t i = 0; i < limit; ++i) {
            uint8_t *item = reinterpret_cast<uint8_t **>(entry + 0x14)[i];
            uint32_t type_id = *reinterpret_cast<uint32_t *>(item);
            uint32_t case_index =
                reinterpret_cast<const uint8_t *>(&g_4CE50D)[type_id];  // 0x4CE50D

            switch (case_index) {
            case 1:
                guest::vfx_curve_billboard_quad(out, &scale);  // ECX = arg
                out += 0x18;
                break;
            case 2:
                guest::vfx_curve_object_004DB320(item, &scale, out);  // ESI = out
                out += 0x58;
                break;
            case 3:
                guest::vfx_curve_object_004D9C40(out, item, &scale);  // ESI = out
                out += 0x4C;
                break;
            case 4:
                guest::vfx_curve_object_004DA660(out, item, &scale, arg);  // ESI = out
                out += 0x38;
                break;
            case 5:
                guest::calls_only_vfx_curve_eval_004D9CB0(&scale);  // ECX = item, EDX = arg
                out += 0x14;
                break;
            case 6:
                out += 0x78;
                break;
            case 7:
                if (*reinterpret_cast<uint32_t *>(element + 0x98) == 1) {
                    uint32_t block[4];
                    guest::render_object_helper_004D4490(element + 0xAC, scale,
                                                         block);  // EDI = block
                    *reinterpret_cast<uint32_t *>(out) = block[0];
                    *reinterpret_cast<uint32_t *>(out + 4) = block[1];
                    *reinterpret_cast<uint32_t *>(out + 8) = block[2];
                    *reinterpret_cast<uint32_t *>(out + 0xC) = block[3];
                    *reinterpret_cast<float *>(out) +=
                        *reinterpret_cast<float *>(out + 0x10);
                    *reinterpret_cast<float *>(out + 4) +=
                        *reinterpret_cast<float *>(out + 0x14);
                    *reinterpret_cast<float *>(out + 8) +=
                        *reinterpret_cast<float *>(out + 0x18);
                }
                out += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 004CFB20 vfx_curve_billboard_004CFB20   [reconstructed]
// Per-element type walk of a curve-billboard owner. Owner fields (this
// instance): entry list pointer 08, entry count +0x18,
// row limit +0x28, row selector array +0x24, element array
// +0x20, vertex base +0x50. Element stride 0x134;
// type-id byte table 0x4CFCBD; 8-entry jump table 0x4CFC9C.
// Type id -> case index (read from the PE byte table): ids 14..20 -> cases
// 1..7, ids 4/5/6/13/21 -> 8 (past the 8-entry table in the original, not
// established), every other id -> 0 (default). Each case advances the
// vertex cursor by its own amount; the amounts are identical in all five
// instances (0x18/0x58/0x4C/0x38/0x14/0x78/0x20).
// @lift 004CFB20
// @this ebx
// @class VfxCurveWalkOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4CFBAF 0x4CFBC7 0x4CFBDC 0x4CFBF1 0x4CFC06 0x4CFC1C 0x4CFC21 0x4CFC73 0x4CFC9C 0x4CFCBD
void vfx_curve_billboard_004CFB20(VfxCurveWalkOwner *self, void *arg)
{
    uint32_t count = static_cast<uint32_t>(self->field_18);                 // +0x18
    if (count == 0)
        return;

    uint8_t *entry = static_cast<uint8_t *>(self->entry_08);  // +0x08
    uint32_t entry_count =
        *reinterpret_cast<uint32_t *>(entry + 0x10);  // entry +0x10
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;

    uint32_t rows = static_cast<uint32_t>(self->field_28);                   // +0x28
    if (static_cast<int32_t>(rows) <= 0)
        return;

    for (uint32_t row = 0; row < rows; ++row) {
        uint32_t sel = reinterpret_cast<const uint32_t *>(self->field_24)[row];          // +0x24
        uint8_t *out = count * sel + reinterpret_cast<uint8_t *>(self->field_50);  // +0x18, +0x50
        uint8_t *element = sel * 0x134 + reinterpret_cast<uint8_t *>(self->field_20);  // +0x20
        float scale = 1.0f - *reinterpret_cast<float *>(element + 0x18);

        for (uint32_t i = 0; i < limit; ++i) {
            uint8_t *item = reinterpret_cast<uint8_t **>(entry + 0x14)[i];
            uint32_t type_id = *reinterpret_cast<uint32_t *>(item);
            uint32_t case_index =
                reinterpret_cast<const uint8_t *>(&g_4CFCBD)[type_id];  // 0x4CFCBD

            switch (case_index) {
            case 1:
                guest::vfx_curve_billboard_quad(out, &scale);  // ECX = arg
                out += 0x18;
                break;
            case 2:
                guest::vfx_curve_object_004DB320(item, &scale, out);  // ESI = out
                out += 0x58;
                break;
            case 3:
                guest::vfx_curve_object_004D9C40(out, item, &scale);  // ESI = out
                out += 0x4C;
                break;
            case 4:
                guest::vfx_curve_object_004DA660(out, item, &scale, arg);  // ESI = out
                out += 0x38;
                break;
            case 5:
                guest::calls_only_vfx_curve_eval_004D9CB0(&scale);  // ECX = item, EDX = arg
                out += 0x14;
                break;
            case 6:
                out += 0x78;
                break;
            case 7:
                if (*reinterpret_cast<uint32_t *>(element + 0x98) == 1) {
                    uint32_t block[4];
                    guest::render_object_helper_004D4490(element + 0xAC, scale,
                                                         block);  // EDI = block
                    *reinterpret_cast<uint32_t *>(out) = block[0];
                    *reinterpret_cast<uint32_t *>(out + 4) = block[1];
                    *reinterpret_cast<uint32_t *>(out + 8) = block[2];
                    *reinterpret_cast<uint32_t *>(out + 0xC) = block[3];
                    *reinterpret_cast<float *>(out) +=
                        *reinterpret_cast<float *>(out + 0x10);
                    *reinterpret_cast<float *>(out + 4) +=
                        *reinterpret_cast<float *>(out + 0x14);
                    *reinterpret_cast<float *>(out + 8) +=
                        *reinterpret_cast<float *>(out + 0x18);
                }
                out += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 004D0690 vfx_curve_billboard_004D0690   [reconstructed]
// Per-element type walk of a curve-billboard owner. Owner fields (this
// instance): entry list pointer 08, entry count +0x24,
// row limit +0x34, row selector array +0x30, element array
// +0x2C, vertex base +0x5C. Element stride 0x160;
// type-id byte table 0x4D082D; 8-entry jump table 0x4D080C.
// Type id -> case index (read from the PE byte table): ids 14..20 -> cases
// 1..7, ids 4/5/6/13/21 -> 8 (past the 8-entry table in the original, not
// established), every other id -> 0 (default). Each case advances the
// vertex cursor by its own amount; the amounts are identical in all five
// instances (0x18/0x58/0x4C/0x38/0x14/0x78/0x20).
// @lift 004D0690
// @this ebx
// @class VfxCurveWalkOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4D071F 0x4D0737 0x4D074C 0x4D0761 0x4D0776 0x4D078C 0x4D0791 0x4D07E3 0x4D080C 0x4D082D
void vfx_curve_billboard_004D0690(VfxCurveWalkOwner *self, void *arg)
{
    uint32_t count = static_cast<uint32_t>(self->field_24);                 // +0x24
    if (count == 0)
        return;

    uint8_t *entry = static_cast<uint8_t *>(self->entry_08);  // +0x08
    uint32_t entry_count =
        *reinterpret_cast<uint32_t *>(entry + 0x10);  // entry +0x10
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;

    uint32_t rows = static_cast<uint32_t>(self->field_34);                   // +0x34
    if (static_cast<int32_t>(rows) <= 0)
        return;

    for (uint32_t row = 0; row < rows; ++row) {
        uint32_t sel = reinterpret_cast<const uint32_t *>(self->field_30)[row];          // +0x30
        uint8_t *out = count * sel + reinterpret_cast<uint8_t *>(self->field_5C);  // +0x24, +0x5C
        uint8_t *element = sel * 0x160 + reinterpret_cast<uint8_t *>(self->field_2C);  // +0x2C
        float scale = 1.0f - *reinterpret_cast<float *>(element + 0x18);

        for (uint32_t i = 0; i < limit; ++i) {
            uint8_t *item = reinterpret_cast<uint8_t **>(entry + 0x14)[i];
            uint32_t type_id = *reinterpret_cast<uint32_t *>(item);
            uint32_t case_index =
                reinterpret_cast<const uint8_t *>(&g_4D082D)[type_id];  // 0x4D082D

            switch (case_index) {
            case 1:
                guest::vfx_curve_billboard_quad(out, &scale);  // ECX = arg
                out += 0x18;
                break;
            case 2:
                guest::vfx_curve_object_004DB320(item, &scale, out);  // ESI = out
                out += 0x58;
                break;
            case 3:
                guest::vfx_curve_object_004D9C40(out, item, &scale);  // ESI = out
                out += 0x4C;
                break;
            case 4:
                guest::vfx_curve_object_004DA660(out, item, &scale, arg);  // ESI = out
                out += 0x38;
                break;
            case 5:
                guest::calls_only_vfx_curve_eval_004D9CB0(&scale);  // ECX = item, EDX = arg
                out += 0x14;
                break;
            case 6:
                out += 0x78;
                break;
            case 7:
                if (*reinterpret_cast<uint32_t *>(element + 0x98) == 1) {
                    uint32_t block[4];
                    guest::render_object_helper_004D4490(element + 0xAC, scale,
                                                         block);  // EDI = block
                    *reinterpret_cast<uint32_t *>(out) = block[0];
                    *reinterpret_cast<uint32_t *>(out + 4) = block[1];
                    *reinterpret_cast<uint32_t *>(out + 8) = block[2];
                    *reinterpret_cast<uint32_t *>(out + 0xC) = block[3];
                    *reinterpret_cast<float *>(out) +=
                        *reinterpret_cast<float *>(out + 0x10);
                    *reinterpret_cast<float *>(out + 4) +=
                        *reinterpret_cast<float *>(out + 0x14);
                    *reinterpret_cast<float *>(out + 8) +=
                        *reinterpret_cast<float *>(out + 0x18);
                }
                out += 0x20;
                break;
            default:
                break;
            }
        }
    }
}
}
