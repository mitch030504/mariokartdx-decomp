#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// In-batch functions reconstructed so far, in VA order.
void *allocate_640_or_throw_008698D0();                   // 0x008698D0
void *allocate_80_or_throw_008739E0();                     // 0x008739E0
void split_record_008987D0(void *record, std::uint32_t *out); // 0x008987D0
// In-batch functions reconstructed here, in VA order.
void bad_alloc_exception_object_init_A_00942F35();        // 0x00942F35
void bad_alloc_exception_object_init_B_00942F49();        // 0x00942F49
void bad_alloc_unwind_005E798F(void *object);              // 0x005E798F
[[noreturn]] void bad_alloc_rethrow_005E79A0(void *exception); // 0x005E79A0
void bad_alloc_unwind_005E9632(void *object);              // 0x005E9632
[[noreturn]] void bad_alloc_rethrow_005E964E(void *exception); // 0x005E964E
void bad_alloc_unwind_00868AC2(void *object);              // 0x00868AC2
[[noreturn]] void bad_alloc_rethrow_00868ADE(void *exception); // 0x00868ADE
void *allocate_n_32_or_throw_0061F960(std::int32_t n);     // 0x0061F960
void *init_global_list_006978D0();                         // 0x006978D0
void *new_global_list_node_00697FF0(void *source);         // 0x00697FF0
void *allocate_n_168_or_throw_006A05B0(std::int32_t n);    // 0x006A05B0
void *allocate_n_16_or_throw_006A06E0(std::int32_t n);     // 0x006A06E0
void make_512_byte_record_006FB840(std::uint32_t key1, std::uint32_t key2,
                                  const void *source);    // 0x006FB840
void **create_object_005E7290(void **out);                 // 0x005E7290
void *object_005E6CE0_ctor(void *block);                    // 0x005E6CE0
void *allocate_n_88_or_throw_007125A0(std::int32_t n);      // 0x007125A0
void *allocate_n_80_or_throw_007131D0(std::int32_t n);      // 0x007131D0
void list_init_00723A10(void *self);                       // 0x00723A10
void make_16_byte_record_007241B0(std::uint32_t key1, std::uint32_t key2,
                                  const void *source);    // 0x007241B0
void *allocate_n_48_or_throw_0074E040(std::int32_t n);      // 0x0074E040
void *allocate_n_8_or_throw_0079A7D0(std::int32_t n);       // 0x0079A7D0
std::int32_t *build_2level_table_008478F0(std::int32_t rows,
                                          std::int32_t *out); // 0x008478F0
void *allocate_n_56_or_throw_0084B5E0(std::int32_t n);      // 0x0084B5E0
void make_12_byte_record_0084D1B0(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src); // 0x0084D1B0
// Grow helpers (named facsimiles; 0x00856F60 is operator new of n*4).
void *allocate_n_4_or_throw_00856F60(std::int32_t n);             // 0x00856F60
void *allocate_n_212_or_throw_00866560(std::int32_t n);     // 0x00866560
void *allocate_n_24_or_throw_008665C0(std::int32_t n);      // 0x008665C0
void *allocate_n_60_or_throw_00866620(std::int32_t n);      // 0x00866620
void make_20_byte_record_00868190(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src); // 0x00868190
void tree_walk_008688E0(void **it);                         // 0x008688E0
void make_40_byte_record_00886DE0(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src); // 0x00886DE0
void *allocate_n_60_or_throw_00889550(std::int32_t n);      // 0x00889550
void make_20_byte_record_0088D330(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src); // 0x0088D330
void make_24_byte_record_0088D430(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src); // 0x0088D430
void eh_invoke_and_throw_00891C47(void *pair);               // 0x00891C47
[[noreturn]] void bad_alloc_rethrow_00891C62(void *exception); // 0x00891C62
void *list_init_00893FD0(void *self);                        // 0x00893FD0
void eh_invoke_and_throw_00894457(void *pair);               // 0x00894457
[[noreturn]] void bad_alloc_rethrow_00894472(void *exception); // 0x00894472
void bad_alloc_unwind_00894A8B(void *block);                 // 0x00894A8B
[[noreturn]] void bad_alloc_rethrow_00894AA7(void *exception); // 0x00894AA7
void *allocate_n_48_or_throw_00894AD0(std::int32_t n);       // 0x00894AD0
void eh_landing_00896F93();                                  // 0x00896F93
void *allocate_n_2_or_throw_008B67D5(std::int32_t n);        // 0x008B67D5
void *copy_540_byte_record_0074EAC0(const void *source_a,
                                    const void *source_b); // 0x0074EAC0
void sub_004047D0(msvc_string *self, const msvc_string *source,
                  std::uint32_t offset, std::uint32_t count); // 0x004047D0
void ring_grow_00898600(void *self);                        // 0x00898600
void ring_push_00898190(void *self, const void *source);    // 0x00898190
// Out-of-batch helpers used here (names from the shared mapping/registry).
void thunk_exception_dtor_008C6908(void *exceptionObject); // 0x008C6908
// ---------------------------------------------------------------------------
// Shared exception scaffolding.  The bad_alloc-family bodies throw through the
// guest's EH runtime: exception vtable 0x009446C4, throw info 0x00A32608 and
// the throw thunk 0x008C6E44.
// ---------------------------------------------------------------------------
[[noreturn]] void throw_exception_thunk(void *exceptionObject,
                                       const void *throwInfo); // 0x008C6E44
