// vfx12_asset_map.cpp - B14-fx continuation 12, group `vfx`.
// 005E7690 vfx_asset_map_find: bucket lookup + intrusive-list walk of the
// asset hash map, comparing the node's wide-string key.
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The wide-string buffer: inline at +0x00 when the capacity is < 8, otherwise
// the heap pointer stored there.
wchar_t *wstring_buffer(VfxWString *s)
{
    return s->capacity_14 < 8 ? s->buffer_00
                              : *reinterpret_cast<wchar_t **>(s->buffer_00);
}


} // namespace
// ---------------------------------------------------------------------------
// 005E7690 vfx_asset_map_find_005E7690   [reconstructed]
// Incoming: ESI = key (std::wstring *), [ebp+8] = map, [ebp+0xC] = out
// iterator (VfxHashNode **); ret 8. The incoming ECX is spilled to the local at
// [ebp-4] but never read before that local is overwritten.
//
// 1. hash = fnv1a_hash(key); bucket = hash & map->mask_20; when
//    map->bucket_count_24 <= bucket the bucket is shifted by
//    -1 - (mask >> 1);
// 2. walk = bucket[0] (the bucket's last node);
// 3. each round: if bucket[0] equals the map's sentinel key (+0x04) the
//    bucket's first node is the sentinel, otherwise it is *bucket[4]->[0]
//    (the bucket points at the last node; its +0x04 is the previous node and
//    [previous] is the first node of the circular list);
// 4. walk == first -> write the sentinel and return;
// 5. compare walk->name_08 (this) against the key buffer and walk's size;
//    not equal -> walk = walk->next_00 and repeat;
// 6. equal -> compare the key (this) against the node's buffer and the key's
//    size; different -> write the sentinel, equal -> write the node.
// @lift 005E7690
// @branches 7
// @indirect 0
void vfx_asset_map_find_005E7690(VfxHashMap *map, VfxHashNode **out,
                                 VfxWString *key)
{
    uint32_t mask = map->mask_20;                                   // +0x20
    uint32_t hash =
        static_cast<uint32_t>(guest::fnv1a_hash_005EA220(
            reinterpret_cast<uintptr_t>(key)));
    uint32_t bucket = hash & mask;
    // 005E76A9: if the bucket is out of range, wrap it.
    if (map->bucket_count_24 > bucket) {                            // +0x24
        // in range
    } else {
        mask >>= 1;
        bucket += 0xFFFFFFFFu - mask;
    }

    VfxHashNode *walk = reinterpret_cast<VfxHashNode *>(
        map->buckets_10[bucket].head_0);                            // +0x10
    VfxHashNode *sentinel = reinterpret_cast<VfxHashNode *>(map->field_04);

    for (;;) {
        VfxHashBucket *entry = &map->buckets_10[bucket];
        VfxHashNode *first;
        if (entry->head_0 == map->field_04) {                       // +0x04
            first = sentinel;
        } else {
            // The bucket stores the last node; [last+4] is its predecessor
            // and [predecessor] the first node of the circular list.
            VfxHashNode *last = entry->node_4;
            first = *reinterpret_cast<VfxHashNode **>(
                reinterpret_cast<uint8_t *>(last) + 4);
        }
        if (walk == first) {
            *out = sentinel;
            return;
        }

        // 005E76D6: compare the node key (this) with the lookup buffer.
        // 00469B00: ECX = &node key, EDX = lookup buffer, EAX = node size
        // (identity from the batch call registry only).
        uint32_t equal_key = static_cast<uint32_t>(
            guest::network_seen_in_caller_cluster_00469B00(
                reinterpret_cast<uintptr_t>(&walk->name_08),
                reinterpret_cast<uintptr_t>(wstring_buffer(key)),
                walk->name_08.size_10));
        if (equal_key != 0) {
            // 005E7702: advance along the intrusive list.
            walk = walk->next_00;
            continue;
        }

        // 005E7704: compare the lookup key (this) with the node buffer.
        uint32_t equal_node = static_cast<uint32_t>(
            guest::network_seen_in_caller_cluster_00469B00(
                reinterpret_cast<uintptr_t>(key),
                reinterpret_cast<uintptr_t>(wstring_buffer(&walk->name_08)),
                key->size_10));
        if (equal_node != 0) {
            *out = sentinel;
            return;
        }
        *out = walk;
        return;
    }
}
}
