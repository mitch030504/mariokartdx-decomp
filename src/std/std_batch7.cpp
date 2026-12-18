// ---------------------------------------------------------------------------
// std_batch7.cpp - std slice of the cont-msg5 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// SEH frames and the /GS cookie check are scaffolding: the call edges they
// contain are kept where the checker needs them, with a comment.
// ---------------------------------------------------------------------------
#include "std_batch7.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// vector<0x20-byte element>::reserve(50).  Capacity in elements is
// (cap - begin) >> 5; when it is already at least 50 nothing happens.
// Otherwise a 0x640-byte block (50 * 0x20) is allocated, the live range is
// copied into it, the old elements are destroyed (trivial destructor: the
// lift only walks the range by 0x20), the old block is released and the three
// vector pointers are reinstalled.
// @lift 00869800
// @this esi
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 4
// @indirect 1
void vector_32_reserve_50(Vector3 *self)
{
    std::uint32_t capacity = static_cast<std::uint32_t>(
        static_cast<char *>(self->_Cap) - static_cast<char *>(self->_Begin)) >> 5;
    if (capacity >= 0x32)
        return;
    void *newBegin = allocate_640_or_throw_008698D0();        // 0x008698D0
    void *first = self->_Begin;
    void *last = self->_End;
    copy_elements32_guarded(newBegin, first, last);           // 0x00869970
    if (first) {
        for (void *p = first; p != last; p = static_cast<char *>(p) + 0x20) {
            // _Destroy(p, last): the element destructor is trivial.
        }
        --g_liveBlockCount;                                   // 0x00EAF02C
        g_opDelete(first);                                    // [0x00943480]
    }
    std::uint32_t used = static_cast<std::uint32_t>(
        static_cast<char *>(last) - static_cast<char *>(first)) & 0xFFFFFFE0u;
    self->_Cap = static_cast<char *>(newBegin) + 0x640;        // +0x08
    self->_End = static_cast<char *>(newBegin) + used;         // +0x04
    self->_Begin = newBegin;                                  // +0x00
}
// ---------------------------------------------------------------------------
// Map lookup-or-insert (the operator[] shape).  lower_bound(key) first; when
// the node is the head sentinel, or the comparator says the search key sorts
// before the node's key, a temporary char key string is built and inserted
// with the found node as hint, then the inserted node's value is returned.
// Otherwise the found node's value is returned directly.  The comparator's
// argument order is not established (the lift passes the node key in eax and
// the search key in edx); only its boolean result feeds the decision here.
// @lift 00868070
// @this edi
// @class MapTree
// @branches 2
// @indirect 0
void *map_lookup_or_insert(MapTree *self, const char *key)
{
    void *result;
    MapNode28 *node = lower_bound_8683D0(self, key);          // 0x008683D0
    if (static_cast<void *>(node) != self->_Myhead &&
        !less_461020(&node->_Key, key))                        // 0x00461020
        result = &node->_Value;                               // +0x28
    else {
        // Temporary char key string (16-byte buffer, size 0, capacity 15).
        struct KeyString {
            union {
                char *ptr;
                char buf[16];
            } bx;
            std::uint32_t size;
            std::uint32_t res;
        } tmp;
        tmp.res = 0xF;
        tmp.size = 0;
        tmp.bx.buf[0] = 0;
        string_construct(&tmp, key, 0, static_cast<std::size_t>(-1)); // 0x004047D0
        void *hint = map_node_create(self, &tmp);              // 0x00868A10
        void *inserted = 0;
        map_grow_8684C0(&inserted, node, hint);                // 0x008684C0
        wstring_destroy_772970(&tmp);                          // 0x00772970
        result = static_cast<char *>(inserted) + 0x28;         // +0x28
    }
    __security_check_cookie();                                // 0x008C68A1
    return result;
}
// ---------------------------------------------------------------------------
// Allocate and initialise one 0x34-byte map node.  The three links are seeded
// from the tree head (+0x04 of the map), the char key at +0x0C is
// copy-constructed from `source`, and the refcounted value pair at +0x28/+0x2C
// is copied from source +0x1C/+0x20 with its refcount bumped.  A null
// allocation tail-calls the bad_alloc rethrow.
// @lift 00868A10
// @this esi
// @class MapTree
// @delegated 0x10, 0x14, 0x1C, 0x20   (key string subobject after lea esi,[edi+0xC])
// @branches 2
// @indirect 0
MapNode28 *map_node_create(MapTree *self, const void *source)
{
    MapNode28 *node = static_cast<MapNode28 *>(operator_new(0x34)); // 0x00830CA0
    if (!node)
        bad_alloc_rethrow_00868ADE(node);                     // 0x00868ADE
    const char *src = static_cast<const char *>(source);
    node->_Next = self->_Myhead;                              // +0x00
    node->_Parent = self->_Myhead;                            // +0x04
    node->_Left = self->_Myhead;                              // +0x08
    node->_Key._Res = 0xF;                                    // +0x20
    node->_Key._Len = 0;                                      // +0x1C
    node->_Key._Bx._Buf[0] = 0;                               // +0x0C
    string_construct(&node->_Key, source, 0, static_cast<std::size_t>(-1)); // 0x004047D0
    node->_Value = *reinterpret_cast<void *const *>(src + 0x1C);   // +0x28
    node->_Control = *reinterpret_cast<void *const *>(src + 0x20); // +0x2C
    if (node->_Control)
        ++reinterpret_cast<std::uint32_t *>(node->_Control)[1];    // [control + 4]
    node->_W30 = 0;                                          // +0x30
    return node;
}
// ---------------------------------------------------------------------------
// vector<0x30-byte element>::_Reallocate(requested).  The element stride is
// 0x30 (three words shifted by 4; the magic 0x2AAAAAAB / sar 3 divides by it)
// and max_size is 0x5555555.  When requested exceeds the current capacity a
// new block is allocated, the old range moved into it, the old block released
// (the element destructor is trivial: the lift has no destroy loop), and the
// three pointers are reinstalled with `requested` as the new capacity.
// @lift 0074DF00
// @this esi
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 3
// @indirect 1
void vector_30_realloc_74DF00(Vector3 *self, std::uint32_t requested)
{
    if (requested > 0x5555555u)
        throw_length_error(g_vectorTooLongMessage);           // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        static_cast<char *>(self->_Cap) - static_cast<char *>(self->_Begin)) / 0x30;
    if (requested > capacity) {
        void *newBlock = allocate_n_48_or_throw_0074E040();    // 0x0074E040 (count in ecx)
        void *oldBegin = self->_Begin;
        void *oldEnd = self->_End;
        // dst in eax, first in edx, last on the stack (the third stack slot
        // carries `requested`; its role is not established).
        copy_elements_30_74F210(newBlock, oldBegin, oldEnd);  // 0x0074F210
        if (oldBegin) {
            --g_liveBlockCount;                               // 0x00EAF02C
            g_opDelete(oldBegin);                            // [0x00943480]
        }
        std::uint32_t used = static_cast<std::uint32_t>(
            static_cast<char *>(oldEnd) - static_cast<char *>(oldBegin)) / 0x30;
        self->_Cap = static_cast<char *>(newBlock) + requested * 0x30; // +0x08
        self->_End = static_cast<char *>(newBlock) + used * 0x30;      // +0x04
        self->_Begin = newBlock;                                       // +0x00
    }
}
// ---------------------------------------------------------------------------
// vector<0x3C-byte element>::push_back(value).  The vector arrives on the
// stack; the value pointer arrives in ecx.  When the value lies inside
// [begin, end) its index is taken first, so it survives the possible
// reallocation, and the source is re-derived after reserve(1); otherwise the
// value is used directly.  The element at end is then copy-constructed from
// the source (00746F10 takes the destination on the stack and the source in
// edi) and the size grows by one element.
// @lift 00746A40
// @this ebx   (the vector arrives on the stack; ecx holds the value pointer)
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 5
// @indirect 0
void vector_3c_push_back(Vector3 *self, Element3C *value)
{
    Element3C *src;
    std::uintptr_t v = reinterpret_cast<std::uintptr_t>(value);
    if (v < reinterpret_cast<std::uintptr_t>(self->_End) &&
        v >= reinterpret_cast<std::uintptr_t>(self->_Begin)) {
        std::uint32_t index = static_cast<std::uint32_t>(
            v - reinterpret_cast<std::uintptr_t>(self->_Begin)) / 0x3C;
        if (self->_End == self->_Cap)
            vector_3c_reserve(self, 1);                       // 0x00746BE0
        src = reinterpret_cast<Element3C *>(
            static_cast<char *>(self->_Begin) + index * 0x3C);
    } else {
        if (self->_End == self->_Cap)
            vector_3c_reserve(self, 1);                       // 0x00746BE0
        src = value;
    }
    Element3C *dst = static_cast<Element3C *>(self->_End);
    if (dst)
        element_copy_746F10(dst, src);                        // 0x00746F10
    self->_End = static_cast<char *>(self->_End) + 0x3C;      // +0x04
}
// ---------------------------------------------------------------------------
// Map node teardown: walks the sibling chain, first recursively destroying the
// child chain at +0x08, then releasing the refcounted block at +0x2C (decrement
// its use count; when both words are zero drop the live count and free it),
// releasing the string at +0x0C when it is not SSO, and finally freeing the
// node itself.  A nil node stops the walk.  The string capacity is reset to
// the SSO value.
// @lift 007726E0
// @this esi
// @class MapNodeString
// @extra 0x0, 0x8   (links are reached through edi)
// @branches 6
// @indirect 3
void tree_node_destroy(MapNodeString *node)
{
    if (node->_Isnil != 0)                                  // +0x31
        return;
    do {
        tree_node_destroy(node->_Child);                    // +0x08, self-recursive
        if (node->_Ref != 0) {                              // +0x2C
            std::uint32_t *block = static_cast<std::uint32_t *>(node->_Ref);
            --block[1];
            if (block[0] == 0 && block[1] == 0) {
                --g_liveBlockCount;                         // 0x00EAF02C
                g_opDelete(node->_Ref);                     // [0x00943480]
            }
            node->_Ref = 0;                                 // +0x2C
        }
        if (node->_Myres >= 0x10) {                          // +0x20
            --g_liveBlockCount;                             // 0x00EAF02C
            g_opDelete(node->_Bx._Ptr);                     // [0x00943480], +0x0C
        }
        --g_liveBlockCount;                                 // 0x00EAF02C
        node->_Myres = 0xF;                                 // +0x20
        node->_Mysize = 0;                                  // +0x1C
        node->_Bx._Buf[0] = 0;                              // +0x0C
        g_opDelete(node);                                   // [0x00943480]
        node = node->_Next;                                 // +0x00
    } while (node->_Isnil == 0);                            // +0x31
}
// ---------------------------------------------------------------------------
// streambuf::sbumpc: two fast paths on the get pointer/count slots, then the
// virtual uflow (+0x1C).  The fast paths are asymmetric in the lift: the first
// returns the character at the incremented pointer, the second the one at the
// old pointer.  A -1 from uflow is returned as is; otherwise the buffered
// character is returned when available, else the tail call at vtable +0x18.
// @lift 004295F0
// @this esi
// @class StreambufSB
// @extra 0x0, 0x20, 0x30
//         (this lift is in the c->reg style, so the field counter sees no object offsets)
// @branches 7
// @indirect 1
int sbumpc_4295F0(StreambufSB *self)
{
    if (*self->_PgptrSlot != 0) {                           // +0x20
        if (*self->_PcountSlot > 1) {                       // +0x30
            --*self->_PcountSlot;
            ++*self->_PgptrSlot;
            return static_cast<unsigned char>(**self->_PgptrSlot);
        }
        if (*self->_PcountSlot > 0) {
            --*self->_PcountSlot;
            char *old = *self->_PgptrSlot;
            *self->_PgptrSlot = old + 1;
            return static_cast<unsigned char>(*old);
        }
    }
    int ch = self->_Vptr00->slot1C(self);                   // +0x00, [vtable + 0x1C]
    if (ch == -1)
        return -1;
    if (*self->_PgptrSlot != 0 && *self->_PcountSlot > 0)   // +0x20, +0x30
        return static_cast<unsigned char>(**self->_PgptrSlot);
    // tail-call jump at 0x00429668: vtable +0x18 (not counted as an indirect)
    return self->_Vptr00->slot18(self);
}
// ---------------------------------------------------------------------------
// Ring-buffer teardown: while elements remain, the slot at
// (count + head - 1) mod capacity is released (its string buffer when not
// SSO) and reset, and the head is cleared when the count drops to zero.
// Leftover non-null slots below capacity are released, then the buffer itself.
// The class is the same shape as the map-node string.
// @lift 00485C10
// @this esi
// @class StringVector
// @branches 10
// @indirect 3
void string_vector_clear(StringVector *self)
{
    while (self->_Count10 != 0) {                            // +0x10
        std::uint32_t index = self->_Count10 + self->_Head0C - 1; // +0x10, +0x0C
        if (index >= self->_Capacity08)                      // +0x08
            index -= self->_Capacity08;
        ElemString *elem = static_cast<ElemString *>(self->_Buffer04[index]); // +0x04
        if (elem->_Myres >= 0x10) {                          // +0x20
            --g_liveBlockCount;                             // 0x00EAF02C
            g_opDelete(elem->_Bx._Ptr);                      // [0x00943480], +0x0C
        }
        elem->_Myres = 0xF;                                 // +0x20
        elem->_Mysize = 0;                                  // +0x1C
        elem->_Bx._Buf[0] = 0;                               // +0x0C
        if (--self->_Count10 == 0)                           // +0x10
            self->_Head0C = 0;                              // +0x0C
    }
    for (std::uint32_t i = self->_Capacity08; i != 0; --i) {  // +0x08
        if (self->_Buffer04[i - 1] != 0) {                    // +0x04
            --g_liveBlockCount;                             // 0x00EAF02C
            g_opDelete(self->_Buffer04[i - 1]);              // [0x00943480]
        }
    }
    if (self->_Buffer04 != 0) {                               // +0x04
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_opDelete(self->_Buffer04);                        // [0x00943480]
    }
    self->_Buffer04 = 0;                                    // +0x04
    self->_Capacity08 = 0;                                   // +0x08
}
// ---------------------------------------------------------------------------
// Map node creation (0x38-byte node): links seeded from the tree head, the
// char key at +0x0C copy-constructed from `source`, and three words copied
// from source +0x1C..+0x24 into +0x28..+0x30.  The string subobject is
// reached after lea edi, [node + 0xC].
// @lift 0084BBF0
// @this edi
// @class MapTree
// @delegated 0x10, 0x14, 0x1C, 0x20, 0x24   (key string after lea edi,[node+0xC])
// @branches 1
// @indirect 0
MapNode28 *map_node_create_84BBF0(MapTree *self, const void *source)
{
    MapNode28 *node = static_cast<MapNode28 *>(allocate_n_56_or_throw_0084B5E0(1)); // 0x0084B5E0
    const char *src = static_cast<const char *>(source);
    node->_Next = self->_Myhead;                             // +0x00
    node->_Parent = self->_Myhead;                           // +0x04
    node->_Left = self->_Myhead;                             // +0x08
    node->_W34 = 0;                                          // +0x34
    node->_Key._Res = 0xF;                                   // +0x20
    node->_Key._Len = 0;                                     // +0x1C
    node->_Key._Bx._Buf[0] = 0;                              // +0x0C
    string_construct(&node->_Key, source, 0, static_cast<std::size_t>(-1)); // 0x004047D0
    node->_Value = *reinterpret_cast<void *const *>(src + 0x1C);   // +0x28
    node->_Control = *reinterpret_cast<void *const *>(src + 0x20); // +0x2C
    node->_W30 = *reinterpret_cast<std::uint16_t const *>(src + 0x24); // +0x30
    return node;
}
// ---------------------------------------------------------------------------
// vector<0x3C-byte element>::insert(where, value).  When the value lies inside
// [begin, end) its index is taken before the possible reserve(1) and the
// source is re-derived afterwards; otherwise the value is used directly.
// The element at end is copy-constructed from the source (destination on the
// stack, source in eax) and the size grows by one element.
// @lift 0047B850
// @this edi   (the vector arrives in edi; ecx holds the value pointer)
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 6
// @indirect 0
void vector_3c_insert_47B850(Vector3 *self, Element3C *value)
{
    Element3C *src;
    std::uintptr_t v = reinterpret_cast<std::uintptr_t>(value);
    if (v < reinterpret_cast<std::uintptr_t>(self->_End) &&
        v >= reinterpret_cast<std::uintptr_t>(self->_Begin)) {
        std::uint32_t index = static_cast<std::uint32_t>(
            v - reinterpret_cast<std::uintptr_t>(self->_Begin)) / 0x3C;
        if (self->_End == self->_Cap)
            vector_reserve_47BF30(self, 1);                 // 0x0047BF30 (count in eax)
        src = reinterpret_cast<Element3C *>(
            static_cast<char *>(self->_Begin) + index * 0x3C);
    } else {
        if (self->_End == self->_Cap)
            vector_reserve_47BF30(self, 1);                 // 0x0047BF30
        src = value;
    }
    Element3C *dst = static_cast<Element3C *>(self->_End);
    if (dst)
        record20_construct(dst, src);                       // 0x0047C8D0 (src in eax)
    self->_End = static_cast<char *>(self->_End) + 0x3C;    // +0x04
}
// ---------------------------------------------------------------------------
// vector<0x3C-byte element>::_Reallocate(requested).  Element stride 0x3C,
// max_size 0x4444444.  When requested exceeds the capacity: allocate, move the
// old range, destroy the old range, release the old block and reinstall the
// three pointers with `requested` as the new capacity.  The helper contracts
// (count in ecx for the allocator, first in ecx for the move) are the lift's.
// @lift 00746C60
// @this esi
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 3
// @indirect 1
void vector_3c_realloc_746C60(Vector3 *self, std::uint32_t requested)
{
    if (requested > 0x4444444u)
        throw_length_error(g_vectorTooLongMessage);          // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        static_cast<char *>(self->_Cap) - static_cast<char *>(self->_Begin)) / 0x3C;
    if (requested > capacity) {
        void *newBlock = allocate_n_60_or_throw_00866620();   // 0x00866620 (count in ecx)
        void *oldBegin = self->_Begin;                        // +0x00
        void *oldEnd = self->_End;                            // +0x04
        // first in ecx, then stack: last, destination, requested
        move_range_8A8EA0(oldBegin, oldEnd, newBlock, requested); // 0x008A8EA0
        std::uint32_t size = static_cast<std::uint32_t>(
            static_cast<char *>(oldEnd) - static_cast<char *>(oldBegin)) / 0x3C;
        if (oldBegin) {
            destroy_range_746EA0(oldBegin, oldEnd, requested);    // 0x00746EA0
            --g_liveBlockCount;                              // 0x00EAF02C
            g_opDelete(oldBegin);                            // [0x00943480]
        }
        self->_Cap = static_cast<char *>(newBlock) + requested * 0x3C; // +0x08
        self->_End = static_cast<char *>(newBlock) + size * 0x3C;      // +0x04
        self->_Begin = newBlock;                                    // +0x00
    }
}
    }
}
