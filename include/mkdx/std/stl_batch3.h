#pragma once
// ---------------------------------------------------------------------------
// stl_batch3.h - stl shapes of the cont-msg6 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// The allocator/tree object: a word at +0x04 (saved by 00894930 as the initial
// result, LIKELY the head/root pointer).
class TreeAllocator {
public:
    char _Reserved0[4];
    void *_Field4;                                 // +0x04
};
// Source node cloned by 00894930: children, a sub-object at +0x10 handed to
// the node allocator, a flag byte at +0x28 and the nil byte at +0x29.
class MapNode29 {
public:
    MapNode29 *_Left0;                             // +0x00
    MapNode29 *_Parent4;                           // +0x04
    MapNode29 *_Right8;                            // +0x08
    char _ReservedC[0x10 - 0x0C];
    void *_Sub10;                                  // +0x10
    char _Reserved14[0x28 - 0x14];
    unsigned char _Flag28;                         // +0x28
    unsigned char _IsNil29;                        // +0x29
};
// 0x008949F0 - allocates/constructs one node from the sub-object at source+0x10.
void *node_alloc_8949F0(TreeAllocator *self, void *source);
// 0x00894930 - clones a node subtree (recursive); returns the new subtree root
// (or the saved initial word when the source is nil).
void *copy_nodes(TreeAllocator *self, MapNode29 *source, void *parent);
    }
}
#pragma pack(pop)
