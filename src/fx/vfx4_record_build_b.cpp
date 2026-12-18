// vfx4_record_build_b.cpp - B14-fx continuation 4, group `vfx`.
// Instance-list builders (second shape), reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Family shape (4 instances; 004CE0B0/004CF860 shift the owner offsets by -4
// and each instance calls its own register/init pair): EAX = owner (this),
// [ebp+8] = emitter parameter block, ret 4. Same ring-buffer append as the
// 004CC990 shape, but the walker points at record+0x38 and the record also
// carries the bookkeeping dwords at +0x14..+0x20 that the calls update.
#include "mkdx/fx/vfx4.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CCAB0 vfx_instance_record_build_004CCAB0   [reconstructed]
// Owner roles: count +0x40, list base +0x2C, fraction +0x54, ring limit +0x34, address +0x58; call argument dwords +0x04/+0x08 unchanged.
// The record passed to the init helper is the stride base (walker-0x38).
// @lift 004CCAB0
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CCAB0(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_2C);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_2C + owner->field_40 * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_58, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_54;
        int32_t spawn = guest::KEEP_ftol2(carry);          // st0 -> int, st0 kept
        owner->field_54 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;
        int32_t limit = static_cast<int32_t>(owner->field_34);
        if (spawn > limit)
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t cnt = cursor - lo + spawn;
        if (cnt > 0) {
            // ECX = list for the first call, cursor+cnt for the second
            list->flag_26 = 1;
            guest::vfx_instance_record_init_004D5130(owner, list->cursor_40, list->lo_3C, &list->slot_34, list);
            guest::vfx_instance_record_init_004D5130(owner, list->slot_38, list->slot_38 + cnt, &list->slot_34, list);
            guest::vfx_hash_table_register_004D50B0(list->cursor_40, list->lo_3C);
            guest::vfx_hash_table_register_004D50B0(list->slot_38, list->slot_38 + cnt);
            list->field_14 = list->cursor_40;
            list->field_18 = list->lo_3C;
            list->field_1C = list->cursor_40;
            list->field_20 = list->cursor_40 + cnt;
        } else {
            guest::vfx_instance_record_init_004D5130(owner, cnt, spawn + cnt, &list->slot_34);
            guest::vfx_hash_table_register_004D50B0(list->cursor_40, list->cursor_40 + spawn);
            list->field_14 = static_cast<uint32_t>(cnt);
            list->field_18 = static_cast<uint32_t>(spawn + cnt);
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
// 004CD580 vfx_instance_record_build_004CD580   [reconstructed]
// Owner roles: count +0x40, list base +0x2C, fraction +0x54, ring limit +0x34, address +0x58; call argument dwords +0x04/+0x08 unchanged.
// The record passed to the init helper is the stride base (walker-0x38).
// @lift 004CD580
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CD580(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_2C);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_2C + owner->field_40 * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_58, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_54;
        int32_t spawn = guest::KEEP_ftol2(carry);          // st0 -> int, st0 kept
        owner->field_54 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;
        int32_t limit = static_cast<int32_t>(owner->field_34);
        if (spawn > limit)
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t cnt = cursor - lo + spawn;
        if (cnt > 0) {
            // ECX = list for the first call, cursor+cnt for the second
            list->flag_26 = 1;
            guest::vfx_instance_record_init_004D5630(owner, list->cursor_40, list->lo_3C, &list->slot_34, list);
            guest::vfx_instance_record_init_004D5630(owner, list->slot_38, list->slot_38 + cnt, &list->slot_34, list);
            guest::vfx_hash_table_register_004D55A0(list->cursor_40, list->lo_3C);
            guest::vfx_hash_table_register_004D55A0(list->slot_38, list->slot_38 + cnt);
            list->field_14 = list->cursor_40;
            list->field_18 = list->lo_3C;
            list->field_1C = list->cursor_40;
            list->field_20 = list->cursor_40 + cnt;
        } else {
            guest::vfx_instance_record_init_004D5630(owner, cnt, spawn + cnt, &list->slot_34);
            guest::vfx_hash_table_register_004D55A0(list->cursor_40, list->cursor_40 + spawn);
            list->field_14 = static_cast<uint32_t>(cnt);
            list->field_18 = static_cast<uint32_t>(spawn + cnt);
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
// 004CE0B0 vfx_instance_record_build_004CE0B0   [reconstructed]
// Owner roles: count +0x3C, list base +0x28, fraction +0x50, ring limit +0x30, address +0x54; call argument dwords +0x04/+0x08 unchanged.
// The record passed to the init helper is the stride base (walker-0x38).
// @lift 004CE0B0
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CE0B0(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_28);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_28 + owner->field_3C * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_54, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_50;
        int32_t spawn = guest::KEEP_ftol2(carry);          // st0 -> int, st0 kept
        owner->field_50 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;
        int32_t limit = static_cast<int32_t>(owner->field_30);
        if (spawn > limit)
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t cnt = cursor - lo + spawn;
        if (cnt > 0) {
            // ECX = list for the first call, cursor+cnt for the second
            list->flag_26 = 1;
            guest::vfx_instance_record_init_004D5B20(owner, list->cursor_40, list->lo_3C, &list->slot_34, list);
            guest::vfx_instance_record_init_004D5B20(owner, list->slot_38, list->slot_38 + cnt, &list->slot_34, list);
            guest::vfx_matrix_batch_004D5AA0(list->cursor_40, list->lo_3C);
            guest::vfx_matrix_batch_004D5AA0(list->slot_38, list->slot_38 + cnt);
            list->field_14 = list->cursor_40;
            list->field_18 = list->lo_3C;
            list->field_1C = list->cursor_40;
            list->field_20 = list->cursor_40 + cnt;
        } else {
            guest::vfx_instance_record_init_004D5B20(owner, cnt, spawn + cnt, &list->slot_34);
            guest::vfx_matrix_batch_004D5AA0(list->cursor_40, list->cursor_40 + spawn);
            list->field_14 = static_cast<uint32_t>(cnt);
            list->field_18 = static_cast<uint32_t>(spawn + cnt);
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
// 004CF860 vfx_instance_record_build_004CF860   [reconstructed]
// Owner roles: count +0x3C, list base +0x28, fraction +0x50, ring limit +0x30, address +0x54; call argument dwords +0x04/+0x08 unchanged.
// The record passed to the init helper is the stride base (walker-0x38).
// @lift 004CF860
// @this eax
// @class VfxInstanceBuildOwner
// @branches 8
// @indirect 0
void vfx_instance_record_build_004CF860(VfxInstanceBuildOwner *owner, VfxEmitterParam *param)
{
    auto *begin = reinterpret_cast<VfxInstanceList *>(owner->field_28);
    auto *end = reinterpret_cast<VfxInstanceList *>(owner->field_28 + owner->field_3C * 0x60u);
    if (begin == end)
        return;

    for (VfxInstanceList *list = begin; list != end; ++list) {
        int32_t n = guest::network__member_004DC850(owner->field_08, list, param,
                                                   &owner->field_54, owner->field_04);
        float carry = static_cast<float>(n) * param->scale_E4 + owner->field_50;
        int32_t spawn = guest::KEEP_ftol2(carry);          // st0 -> int, st0 kept
        owner->field_50 = carry - static_cast<float>(spawn); // fisub, then fstp
        if (spawn <= 0)
            continue;
        int32_t limit = static_cast<int32_t>(owner->field_30);
        if (spawn > limit)
            spawn = limit;

        int32_t cursor = static_cast<int32_t>(list->cursor_40);
        int32_t lo = static_cast<int32_t>(list->lo_3C);
        int32_t cnt = cursor - lo + spawn;
        if (cnt > 0) {
            // ECX = list for the first call, cursor+cnt for the second
            list->flag_26 = 1;
            guest::vfx_instance_record_init_004D6480(owner, list->cursor_40, list->lo_3C, &list->slot_34, list);
            guest::vfx_instance_record_init_004D6480(owner, list->slot_38, list->slot_38 + cnt, &list->slot_34, list);
            guest::vfx_hash_table_register_004D6400(list->cursor_40, list->lo_3C);
            guest::vfx_hash_table_register_004D6400(list->slot_38, list->slot_38 + cnt);
            list->field_14 = list->cursor_40;
            list->field_18 = list->lo_3C;
            list->field_1C = list->cursor_40;
            list->field_20 = list->cursor_40 + cnt;
        } else {
            guest::vfx_instance_record_init_004D6480(owner, cnt, spawn + cnt, &list->slot_34);
            guest::vfx_hash_table_register_004D6400(list->cursor_40, list->cursor_40 + spawn);
            list->field_14 = static_cast<uint32_t>(cnt);
            list->field_18 = static_cast<uint32_t>(spawn + cnt);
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