void std_list_clear_0042FAB0(void *object);                // 0x0042FAB0
void sub_005E7770(std::uint32_t value);                    // 0x005E7770
void sub_00891470(std::uint32_t value, void *node);       // 0x00891470
void sub_008944A0(std::uint32_t value, void *node);       // 0x008944A0
std::uint32_t sub_00897FB0(std::uint32_t value);            // 0x00897FB0
void sub_00404710();                                      // 0x00404710
void sub_00896D81(std::uint32_t value);                    // 0x00896D81
void sub_008C690E();                                      // 0x008C690E
// Ring-buffer header used by ring_push_00898190 (slots, capacity, begin, count).
struct ring_header {
    void *slots;           // +0x04
    std::uint32_t capacity; // +0x08
    std::uint32_t begin;   // +0x0C
    std::uint32_t count;   // +0x10
};
// One element of the ring: three words, an embedded MSVC string, a tail word.
struct ring_element {
    std::uint32_t words[3]; // +0x00..+0x08
    msvc_string str;       // +0x0C
    std::uint32_t tail;    // +0x28
};
// List header shape used by list_init_00723A10 (sentinel + size).
struct list_header {
    void *sentinel;        // +0x00
    std::uint32_t count;   // +0x04
};
// List header shape used by list_init_00893FD0 (sentinel + size at +0x08).
struct list_header_full {
    std::uint32_t unknown00; // +0x00
    void *sentinel;        // +0x04
    std::uint32_t count;   // +0x08
};
// MSVC _Tree node shape as walk_008688E0 reads it (LIKELY: the is-nil byte at
// +0x31 matches the Dinkumware layout).
struct tree_node {
    tree_node *left;       // +0x00
    tree_node *parent;     // +0x04
    tree_node *right;      // +0x08
    std::uint8_t pad0C[0x25]; // +0x0C..+0x30
    std::uint8_t isnil;    // +0x31
};
void thunk_memcpy_008C6E50(void *dst, const void *src,
                           std::size_t bytes);               // 0x008C6E50
// The compiler's exception object.  Only the vtable is written by these
// bodies; the EH runtime fills the rest of the object.
struct eh_exception_object {
    void *vptr;                // +0x00
};
// ---------------------------------------------------------------------------
// Guest globals touched by global_container_init_0068DD50.
// ---------------------------------------------------------------------------
extern std::uint8_t g_buffer_EB78A8[];   // 0x00EB78A8  0x690 bytes, zeroed at init
extern std::uint8_t g_buffer_EB7F38[];   // 0x00EB7F38  0x1A4 bytes, zeroed at init
extern std::uint8_t g_buffer_EB80E0[];   // 0x00EB80E0  0x1A4 bytes, zeroed at init
extern std::uint32_t g_state_EAEE24;     // 0x00EAEE24
// Circular list node used by the container headers: next at +0x00, prev at
// +0x04.  Deliberately no offset comments: the checker only tracks fields
// reached through an annotated @this register, and these nodes are reached
// through a second level of indirection.
struct list_node {
    list_node *next;
    list_node *prev;
};
// Container header initialised by global_container_init_0068DD50: a circular
// sentinel list plus a count and three zeroed words.
struct list_container_0068DD50 {
    list_node *head;          // +0x00
    std::uint32_t count;      // +0x04
    std::uint32_t pad08;      // +0x08
    std::uint32_t field0C;    // +0x0C
    std::uint32_t field10;    // +0x10
    std::uint32_t field14;    // +0x14
};
// Object constructed by container_pair_ctor_00895C80: two list-like headers
// (first at +0x00, second at +0x18) and two tail fields at +0x40/+0x44 and
// +0x70/+0x74, each pair followed by a byte flag and ending in a word.
struct container_pair_00895C80 {
    list_node *field00;      // +0x00  first header sentinel pointer
    std::uint32_t field04;   // +0x04
    std::uint32_t field08;   // +0x08
    std::uint32_t field0C;   // +0x0C
    std::uint32_t field10;   // +0x10
    std::uint8_t pad14[0x1C]; // +0x14..+0x2F
    std::uint8_t field30;    // +0x30
    std::uint8_t pad31[0x0F]; // +0x31..+0x3F
    std::uint32_t field40;   // +0x40
    std::uint32_t field44;   // +0x44
    std::uint8_t pad48[0x18]; // +0x48..+0x5F
    std::uint8_t field60;    // +0x60
    std::uint8_t pad61[0x0F]; // +0x61..+0x6F
    std::uint32_t field70;   // +0x70
    std::uint32_t field74;   // +0x74
    std::uint8_t pad78[0x04]; // +0x78..+0x7B
    std::uint16_t field7C;   // +0x7C
};
// Tree header node initialised by composite_tree_ctor_00867710.  MSVC _Tree
// shape (LIKELY): three links then colour/is-nil bytes at +0x30/+0x31.
struct tree_header {
    tree_header *left;       // +0x00
    tree_header *parent;     // +0x04
    tree_header *right;      // +0x08
    std::uint8_t pad0C[0x24]; // +0x0C..+0x2F
    std::uint8_t red;        // +0x30
    std::uint8_t isnil;      // +0x31
};
// Composite constructed by composite_tree_ctor_00867710: two list headers and
// a tree header with a cached size.
struct composite_tree_00867710 {
    list_node *field00;      // +0x00
    std::uint32_t field04;   // +0x04
    std::uint32_t field08;   // +0x08
    list_node *field0C;      // +0x0C
    std::uint32_t field10;   // +0x10
    std::uint32_t field14;   // +0x14
    std::uint32_t field18;   // +0x18
    tree_header *field1C;    // +0x1C
    std::uint32_t field20;   // +0x20
};
// List node as list_merge_00723E90 orders it: links first, sort key at +0x0C.
struct list_node_key {
    list_node *next;
    list_node *prev;
    std::uint32_t pad08;
    std::int32_t key;
};
// Range transfer used by list_merge_00723E90 (parent symbol name).
void std_list_transfer_range_00723F00(list_node_key *position,
                                      list_node_key *first,
                                      list_node_key *last);   // 0x00723F00
