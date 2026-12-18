// ---------------------------------------------------------------------------
// std_batch8.cpp - std slice of the cont-msg6 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// SEH frames and the /GS cookie check are scaffolding: the call edges they
// contain are kept where the checker needs them, with a comment.
// ---------------------------------------------------------------------------
#include "std_batch8.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// lower_bound over the map tree.  The walk compares the node key (string at
// node+0x0C) with the search key over the shorter length (memcmp), and moves
// right when the node key is smaller, left otherwise; the last node where it
// went left is the result (the head sentinel when nothing matched).
// The lift's `jb` after `test eax, eax` can never be taken (test clears CF)
// and the setne/test pair cannot set SF, so equal keys always go left; that
// effective flow is reproduced here.
// @lift 008683D0
// @this eax   (the map object; no prologue)
// @class MapObject
// @delegated 0x10, 0x14   (eax is reused for the node's key string after the map object)
// @branches 9
// @indirect 0
MapNodeLB *lower_bound_8683D0(MapObject *self, const KeyString *key)
{
    MapNodeLB *head = self->_Head4;                             // +0x04
    MapNodeLB *node = head->_Parent4;                           // +0x04 (root)
    MapNodeLB *result = head;
    if (node->_IsNil31)                                        // +0x31
        return result;
    std::uint32_t keySize = key->_Size10;                       // +0x10
    const char *keyData = reinterpret_cast<const char *>(key);
    if (key->_Capacity14 >= 0x10)                               // +0x14
        keyData = key->_Ptr0;                                  // +0x00
    do {
        std::uint32_t nodeSize = node->_Key._Size10;            // [node+0x1C]
        std::uint32_t count = nodeSize;
        if (nodeSize >= keySize)
            count = keySize;                                   // min(nodeSize, keySize)
        const char *nodeData = reinterpret_cast<const char *>(&node->_Key);
        if (node->_Key._Capacity14 >= 0x10)                     // [node+0x20]
            nodeData = node->_Key._Ptr0;                       // [node+0x0C]
        int difference = memcmp_429D30(nodeData, keyData, count); // 0x00429D30
        if (difference < 0) {
            node = node->_Right8;                              // +0x08
        } else {
            result = node;
            node = node->_Left0;                               // +0x00
        }
    } while (!node->_IsNil31);                                  // +0x31
    return result;
}
// ---------------------------------------------------------------------------
// Guarded operation (SEH try/finally omitted: the unlock is written on every
// exit path).  The lock word at +0x08 is acquired with -1; when the state byte
// at +0x0C is clear, virtual slot 1 is asked first - a zero answer releases the
// lock and returns 0, otherwise the state byte is set.  Then virtual slot 3
// runs with the three arguments and its byte result is returned after the
// release.  The two global slots are indirect call pointers.
// @lift 00868E10
// @this esi
// @class GuardedObject
// @branches 2
// @indirect 5
unsigned char guarded_operation(GuardedObject *self, std::uint32_t arg1,
                                std::uint32_t arg2, std::uint32_t arg3)
{
    g_lock9431C0(self->_Field8, 0xFFFFFFFFu);                   // [0x009431C0], +0x08
    if (self->_ByteC == 0) {                                    // +0x0C
        if (self->_Slot1() == 0) {                              // vtable byte +0x04
            g_unlock943180(self->_Field8);                      // [0x00943180] (finally path)
            return 0;
        }
        self->_ByteC = 1;                                      // +0x0C
    }
    unsigned char result = self->_Slot3(arg1, arg2, arg3);      // vtable byte +0x0C
    g_unlock943180(self->_Field8);                              // [0x00943180]
    return result;
}
// ---------------------------------------------------------------------------
// Range erase over the global map tree at 0xEB8C7C (LIKELY: the shape is
// erase(first, last) - the full range clears the map through 0x00697820 and
// the walk computes each node's in-order successor before 0x00697A50 erases
// it).  The successor descent is the standard one: leftmost of the right
// subtree, else climb while coming from a right child.  Node layout here has
// the nil flag at +0x15.
// @lift 006979B0
// @this esi   (the output iterator; only its first word is written)
// @class Iterator1
// @extra 0x00   (node pointer written with no displacement)
// @branches 11
// @indirect 0
void map_erase_range(void *owner, MapNode15 *first, MapNode15 *last,
                     Iterator1 *out)
{
    MapNode15 *head = static_cast<MapNode15 *>(g_treeHeadSentinel); // 0x00EB8C7C
    if (first == head->_Left0 && last == head) {
        std_map_reset_00697820();                               // 0x00697820
        out->_Node = static_cast<MapNode15 *>(g_treeHeadSentinel)->_Left0;
        return;
    }
    if (first == last) {
        out->_Node = first;
        return;
    }
    do {
        MapNode15 *node = first;                               // erased below
        if (!first->_IsNil15) {                                // +0x15
            MapNode15 *right = first->_Right8;                 // +0x08
            if (!right->_IsNil15) {
                MapNode15 *candidate = right;
                MapNode15 *left = candidate->_Left0;           // +0x00
                while (!left->_IsNil15) {
                    candidate = left;
                    left = candidate->_Left0;
                }
                first = candidate;
            } else {
                MapNode15 *parent = first->_Parent4;           // +0x04
                while (!parent->_IsNil15) {
                    if (first != parent->_Right8)
                        break;
                    first = parent;
                    parent = parent->_Parent4;
                }
                first = parent;
            }
        }
        tree_erase_node_00697A50(&owner, node);                // 0x00697A50
    } while (first != last);
    out->_Node = first;
}
// ---------------------------------------------------------------------------
// List-like range insert (the 0x3FFFFFFE/1 check is the classic
// max_size() guard).  Four stack arguments; the 4th is a running count that
// is reduced by the number of elements already present and then drives a
// fill loop.  Every helper is kept by its registered name because their
// conventions are not established: 0x005E7690 is called with (list, &local),
// 0x005E7450 with this in ecx and returns a node, 0x0089CFA0 with
// ([0xEC2A50], position+0xA0, position), 0x0084D1B0 with three words.
// @lift 005E6D90
// @this none   (free function; four stack arguments, ret 0x10)
// @branches 5
// @indirect 0
void list_insert_range(void *list, void *position, std::uint32_t count,
                       std::uint32_t limit)
{
    std::uint32_t local = 0;                                    // [esp+0x10]
    std::uint32_t saved = 0;                                    // [esp+0x14]
    helper_5E7690(list, &local);                                // 0x005E7690
    if (local != *reinterpret_cast<std::uint32_t *>(static_cast<char *>(list) + 4)) {
        std::uint32_t *node = reinterpret_cast<std::uint32_t *>(local);
        std::uint32_t used = node[0x38 / 4] + node[0x2C / 4];
        limit -= used;                                         // [ebp+0x14]
    } else {
        std::uint32_t node = std_list_length_error_005E7450(count, list); // 0x005E7450
        *reinterpret_cast<void **>(node) = position;            // [eax] = [ebp+0xC]
    }
    local = 0;
    if (static_cast<std::int32_t>(limit) <= 0)
        return;
    do {
        std::uint32_t found = helper_89CFA0(g_objectEC2A50,
                                           static_cast<char *>(position) + 0xA0,
                                           position);          // 0x0089CFA0, 0x00EC2A50
        if (found != 0) {
            saved = found;
            ListInsertNode *node = reinterpret_cast<ListInsertNode *>(
                std_list_length_error_005E7450(count, list)); // 0x005E7450
            ListInsertNode *link = node->_Field10;                   // +0x10
            std::uint32_t previous = reinterpret_cast<std::uint32_t>(link->_Prev4); // +0x04
            std::uint32_t created = bad_alloc__vtable_init_0084D1B0(
                link, previous, &saved);                        // 0x0084D1B0
            std::uint32_t size = node->_Size14;                // +0x14
            if (0x3FFFFFFEu - size < 1)
                length_error_throw(g_str99C778);               // 0x008B2BC6, 0x0099C778
            node->_Size14 = size + 1;
            link->_Prev4 = reinterpret_cast<ListInsertNode *>(created);
            ListInsertNode *createdNode = reinterpret_cast<ListInsertNode *>(created);
            *reinterpret_cast<std::uint32_t *>(createdNode->_Prev4) = created;
        }
        ++local;
    } while (static_cast<std::int32_t>(local) < static_cast<std::int32_t>(limit));
}
    }
}
