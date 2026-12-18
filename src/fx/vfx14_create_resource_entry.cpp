// vfx14_create_resource_entry.cpp - B14-fx continuation 14, group `vfx`.
// 005E597D: standalone entry into the tail of
// clVfxManager__create_resource_005E5900 (the head 005E5900/005E5941 is
// reconstructed in cont-vfx11, vfx11_manager_create.cpp). The PE shows the
// only entry: 005E59CB `mov esi, [esi]` / `jmp 0x5e597d`, taken when the
// pending-vector search found the entry; the fall-through from a failed
// search arrives with ESI = 0 (005E597B `xor esi, esi`).
#include "mkdx/fx/vfx14.h"
namespace mkdx::fx {
namespace {

// The two pointer vectors live in the pool at +0x3A0 (loaded) and +0x3B0
// (pending), as established by cont-vfx11 for 005E5900.
inline VfxVector *loaded_vector(clVfxPool *pool)
{
    return reinterpret_cast<VfxVector *>(reinterpret_cast<uint8_t *>(pool) + 0x3A0);
}

inline VfxVector *pending_vector(clVfxPool *pool)
{
    return reinterpret_cast<VfxVector *>(reinterpret_cast<uint8_t *>(pool) + 0x3B0);
}

} // namespace
// ---------------------------------------------------------------------------
// 005E597D vfx_cache_commit_005E597D   [reconstructed]
// Inherited frame (from 005E5900): EBX = clVfxManager, EBP = its frame,
// ESI = the found cache entry or 0. The frame's [ebp+8] (the manager argument)
// is overwritten with the entry / new node and read back later as the result.
//
// 1. entry != 0 and flag14 != 0: return the entry unchanged;
// 2. entry != 0 and flag14 == 0: append the entry to the loaded vector
//    (005E3DB0), erase its first occurrence from the pending vector with a
//    memmove through [0x9434BC] and end -= 4, return the entry;
// 3. entry == 0: build a 4-byte node holding a 0x30-byte child (ten dwords
//    zeroed), load the resource through 005E2060(name /*EDX*/, child, arg10,
//    arg18), append the node to the vector selected by the flag, clear
//    manager->flag_3C and return the node.
// @lift 005E597D
// @this ebx   (inherited: the manager; there is no incoming ecx)
// @class clVfxManager
// @branches 9
// @indirect 1
uint8_t *vfx_cache_commit_005E597D(clVfxManager *self, VfxCreateResourceArgs &args,
                                   uint8_t *entry)
{
    clVfxPool *pool = static_cast<clVfxPool *>(self->pool);         // +0x38
    VfxVector *loaded = loaded_vector(pool);
    VfxVector *pending = pending_vector(pool);

    args.node = entry;                                             // [ebp+8] = entry
    if (entry != nullptr && args.flag_14 == 0) {
        // Move the entry from pending to loaded.
        uint8_t *slot = entry;
        vfx_cache_insert(loaded, &slot);
        uint32_t *begin = pending->begin_00;
        uint32_t *end = pending->end_04;
        uint32_t *pos = begin;
        while (pos != end &&
               *pos != static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry)))
            ++pos;
        if (pos != end) {
            // 005E59DF: memmove(pos, pos + 1, (end - (pos + 1)) * 4).
            uint32_t bytes = static_cast<uint32_t>(end - (pos + 1)) * 4;
            using MemmoveFn = void *(*)(void *, const void *, uint32_t);
            reinterpret_cast<MemmoveFn>(g_9434BC)(pos, pos + 1, bytes);
            pending->end_04 = end - 1;
        }
    }
    if (entry != nullptr)
        return entry;                                              // L_005E59F2

    // L_005E59FA: build the cache node.
    uint8_t *node = static_cast<uint8_t *>(guest::operator_new(4));
    if (node != nullptr) {
        uint8_t *child = static_cast<uint8_t *>(guest::operator_new(0x30));
        if (child != nullptr) {
            *reinterpret_cast<uint32_t *>(child + 0x00) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x04) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x08) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x0C) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x14) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x18) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x1C) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x24) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x28) = 0;
            *reinterpret_cast<uint32_t *>(child + 0x2C) = 0;
            *reinterpret_cast<uint8_t **>(node) = child;
        } else {
            *reinterpret_cast<uint8_t **>(node) = nullptr;
        }
    }
    // 005E5A51: read without a null check (a failed first allocation would
    // fault here in the original too).
    args.node = node;                            // [ebp+8] = node (005E5A4E)
    uint8_t *child = *reinterpret_cast<uint8_t **>(node);
    // push arg18, push arg10, push child; EDX = name.
    guest::clVfxManager__load_bmsln(args.name, child, args.arg_10, args.arg_18);
    if (args.flag_14 == 0)
        vfx_cache_insert(loaded, &node);
    else
        vfx_cache_insert(pending, &node);
    self->flag_3C = 0;                                              // +0x3C
    return node;
}
}