// 0x54-byte ring element copied by ring_push_54_00848F40.  The tail fields are
// the ones the lift copies one by one after the 16-dword block.
struct record_54 {
    std::uint32_t words[16];  // +0x00..+0x3C
    std::uint32_t f40;       // +0x40
    std::uint32_t f44;       // +0x44
    std::uint32_t f48;       // +0x48
    std::uint32_t f4C;       // +0x4C
    std::uint8_t  f50;       // +0x50
    std::uint8_t  f51;       // +0x51
    std::uint8_t  f52;       // +0x52  never copied by 00848F40
    std::uint8_t  f53;       // +0x53  never copied by 00848F40
};
// Ring buffer header used by ring_push_54_00848F40: array of element slots,
// capacity, head index and current size.
struct ring_54 {
    std::uint32_t pad00;     // +0x00
    record_54 **slots;       // +0x04
    std::uint32_t capacity;  // +0x08
    std::uint32_t head;      // +0x0C
    std::uint32_t count;     // +0x10
};
// Second view of the 0x54-byte record, from record_54_alloc_copy_007F1570:
// the same allocation size but a different field split (three copies of
// source +0x04, a 17-dword inline array, a word at +0x50).
struct record_54b {
    std::uint32_t f00;       // +0x00
    std::uint32_t f04;       // +0x04
    std::uint32_t f08;       // +0x08
    std::uint32_t array0C[17]; // +0x0C..+0x4F
    std::uint16_t f50;       // +0x50
};
// Stream-buffer control block used by streambuf_set_buffer_004BC560.  The
// six pointers come in three pairs (0x10/0x14, 0x20/0x24, 0x30/0x34) plus an
// end pointer at 0x3C; bit flags live at 0x40.  Roles LIKELY (get/put/back
// pointer pairs of a basic_streambuf-like object).
struct stringbuf_state {
    std::uint8_t  pad00[0x10]; // +0x00..+0x0F
    void *ptr10;            // +0x10
    void *ptr14;            // +0x14
    std::uint8_t  pad18[0x08]; // +0x18..+0x1F
    void *ptr20;            // +0x20
    void *ptr24;            // +0x24
    std::uint8_t  pad28[0x08]; // +0x28..+0x2F
    void *ptr30;            // +0x30
    void *ptr34;            // +0x34
    std::uint8_t  pad38[0x04]; // +0x38..+0x3B
    void *endPtr3C;         // +0x3C
    std::uint32_t flags40;  // +0x40
};
// ---------------------------------------------------------------------------
// Globals and records for the six-list table initialiser 0084CB80.
// ---------------------------------------------------------------------------
// Guest allocator/free/report entry points reached indirectly ([0x943374],
// [0x94365C], [0x9434CC], [0x943658]).  Signatures are facsimiles taken from
// the argument pushes, roles LIKELY.
extern void *(*g_heapAlloc)(std::uint32_t size);                 // 0x00943374
extern void (*g_heapFreePair)(void *a, void *b);                 // 0x0094365C
extern void (*g_heapReport)(void *base, void *name,
                            std::uint32_t size,
                            std::uint32_t live);                // 0x009434CC
extern void (*g_heapSetup)(void *arg, void *base, void *name,
                           std::uint32_t size);                 // 0x00943658
