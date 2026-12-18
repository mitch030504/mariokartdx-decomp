#pragma once
// ---------------------------------------------------------------------------
// stl_containers.h - facsimile of the MSVC (Dinkumware) red-black tree,
// vector and list instantiations reconstructed from the stl group of the
// B04-std batch (target MK_AGP3_FINAL.exe v1.18.16).
//
// Evidence: the lifted bodies under lift/ (this directory's parent batch).
// Offsets are guest byte offsets.  The node layout {left, parent, right,
// ...payload..., colour byte, sentinel byte} is read directly off the tree
// walks; the payload/colour/sentinel offsets differ per instantiation, so
// each one gets its own struct named after the sentinel offset.
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// Owner destructor: destroys the deque-of-strings at +0x2C, then the tree at
// +0x18 (the tree destructor inlined).
struct RbTreeOwnerD1;
// std::_Tree node, sentinel byte at +0x219 (large map payload).
struct RbNode219 {
    RbNode219 *left;              // +0x00
    RbNode219 *parent;            // +0x04
    RbNode219 *right;             // +0x08
    std::uint8_t color;           // +0x218
    std::uint8_t isNil;           // +0x219
};
// std::_Tree node, sentinel byte at +0xD1; the payload is an MSVC
// basic_string (buffer, size, capacity at +0x10/+0x20/+0x24).
struct RbNodeD1 {
    RbNodeD1 *left;               // +0x00
    RbNodeD1 *parent;             // +0x04
    RbNodeD1 *right;              // +0x08
    char *stringBuffer;           // +0x10
    std::uint32_t stringSize;     // +0x20
    std::uint32_t stringCapacity; // +0x24
    std::uint8_t color;           // +0xD0
    std::uint8_t isNil;           // +0xD1
};
struct RbNode39 {
    RbNode39 *left;               // +0x00
    RbNode39 *parent;             // +0x04
    RbNode39 *right;              // +0x08
    std::uint8_t isNil;           // +0x39
};
struct RbNode29 {
    RbNode29 *left;               // +0x00
    RbNode29 *parent;             // +0x04
    RbNode29 *right;              // +0x08
    std::uint8_t isNil;           // +0x29
};
struct RbNode19 {
    RbNode19 *left;               // +0x00
    RbNode19 *parent;             // +0x04
    RbNode19 *right;              // +0x08
    std::uint8_t isNil;           // +0x19
};
struct RbNode15 {
    RbNode15 *left;               // +0x00
    RbNode15 *parent;             // +0x04
    RbNode15 *right;              // +0x08
    std::uint8_t isNil;           // +0x15
};
struct RbNode2D {
    RbNode2D *left;               // +0x00
    RbNode2D *parent;             // +0x04
    RbNode2D *right;              // +0x08
    std::uint8_t isNil;           // +0x2D
};
// std::_Tree header: the sentinel node pointer and the element count live
// right behind the (unmodelled) compare/allocator word.
template <typename Node>
struct Tree {
    void *keyCompare;             // +0x00
    Node *header;                 // +0x04
    std::size_t size;             // +0x08
};
// Object holding two trees back to back (a pair of maps in one class).
template <typename Node>
struct DualTree {
    Node *headerA;                // +0x04
    std::size_t sizeA;            // +0x08
    Node *headerB;                // +0x14
    std::size_t sizeB;            // +0x18
};
// A deque/array of 0x20-byte MSVC strings: slot array, capacity, ring start
// and element count (offsets proven by the clear loop).
struct DequeString {
    void *compare;                // +0x00
    void **slots;                 // +0x04
    std::uint32_t capacity;       // +0x08
    std::uint32_t start;          // +0x0C
    std::uint32_t size;           // +0x10
};
// MSVC basic_string with a 0x20-byte body: buffer, size, capacity.
struct String20 {
    char *buffer;                 // +0x00
    std::uint32_t stringSize;     // +0x10
    std::uint32_t stringCapacity; // +0x14
};
struct RbNode31 {
    RbNode31 *left;               // +0x00
    RbNode31 *parent;             // +0x04
    RbNode31 *right;              // +0x08
    std::uint8_t isNil;           // +0x31
};
struct RbNode51 {
    RbNode51 *left;               // +0x00
    RbNode51 *parent;             // +0x04
    RbNode51 *right;              // +0x08
    std::uint8_t isNil;           // +0x51
};
struct RbNode35 {
    RbNode35 *left;               // +0x00
    RbNode35 *parent;             // +0x04
    RbNode35 *right;              // +0x08
    std::uint8_t isNil;           // +0x35
};
// Hash table used by the std::hash containers: a list head and a bucket
// count; the iterator result struct is {node, field4, bucket}.
struct HashLink {
    HashLink *next;               // +0x00
};
struct HashTable {
    HashLink *list;               // +0x00
    std::uint32_t bucketCount;    // +0x08
};
struct HashIter {
    void *node;                   // +0x00
    void *field4;                 // +0x04
    std::uint32_t bucket;         // +0x08
};
// A 0xD4-byte element of the vector-like container handled by
// construct_elements; its internals are not established.
struct Element20 {
    unsigned char storage[0xD4];
};
// Locale-style lock pair (handoff: refcount inc/dec, LIKELY).
void lockit(int *lock, int level);      // 0x008B2F71
void unlockit(int *lock);               // 0x008B2F99
// Element construct/assign pair (roles LIKELY from the call site).
void element_construct(Element20 *element);                     // 0x0085A6B0
void element_assign(Element20 *dest, const Element20 *source);   // 0x0085B1B0
// Message string pushed by the out-of-range thrower of the tree code.
extern const char g_msgInvalidIterator[];   // 0x0099C78C
// A vector of Element20: begin, end, end-of-storage (offsets proven by the
// resize/reallocate arithmetic).
struct Vector20 {
    Element20 *begin;             // +0x00
    Element20 *end;               // +0x04
    Element20 *endOfStorage;      // +0x08
};
// Message pushed before the length_error thrower of the vector code.
extern const char g_vectorTooLong[];   // 0x0099C72C
// vector<Element20> growth helpers (one instantiation).
void vector_resize_20(Vector20 *vector, unsigned newSize);        // 0x00865B30
void vector_reserve_20(Vector20 *vector, unsigned count);         // 0x00865E20
void vector_reallocate_20(Vector20 *vector, unsigned newCapacity); // 0x00866050
void vector_destroy_range(Vector20 *vector, Element20 *first, Element20 *last); // 0x00866840
Element20 *vector_allocate(unsigned count);                       // 0x00866560
// ABI as lifted: source begin in ecx, source end in edx, dest in eax,
// capacity on the stack.
void vector_copy_construct(Element20 *first, Element20 *last,
                           Element20 *dest, unsigned capacity);   // 0x00866B00
