#pragma once
// ---------------------------------------------------------------------------
// stl_batch2.h - _Tree erase-relink helpers of the cont-msg5 continuation
// (B04-std).  Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// _Tree node instantiations: left, parent, right and the nil flag.  The nil
// offset differs per value type (0x15 / 0x19 / 0x39), hence three classes.
class TreeNode15 {
public:
    TreeNode15 *_Left;             // +0x00
    TreeNode15 *_Parent;           // +0x04
    TreeNode15 *_Right;            // +0x08
    unsigned char _Isnil;          // +0x15
};
class TreeNode19 {
public:
    TreeNode19 *_Left;             // +0x00
    TreeNode19 *_Parent;           // +0x04
    TreeNode19 *_Right;            // +0x08
    unsigned char _Isnil;          // +0x19
};
class TreeNode39 {
public:
    TreeNode39 *_Left;             // +0x00
    TreeNode39 *_Parent;           // +0x04
    TreeNode39 *_Right;            // +0x08
    unsigned char _Isnil;          // +0x39
};
// The container argument of the relink helpers: only its head at +0x04 is
// reached (the head sentinel's own +0x04 is the root, its +0x00/+0x08 the
// leftmost/rightmost node).
class TreeHead {
public:
    void *_Unk0;                   // +0x00
    void *_Myhead;                 // +0x04
};
// Sentinel pointer of the map/set tree instance (the +0x04 field of the
// object at 0x00EB8C78); the global relink fixups below use it directly.
extern void *g_treeHeadSentinel;                              // 0x00EB8C7C
void tree_relink_left_15(TreeNode15 *node, TreeHead *tree);    // 0x00485D10
void tree_relink_left_39(TreeNode39 *node, TreeHead *tree);    // 0x00889420
void tree_relink_right_39(TreeNode39 *node, TreeHead *tree);   // 0x00889480
void tree_relink_left_19(TreeNode19 *node, TreeHead *tree);    // 0x0088F660
void tree_relink_right_19(TreeNode19 *node, TreeHead *tree);   // 0x0088F6C0
void tree_relink_right_15(TreeNode15 *node, TreeHead *tree);   // 0x00891890
void tree_global_relink_left_15(TreeNode15 *node);             // 0x00697CB0
void tree_global_relink_right_15(TreeNode15 *node);            // 0x00697D00
    }
}
