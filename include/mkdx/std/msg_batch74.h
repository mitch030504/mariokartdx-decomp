#pragma once
// ---------------------------------------------------------------------------
// msg_batch74.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The node and tree facsimiles are the shared _Tree ones of stl_batch8.h.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch7.h"
#include "stl_batch8.h"
#include "std_batch17.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0074E4D0 - red-black tree insert with the rebalance (LIKELY
// _Tree::_Insert, the insert twin of tree_erase at 0074D7D0).
// Arguments: the out slot [ebp+8], the insert-side byte [ebp+0xC] and the new
// node [ebp+0x10] (ret 0xC).  The new node's parent arrives in eax and is
// never assigned before its first use (0074E502), so it is a register
// argument.  The tree keeps the head sentinel at +4 and the count at +8; a
// node has left +0, parent +4, right +8, colour +0x218 (1 = black) and the
// nil flag at +0x219.
// ---------------------------------------------------------------------------
void tree_insert_0074E4D0(TreeObject218 *self, MapNode218 **out,
                          std::uint8_t addLeft, MapNode218 *node,
                          MapNode218 *parentInEax);
    }
}
#pragma pack(pop)
