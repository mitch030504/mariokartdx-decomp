#pragma once
// ---------------------------------------------------------------------------
// msg_batch76.h - msg shapes of the cont-msg17 continuation (B04-std).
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
// 008919C0 - red-black tree insert with the rebalance, the same template as
// 0074E4D0 instantiated for the node with colour +0x14 / nil +0x15, max_size
// 0x1FFFFFFE and the rotation helpers 00485D10 / 00891890.
// Arguments: out slot [ebp+8], insert-side byte [ebp+0xC], new node [ebp+0x10]
// (ret 0xC); the new node's parent arrives in eax.
// ---------------------------------------------------------------------------
void tree_insert_008919C0(TreeObject15E *self, MapNode15E **out,
                          std::uint8_t addLeft, MapNode15E *node,
                          MapNode15E *parentInEax);
    }
}
#pragma pack(pop)
