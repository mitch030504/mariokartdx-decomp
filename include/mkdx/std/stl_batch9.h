#pragma once
// ---------------------------------------------------------------------------
// stl_batch9.h - stl shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0088F2F0 - red-black tree erase with the rebalance and with the release of
// a refcounted value sub-object (LIKELY _Tree::erase of a map whose mapped
// type is a shared pointer).  Arguments: the tree at [ebp+8], the out slot at
// [ebp+0xC] and the position node at [ebp+0x10] (a stack copy, advanced to the
// successor in place).  Tree object: head sentinel at +4, element count at +8;
// the head's +0/+4/+8 are leftmost/root/rightmost.  Node: left +0, parent +4,
// right +8, a key dword at +0xC, the value pair at +0x10 (managed object) and
// +0x14 (control block {uses, weaks}), colour +0x18 (1 = black, 0 = red), nil
// flag +0x19.  The value's role is LIKELY: the lift only shows the release
// protocol (--uses, vtable[0](managed, 1), free the control block when both
// counts are 0).
// ---------------------------------------------------------------------------
class RcControlBlock {
public:
    std::uint32_t _Uses0;                        // +0x00
    std::uint32_t _Weaks4;                       // +0x04
};
class MapNode19Rc {
public:
    MapNode19Rc *_Left0;                         // +0x00
    MapNode19Rc *_Parent4;                       // +0x04
    MapNode19Rc *_Right8;                        // +0x08
    std::uint32_t _KeyC;                         // +0x0C
    void *_Value10;                              // +0x10 (managed object)
    RcControlBlock *_Control14;                  // +0x14
    unsigned char _Color18;                      // +0x18 (1 = black, 0 = red)
    unsigned char _IsNil19;                      // +0x19
};
class TreeObject19Rc {
public:
    char _Reserved0[4];
    MapNode19Rc *_Head4;                         // +0x04
    std::uint32_t _Size8;                        // +0x08
};
extern const char g_invalidIteratorMessage[];    // 0x0099C78C
void throw_out_of_range(const void *what);       // 0x008B2C13
void tree_increment_19(MapNode19Rc **position);         // 0x0088F2A0
MapNode19Rc *tree_max_19(MapNode19Rc *node);            // 0x0088F720
void tree_rotate_left_19(MapNode19Rc *node);            // 0x0088F660
void tree_rotate_right_19(MapNode19Rc *node);           // 0x0088F6C0
void tree_erase_rc19(TreeObject19Rc *tree, MapNode19Rc **out,
                     MapNode19Rc *position);
// ---------------------------------------------------------------------------
// 008940B0 - the same erase/rebalance skeleton instantiated for a node whose
// colour is at +0x28 and nil flag at +0x29, with a key sub-object at +0x10
// (8 bytes: data pointer at +0x10, word at +0x14 - the ordering compare in
// 00894CB0 reads both) that is released by 0x00893A30 before the node is
// freed.  Helpers: successor 0x008947F0, max 0x00894780, left rotate
// 0x008946C0, right rotate 0x00894720.
// ---------------------------------------------------------------------------
class Key28 {
public:
    const char *_Data0;                         // +0x00
    std::int32_t _Word4;                        // +0x04
};
class MapNode28D {
public:
    MapNode28D *_Left0;                         // +0x00
    MapNode28D *_Parent4;                       // +0x04
    MapNode28D *_Right8;                        // +0x08
    char _ReservedC[4];                         // +0x0C
    Key28 _Key10;                               // +0x10
    char _Value18[0x10];                        // +0x18 (mapped value; extent not established)
    unsigned char _Color28;                     // +0x28 (1 = black, 0 = red)
    unsigned char _IsNil29;                     // +0x29
};
class TreeObject28D {
public:
    char _Reserved0[4];
    MapNode28D *_Head4;                         // +0x04
    std::uint32_t _Size8;                       // +0x08
};
// 0x00893A30 - releases an 8-byte sub-object {pointer +0, word +4}.  Its own
// body is a guarded release (SEH frame, cookie 0x00A57ABC, a global at
// 0x00AA94B8 and an init-once word at 0x00EC521C); the exact role is not
// established.  Called on node+0x10 when a node is erased and on value+0x10
// when a duplicate insert drops the value.  The same VA was named
// lock_state_ctor by an earlier unit.
void subobject_release(void *subobject);          // 0x00893A30
void tree_increment_28(MapNode28D **position);    // 0x008947F0
MapNode28D *tree_max_28(MapNode28D *node);        // 0x00894780
void tree_rotate_left_28(MapNode28D *node);       // 0x008946C0
void tree_rotate_right_28(MapNode28D *node);      // 0x00894720
void tree_erase_28(TreeObject28D *tree, MapNode28D **out,
                   MapNode28D *position);
    }
}
#pragma pack(pop)