void construct_elements(unsigned count, Element20 *dest);         // 0x00866680
// A byte-addressed vector: begin, end, end-of-storage.
struct VectorBytes {
    void *begin;                  // +0x00
    void *end;                    // +0x04
    void *endOfStorage;           // +0x08
};
// More tree instantiations (same algorithms, different sentinel offsets).
RbNode31 *tree_max_31(RbNode31 *node);                 // 0x00772840
RbNode51 *tree_max_51(RbNode51 *node);                 // 0x007F1270
RbNode35 *tree_max_35(RbNode35 *node);                 // 0x0084AAC0
void tree_increment_31(RbNode31 **slot);               // 0x00772860
void tree_increment_51(RbNode51 **slot);               // 0x007F0EB0
void tree_decrement_35(RbNode35 **slot);               // 0x0084BB90
void tree_destroy_219(Tree<RbNode219> *tree, RbNode219 *root);  // 0x0074CFD0
void tree_destroy_19_b(Tree<RbNode19> *tree, RbNode19 *root);   // 0x0088C5A0
// Owner destructors (tree at [arg], header freed after a range erase).
void tree_owner_dtor_2D(void *owner);                  // 0x004801F0
void tree_owner_dtor_b(void *owner);                   // 0x008888A0
void tree_owner_dtor_c(void *owner);                   // 0x0088EC50
// Range-erase instantiations.
RbNode2D **tree_erase_range_2D_b(Tree<RbNode2D> *tree, RbNode2D **result,
                                RbNode2D *first, RbNode2D *last);  // 0x00460C60
