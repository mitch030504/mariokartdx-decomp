// ---------------------------------------------------------------------------
// std_batch6.cpp - std slice of the cont-msg4 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "std_batch6.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Range copy of 0x58-byte records: seven words and a byte, then the two
// embedded strings are constructed from the source element.
// @lift 00720110
// @this edi   (destination element; the destination arrives in ecx)
// @class Record58
// @extra 0x0, 0x20, 0x3C   (first word has no displacement; strings reached through lea)
// @branches 2
// @indirect 0
Record58 *copy_record58(Record58 *dst, const Record58 *end, const Record58 *first)
{
    if (end == first)
        return dst;
    const Record58 *src = end;
    do {
        dst->_W00 = src->_W00;             // +0x00
        dst->_W04 = src->_W04;             // +0x04
        dst->_W08 = src->_W08;             // +0x08
        dst->_W0C = src->_W0C;             // +0x0C
        dst->_W10 = src->_W10;             // +0x10
        dst->_W14 = src->_W14;             // +0x14
        dst->_W18 = src->_W18;             // +0x18
        dst->_B1C = src->_B1C;             // +0x1C
        string_construct(&dst->_Str20, &src->_Str20, 0, static_cast<std::size_t>(-1)); // 0x004047D0
        string_construct(&dst->_Str3C, &src->_Str3C, 0, static_cast<std::size_t>(-1)); // 0x004047D0
        ++src;
        ++dst;
    } while (src != first);
    return dst;
}
// ---------------------------------------------------------------------------
// vector<0x3C-byte element>::reserve(requested): grows to max(1.5*capacity,
// size+requested) after the max_size guard.  The element size arithmetic is
// bytes / 0x3C (magic 0x88888889, sar 5).
// @lift 00746BE0
// @this ecx
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_3c_reserve(Vector3 *self, std::uint32_t requested)
{
    const std::uint32_t maxSize = 0x4444444u;   // 0xFFFFFFFF / 0x3C
    std::uint32_t size = static_cast<std::uint32_t>(
        static_cast<const char *>(self->_End) - static_cast<const char *>(self->_Begin)) / 0x3C;
    if (requested > maxSize - size)
        throw_length_error(g_vectorTooLongMessage);        // 0x008B2BC6
    std::uint32_t wanted = size + requested;
    std::uint32_t capacity = static_cast<std::uint32_t>(
        static_cast<const char *>(self->_Cap) - static_cast<const char *>(self->_Begin)) / 0x3C;
    if (wanted > capacity) {
        std::uint32_t grown = capacity + capacity / 2;
        if (maxSize - capacity / 2 < capacity)
            grown = 0;
        if (grown < wanted)
            grown = wanted;
        vector_realloc_3c_746C60(self, grown);            // 0x00746C60
    }
}
// ---------------------------------------------------------------------------
// vector<0x9C-byte element>::_Insert-ish tail append: when `where` lies inside
// [begin, end) the source is re-derived from its index, otherwise it is used
// directly; the element is copy-constructed into the end slot, three tail
// fields are copied, and the size grows by one element.
// @lift 00411E20
// @this edi
// @class Vector3
// @extra 0x0   (begin pointer has no displacement in the lift)
// @branches 6
// @indirect 0
void vector_append_9c(Vector3 *self, Element9C *where)
{
    Element9C *src;
    if (reinterpret_cast<std::uintptr_t>(where) < reinterpret_cast<std::uintptr_t>(self->_End) &&
        reinterpret_cast<std::uintptr_t>(self->_Begin) <= reinterpret_cast<std::uintptr_t>(where)) {
        std::uint32_t index = static_cast<std::uint32_t>(
            reinterpret_cast<char *>(where) - static_cast<char *>(self->_Begin)) / 0x9C;
        if (self->_End == self->_Cap)
            vector_grow_9c(self);                          // 0x00411F50
        src = reinterpret_cast<Element9C *>(
            static_cast<char *>(self->_Begin) + index * 0x9C);
    } else {
        if (self->_End == self->_Cap)
            vector_grow_9c(self);                          // 0x00411F50
        src = where;
    }
    Element9C *dst = static_cast<Element9C *>(self->_End);
    if (dst) {
        element_copy_410580(src, dst);                     // 0x00410580
        dst->_W90 = src->_W90;                             // +0x90
        dst->_B94 = src->_B94;                             // +0x94
        dst->_F98 = src->_F98;                             // +0x98
    }
    self->_End = static_cast<char *>(self->_End) + 0x9C;    // +0x04
}
// ---------------------------------------------------------------------------
// Container destructor: destroys a tree at +0x10 and a tree/head at +0x00.
// The object arrives on the stack and is moved to ebx.
// @lift 00434240
// @this ebx
// @class TwoTreeContainer
// @extra 0x14   (second tree head reached through lea ebx+0x10)
// @branches 0
// @indirect 2
void pair_tree_dtor(TwoTreeContainer *self)
{
    init_4342F0(self);                                    // 0x004342F0
    void *headB = self->_HeadB;                            // +0x14
    tree_erase_460C60(*static_cast<void **>(headB), headB); // 0x00460C60
    --g_liveBlockCount;                                   // 0x00EAF02C
    g_opDelete(headB);                                    // [0x00943480]
    void *headA = self->_HeadA;                            // +0x04
    tree_erase_460C60(*static_cast<void **>(headA), headA); // 0x00460C60
    --g_liveBlockCount;                                   // 0x00EAF02C
    g_opDelete(self->_HeadA);                             // [0x00943480]
}
// ---------------------------------------------------------------------------
// Find `value` in the list at +0x00, release the matching node, then create a
// node carrying the same value in the list at +0x0C.  The role of the two
// lists is not established; the mechanics are exact.
// @lift 005E73C0
// @this esi
// @class TwoLists
// @extra 0x0   (head pointer has no displacement in the lift)
// @branches 5
// @indirect 1
bool list_move_found(TwoLists *self, const void *value)
{
    ListNode3 *sentinel = self->_HeadA;
    ListNode3 *node = sentinel->_Next;
    if (node == sentinel)
        return false;
    while (node->_Value != value) {                        // +0x08
        node = node->_Next;
        if (node == sentinel)
            return false;
    }
    --g_liveBlockCount;                                   // 0x00EAF02C
    node->_Prev->_Next = node->_Next;
    node->_Next->_Prev = node->_Prev;
    g_opDelete(node);                                     // [0x00943480]
    --self->_SizeA;                                       // +0x04
    ListNode3 *head = self->_HeadB;                        // +0x0C
    ListNode3 *created = list_node_create(head, head->_Prev, &value);       // 0x0084D1B0
    if (0x3FFFFFFEu - self->_SizeB < 1)                    // +0x10
        throw_length_error(g_listTooLongMessage);         // 0x008B2BC6
    ++self->_SizeB;                                       // +0x10
    head->_Prev = created;
    created->_Prev->_Next = created;
    return true;
}
// ---------------------------------------------------------------------------
// List tidy: unlink every node from the sentinel, then per node release the
// refcounted owner at +0x10 (destroying its string at +0x0C when the last
// reference goes) and finally the node itself.
// @lift 007722D0
// @this ebx   (the list head object arrives on the stack)
// @class ListHead
// @extra 0x0   (sentinel pointer has no displacement in the lift)
// @branches 7
// @indirect 2
void list_tidy_nodes(ListHead *self)
{
    ListNode4 *sentinel = reinterpret_cast<ListNode4 *>(self->_Myhead);
    ListNode4 *node = sentinel->_Next;
    sentinel->_Next = sentinel;
    sentinel->_Prev = sentinel;
    self->_Mysize = 0;                                    // +0x04
    while (node != sentinel) {
        ListNode4 *next = node->_Next;
        RefBlock *shared = static_cast<RefBlock *>(node->_Shared);   // +0x10
        if (shared) {
            --shared->_Refs;
            if (shared->_Refs == 0) {
                if (node->_String)                          // +0x0C
                    string_deleting_dtor(node->_String);    // 0x00772A50
                node->_String = 0;                          // +0x0C
                if (shared->_Refs == 0 && shared->_Other == 0) {
                    --g_liveBlockCount;                     // 0x00EAF02C
                    g_opDelete(shared);                     // [0x00943480]
                }
                node->_Shared = 0;                          // +0x10
            }
        }
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_opDelete(node);                                   // [0x00943480]
        node = next;
    }
}
// ---------------------------------------------------------------------------
// Destroy three owned subobjects: a map at +0x18 (head +0x1C) and two lists
// at +0x0C and +0x00 (each list's sentinel is released after its tidy).
// @lift 0076ED40
// @this ebx   (the object arrives on the stack)
// @class TripleContainer
// @extra 0x0, 0xC, 0x1C   (subobjects reached through lea / stored in edi, esi)
// @branches 0
// @indirect 3
void object_containers_dtor(TripleContainer *self)
{
    void *mapHead = self->_MapHead;                        // +0x1C
    tree_erase_772360(*static_cast<void **>(mapHead), mapHead); // 0x00772360
    --g_liveBlockCount;                                   // 0x00EAF02C
    g_opDelete(mapHead);                                  // [0x00943480]
    list_dtor_7722D0(&self->_List0C);                      // 0x007722D0, +0x0C
    --g_liveBlockCount;                                   // 0x00EAF02C
    g_opDelete(self->_List0C._Myhead);                     // [0x00943480]
    list_dtor_7722D0(&self->_List00);                      // 0x007722D0, +0x00
    --g_liveBlockCount;                                   // 0x00EAF02C
    g_opDelete(self->_List00._Myhead);                     // [0x00943480]
}
// ---------------------------------------------------------------------------
// Char-string constructor from a multibyte C string: size the converted
// form with a first conversion pass, allocate and zero a scratch buffer,
// convert into it, then assign the converted text (length by scanning) into
// the string at +0x00 and release the scratch buffer.
// @lift 004BA8F0
// @this edi   (the string object)
// @class StringVal
// @extra 0x0   (string buffer at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 1
StringVal *string_construct_from_chars(StringVal *self, const char *text)
{
    int length = 0;
    string_convert_4BA7F0(text, 0, &length);        // 0x004BA7F0 (measure)
    std::size_t bytes = static_cast<std::size_t>(length) + 1;
    char *buffer = static_cast<char *>(operator_new(bytes));  // 0x00830CA0
    crt_memset(buffer, 0, bytes);                    // 0x008C6F7E
    string_convert_4BA7F0(text, buffer, &length);    // 0x004BA7F0 (convert)
    self->_Myres = 0xF;                             // +0x14
    self->_Mysize = 0;                              // +0x10
    self->_Bx._Buf[0] = 0;                          // +0x00
    const char *p = buffer;
    const char *start = buffer + 1;
    while (*p++)
        ;
    string_assign_404BA0(self, buffer,
                         static_cast<std::uint32_t>(p - start));  // 0x00404BA0
    if (buffer) {
        --g_liveBlockCount;                         // 0x00EAF02C
        g_opDelete(buffer);                         // [0x00943480]
    }
    return self;
}
// ---------------------------------------------------------------------------
// Move one value: when the list at +0x0C is non-empty, take its first node,
// release it and append its payload to the list at +0x00.  The role of the
// two lists is not established; the mechanics are exact.
// @lift 005E7340
// @this esi
// @class TwoLists
// @extra 0x0   (head pointer has no displacement in the lift)
// @branches 3
// @indirect 1
void list_take_and_append(TwoLists *self)
{
    if (static_cast<std::int32_t>(self->_SizeB) > 0) {   // +0x10
        ListNode3 *sentinelB = self->_HeadB;             // +0x0C
        ListNode3 *node = sentinelB->_Next;
        void *value = node->_Value;                      // +0x08
        if (node != sentinelB) {
            node->_Next->_Prev = node->_Prev;
            node->_Prev->_Next = node->_Next;
            --g_liveBlockCount;                         // 0x00EAF02C
            g_opDelete(node);                           // [0x00943480]
            --self->_SizeB;                             // +0x10
        }
        ListNode3 *headA = self->_HeadA;                 // +0x00
        ListNode3 *created = list_node_create(headA, headA->_Prev, &value); // 0x0084D1B0
        if (0x3FFFFFFEu - self->_SizeA < 1)              // +0x04
            throw_length_error(g_listTooLongMessage);   // 0x008B2BC6
        ++self->_SizeA;                                 // +0x04
        headA->_Prev = created;
        created->_Prev->_Next = created;
    }
}
// ---------------------------------------------------------------------------
// Convert a multibyte string to wide characters in two passes: the first
// pass counts converted characters, the second fills a buffer of two bytes
// per character (the multiply is overflow-checked).  Returns the buffer and
// writes a terminator at the final position.  The `out` argument is never
// read by the lift.
// @lift 008B5F43
// @branches 6
// @indirect 0
wchar_t *maklocstr(const char *text, wchar_t *out, const void *locinfo)
{
    (void)out;                                     // never read
    const std::uint32_t slots =
        static_cast<std::uint32_t>(byte_length_8C6E4A(text)) + 1;   // 0x008C6E4A
    std::uint32_t remaining = slots;
    const char *source = text;
    std::uint32_t produced = 0;
    std::uint32_t tmp = 0;
    while (remaining != 0) {
        wchar_t scratch;
        std::int32_t used = static_cast<std::int32_t>(
            locinfo_convert(reinterpret_cast<std::uint16_t *>(&scratch),
                            reinterpret_cast<const std::uint16_t *>(source),
                            remaining, reinterpret_cast<std::uint16_t *>(&tmp),
                            locinfo));         // 0x008B3777
        if (used <= 0)
            break;
        source += used;
        remaining -= static_cast<std::uint32_t>(used);
        ++produced;
    }
    ++produced;                                    // the lift's final inc edi
    std::size_t bytes = static_cast<std::size_t>(produced) * 2;
    if (produced > 0x7FFFFFFFu)                     // mul overflow -> size -1
        bytes = static_cast<std::size_t>(-1);
    wchar_t *buffer = static_cast<wchar_t *>(operator_new(bytes)); // 0x00830CA0
    tmp = 0;
    wchar_t *cursor = buffer;
    const char *fillSource = text;
    std::uint32_t left = produced;
    while (left != 0) {
        std::int32_t used = static_cast<std::int32_t>(
            locinfo_convert(reinterpret_cast<std::uint16_t *>(cursor),
                            reinterpret_cast<const std::uint16_t *>(fillSource),
                            slots, reinterpret_cast<std::uint16_t *>(&tmp),
                            locinfo));         // 0x008B3777
        if (used <= 0)
            break;
        fillSource += used;
        ++cursor;
        --left;
    }
    *cursor = 0;
    return buffer;
}
// ---------------------------------------------------------------------------
// Recursive tree destroy: walks the child at +0x08, releases the refcounted
// block at +0x14 (destroying the string at +0x10 through its vtable when the
// count reaches zero) and frees the node, then continues with the next link
// at +0x00 while it is not the nil sentinel.
// @lift 0088F5C0
// @this ecx   (context pointer, only forwarded to the recursive call)
// @branches 7
// @indirect 3
void tree_destroy_walk(void *context, TreeNode5 *node)
{
    if (node->_Isnil)                              // +0x19
        return;
    do {
        tree_destroy_walk(context, node->_Child);   // 0x0088F5C0, +0x08
        RefBlock *block = static_cast<RefBlock *>(node->_Shared);   // +0x14
        TreeNode5 *next = node->_Next;              // +0x00
        if (block) {
            --block->_Refs;
            if (block->_Refs == 0) {
                void *str = node->_String;          // +0x10
                if (str) {
                    void **vtbl = *static_cast<void ***>(str);
                    reinterpret_cast<void (*)(int)>(vtbl[0])(1);
                }
                node->_String = 0;                 // +0x10
                if (block->_Refs == 0 && block->_Other == 0) {
                    --g_liveBlockCount;            // 0x00EAF02C
                    g_opDelete(block);             // [0x00943480]
                }
                node->_Shared = 0;                 // +0x14
            }
        }
        --g_liveBlockCount;                        // 0x00EAF02C
        g_opDelete(node);                          // [0x00943480]
        node = next;
    } while (!node->_Isnil);                        // +0x19
}
    }
}
