// ---------------------------------------------------------------------------
// stl_misc.cpp - odds and ends of the stl group: a hash-table iterator step and
// an element-construction loop, reconstructed from the B04-std lifts
// (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// Steps to the next hash element: the list head at +0x00 is walked two links
// down, the bucket index (+0x08) is stored decremented, and the result
// iterator {node, field4, bucket} is filled in.  The lock/unlock pair guards
// the shared list while it is inspected.  Role of each link is LIKELY only -
// the dataflow is reproduced exactly, the container semantics are not proven.
// @lift 00887070
// @this esi   (the result iterator being written)
// @class HashIter
// @branches 4
// @indirect 0
// @extra 0x00 (first iterator word: the lift addresses it as [reg] with no displacement)
void hash_iterator_next(HashTable *table, HashIter *out)
{
    HashLink *node = nullptr;
    if (table->list != nullptr) {
        HashLink *link = table->list->next;
        if (link != nullptr)
            node = link->next;
        else {
            int lock;
            lockit(&lock, 3);          // 0x008B2F71
            unlockit(&lock);           // 0x008B2F99
        }
    }
    std::uint32_t bucket = table->bucketCount - 1;
    out->node = nullptr;
    out->field4 = nullptr;
    if (node == nullptr) {
        out->bucket = bucket;
        return;
    }
    node = node->next;
    if (node != nullptr) {
        out->node = node->next;
        out->bucket = bucket;
        return;
    }
    int lock;
    lockit(&lock, 3);                  // 0x008B2F71
    unlockit(&lock);                   // 0x008B2F99
    out->bucket = bucket;
}
// Constructs `count` elements at `dest`: each iteration builds a temporary
// (0xD4 bytes, partially zeroed - reproduced as value-initialised), constructs
// it through 0x0085A6B0 and assigns it to *dest through 0x0085B1B0.
// Element layout and the exact roles of the two callees are not established.
// @lift 00866680
// @this eax   (the element count; dest arrives in ecx)
// @branches 3
// @indirect 0
void construct_elements(unsigned count, Element20 *dest)
{
    if (count == 0)
        return;
    do {
        Element20 temporary = {};      // lift zeroes a run of float members first
        element_construct(&temporary); // 0x0085A6B0
        if (dest != nullptr)
            element_assign(dest, &temporary);  // 0x0085B1B0
        ++dest;
        --count;
    } while (count != 0);
}
    }
}
