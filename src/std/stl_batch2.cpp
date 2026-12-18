// ---------------------------------------------------------------------------
// stl_batch2.cpp - _Tree erase-relink helpers of the cont-msg5 continuation
// (B04-std).  Target: MK_AGP3_FINAL.exe v1.18.16.
//
// Six instantiations of the same two relink idioms; each was read from its own
// lift (the nil-flag offset is the only difference between instantiations):
//   left  variant: the node is replaced by its right child;
//   right variant: the node is replaced by its left child.
// The container argument is the tree; its head sentinel's +0x04 is the root
// and its +0x00/+0x08 the leftmost/rightmost node, which the parent fixups
// update as well.
// ---------------------------------------------------------------------------
#include "stl_batch2.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Replace `node` by its right child, then fix the parent/root links.
// @lift 00485D10
// @this ecx
// @class TreeNode15
// @extra 0x0, 0x15   (left link and nil flag are reached on other nodes)
// @branches 3
// @indirect 0
void tree_relink_left_15(TreeNode15 *node, TreeHead *tree)
{
    TreeNode15 *right = node->_Right;           // +0x08
    TreeNode15 *child = right->_Left;           // +0x00
    node->_Right = child;                      // +0x08
    if (!child->_Isnil)                        // +0x15
        child->_Parent = node;                 // +0x04
    right->_Parent = node->_Parent;            // +0x04
    TreeNode15 *head = static_cast<TreeNode15 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = right;                 // +0x04
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    TreeNode15 *parent = node->_Parent;         // +0x04
    if (node == parent->_Left) {
        parent->_Left = right;                 // +0x00
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    parent->_Right = right;                     // +0x08
    right->_Left = node;                       // +0x00
    node->_Parent = right;                     // +0x04
}
// ---------------------------------------------------------------------------
// Same as tree_relink_left_15 for the 0x39-nil node type.
// @lift 00889420
// @this ecx
// @class TreeNode39
// @extra 0x0, 0x39   (left link and nil flag are reached on other nodes)
// @branches 3
// @indirect 0
void tree_relink_left_39(TreeNode39 *node, TreeHead *tree)
{
    TreeNode39 *right = node->_Right;           // +0x08
    TreeNode39 *child = right->_Left;           // +0x00
    node->_Right = child;                      // +0x08
    if (!child->_Isnil)                        // +0x39
        child->_Parent = node;                 // +0x04
    right->_Parent = node->_Parent;            // +0x04
    TreeNode39 *head = static_cast<TreeNode39 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = right;                 // +0x04
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    TreeNode39 *parent = node->_Parent;         // +0x04
    if (node == parent->_Left) {
        parent->_Left = right;                 // +0x00
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    parent->_Right = right;                     // +0x08
    right->_Left = node;                       // +0x00
    node->_Parent = right;                     // +0x04
}
// ---------------------------------------------------------------------------
// Replace `node` by its left child, then fix the parent/root links (mirror of
// the left variant: the second test checks the right link).
// @lift 00889480
// @this ecx
// @class TreeNode39
// @extra 0x0, 0x8, 0x39   (left/right links and nil flag on other nodes)
// @branches 3
// @indirect 0
void tree_relink_right_39(TreeNode39 *node, TreeHead *tree)
{
    TreeNode39 *left = node->_Left;            // +0x00
    TreeNode39 *child = left->_Right;           // +0x08
    node->_Left = child;                       // +0x00
    if (!child->_Isnil)                        // +0x39
        child->_Parent = node;                 // +0x04
    left->_Parent = node->_Parent;             // +0x04
    TreeNode39 *head = static_cast<TreeNode39 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = left;                  // +0x04
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    TreeNode39 *parent = node->_Parent;         // +0x04
    if (node == parent->_Right) {
        parent->_Right = left;                 // +0x08
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    parent->_Left = left;                      // +0x00
    left->_Right = node;                       // +0x08
    node->_Parent = left;                      // +0x04
}
// ---------------------------------------------------------------------------
// Same as tree_relink_left_15 for the 0x19-nil node type.
// @lift 0088F660
// @this ecx
// @class TreeNode19
// @extra 0x0, 0x19   (left link and nil flag are reached on other nodes)
// @branches 3
// @indirect 0
void tree_relink_left_19(TreeNode19 *node, TreeHead *tree)
{
    TreeNode19 *right = node->_Right;           // +0x08
    TreeNode19 *child = right->_Left;           // +0x00
    node->_Right = child;                      // +0x08
    if (!child->_Isnil)                        // +0x19
        child->_Parent = node;                 // +0x04
    right->_Parent = node->_Parent;            // +0x04
    TreeNode19 *head = static_cast<TreeNode19 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = right;                 // +0x04
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    TreeNode19 *parent = node->_Parent;         // +0x04
    if (node == parent->_Left) {
        parent->_Left = right;                 // +0x00
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    parent->_Right = right;                     // +0x08
    right->_Left = node;                       // +0x00
    node->_Parent = right;                     // +0x04
}
// ---------------------------------------------------------------------------
// Same as tree_relink_right_39 for the 0x19-nil node type.
// @lift 0088F6C0
// @this ecx
// @class TreeNode19
// @extra 0x0, 0x8, 0x19   (left/right links and nil flag on other nodes)
// @branches 3
// @indirect 0
void tree_relink_right_19(TreeNode19 *node, TreeHead *tree)
{
    TreeNode19 *left = node->_Left;            // +0x00
    TreeNode19 *child = left->_Right;           // +0x08
    node->_Left = child;                       // +0x00
    if (!child->_Isnil)                        // +0x19
        child->_Parent = node;                 // +0x04
    left->_Parent = node->_Parent;             // +0x04
    TreeNode19 *head = static_cast<TreeNode19 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = left;                  // +0x04
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    TreeNode19 *parent = node->_Parent;         // +0x04
    if (node == parent->_Right) {
        parent->_Right = left;                 // +0x08
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    parent->_Left = left;                      // +0x00
    left->_Right = node;                       // +0x08
    node->_Parent = left;                      // +0x04
}
// ---------------------------------------------------------------------------
// Same as tree_relink_right_39 for the 0x15-nil node type.
// @lift 00891890
// @this ecx
// @class TreeNode15
// @extra 0x0, 0x8, 0x15   (left/right links and nil flag on other nodes)
// @branches 3
// @indirect 0
void tree_relink_right_15(TreeNode15 *node, TreeHead *tree)
{
    TreeNode15 *left = node->_Left;            // +0x00
    TreeNode15 *child = left->_Right;           // +0x08
    node->_Left = child;                       // +0x00
    if (!child->_Isnil)                        // +0x15
        child->_Parent = node;                 // +0x04
    left->_Parent = node->_Parent;             // +0x04
    TreeNode15 *head = static_cast<TreeNode15 *>(tree->_Myhead); // +0x04
    if (node == head->_Parent) {
        head->_Parent = left;                  // +0x04
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    TreeNode15 *parent = node->_Parent;         // +0x04
    if (node == parent->_Right) {
        parent->_Right = left;                 // +0x08
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    parent->_Left = left;                      // +0x00
    left->_Right = node;                       // +0x08
    node->_Parent = left;                      // +0x04
}
// ---------------------------------------------------------------------------
// Same relink idiom as tree_relink_left_15, but the tree is the global
// instance at 0x00EB8C7C (its sentinel pointer) instead of an argument.
// @lift 00697CB0
// @this ecx
// @class TreeNode15
// @extra 0x0, 0x15   (left link and nil flag are reached on other nodes)
// @branches 3
// @indirect 0
void tree_global_relink_left_15(TreeNode15 *node)
{
    TreeNode15 *right = node->_Right;           // +0x08
    TreeNode15 *child = right->_Left;           // +0x00
    node->_Right = child;                      // +0x08
    if (!child->_Isnil)                        // +0x15
        child->_Parent = node;                 // +0x04
    right->_Parent = node->_Parent;            // +0x04
    TreeNode15 *head = static_cast<TreeNode15 *>(g_treeHeadSentinel); // 0x00EB8C7C
    if (node == head->_Parent) {
        head->_Parent = right;                 // +0x04
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    TreeNode15 *parent = node->_Parent;         // +0x04
    if (node == parent->_Left) {
        parent->_Left = right;                 // +0x00
        right->_Left = node;                   // +0x00
        node->_Parent = right;                 // +0x04
        return;
    }
    parent->_Right = right;                     // +0x08
    right->_Left = node;                       // +0x00
    node->_Parent = right;                     // +0x04
}
// ---------------------------------------------------------------------------
// Same relink idiom as tree_relink_right_15, but the tree is the global
// instance at 0x00EB8C7C (its sentinel pointer) instead of an argument.
// @lift 00697D00
// @this ecx
// @class TreeNode15
// @extra 0x0, 0x8, 0x15   (left/right links and nil flag on other nodes)
// @branches 3
// @indirect 0
void tree_global_relink_right_15(TreeNode15 *node)
{
    TreeNode15 *left = node->_Left;            // +0x00
    TreeNode15 *child = left->_Right;           // +0x08
    node->_Left = child;                       // +0x00
    if (!child->_Isnil)                        // +0x15
        child->_Parent = node;                 // +0x04
    left->_Parent = node->_Parent;             // +0x04
    TreeNode15 *head = static_cast<TreeNode15 *>(g_treeHeadSentinel); // 0x00EB8C7C
    if (node == head->_Parent) {
        head->_Parent = left;                  // +0x04
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    TreeNode15 *parent = node->_Parent;         // +0x04
    if (node == parent->_Right) {
        parent->_Right = left;                 // +0x08
        left->_Right = node;                   // +0x08
        node->_Parent = left;                  // +0x04
        return;
    }
    parent->_Left = left;                      // +0x00
    left->_Right = node;                       // +0x08
    node->_Parent = left;                      // +0x04
}
    }
}
