// vfx4_record_build_a.cpp - B14-fx continuation 4, group `vfx`.
// Instance-list builders, reconstructed from the lifted bodies (lift/<VA>.c)
// following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Family shape (4 instances; the owner offsets of 004CDF90/004CF740 are
// shifted by -4 and each instance calls its own register/init pair): EAX = owner (this), [ebp+8] = emitter
// parameter block, ret 4. The owner holds a 0x60-stride array of list
// records; each record gets `spawn` new entries appended to its ring:
//   n     = 004DC850(list, param, &owner->ADDR, owner->04)  (EAX = owner->08)
//   carry = owner->FRAC + n * param->E4; spawn = (int)carry; owner->FRAC = frac
//   spawn = min(spawn, owner->LIMIT)
//   grow  = list->cursor - list->lo + spawn
//   grow > 0: 004D52A0 fills [lo,cursor) and [slot38,slot38+grow),
//             004D50B0 registers the same two ranges
//   else:     004D52A0 fills [cursor,cursor+spawn),
//             004D50B0 registers [cursor,cursor+spawn)
//   list->cursor += spawn, wrapped down to >= list->lo by owner->LIMIT
//   list->count += spawn, clamped to owner->LIMIT
#include "mkdx/fx/vfx4.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CC990 vfx_instance_record_build_004CC990   [reconstructed]
// Owner roles: count +0x40, list base +0x2C, fraction +0x54, ring limit +0x34, address +0x58; call argument dwords +0x04/+0x08 unchanged.
// @lift 004CC990
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CC990(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_2C);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_2C + owner->field_40 * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_58, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_54;
        int32_t spawn = guest::KEEP_ftol2(carry);         // st0 -> int, st0 kept
        owner->field_54 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;                                     // next list record
        int32_t limit = static_cast<int32_t>(owner->field_34);
        if (spawn > limit)                                // signed clamp
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t grow = cursor - lo + spawn;
        if (grow > 0) {
            // ECX = &list->slot_34 for the first call, slot_38+grow for the second
            guest::vfx_instance_record_init_004D52A0(owner, cursor, lo, &list->slot_34);
            guest::vfx_instance_record_init_004D52A0(owner, list->slot_38,
                                                     list->slot_38 + grow, &list->slot_34);
            guest::vfx_hash_table_register_004D50B0(cursor, lo);
            guest::vfx_hash_table_register_004D50B0(list->slot_38, list->slot_38 + grow);
        } else {
            // ECX = cursor
            guest::vfx_instance_record_init_004D52A0(owner, spawn + grow, cursor, &list->slot_34);
            guest::vfx_hash_table_register_004D50B0(cursor, cursor + spawn);
        }

        list->cursor_40 += static_cast<uint32_t>(spawn);
        while (static_cast<int32_t>(list->lo_3C) <= static_cast<int32_t>(list->cursor_40))
            list->cursor_40 -= owner->field_34;
        list->count_44 += static_cast<uint32_t>(spawn);
        if (static_cast<int32_t>(list->count_44) > limit)
            list->count_44 = static_cast<uint32_t>(limit);
    }
}
// ---------------------------------------------------------------------------
// 004CD460 vfx_instance_record_build_004CD460   [reconstructed]
// Owner roles: count +0x40, list base +0x2C, fraction +0x54, ring limit +0x34, address +0x58; call argument dwords +0x04/+0x08 unchanged.
// @lift 004CD460
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CD460(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_2C);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_2C + owner->field_40 * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_58, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_54;
        int32_t spawn = guest::KEEP_ftol2(carry);         // st0 -> int, st0 kept
        owner->field_54 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;                                     // next list record
        int32_t limit = static_cast<int32_t>(owner->field_34);
        if (spawn > limit)                                // signed clamp
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t grow = cursor - lo + spawn;
        if (grow > 0) {
            // ECX = &list->slot_34 for the first call, slot_38+grow for the second
            guest::vfx_instance_record_init_004D57A0(owner, cursor, lo, &list->slot_34);
            guest::vfx_instance_record_init_004D57A0(owner, list->slot_38,
                                                     list->slot_38 + grow, &list->slot_34);
            guest::vfx_hash_table_register_004D55A0(cursor, lo);
            guest::vfx_hash_table_register_004D55A0(list->slot_38, list->slot_38 + grow);
        } else {
            // ECX = cursor
            guest::vfx_instance_record_init_004D57A0(owner, spawn + grow, cursor, &list->slot_34);
            guest::vfx_hash_table_register_004D55A0(cursor, cursor + spawn);
        }

        list->cursor_40 += static_cast<uint32_t>(spawn);
        while (static_cast<int32_t>(list->lo_3C) <= static_cast<int32_t>(list->cursor_40))
            list->cursor_40 -= owner->field_34;
        list->count_44 += static_cast<uint32_t>(spawn);
        if (static_cast<int32_t>(list->count_44) > limit)
            list->count_44 = static_cast<uint32_t>(limit);
    }
}
// ---------------------------------------------------------------------------
// 004CDF90 vfx_instance_record_build_004CDF90   [reconstructed]
// Owner roles: count +0x3C, list base +0x28, fraction +0x50, ring limit +0x30, address +0x54; call argument dwords +0x04/+0x08 unchanged.
// @lift 004CDF90
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CDF90(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_28);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_28 + owner->field_3C * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_54, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_50;
        int32_t spawn = guest::KEEP_ftol2(carry);         // st0 -> int, st0 kept
        owner->field_50 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;                                     // next list record
        int32_t limit = static_cast<int32_t>(owner->field_30);
        if (spawn > limit)                                // signed clamp
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t grow = cursor - lo + spawn;
        if (grow > 0) {
            // ECX = &list->slot_34 for the first call, slot_38+grow for the second
            guest::vfx_instance_record_init_004D5C90(owner, cursor, lo, &list->slot_34);
            guest::vfx_instance_record_init_004D5C90(owner, list->slot_38,
                                                     list->slot_38 + grow, &list->slot_34);
            guest::vfx_matrix_batch_004D5AA0(cursor, lo);
            guest::vfx_matrix_batch_004D5AA0(list->slot_38, list->slot_38 + grow);
        } else {
            // ECX = cursor
            guest::vfx_instance_record_init_004D5C90(owner, spawn + grow, cursor, &list->slot_34);
            guest::vfx_matrix_batch_004D5AA0(cursor, cursor + spawn);
        }

        list->cursor_40 += static_cast<uint32_t>(spawn);
        while (static_cast<int32_t>(list->lo_3C) <= static_cast<int32_t>(list->cursor_40))
            list->cursor_40 -= owner->field_30;
        list->count_44 += static_cast<uint32_t>(spawn);
        if (static_cast<int32_t>(list->count_44) > limit)
            list->count_44 = static_cast<uint32_t>(limit);
    }
}
// ---------------------------------------------------------------------------
// 004CF740 vfx_instance_record_build_004CF740   [reconstructed]
// Owner roles: count +0x3C, list base +0x28, fraction +0x50, ring limit +0x30, address +0x54; call argument dwords +0x04/+0x08 unchanged.
// @lift 004CF740
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CF740(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_28);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_28 + owner->field_3C * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_54, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_50;
        int32_t spawn = guest::KEEP_ftol2(carry);         // st0 -> int, st0 kept
        owner->field_50 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;                                     // next list record
        int32_t limit = static_cast<int32_t>(owner->field_30);
        if (spawn > limit)                                // signed clamp
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t grow = cursor - lo + spawn;
        if (grow > 0) {
            // ECX = &list->slot_34 for the first call, slot_38+grow for the second
            guest::vfx_instance_record_init_004D65F0(owner, cursor, lo, &list->slot_34);
            guest::vfx_instance_record_init_004D65F0(owner, list->slot_38,
                                                     list->slot_38 + grow, &list->slot_34);
            guest::vfx_hash_table_register_004D6400(cursor, lo);
            guest::vfx_hash_table_register_004D6400(list->slot_38, list->slot_38 + grow);
        } else {
            // ECX = cursor
            guest::vfx_instance_record_init_004D65F0(owner, spawn + grow, cursor, &list->slot_34);
            guest::vfx_hash_table_register_004D6400(cursor, cursor + spawn);
        }

        list->cursor_40 += static_cast<uint32_t>(spawn);
        while (static_cast<int32_t>(list->lo_3C) <= static_cast<int32_t>(list->cursor_40))
            list->cursor_40 -= owner->field_30;
        list->count_44 += static_cast<uint32_t>(spawn);
        if (static_cast<int32_t>(list->count_44) > limit)
            list->count_44 = static_cast<uint32_t>(limit);
    }
}
}
