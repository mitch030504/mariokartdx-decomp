// vfx11_manager_create.cpp - B14-fx continuation 11, group `vfx`.
// 005E5900 (clVfxManager::create resource) and its alternate entry 005E5941:
// name lookup in two pointer vectors of the pool, then either a cache move or
// node creation through load_bmsln.
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
namespace {

// The two pointer vectors live in the pool at +0x3A0 (loaded) and +0x3B0
// (pending). The corpus calls the six dwords at +0x3A0 a pointer array; the
// begin/end pairs read here prove two vector triples.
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
// 005E5900 clVfxManager__create_resource_005E5900   [reconstructed]
// Stack ABI (ret 0x14): [ebp+8] = clVfxManager, [ebp+0xC] = name key,
// [ebp+0x10] = arg10, [ebp+0x14] = byte flag, [ebp+0x18] = arg18.
//
// 1. search the loaded vector (pool+0x3A0) for the name; a hit is returned;
// 2. search the pending vector (pool+0x3B0);
// 3. a hit there is returned when the flag is set, otherwise it is moved to
//    the loaded vector: 005E3DB0 appends it, then its first occurrence in
//    the pending vector is erased with a memmove through [0x9434BC] and
//    end -= 4;
// 4. no hit: node = operator_new(4), child = operator_new(0x30) with the
//    dwords at +0x00/+0x04/+0x08/+0x0C/+0x14/+0x18/+0x1C/+0x24/+0x28/+0x2C
//    zeroed, node->child = child; 005E2060(name /*EDX*/, child, arg10,
//    arg18) loads the resource, the node is appended to the vector selected
//    by the flag, manager->flag_3C is cleared and the node is returned.
// @lift 005E5900
// @this ebx   (ebx = [ebp+8], the manager; there is no incoming ecx)
// @class clVfxManager
// @branches 16
// @indirect 1
uint8_t *clVfxManager__create_resource_005E5900(clVfxManager *self, void *name,
                                                uint32_t arg10, uint8_t flag14,
                                                uint32_t arg18)
{
    // The stack cookie (g_A57ABC) is compiler bookkeeping.
    clVfxPool *pool = static_cast<clVfxPool *>(self->pool);         // +0x38
    VfxVector *loaded = loaded_vector(pool);
    VfxVector *pending = pending_vector(pool);

    uint8_t *entry = nullptr;
    for (uint32_t *p = loaded->begin_00; p != loaded->end_04; ++p) {  // +0x3A0
        uint8_t *candidate = reinterpret_cast<uint8_t *>(*p);
        // 005E26C0: ECX = *entry, EDX = name.
        if (static_cast<bool>(guest::vfx_record_name_equal(
                *reinterpret_cast<void **>(candidate), name))) {
            entry = candidate;
            break;
        }
    }
    if (entry != nullptr)
        return entry;

    for (uint32_t *p = pending->begin_00; p != pending->end_04; ++p) {  // +0x3B0
        uint8_t *candidate = reinterpret_cast<uint8_t *>(*p);
        // 005E26C0: ECX = *entry, EDX = name.
        if (static_cast<bool>(guest::vfx_record_name_equal(
                *reinterpret_cast<void **>(candidate), name))) {
            entry = candidate;
            break;
        }
    }

    // L_005E597D
    if (entry != nullptr) {
        if (flag14 != 0)
            return entry;
        // Move the entry from the pending to the loaded vector. 005E3DB0
        // stores the dword pointed to by its second argument.
        uint8_t *slot = entry;
        vfx_cache_insert(loaded, &slot);
        uint32_t *begin = pending->begin_00;
        uint32_t *end = pending->end_04;
        uint32_t *pos = begin;
        while (pos != end && *pos != static_cast<uint32_t>(
                                    reinterpret_cast<uintptr_t>(entry)))
            ++pos;
        if (pos != end) {
            // 005E59DF: memmove(pos, pos + 1, (end - (pos + 1)) * 4).
            uint32_t bytes = static_cast<uint32_t>(end - (pos + 1)) * 4;
            using MemmoveFn = void *(*)(void *, const void *, uint32_t);
            reinterpret_cast<MemmoveFn>(g_9434BC)(pos, pos + 1, bytes);
            pending->end_04 = end - 1;
        }
        return entry;
    }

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
    uint8_t *child = *reinterpret_cast<uint8_t **>(node);
    // push arg18, push arg10, push child; EDX = name.
    guest::clVfxManager__load_bmsln(name, child, arg10, arg18);
    if (flag14 == 0)
        vfx_cache_insert(loaded, &node);
    else
        vfx_cache_insert(pending, &node);
    self->flag_3C = 0;                                               // +0x3C
    return node;
}
// ---------------------------------------------------------------------------
// 005E5941 clVfxManager__create_from_005E5941   [reconstructed]
// Alternate entry into the tail of 005E5900 (same frame and return):
// EAX = cache entry (live-in, 0 when the loaded-list search failed),
// EBX = clVfxManager, the stack arguments are the ones of 005E5900.
// It searches the pending vector, moves or returns the hit, or creates the
// node exactly like 005E5900.
// @lift 005E5941
// @this ebx   (the manager; EAX carries the entry)
// @class clVfxManager
// @branches 13
// @indirect 1
uint8_t *clVfxManager__create_from_005E5941(uint8_t *entry,
                                            clVfxManager *self, void *name,
                                            uint32_t arg10, uint8_t flag14,
                                            uint32_t arg18)
{
    if (entry != nullptr)
        return entry;

    clVfxPool *pool = static_cast<clVfxPool *>(self->pool);         // +0x38
    VfxVector *loaded = loaded_vector(pool);
    VfxVector *pending = pending_vector(pool);

    for (uint32_t *p = pending->begin_00; p != pending->end_04; ++p) {  // +0x3B0
        uint8_t *candidate = reinterpret_cast<uint8_t *>(*p);
        // 005E26C0: ECX = *entry, EDX = name.
        if (static_cast<bool>(guest::vfx_record_name_equal(
                *reinterpret_cast<void **>(candidate), name))) {
            entry = candidate;
            break;
        }
    }

    // L_005E597D
    if (entry != nullptr) {
        if (flag14 != 0)
            return entry;
        uint8_t *slot = entry;
        vfx_cache_insert(loaded, &slot);
        uint32_t *begin = pending->begin_00;
        uint32_t *end = pending->end_04;
        uint32_t *pos = begin;
        while (pos != end && *pos != static_cast<uint32_t>(
                                    reinterpret_cast<uintptr_t>(entry)))
            ++pos;
        if (pos != end) {
            uint32_t bytes = static_cast<uint32_t>(end - (pos + 1)) * 4;
            using MemmoveFn = void *(*)(void *, const void *, uint32_t);
            reinterpret_cast<MemmoveFn>(g_9434BC)(pos, pos + 1, bytes);
            pending->end_04 = end - 1;
        }
        return entry;
    }

    // L_005E59FA: the same node construction as 005E5900.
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
    uint8_t *child = *reinterpret_cast<uint8_t **>(node);
    guest::clVfxManager__load_bmsln(name, child, arg10, arg18);
    if (flag14 == 0)
        vfx_cache_insert(loaded, &node);
    else
        vfx_cache_insert(pending, &node);
    self->flag_3C = 0;                                               // +0x3C
    return node;
}
}