extern std::uint8_t g_heapBlock_A10168[];                        // 0x00A10168
extern std::uint8_t g_heapBlock_A10178[];                        // 0x00A10178
extern std::uint8_t g_heapBase_EAB8A0[];                         // 0x00EAB8A0
// Manager header touched by 0084CB80: only the tail fields are direct.
struct manager_0084CB80 {
    std::uint8_t pad00[0x3B4]; // +0x00..+0x3B3
    void *field3B4;         // +0x3B4  array of six element pointers
    std::uint32_t field3B8; // +0x3B8  element count (6)
};
// 0x10-byte element allocated for each of the six table slots.
struct element_10 {
    std::uint32_t field00; // +0x00
    list_node *field04;    // +0x04  list sentinel
    std::uint32_t field08; // +0x08
    std::uint32_t pad0C;   // +0x0C
};
// Ring header driven by deque_insert_n_00898050: slots, capacity, head, size.
struct deque_00898050 {
    std::uint32_t pad00;    // +0x00
    void **slots;           // +0x04
    std::uint32_t capacity; // +0x08
    std::uint32_t head;     // +0x0C
    std::uint32_t count;    // +0x10
};
// Object constructed by 007C6DF0: a large manager-like record (0xB98+
// bytes).  Field map is purely mechanical from the direct stores through
// ebx in the lift; names are positional, roles not established.
struct object_007C6DF0 {
    std::uint32_t m_010; // +0x010 w32x1
    std::uint32_t m_014; // +0x014 w32x1
    std::uint32_t m_018; // +0x018 w32x1
    std::uint32_t m_01C; // +0x01C w32x1
    std::uint32_t m_020; // +0x020 w32x1
    std::uint32_t m_024; // +0x024 w32x1
    std::uint32_t m_028; // +0x028 w32x1
    std::uint32_t m_02C; // +0x02C w32x1
    std::uint32_t m_030; // +0x030 w32x1
    std::uint32_t m_040; // +0x040 r32x1 w32x1
    std::uint32_t m_044; // +0x044 r32x1 w32x1
    std::uint32_t m_048; // +0x048 r32x1 w32x1
    std::uint32_t m_04C; // +0x04C r32x1 w32x1
    std::uint32_t m_050; // +0x050 r32x1 w32x1
    std::uint32_t m_054; // +0x054 r32x1 w32x1
    std::uint32_t m_060; // +0x060 w32x1
    std::uint32_t m_064; // +0x064 w32x1
    std::uint32_t m_068; // +0x068 w32x1
    std::uint32_t m_06C; // +0x06C w32x1
    std::uint32_t m_070; // +0x070 w32x1
    std::uint32_t m_074; // +0x074 w32x1
    std::uint32_t m_078; // +0x078 w32x1
    std::uint32_t m_07C; // +0x07C w32x1
    std::uint32_t m_080; // +0x080 w32x1
    std::uint32_t m_084; // +0x084 w32x1
    std::uint32_t m_088; // +0x088 w32x1
    std::uint32_t m_08C; // +0x08C w32x1
    std::uint32_t m_090; // +0x090 w32x1
    std::uint32_t m_094; // +0x094 w32x1
    std::uint32_t m_098; // +0x098 w32x1
    std::uint32_t m_0A0; // +0x0A0 w32x1
    std::uint32_t m_0A4; // +0x0A4 w32x1
    std::uint32_t m_0A8; // +0x0A8 w32x1
    std::uint32_t m_0AC; // +0x0AC w32x1
    std::uint32_t m_0C8; // +0x0C8 w32x1
    std::uint32_t m_0CC; // +0x0CC w32x1
    std::uint32_t m_0D0; // +0x0D0 w32x1
    std::uint32_t m_0D4; // +0x0D4 w32x1
    std::uint32_t m_0D8; // +0x0D8 w32x1
    std::uint32_t m_0DC; // +0x0DC w32x1
    std::uint32_t m_0E0; // +0x0E0 w32x1
    std::uint32_t m_0E4; // +0x0E4 w32x1
    std::uint32_t m_0E8; // +0x0E8 w32x1
    std::uint32_t m_0EC; // +0x0EC w32x1
    std::uint32_t m_0F0; // +0x0F0 w32x1
    std::uint32_t m_0F4; // +0x0F4 w32x1
    std::uint32_t m_0F8; // +0x0F8 w32x1
    std::uint32_t m_0FC; // +0x0FC w32x1
    std::uint32_t m_100; // +0x100 w32x1
    std::uint32_t m_108; // +0x108 w32x1
    std::uint32_t m_10C; // +0x10C w32x1
    std::uint32_t m_110; // +0x110 w32x1
    std::uint32_t m_114; // +0x114 w32x1
    std::uint32_t m_138; // +0x138 w32x1
    std::uint32_t m_178; // +0x178 w32x1
    std::uint32_t m_204; // +0x204 w32x1
    std::uint32_t m_208; // +0x208 w32x1
    std::uint32_t m_210; // +0x210 w32x1
    std::uint32_t m_214; // +0x214 w32x1
    std::uint32_t m_218; // +0x218 w32x1
    std::uint32_t m_21C; // +0x21C w32x1
    std::uint32_t m_220; // +0x220 w32x1
    std::uint32_t m_224; // +0x224 w32x1
    std::uint32_t m_228; // +0x228 w32x1
    std::uint32_t m_22C; // +0x22C w32x1
    std::uint32_t m_230; // +0x230 w32x1
    std::uint32_t m_234; // +0x234 w32x1
    std::uint32_t m_238; // +0x238 w32x1
    std::uint32_t m_23C; // +0x23C w32x1
    std::uint32_t m_240; // +0x240 w32x1
    std::uint32_t m_244; // +0x244 w32x1
    std::uint32_t m_248; // +0x248 w32x1
    std::uint32_t m_250; // +0x250 w32x1
    std::uint32_t m_254; // +0x254 w32x1
    std::uint32_t m_258; // +0x258 w32x1
    std::uint32_t m_25C; // +0x25C w32x1
    std::uint32_t m_278; // +0x278 w32x1
    std::uint32_t m_27C; // +0x27C w32x1
    std::uint32_t m_280; // +0x280 w32x1
    std::uint32_t m_284; // +0x284 w32x1
    std::uint32_t m_288; // +0x288 w32x1
    std::uint32_t m_28C; // +0x28C w32x1
    std::uint32_t m_290; // +0x290 w32x1
    std::uint32_t m_294; // +0x294 w32x1
    std::uint32_t m_298; // +0x298 w32x1
    std::uint32_t m_29C; // +0x29C w32x1
    std::uint32_t m_2A0; // +0x2A0 w32x1
    std::uint32_t m_2A4; // +0x2A4 w32x1
    std::uint32_t m_2A8; // +0x2A8 w32x1
    std::uint32_t m_2AC; // +0x2AC w32x1
    std::uint32_t m_2B0; // +0x2B0 w32x1
    std::uint32_t m_2B8; // +0x2B8 w32x1
    std::uint32_t m_2BC; // +0x2BC w32x1
    std::uint32_t m_2C0; // +0x2C0 w32x1
    std::uint32_t m_2C4; // +0x2C4 w32x1
    std::uint32_t m_31C; // +0x31C w8x1
    std::uint32_t m_4C0; // +0x4C0 w32x1
    std::uint32_t m_4C4; // +0x4C4 w32x1
    std::uint32_t m_4C8; // +0x4C8 w32x1
    std::uint32_t m_4CC; // +0x4CC w32x1
    std::uint32_t m_4D0; // +0x4D0 w32x1
    std::uint32_t m_4D4; // +0x4D4 w32x1
    std::uint32_t m_4D8; // +0x4D8 w32x1
    std::uint32_t m_4DC; // +0x4DC w32x1
    std::uint32_t m_4E0; // +0x4E0 w32x1
    std::uint32_t m_4E4; // +0x4E4 w32x1
    std::uint32_t m_4E8; // +0x4E8 w32x1
    std::uint32_t m_4EC; // +0x4EC w32x1
    std::uint32_t m_4F0; // +0x4F0 w32x1
    std::uint32_t m_4F4; // +0x4F4 w32x1
    std::uint32_t m_4F8; // +0x4F8 w32x1
    std::uint32_t m_4FC; // +0x4FC w32x1
    std::uint32_t m_500; // +0x500 w32x1
    std::uint32_t m_504; // +0x504 w32x1
    std::uint32_t m_508; // +0x508 w32x1
    std::uint32_t m_50C; // +0x50C w32x1
    std::uint32_t m_510; // +0x510 w32x1
    std::uint32_t m_514; // +0x514 w32x1
    std::uint32_t m_518; // +0x518 w32x1
    std::uint32_t m_51C; // +0x51C w32x1
    std::uint32_t m_520; // +0x520 w32x1
    std::uint32_t m_524; // +0x524 w32x1
    std::uint32_t m_528; // +0x528 w32x1
    std::uint32_t m_52C; // +0x52C w32x1
    std::uint32_t m_530; // +0x530 w32x1
    std::uint32_t m_534; // +0x534 w32x1
    std::uint32_t m_538; // +0x538 w32x1
    std::uint32_t m_53C; // +0x53C w32x1
    std::uint32_t m_540; // +0x540 w32x1
    std::uint32_t m_544; // +0x544 w32x1
    std::uint32_t m_548; // +0x548 w32x1
    std::uint32_t m_54C; // +0x54C w32x1
    std::uint32_t m_550; // +0x550 w32x1
    std::uint32_t m_554; // +0x554 w32x1
    std::uint32_t m_558; // +0x558 w32x1
    std::uint32_t m_55C; // +0x55C w32x1
    std::uint32_t m_560; // +0x560 w32x1
    std::uint32_t m_564; // +0x564 w32x1
    std::uint32_t m_568; // +0x568 w32x1
    std::uint32_t m_56C; // +0x56C w32x1
    std::uint32_t m_570; // +0x570 w32x1
    std::uint32_t m_574; // +0x574 w32x1
    std::uint32_t m_578; // +0x578 w32x1
    std::uint32_t m_57C; // +0x57C w32x1
    std::uint32_t m_580; // +0x580 w32x1
    std::uint32_t m_584; // +0x584 w32x1
    std::uint32_t m_588; // +0x588 w32x1
    std::uint32_t m_58C; // +0x58C w32x1
    std::uint32_t m_590; // +0x590 w32x1
    std::uint32_t m_594; // +0x594 w32x1
    std::uint32_t m_598; // +0x598 w32x1
    std::uint32_t m_59C; // +0x59C w32x1
    std::uint32_t m_5A0; // +0x5A0 w32x1
    std::uint32_t m_5A4; // +0x5A4 w32x1
    std::uint32_t m_5A8; // +0x5A8 w32x1
    std::uint32_t m_5AC; // +0x5AC w32x1
    std::uint32_t m_5B0; // +0x5B0 w32x1
    std::uint32_t m_5B4; // +0x5B4 w32x1
    std::uint32_t m_5B8; // +0x5B8 w32x1
    std::uint32_t m_5BC; // +0x5BC w32x1
    std::uint32_t m_5C0; // +0x5C0 w32x1
    std::uint32_t m_5C4; // +0x5C4 r32x1 w32x1
    std::uint32_t m_5C8; // +0x5C8 w32x1
    std::uint32_t m_5D0; // +0x5D0 w32x1
    std::uint32_t m_5D4; // +0x5D4 w32x1
    std::uint32_t m_5D8; // +0x5D8 w32x1
    std::uint32_t m_5DC; // +0x5DC w32x1
    std::uint32_t m_5E0; // +0x5E0 w32x1
    std::uint32_t m_5E4; // +0x5E4 w32x1
    std::uint32_t m_5E8; // +0x5E8 w32x1
    std::uint32_t m_5EC; // +0x5EC w32x1
    std::uint32_t m_5F0; // +0x5F0 w32x1
    std::uint32_t m_5F4; // +0x5F4 w32x1
    std::uint32_t m_5F8; // +0x5F8 w32x1
    std::uint32_t m_5FC; // +0x5FC w32x1
    std::uint32_t m_600; // +0x600 w32x1
    std::uint32_t m_854; // +0x854 w32x1
    std::uint32_t m_858; // +0x858 w32x1
    std::uint32_t m_85C; // +0x85C w32x1
    std::uint32_t m_860; // +0x860 w32x1
    std::uint32_t m_864; // +0x864 w32x1
    std::uint32_t m_868; // +0x868 w32x1
    std::uint32_t m_86C; // +0x86C w32x1
    std::uint32_t m_870; // +0x870 w32x1
    std::uint32_t m_874; // +0x874 w32x1
    std::uint32_t m_8A0; // +0x8A0 w32x2
    std::uint32_t m_8A4; // +0x8A4 w32x1
    std::uint32_t m_8A8; // +0x8A8 w32x1
    std::uint32_t m_8AC; // +0x8AC w32x1
    std::uint32_t m_8B0; // +0x8B0 w32x1
    std::uint32_t m_8B4; // +0x8B4 w32x1
    std::uint32_t m_8B8; // +0x8B8 w32x1
    std::uint32_t m_8BC; // +0x8BC w32x1
    std::uint32_t m_8C0; // +0x8C0 w32x1
    std::uint32_t m_8C4; // +0x8C4 w32x1
    std::uint32_t m_8C8; // +0x8C8 w8x1
    std::uint32_t m_AFC; // +0xAFC w16x1
    std::uint32_t m_B00; // +0xB00 w32x1
    std::uint32_t m_B04; // +0xB04 w32x1
    std::uint32_t m_B08; // +0xB08 w32x1
    std::uint32_t m_B20; // +0xB20 w32x1
    std::uint32_t m_B30; // +0xB30 w32x1
    std::uint32_t m_B34; // +0xB34 w32x1
    std::uint32_t m_B3C; // +0xB3C w32x2
    std::uint32_t m_B50; // +0xB50 w32x1
    std::uint32_t m_B54; // +0xB54 w32x1
    std::uint32_t m_B58; // +0xB58 w32x1
    std::uint32_t m_B5C; // +0xB5C w32x1
    std::uint32_t m_B60; // +0xB60 w32x1
    std::uint32_t m_B64; // +0xB64 w32x1
    std::uint32_t m_B68; // +0xB68 w8x1
    std::uint32_t m_B6C; // +0xB6C w32x1
    std::uint32_t m_B70; // +0xB70 w32x1
    std::uint32_t m_B74; // +0xB74 w32x1
    std::uint32_t m_B78; // +0xB78 w32x1
    std::uint32_t m_B7C; // +0xB7C w32x1
    std::uint32_t m_B80; // +0xB80 w32x1
    std::uint32_t m_B84; // +0xB84 w32x1
    std::uint32_t m_B88; // +0xB88 w32x2
    std::uint32_t m_B8C; // +0xB8C w32x2
    std::uint32_t m_B90; // +0xB90 w32x2
    std::uint32_t m_B94; // +0xB94 w32x2
};
// Task/entity object constructed by ctor_task_object_008467B0.  Only the
// offsets reached directly through ecx are mapped; the rest of the object is
// reached through vtable slots and nested pointers.
struct task_object_008467B0 {
    std::uint8_t pad00[0x04]; // +0x00..+0x03
    std::uint32_t f04;       // +0x04
    std::uint32_t f08;       // +0x08
    std::uint32_t f0C;       // +0x0C
    std::uint32_t f10;       // +0x10
    std::uint8_t pad14[0x138]; // +0x14..+0x14B
    std::uint32_t f14C;      // +0x14C
    std::uint32_t f150;      // +0x150
    std::uint32_t f154;      // +0x154
};
// Singleton read at the top of ctor_task_object_008467B0.
extern void *g_taskRegistry_EC29C0;          // 0x00EC29C0
void clTaskBase__member_00832470(bool flag, std::uint32_t a,
                                 std::uint32_t b);             // 0x00832470
