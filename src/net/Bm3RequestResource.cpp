// Bm3RequestResource - request/resource manager and its pool helpers.
#include "mkdx/net/Bm3RequestResource.h"
namespace mkdx {
    namespace net {
// --- externals and same-file helpers --------------------------------------
void *operator_new(uint32_t size);                       // 0x00830CA0
void alloc_release_0084A030(void *owner, void *ptr);      // 0x0084A030
void resource_release_008AB210(void *block);              // 0x008AB210
void resource_block_construct_008AA890(Bm3RequestResource *block);  // 0x008AA890
bool resource_block_allocate_008A89C0(Bm3ResourceBlock *block, uint32_t size,
                                      uint32_t count);
bool resource_block_add_entry_008AADA0(Bm3ResourceBlock *block, uint32_t size);
uint8_t pool_create_entries_008AA9B0(Bm3RequestResource *self, uint32_t count,
                                     uint32_t a, uint32_t b, uint32_t c);
void pool_release_entries_008AAA70(Bm3RequestResource *self);
uint8_t pool_create_entry_008AAFB0(void *entry, uint32_t a, uint32_t b,
                                   uint32_t c, uint32_t d);
void resource_build_008AB280(Bm3ResourceBlock *block, const uint32_t *record,
                             float f, float g);
// The pool entry records and the pointer array share the storage after +0x4.
static Bm3ResourceEntry *EntryAt(Bm3RequestResource *self, uint32_t index)
{
    return reinterpret_cast<Bm3ResourceEntry *>(
        reinterpret_cast<uint8_t *>(self) + 0x28 + index * 0x1C);
}
static void **SlotAt(Bm3RequestResource *self, uint32_t index)
{
    return reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(self) + 0x4 + index * 4);
}
static uint32_t KindCode(uint32_t selector)
{
    switch (selector) {
        case 1: return 0x41;
        case 2: return 0x1E;
        case 3: return 0x29;
        case 4: return 0x0C;
        case 5: return 0x0A;
        default: return 2;
    }
}
// 0x004BE130: one-round hash finaliser. Mixes `seed` and writes four dwords:
//   h1 = (seed ^ seed>>30) * 0x19770322
//   h2 = (h1   ^ h1>>30)   * 0x19770322 + 1
//   h3 = (h2   ^ h2>>30)   * 0x19770322 + 2
//   h4 = (h3   ^ h3>>30)   * 0x19770322 + 3
//   out[0]=h1 out[1]=h2 out[2]=h3 out[3]=h4
// @lift 004BE130
// @branches 0
// @indirect 0
void mix_seed_004BE130(uint32_t *out, uint32_t seed)
{
    uint32_t h1 = seed;
    h1 ^= h1 >> 30;
    h1 *= 0x19770322;
    uint32_t h2 = h1;
    h2 ^= h2 >> 30;
    h2 *= 0x19770322;
    ++h2;
    uint32_t h3 = h2;
    h3 ^= h3 >> 30;
    h3 *= 0x19770322;
    uint32_t h4 = h3 + 2;
    h4 ^= h4 >> 30;
    h4 *= 0x19770322;
    h4 += 3;
    out[0] = h1;
    out[1] = h2;
    out[2] = h3 + 2;
    out[3] = h4;
}
// --- vtable slots ---------------------------------------------------------
// @lift 005F3CC0
// @branches 1
// @indirect 0
//
// vtable slot 1 (PE vtable 0x9B4D9C). Allocates a 0x10-byte block (vtable
// 0x00A169DC), hands it to the allocator helper with the two dwords of `src`,
// then writes the block to *out. `ret 8`.
void Bm3RequestResource::vslot1_009B4D9C(void *src, void **out)
{
    uint32_t *pair = static_cast<uint32_t *>(src);
    Bm3ResourceBlock *block = static_cast<Bm3ResourceBlock *>(operator_new(0x10));
    if (block != nullptr) {
        block->buffer = nullptr;
        block->size = 0;
        block->count = 0;
        block->vtable = 0x00A169DC;
    } else {
        block = nullptr;
    }
    resource_block_allocate_008A89C0(block, pair[0], pair[1]);
    *out = block;
}
// @lift 005F3D60
// @this esi
// @class Bm3RequestResource
// @branches 1
// @indirect 2
//
// vtable slot 2 and 6. Releases field_04 through its virtual at +8, subtracts
// size*count from g_resourceByteCount, zeroes the trio, then calls own vtable
// slot 0 with argument 1 (deleting destructor). `ret 4`.
void Bm3RequestResource::vslot2_009B4D9C()
{
    if (field_04 != nullptr) {
        void **vt = *static_cast<void ***>(field_04);
        reinterpret_cast<void (*)(void *)>(vt[2])(field_04);
        uint32_t bytes = field_0C * field_08;
        field_04 = nullptr;
        g_resourceByteCount -= bytes;
        field_08 = 0;
        field_0C = 0;
    }
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)(void *, int)>(vt[0])(this, 1);
}
// @lift 005F3D00
// @branches 0
// @indirect 1
//
// vtable slot 3 and 7: forwards to field_04's virtual at vtable +0x28 with
// arguments (field_04, 4, 0, &this). `ret 4`.
void Bm3RequestResource::vslot3_009B4D9C()
{
    if (field_04 != nullptr) {
        void **vt = *static_cast<void ***>(field_04);
        void *self = this;
        reinterpret_cast<void (*)(void *, int, int, void **)>(vt[10])(field_04, 4, 0, &self);
    }
}
// @lift 005F3DB0
// @branches 0
// @indirect 1
//
// vtable slot 4 and 8: forwards to field_04's virtual at vtable +0x2C with
// argument (field_04). `ret 4`.
void Bm3RequestResource::vslot4_009B4D9C()
{
    if (field_04 != nullptr) {
        void **vt = *static_cast<void ***>(field_04);
        reinterpret_cast<void (*)(void *)>(vt[11])(field_04);
    }
}
// @lift 005F3D20
// @branches 1
// @indirect 0
//
// vtable slot 5, ret 8. EAX = argument object; builds a 0x10-byte block
// (vtable 0x00A16E94), registers it with 0x008AADA0 using the argument
// object's first dword, and writes the block to *out. The block is kept in
// ESI after allocation.
void Bm3RequestResource::vslot5_009B4D9C(void **out)
{
    Bm3ResourceBlock *block = static_cast<Bm3ResourceBlock *>(operator_new(0x10));
    if (block != nullptr) {
        block->buffer = nullptr;
        block->size = 0;
        block->vtable = 0x00A16E94;
    } else {
        block = nullptr;
    }
    resource_block_add_entry_008AADA0(block, vtable);
    *out = block;
}
// @lift 005F3DD0
// @this edi
// @class Bm3RequestRecord
// @branches 12
// @indirect 0
// @extra 0x0 (state read as [edi] without an explicit +0)
//
// vtable slot 9, ret 8. EDI = the request record. field_00 selects the path:
//   field_00 == 0: build a 0x1C block (vtable 0x00A16E9C); the kind code comes
//     from a switch on field_04; register it with 0x008AAFB0(field_08,
//     field_0C, kind, 0).
//   field_00 == 2: build the same block; when field_04 == 1 register it with
//     kind 0x29, then fill a five-dword stack record through 0x004BE130 and
//     pass it to 0x008AB280 with 1.0f/0.0f.
//   otherwise nothing is written.
void Bm3RequestResource::vslot9_009B4D9C(Bm3RequestRecord *record, void **out)
{
    if (record->field_00 == 0) {
        Bm3ResourceBlock *block = static_cast<Bm3ResourceBlock *>(operator_new(0x1C));
        if (block != nullptr) {
            block->buffer = nullptr;
            reinterpret_cast<uint8_t *>(block)[8] = 0;
            block->vtable = 0x00A16E9C;
            block->size = 0;
            block->count = 0;
        } else {
            block = nullptr;
        }
        pool_create_entry_008AAFB0(block, record->field_08, record->field_0C,
                                   KindCode(record->field_04), 0);
        *out = block;
        return;
    }
    if (record->field_00 - 2 != 0)
        return;
    Bm3ResourceBlock *block = static_cast<Bm3ResourceBlock *>(operator_new(0x1C));
    if (block != nullptr) {
        block->buffer = nullptr;
        reinterpret_cast<uint8_t *>(block)[8] = 0;
        block->vtable = 0x00A16E9C;
        block->size = 0;
        block->count = 0;
    } else {
        block = nullptr;
    }
    if (record->field_04 - 1 == 0) {
        pool_create_entry_008AAFB0(block, record->field_08, record->field_0C, 0x29, 0);
        uint32_t record[5];
        mix_seed_004BE130(record, 1);
        resource_build_008AB280(block, record, 1.0f, 0.0f);
    }
    *out = block;
}
// @lift 005F3F40
// @branches 1
// @indirect 1
//
// vtable slot 10: releases the object at [ebp+8] through 0x008AB210, then
// calls its vtable slot 0 with argument 1. `ret 4`.
void Bm3RequestResource::vslot10_009B4D9C()
{
    void *p = reinterpret_cast<void *>(this);
    if (p != nullptr) {
        resource_release_008AB210(p);
        void **vt = *static_cast<void ***>(p);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(p, 1);
    }
}
// @lift 005F3F60
// @branches 11
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// vtable slot 13, ret 8. ECX is the owner, [ebp+8] the request record. The
// kind code comes from a switch on record->field_04. A 0xA8-byte block
// (vtable 0x00A169DC) is allocated; when record->field_08 is negative and
// record->field_14 is set it is filled through 0x008AAFB0 with the owner's
// field_04 +0x2BC/+0x2C0 values; when field_08 is not negative and field_14
// is set with record->field_08/field_0C. Otherwise only record->field_10 is
// stored at block + 0xA4.
void Bm3RequestResource::vslot13_009B4D9C(Bm3RequestRecord *record, void **out)
{
    Bm3RequestResource *block = static_cast<Bm3RequestResource *>(operator_new(0xA8));
    if (block == nullptr) {
        *out = nullptr;
        return;
    }
    resource_block_construct_008AA890(block);
    uint32_t kind = KindCode(record->field_04);
    uint32_t value = record->field_10;
    int32_t signedValue = static_cast<int32_t>(record->field_08);
    if (signedValue >= 0) {
        if (record->field_14 != 0) {
            pool_create_entries_008AA9B0(block, value, record->field_08, record->field_0C, kind);
            *out = block;
            return;
        }
    } else if (record->field_14 != 0) {
        uint8_t *fd = static_cast<uint8_t *>(field_04);
        pool_create_entries_008AA9B0(block, value, *reinterpret_cast<uint32_t *>(fd + 0x2BC),
                                     *reinterpret_cast<uint32_t *>(fd + 0x2C0), kind);
        *out = block;
        return;
    }
    block->field_A4 = value;
    *out = block;
}
// @lift 005F40A0
// @branches 1
// @indirect 1
//
// vtable slot 14: releases the object at [ebp+8] through 0x008AAA70, then
// calls its vtable slot 0 with argument 1. `ret 4`.
void Bm3RequestResource::vslot14_009B4D9C()
{
    void *p = reinterpret_cast<void *>(this);
    if (p != nullptr) {
        pool_release_entries_008AAA70(static_cast<Bm3RequestResource *>(p));
        void **vt = *static_cast<void ***>(p);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(p, 1);
    }
}
// @lift 005F40C0
// @branches 2
// @indirect 0
//
// vtable slot 16, `ret 0x10`: counts from 0 up to the signed stack argument 3
// and returns the count. The loop body is empty.
uint32_t Bm3RequestResource::vslot16_009B4D9C(void *a, int32_t count, void *b)
{
    (void)a;
    (void)b;
    uint32_t n = 0;
    if (count > 0) {
        do {
            ++n;
        } while (static_cast<int32_t>(n) < count);
    }
    return n;
}
// @lift 005F40E0
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 1
//
// vtable slot 17: thunk to this->vtable[1](a, b). `ret 8`.
uint8_t Bm3RequestResource::vslot17_009B4D9C(uint32_t a, uint32_t b)
{
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)(uint32_t, uint32_t)>(vt[1])(a, b);
    return 1;
}
// @lift 005F4100
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 0
//
// vtable slot 18: tail-jump to this->vtable[2]().
uint8_t Bm3RequestResource::vslot18_009B4D9C(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)()>(vt[2])();
    return 1;
}
// @lift 005F4110
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 1
//
// vtable slot 19: thunk to this->vtable[5](a, b). `ret 8`.
uint8_t Bm3RequestResource::vslot19_009B4D9C(uint32_t a, uint32_t b)
{
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)(uint32_t, uint32_t)>(vt[5])(a, b);
    return 1;
}
// @lift 005F4130
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 0
//
// vtable slot 20: tail-jump to this->vtable[6]().
uint8_t Bm3RequestResource::vslot20_009B4D9C(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)()>(vt[6])();
    return 1;
}
// @lift 005F4140
// @branches 0
// @indirect 0
//
// vtable slot 21: always returns 0. `ret 8`.
uint8_t Bm3RequestResource::table_dispatch_005F4140(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    return 0;
}
// @lift 005F4150
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 1
//
// vtable slot 23: thunk to this->vtable[13](a, b). `ret 8`.
uint8_t Bm3RequestResource::vslot23_009B4D9C(uint32_t a, uint32_t b)
{
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)(uint32_t, uint32_t)>(vt[13])(a, b);
    return 1;
}
// @lift 005F4170
// @this ecx
// @class Bm3RequestResource
// @branches 0
// @indirect 0
//
// vtable slot 24: tail-jump to this->vtable[14]().
uint8_t Bm3RequestResource::vslot24_009B4D9C(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    void **vt = *reinterpret_cast<void ***>(this);
    reinterpret_cast<void (*)()>(vt[14])();
    return 1;
}
// --- pool helpers ---------------------------------------------------------
// @lift 008A89C0
// @this edi
// @class Bm3ResourceBlock
// @branches 0
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Allocates size*count bytes through the guest allocator at
// g_resourceAllocator (virtual at vtable +0x11C, request record
// bytes/2/1/0x10000/0), stores size/count on the block, adds the byte
// count to g_resourceByteCount and returns whether the allocation succeeded.
bool resource_block_allocate_008A89C0(Bm3ResourceBlock *block, uint32_t size,
                                      uint32_t count)
{
    uint32_t bytes = size * count;
    uint32_t request[5];
    request[0] = bytes;
    request[1] = 2;
    request[2] = 1;
    request[3] = 0x10000;
    request[4] = 0;
    void *allocator = g_resourceAllocator;
    void **vt = *static_cast<void ***>(allocator);
    uint32_t result =
        reinterpret_cast<uint32_t (*)(void *, uint32_t *, uint32_t)>(vt[0x47])(
            allocator, request, 0);
    block->size = size;
    block->count = count;
    g_resourceByteCount += bytes;
    return result == 0;
}
// @lift 008AADA0
// @this esi
// @class Bm3ResourceBlock
// @branches 0
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Registers a 2-element request of `size` bytes through g_resourceAllocator
// (same virtual +0x11C), stores size at +8, adds 2*size to
// g_resourceByteCount, and returns whether the allocation succeeded.
bool resource_block_add_entry_008AADA0(Bm3ResourceBlock *block, uint32_t size)
{
    uint32_t request[5];
    request[0] = size * 2;
    request[1] = 2;
    request[2] = 2;
    request[3] = 0x10000;
    request[4] = 0;
    void *allocator = g_resourceAllocator;
    block->count = 2;
    void **vt = *static_cast<void ***>(allocator);
    uint32_t result =
        reinterpret_cast<uint32_t (*)(void *, uint32_t *, uint32_t)>(vt[0x47])(
            allocator, request, 0);
    block->size = size;
    g_resourceByteCount += block->count * size;
    return result == 0;
}
// @lift 008AA9B0
// @branches 3
// @indirect 0
//
// Creates `count` pool entries at +0x28 (stride 0x1C) through 0x008AAFB0 with
// the three forwarded values. On the first failure the whole pool is released
// through 0x008AAA70 and 0 is returned. On success the active count +0xA4 is
// set and 1 is returned. `ret 0x14`.
uint8_t pool_create_entries_008AA9B0(Bm3RequestResource *self, uint32_t count,
                                     uint32_t a, uint32_t b, uint32_t c)
{
    if (static_cast<int32_t>(count) > 0) {
        uint32_t index = 0;
        do {
            if (!pool_create_entry_008AAFB0(EntryAt(self, index), a, b, c, 1)) {
                pool_release_entries_008AAA70(self);
                return 0;
            }
            ++index;
        } while (static_cast<int32_t>(index) < static_cast<int32_t>(count));
    }
    self->field_A4 = count;
    return 1;
}
// @lift 008AAA70
// @branches 6
// @indirect 2
//
// Releases the active pool entries: for each of the +0xA4 slots, frees the
// pointer slot at +0x4+4*i through the guest allocator, then releases the
// 0x1C-byte entry at +0x28+0x1C*i - through the entry's own virtuals when its
// flag byte +4 is set, otherwise through the allocator, subtracting
// size*count from g_resourceByteCount. `ret 4`.
void pool_release_entries_008AAA70(Bm3RequestResource *self)
{
    uint32_t index = 0;
    if (static_cast<int32_t>(self->field_A4) <= 0)
        return;
    Bm3ResourceEntry *entry = EntryAt(self, 0);
    do {
        void **slot = SlotAt(self, index);
        if (*slot != nullptr) {
            void *allocator = g_resourceAllocator2;
            void *owner = *static_cast<void **>(allocator);
            alloc_release_0084A030(owner, *slot);
            *slot = nullptr;
        }
        if (entry->pointer != nullptr) {
            if (entry->flag != 0) {
                void **vt = *static_cast<void ***>(entry->pointer);
                reinterpret_cast<void (*)(void *)>(vt[1])(entry->pointer);
                if (entry->pointer != nullptr) {
                    void **vt2 = *static_cast<void ***>(entry->pointer);
                    reinterpret_cast<void (*)(void *, int)>(vt2[0])(entry->pointer, 1);
                    entry->pointer = nullptr;
                }
                entry->flag = 0;
            } else {
                void *allocator = g_resourceAllocator2;
                void *owner = *static_cast<void **>(allocator);
                alloc_release_0084A030(owner, entry->pointer);
                uint32_t bytes = entry->count * entry->size;
                entry->pointer = nullptr;
                g_resourceByteCount -= bytes;
                entry->size = 0;
                entry->count = 0;
            }
        }
        ++index;
        entry = EntryAt(self, index);
    } while (static_cast<int32_t>(index) < static_cast<int32_t>(self->field_A4));
}
    }
}
