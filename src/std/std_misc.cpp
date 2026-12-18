// ---------------------------------------------------------------------------
// std_misc.cpp - further STL instantiations of the std group in the B04-std
// batch (MK_AGP3_FINAL.exe v1.18.16): tree walks, recursive destroy, owner
// destructors, range erase and a vector reserve.
//
// The shapes repeat across instantiations; only the sentinel offset, the
// element size and the call targets differ.  Each function is nevertheless
// written out on its own with its own annotations.
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// _Max, sentinel 0x31.
// @lift 00772840
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode31
// @branches 2
// @indirect 0
// @extra 0x31 (sentinel byte tested through the walk register)
RbNode31 *tree_max_31(RbNode31 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Max, sentinel 0x51.
// @lift 007F1270
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode51
// @branches 2
// @indirect 0
// @extra 0x51 (sentinel byte tested through the walk register)
RbNode51 *tree_max_51(RbNode51 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Max, sentinel 0x35.
// @lift 0084AAC0
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode35
// @branches 2
// @indirect 0
// @extra 0x35 (sentinel byte tested through the walk register)
RbNode35 *tree_max_35(RbNode35 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Inc, sentinel 0x31.
// @lift 00772860
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode31
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_31(RbNode31 **slot)
{
    RbNode31 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode31 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode31 *next = node->right;
        RbNode31 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Inc, sentinel 0x51.
// @lift 007F0EB0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode51
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_51(RbNode51 **slot)
{
    RbNode51 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode51 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode51 *next = node->right;
        RbNode51 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Dec, sentinel 0x35 (same shape as tree_decrement_39).
// @lift 0084BB90
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode35
// @branches 8
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_decrement_35(RbNode35 **slot)
{
    RbNode35 *node = *slot;
    if (node->isNil) {
        *slot = node->right;
        return;
    }
    if (node->left->isNil) {
        RbNode35 *parent = node->parent;
        while (!parent->isNil && node == parent->left) {
            *slot = parent;
            node = parent;
            parent = node->parent;
        }
        if ((*slot)->isNil)          // lift shape, see tree_decrement_39
            *slot = parent;
    } else {
        RbNode35 *prev = node->left;
        RbNode35 *candidate = prev->right;
        while (!candidate->isNil) {
            prev = candidate;
            candidate = prev->right;
        }
        *slot = prev;
    }
}
// Recursive node destroy, sentinel 0x219 (right subtree first, free the node,
// then walk left).
// @lift 0074CFD0
// @this ebx   (the tree, moved from ecx; the first node is a stack argument)
// @class Tree
// @branches 2
// @indirect 1
void tree_destroy_219(Tree<RbNode219> *tree, RbNode219 *node)
{
    RbNode219 *current = node;
    if (current->isNil)
        return;
    do {
        tree_destroy_219(tree, current->right);           // 0x0074CFD0
        current = current->left;
        --g_liveBlockCount;                              // 0x00EAF02C
        g_opDelete(node);                                // [0x00943480]
        node = current;
    } while (!current->isNil);
}
// Recursive node destroy, sentinel 0x19.
// @lift 0088C5A0
// @this ebx   (the tree, moved from ecx; the first node is a stack argument)
// @class Tree
// @branches 2
// @indirect 1
void tree_destroy_19_b(Tree<RbNode19> *tree, RbNode19 *node)
{
    RbNode19 *current = node;
    if (current->isNil)
        return;
    do {
        tree_destroy_19_b(tree, current->right);          // 0x0088C5A0
        current = current->left;
        --g_liveBlockCount;                              // 0x00EAF02C
        g_opDelete(node);                                // [0x00943480]
        node = current;
    } while (!current->isNil);
}
// _Tree destructor for the 2D instantiation: erase the whole range through
// 0x00483130, then free the header node.  SEH scaffolding not reproduced.
// @lift 004801F0
// @this esi   (the tree, loaded from the stack argument)
// @class Tree
// @branches 0
// @indirect 1
void tree_owner_dtor_2D(void *owner)
{
    Tree<RbNode2D> *tree = static_cast<Tree<RbNode2D> *>(owner);
    RbNode2D *header = tree->header;
    RbNode2D *result;
    tree_erase_range_2D(tree, &result, header->left, header);   // 0x00483130
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
// _Tree destructor variant for the 31 instantiation.
// @lift 008888A0
// @this esi   (the tree, loaded from the stack argument)
// @class Tree
// @branches 0
// @indirect 1
void tree_owner_dtor_b(void *owner)
{
    Tree<RbNode31> *tree = static_cast<Tree<RbNode31> *>(owner);
    RbNode31 *header = tree->header;
    RbNode31 *result;
    tree_erase_range_31_b(tree, &result, header->left, header); // 0x008890B0
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
// _Tree destructor variant for the 19 instantiation.
// @lift 0088EC50
// @this esi   (the tree, loaded from the stack argument)
// @class Tree
// @branches 0
// @indirect 1
void tree_owner_dtor_c(void *owner)
{
    Tree<RbNode19> *tree = static_cast<Tree<RbNode19> *>(owner);
    RbNode19 *header = tree->header;
    RbNode19 *result;
    tree_erase_range_19(tree, &result, header->left, header);   // 0x0088F1E0
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
// _Tree::erase(first, last), sentinel 0x2D (second copy: different erase and
// destroy callees).
// @lift 00460C60
// @this esi   (the tree; first/last on the stack, result through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode2D **tree_erase_range_2D_b(Tree<RbNode2D> *tree, RbNode2D **result,
                                 RbNode2D *first, RbNode2D *last)
{
    RbNode2D *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_2D_b(tree, header->parent);          // 0x00460B50
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode2D *node = first;
        RbNode2D *next = node;
        if (!node->isNil) {
            if (node->right->isNil) {
                RbNode2D *parent = node->parent;
                if (!parent->isNil) {
                    while (node == parent->right) {
                        node = parent;
                        next = node;
                        parent = node->parent;
                        if (parent->isNil)
                            break;
                    }
                }
                next = parent;
            } else {
                RbNode2D *candidate = node->right;
                while (!candidate->left->isNil)
                    candidate = candidate->left;
                next = candidate;
            }
        }
        RbNode2D *erased;
        tree_erase_node_2D_b(tree, &erased, first);       // 0x00460D20
        first = next;
    }
    *result = first;
    return result;
}
// _Tree::erase(first, last), sentinel 0x31.
// @lift 00772360
// @this esi   (the tree; first/last on the stack, result through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode31 **tree_erase_range_31(Tree<RbNode31> *tree, RbNode31 **result,
                                RbNode31 *first, RbNode31 *last)
{
    RbNode31 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_31(tree, header->parent);            // 0x00772420
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode31 *node = first;
        RbNode31 *next = node;
        if (!node->isNil) {
            if (node->right->isNil) {
                RbNode31 *parent = node->parent;
                if (!parent->isNil) {
                    while (node == parent->right) {
                        node = parent;
                        next = node;
                        parent = node->parent;
                        if (parent->isNil)
                            break;
                    }
                }
                next = parent;
            } else {
                RbNode31 *candidate = node->right;
                while (!candidate->left->isNil)
                    candidate = candidate->left;
                next = candidate;
            }
        }
        RbNode31 *erased;
        tree_erase_node_31(tree, &erased, first);         // 0x007726E0
        first = next;
    }
    *result = first;
    return result;
}
// _Tree::erase(first, last), sentinel 0x219.
// @lift 0074CF50
// @this esi   (the tree; first/last on the stack, result through ebx)
// @class Tree
// @branches 4
// @indirect 0
RbNode219 **tree_erase_range_219(Tree<RbNode219> *tree, RbNode219 **result,
                                 RbNode219 *first, RbNode219 *last)
{
    RbNode219 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_219(tree, header->parent);           // 0x0074CFD0
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode219 *node = first;
        tree_increment_219(&first);                       // 0x0074E0A0
        RbNode219 *erased;
        tree_erase_node_219(tree, &erased, node);          // 0x0074D7D0
    }
    *result = first;
    return result;
}
// vector<0x30-byte>::reserve(additional): length check against max 0x5555555,
// then reallocate with at least 1.5x the needed size.
// @lift 0074DCA0
// @this ecx   (the vector; the element count is a stack argument)
// @class VectorBytes
// @branches 4
// @indirect 0
// @extra 0x00 (begin: the lift addresses it as [reg] with no displacement)
void vector_reserve_30(VectorBytes *vector, unsigned count)
{
    std::uint32_t size = static_cast<std::uint32_t>(
        (static_cast<char *>(vector->end) - static_cast<char *>(vector->begin)) / 0x30);
    if (0x5555555u - count < size)
        throw_length_error(g_vectorTooLong);                     // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        (static_cast<char *>(vector->endOfStorage) - static_cast<char *>(vector->begin)) / 0x30);
    std::uint32_t needed = size + count;
    if (capacity < needed) {
        std::uint32_t half = needed >> 1;
        std::uint32_t candidate = (0x5555555u - half >= needed)
                                      ? needed + half : 0u;
        if (candidate < needed)
            candidate = needed;
        vector_reallocate_30(vector, candidate);                 // 0x0074DF00
    }
}
// Locale facet forwarder: dispatches the argument through vtable slot 5
// (byte 0x14) of the object in this and returns the argument.
// @lift 008B8B10
// @this ecx   (the facet object)
// @branches 0
// @indirect 1
void *locale_facet_call(void *self, void *argument)
{
    void **vtable = *static_cast<void ***>(self);
    reinterpret_cast<void (*)(void *)>(vtable[5])(argument);
    return argument;
}
// Locale facet forwarder: dispatches the argument through vtable slot 5
// (byte 0x14) of the object in this and returns the argument.
// @lift 008B8F69
// @this ecx   (the facet object)
// @branches 0
// @indirect 1
void *locale_facet_call_b(void *self, void *argument)
{
    void **vtable = *static_cast<void ***>(self);
    reinterpret_cast<void (*)(void *)>(vtable[5])(argument);
    return argument;
}
// Locale facet forwarder: dispatches the argument through vtable slot 5
// (byte 0x14) of the object in this and returns the argument.
// @lift 008B8F82
// @this ecx   (the facet object)
// @branches 0
// @indirect 1
void *locale_facet_call_c(void *self, void *argument)
{
    void **vtable = *static_cast<void ***>(self);
    reinterpret_cast<void (*)(void *)>(vtable[5])(argument);
    return argument;
}
// Locale facet forwarder: dispatches the argument through vtable slot 5
// (byte 0x14) of the object in this and returns the argument.
// @lift 008B8F9B
// @this ecx   (the facet object)
// @branches 0
// @indirect 1
void *locale_facet_call_d(void *self, void *argument)
{
    void **vtable = *static_cast<void ***>(self);
    reinterpret_cast<void (*)(void *)>(vtable[5])(argument);
    return argument;
}
// Recursive node destroy, sentinel 0x15 (right subtree first, free the node,
// then walk left).
// @lift 00697950
// @this ebx   (the tree, moved from ecx; the first node is a stack argument)
// @class Tree
// @branches 2
// @indirect 1
void tree_destroy_15(Tree<RbNode15> *tree, RbNode15 *node)
{
    RbNode15 *current = node;
    if (current->isNil)
        return;
    do {
        tree_destroy_15(tree, current->right);             // 0x00697950
        current = current->left;
        --g_liveBlockCount;                               // 0x00EAF02C
        g_opDelete(node);                                 // [0x00943480]
        node = current;
    } while (!current->isNil);
}
    }
}
