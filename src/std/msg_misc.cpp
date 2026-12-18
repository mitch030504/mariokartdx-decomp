// ---------------------------------------------------------------------------
// msg_misc.cpp - tree rotations of the msg group in the B04-std batch
// (MK_AGP3_FINAL.exe v1.18.16).  Same _Lrotate/_Rrotate shapes as the stl
// instantiations, with the sentinel offsets of these three node types.
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// _Lrotate, sentinel 0x31.
// @lift 00772780
// @this ecx   (the node being rotated; the tree is a stack argument)
// @class RbNode31
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x31 (sentinel byte tested through edx)
void tree_rotate_left_31(Tree<RbNode31> *tree, RbNode31 *node)
{
    RbNode31 *right = node->right;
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
// _Rrotate, sentinel 0x31.
// @lift 007727E0
// @this ecx   (the node being rotated)
// @class RbNode31
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0x31 (sentinel byte tested through edx)
void tree_rotate_right_31(Tree<RbNode31> *tree, RbNode31 *node)
{
    RbNode31 *left = node->left;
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
// _Lrotate, sentinel 0x51.
// @lift 007F11B0
// @this ecx   (the node being rotated; the tree is a stack argument)
// @class RbNode51
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x51 (sentinel byte tested through edx)
void tree_rotate_left_51(Tree<RbNode51> *tree, RbNode51 *node)
{
    RbNode51 *right = node->right;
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
// _Rrotate, sentinel 0x51.
// @lift 007F1210
// @this ecx   (the node being rotated)
// @class RbNode51
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0x51 (sentinel byte tested through edx)
void tree_rotate_right_51(Tree<RbNode51> *tree, RbNode51 *node)
{
    RbNode51 *left = node->left;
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
// _Lrotate, sentinel 0x35.
// @lift 0084AA00
// @this ecx   (the node being rotated; the tree is a stack argument)
// @class RbNode35
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x35 (sentinel byte tested through edx)
void tree_rotate_left_35(Tree<RbNode35> *tree, RbNode35 *node)
{
    RbNode35 *right = node->right;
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
// _Rrotate, sentinel 0x35.
// @lift 0084AA60
// @this ecx   (the node being rotated)
// @class RbNode35
// @branches 3
// @indirect 0
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement),0x08 (right child reached through eax/edx in this mirror shape),0x35 (sentinel byte tested through edx)
void tree_rotate_right_35(Tree<RbNode35> *tree, RbNode35 *node)
{
    RbNode35 *left = node->left;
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
// Accessor returning the address of a static object.  The object's type is not
// established; the partition name (msg_nusound3_0) is a heuristic and the
// address is returned verbatim.
// @lift 008DB1F0
// @this none  (no arguments)
// @branches 0
// @indirect 0
void *msg_static_9487C4()
{
    return reinterpret_cast<void *>(0x009487C4);
}
// @lift 008E25A0
// @this none  (no arguments)
// @branches 0
// @indirect 0
void *msg_static_948864()
{
    return reinterpret_cast<void *>(0x00948864);
}
// @lift 008E4CA0
// @this none  (no arguments)
// @branches 0
// @indirect 0
void *msg_static_948870()
{
    return reinterpret_cast<void *>(0x00948870);
}
// @lift 008E56D0
// @this none  (no arguments)
// @branches 0
// @indirect 0
void *msg_static_9488C0()
{
    return reinterpret_cast<void *>(0x009488C0);
}
    }
}
