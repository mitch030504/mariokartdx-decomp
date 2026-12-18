// ---------------------------------------------------------------------------
// stl_tree.cpp - MSVC _Tree range-erase algorithms, reconstructed from the
// stl group of the B04-std batch (MK_AGP3_FINAL.exe v1.18.16).
//
// These are the three instantiations of _Tree::erase(iterator _First,
// iterator _Last): a fast path that destroys the whole tree when the range is
// [begin(), end()), and otherwise a loop that walks each node to its successor
// (the _Inc logic, inlined by the compiler) and erases it through the
// per-node erase.
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// @lift 00483130
// @this esi   (the tree; first/last are stack arguments, result iterator through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode2D **tree_erase_range_2D(Tree<RbNode2D> *tree, RbNode2D **result,
                               RbNode2D *first, RbNode2D *last)
{
    RbNode2D *header = tree->header;
    if (first == header->left && last == header) {
        // whole range: destroy every node, then reinitialise the header
        tree_destroy_2D(tree, header->parent);           // 0x00483090
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        // successor of `first` (inlined _Inc, sentinel at 0x2D)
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
        tree_erase_node_2D(tree, &erased, first);         // 0x00482DC0
        first = next;
    }
    *result = first;
    return result;
}
// @lift 0088F1E0
// @this esi   (the tree; first/last are stack arguments, result through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode19 **tree_erase_range_19(Tree<RbNode19> *tree, RbNode19 **result,
                               RbNode19 *first, RbNode19 *last)
{
    RbNode19 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_19(tree, header->parent);           // 0x0088F5C0
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode19 *node = first;
        RbNode19 *next = node;
        if (!node->isNil) {
            if (node->right->isNil) {
                RbNode19 *parent = node->parent;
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
                RbNode19 *candidate = node->right;
                while (!candidate->left->isNil)
                    candidate = candidate->left;
                next = candidate;
            }
        }
        RbNode19 *erased;
        tree_erase_node_19(tree, &erased, first);         // 0x0088F2F0
        first = next;
    }
    *result = first;
    return result;
}
// @lift 008944A0
// @this esi   (the tree; first/last are stack arguments, result through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode29 **tree_erase_range_29(Tree<RbNode29> *tree, RbNode29 **result,
                               RbNode29 *first, RbNode29 *last)
{
    RbNode29 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_29(tree, header->parent);           // 0x00894560
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode29 *node = first;
        RbNode29 *next = node;
        if (!node->isNil) {
            if (node->right->isNil) {
                RbNode29 *parent = node->parent;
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
                RbNode29 *candidate = node->right;
                while (!candidate->left->isNil)
                    candidate = candidate->left;
                next = candidate;
            }
        }
        RbNode29 *erased;
        tree_erase_node_29(tree, &erased, first);         // 0x008940B0
        first = next;
    }
    *result = first;
    return result;
}
// _Tree::erase(first, last), 15 instantiation.
// @lift 00891470
// @this esi   (the tree; first/last on the stack, result iterator through edi)
// @class Tree
// @branches 11
// @indirect 0
RbNode15 **tree_erase_range_15(Tree<RbNode15> *tree, RbNode15 **result,
                               RbNode15 *first, RbNode15 *last)
{
    RbNode15 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_15(tree, header->parent);           // 0x00697950
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNode15 *node = first;
        RbNode15 *next = node;
        if (!node->isNil) {
            if (node->right->isNil) {
                RbNode15 *parent = node->parent;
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
                RbNode15 *candidate = node->right;
                while (!candidate->left->isNil)
                    candidate = candidate->left;
                next = candidate;
            }
        }
        RbNode15 *erased;
        tree_erase_node_15(tree, &erased, first);         // 0x00891620
        first = next;
    }
    *result = first;
    return result;
}
// Destructor of an owner whose tree subobject starts at +0x08: erase the whole
// tree and free its header node.
// @lift 00890480
// @this esi   (the tree subobject, lea from ecx)
// @class Tree
// @branches 0
// @indirect 1
void tree_subobject_dtor_15(void *owner)
{
    Tree<RbNode15> *tree = reinterpret_cast<Tree<RbNode15> *>(
        reinterpret_cast<char *>(owner) + 0x08);
    RbNode15 *header = tree->header;
    RbNode15 *result;
    tree_erase_range_15(tree, &result, header->left, header);   // 0x00891470
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
    }
}
