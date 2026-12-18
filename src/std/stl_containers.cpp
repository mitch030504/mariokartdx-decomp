// ---------------------------------------------------------------------------
// stl_containers.cpp - MSVC STL red-black tree primitives, reconstructed from
// the stl group of the B04-std batch (MK_AGP3_FINAL.exe v1.18.16).
//
// One @lift block per guest function.  The node layout is read directly off
// the walks: {left +0x00, parent +0x04, right +0x08, payload..., colour byte,
// sentinel byte}.  The sentinel ("nil") node is the tree header itself and its
// children point back at it, which is why the walks can dereference a nil node
// without a null check.
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// _Max: rightmost node of the subtree.  The walk tests the sentinel byte
// through ecx/edx after each reassignment.
// @lift 0074DEC0
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode219
// @branches 2
// @indirect 0
// @extra 0x219 (sentinel byte tested through the walk register)
RbNode219 *tree_max_219(RbNode219 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Min: leftmost node of the subtree.
// @lift 0074DEE0
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode219
// @branches 2
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x219 (sentinel byte tested through the walk register)
RbNode219 *tree_min_219(RbNode219 *node)
{
    while (!node->left->isNil)
        node = node->left;
    return node;
}
// _Max, D1 instantiation.
// @lift 00855D30
// @this eax   (the node argument; the walk reassigns it)
// @class RbNodeD1
// @branches 2
// @indirect 0
// @extra 0xD1 (sentinel byte tested through the walk register)
RbNodeD1 *tree_max_d1(RbNodeD1 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Min, D1 instantiation.
// @lift 00855D50
// @this eax   (the node argument; the walk reassigns it)
// @class RbNodeD1
// @branches 2
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0xD1 (sentinel byte tested through the walk register)
RbNodeD1 *tree_min_d1(RbNodeD1 *node)
{
    while (!node->left->isNil)
        node = node->left;
    return node;
}
// _Max, small-map instantiation (sentinel at 0x39).
// @lift 008894E0
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode39
// @branches 2
// @indirect 0
// @extra 0x39 (sentinel byte tested through the walk register)
RbNode39 *tree_max_39(RbNode39 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Max, sentinel at 0x29.
// @lift 00894780
// @this eax   (the node argument; the walk reassigns it)
// @class RbNode29
// @branches 2
// @indirect 0
// @extra 0x29 (sentinel byte tested through the walk register)
RbNode29 *tree_max_29(RbNode29 *node)
{
    while (!node->right->isNil)
        node = node->right;
    return node;
}
// _Inc: successor of the iterator held in *slot (in place).
// @lift 0074E0A0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode219
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_219(RbNode219 **slot)
{
    RbNode219 *node = *slot;
    if (node->isNil)
        return;                          // header sentinel: no successor
    if (node->right->isNil) {
        // climb while the node is a right child
        RbNode219 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        // successor: leftmost node of the right subtree
        RbNode219 *next = node->right;
        RbNode219 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Inc, D1 instantiation.
// @lift 00855B90
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNodeD1
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_d1(RbNodeD1 **slot)
{
    RbNodeD1 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNodeD1 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNodeD1 *next = node->right;
        RbNodeD1 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Inc, sentinel at 0x39.
// @lift 00889500
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode39
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_39(RbNode39 **slot)
{
    RbNode39 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode39 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode39 *next = node->right;
        RbNode39 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Inc, sentinel at 0x19.
// @lift 0088F2A0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode19
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_19(RbNode19 **slot)
{
    RbNode19 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode19 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode19 *next = node->right;
        RbNode19 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Inc, sentinel at 0x29.
// @lift 008947F0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode29
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_29(RbNode29 **slot)
{
    RbNode29 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode29 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode29 *next = node->right;
        RbNode29 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
// _Dec: predecessor of the iterator held in *slot (in place).  The final
// `if ((*slot)->isNil)` store is kept exactly as lifted even though it looks
// unreachable (the slot is never nil at that point); NOTE: uncertain, the
// compiler may have merged two source paths here.
// @lift 00889920
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode39
// @branches 8
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_decrement_39(RbNode39 **slot)
{
    RbNode39 *node = *slot;
    if (node->isNil) {
        // header sentinel: predecessor is the rightmost node
        *slot = node->right;
        return;
    }
    if (node->left->isNil) {
        RbNode39 *parent = node->parent;
        while (!parent->isNil && node == parent->left) {
            *slot = parent;
            node = parent;
            parent = node->parent;
        }
        if ((*slot)->isNil)          // lift shape: only store if the slot is nil
            *slot = parent;
    } else {
        // predecessor: rightmost node of the left subtree
        RbNode39 *prev = node->left;
        RbNode39 *candidate = prev->right;
        while (!candidate->isNil) {
            prev = candidate;
            candidate = prev->right;
        }
        *slot = prev;
    }
}
// _Dec, sentinel at 0x19.
// @lift 0088FAB0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode19
// @branches 8
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_decrement_19(RbNode19 **slot)
{
    RbNode19 *node = *slot;
    if (node->isNil) {
        *slot = node->right;
        return;
    }
    if (node->left->isNil) {
        RbNode19 *parent = node->parent;
        while (!parent->isNil && node == parent->left) {
            *slot = parent;
            node = parent;
            parent = node->parent;
        }
        if ((*slot)->isNil)          // lift shape (see tree_decrement_39)
            *slot = parent;
    } else {
        RbNode19 *prev = node->left;
        RbNode19 *candidate = prev->right;
        while (!candidate->isNil) {
            prev = candidate;
            candidate = prev->right;
        }
        *slot = prev;
    }
}
// _Lrotate, sentinel at 0x219: right child becomes the parent of the node.
// @lift 0074DE00
// @this ecx   (the node being rotated; the argument tree is on the stack)
// @class RbNode219
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x219 (sentinel byte tested through edx)
void tree_rotate_left_219(Tree<RbNode219> *tree, RbNode219 *node)
{
    RbNode219 *right = node->right;
    node->right = right->left;
    if (!right->left->isNil)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}
// _Rrotate, sentinel at 0x219.
// @lift 0074DE60
// @this ecx   (the node being rotated)
// @class RbNode219
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0x219 (sentinel byte tested through edx)
void tree_rotate_right_219(Tree<RbNode219> *tree, RbNode219 *node)
{
    RbNode219 *left = node->left;
    node->left = left->right;
    if (!left->right->isNil)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}
// _Lrotate, D1 instantiation.
// @lift 00855C70
// @this ecx   (the node being rotated)
// @class RbNodeD1
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0xD1 (sentinel byte tested through edx)
void tree_rotate_left_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node)
{
    RbNodeD1 *right = node->right;
    node->right = right->left;
    if (!right->left->isNil)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}
// _Rrotate, D1 instantiation.
// @lift 00855CD0
// @this ecx   (the node being rotated)
// @class RbNodeD1
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0xD1 (sentinel byte tested through edx)
void tree_rotate_right_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node)
{
    RbNodeD1 *left = node->left;
    node->left = left->right;
    if (!left->right->isNil)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}
// _Lrotate, sentinel at 0x29.
// @lift 008946C0
// @this ecx   (the node being rotated)
// @class RbNode29
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x29 (sentinel byte tested through edx)
void tree_rotate_left_29(Tree<RbNode29> *tree, RbNode29 *node)
{
    RbNode29 *right = node->right;
    node->right = right->left;
    if (!right->left->isNil)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}
// _Rrotate, sentinel at 0x29.
// @lift 00894720
// @this ecx   (the node being rotated)
// @class RbNode29
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0x29 (sentinel byte tested through edx)
void tree_rotate_right_29(Tree<RbNode29> *tree, RbNode29 *node)
{
    RbNode29 *left = node->left;
    node->left = left->right;
    if (!left->right->isNil)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == tree->header->parent)
        tree->header->parent = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}
// _Inc, sentinel at 0x15 (the partition name stl_tree_lbound is a mis-reading:
// the walk is the successor walk, not a lower bound).
// @lift 00485CC0
// @this ecx   (the node, loaded from *slot at entry; the walk reassigns it)
// @class RbNode15
// @branches 7
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_increment_15(RbNode15 **slot)
{
    RbNode15 *node = *slot;
    if (node->isNil)
        return;
    if (node->right->isNil) {
        RbNode15 *parent = node->parent;
        while (!parent->isNil && node == parent->right) {
            node = parent;
            *slot = parent;
            parent = node->parent;
        }
        *slot = parent;
    } else {
        RbNode15 *next = node->right;
        RbNode15 *candidate = next->left;
        while (!candidate->isNil) {
            next = candidate;
            candidate = next->left;
        }
        *slot = next;
    }
}
    }
}
