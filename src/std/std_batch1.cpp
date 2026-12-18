// ---------------------------------------------------------------------------
// std_batch1.cpp - first std slice of the B04-std continuation (MK_AGP3_FINAL.exe
// v1.18.16).  Twenty small functions; each block is annotated for
// tools/selfcheck.py (L1 fields, L2 calls, L3 globals, L4 shape).
// ---------------------------------------------------------------------------
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// std::less<int>
// @lift 00855440
// @branches 0
// @indirect 0
bool less_int(const int *left, const int *right)
{
    return *left < *right;
}
// ---------------------------------------------------------------------------
// wstring::_Tidy: the string starts at +0x04 of the object (8-element SSO
// buffer), so _Bx, _Mysize and _Myres sit at +0x04/+0x14/+0x18.
// @lift 0047DEB0
// @this esi
// @class WstringVal
// @branches 1
// @indirect 1
void wstring_tidy(WstringVal *self)
{
    if (self->_Myres >= 8) {                // +0x18: heap buffer?
        wchar_t *buffer = self->_Bx._Ptr;   // +0x04
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(buffer);                // [0x00943480]
    }
    self->_Myres = 7;                      // +0x18
    self->_Mysize = 0;                     // +0x14
    self->_Bx._Buf[0] = 0;                 // +0x04
}
// ---------------------------------------------------------------------------
// Map reset: destroy the tree rooted at the sentinel's _Parent, then make the
// sentinel empty again.  The tree object is at 0x00EB8C78: _Myhead +0x04,
// _Mysize +0x08.
// @lift 00697820
// @branches 0
// @indirect 0
void map_reset()
{
    map_node_dtor(&g_mapTree, g_mapTree._Myhead->_Parent);   // 0x00697950
    g_mapTree._Myhead->_Parent = g_mapTree._Myhead;           // +0x04
    g_mapTree._Myhead->_Next = g_mapTree._Myhead;             // +0x00
    g_mapTree._Myhead->_Left = g_mapTree._Myhead;             // +0x08
    g_mapTree._Mysize = 0;                                    // +0x08
}
// ---------------------------------------------------------------------------
// std::string::_Tidy on the string embedded at +0x18 (char string, 16-byte
// SSO buffer, so the threshold is 0x10).
// @lift 007702B0
// @this esi
// @class StringAt18
// @branches 1
// @indirect 1
void string_tidy_at18(StringAt18 *self)
{
    if (self->_Myres >= 0x10) {             // +0x2C
        char *buffer = self->_Bx._Ptr;      // +0x18
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(buffer);                // [0x00943480]
    }
    self->_Myres = 0xF;                    // +0x2C
    self->_Mysize = 0;                     // +0x28
    self->_Bx._Buf[0] = 0;                 // +0x18
}
// ---------------------------------------------------------------------------
// Vector range helper.  Register convention: eax = high end, ecx = low end,
// [ebp+8] = context pointer.  It calls the function pointer at 0x009434BC with
// (context, low, ((high - low) >> 2) * 4) and returns the result offset by the
// byte count.  The callee's role is not established.
// @lift 0047C6B0
// @branches 0
// @indirect 1
void *vector_helper_0047C6B0(void *context, void *low, void *high)
{
    std::ptrdiff_t count = (static_cast<char *>(high) - static_cast<char *>(low)) >> 2;
    std::ptrdiff_t bytes = count * 4;
    void *result = g_vecHelper(context, low, bytes);   // [0x009434BC]
    return static_cast<char *>(result) + bytes;
}
// ---------------------------------------------------------------------------
// Copy `count` 4-byte elements from src to dst; returns dst + count*4.
// @lift 008870F0
// @branches 2
// @indirect 0
void *copy_words(void *dst, const void *src, std::size_t count)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(src);
    for (std::size_t i = 0; i < count; ++i) {
        *reinterpret_cast<std::uint32_t *>(d) = *reinterpret_cast<const std::uint32_t *>(s);
        d += 4;
        s += 4;
    }
    return static_cast<unsigned char *>(dst) + count * 4;
}
// ---------------------------------------------------------------------------
// wstring constructor: install the SSO defaults, then assign.
// @lift 008BDE4E
// @extra 0x0   (offset 0 has no displacement in the lift)
// @this esi
// @class Wstring
// @branches 0
// @indirect 0
Wstring *wstring_ctor(Wstring *self, const wchar_t *text, std::uint32_t count)
{
    self->_Myres = 7;                      // +0x14
    self->_Mysize = 0;                     // +0x10
    self->_Bx._Buf[0] = 0;                 // +0x00
    wstring_assign(self, text, count);     // 0x008BAE9A
    return self;
}
// ---------------------------------------------------------------------------
// Pair-of-lists destructor: clear each list, then release its sentinel.
// @lift 005E7200
// @this esi
// @class ListPair
// @extra 0x0C, 0x0   (second list head only through lea; first word has no displacement)
// @branches 0
// @indirect 2
void list_pair_dtor(ListPair *self)
{
    list_clear(&self->_Second);            // +0x0C; 0x0042FAB0
    void *second = self->_Second._Myhead;
    --g_liveBlockCount;                   // 0x00EAF02C
    g_opDelete(second);                   // [0x00943480]
    list_clear(&self->_First);             // +0x00; 0x0042FAB0
    void *first = self->_First._Myhead;
    --g_liveBlockCount;                   // 0x00EAF02C
    g_opDelete(first);                    // [0x00943480]
}
// ---------------------------------------------------------------------------
// _Maklocchr: convert one character through the _Locinfo conversion state.
// [ebp+8] is the source character, [ebp+0x10] the _Locinfo; the two locals
// are the 32-bit result and a scratch word.
// @lift 008B5F15
// @branches 0
// @indirect 0
std::uint16_t maklocchr(std::uint16_t ch, const void *locinfo)
{
    std::uint32_t result = 0;
    std::uint32_t scratch = 0;
    locinfo_convert(reinterpret_cast<std::uint16_t *>(&result), &ch, 1,
                    reinterpret_cast<std::uint16_t *>(&scratch), locinfo);  // 0x008B3777
    return static_cast<std::uint16_t>(result);
}
// ---------------------------------------------------------------------------
// String destructor on the string embedded at +0x10: tidy, then release the
// enclosing object.
// @lift 008672F0
// @this esi
// @class StringAt10
// @branches 1
// @indirect 2
void string_dtor_at10(StringAt10 *self)
{
    if (self->_Myres >= 0x10) {             // +0x24
        char *buffer = self->_Bx._Ptr;      // +0x10
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(buffer);                // [0x00943480]
    }
    --g_liveBlockCount;                    // 0x00EAF02C
    self->_Myres = 0xF;                    // +0x24
    self->_Mysize = 0;                     // +0x20
    self->_Bx._Buf[0] = 0;                 // +0x10
    g_opDelete(self);                      // [0x00943480]
}
// ---------------------------------------------------------------------------
// Facet initialiser: fetch the conversion table, take the locale name table,
// store both and free the name slot (the lift clears the slot before the
// free, so the free receives null).
// @lift 008B607D
// @this esi
// @class FacetInit
// @branches 0
// @indirect 0
void facet_init_from_name(FacetInit *self, LocaleRef *locale)
{
    Pair cvt = locinfo_getcvt();           // 0x008B3631 (eax, edx)
    self->_Table = cvt.first;              // +0x0C
    self->_Span = cvt.second;              // +0x10
    void *names = locale;
    gettnames(locale, &names);             // 0x008B5EFB
    self->_Name = names;                  // +0x08
    names = 0;
    crt_free(names);                      // 0x008C6B1C
}
// ---------------------------------------------------------------------------
// Copy a range of 4-byte elements, skipping the store when the destination is
// null; returns the advanced destination.
// @lift 0047CA10
// @branches 3
// @indirect 0
void *copy_range(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(first);
    const unsigned char *e = static_cast<const unsigned char *>(last);
    while (s != e) {
        if (d)
            *reinterpret_cast<std::uint32_t *>(d) = *reinterpret_cast<const std::uint32_t *>(s);
        s += 4;
        d += 4;
    }
    return d;
}
// ---------------------------------------------------------------------------
// Destroy the wstring elements of a vector and reset its three pointers.
// The lift passes the uninitialised [ebp-4] as a dummy stack argument to the
// element destroyer; that argument is not reproduced.
// @lift 00469670
// @extra 0x0   (offset 0 has no displacement in the lift)
// @this esi
// @class Vector3
// @branches 1
// @indirect 1
void vector_wstring_destroy(Vector3 *self)
{
    if (self->_Begin) {
        wstring_array_destroy(self->_Begin, self->_End);   // 0x0046B410 (eax, edi)
        --g_liveBlockCount;                   // 0x00EAF02C
        g_opDelete(self->_Begin);             // [0x00943480]
    }
    self->_Begin = 0;                         // +0x00
    self->_End = 0;                           // +0x04
    self->_Cap = 0;                           // +0x08
}
// ---------------------------------------------------------------------------
// basic_streambuf<wchar_t>::sbumpc: consume one wide character from the get
// area, or delegate to uflow (vtable slot +0x1C).
// @lift 008B693E
// @extra 0x0   (offset 0 has no displacement in the lift)
// @this ecx
// @class Streambuf
// @branches 2
// @indirect 1
wchar_t sbumpc(Streambuf *self)
{
    wchar_t *gptr = *self->_Pgptr;              // +0x20
    std::int32_t remaining = gptr ? *self->_Pcount : 0;   // +0x30
    if (remaining > 0) {
        --*self->_Pcount;                      // +0x30
        wchar_t ch = *gptr;
        *self->_Pgptr = gptr + 1;               // +0x20
        return ch;
    }
    return self->vptr->uflow(self);             // +0x00, [vptr+0x1C]
}
// ---------------------------------------------------------------------------
// Streambuf get-area reset: relink the slot at +0x10 to the in-object base at
// +0x48 and recompute the saved get/end pointers and the remaining count.
// Member roles are LIKELY from this shape.
// @lift 00428B90
// @this ecx
// @class Wstreambuf
// @extra 0x48   (base reached only through lea)
// @branches 1
// @indirect 0
void streambuf_reset_get_area(Wstreambuf *self)
{
    void **link = self->_Link;                  // +0x10
    void *base = &self->_Base;                  // +0x48
    if (*link != base) {
        self->_GptrSaved = *link;               // +0x3C
        self->_EgptrSaved = reinterpret_cast<void *>(
            *self->_Pcount + reinterpret_cast<std::intptr_t>(*self->_Pgptr));  // +0x40
    }
    *link = base;
    *self->_Pgptr = base;                       // +0x20
    *self->_Pcount = static_cast<std::int32_t>(
        reinterpret_cast<char *>(self) - reinterpret_cast<char *>(base) + 0x49);  // +0x30
}
// ---------------------------------------------------------------------------
// _LStrxfrm: copy the shorter of the two wide ranges to dst (through the
// bounded copy at 0x008C6B04) and return the source length.  The arguments are
// [ebp+8] dst, [ebp+0xC] dst end, [ebp+0x10] src, [ebp+0x14] src end.
// @lift 008B6868
// @branches 1
// @indirect 0
std::ptrdiff_t lstrxfrm(wchar_t *dst, wchar_t *dstEnd, const wchar_t *src, const wchar_t *srcEnd)
{
    std::ptrdiff_t dstCount = (reinterpret_cast<char *>(dstEnd) - reinterpret_cast<char *>(dst)) >> 1;
    std::ptrdiff_t srcCount = (reinterpret_cast<const char *>(srcEnd) - reinterpret_cast<const char *>(src)) >> 1;
    if (srcCount <= dstCount)
        wmemcpy_s_limit(dst, dstCount * 2, src, srcCount * 2);   // 0x008C6B04
    return srcCount;
}
// ---------------------------------------------------------------------------
// List clear: detach the sentinel and release every node, restoring the
// cached live-block count afterwards.
// @lift 0042FAB0
// @extra 0x0   (offset 0 has no displacement in the lift)
// @this edi
// @class ListHead
// @branches 2
// @indirect 1
void list_clear(ListHead *self)
{
    ListNode *first = self->_Myhead->_Next;     // +0x00
    self->_Myhead->_Next = self->_Myhead;
    self->_Myhead->_Prev = self->_Myhead;
    self->_Mysize = 0;                          // +0x04
    if (first != self->_Myhead) {
        int liveBlocks = g_liveBlockCount;      // 0x00EAF02C
        do {
            ListNode *next = first->_Next;
            --liveBlocks;
            g_opDelete(first);                  // [0x00943480]
            first = next;
        } while (first != self->_Myhead);
        g_liveBlockCount = liveBlocks;          // 0x00EAF02C
    }
}
// ---------------------------------------------------------------------------
// List node append with the length check: create the node, guard the count
// against 0x3FFFFFFE and relink it at the tail.
// @lift 005E7300
// @extra 0x0   (offset 0 has no displacement in the lift)
// @this edi
// @class ListHead
// @branches 1
// @indirect 0
void list_append_checked(ListHead *self, const void *value)
{
    ListNode *head = self->_Myhead;              // +0x00
    ListNode *node = list_node_create(head, head->_Prev, value);   // 0x0084D1B0
    std::uint32_t size = self->_Mysize;           // +0x04
    if (0x3FFFFFFEu - size < 1)
        throw_length_error(reinterpret_cast<const char *>(0x0099C778));   // 0x008B2BC6
    self->_Mysize = size + 1;                     // +0x04
    head->_Prev = node;
    node->_Prev->_Next = node;
}
// ---------------------------------------------------------------------------
// Swap-ranges helper for 8-byte elements: zero the destination element, then
// swap both words with the source unless they are the same object.
// @lift 007F1680
// @branches 4
// @indirect 0
void swap_ranges8(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *f = static_cast<const unsigned char *>(first);
    const unsigned char *l = static_cast<const unsigned char *>(last);
    while (f != l) {
        if (d) {
            *reinterpret_cast<std::uint32_t *>(d) = 0;
            *reinterpret_cast<std::uint32_t *>(d + 4) = 0;
            if (d != f) {
                std::uint32_t t1 = *reinterpret_cast<std::uint32_t *>(d + 4);
                *reinterpret_cast<std::uint32_t *>(d + 4) = *reinterpret_cast<const std::uint32_t *>(f + 4);
                *reinterpret_cast<std::uint32_t *>(const_cast<unsigned char *>(f) + 4) = t1;
                std::uint32_t t0 = *reinterpret_cast<std::uint32_t *>(d);
                *reinterpret_cast<std::uint32_t *>(d) = *reinterpret_cast<const std::uint32_t *>(f);
                *reinterpret_cast<std::uint32_t *>(const_cast<unsigned char *>(f)) = t0;
            }
        }
        f += 8;
        d += 8;
    }
}
// ---------------------------------------------------------------------------
// Copy 0x18-byte elements (six words; the second word moves through the x87
// unit, so it is kept as a float copy).
// @lift 00866A10
// @branches 2
// @indirect 0
void copy_elements24(void *dst, const void *first, const void *last)
{
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *f = static_cast<const unsigned char *>(first);
    const unsigned char *l = static_cast<const unsigned char *>(last);
    while (f != l) {
        *reinterpret_cast<std::uint32_t *>(d) = *reinterpret_cast<const std::uint32_t *>(f);
        float fp = *reinterpret_cast<const float *>(f + 4);
        *reinterpret_cast<float *>(d + 4) = fp;
        *reinterpret_cast<std::uint32_t *>(d + 8) = *reinterpret_cast<const std::uint32_t *>(f + 8);
        *reinterpret_cast<std::uint32_t *>(d + 0xC) = *reinterpret_cast<const std::uint32_t *>(f + 0xC);
        *reinterpret_cast<std::uint32_t *>(d + 0x10) = *reinterpret_cast<const std::uint32_t *>(f + 0x10);
        *reinterpret_cast<std::uint32_t *>(d + 0x14) = *reinterpret_cast<const std::uint32_t *>(f + 0x14);
        f += 0x18;
        d += 0x18;
    }
}
    }
}
