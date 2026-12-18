#pragma once
// ---------------------------------------------------------------------------
// std_batch14.h - std shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch9.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00894CB0 - ordered-map insert of one heap value, the MapNode28D sibling of
// 0088DA30: walk down comparing the value's key object (Key28 at +0x10) with
// each node's, then insert at the leaf position or report the equal node and
// free the value.  Arguments: tree at [ebp+8], result pair at [ebp+0xC],
// value at [ebp+0x10]; ret 0xC.
// ---------------------------------------------------------------------------
class InsertResult28 {
public:
    MapNode28D *_Node0;                         // +0x00
    unsigned char _Inserted4;                   // +0x04
};
// 0x00894840 - step an iterator slot to the predecessor (eax = slot).
void tree_decrement_28(MapNode28D **position);
// 0x008947A0 - ordering less of two Key28 objects (edx = left, ecx = right):
// byte-wise on the data pointer with a null check, then the signed word when
// the data pointer is null.
bool key_less_28(const Key28 *left, const Key28 *right);
// 0x00894E00 - link a node at a position and rebalance.  Register arguments:
// eax = position, edi = tree; stack (ret 0xC): out slot, flag, node.  The
// passed node is linked itself and the out slot receives it.
void tree_insert_at_28(MapNode28D *position, TreeObject28D *tree,
                       MapNode28D **out, int flag, MapNode28D *node);
InsertResult28 *map_insert_value28(TreeObject28D *tree,
                                   InsertResult28 *result,
                                   MapNode28D *value);
    }
}
#pragma pack(pop)
