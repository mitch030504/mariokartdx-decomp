// ---------------------------------------------------------------------------
// std_batch2.cpp - second std slice of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// The locale lock guard used by the facet helpers.
struct Lockit {
    void *prev;
};
// ---------------------------------------------------------------------------
// Reverse decimal formatter: writes the digits of value backwards from
// (*end - 1), terminates it, then stores the new start through end.
// @lift 00894F70
// @this edi
// @class CharBufferRef
// @extra 0x0   (offset 0 has no displacement in the lift)
// @branches 1
// @indirect 0
void format_uint_backward(CharBufferRef *end, unsigned value)
{
    char *p = --end->_Ptr;                      // +0x00
    *p = 0;
    do {
        unsigned quotient = static_cast<unsigned>(
            (static_cast<std::uint64_t>(0xCCCCCCCDu) * value) >> 32) >> 3;
        unsigned digit = value - quotient * 10;
        *--p = static_cast<char>(digit + '0');
        value = quotient;
    } while (value);
    end->_Ptr = p;                             // +0x00
}
// ---------------------------------------------------------------------------
// _Locinfo-like constructor: copy the 16-byte locale name to +0x08, then the
// conversion vector to +0x18/+0x1C.  The stack argument is never read.
// @lift 008B5FDF
// @this ebx   (the object; ecx moved into ebx at 008B5FEE)
// @class LocinfoName
// @extra 0x08   (name buffer reached through lea)
// @branches 0
// @indirect 0
void locinfo_ctor_from(LocinfoName *self, const char *name)
{
    (void)name;                                // the lift never reads [ebp+8]
    char scratch[0x10];
    const std::uint32_t *source =
        static_cast<const std::uint32_t *>(locinfo_name16(scratch));   // 0x008B3361
    std::uint32_t *dest = reinterpret_cast<std::uint32_t *>(self->_Name);   // +0x08
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
    dest[3] = source[3];
    Pair cvt = locinfo_getcvt();               // 0x008B3631 (eax, edx)
    self->_Cvt = cvt.first;                    // +0x18
    self->_Span = cvt.second;                  // +0x1C
}
// ---------------------------------------------------------------------------
// Destroy an array of 0x3C-byte elements whose string sits at +0x20.
// @lift 0047C7C0
// @branches 3
// @indirect 1
void destroy_string_array3C(void *first, void *last)
{
    unsigned char *p = static_cast<unsigned char *>(first);
    unsigned char *end = static_cast<unsigned char *>(last);
    while (p != end) {
        StringAt20 *element = reinterpret_cast<StringAt20 *>(p + 0x20);
        if (element->_Myres >= 0x10) {          // +0x34
            char *buffer = element->_Bx._Ptr;   // +0x20
            --g_liveBlockCount;                // 0x00EAF02C
            g_opDelete(buffer);                // [0x00943480]
        }
        element->_Myres = 0xF;                 // +0x34
        element->_Mysize = 0;                  // +0x30
        element->_Bx._Buf[0] = 0;               // +0x20
        p += 0x3C;
    }
}
// ---------------------------------------------------------------------------
// Copy the 8-word record and construct the embedded string at +0x20.
// @lift 0047C8D0
// @this esi
// @class Record20
// @extra 0x20, 0x0   (embedded string through lea; first word has no displacement)
// @branches 0
// @indirect 0
Record20 *record20_construct(Record20 *self, const Record20 *source)
{
    self->_Word0 = source->_Word0;             // +0x00
    self->_Word1 = source->_Word1;             // +0x04
    self->_Word2 = source->_Word2;             // +0x08
    self->_Word3 = source->_Word3;             // +0x0C
    self->_Word4 = source->_Word4;             // +0x10
    self->_Word5 = source->_Word5;             // +0x14
    self->_Word6 = source->_Word6;             // +0x18
    self->_Word7 = source->_Word7;             // +0x1C
    self->_String._Myres = 0xF;                // +0x34
    self->_String._Mysize = 0;                 // +0x30
    self->_String._Bx._Buf[0] = 0;             // +0x20
    string_construct(&self->_String, &source->_String, 0, static_cast<std::size_t>(-1));   // 0x004047D0
    return self;
}
// ---------------------------------------------------------------------------
// Destroy a range of 0x1C-byte wstring elements and restore the cached
// live-block count afterwards.
// @lift 0046B410
// @branches 3
// @indirect 1
void wstring_array_destroy(void *first, void *last)
{
    unsigned char *p = static_cast<unsigned char *>(first);
    unsigned char *end = static_cast<unsigned char *>(last);
    if (p == end)
        return;
    int liveBlocks = g_liveBlockCount;         // 0x00EAF02C
    do {
        Wstring *element = reinterpret_cast<Wstring *>(p);
        if (element->_Myres >= 8) {             // +0x14
            wchar_t *buffer = element->_Bx._Ptr;   // +0x00
            --liveBlocks;
            g_opDelete(buffer);               // [0x00943480]
        }
        element->_Myres = 7;                   // +0x14
        element->_Mysize = 0;                  // +0x10
        element->_Bx._Buf[0] = 0;              // +0x00
        p += 0x1C;
    } while (p != end);
    g_liveBlockCount = liveBlocks;            // 0x00EAF02C
}
// ---------------------------------------------------------------------------
// Wide streambuf put-character: consume a slot of the put area, else delegate
// to overflow (vtable slot +0x0C).
// @lift 0046B560
// @this ecx
// @class WstreambufOut
// @extra 0x0   (vptr at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 1
wchar_t sputc(WstreambufOut *self, wchar_t ch)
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
// Erase one node from the list; returns the next iterator through out.
// @lift 005E7640
// @this esi
// @class ListHead
// @extra 0x0   (sentinel at offset 0 has no displacement in the lift)
// @branches 1
// @indirect 1
ListNode **list_erase(ListHead *self, ListNode *node, ListNode **out)
{
    ListNode *next = node->_Next;
    if (node != self->_Myhead) {               // +0x00
        node->_Prev->_Next = next;
        next->_Prev = node->_Prev;
        --g_liveBlockCount;                   // 0x00EAF02C
        g_opDelete(node);                     // [0x00943480]
        --self->_Mysize;                      // +0x04
    }
    *out = next;
    return out;
}
// ---------------------------------------------------------------------------
// Facet refcount release: decrement under the locale lock and return the
// facet when the count reaches zero (the neg/sbb/not idiom).
// @lift 0042A080
// @this edi   (the facet; ecx on entry)
// @class Facet
// @branches 2
// @indirect 0
Facet *facet_decref(Facet *self)
{
    Lockit lock;
    lockit(&lock, 0);                         // 0x008B2F71
    if (self->_Refs && self->_Refs < 0xFFFFFFFFu)   // +0x04
        --self->_Refs;                        // +0x04
    Facet *result = self->_Refs ? 0 : self;
    unlockit(&lock);                          // 0x008B2F99
    return result;
}
// ---------------------------------------------------------------------------
// Copy a range of 0x14-byte elements, skipping the store when dst is null;
// returns the advanced destination.
// @lift 0047CB20
// @branches 3
// @indirect 0
void *copy_elements20(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(first);
    const unsigned char *e = static_cast<const unsigned char *>(last);
    while (s != e) {
        if (d) {
            for (int i = 0; i < 5; ++i)
                reinterpret_cast<std::uint32_t *>(d)[i] =
                    reinterpret_cast<const std::uint32_t *>(s)[i];
        }
        s += 0x14;
        d += 0x14;
    }
    return d;
}
// ---------------------------------------------------------------------------
// Copy one 0x34-byte record (ten words, a float, a word, a byte, a float).
// @lift 00414B30
// @branches 1
// @indirect 0
void copy_record34(Record34 *dst, const Record34 *src)
{
    if (!dst)
        return;
    dst->_W00 = src->_W00;                    // +0x00
    dst->_W04 = src->_W04;                    // +0x04
    dst->_W08 = src->_W08;                    // +0x08
    dst->_W0C = src->_W0C;                    // +0x0C
    dst->_W10 = src->_W10;                    // +0x10
    dst->_W14 = src->_W14;                    // +0x14
    dst->_W18 = src->_W18;                    // +0x18
    dst->_W1C = src->_W1C;                    // +0x1C
    dst->_W20 = src->_W20;                    // +0x20
    dst->_F24 = src->_F24;                    // +0x24
    dst->_W28 = src->_W28;                    // +0x28
    dst->_B2C = src->_B2C;                    // +0x2C
    dst->_F30 = src->_F30;                    // +0x30
}
    }
}
