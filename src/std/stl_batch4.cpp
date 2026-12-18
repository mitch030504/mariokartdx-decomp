// ---------------------------------------------------------------------------
// stl_batch4.cpp - stl slice of the cont-msg7 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "stl_batch4.h"
#include "mkdx/std/stl_batch7.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Resizes a vector of 0x18-byte elements, this in edi, count as the stack
// argument (ret 4).  size = (end - begin) / 0x18 is computed with the lift's
// magic multiply by 0x2AAAAAAB.
//  - count > size: when begin + count * 0x18 differs from end, 0x866A10 is
//    called with (end, count) and its return becomes the new end.
//  - count < size: 0x865EA0(this, count - size) grows the storage, then
//    0x866730(end, count - size) constructs the elements and end advances by
//    (count - size) * 0x18.  The size is re-derived from the members before
//    each use, as in the lift.
//  - count == size: nothing.
// @lift 00865BE0
// @this edi
// @class Vector24
// @extra 0x00   (reads of begin have no displacement)
// @branches 3
// @indirect 0
void vector24_resize(Vector24 *self, std::uint32_t count)
{
    std::uint32_t size =
        static_cast<std::uint32_t>((self->_End4 - self->_Begin0) / 0x18); // magic division in the lift
    if (count > size) {
        if (self->_Begin0 + count * 0x18 != self->_End4) {
            self->_End4 = static_cast<char *>(
                helper_866A10(self->_End4, count));             // 0x00866A10 (ecx = end)
        }
        return;
    }
    if (count == size)
        return;
    helper_865EA0(self, count - size);                          // 0x00865EA0 (ecx = this)
    std::uint32_t size2 =
        static_cast<std::uint32_t>((self->_End4 - self->_Begin0) / 0x18);
    helper_866730(self->_End4, count - size2);                   // 0x00866730 (eax = end)
    std::uint32_t size3 =
        static_cast<std::uint32_t>((self->_End4 - self->_Begin0) / 0x18);
    self->_End4 += (count - size3) * 0x18;                       // new end
}
// ---------------------------------------------------------------------------
// Reserve for the 0x58-byte-element vector (this in esi, count on the stack,
// ret 4).  count > 0x2E8BA2E throws the length error with 0x99C72C.  size is
// (capacity - begin) / 0x58 by the magic multiply; when size >= count nothing
// happens.  Otherwise 0x7125A0 allocates, 0x866BC0 copies (end and count
// pushed, old begin in edx), the old block is released (live-block count at
// 0xEAF02C decremented, delete pointer 0x943480 called) and the vector gets
// begin = block, end = block + old size * 0x58, capacity = block + count * 0x58.
// @lift 00866460
// @this esi   (moved from ecx by the prologue)
// @class Vector58
// @extra 0x00   (reads/writes of begin have no displacement)
// @branches 3
// @indirect 1
void vector58_reserve(Vector58 *self, std::uint32_t count)
{
    if (count > 0x2E8BA2E)                                      // max_size
        length_error_throw(g_vectorTooLongMessage);             // 0x008B2BC6, 0x0099C72C
    std::uint32_t size =
        static_cast<std::uint32_t>((self->_Cap8 - self->_Begin0) / 0x58); // magic division in the lift
    if (size >= count)
        return;
    void *block = helper_7125A0();                              // 0x007125A0
    helper_866BC0(self->_End4, count);                           // 0x00866BC0 (edx = old begin)
    char *oldBegin = self->_Begin0;
    std::uint32_t oldSize =
        static_cast<std::uint32_t>((self->_End4 - oldBegin) / 0x58);
    if (oldBegin != 0) {
        --g_liveBlockCount;                                     // 0x00EAF02C
        g_opDelete(oldBegin);                                   // 0x00943480
    }
    self->_Cap8 = static_cast<char *>(block) + count * 0x58;     // +0x08
    self->_End4 = static_cast<char *>(block) + oldSize * 0x58;   // +0x04
    self->_Begin0 = static_cast<char *>(block);                  // +0x00
}
// ---------------------------------------------------------------------------
// Map insert position (LIKELY _Tree::_Insert lower half; see the header).
// The walk keeps the last non-nil node in `position` and goes left while the
// signed key dword is smaller, right otherwise.  Insert with flag 1 when the
// position is the leftmost node; otherwise re-check the ordering after
// 0x88FAB0 and either insert with the saved flag or destroy the duplicate key
// (0x8869C0 on +0x10, --0xEAF02C, 0x943480) and report the old node with 0.
// @lift 0088F880
// @this edx   (the map, from [ebp+8]; edx is reused as a scratch afterwards)
// @class MapObject19
// @branches 6
// @indirect 1
InsertResult *map_insert(MapObject19 *map, Key19 *key, InsertResult *out)
{
    MapNode19 *position = map->_Head4;                          // +0x04 (esi)
    MapNode19 *node = position->_Parent4;                        // +0x04 (eax)
    bool left = true;                                          // cl = 1
    while (!node->_IsNil19) {                                   // +0x19
        left = static_cast<std::int32_t>(key->_ValueC) <
               static_cast<std::int32_t>(node->_KeyC);           // signed compare, setl
        position = node;
        node = left ? node->_Left0 : node->_Right8;              // +0x00 / +0x08
    }
    bool doInsert = false;
    std::uint32_t flag = 0;
    if (left) {
        if (position == map->_Head4->_Left0) {                   // head+0x00
            doInsert = true;
            flag = 1;
        } else {
            helper_88FAB0(&position);                           // 0x0088FAB0
        }
    }
    if (!doInsert &&
        static_cast<std::int32_t>(position->_KeyC) <
        static_cast<std::int32_t>(key->_ValueC)) {               // signed compare
        doInsert = true;
        flag = left ? 1u : 0u;                                   // [ebp-4]
    }
    if (doInsert) {
        // key is the node's key sub-object: the node's +0xC dword (Key19 is
        // the partial facsimile of the same allocation).
        tree_link_and_rebalance(map, position, &out->_Node0, flag,
                                reinterpret_cast<MapNode19 *>(key)); // 0x0088F940
        out->_Flag4 = 1;
    } else {
        helper_8869C0(key->_Field10);                           // 0x008869C0, +0x10
        --g_liveBlockCount;                                     // 0x00EAF02C
        g_opDelete(key);                                        // 0x00943480
        out->_Node0 = position;                                 // [edi]
        out->_Flag4 = 0;                                        // [edi+4]
    }
    return out;
}
    }
}
#include "stl_batch7.h"
