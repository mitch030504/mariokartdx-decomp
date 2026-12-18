// ---------------------------------------------------------------------------
// clFileSaveSystem.cpp - see include/mkdx/card/clFileSaveSystem.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clFileSaveSystem.h"
// ---------------------------------------------------------------------------
// clFileSaveSystem
// ---------------------------------------------------------------------------
// 0x008504D0 - constructor. The object arrives in ESI (not ECX): the caller
// does `mov esi, obj; call ctor`.
// @lift 008504D0
// @this esi
// @class clFileSaveSystem
// @branches 0
// @indirect 0
// @extra 0x00,0xF1 (vtable store has no +0; the word store at +0xF0 covers mode)
clFileSaveSystem::clFileSaveSystem()
{
    vtable = 0x00A11480;
    ConstructEmbeddedStream(reinterpret_cast<uint8_t *>(this) + 0x08); // 0x004BB190

    path_size = 0;
    path_capacity = 0xF;
    path_buffer[0] = 0;

    name_size = 0;
    name_capacity = 0xF;
    name_buffer[0] = 0;

    mode_flags = 0;
    dirty_flag = 0;
    handle = -1;
    opened = 0;
    mode = 1;
}
// 0x00850530 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00850530
// @this esi   (esi = ecx at entry)
// @class clFileSaveSystem
// @branches 1
// @indirect 1
void *clFileSaveSystem::Release(bool deleteThis)
{
    this->~clFileSaveSystem();     // 0x00850560
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00850560 - destructor body: close the stream, release both strings, then
// destroy and unregister the embedded stream subobject.
// @lift 00850560
// @this esi   (esi = ecx at entry)
// @class clFileSaveSystem
// @branches 3
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`)
clFileSaveSystem::~clFileSaveSystem()
{
    vtable = 0x00A11480;

    if (opened != 0)
        Close();                        // 0x00850920

    if (name_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(name_buffer);
    }
    name_capacity = 0xF;
    name_size = 0;
    name_buffer[0] = 0;

    if (path_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(path_buffer);
    }
    path_capacity = 0xF;
    path_size = 0;
    path_buffer[0] = 0;

    uint8_t *sub = reinterpret_cast<uint8_t *>(this) + 0x68;
    DestroyEmbeddedStream(sub);         // 0x004BB240
    *reinterpret_cast<uint32_t *>(sub) = 0x009447D4;
    ReleaseSharedTaskData(sub);         // 0x008B2DDB
}
// ---------------------------------------------------------------------------
// Standalone helpers of the clFileSaveSystem cluster.
// ---------------------------------------------------------------------------
// 0x00485DD0 - construct an SSO string from a character pointer.
// The guest ABI passes the string object in ESI and the source in EAX.
// @lift 00485DD0
// @this esi
// @class GuestString18
// @branches 0
// @indirect 0
// @extra 0x00 (buffer write at [self] has no explicit +0 offset)
GuestString18 *ConstructGuestString(GuestString18 *self, const char *src)
{
    // 0x00403AB0 is the std::string range constructor: (src, 0, npos).
    ConstructStringRange(src, 0, static_cast<size_t>(-1));

    self->capacity = 0xF;
    self->size = 0;
    self->buffer[0] = 0;
    AssignStringRange(self, src);       // 0x00404690
    return self;
}
// 0x008B2DDB - release one reference of the shared task data and free it
// when the reference count drops to zero.
// @lift 008B2DDB
// @this none  (the object is the first stack argument)
// @branches 3
// @indirect 0
void ReleaseSharedTaskData(void *obj)
{
    uint8_t *o = static_cast<uint8_t *>(obj);
    int32_t index = *reinterpret_cast<int32_t *>(o + 0x08);
    if (static_cast<uint32_t>(index) > 0) {
        if (--g_sharedRefCounts[index] > 0)
            return;
    }
    SubRelease(o);                      // 0x008B2D42
    void *p = *reinterpret_cast<void **>(o + 0x30);
    if (p != nullptr) {
        ReleaseSubObject(p);            // 0x0042A0D0
        FreeMemory(p);                  // 0x00830D00
    }
}
// 0x005DA2C0 - hash-table bucket probe: mix the four key words and return
// the bucket address.
// @lift 005DA2C0
// @this ecx
// @class HashTable
// @branches 2
// @indirect 0
uint32_t *HashTableProbe(HashTable *table, HashKey *key)
{
    uint32_t hash = key->w0;
    if (key->occupied != 0) {
        uint32_t h1 = (key->w0 << 11) ^ key->w0;

        key->w0 = key->w1;
        key->w1 = key->w2;
        uint32_t w2 = key->w3;

        uint32_t h2 = ((w2 >> 11) ^ h1) >> 8;
        h2 ^= w2;
        h2 ^= h1;
        key->w3 = h2;
        key->w2 = w2;
        hash = h2;
    }
    if (table->bucket_count == 0)
        return table->buckets;
    return table->buckets + (hash % table->bucket_count);
}
// 0x00852770 - initialise a shared resource handle: when the owner has no
// pending flags, dispatch its vtable slot 0x28; otherwise return a default
// handle pair.
// @lift 00852770
// @this eax
// @class none
// @branches 1
// @indirect 1
void *InitializeSharedResource(void *self)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint32_t *owner = *reinterpret_cast<uint32_t **>(s);
    uint32_t adjust = owner[1];
    uint8_t *result = s;

    if ((s[adjust + 0x0C] & 6) != 0) {
        uint32_t *target = *reinterpret_cast<uint32_t **>(s + adjust + 0x38);
        ((void (*)(uint32_t *, uint8_t *, int, int, int, int))
         (*(void ***) target)[0x28 / 4])(target, result, 0, 0, 1, 2);
        return result;
    }

    *reinterpret_cast<uint32_t *>(result + 0x08) = 0;
    *reinterpret_cast<uint32_t *>(result + 0x0C) = 0;
    *reinterpret_cast<uint32_t *>(result + 0x10) = 0;
    *reinterpret_cast<uint32_t *>(result) = g_defaultHandleA;
    *reinterpret_cast<uint32_t *>(result + 0x04) = g_defaultHandleB;
    return result;
}
// 0x00850780 - choose the stream operation from the flag bits: the mode byte
// is always stored at +0xF1; bit 2 runs vtable slot 1, bit 1 runs slot 2, and
// +0xF2 records whether the operation returned zero. The remaining register
// arguments (EDX, EDI) are forwarded unchanged. ABI: this in ESI, flags in
// ECX, mode on the stack (`ret 4`).
// @lift 00850780
// @this esi
// @class clFileSaveSystem
// @branches 3
// @indirect 2
void clFileSaveSystem::SetStreamMode(uint32_t flags, uint8_t mode,
                                     uint32_t argEdx, uint32_t argEdi)
{
    flags = (flags & ~8u) | 0x20u;

    if ((flags & 3) == 0)
        return;

    reinterpret_cast<uint8_t *>(this)[0xF1] = static_cast<uint8_t>(mode);

    if ((flags & 2) != 0) {
        void **fileVtable = *reinterpret_cast<void ***>(this);
        uint32_t result = ((uint32_t (*)(clFileSaveSystem *, uint32_t, uint32_t,
                                        uint32_t, uint32_t)) fileVtable[1])(
            this, argEdi, argEdx, flags, 1);
        dirty_flag = (result == 0) ? 1 : 0;
        return;
    }

    if ((flags & 1) != 0) {
        void **fileVtable = *reinterpret_cast<void ***>(this);
        uint32_t result = ((uint32_t (*)(clFileSaveSystem *, uint32_t, uint32_t,
                                        uint32_t)) fileVtable[2])(
            this, argEdi, argEdx, flags);
        dirty_flag = (result == 0) ? 1 : 0;
    }
}
