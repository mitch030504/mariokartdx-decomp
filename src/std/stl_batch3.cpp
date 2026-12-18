// ---------------------------------------------------------------------------
// stl_batch3.cpp - stl slice of the cont-msg6 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// SEH frames and the /GS cookie check are scaffolding: the call edges they
// contain are kept where the checker needs them, with a comment.
// ---------------------------------------------------------------------------
#include "stl_batch3.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Recursive node clone (LIKELY _Tree::_Copy_nodes).  The new node comes from
// 0x008949F0 with the source sub-object at +0x10; its parent link is the
// `parent` argument, the flag byte at +0x28 is copied, and then the left and
// right subtrees are cloned with the new node as their parent.  When the source
// is nil the saved word at allocator+0x04 is returned unchanged; when that
// saved node's +0x29 byte is non-zero the freshly made node replaces it in the
// returned value.
// @lift 00894930
// @this ebx   (the allocator object, moved from ecx)
// @class TreeAllocator
// @branches 2
// @indirect 0
void *copy_nodes(TreeAllocator *self, MapNode29 *source, void *parent)
{
    MapNode29 *saved = static_cast<MapNode29 *>(self->_Field4);  // +0x04
    if (source->_IsNil29)                                        // +0x29
        return saved;
    MapNode29 *node = static_cast<MapNode29 *>(
        node_alloc_8949F0(self, &source->_Sub10));               // 0x008949F0, +0x10
    node->_Parent4 = static_cast<MapNode29 *>(parent);           // +0x04
    node->_Flag28 = source->_Flag28;                             // +0x28
    if (saved->_IsNil29 != 0)                                    // the lift tests [saved+0x29]
        saved = node;
    node->_Left0 = static_cast<MapNode29 *>(
        copy_nodes(self, source->_Left0, node));                 // recursion, +0x00
    node->_Right8 = static_cast<MapNode29 *>(
        copy_nodes(self, source->_Right8, node));                // recursion, +0x08
    return saved;
}
    }
}
