#pragma once
// ---------------------------------------------------------------------------
// msg_batch75.h - msg shapes of the cont-msg17 continuation (B04-std).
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
// 008897B0 - red-black tree insert with the rebalance, the same template as
// 0074E4D0 instantiated for the node with colour +0x38 / nil +0x39, max_size
// 0x5D1745C and the rotation helpers 00889420 / 00889480.
// Arguments: out slot [ebp+8], insert-side byte [ebp+0xC], new node [ebp+0x10]
// (ret 0xC); the new node's parent arrives in eax.
// ---------------------------------------------------------------------------
void tree_insert_008897B0(TreeObject39E *self, MapNode39E **out,
                          std::uint8_t addLeft, MapNode39E *node,
                          MapNode39E *parentInEax);
    }
}
#pragma pack(pop)
