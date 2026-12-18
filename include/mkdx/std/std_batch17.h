#pragma once
// ---------------------------------------------------------------------------
// std_batch17.h - std shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_batch16.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00868770 - red-black tree insert + rebalance (ret 0xC: three stack
// arguments - result buffer, byte flag, new node - and the parent node in
// eax; `this` in ecx, moved to edi).
//   - when [this+8] (count) is at the 0x71C71C6 limit, the node's key at +0xC
//     is destroyed (0x00772970), the block is released (0x00EAF02C /
//     0x00943480) and "map/set<T> too long" (0x0099C7A8) is thrown by
//     0x008B2BC6;
//   - the node is linked under the parent (or as the header's only node) and
//     the count grows;
//   - the classic red-black fix-up follows: colours are the byte at +0x30
//     (0 = red, 1 = black), the nil marker is the byte at +0x31, links are
//     +0x00 left / +0x04 parent / +0x08 right.  Rotations go through
//     0x00772780 / 0x007727E0, except the last one which the lift inlines.
// ---------------------------------------------------------------------------
class RBNode {
public:
    RBNode *_Left0;                                           // +0x00
    RBNode *_Parent4;                                         // +0x04
    RBNode *_Right8;                                          // +0x08
    char _ReservedC[0x30 - 0xC];
    unsigned char _Color30;                                   // +0x30 (0 red, 1 black)
    unsigned char _IsNil31;                                   // +0x31
};
extern char g_text99C7A8[];                                    // 0x0099C7A8
void shared_ptr_and_string_dtor_00772970(void *self);          // 0x00772970
void length_error_throw(const char *message);                  // 0x008B2BC6
void std_map_helper_00772780(RBNode *node, MapTree *tree);     // 0x00772780
void std_map_helper_007727E0(RBNode *node, MapTree *tree);     // 0x007727E0
void std_map_insert_rebalance_868770(MapTree *self, RBNode **result,
                                     unsigned char flag, RBNode *node,
                                     RBNode *parent);
    }
}
#pragma pack(pop)
