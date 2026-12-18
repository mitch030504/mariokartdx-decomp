#pragma once
// ---------------------------------------------------------------------------
// std_containers.h - container facsimiles used by the B04-std std slice
// (MK_AGP3_FINAL.exe v1.18.16).
//
// Only members the lifted bodies actually reach are declared; every // +0xNN
// comment is the guest byte offset and is what the self-check resolves the
// reconstruction against.  Names are CONFIRMED only where the lift proves the
// shape (writes of the right width, SSO thresholds); otherwise LIKELY.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// String value objects (Dinkumware _String_val): 16-byte _Bx union, then
// _Mysize and _Myres.  The SSO threshold decides the element type: _Myres
// compared with 8 (7 usable) is a wchar_t string, 0x10 (15 usable) a char
// string.  The 16-bit store to _Bx._Buf[0] confirms wchar_t where used.
// ---------------------------------------------------------------------------
class WstringVal {                 // wstring at +0x00 of the enclosing object
public:
    union {
        wchar_t *_Ptr;             // +0x04
        wchar_t _Buf[8];           // +0x04
    } _Bx;
    std::uint32_t _Mysize;          // +0x14
    std::uint32_t _Myres;           // +0x18
};
class Wstring {                    // wstring at +0x00
public:
    union {
        wchar_t *_Ptr;             // +0x00
        wchar_t _Buf[8];           // +0x00
    } _Bx;
    std::uint32_t _Mysize;          // +0x10
    std::uint32_t _Myres;           // +0x14
};
class StringAt10 {                 // char string embedded at +0x10
public:
    union {
        char *_Ptr;                // +0x10
        char _Buf[16];             // +0x10
    } _Bx;
    std::uint32_t _Mysize;          // +0x20
    std::uint32_t _Myres;           // +0x24
};
class StringAt18 {                 // char string embedded at +0x18
public:
    union {
        char *_Ptr;                // +0x18
        char _Buf[16];             // +0x18
    } _Bx;
    std::uint32_t _Mysize;          // +0x28
    std::uint32_t _Myres;           // +0x2C
};
// ---------------------------------------------------------------------------
// Intrusive list (Dinkumware _List_val/_List_nod).
// ---------------------------------------------------------------------------
class ListNode {
public:
    ListNode *_Next;               // +0x00
    ListNode *_Prev;               // +0x04
};
class ListHead {
public:
    ListNode *_Myhead;             // +0x00
    std::uint32_t _Mysize;         // +0x04
};
// One object holding two list heads: the first at +0x00, the second at +0x0C.
class ListPair {
public:
    ListHead _First;               // +0x00
    ListHead _Second;              // +0x0C
};
// ---------------------------------------------------------------------------
// Map/set tree (Dinkumware _Tree).  The head node is a sentinel: its three
// links point at itself when the tree is empty, and _Isnil marks it.
// ---------------------------------------------------------------------------
class MapNode {
public:
    MapNode *_Next;                // +0x00
    MapNode *_Parent;              // +0x04
    MapNode *_Left;                // +0x08
    unsigned char _Isnil;          // +0x15
};
class MapTree {
public:
    std::uint32_t _Unk0;           // +0x00
    MapNode *_Myhead;              // +0x04
    std::uint32_t _Mysize;         // +0x08
};
// ---------------------------------------------------------------------------
// Stream buffers.  The pointer-to-pointer members are the get-area slots the
// lifted code dereferences twice; roles are LIKELY from the sbumpc shape.
// ---------------------------------------------------------------------------
class WstreambufVtable {
public:
    void *slots[7];
    wchar_t (*uflow)(void *self);   // +0x1C
};
class Streambuf {
public:
    WstreambufVtable *vptr;        // +0x00
    wchar_t **_Pgptr;              // +0x20  points at the current get pointer
    std::int32_t *_Pcount;         // +0x30  points at the remaining count
};
class Wstreambuf {
public:
    void **_Link;                  // +0x10  points at the linked slot
    void **_Pgptr;                 // +0x20
    std::int32_t *_Pcount;         // +0x30
    void *_GptrSaved;              // +0x3C
    void *_EgptrSaved;             // +0x40
    char _Base;                    // +0x48  get area base (only reached via lea)
};
// ---------------------------------------------------------------------------
// Locale / facet helpers.
// ---------------------------------------------------------------------------
class LocaleRef {
public:
    void *impl;                    // +0x00
};
class FacetInit {
public:
    void *_Name;                   // +0x08
    void *_Table;                  // +0x0C
    std::uint32_t _Span;           // +0x10
};
// Two-word return of 0x008B3631 (eax, edx).
struct Pair {
    void *first;
    std::uint32_t second;
};
// ---------------------------------------------------------------------------
// Vector header (Dinkumware _Vector_val).
// ---------------------------------------------------------------------------
class Vector3 {
public:
    void *_Begin;                  // +0x00
    void *_End;                    // +0x04
    void *_Cap;                    // +0x08
};
// ---------------------------------------------------------------------------
// Helpers reconstructed or declared by this slice.
// ---------------------------------------------------------------------------
void map_node_dtor(MapTree *self, MapNode *node);              // 0x00697950
void list_clear(ListHead *self);                               // 0x0042FAB0
void *gettnames(LocaleRef *self, void **out);                  // 0x008B5EFB
void crt_free(void *ptr);                                      // 0x008C6B1C
void *wstring_assign(Wstring *self, const wchar_t *text, std::uint32_t count); // 0x008BAE9A
void wstring_array_destroy(void *first, void *last);           // 0x0046B410
Pair locinfo_getcvt(void);                                     // 0x008B3631
std::int32_t locinfo_convert(std::uint16_t *out, const std::uint16_t *in,
                            std::uint32_t count, std::uint16_t *tmp,
                            const void *locinfo);                // 0x008B3777