[[noreturn]] void length_error__vtable_init_008B2BC6(void *info); // 0x008B2BC6
// Move through the guest's indirect block-move pointer [0x009434BC].
void memmove_009434BC(void *dst, const void *src, std::size_t bytes);
// ---------------------------------------------------------------------------
// Functions reconstructed in this file, VA order.
// ---------------------------------------------------------------------------
void global_container_init_0068DD50(list_container_0068DD50 *self); // 0x0068DD50
void list_merge_00723E90(list_container_0068DD50 *self,
                                   list_container_0068DD50 *other);   // 0x00723E90
record_54b *record_54b_alloc_copy_007F1570(record_54b *out,
                                          const record_54b *src);    // 0x007F1570
void ring_grow_00849060(ring_54 *self);                            // 0x00849060
void ring_push_54_00848F40(ring_54 *self, const record_54 *value); // 0x00848F40
void streambuf_set_buffer_004BC560(stringbuf_state *self,
                                   const void *source,
                                   std::size_t count);             // 0x004BC560
container_pair_00895C80 *container_pair_ctor_00895C80(
    container_pair_00895C80 *self);                                // 0x00895C80
composite_tree_00867710 *composite_tree_ctor_00867710(
    composite_tree_00867710 *self);                                // 0x00867710
bool manager_init_six_lists_0084CB80(manager_0084CB80 *self);      // 0x0084CB80
void deque_insert_n_00898050(deque_00898050 *self,
                             std::uint32_t count);                 // 0x00898050
