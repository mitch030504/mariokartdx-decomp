// ---------------------------------------------------------------------------
// msg_hash_slots.cpp - hash-table slot accessor family (B04-std msg slice).
//
// Shape (per member): index the embedded slot array with bucketIndex, and if
// the slot pair is empty and the table has no pending entry, allocate a
// 0x78-byte node, construct it, hand it to the refcounted-pointer helper and
// to the name object; then copy the slot pair to the caller's iterator and
// bump the value's first word (a refcount, LIKELY).
// ---------------------------------------------------------------------------
#include "msg_hash_slots.h"
namespace mkdx {
    namespace stdx {
// Slot node offset 0xC; aligned-stack frame.
// @lift 00796A60
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_0C(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0x0C); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_99C76C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0x1C; aligned-stack frame.
// @lift 00796B20
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_1C(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0x1C); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9FA37C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0x6C; aligned-stack frame.
// @lift 00796BE0
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_6C(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0x6C); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9DB7C8, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0x9C; aligned-stack frame.
// @lift 00796D60
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_9C(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0x9C); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9FA38C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xFC; aligned-stack frame.
// @lift 007971E0
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_FC(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xFC); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9FA08C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0x10C; aligned-stack frame.
// @lift 007972A0
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_10C(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0x10C); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9FA34C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xCC; ebp frame.
// @lift 00796E20
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_CC(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xCC); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9FA398, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xD4; ebp frame.
// @lift 00796EE0
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_D4(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xD4); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_99C76C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xDC; ebp frame.
// @lift 00796FA0
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_DC(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xDC); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_99C76C, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xEC; ebp frame.
// @lift 00797060
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_EC(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xEC); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9B5760, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
// Slot node offset 0xF4; ebp frame.
// @lift 00797120
// @this ecx   (the hash table)
// @class HashTable
// @branches 4
// @indirect 0
void hash_lookup_or_create_F4(HashTable *self, HashPair *out)
{
    void *newNode = 0;
    int refState = 0;
    SlotPair *pair = reinterpret_cast<SlotPair *>(
        reinterpret_cast<char *>(self) + self->bucketIndex * 0x180 + 0xF4); // +0x304
    if (!pair->key && !self->pendingFlag) {          // +0x308
        newNode = operator_new(0x78);                // 0x00830CA0
        newNode = newNode ? node_construct(newNode) : 0; // 0x00402A20
        refState = -1;
        refcounted_ptr_assign(newNode, refState);   // 0x0060D9A0
        name_object_assign(&g_hashName_9F9F90, pair->key); // 0x00402F90
    }
    out->first = pair->key;
    out->second = pair->value;
    if (out->second)
        ++*static_cast<unsigned *>(out->second);     // refcount (LIKELY)
}
    }
}
