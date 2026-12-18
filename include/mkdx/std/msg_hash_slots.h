#pragma once
// ---------------------------------------------------------------------------
// msg_hash_slots.h - hash-table slot accessor family (B04-std msg slice,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// The hash table object.  The slot array is embedded at offset 0; +0x304 is
// the slot index and +0x308 a pending flag (roles LIKELY, from use).
class HashTable {
public:
    char reserved_0[0x304];
    unsigned bucketIndex;                          // +0x304
    uint8_t pendingFlag;                           // +0x308
};
// A slot pair copied out to the caller's iterator.
struct HashPair {
    void *first;                                   // +0x00
    void *second;                                  // +0x04
};
// Key/value pair inside one slot (node offset varies per instantiation).
struct SlotPair {
    void *key;                                     // +0x00
    void *value;                                   // +0x04
};
void *operator_new(unsigned size);                  // 0x00830CA0
void *node_construct(void *node);                   // 0x00402A20
void refcounted_ptr_assign(void *pointer, int state); // 0x0060D9A0
void name_object_assign(void *self, void *key);     // 0x00402F90
void hash_lookup_or_create_0C(HashTable *self, HashPair *out);
void hash_lookup_or_create_1C(HashTable *self, HashPair *out);
void hash_lookup_or_create_6C(HashTable *self, HashPair *out);
void hash_lookup_or_create_9C(HashTable *self, HashPair *out);
void hash_lookup_or_create_FC(HashTable *self, HashPair *out);
void hash_lookup_or_create_10C(HashTable *self, HashPair *out);
void hash_lookup_or_create_CC(HashTable *self, HashPair *out);
void hash_lookup_or_create_D4(HashTable *self, HashPair *out);
void hash_lookup_or_create_DC(HashTable *self, HashPair *out);
void hash_lookup_or_create_EC(HashTable *self, HashPair *out);
void hash_lookup_or_create_F4(HashTable *self, HashPair *out);
// The SEH scope table (0x911F5B / 0x8FE8CB) and the stack cookie
// (0xA57ABC) are frame scaffolding and stay undeclared, like the
// vtable constants of the batch convention.
// Per-instantiation name objects passed to name_object_assign.
extern void *g_hashName_99C76C;              // 0x0099C76C
extern void *g_hashName_9B5760;              // 0x009B5760
extern void *g_hashName_9DB7C8;              // 0x009DB7C8
extern void *g_hashName_9F9F90;              // 0x009F9F90
extern void *g_hashName_9FA08C;              // 0x009FA08C
extern void *g_hashName_9FA34C;              // 0x009FA34C
extern void *g_hashName_9FA37C;              // 0x009FA37C
extern void *g_hashName_9FA38C;              // 0x009FA38C
extern void *g_hashName_9FA398;              // 0x009FA398
    }
}
