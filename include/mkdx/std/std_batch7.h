#pragma once
// ---------------------------------------------------------------------------
// std_batch7.h - shapes of the cont-msg5 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifted bodies actually reach are declared; // +0xNN is the
// guest byte offset.
// ---------------------------------------------------------------------------
#include "std_common.h"
#include "std_containers.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// vector<0x20-byte element> reserve helpers (00869800).
// ---------------------------------------------------------------------------
// Allocates the 0x640-byte block (50 elements of 0x20 bytes) or throws.
void *allocate_640_or_throw_008698D0();                       // 0x008698D0
void *copy_elements32_guarded(void *dst, const void *first,
                              const void *last);              // 0x00869970
void vector_32_reserve_50(Vector3 *self);                      // 0x00869800
// Length-error message used by the vector growth guards.
extern const char g_vectorTooLongMessage[];                   // 0x0099C72C
// ---------------------------------------------------------------------------
// Map node reached by 00868070: three links, a 0x1C-byte char key at +0x0C
// and the value at +0x28.
// ---------------------------------------------------------------------------
class StringAt0C {
public:
    union {
        char *_Ptr;                // +0x0C
        char _Buf[16];             // +0x0C
    } _Bx;
    std::uint32_t _Len;            // +0x1C
    std::uint32_t _Res;            // +0x20
};
class MapNode28 {
public:
    void *_Next;                   // +0x00
    void *_Parent;                 // +0x04
    void *_Left;                   // +0x08
    StringAt0C _Key;               // +0x0C
    void *_Value;                  // +0x28
    void *_Control;                // +0x2C
    std::uint16_t _W30;           // +0x30
    std::uint16_t _W34;           // +0x34
};
// Helpers of 00868070.  Register conventions are the lift's, not thiscall.
MapNode28 *lower_bound_8683D0(MapTree *self, const void *key); // 0x008683D0
bool less_461020(const void *nodeKey, const void *searchKey);   // 0x00461020
MapNode28 *map_node_create(MapTree *self, const void *source);   // 0x00868A10
void map_grow_8684C0(void *out, void *node, void *hint);        // 0x008684C0
void wstring_destroy_772970(void *str);                         // 0x00772970
void bad_alloc_rethrow_00868ADE(void *exception);               // 0x00868ADE
void __security_check_cookie();                                // 0x008C68A1
void *map_lookup_or_insert(MapTree *self, const char *key);     // 0x00868070
// ---------------------------------------------------------------------------
// vector<0x30-byte element> reallocation (0074DF00): element stride 0x30,
// max_size 0x5555555.
// ---------------------------------------------------------------------------
void *allocate_n_48_or_throw_0074E040();                       // 0x0074E040 (count in ecx)
void copy_elements_30_74F210(void *dst, const void *first,
                             const void *last);               // 0x0074F210