void wmemcpy_s_limit(void *dst, std::size_t dstBytes,
                     const void *src, std::size_t srcBytes);   // 0x008C6B04
ListNode *list_node_create(ListNode *head, ListNode *where,
                           const void *value);                 // 0x0084D1B0
void throw_length_error(const char *message);                  // 0x008B2BC6
// Function pointer the vector helper calls (role not established).
extern void *(*g_vecHelper)(void *context, void *src, std::size_t bytes); // 0x009434BC
// The map/set tree instance reset by map_reset (sentinel at +0x04).
extern MapTree g_mapTree;                                   // 0x00EB8C78
// ---------------------------------------------------------------------------
// Second batch of shapes.
// ---------------------------------------------------------------------------
// A stored character pointer (the reverse-decimal formatter updates it).
class CharBufferRef {
public:
    char *_Ptr;                    // +0x00
};
// wstring at +0x20 of a 0x3C-byte element.
class StringAt20 {
public:
    union {
        char *_Ptr;                // +0x20
        char _Buf[16];             // +0x20
    } _Bx;
    std::uint32_t _Mysize;          // +0x30
    std::uint32_t _Myres;           // +0x34
};
class Elem3C {
public:
    char _Pad[0x20];               // +0x00
    StringAt20 _String;            // +0x20
};
// 8-word record followed by a string at +0x20.
class Record20 {
public:
    std::uint32_t _Word0;          // +0x00
    std::uint32_t _Word1;          // +0x04
    std::uint32_t _Word2;          // +0x08
    std::uint32_t _Word3;          // +0x0C
    std::uint32_t _Word4;          // +0x10
    std::uint32_t _Word5;          // +0x14
    std::uint32_t _Word6;          // +0x18
    std::uint32_t _Word7;          // +0x1C
    StringAt20 _String;            // +0x20
};
// _Locinfo-like object: 16-byte name at +0x08, conversion vector at +0x18.
class LocinfoName {
public:
    char _Name[16];                // +0x08
    void *_Cvt;                    // +0x18
    std::uint32_t _Span;           // +0x1C
};
// Wide streambuf output area: put pointer slot at +0x24, count slot at +0x34.
class WstreambufOutVtable {
public:
    void *slots[3];
    wchar_t (*overflow)(void *self, wchar_t ch);   // +0x0C
};
class WstreambufOut {
public:
    WstreambufOutVtable *vptr;      // +0x00
    wchar_t **_Pptr;                // +0x24
    std::int32_t *_Pcount;          // +0x34
};
// Refcounted locale facet: refcount at +0x04.
class Facet {
public:
    void *vptr;                    // +0x00
    std::uint32_t _Refs;           // +0x04
};
// 0x34-byte record copied by copy_record34.
class Record34 {
public:
    std::uint32_t _W00;            // +0x00
    std::uint32_t _W04;            // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    std::uint32_t _W10;            // +0x10
    std::uint32_t _W14;            // +0x14
    std::uint32_t _W18;            // +0x18
    std::uint32_t _W1C;            // +0x1C
    std::uint32_t _W20;            // +0x20
    float _F24;                    // +0x24
    std::uint32_t _W28;            // +0x28
    unsigned char _B2C;            // +0x2C
    float _F30;                    // +0x30
};
// Helpers of the second batch.
void *locinfo_name16(void *buffer);                            // 0x008B3361
void *string_construct(void *self, const void *source,
                       std::size_t count, std::size_t extra);      // 0x004047D0
