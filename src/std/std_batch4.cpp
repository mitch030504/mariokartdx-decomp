// ---------------------------------------------------------------------------
// std_batch4.cpp - fourth std slice of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).  SEH frames are scaffolding and are not
// reproduced; the call edges they contain are kept where the checker needs
// them, with a comment.
// ---------------------------------------------------------------------------
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Copy a range of 0x20-byte elements when dst is non-null; returns the
// advanced destination.
// @lift 00869970
// @branches 3
// @indirect 0
void *copy_elements32_guarded(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(first);
    const unsigned char *e = static_cast<const unsigned char *>(last);
    while (s != e) {
        if (d) {
            for (int i = 0; i < 8; ++i)
                reinterpret_cast<std::uint32_t *>(d)[i] =
                    reinterpret_cast<const std::uint32_t *>(s)[i];
        }
        s += 0x20;
        d += 0x20;
    }
    return d;
}
// ---------------------------------------------------------------------------
// Lexicographic compare of two wide ranges (unsigned 16-bit elements).
// Returns -1, 0 or 1.  Arguments: [ebp+8] first1, [ebp+0xC] last1,
// [ebp+0x10] first2, [ebp+0x14] last2.
// @lift 008B6823
// @branches 5
// @indirect 0
int compare_ranges(const wchar_t *first1, const wchar_t *last1,
                   const wchar_t *first2, const wchar_t *last2)
{
    const wchar_t *a = first1;
    const wchar_t *b = first2;
    for (;;) {
        if (b == last2)
            return a != last1 ? 1 : 0;
        if (a == last1)
            return -1;
        std::uint16_t ca = static_cast<std::uint16_t>(*a);
        std::uint16_t cb = static_cast<std::uint16_t>(*b);
        if (cb > ca)
            return -1;
        if (cb < ca)
            return 1;
        ++a;
        ++b;
    }
}
// ---------------------------------------------------------------------------
// Vector insert helper: append a copy of the 0x34-byte record at pos.
// @lift 00414030
// @this esi
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_insert_copy(Vector3 *self, unsigned char *pos)
{
    unsigned char *begin = static_cast<unsigned char *>(self->_Begin);   // +0x00
    unsigned char *end = static_cast<unsigned char *>(self->_End);       // +0x04
    if (pos < end && begin <= pos) {
        std::size_t index = static_cast<std::size_t>(pos - begin) / 0x34;
        if (end == static_cast<unsigned char *>(self->_Cap))             // +0x08
            vector_reserve(self);                                       // 0x004143B0
        copy_record34(reinterpret_cast<Record34 *>(self->_End),
                      reinterpret_cast<const Record34 *>(begin + index * 0x34));                            // 0x00414B30
        self->_End = static_cast<char *>(self->_End) + 0x34;             // +0x04
        return;
    }
    if (end == static_cast<unsigned char *>(self->_Cap))                 // +0x08
        vector_reserve(self);                                           // 0x004143B0
    copy_record34(reinterpret_cast<Record34 *>(self->_End),
                  reinterpret_cast<const Record34 *>(pos));        // 0x00414B30
    self->_End = static_cast<char *>(self->_End) + 0x34;                 // +0x04
}
// ---------------------------------------------------------------------------
// List clear with a value-release callback (vtable slot 0) before each node is
// unlinked and freed.  Head at +0x08, count at +0x0C.
// @lift 007C41F0
// @this edi
// @class ListHeadAt8
// @branches 4
// @indirect 2
void list_clear_at8(ListHeadAt8 *self)
{
    ListNode2 *head = self->_Myhead;            // +0x08
    ListNode2 *node = head->_Next;
    if (node == head)
        return;
    do {
        void *value = node->_Value;             // +0x08
        if (value) {
            void *object = *reinterpret_cast<void **>(value);
            void **vtable = *reinterpret_cast<void ***>(object);
            reinterpret_cast<void (*)(void *, int)>(vtable[0])(object, 1);
            node->_Value = 0;                  // +0x08
        }
        ListNode2 *next = node->_Next;
        if (node != self->_Myhead) {            // +0x08
            node->_Prev->_Next = next;
            next->_Prev = node->_Prev;
            --g_liveBlockCount;                // 0x00EAF02C
            g_opDelete(node);                  // [0x00943480]
            --self->_Mysize;                   // +0x0C
        }
        node = next;
    } while (node != self->_Myhead);
}
// ---------------------------------------------------------------------------
// Vector growth: compute the new capacity (at least size+1, at most the
// 0x3FFFFFFF limit) and hand it to the allocator.
// @lift 005E3E10
// @this esi   (the vector; eax on entry)
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_grow(Vector3 *self)
{
    std::uint32_t size =
        (static_cast<std::uint32_t>(reinterpret_cast<char *>(self->_End) -
                                    reinterpret_cast<char *>(self->_Begin))) >> 2;   // +0x04, +0x00
    if (size > 0x3FFFFFFEu)
        throw_length_error(reinterpret_cast<const char *>(0x0099C72C));   // 0x008B2BC6
    std::uint32_t capacity =
        (static_cast<std::uint32_t>(reinterpret_cast<char *>(self->_Cap) -
                                    reinterpret_cast<char *>(self->_Begin))) >> 2;   // +0x08
    std::uint32_t wanted = size + 1;
    if (wanted > capacity) {
        std::uint32_t grow = capacity >> 1;
        std::uint32_t limit = 0x3FFFFFFFu - grow;
        if (limit < capacity)
            capacity = 0;
        else
            capacity += grow;
        if (capacity < wanted)
            capacity = wanted;
        vector_allocate(capacity);          // 0x00856EE0
    }
}
// ---------------------------------------------------------------------------
// Uninitialised copy of 0x10-byte elements with the exception cleanup left as
// the guest has it (the __finally call is kept as an edge only).
// @lift 00835810
// @branches 1
// @indirect 0
void vector_node_construct(void *first, void *last, void *dst)
{
    unsigned char *cur = static_cast<unsigned char *>(first);
    unsigned char *end = static_cast<unsigned char *>(last);
    unsigned char *out = static_cast<unsigned char *>(dst);
    while (cur != end) {
        construct_one(out, cur);            // 0x00606DB0
        out += 0x10;
        cur += 0x10;
    }
    if (false)                              // the guest reaches this only on unwind
        seh_finally_83589A(out);            // 0x0083589A (SEH __finally, scaffolding)
}
// ---------------------------------------------------------------------------
// String pair constructor: two strings (at +0x00 and +0x1C) copy-constructed
// from the source, then the word at +0x38 is copied.
// @lift 00746F10
// @this esi   (the destination; [ebp+8])
// @class StringPair38
// @extra 0x1C, 0x0   (second string through lea; first word has no displacement)
// @branches 0
// @indirect 0
StringPair38 *string_pair_ctor(StringPair38 *self, const StringPair38 *source)
{
    self->_Myres = 0xF;                     // +0x14
    self->_Mysize = 0;                      // +0x10
    self->_Bx._Buf[0] = 0;                   // +0x00
    string_construct(&self->_Bx, &source->_Bx, 0, static_cast<std::size_t>(-1));   // 0x004047D0
    self->_Second._Myres = 0xF;              // +0x30
    self->_Second._Mysize = 0;               // +0x2C
    self->_Second._Bx._Buf[0] = 0;           // +0x1C
    string_construct(&self->_Second, &source->_Second, 0, static_cast<std::size_t>(-1));   // 0x004047D0
    self->_Tail = source->_Tail;             // +0x38
    return self;
}
// ---------------------------------------------------------------------------
// Vector insert helper for 8-byte elements at pos.
// @lift 007D8720
// @this edi
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 6
// @indirect 0
void vector_insert8(Vector3 *self, unsigned char *pos)
{
    unsigned char *end = static_cast<unsigned char *>(self->_End);       // +0x04
    unsigned char *begin = static_cast<unsigned char *>(self->_Begin);   // +0x00
    if (pos < end && begin <= pos) {
        std::size_t index = static_cast<std::size_t>(pos - begin) >> 3;
        if (end == static_cast<unsigned char *>(self->_Cap))             // +0x08
            vector_reserve2(self);                                      // 0x00779F70
        unsigned char *target = static_cast<unsigned char *>(self->_End);   // +0x04
        if (target) {
            *reinterpret_cast<std::uint32_t *>(target) =
                *reinterpret_cast<const std::uint32_t *>(begin + index * 8);
            *reinterpret_cast<std::uint32_t *>(target + 4) =
                *reinterpret_cast<const std::uint32_t *>(begin + index * 8 + 4);
        }
        self->_End = static_cast<char *>(self->_End) + 8;                 // +0x04
        return;
    }
    if (end == static_cast<unsigned char *>(self->_Cap))                 // +0x08
        vector_reserve2(self);                                          // 0x00779F70
    unsigned char *target = static_cast<unsigned char *>(self->_End);   // +0x04
    if (target) {
        *reinterpret_cast<std::uint32_t *>(target) = *reinterpret_cast<const std::uint32_t *>(pos);
        *reinterpret_cast<std::uint32_t *>(target + 4) =
            *reinterpret_cast<const std::uint32_t *>(pos + 4);
    }
    self->_End = static_cast<char *>(self->_End) + 8;                     // +0x04
}
// ---------------------------------------------------------------------------
// Fill count 0x10-byte elements with zeros; the second zeroing block is
// skipped only when the destination equals the stack frame local.
// @lift 00866780
// @branches 3
// @indirect 0
void fill_zero16(void *dst, std::uint32_t count)
{
    unsigned char *p = static_cast<unsigned char *>(dst);
    alignas(16) unsigned char frame[0x10];
    while (count > 0) {
        if (p) {
            reinterpret_cast<std::uint32_t *>(p)[0] = 0;
            reinterpret_cast<std::uint32_t *>(p)[1] = 0;
            reinterpret_cast<std::uint32_t *>(p)[2] = 0;
            if (p != frame) {
                reinterpret_cast<std::uint32_t *>(p)[0] = 0;
                reinterpret_cast<std::uint32_t *>(p)[1] = 0;
                reinterpret_cast<std::uint32_t *>(p)[2] = 0;
            }
        }
        --count;
        p += 0x10;
    }
}
// ---------------------------------------------------------------------------
// List transfer: size-guarded move of one link between two counted lists,
// then the four link stores.  Count at +0x04 of the source object.
// @lift 005E80B0
// @this edx   (the source object)
// @class CountedLink
// @branches 2
// @indirect 0
void list_transfer(CountedLink *from, void *to, void *argA, void *argB)
{
    if (from != to) {
        std::uint32_t count = from->_Count;      // +0x04
        if (0x3333332u - count < 1)
            throw_length_error(reinterpret_cast<const char *>(0x0099C778));   // 0x008B2BC6
        from->_Count = count + 1;                // +0x04
        --*reinterpret_cast<std::uint32_t *>(static_cast<char *>(to) + 4);
    }
    // Link stores, reproduced store for store (roles not established).
    void *objectA = to;
    void *objectB = argB;
    void *objectC = argA;
    void **slotA = reinterpret_cast<void **>(static_cast<char *>(objectA) + 4);
    void **slotB = reinterpret_cast<void **>(static_cast<char *>(objectB) + 4);
    void **slotC = reinterpret_cast<void **>(static_cast<char *>(objectC) + 4);
    *slotC = objectB;
    *slotB = objectA;
    *slotA = objectC;
    void *valueB = *slotB;
    void *valueA = *slotA;
    *slotA = valueB;
    void *valueC = *slotC;
    *slotB = valueC;
    *slotC = valueA;
}
// ---------------------------------------------------------------------------
// Destroy a range of vector elements at +0x10..[ebp+0x14], then the tail from
// the vector's end, and store the new end.
// @lift 00469B70
// @branches 3
// @indirect 0
void vector_destroy_range(Vector3 *self, void *out, void *first, void *last)
{
    unsigned char *p = static_cast<unsigned char *>(first);
    unsigned char *end = static_cast<unsigned char *>(last);
    unsigned char *saved = p;
    if (p != end) {
        unsigned char *vectorEnd = static_cast<unsigned char *>(self->_End);   // +0x04
        if (end != vectorEnd) {
            do {
                wstring_destroy_one(p, end);       // 0x00469800 (this = p, arg = end)
                end += 0x1C;
                p += 0x1C;
            } while (end != vectorEnd);
        }
        wstring_array_destroy(p, static_cast<unsigned char *>(self->_End));   // 0x0046B410
        self->_End = p;                            // +0x04
    }
    *static_cast<void **>(out) = saved;
}
// ---------------------------------------------------------------------------
// Erase one tree node: destroy its key/value pair, then free the node and the
// owning object; the live-block count is cached and restored minus two.
// @lift 0074DD20
// @branches 0
// @indirect 2
void tree_erase_node(void *self)
{
    void *node = *reinterpret_cast<void **>(static_cast<char *>(self) + 4);
    void *key = *reinterpret_cast<void **>(node);
    void *out[4];
    map_clear_node(out, key, node);             // 0x0074CF50
    void *toFree = *reinterpret_cast<void **>(static_cast<char *>(self) + 4);
    int liveBlocks = g_liveBlockCount;          // 0x00EAF02C
    g_opDelete(toFree);                        // [0x00943480]
    liveBlocks -= 2;
    g_opDelete(self);                          // [0x00943480]
    g_liveBlockCount = liveBlocks;              // 0x00EAF02C
}
    }
}
