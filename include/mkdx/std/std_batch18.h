#pragma once
// ---------------------------------------------------------------------------
// std_batch18.h - std shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_batch17.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F1400 - red-black tree insert + rebalance for the msg-family tree
// (ret 0xC: result buffer, byte flag and new node on the stack, parent in
// eax; `this` in edi).  Same algorithm as 00868770 with different node
// offsets: colour at +0x50 (0 red, 1 black), nil marker at +0x51, links
// +0x00 left / +0x04 parent / +0x08 right, and the tree's root/count at
// [this+4]/[this+8].  The 0x3C3C3C2 count limit throws "map/set<T> too long"
// (0x0099C7A8) through 0x008B2BC6 after releasing the node through
// 0x00EAF02C / 0x00943480.  Rotations go through 0x007F11B0 / 0x007F1210,
// except the last one which the lift inlines.
// ---------------------------------------------------------------------------
class MsgTreeNode {
public:
    MsgTreeNode *_Left0;                                      // +0x00
    MsgTreeNode *_Parent4;                                    // +0x04
    MsgTreeNode *_Right8;                                     // +0x08
    char _ReservedC[0x50 - 0xC];
    unsigned char _Color50;                                   // +0x50 (0 red, 1 black)
    unsigned char _IsNil51;                                   // +0x51
};
void std_map_helper_007F11B0(MsgTreeNode *node, MapTree *tree); // 0x007F11B0
void std_map_helper_007F1210(MsgTreeNode *node, MapTree *tree); // 0x007F1210
void msg_map_insert_rebalance_7F1400(MapTree *self, MsgTreeNode **result,
                                     unsigned char flag, MsgTreeNode *node,
                                     MsgTreeNode *parent);
    }
}
#pragma pack(pop)