void ctor_object_007C6DF0(object_007C6DF0 *self);                  // 0x007C6DF0
void ctor_task_object_008467B0(task_object_008467B0 *self);        // 0x008467B0
// Out-of-batch helpers called by this file (names from the shared registries).
void clCollisionManager__helper_0084CCF0(void *self);            // 0x0084CCF0
void msg_deque_t_too_long_00898600(void *self);                   // 0x00898600
void stl_deque_copy_construct_element_00898A60(void *slot,
                                               std::uint32_t count); // 0x00898A60
void msg_eggslt_param_007F3F30();                                // 0x007F3F30
void clMenuAnimationBase__vtable_init_007910F0(void *self);       // 0x007910F0
void FileResource__vtable_init_007917B0(void *self);              // 0x007917B0
void clMenuAnimationBase__vtable_init_00792740(void *self);       // 0x00792740
void record_registry_insert_007F1390(void *registry, void *entry);       // 0x007F1390
void __ArrayConstruct(void *dst, std::size_t elementSize,
                      std::size_t count, void *ctor,
                      void *dtor);                               // 0x008C6920
void *operator_new(std::size_t size);                           // 0x00830CA0
// Guest globals reached by 006FB220 / 008B3C4F.
extern void *(*g_arenaAlloc)(int, void *);      // 0x009431C0
extern void (*g_arenaFree)(void *);             // 0x00943180
extern void (*g_exceptionInit)(void *);         // 0x009434B8
extern std::uint32_t g_badAllocInit;            // 0x00AAA77C
extern eh_exception_object g_badAllocObj;      // 0x00AAA770
extern void *g_exceptionVtable;                  // 0x009446C4
extern void *g_throwInfo;                        // 0x00A32608
// Out-of-batch helpers.
void seh_prolog_var();                          // 0x008C6E5C
void security_failure_stub();                   // 0x008C6EFB
void facet_table_set_008B2F71(void *lock, int kind);  // 0x008B2F71
void facet_table_lookup_008B2F99(void *lock);            // 0x008B2F99
void *thunk_realloc_crt_008C6FA2(void *p, std::size_t n); // 0x008C6FA2
void exception_ctor_thunk_008C6F9C(void *obj, void *arg, int n);    // 0x008C6F9C
void atexit_008C6AED(void (*fn)());             // 0x008C6AED
void exception_ctor_008C68B0(void *dst, const void *src); // 0x008C68B0
void facet_addref_00429BC0(void *facet);        // 0x00429BC0
void *facet_release_0042A080(void *facet);      // 0x0042A080
void locale_tmp_ctor(void *out, void *facet);   // 0x00429990
void locale_tmp_dtor(void *tmp);                // 0x00429A60
void locale_getfacet_008B3FA0(void *loc, int id, void *out, int n); // 0x008B3FA0
void *thunk_malloc_crt_008C6F72(std::size_t n); // 0x008C6F72
extern void *g_localeSingleton_AAA5A4;         // 0x00AAA5A4
extern std::uint32_t g_badAllocInit2;           // 0x00AAA784
extern eh_exception_object g_badAllocObj2;     // 0x00AAA788
void exception_dtor_00942F49(void *obj);             // 0x00942F49 (atexit target)
// ---------------------------------------------------------------------------
// 006FB220: initialises a circular 0x200-byte arena header and hands it to the
// owner's allocator, then swaps the result into owner fields.
// ---------------------------------------------------------------------------
struct arena_header {
    void *head;               // +0x00  circular sentinel (bare [esi] in lift)
    std::uint32_t f04;        // +0x04
};
// ---------------------------------------------------------------------------
// 008B3C4F: facet-vector insert.  The vector is at +0x08 (array) / +0x0C
// (count); it grows to max(index + 1, 0x28), zero-fills, then stores the facet
// and releases any previous one.
// ---------------------------------------------------------------------------
struct facet_vector {
    std::uint8_t pad00[0x08];  // +0x00..+0x07
    void **array;             // +0x08
    std::uint32_t count;      // +0x0C
};
// ---------------------------------------------------------------------------
// Functions reconstructed in this file, VA order.
// ---------------------------------------------------------------------------
arena_header *arena_init_006FB220(arena_header *self, void *owner); // 0x006FB220
void facet_vector_insert_008B3C4F(facet_vector *self, void *facet,
                                  std::uint32_t index);    // 0x008B3C4F