void lockit(void *lock, int mode);                              // 0x008B2F71
void unlockit(void *lock);                                     // 0x008B2F99
// ---------------------------------------------------------------------------
// Third batch of shapes.
// ---------------------------------------------------------------------------
// locale::id-like pair: value pointer, id, link.
class FacetId {
public:
    void *_Ptr;                    // +0x00
    std::uint32_t _Id;             // +0x04
    void *_Next;                   // +0x08
};
class FacetIdSource {
public:
    void *_Ptr;                    // +0x00
    void *_Next;                   // +0x08
};
// char string at +0x04 with an owner word before it.
class StringAt4 {
public:
    void *_Owner;                  // +0x00
    union {
        char *_Ptr;                // +0x04
        char _Buf[16];             // +0x04
    } _Bx;
    std::uint32_t _Mysize;          // +0x14
    std::uint32_t _Myres;           // +0x18
};
// Refcounted pointer pair (object, control block).
class RefPair {
public:
    void *_Object;                 // +0x00
    void *_Control;                // +0x04
};
// Shared owner list head whose role is not established.
extern void *g_refListHead;        // 0x00EC29D4
// Helpers of the third batch.
void vector_node_construct(void *a, void *b, void *c, void *d);   // 0x00835810
void rotate_16(void *where, void *first, void *last);             // 0x008358B0
void tree_erase_helper(void *key, void *node, void *out);         // 0x0088C230
void shared_guard_call(void *arg);                                // 0x0084A030
void refpair_release(void *pair);                                 // 0x007729D0
void wstring_assign_range(Wstring *self, const wchar_t *text,
                          std::size_t offset, std::size_t count); // 0x0040FBB0
// ---------------------------------------------------------------------------
// Fourth batch of shapes.
// ---------------------------------------------------------------------------
class ListNode2 {
public:
    ListNode2 *_Next;              // +0x00
    ListNode2 *_Prev;              // +0x04
    void *_Value;                  // +0x08
};
class ListHeadAt8 {
public:
    void *_Unk0;                   // +0x00
    void *_Unk4;                   // +0x04
    ListNode2 *_Myhead;            // +0x08
    std::uint32_t _Mysize;         // +0x0C
};
// Object whose +0x04 word is a count guarded against 0x3333332.
class CountedLink {
public:
    void *_Link;                   // +0x00
    std::uint32_t _Count;          // +0x04
};
class StringAt1C {
public:
    union {
        char *_Ptr;                // +0x1C
        char _Buf[16];             // +0x1C
    } _Bx;
    std::uint32_t _Mysize;          // +0x2C
    std::uint32_t _Myres;          // +0x30
};
// Two char strings (one at +0x00, one at +0x1C) and a word at +0x38.
class StringPair38 {
public:
    union {
        char *_Ptr;                // +0x00
        char _Buf[16];             // +0x00
    } _Bx;
    std::uint32_t _Mysize;          // +0x10
    std::uint32_t _Myres;          // +0x14
    StringAt1C _Second;            // +0x1C
    void *_Tail;                   // +0x38
};
// Helpers of the fourth batch.
void seh_finally_83589A(void *frame);                             // 0x0083589A
void map_clear_node(void *out, void *key, void *node);            // 0x0074CF50
void vector_reserve2(Vector3 *self);                              // 0x00779F70
void vector_allocate(std::uint32_t capacity);                     // 0x00856EE0
void construct_one(void *dst, const void *src);                   // 0x00606DB0
void vector_reserve(Vector3 *self);                               // 0x004143B0
void wstring_destroy_one(void *element, void *last);              // 0x00469800
void copy_record34(Record34 *dst, const Record34 *src);           // 0x00414B30
// Helpers of the stl vector instantiations.
void vector_realloc_16(Vector3 *self, std::uint32_t capacity);    // 0x00866270
void vector_realloc_3C(Vector3 *self, std::uint32_t capacity);    // 0x00866350
void vector_realloc_18(Vector3 *self, std::uint32_t capacity);    // 0x00866160
void *construct_range(void *dst, void *src, void *unused);        // 0x00866A50
void destroy_range(void *dst, void *src, void *unused);           // 0x00866AB0
void fill_zero16(void *dst, std::uint32_t count);                 // 0x00866780
    }
}
