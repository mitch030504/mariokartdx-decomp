// vfx_cont_types.cpp - B14-fx continuation, group `vfx`.
// Per-type update template instantiations and instance-state helpers,
// reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C0900 clVfxState__ctor   [reconstructed]
// Constructs the 0xDC-byte instance state in place and returns it:
// +0x00 = 0; the transform block at +0x04 reset by 004C0870; +0x48/+0x4C/
// +0x50 = 0/0x20/0; then 004BA630 runs; the float block is filled (0.0 at
// +0x58..+0x64, +0x6C..+0x78, +0x80..+0x8C; 1.0 at +0x54, +0x68, +0x7C,
// +0x90..+0xA0; +0xA4 = 0); +0xB8 = 0, +0xBC = 7, +0xA8 word = 0;
// +0xD0..+0xD8 cleared as floats and again as dwords, +0xC4..+0xCC = 0.
// @lift 004C0900
// @this ebx
// @class VfxInstanceStateFull
// @branches 0
// @indirect 0
VfxInstanceStateFull *clVfxState__ctor(VfxInstanceStateFull *self)
{
    self->field_00 = 0;                        // +0x00
    clVfxState__reset_transform(reinterpret_cast<VfxPoolState54 *>(&self->_reserved_04[0]));
    self->field_48 = 0;                        // +0x48
    self->field_4C = 0x20;                     // +0x4C
    self->field_50 = 0;                        // +0x50
    guest::clDrawLayerInterface__destroy();
    self->field_8C = 0.0f;                     // +0x8C
    self->field_88 = 0.0f;                     // +0x88
    self->field_84 = 0.0f;                     // +0x84
    self->field_80 = 0.0f;                     // +0x80
    self->field_78 = 0.0f;                     // +0x78
    self->field_74 = 0.0f;                     // +0x74
    self->field_70 = 0.0f;                     // +0x70
    self->field_6C = 0.0f;                     // +0x6C
    self->field_64 = 0.0f;                     // +0x64
    self->field_60 = 0.0f;                     // +0x60
    self->field_5C = 0.0f;                     // +0x5C
    self->field_58 = 0.0f;                     // +0x58
    self->field_90 = 1.0f;                     // +0x90
    self->field_7C = 1.0f;                     // +0x7C
    self->field_68 = 1.0f;                     // +0x68
    self->field_54 = 1.0f;                     // +0x54
    self->field_94 = 1.0f;                     // +0x94
    self->field_98 = 1.0f;                     // +0x98
    self->field_9C = 1.0f;                     // +0x9C
    self->field_A0 = 1.0f;                     // +0xA0
    self->field_A4 = 0.0f;                     // +0xA4
    self->field_B8 = 0;                        // +0xB8
    self->field_BC = 7;                        // +0xBC
    self->field_A8 = 0;                        // +0xA8, word store
    self->field_D8 = 0.0f;                     // +0xD8
    self->field_D4 = 0.0f;                     // +0xD4
    self->field_D0 = 0.0f;                     // +0xD0
    self->field_C4 = 0;                        // +0xC4
    self->field_C8 = 0;                        // +0xC8
    self->field_CC = 0;                        // +0xCC
    self->field_D0 = 0;                        // +0xD0
    self->field_D4 = 0;                        // +0xD4
    self->field_D8 = 0;                        // +0xD8
    return self;
}
// ---------------------------------------------------------------------------
// The five 004C4D60..004C5080 functions are instantiations of one template:
//
//     void update(Self *self, Ctx *ctx)
//     {
//         self->timer += ctx->dt;                       // float
//         if (self->flag) return;
//         if (ctx->flag) {
//             buildA(ctx); buildB(ctx); compose(self, ctx);
//             self->flag_80 = 1; self->field_84 = ctx->dt;
//             self->flag = check(self);
//             return;
//         }
//         buildC(ctx);  buildB(ctx); compose(self, ctx);
//         if (self->count > 0) {
//             normalize(self);
//             if (self->field_18)
//                 kernel(args...);                      // 8 stack args
//         }
//         self->flag = check(self);
//     }
//
// Each instantiation below keeps its own offsets and callees.
// ---------------------------------------------------------------------------
// 004C4D60 vfx_type_update_004C4D60   [reconstructed]
// @lift 004C4D60
// @this esi
// @class VfxTypeUpdate
// @branches 4
// @indirect 0
void vfx_type_update_004C4D60(VfxTypeUpdate *self, VfxTypeCtx *ctx)
{
    *reinterpret_cast<float *>(&self->field_7C) += ctx->dt_18;   // +0x7C
    if (reinterpret_cast<uint8_t &>(self->field_1C))               // +0x1C
        return;

    if (ctx->flag_20) {                                           // +0x20
        guest::vfx_instance_record_build_004CCAB0(ctx);
        guest::vfx_matrix_batch_004CCC10(ctx);
        guest::vfx_curve_billboard_004CCD80(self, ctx);
        reinterpret_cast<uint8_t &>(self->field_80) = 1;          // +0x80
        *reinterpret_cast<float *>(&self->field_84) = ctx->dt_18;  // +0x84
        reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
        return;
    }

    guest::vfx_instance_record_build_004CC990(ctx);
    guest::vfx_matrix_batch_004CCC10(ctx);
    guest::vfx_curve_billboard_004CCD80(self, ctx);

    if (self->field_28 > 0) {                                      // +0x28
        vfx_geometry_normalize_004CCF80(reinterpret_cast<VfxParticleSlot *>(self));
        if (self->field_18) {                                     // +0x18
            guest::network__member_005BBA20(self->field_20, self->field_28, self->field_24,
                                            self->field_50, self->field_18, ctx,
                                            self->field_08, self->field_04);
        }
    }
    reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
}
// 004C4E00 vfx_type_update_004C4E00   [reconstructed]
// @lift 004C4E00
// @this esi
// @class VfxTypeUpdate
// @branches 4
// @indirect 0
void vfx_type_update_004C4E00(VfxTypeUpdate *self, VfxTypeCtx *ctx)
{
    *reinterpret_cast<float *>(&self->field_7C) += ctx->dt_18;   // +0x7C
    if (reinterpret_cast<uint8_t &>(self->field_1C))               // +0x1C
        return;

    if (ctx->flag_20) {                                           // +0x20
        guest::vfx_instance_record_build_004CD580(ctx);
        guest::vfx_matrix_batch_004CD6E0(ctx);
        guest::vfx_curve_billboard_004CD850(self, ctx);
        reinterpret_cast<uint8_t &>(self->field_80) = 1;          // +0x80
        *reinterpret_cast<float *>(&self->field_84) = ctx->dt_18;  // +0x84
        reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
        return;
    }

    guest::vfx_instance_record_build_004CD460(ctx);
    guest::vfx_matrix_batch_004CD6E0(ctx);
    guest::vfx_curve_billboard_004CD850(self, ctx);

    if (self->field_28 > 0) {                                      // +0x28
        vfx_geometry_normalize_004CDAD0(reinterpret_cast<VfxParticleSlot *>(self));
        if (self->field_18) {                                     // +0x18
            guest::vfx_particle_update_005C5D90(self->field_20, self->field_28, self->field_24,
                                                self->field_50, self->field_18, ctx,
                                                self->field_08, self->field_04);
        }
    }
    reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
}
// 004C4EA0 vfx_type_update_004C4EA0   [reconstructed]
// @lift 004C4EA0
// @this esi
// @class VfxTypeUpdate
// @branches 4
// @indirect 0
void vfx_type_update_004C4EA0(VfxTypeUpdate *self, VfxTypeCtx *ctx)
{
    *reinterpret_cast<float *>(&self->field_78) += ctx->dt_18;   // +0x78
    if (reinterpret_cast<uint8_t &>(self->field_18) == 0) {        // +0x18 byte flag in this instantiation
        if (ctx->flag_20) {                                       // +0x20
            guest::vfx_instance_record_build_004CE0B0(ctx);
            guest::vfx_matrix_batch_004CE210(ctx);
            guest::vfx_curve_billboard_004CE370(self, ctx);
            reinterpret_cast<uint8_t &>(self->field_7C) = 1;      // +0x7C
            *reinterpret_cast<float *>(&self->field_80) = ctx->dt_18;  // +0x80
            reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CE530(self));
            return;
        }

        guest::vfx_instance_record_build_004CDF90(ctx);
        guest::vfx_matrix_batch_004CE210(ctx);
        guest::vfx_curve_billboard_004CE370(self, ctx);

        if (self->field_24 > 0) {                                  // +0x24
            vfx_geometry_normalize_004CE5F0(reinterpret_cast<VfxParticleSlot *>(self));
            if (self->field_14) {                                 // +0x14
                guest::vfx_particle_update_billboard_e_005C6D70(self->field_1C, self->field_24, self->field_20,
                                                                self->field_4C, self->field_14, ctx,
                                                                self->field_08, self->field_04);
            }
        }
        reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CE530(self));
    }
}
// 004C4FE0 vfx_type_update_004C4FE0   [reconstructed]
// @lift 004C4FE0
// @this esi
// @class VfxTypeUpdate
// @branches 4
// @indirect 0
void vfx_type_update_004C4FE0(VfxTypeUpdate *self, VfxTypeCtx *ctx)
{
    *reinterpret_cast<float *>(&self->field_7C) += ctx->dt_18;   // +0x7C
    if (reinterpret_cast<uint8_t &>(self->field_1C))               // +0x1C
        return;

    if (ctx->flag_20) {                                           // +0x20
        guest::vfx_instance_record_build_004CF860(ctx);
        guest::vfx_matrix_batch_004CF9C0(ctx);
        guest::vfx_curve_billboard_004CFB20(self, ctx);
        reinterpret_cast<uint8_t &>(self->field_80) = 1;          // +0x80
        *reinterpret_cast<float *>(&self->field_84) = ctx->dt_18;  // +0x84
        reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
        return;
    }

    guest::vfx_instance_record_build_004CF740(ctx);
    guest::vfx_matrix_batch_004CF9C0(ctx);
    guest::vfx_curve_billboard_004CFB20(self, ctx);

    if (self->field_28 > 0) {                                      // +0x28
        vfx_geometry_normalize_004CFD20(reinterpret_cast<VfxParticleSlot *>(self));
        if (self->field_18) {                                     // +0x18
            guest::vfx_particle_update_005CC9F0(self->field_20, self->field_28, self->field_24,
                                                self->field_50, self->field_18, ctx,
                                                self->field_08, self->field_04);
        }
    }
    reinterpret_cast<uint8_t &>(self->field_1C) = static_cast<uint8_t>(guest::array60_check_all_004CDA10(self));
}
// 004C5080 vfx_type_update_004C5080   [reconstructed]
// In this instantiation +0x28 is a byte flag (read and written as a byte) and
// the count checked before the kernel is +0x34.
// @lift 004C5080
// @this esi
// @class VfxTypeUpdate
// @branches 4
// @indirect 0
void vfx_type_update_004C5080(VfxTypeUpdate *self, VfxTypeCtx *ctx)
{
    *reinterpret_cast<float *>(&self->field_88) += ctx->dt_18;   // +0x88
    if (reinterpret_cast<uint8_t &>(self->field_28) == 0) {        // +0x28 byte flag
        if (ctx->flag_20) {                                       // +0x20
            guest::vfx_instance_record_build_004D03B0(ctx);
            guest::vfx_matrix_batch_004D0520(ctx);
            guest::vfx_curve_billboard_004D0690(self, ctx);
            reinterpret_cast<uint8_t &>(self->field_8C) = 1;      // +0x8C
            *reinterpret_cast<float *>(&self->field_90) = ctx->dt_18;  // +0x90
            reinterpret_cast<uint8_t &>(self->field_28) =
                static_cast<uint8_t>(guest::array60_check_all_004D0850(self));
            return;
        }

        guest::vfx_instance_record_build_004D0280(ctx);
        guest::vfx_matrix_batch_004D0520(ctx);
        guest::vfx_curve_billboard_004D0690(self, ctx);

        if (self->field_34 > 0) {                                  // +0x34
            vfx_geometry_normalize_004D0910(reinterpret_cast<VfxParticleSlot *>(self));
            if (self->field_24) {                                 // +0x24
                guest::vfx_particle_update_005D2E10(self->field_2C, self->field_34, self->field_30,
                                                    self->field_5C, self->field_24, ctx,
                                                    self->field_08, self->field_04);
            }
        }
        reinterpret_cast<uint8_t &>(self->field_28) =
            static_cast<uint8_t>(guest::array60_check_all_004D0850(self));
    }
}
// ---------------------------------------------------------------------------
// 004C1C00 clVfxState__init_asset   [reconstructed, SEH scaffolding not
// reproduced]
// Lazily initialises the instance asset: only when +0x08 is clear and +0x04
// is present, and only when the object behind +0x04 has +0x28 == 3 (its +0x2C
// refcount is incremented first). A local 0x24-byte std::wstring-like block is
// built by 005E3860, then a vtable slot 1 call on the same object produces a
// value that is passed with the local block to 004C0AA0; its result byte is
// stored at +0x08 and returned. The local block is destroyed by 0040FAD0.
// @lift 004C1C00
// @this edi
// @class VfxStateHolder
// @branches 4
// @indirect 1
uint8_t clVfxState__init_asset(VfxStateHolder *self)
{
    // SEH frame (handler g_8FED88, cookie g_A57ABC) is compiler scaffolding.
    if (self->field_008)                       // +0x08
        return self->field_008;

    if (!self->field_04)                       // +0x04
        return self->field_008;

    uint32_t *holder = *reinterpret_cast<uint32_t **>(&self->field_04);
    if (holder[0x28 / 4] != 3)                  // +0x28
        return self->field_008;
    ++holder[0x2C / 4];                         // +0x2C

    uint32_t local[9];                         // 0x24-byte wstring-like block
    guest::single_call_005E37C0_005E3860(self->field_04, &local);

    uint32_t result;
    uint32_t *obj = *reinterpret_cast<uint32_t **>(&self->field_04);
    if (obj[0x28 / 4] == 3) {                   // +0x28
        void **vtable = *reinterpret_cast<void ***>(obj);
        using Slot1 = uint32_t (*)(void *);
        result = reinterpret_cast<Slot1>(vtable[1])(obj);
    } else {
        result = 0;
    }

    self->field_008 = static_cast<uint8_t>(clVfxState__release_asset(
        static_cast<VfxStateHolder *>(self->field_00), result,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&local))));
    guest::std_wstring_dtor(&local);
    guest::KEEP_security_check_cookie(g_A57ABC);   // 0xA57ABC
    return self->field_008;
}
// ---------------------------------------------------------------------------
// 004C25C0 vfx_submit_record_004C25C0   [reconstructed]
// Submits the 12-byte table entry selected by self+0x118 of the object at
// owner+0xC0: allocates the 0x20-byte block at obj+0x13C, merges the owner
// state (004C20E0), bails when self+0x114 + merged size exceeds self+0x110,
// stores the table entry (004C27C0), copies owner+0xD8 into self+0x11C when
// non-zero, renders (004C2870 with ESI = owner, EDI = self) and finally
// dispatches on one byte of the owner's +0xF8 sub-object.
// @lift 004C25C0
// @this eax   (eax = self; [ebp+8] = owner)
// @class VfxSubmitState
// @branches 5
// @indirect 0
void vfx_submit_record_004C25C0(VfxSubmitState *self, void *owner)
{
    uint8_t *owner_bytes = reinterpret_cast<uint8_t *>(owner);
    uint8_t *obj = *reinterpret_cast<uint8_t **>(owner_bytes + 0xC0);   // +0xC0
    if (!obj)
        return;

    uint32_t *entry = reinterpret_cast<uint32_t *>(obj + 0x150) + self->field_118 * 3;  // +0x150, +0x118
    if (!entry)
        return;

    uint8_t *local = obj + 0x13C;               // +0x13C
    guest::pool_alloc_0x20_004BF450(local);
    const uint32_t merged = static_cast<uint32_t>(guest::vfx_particle_state_merge_004C20E0(owner));
    if (self->field_114 + merged > self->field_110)   // +0x114, +0x110
        return;

    guest::table_parse_store_004C27C0(obj);
    const uint8_t flag = owner_bytes[0xD8];     // +0xD8
    if (flag)
        self->field_11C = flag;                 // +0x11C

    vfx_render_object_004C2870(reinterpret_cast<VfxParticleSlot *>(owner),
                               reinterpret_cast<VfxLayer *>(self));

    uint8_t *sub = *reinterpret_cast<uint8_t **>(obj + 0xF8);   // +0xF8
    const uint32_t byte_off = *reinterpret_cast<uint32_t *>(sub + 0x9C) +
                              *reinterpret_cast<uint32_t *>(sub + 0x8C);
    if (sub[byte_off] == 0)
        guest::vfx__helper_008A3ED0(local);
    else
        guest::vfx__helper_008A3F60(local);
}
// ---------------------------------------------------------------------------
// 004D95D0 vfx__helper_004D95D0   [reconstructed]
// Argument-forwarding dispatch driven by the +0xF8 sub-object of a14:
// when the computed flag byte is non-zero it sorts and builds the 0x1C8 list,
// else it either sorts and builds a render record or only builds the record.
// ABI: EDI = eax_obj at entry, ESI = a register argument (forwarded as the
// first stack argument of the 005C5A80 calls), stack args a8..a1C.
// @lift 004D95D0
// @this eax
// @class VfxParamBlob
// @branches 2
// @indirect 0
void vfx__helper_004D95D0(void *eax_obj, uint32_t a8, uint32_t aC, uint32_t a10,
                          uint32_t a14, uint32_t a18, uint32_t a1C)
{
    uint8_t *a14_bytes = reinterpret_cast<uint8_t *>(reinterpret_cast<uintptr_t>(a14));
    VfxParamBlob *sub = *reinterpret_cast<VfxParamBlob **>(a14_bytes + 0xF8);
    const uint32_t off = sub->field_9C + sub->field_8C;

    if (reinterpret_cast<uint8_t *>(sub)[off]) {
        guest::sort_records_468_005BB300(a8);
        guest::render_list_build_468_005BB470(a8, eax_obj, a10, a14, a18);
        return;
    }

    VfxParamBlob *flag_obj = reinterpret_cast<VfxParamBlob *>(reinterpret_cast<uintptr_t>(aC));
    if (flag_obj->field_54) {
        guest::sort_records_468_005BB300(a8);
        guest::render_list_node_005C5A80(reinterpret_cast<VfxRenderOut *>(reinterpret_cast<uintptr_t>(a1C)),
                                         reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a18)),
                                         reinterpret_cast<VfxOwnerHolder *>(reinterpret_cast<uintptr_t>(a14)));
    } else {
        guest::render_list_node_005C5A80(reinterpret_cast<VfxRenderOut *>(reinterpret_cast<uintptr_t>(a1C)),
                                         reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a18)),
                                         reinterpret_cast<VfxOwnerHolder *>(reinterpret_cast<uintptr_t>(a14)));
    }
}
// ---------------------------------------------------------------------------
// 004D9BB0 vfx__helper_004D9BB0   [reconstructed]
// Sibling of 004D95D0 using 005C5610/005C5780 instead of 005BB300/005BB470.
// @lift 004D9BB0
// @this eax
// @class VfxParamBlob
// @branches 2
// @indirect 0
void vfx__helper_004D9BB0(void *eax_obj, uint32_t a8, uint32_t aC, uint32_t a10,
                          uint32_t a14, uint32_t a18, uint32_t a1C)
{
    uint8_t *a14_bytes = reinterpret_cast<uint8_t *>(reinterpret_cast<uintptr_t>(a14));
    VfxParamBlob *sub = *reinterpret_cast<VfxParamBlob **>(a14_bytes + 0xF8);
    const uint32_t off = sub->field_9C + sub->field_8C;

    if (reinterpret_cast<uint8_t *>(sub)[off]) {
        guest::sort_records_340_005C5610(a8);
        guest::network__member_005C5780(a8, eax_obj, a10, a14, a18);
        return;
    }

    VfxParamBlob *flag_obj = reinterpret_cast<VfxParamBlob *>(reinterpret_cast<uintptr_t>(aC));
    if (flag_obj->field_54) {
        guest::sort_records_340_005C5610(a8);
        guest::render_list_node_005C5A80(reinterpret_cast<VfxRenderOut *>(reinterpret_cast<uintptr_t>(a1C)),
                                         reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a18)),
                                         reinterpret_cast<VfxOwnerHolder *>(reinterpret_cast<uintptr_t>(a14)));
    } else {
        guest::render_list_node_005C5A80(reinterpret_cast<VfxRenderOut *>(reinterpret_cast<uintptr_t>(a1C)),
                                         reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a10)),
                                         reinterpret_cast<VfxRenderSrc *>(reinterpret_cast<uintptr_t>(a18)),
                                         reinterpret_cast<VfxOwnerHolder *>(reinterpret_cast<uintptr_t>(a14)));
    }
}
}
