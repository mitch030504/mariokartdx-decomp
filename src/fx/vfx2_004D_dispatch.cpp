// vfx2_004D_dispatch.cpp - B14-fx continuation 2, group `vfx`.
// Per-element type dispatcher in the 004D range, reconstructed from the
// lifted body (lift/004D37A0.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D37A0 vfx_type_update_004D37A0   [reconstructed]
// ECX = owner object, EAX = argument forwarded to the per-type handlers,
// ret 4. When owner+0xCC is non-zero and the entry table (+0x04 pointer,
// +0x10 count, +0x14 array) has entries, walks min(count, 0x40) indices from
// the 16-bit list at owner+0x18: each entry index is biased by owner+0xCC,
// the element's type byte is read from the table at 0x4D38B7 and dispatched
// through the 11-entry jump table at 0x4D3888 to the matching per-type
// handler. The handler cases only set registers and call the 004C4xxx helper
// family (or 004D0D70); the case comparisons are the lift's switch lowering,
// which is why @branches is 15.
// @lift 004D37A0
// @this ecx
// @class VfxDispatchOwner
// @branches 15
// @indirect 0
// @delegatedGlobals 0x4D3818 0x4D3822 0x4D382B 0x4D3834 0x4D383D 0x4D3844 0x4D384D 0x4D3856 0x4D385F 0x4D3869 0x4D3871 0x4D3888
// Jump-table targets referenced by the lift (code addresses, kept as guest
// globals): g_4D3818 g_4D3822 g_4D382B g_4D3834 g_4D383D g_4D3844 g_4D384D
// g_4D3856 g_4D385F g_4D3869 g_4D3871; the table itself is g_4D3888.
void vfx_type_update_004D37A0(VfxDispatchOwner *self, uint32_t arg)
{
    if (self->field_CC == 0)                     // +0xCC
        return;

    uint8_t *entry = reinterpret_cast<uint8_t *>(self->field_04);  // +0x04
    uint32_t entry_count = *reinterpret_cast<uint32_t *>(entry + 0x10);
    uint32_t limit = 0x40;
    if (static_cast<int32_t>(entry_count - 0x40) < 0)
        limit = entry_count;
    if (limit == 0)
        return;

    uint16_t *index = reinterpret_cast<uint16_t *>(
        reinterpret_cast<uint8_t *>(self) + 0x18);
    uint32_t *array = *reinterpret_cast<uint32_t **>(entry + 0x14);
    const uint8_t *type_table =
        reinterpret_cast<const uint8_t *>(&g_4D38B7);  // 0x4D38B7

    for (uint32_t i = 0; i < limit; ++i) {
        uint32_t element_index =
            static_cast<int16_t>(index[i]) + self->field_CC;  // +0xCC
        uint32_t element = array[i];
        uint32_t type_source = *reinterpret_cast<uint32_t *>(element);
        uint8_t type = type_table[type_source];

        switch (type) {
        case 0:
            guest::vfx_billboard_from_screen_004C46A0(
                element_index, arg);            // ECX = index, [esp] = arg
            break;
        case 1:
            guest::vfx__helper(element_index, arg);  // ESI = index
            break;
        case 2:
            guest::vfx__helper_004C4770(element_index, arg);  // ESI = arg
            break;
        case 3:
            guest::get_field_0x24_004C47C0(element_index, arg);  // ESI = arg
            break;
        case 4:
            guest::set_field_0x114_004C4800(element_index, arg);
            break;
        case 5:
            guest::vfx__helper_004C4840(element_index, arg);  // ESI = index
            break;
        case 6:
            guest::get_field_0x34_004C4890(element_index, arg);  // ESI = index
            break;
        case 7:
            guest::vfx_particle_ground_004D0D70(element_index, arg);
            break;
        case 8:
            guest::vfx_billboard_from_screen_004C52A0(
                element_index, arg);            // ECX = index, [esp] = arg
            break;
        case 9:
            guest::vfx_billboard_from_screen_004C53E0(
                element_index, arg);            // ECX = index, [esp] = arg
            break;
        default:
            break;                              // case 10 falls to the loop tail
        }
        ++index;
    }
}
}
