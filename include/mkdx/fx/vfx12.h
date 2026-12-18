// vfx12.h - B14-fx continuation 12, group `vfx`.
// Layouts reached by this slice's reconstructions. Field offsets are the ones
// the lifted bodies prove; names are by role and marked LIKELY where the
// corpus has no class. Offsets are relative to each struct's own base.
#pragma once

#include "common.h"
#include "globals.h"
#include "types.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// 005E26C0 / 005E7690: the MSVC basic_string<wchar_t> layout (LIKELY - inferred
// from the buffer-selection code `if (capacity < 8) buffer = this`): the buffer
// occupies +0x00..+0x10 (the inline SSO buffer when the capacity is < 8, the
// heap pointer in [0] otherwise), the size is at +0x10 and the capacity at
// +0x14.
// ---------------------------------------------------------------------------
struct VfxWString {
    wchar_t buffer_00[8];  // +0x00 SSO buffer, or the heap pointer in [0]
    uint32_t size_10;      // +0x10
    uint32_t capacity_14;  // +0x14
};

struct VfxNameOwner {
    uint8_t _reserved_00[0x30];  // +0x00
    VfxWString name_30;         // +0x30
};

// 005E26C0: the record whose +0x00 pointer heads the name object.
struct VfxNameRecord {
    VfxNameOwner *field_00;  // +0x00
};

// ---------------------------------------------------------------------------
// 005E7690: the asset hash map. The bucket array holds 8-byte entries; a bucket
// entry's +0x00 is the last node of its list (or the list sentinel) and +0x04
// is the node the bucket points at. The node is an intrusive list node:
// +0x00 next, +0x04 previous, +0x08 the wstring key. The sentinel key is the
// map's +0x04 dword.
// ---------------------------------------------------------------------------
struct VfxHashNode;

struct VfxHashBucket {
    uint32_t head_0;    // +0x00 key of the pointed node (or the sentinel)
    VfxHashNode *node_4; // +0x04
};

struct VfxHashNode {
    VfxHashNode *next_00;  // +0x00
    VfxHashNode *prev_04;  // +0x04
    VfxWString name_08;    // +0x08
};

struct VfxHashMap {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t field_04;         // +0x04 sentinel key
    uint8_t _reserved_08[0x8];    // +0x08
    VfxHashBucket *buckets_10; // +0x10
    uint8_t _reserved_14[0xC];    // +0x14
    uint32_t mask_20;          // +0x20
    uint32_t bucket_count_24;  // +0x24
};

// ---------------------------------------------------------------------------
// 005E5270: the 0x1C-byte task node registered in the task list. +0x00 is the
// task id, +0x08/+0x0C the intrusive prev/next links, +0x10 the manager and
// +0x14 the update function pointer.
// ---------------------------------------------------------------------------
struct VfxTaskNode {
    uint32_t id_00;         // +0x00
    uint32_t field_04;      // +0x04
    VfxTaskNode *prev_08;   // +0x08
    VfxTaskNode *next_0C;   // +0x0C
    void *owner_10;         // +0x10
    uintptr_t update_14;    // +0x14
    uint32_t field_18;      // +0x18
};

struct VfxTaskPair {
    VfxTaskNode *first;     // +0x00
    VfxTaskNode *last;      // +0x04
};

// LIKELY: [[0xEAF4B4] + 4] is the task-list head; the {first, last} pairs sit
// at fixed offsets (0x780, 0x800, 0x880, 0x900, 0x980, 0xD00, 0xD80, 0xE00).
struct VfxTaskRegistry {
    uint8_t _reserved_0000[0xE08];  // +0x00
};

inline VfxTaskPair &registry_pair(VfxTaskRegistry *r, uint32_t offset)
{
    return *reinterpret_cast<VfxTaskPair *>(reinterpret_cast<uint8_t *>(r) +
                                            offset);
}

struct VfxTaskRegistryOwner {
    uint8_t _reserved_00[0x4];     // +0x00
    VfxTaskRegistry *registry_04; // +0x04
};

// LIKELY: the block at clVfxManager+0x38 stores the eight task objects.
struct VfxTaskPool {
    uint8_t _reserved_00[0x18];  // +0x00
    VfxTaskNode *task_18;       // +0x18
    VfxTaskNode *task_1C;       // +0x1C
    VfxTaskNode *task_20;       // +0x20
    VfxTaskNode *task_24;       // +0x24
    VfxTaskNode *task_28;       // +0x28
    VfxTaskNode *task_2C;       // +0x2C
    VfxTaskNode *task_30;       // +0x30
    VfxTaskNode *task_34;       // +0x34
};

// ---------------------------------------------------------------------------
// 004DB0C0: the vertex owner ([ebp+0x14]) and the 0x160-byte element walked by
// its transform loop. The element's +0x88 row is multiplied with the columns
// of the object matrix at element+0, the translation at +0x14C is added, and
// the result is stored at +0x13C when it is NaN.
// ---------------------------------------------------------------------------
struct VfxVertexOwner {
    uint8_t _reserved_00[0x10];  // +0x00
    uint32_t count_10;          // +0x10
    uint8_t **array_14;         // +0x14
    uint8_t _reserved_18[0x370]; // +0x18..0x388
    uint32_t subtype_388;       // +0x388
};

struct VfxVertexElement {
    uint8_t *object_00;         // +0x00
    uint8_t _reserved_04[0x84];  // +0x04..0x88
    float matrix_row0_88[4];    // +0x88
    uint8_t _reserved_98[0xA4];  // +0x98..0x13C
    float bounds_13C[4];        // +0x13C
    float translation_14C[3];   // +0x14C
    uint8_t _reserved_158[0x8];  // +0x158..0x160
};

struct VfxVertexSink {
    uint8_t _reserved_00[0x114]; // +0x00
    uint32_t field_114;         // +0x114
};

// Reconstructed functions
bool vfx_record_name_equal_005E26C0(VfxNameRecord *self,
                                    const wchar_t *name);
void vfx_asset_map_find_005E7690(VfxHashMap *map, VfxHashNode **out,
                                VfxWString *key);
void clVfxManager__init_tasks_005E5270();
void vfx_type_vertex_build_004DB0C0(uint8_t *base, int32_t count,
                                   uint32_t *indices, VfxVertexOwner *owner,
                                   uint32_t value, uint8_t type,
                                   uint32_t eax_in, uint32_t ecx_in,
                                   uint32_t edi_in);

} // namespace mkdx::fx
