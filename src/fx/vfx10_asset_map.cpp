// vfx10_asset_map.cpp - B14-fx continuation 10, group `vfx`.
// 005E70F0: insert-or-find in the clVfx asset map.
#include "mkdx/fx/vfx10.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E70F0 vfx_asset_map_insert_005E70F0   [reconstructed, partially uncertain]
// ECX = key (the hash function 005EA220 hashes it), [ebp+8] = hash table,
// [ebp+0xC] = value, [ebp+0x10] = owner used by the insert helpers.
//
// 1. lookup(table, key, &found) through 005E7690;
// 2. if found != table->field_04 (not the end sentinel):
//      node = 005E7340(found + 0x28); if (!node) node = 005E7340(found + 0x40);
//      if (node) { 005E7C30(node); return node; }
// 3. insert path:
//      slot = 005E7450(owner); *slot = value;
//      created = 0089CFA0(&g_EC2A50, value + 0xA0);   // Root__create
//      link = 005E7450(owner, created, <post-call ECX>);
//      005E7300(link + 0x1C);
//      return created.
// The frame is 8-byte aligned (and esp, 0xFFFFFFF8) and carries an SEH frame,
// neither of which changes the data flow.
// @lift 005E70F0
// @branches 4
// @indirect 0
uint8_t *vfx_asset_map_insert_005E70F0(uint8_t *table, uint32_t value,
                                       uint8_t *owner)
{
    uint8_t *found = nullptr;                                    // [esp+0xC]
    // ECX = key, stack: table, &found.
    guest::vfx_asset_map_helper_005E7690(table, &found);
    if (found != *reinterpret_cast<uint8_t **>(table + 0x04)) {   // +0x04
        uint8_t *node = static_cast<uint8_t *>(
            guest::std_list_length_error_005E7340(found + 0x28));
        if (node == nullptr) {
            node = static_cast<uint8_t *>(
                guest::std_list_length_error_005E7340(found + 0x40));
        }
        if (node != nullptr) {
            // ECX = node (not established beyond the call).
            guest::UpdateInfo__vtable_init_005E7C30(node);
            return node;
        }
    }

    // Insert path. ECX = owner.
    uint8_t *slot = static_cast<uint8_t *>(
        guest::std_list_length_error_005E7450(owner));
    *reinterpret_cast<uint32_t *>(slot) = value;
    // Root__create(&g_EC2A50, value + 0xA0) - ECX is left over from the
    // previous call and is pushed again for the second 005E7450.
    uint8_t *created = static_cast<uint8_t *>(
        guest::Root__create(&g_EC2A50, value + 0xA0));
    uint8_t *link = static_cast<uint8_t *>(
        guest::std_list_length_error_005E7450(owner, created));
    guest::std_list_length_error_005E7300(link + 0x1C);
    return created;
}
}
