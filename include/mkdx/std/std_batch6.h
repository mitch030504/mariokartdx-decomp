#pragma once
// ---------------------------------------------------------------------------
// std_batch6.h - shapes of the cont-msg4 std slice (MK_AGP3_FINAL.exe v1.18.16).
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include "std_common.h"
#include "std_containers.h"
#include "msg_misc4.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0x58-byte element copied by 00720110: seven inline words, a byte, then two
// embedded char strings (at +0x20 and +0x3C).
// ---------------------------------------------------------------------------
class Record58 {
public:
    std::uint32_t _W00;            // +0x00
    std::uint32_t _W04;            // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    std::uint32_t _W10;            // +0x10
    std::uint32_t _W14;            // +0x14
    std::uint32_t _W18;            // +0x18
    unsigned char _B1C;            // +0x1C
    StringAt20 _Str20;             // +0x20
    StringAt1C _Str3C;             // +0x3C
};
// Copies [first, end) into dst; returns the advanced destination.
Record58 *copy_record58(Record58 *dst, const Record58 *end, const Record58 *first);
// ---------------------------------------------------------------------------
// 0x9C-byte vector element: an opaque copyable head and three tail fields.
// ---------------------------------------------------------------------------
class Element9C {
public:
    char _Head[0x90];              // +0x00
    std::uint32_t _W90;            // +0x90
    unsigned char _B94;            // +0x94
    char _Pad95[3];                // +0x95
    float _F98;                    // +0x98
};
void vector_append_9c(Vector3 *self, Element9C *where);
void vector_grow_9c(Vector3 *self);                              // 0x00411F50
void element_copy_410580(void *src, void *dst);                  // 0x00410580
void vector_realloc_3c_746C60(Vector3 *self, std::uint32_t capacity); // 0x00746C60
// ---------------------------------------------------------------------------
// Two list heads and one map head, destroyed by 0076ED40.
// ---------------------------------------------------------------------------
class TripleContainer {
public:
    ListHead _List00;              // +0x00
    ListHead _List0C;              // +0x0C
    char _Pad18[4];                // +0x18
    void *_MapHead;                // +0x1C
};
// List node with a refcounted owner at +0x10 and a string at +0x0C.
class ListNode4 {
public:
    ListNode4 *_Next;              // +0x00
    ListNode4 *_Prev;              // +0x04
    void *_String;                 // +0x0C
    void *_Shared;                 // +0x10
};
// Refcounted block: two words checked before it is released.
class RefBlock {
public:
    std::uint32_t _Refs;           // +0x00
    std::uint32_t _Other;          // +0x04
};
void list_tidy_nodes(ListHead *self);
void list_dtor_7722D0(ListHead *self);                           // 0x007722D0
void string_deleting_dtor(void *self);                           // 0x00772A50
// ---------------------------------------------------------------------------
// Two lists at +0x00 and +0x0C, used by 005E73C0.
// ---------------------------------------------------------------------------
// List node whose payload word sits at +0x08.
class ListNode3 {
public:
    ListNode3 *_Next;              // +0x00
    ListNode3 *_Prev;              // +0x04
    void *_Value;                  // +0x08
};
class TwoLists {
public:
    ListNode3 *_HeadA;             // +0x00
    std::uint32_t _SizeA;          // +0x04
    char _Pad08[4];                // +0x08
    ListNode3 *_HeadB;             // +0x0C
    std::uint32_t _SizeB;          // +0x10
};
bool list_move_found(TwoLists *self, const void *value);
ListNode3 *list_node_create(ListNode3 *head, ListNode3 *where,
                            const void *value);                 // 0x0084D1B0
// ---------------------------------------------------------------------------
// Two tree heads destroyed by 00434240.
// ---------------------------------------------------------------------------
class TwoTreeContainer {
public:
    void *_Unk00;                  // +0x00
    void *_HeadA;                  // +0x04
    char _Pad08[8];                // +0x08
    void *_Unk10;                  // +0x10
    void *_HeadB;                  // +0x14
};
void pair_tree_dtor(TwoTreeContainer *self);
void init_4342F0(void *self);                                    // 0x004342F0
void tree_erase_772360(void *root, void *head);                  // 0x00772360
void tree_erase_460C60(void *root, void *head);                  // 0x00460C60
// ---------------------------------------------------------------------------
// Char string value at +0x00 (SSO threshold 0x10), used by 004BA8F0.
// ---------------------------------------------------------------------------
class StringVal {
public:
    union {
        char *_Ptr;                // +0x00
        char _Buf[16];             // +0x00
    } _Bx;
    std::uint32_t _Mysize;         // +0x10
    std::uint32_t _Myres;          // +0x14
};
StringVal *string_construct_from_chars(StringVal *self, const char *text);
void string_convert_4BA7F0(const char *text, char *out, int *count); // 0x004BA7F0
void string_assign_404BA0(StringVal *self, const char *text,
                          std::uint32_t count);                  // 0x00404BA0
// ---------------------------------------------------------------------------
// Multibyte to wide conversion helper (008B5F43).
// ---------------------------------------------------------------------------
wchar_t *maklocstr(const char *text, wchar_t *out, const void *locinfo);
std::size_t byte_length_8C6E4A(const char *text);                // 0x008C6E4A
// ---------------------------------------------------------------------------
// Tree node destroyed by 0088F5C0: next link, child, string, refcounted
// block and an is-nil byte at +0x19.
// ---------------------------------------------------------------------------
class TreeNode5 {
public:
    TreeNode5 *_Next;              // +0x00
    char _Pad04[4];                // +0x04
    TreeNode5 *_Child;             // +0x08
    char _Pad0C[4];                // +0x0C
    void *_String;                 // +0x10
    void *_Shared;                 // +0x14
    char _Pad18[1];                // +0x18
    unsigned char _Isnil;          // +0x19
};
void tree_destroy_walk(void *context, TreeNode5 *node);
// ---------------------------------------------------------------------------
// Message/error strings.
// ---------------------------------------------------------------------------
extern const char g_vectorTooLongMessage[];   // 0x0099C72C
extern const char g_listTooLongMessage[];     // 0x0099C778
    }
}