void vector_30_realloc_74DF00(Vector3 *self, std::uint32_t requested); // 0x0074DF00
// ---------------------------------------------------------------------------
// vector<0x3C-byte element> push_back (00746A40) and the element it copies
// (two char strings then a word, from 00746F10).
// ---------------------------------------------------------------------------
class Element3C {
public:
    union {
        char *_Ptr;                // +0x00
        char _Buf[16];             // +0x00
    } _S0;
    std::uint32_t _L0;             // +0x10
    std::uint32_t _R0;             // +0x14
    union {
        char *_Ptr;                // +0x1C
        char _Buf[16];             // +0x1C
    } _S1;
    std::uint32_t _L1;             // +0x2C
    std::uint32_t _R1;             // +0x30
    void *_Tail;                   // +0x38
};
void vector_3c_reserve(Vector3 *self, std::uint32_t requested); // 0x00746BE0
Element3C *element_copy_746F10(Element3C *dst, const Element3C *src); // 0x00746F10
void vector_3c_push_back(Vector3 *self, Element3C *value);      // 0x00746A40
// ---------------------------------------------------------------------------
// 007726E0: map node with a char string at +0x0C (size +0x1C, capacity +0x20),
// a refcounted block at +0x2C, a nil flag at +0x31 and links at +0x00/+0x08.
// ---------------------------------------------------------------------------
class MapNodeString {
public:
    MapNodeString *_Next;          // +0x00
    MapNodeString *_Child;         // +0x08
    union {
        char *_Ptr;                // +0x0C
        char _Buf[16];             // +0x0C
    } _Bx;
    std::uint32_t _Mysize;         // +0x1C
    std::uint32_t _Myres;          // +0x20
    void *_Ref;                    // +0x2C
    unsigned char _Isnil;          // +0x31
};
void tree_node_destroy(MapNodeString *node);                   // 0x007726E0
// ---------------------------------------------------------------------------
// 00485C10: ring buffer of string pointers: buffer at +0x04, capacity +0x08,
// head offset +0x0C, element count +0x10.  Each stored string has its char
// buffer at +0x0C, size at +0x1C and capacity at +0x20 (SSO threshold 0x10).
// ---------------------------------------------------------------------------
class ElemString {
public:
    union {
        char *_Ptr;                // +0x0C
        char _Buf[16];             // +0x0C
    } _Bx;
    std::uint32_t _Mysize;         // +0x1C
    std::uint32_t _Myres;          // +0x20
};
class StringVector {
public:
    void **_Buffer04;              // +0x04
    std::uint32_t _Capacity08;    // +0x08
    std::uint32_t _Head0C;        // +0x0C
    std::uint32_t _Count10;       // +0x10
};
void string_vector_clear(StringVector *self);                  // 0x00485C10
// ---------------------------------------------------------------------------
// 0084BBF0: map node creation for the 0x38-byte node allocator.
// ---------------------------------------------------------------------------
void *allocate_n_56_or_throw_0084B5E0(std::uint32_t count);    // 0x0084B5E0
// ---------------------------------------------------------------------------
// 0047B850: vector<0x3C-byte element>::insert at a position (the vector
// arrives in edi, the value in ecx).
// ---------------------------------------------------------------------------
void vector_reserve_47BF30(Vector3 *self, std::uint32_t requested); // 0x0047BF30
void record20_construct(void *dst, const void *src);           // 0x0047C8D0
void vector_3c_insert_47B850(Vector3 *self, Element3C *value); // 0x0047B850
// ---------------------------------------------------------------------------
// 00746C60: vector<0x3C-byte element>::_Reallocate.
// ---------------------------------------------------------------------------
void *allocate_n_60_or_throw_00866620();                       // 0x00866620 (count in ecx)
void move_range_8A8EA0(void *first, void *last, void *dest,
                       std::uint32_t capacity);               // 0x008A8EA0 (LIKELY _Umove)
void destroy_range_746EA0(void *first, void *last,
                          std::uint32_t capacity);             // 0x00746EA0 (LIKELY _Destroy)
void vector_3c_realloc_746C60(Vector3 *self, std::uint32_t requested); // 0x00746C60
MapNode28 *map_node_create_84BBF0(MapTree *self, const void *source); // 0x0084BBF0
// ---------------------------------------------------------------------------
// 004295F0: streambuf with a vtable at +0x00, a get-pointer slot at +0x20 and
// a remaining-count slot at +0x30.  Vtable slots +0x18/+0x1C are uflow.
// ---------------------------------------------------------------------------
class VtblSB {
public:
    void *slots[6];
    int (*slot18)(void *self);     // +0x18
    int (*slot1C)(void *self);     // +0x1C
};
class StreambufSB {
public:
    VtblSB *_Vptr00;              // +0x00
    char **_PgptrSlot;            // +0x20
    std::int32_t *_PcountSlot;    // +0x30
};
int sbumpc_4295F0(StreambufSB *self);                          // 0x004295F0
    }
}
