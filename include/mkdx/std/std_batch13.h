#pragma once
// ---------------------------------------------------------------------------
// std_batch13.h - std shapes of the cont-msg11 continuation (B04-std).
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
// 0088DA30 - ordered-map insert of one heap value (LIKELY _Tree::insert):
// walk down comparing the value's key with each node's key, then insert at the
// leaf position, or report the equal node and free the value.  Arguments:
// tree at [ebp+8], result pair at [ebp+0xC], value at [ebp+0x10]; ret 0xC.
// Tree object: head sentinel at +4, element count at +8; the head's
// +0/+4/+8 are leftmost/root/rightmost.  Node: left +0, parent +4, right +8,
// key pointer +0xC, colour +0x14 (1 = black, 0 = red), nil flag +0x15.
// The key at +0xC is compared byte-wise (the inline loop and 0x0088D7F0 use
// unsigned byte compares with a null check); the character width is not
// established.
// ---------------------------------------------------------------------------
class MapNode15Key {
public:
    MapNode15Key *_Left0;                        // +0x00
    MapNode15Key *_Parent4;                      // +0x04
    MapNode15Key *_Right8;                       // +0x08
    const char *_KeyC;                          // +0x0C
    char _Reserved10[0x14 - 0x10];               // +0x10
    unsigned char _Color14;                     // +0x14 (1 = black, 0 = red)
    unsigned char _IsNil15;                     // +0x15
};
class TreeObject15Key {
public:
    char _Reserved0[4];
    MapNode15Key *_Head4;                       // +0x04
    std::uint32_t _Size8;                       // +0x08
};
// The pair the insert reports: node at +0, inserted flag at +4.
class InsertResult15 {
public:
    MapNode15Key *_Node0;                       // +0x00
    unsigned char _Inserted4;                   // +0x04
};
// 0x0088DD80 - step an iterator slot to the predecessor (LIKELY
// _Tree::iterator::operator--; eax = slot, no stack argument).
void tree_decrement_15(MapNode15Key **position);
// 0x0088D7F0 - byte-wise less of two key strings with a null check
// (eax = left, ecx = right).  Named wstring_less by an earlier unit.
bool wstring_less(const char *left, const char *right);
// 0x008919C0 - link a node at a position and rebalance.  Register arguments:
// eax = position, edi = tree; ecx is dead at entry (the callee reloads it from
// [edi+8], so the two call sites disagree on what they put there).  Stack
// (ret 0xC): out slot, flag, node.  The passed node is linked itself (its
// +0/+4/+8/+0x14 are written), so it is a MapNode15Key, and the out slot
// receives it.
void tree_insert_at_15(MapNode15Key *position, TreeObject15Key *tree,
                       MapNode15Key **out, int flag, MapNode15Key *node);
InsertResult15 *map_insert_value15(TreeObject15Key *tree,
                                   InsertResult15 *result,
                                   MapNode15Key *value);
// ---------------------------------------------------------------------------
// 0088D8A0 - ordered-map insert with a hint (LIKELY _Tree::insert(hint,
// value)).  The tree arrives in eax (moved to edi), the out iterator slot in
// esi, and the hint/value are the two stack arguments (ret 8).  It tries the
// hint neighbourhood first (leftmost, end, predecessor/successor probes) and
// falls back to map_insert_value15.  The returned pointer is the out slot.
// ---------------------------------------------------------------------------
void tree_increment_15(MapNode15Key **position);   // 0x00485CC0
MapNode15Key **map_insert_hint15(TreeObject15Key *tree, MapNode15Key **out,
                                 MapNode15Key *hint, MapNode15Key *value);
    }
}
#pragma pack(pop)