RbNode31 **tree_erase_range_31(Tree<RbNode31> *tree, RbNode31 **result,
                               RbNode31 *first, RbNode31 *last);   // 0x00772360
RbNode219 **tree_erase_range_219(Tree<RbNode219> *tree, RbNode219 **result,
                                RbNode219 *first, RbNode219 *last); // 0x0074CF50
void tree_destroy_2D_b(Tree<RbNode2D> *tree, RbNode2D *root);   // 0x00460B50
void tree_erase_node_2D_b(Tree<RbNode2D> *tree, RbNode2D **out, RbNode2D *node); // 0x00460D20
void tree_destroy_31(Tree<RbNode31> *tree, RbNode31 *root);     // 0x00772420
void tree_erase_node_31(Tree<RbNode31> *tree, RbNode31 **out, RbNode31 *node);  // 0x007726E0
// vector<0x30-byte element> reserve + its reallocate.
void vector_reserve_30(VectorBytes *vector, unsigned count);       // 0x0074DCA0
void vector_reallocate_30(VectorBytes *vector, unsigned newCapacity); // 0x0074DF00
// Per-node erase for the 219 tree (the big rebalance).
void tree_erase_node_219(Tree<RbNode219> *tree, RbNode219 **out, RbNode219 *node); // 0x0074D7D0
void tree_erase_range_31_b(Tree<RbNode31> *tree, RbNode31 **result,
                           RbNode31 *first, RbNode31 *last);     // 0x008890B0
// ---- tree primitives (defined in stl_containers.cpp) ---------------------
RbNode219 *tree_max_219(RbNode219 *node);              // 0x0074DEC0
RbNode219 *tree_min_219(RbNode219 *node);              // 0x0074DEE0
RbNodeD1 *tree_max_d1(RbNodeD1 *node);                 // 0x00855D30
RbNodeD1 *tree_min_d1(RbNodeD1 *node);                 // 0x00855D50
RbNode39 *tree_max_39(RbNode39 *node);                 // 0x008894E0
RbNode29 *tree_max_29(RbNode29 *node);                 // 0x00894780
void tree_increment_219(RbNode219 **slot);             // 0x0074E0A0
void tree_increment_d1(RbNodeD1 **slot);               // 0x00855B90
void tree_increment_39(RbNode39 **slot);               // 0x00889500
void tree_increment_19(RbNode19 **slot);               // 0x0088F2A0
void tree_increment_29(RbNode29 **slot);               // 0x008947F0
void tree_decrement_39(RbNode39 **slot);               // 0x00889920
void tree_decrement_19(RbNode19 **slot);               // 0x0088FAB0
void tree_rotate_left_219(RbNode219 *node);            // 0x0074DE00
void tree_rotate_right_219(RbNode219 *node);           // 0x0074DE60
void tree_rotate_left_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node);   // 0x00855C70
void tree_rotate_right_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node);  // 0x00855CD0
void tree_rotate_left_29(RbNode29 *node);              // 0x008946C0
void tree_rotate_right_29(RbNode29 *node);             // 0x00894720
// Range-erase (_Tree::erase(first, last)) and its callees, one per
// instantiation.  The per-node erase takes (tree, out, node) and the tree
// destructor takes (tree, root).
RbNode2D **tree_erase_range_2D(Tree<RbNode2D> *tree, RbNode2D **result,
                               RbNode2D *first, RbNode2D *last);   // 0x00483130
