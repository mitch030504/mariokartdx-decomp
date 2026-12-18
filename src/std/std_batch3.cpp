// ---------------------------------------------------------------------------
// std_batch3.cpp - third std slice of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// The locale lock guard (same shape as in std_batch2.cpp).
struct Lockit {
    void *prev;
};
// ---------------------------------------------------------------------------
// Wide streambuf put-character (second instantiation, put slots at +0x24/+0x34).
// @lift 008B696F
// @this ecx
// @class WstreambufOut
// @extra 0x0   (vptr at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 1
wchar_t sputc_b(WstreambufOut *self, wchar_t ch)
{
    if (*self->_Pptr) {                       // +0x24
        if (*self->_Pcount > 0) {              // +0x34
            --*self->_Pcount;                 // +0x34
            wchar_t *slot = *self->_Pptr;      // +0x24
            *self->_Pptr = slot + 1;
            *slot = ch;
            return ch;
        }
    }
    return self->vptr->overflow(self, ch);     // +0x00, [vptr+0x0C]
}
// ---------------------------------------------------------------------------
// Copy a range of 0x18-byte elements (float second word) when dst is non-null;
// returns the advanced destination.
// @lift 00866B40
// @branches 3
// @indirect 0
void *copy_elements24_guarded(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(first);
    const unsigned char *e = static_cast<const unsigned char *>(last);
    while (s != e) {
        if (d) {
            *reinterpret_cast<std::uint32_t *>(d) = *reinterpret_cast<const std::uint32_t *>(s);
            float fp = *reinterpret_cast<const float *>(s + 4);
            *reinterpret_cast<float *>(d + 4) = fp;
            *reinterpret_cast<std::uint32_t *>(d + 8) = *reinterpret_cast<const std::uint32_t *>(s + 8);
            *reinterpret_cast<std::uint32_t *>(d + 0xC) = *reinterpret_cast<const std::uint32_t *>(s + 0xC);
            *reinterpret_cast<std::uint32_t *>(d + 0x10) = *reinterpret_cast<const std::uint32_t *>(s + 0x10);
            *reinterpret_cast<std::uint32_t *>(d + 0x14) = *reinterpret_cast<const std::uint32_t *>(s + 0x14);
        }
        s += 0x18;
        d += 0x18;
    }
    return d;
}
// ---------------------------------------------------------------------------
// locale::id initialisation: clear the id, then adopt the source's value when
// it already has one; when the value is still being created, spin once on the
// locale lock and only link the source's successor.
// @lift 00898280
// @this esi
// @class FacetId
// @extra 0x0   (value pointer at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 0
FacetId *facet_id_init(FacetId *self, FacetIdSource *source)
{
    self->_Ptr = 0;                           // +0x00
    self->_Id = 0;                            // +0x04
    void *value = source->_Ptr;               // +0x00
    if (value) {
        value = *static_cast<void **>(value);
        if (!value) {
            Lockit lock;
            lockit(&lock, 3);                 // 0x008B2F71
            unlockit(&lock);                  // 0x008B2F99
            self->_Next = source->_Next;      // +0x08
            return self;
        }
        self->_Ptr = *static_cast<void **>(value);   // +0x00
    }
    self->_Next = source->_Next;              // +0x08
    return self;
}
// ---------------------------------------------------------------------------
// Vector insert tail entry: construct the new elements, rotate the tail into
// place and advance the end pointer.
// Register convention: ebx = vector, edi = element count, ecx = third range
// pointer; stack arguments [ebp+8] (unread), [ebp+0xC] where, [ebp+0x10] first,
// [ebp+0x14] last.
// @lift 00835715
// @branches 2
// @indirect 0
void vector_insert_tail(Vector3 *self, void *where, void *first, void *last,
                        void *extra, std::uint32_t count)
{
    vector_node_construct(first, last, extra, last);   // 0x00835810
    unsigned char *end = static_cast<unsigned char *>(self->_End);   // +0x04
    std::uint32_t bytes = count << 4;
    unsigned char *newEnd = end + bytes;
    if (where != end && end != newEnd)
        rotate_16(where, end, newEnd);                   // 0x008358B0
    self->_End = static_cast<char *>(self->_End) + bytes;            // +0x04
}
// ---------------------------------------------------------------------------
// wstring constructor from a character range with the -1 sentinel.
// @lift 0046A470
// @this ecx
// @class Wstring
// @extra 0x0   (buffer at offset 0 has no displacement in the lift)
// @branches 1
// @indirect 0
Wstring *wstring_ctor_from(Wstring *self, const wchar_t *text)
{
    if (self) {
        self->_Mysize = 0;                    // +0x10
        self->_Myres = 7;                     // +0x14
        self->_Bx._Buf[0] = 0;                 // +0x00
        wstring_assign_range(self, text, 0, static_cast<std::size_t>(-1));  // 0x0040FBB0
    }
    return self;
}
// ---------------------------------------------------------------------------
// Map clear for the global tree at 0x00EB8C78: erase every node below the
// sentinel, then reinitialise it.
// @lift 00697780
// @branches 2
// @indirect 1
void map_clear_global()
{
    MapNode *head = g_mapTree._Myhead;            // +0x04
    MapNode *node = head->_Parent;
    if (!node->_Isnil) {                          // +0x15
        do {
            map_node_dtor(&g_mapTree, node->_Left);   // 0x00697950
            MapNode *next = node->_Next;
            --g_liveBlockCount;                  // 0x00EAF02C
            g_opDelete(node);                    // [0x00943480]
            node = next;
        } while (!node->_Isnil);
    }
    g_mapTree._Myhead->_Parent = g_mapTree._Myhead;   // +0x04
    g_mapTree._Myhead->_Next = g_mapTree._Myhead;     // +0x00
    g_mapTree._Myhead->_Left = g_mapTree._Myhead;     // +0x08
    g_mapTree._Mysize = 0;                            // +0x08
}
// ---------------------------------------------------------------------------
// Erase one tree node (SEH frame skipped): run the erase helper with the
// node's key, then release the node.
// @lift 0088C0E0
// @branches 0
// @indirect 1
void tree_erase_one(void *self)
{
    void *node = *reinterpret_cast<void **>(static_cast<char *>(self) + 4);
    void *key = *reinterpret_cast<void **>(node);
    void *out[4];
    tree_erase_helper(key, node, out);         // 0x0088C230 (out passed in edi)
    --g_liveBlockCount;                       // 0x00EAF02C
    g_opDelete(node);                         // [0x00943480]
}
// ---------------------------------------------------------------------------
// Byte-wise wide-string less-than: compares the two-byte units low byte first;
// stops as soon as the high byte is zero.  Null pointers order first.
// @lift 0088D7F0
// @branches 6
// @indirect 0
bool wstring_less(const wchar_t *left, const wchar_t *right)
{
    if (!left)
        return true;
    if (!right)
        return false;
    const unsigned char *a = reinterpret_cast<const unsigned char *>(left);
    const unsigned char *b = reinterpret_cast<const unsigned char *>(right);
    for (;;) {
        unsigned char al = *a;
        if (al != *b)
            return al < *b;
        if (al == 0)
            return false;
        unsigned char ah = a[1];
        if (ah != b[1])
            return ah < b[1];
        a += 2;
        b += 2;
        if (ah == 0)
            return false;
    }
}
// ---------------------------------------------------------------------------
// String deleting destructor: release the owner word through the shared guard,
// tidy the string at +0x04, then free the object.
// @lift 00772A50
// @this ebx   (the object; [ebp+8])
// @class StringAt4
// @extra 0x0   (owner word at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 2
void string_deleting_dtor(StringAt4 *self)
{
    if (self->_Owner) {                       // +0x00
        void *guard = *reinterpret_cast<void **>(g_refListHead);   // 0x00EC29D4
        shared_guard_call(guard);             // 0x0084A030 (argument in esi)
    }
    if (self->_Myres >= 0x10) {                // +0x18
        char *buffer = self->_Bx._Ptr;         // +0x04
        --g_liveBlockCount;                   // 0x00EAF02C
        g_opDelete(buffer);                   // [0x00943480]
    }
    --g_liveBlockCount;                       // 0x00EAF02C
    self->_Myres = 0xF;                       // +0x18
    self->_Mysize = 0;                        // +0x14
    self->_Bx._Buf[0] = 0;                    // +0x04
    g_opDelete(self);                         // [0x00943480]
}
// ---------------------------------------------------------------------------
// Refcounted-pointer pair assignment: adopt the source's control block and
// object, raise both counts, then release the temporary pair.
// @lift 00868140
// @this ecx   (the source pair)
// @class RefPair
// @extra 0x0   (object word at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
RefPair *refpair_assign(RefPair *out, const RefPair *source)
{
    void *control = source->_Control;          // +0x04
    if (control && *static_cast<int *>(control)) {
        void *object = source->_Object;        // +0x00
        if (object)
            ++*static_cast<int *>(control);
        out->_Object = object;
        out->_Control = control;
        ++*static_cast<int *>(control);
        RefPair temp = { object, control };
        refpair_release(&temp);               // 0x007729D0 (argument in esi)
        return out;
    }
    out->_Object = 0;
    out->_Control = 0;
    return out;
}
    }
}