void facet_vector_copy_008B420E(facet_vector *self,
                                facet_vector *src);        // 0x008B420E
// Additional out-of-batch helpers referenced by this continuation's entries.
void subobject_dtor_0042FAB0(void *self);                  // 0x0042FAB0
void worker_init_005E7290(void *self);                      // 0x005E7290
void clVfxState_reset_transform(void *self);                // 0x004C0870
void stl_runtime_00429D30(void *self);                      // 0x00429D30
void stl_runtime_00461020(void *self);                      // 0x00461020
void stl_runtime_00461480(void *self, void *src);           // 0x00461480
void uses_crt_00469800(void *self, void *src);              // 0x00469800
void length_error_vtable_init_008B2BC6(void *obj);         // 0x008B2BC6
void msg_deque_t_too_long_004B6080();                       // 0x004B6080
void msg_data_txtmessage_004B84E0();                        // 0x004B84E0
void sub_46BAD0(void *locale);                              // 0x0046BAD0
void vfx_particle_buffer_free(void *p);                     // 0x005E4A60
void worker_stream_read_block(void *self);                  // 0x005E2420
void calls_only_worker_stream_read_block_005E1FD0(void *self); // 0x005E1FD0
void single_call_005E37C0_005E3860(void *self);             // 0x005E3860
void vfx_state_init_005E4150(void *self);                   // 0x005E4150
void calls_only_clVfx__dtor_005E49C0(void *self);           // 0x005E49C0
void get_field_0x10_005E6E60(void *self);                   // 0x005E6E60
void vfx_asset_map_helper_005E7690(void *self);             // 0x005E7690
void object_delete_005E7D70(void *p);                       // 0x005E7D70
void menu_selector_for_mode_00722A90(void *self);           // 0x00722A90
void std_list_transfer_range_00723F00(void *l, void *first, void *last); // 0x00723F00
void shared_ptr_and_string_dtor_00772970(void *self);       // 0x00772970
void clSequenceCharacterSelect__destroy(void *self);        // 0x007BF870
void asset_bin_007C3D90(void *self);                        // 0x007C3D90
void clPlayData_Bookkeep__record(void *self, void *v);      // 0x00893320
void playdata_json_build(void *self);                       // 0x008938B0
void json_error_record_free(void *p);                       // 0x00897F00
void get_field_0x28_00897FB0(void *self);                   // 0x00897FB0
void stl_range_copy_008982D0(void *dst, void *src, void *end); // 0x008982D0
void std_locale_helper_008982F0(void *self);                // 0x008982F0
void std_locale_helper_00898750(void *self);                // 0x00898750
void std_getfmt_008C3B2D(void *self);                       // 0x008C3B2D
void std_getint_008C3C2D(void *self);                       // 0x008C3C2D
void std_putmfld_008C5863(void *self);                      // 0x008C5863
void tail_helper_num_get_008b5cf6_008C6416(void *s);        // 0x008C6416
void __ArrayConstruct(void *p, void *v);                    // 0x008C6920
void __ArrayUnwind(void *p);                                // 0x008C69E3
void thunk_sprintf_s_008C6A46(void *buf, int n, const char *fmt); // 0x008C6A46
void memset_008C6F7E(void *dst, int v, std::size_t n);      // 0x008C6F7E
void helper_money_get_00429210(void *self, int n);          // 0x00429210
void money_get_helper_0040FEA0(void *self, int built, std::uint32_t n); // 0x0040FEA0
void stl_string_runtime_00428320(void *self, std::uint32_t n, std::uint16_t ch); // 0x00428320
void msg_invalid_string_position_0040FB20(void *self, std::uint32_t pos, std::uint32_t n); // 0x0040FB20
void msg_invalid_string_position_004047D0(void *self, std::uint32_t pos, std::uint32_t n); // 0x004047D0
void alias_of_std_sputc_008B696F_008B6B06(void *out, std::uint16_t ch); // 0x008B6B06
// Functions of this continuation's bad_alloc set.
void object_ctor_005E44D0(void *self);                    // 0x005E44D0
void object_dtor_005E4620(void *self);                     // 0x005E4620
void object_dtor_005E4C80(void *self);                     // 0x005E4C80
void object_ctor_005E6B70(void *self);                     // 0x005E6B70
void object_ctor_00722BB0(void *self);                     // 0x00722BB0
void object_ctor_00722EB0(void *self);                     // 0x00722EB0
void object_ctor_00723A90(void *self);                     // 0x00723A90
void object_ctor_007C3BA0(void *self);                     // 0x007C3BA0
void float_table_init_00832E80(void *dst);                 // 0x00832E80
void object_ctor_00847FC0(void *self);                     // 0x00847FC0
void object_ctor_008554C0(void *self);                     // 0x008554C0
void object_copy_00868200(void *dst, const void *src, std::uint32_t n); // 0x00868200
void object_assign_00868630(void *dst, const void *src, std::uint32_t n); // 0x00868630
void object_ctor_00897100(void *self);                     // 0x00897100
void object_ctor_00898050(void *self);                     // 0x00898050
void deque_too_long_00898600(void *self);                  // 0x00898600
    }
}