RbNode19 **tree_erase_range_19(Tree<RbNode19> *tree, RbNode19 **result,
                               RbNode19 *first, RbNode19 *last);   // 0x0088F1E0
RbNode29 **tree_erase_range_29(Tree<RbNode29> *tree, RbNode29 **result,
                               RbNode29 *first, RbNode29 *last);   // 0x008944A0
void tree_destroy_2D(Tree<RbNode2D> *tree, RbNode2D *root);     // 0x00483090
void tree_erase_node_2D(Tree<RbNode2D> *tree, RbNode2D **out, RbNode2D *node);  // 0x00482DC0
void tree_destroy_19(Tree<RbNode19> *tree, RbNode19 *root);     // 0x0088F5C0
void tree_erase_node_19(Tree<RbNode19> *tree, RbNode19 **out, RbNode19 *node);  // 0x0088F2F0
void tree_destroy_29(Tree<RbNode29> *tree, RbNode29 *root);     // 0x00894560
void tree_erase_node_29(Tree<RbNode29> *tree, RbNode29 **out, RbNode29 *node);  // 0x008940B0
// Recursive post-order node destroy (right subtree first, then the node,
// then walk left), one instantiation.
void tree_destroy_39(Tree<RbNode39> *tree, RbNode39 *root);      // 0x008893E0
// _Tree destructor (D1 instantiation): erase the whole range, free the header.
void tree_dtor_d1(Tree<RbNodeD1> *tree);                          // 0x008555F0
void tree_owner_dtor_d1(RbTreeOwnerD1 *owner);                    // 0x00855660
// Clears and frees a deque of strings (0x20-byte string bodies).
void deque_string_clear(DequeString *self);                       // 0x00855750
// Per-node erase (D1) and the recursive subtree destroy it uses.
void tree_erase_node_d1(Tree<RbNodeD1> *tree, RbNodeD1 **out, RbNodeD1 *node);  // 0x00855880
void tree_destroy_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node);       // 0x00855BF0
// _Tree::erase(iterator, iterator), 15 instantiation and the owner subobject
// destructor that wraps it.
RbNode15 **tree_erase_range_15(Tree<RbNode15> *tree, RbNode15 **result,
                              RbNode15 *first, RbNode15 *last);   // 0x00891470
void tree_subobject_dtor_15(void *owner);                          // 0x00890480
void tree_destroy_15(Tree<RbNode15> *tree, RbNode15 *root);         // 0x00697950
void tree_erase_node_15(Tree<RbNode15> *tree, RbNode15 **out, RbNode15 *node);  // 0x00891620
// _Tree::erase(iterator, iterator), D1 instantiation (used by the dtor).
RbNodeD1 **tree_erase_range_d1(Tree<RbNodeD1> *tree, RbNodeD1 **result,
                               RbNodeD1 *first, RbNodeD1 *last);  // 0x00855800
// Map lookup-or-insert helper: returns the address of the mapped value for
// `key`, inserting a default element if the key is not present.  The node
// layout has the key at +0x0C and the value at +0x10.
void *map_get_or_insert(Tree<RbNode15> *map, const int *key);     // 0x00891070
// Callees of map_get_or_insert (out of batch; roles from the call site).
void insert_pair_helper(int key, int *pair);                      // 0x00485F10
void tree_insert_node(Tree<RbNode15> *map, void **out, void *hint); // 0x00831360
// 0x008B2C13 / 0x008B2BC6 - the two exception throwers of the STL library
// (symbol map: out_of_range / length_error vtable inits; every use site is a
// noreturn throw with a message string).
[[noreturn]] void throw_out_of_range(const char *message);  // 0x008B2C13
[[noreturn]] void throw_length_error(const char *message);   // 0x008B2BC6
    }
}
