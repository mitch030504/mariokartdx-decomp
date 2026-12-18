#pragma once
// ---------------------------------------------------------------------------
// std_batch11.h - std shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Red-black tree shapes (Dinkumware _Tree; names LIKELY).  The key of an
// element starts at +0xC and the colour byte is +0x35.
// ---------------------------------------------------------------------------
struct TreeNode {
    TreeNode *_Ptr0;                     // +0x00 (left child)
    TreeNode *_Parent4;                  // +0x04
    TreeNode *_Ptr8;                     // +0x08 (right child)
    void *_BufferC;                      // +0x0C (key string object: buffer / SSO bytes)
    char _Pad10[0x1C - 0x10];
    std::uint32_t _Size1C;               // +0x1C (key string size)
    std::uint32_t _Capacity20;           // +0x20 (key string capacity; < 0x10 = SSO)
    char _Pad24[0x34 - 0x24];
    std::uint8_t _Color34;               // +0x34 (1 = black, 0 = red)
    std::uint8_t _IsNil35;               // +0x35 (nil flag: 0 = node, non-zero = sentinel)
};
// The key stored at node+0xC is an MSVC string.
struct TreeKeyString {
    union {
        char _Buf[16];                   // +0x00
        char *_Ptr;                      // +0x00
    };
    std::uint32_t _Size;                 // +0x10
    std::uint32_t _Cap;                  // +0x14
};
struct Tree {
    char _Pad0[4];
    TreeNode *_Head4;                    // +0x04 (header node)
    std::uint32_t _Size8;                // +0x08
};
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x00461020 - key comparison; a in eax, b in edx; returns true when a < b
// (the memcmp body returns b - a, the tail turns that into the less result).
bool less_461020(const void *a, const void *b);
// 0x00429D30 - byte compare; first in ecx, second in edx, count on the stack;
// returns the sign of (second - first) per its body.
int memcmp_429D30(const void *first, const void *second, std::uint32_t count);
// 0x0084B880 - insert core (no hint); returns a pointer to the stored node
// pointer; receives (tree, result buffer, value).
void *tree_insert_core(Tree *self, void *result, void *value);
// 0x0084B9E0 - insert at a given position; receives (out, flag, value) and the
// position in eax.
void *tree_insert_at(void *position, void *out, int flag, void *value);
// 0x0084BB90 / 0x0084AC30 - adjust a node slot to an adjacent node; the exact
// direction is not established (the rb-tree navigation shape is).
void tree_adjacent_84BB90(void *slot);
void tree_adjacent_84AC30(void *slot);
// 0x0084B730 - hinted insert: picks the insertion position from the hint and
// the key comparisons, then inserts (0x84B9E0) or falls back to the core
// (0x84B880).  outSlot arrives in esi, is written with the iterator and is
// returned in eax.
void *tree_insert_hint_84B730(Tree *self, TreeNode *hint, void *value,
                             void *outSlot);
// 0x0084B9E0 - insert at a given position; the tree is passed explicitly
// (the guest keeps it in edi), the position arrives in eax, and (out, flag,
// value) are the stack arguments.  Writes the node into the out slot and
// returns the out slot.
void *tree_insert_at(Tree *self, TreeNode *position, void *out, int flag,
                     void *value);
    }
}
#pragma pack(pop)
