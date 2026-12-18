// ---------------------------------------------------------------------------
// std_batch11.cpp - std slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch11.h"
namespace mkdx {
    namespace stdx {
static const void *keyOf(const void *node)
{
    return static_cast<const char *>(node) + 0xC;
}
// ---------------------------------------------------------------------------
// Hinted tree insert.  self arrives in eax, hint at [ebp+8], value at
// [ebp+0xC]; outSlot arrives in esi.
//  - empty tree: insert at the header with flag 1;
//  - hint == begin(): if hint < value insert before it, else core;
//  - hint == end():   if value < max insert at max with flag 0, else core;
//  - middle: hint < value -> step to the adjacent node and if it is still
//    below value, insert next to it (flag 1 when the child byte is 0, else
//    flag 0); value < hint -> step the other way and insert when the stepped
//    node is the header or is still above value;
//  - otherwise the core insert runs and its stored node pointer is written
//    to outSlot.
// The two adjacent-node helpers update a node slot in place; their exact
// direction is not established.  The comparison at 0084B7BB reuses ecx from
// the previous call, modelled here as the hint key (the callee preserves ecx;
// LIKELY).
// @lift 0084B730
// @this edi   (moved from eax by the prologue)
// @class Tree
// @branches 12
// @indirect 0
void *tree_insert_hint_84B730(Tree *self, TreeNode *hint, void *value,
                             void *outSlot)
{
    void *valueKey = static_cast<char *>(value) + 0xC;         // edx
    TreeNode *head = self->_Head4;                             // eax

    if (self->_Size8 == 0) {                                   // +0x08
        tree_insert_at(self, head, outSlot, 1, value);                // 0x0084B9E0
        return outSlot;
    }
    if (hint == head->_Ptr0) {                                 // begin()
        if (less_461020(keyOf(hint), valueKey)) {         // 0x00461020
            tree_insert_at(self, hint, outSlot, 1, value);            // 0x0084B9E0
            return outSlot;
        }
        goto general_insert;
    }
    if (hint == head) {                                       // end()
        if (less_461020(valueKey, keyOf(head->_Ptr8))) {
            tree_insert_at(self, head->_Ptr8, outSlot, 0, value);    // 0x0084B9E0
            return outSlot;
        }
        goto general_insert;
    }
    if (less_461020(keyOf(hint), valueKey)) {             // hint < value
        void *slot = hint;
        tree_adjacent_84BB90(&slot);                            // 0x0084BB90
        if (less_461020(keyOf(slot), valueKey)) {
            TreeNode *node = static_cast<TreeNode *>(slot);
            if (node->_Ptr8->_IsNil35 == 0) {                   // +0x08, +0x35
                tree_insert_at(self, hint, outSlot, 1, value);        // 0x0084B9E0
                return outSlot;
            }
            tree_insert_at(self, static_cast<TreeNode *>(slot), outSlot, 0, value);            // 0x0084B9E0
            return outSlot;
        }
        goto general_insert;
    }
    if (less_461020(valueKey, keyOf(hint))) {             // value < hint
        void *slot = hint;
        tree_adjacent_84AC30(&slot);                            // 0x0084AC30
        if (slot != head && !less_461020(keyOf(slot), valueKey))
            goto general_insert;
        if (hint->_Ptr8->_IsNil35 == 0) {                       // +0x08, +0x35
            tree_insert_at(self, static_cast<TreeNode *>(slot), outSlot, 1, value);            // 0x0084B9E0
            return outSlot;
        }
        tree_insert_at(self, hint, outSlot, 0, value);                // 0x0084B9E0
        return outSlot;
    }
general_insert:
    void *result[2];                                           // [ebp-8]
    void **nodeRef = static_cast<void **>(
        tree_insert_core(self, result, value));                // 0x0084B880
    *static_cast<void **>(outSlot) = *nodeRef;                  // [esi] = [eax]
    return outSlot;
}
// ---------------------------------------------------------------------------
// Insert core (no hint).  self at [ebp+8], result buffer at [ebp+0xC],
// value at [ebp+0x10]; the result buffer receives {node, bool} (bool = inserted).
//  - node = head->_Parent4; while the node is black (colour byte +0x35 == 0)
//    compare the value key with the node key: min size memcmp (0x429D30) of the
//    data pointers (heap pointer when capacity >= 0x10, else the inline
//    buffer), ties broken by size; go left ([node]) when value < node, else
//    right ([node+8]); remember the last node.
//  - insertLeft true: at begin() insert with flag 1; else step the slot with
//    0x84BB90 and insert when the value is still below the stepped key.
//  - insertLeft false or a reproducible position: insert when value < key,
//    otherwise the key is a duplicate: free the value string (when heap) and
//    the value node itself via 0x00943480, return {node, false}.
// The sentinel flag at +0x35 is 0 for real nodes and non-zero for the header,
// which ends the search (an earlier reading called this byte a colour; the
// rotate code in 0x84B9E0 shows it is the nil flag).
// @lift 0084B880
// @this ecx   (loaded from [ebp+8] by the prologue; [this+4] is the header)
// @class Tree
// @branches 12
// @indirect 2
void *tree_insert_core(Tree *self, void *result, void *value)
{
    TreeNode *head = self->_Head4;                             // +0x04
    TreeNode *node = head->_Parent4;                            // root
    std::uint8_t insertLeft = 1;                                // al
    TreeNode *position = head;                                 // esi starts at head

    while (node->_IsNil35 == 0) {                               // black
        position = node;                                       // [ebp-0xC]
        TreeKeyString *nodeKey = reinterpret_cast<TreeKeyString *>(
            reinterpret_cast<char *>(node) + 0xC);
        TreeKeyString *valueKey = reinterpret_cast<TreeKeyString *>(
            static_cast<char *>(value) + 0xC);
        std::uint32_t n = nodeKey->_Size;                       // +0x1C on node
        if (valueKey->_Size < n)                                // +0x1C
            n = valueKey->_Size;
        const char *nodeData = (nodeKey->_Cap < 0x10)           // +0x20
            ? nodeKey->_Buf : nodeKey->_Ptr;
        const char *valueData = (valueKey->_Cap < 0x10)         // +0x20
            ? valueKey->_Buf : valueKey->_Ptr;
        int cmp = memcmp_429D30(nodeData, valueData, n);        // 0x00429D30
        if (cmp == 0) {
            if (valueKey->_Size < nodeKey->_Size)
                cmp = -1;
            else
                cmp = (valueKey->_Size != nodeKey->_Size) ? 1 : 0;
        }
        insertLeft = (cmp < 0) ? 1 : 0;
        node = insertLeft ? node->_Ptr0 : node->_Ptr8;          // left / right
    }

    TreeNode *slot = position;                                 // ebx
    if (insertLeft) {
        if (position == head->_Ptr0) {                          // begin()
            TreeNode *inserted = *static_cast<TreeNode **>(
                tree_insert_at(self, position, &value, 1, value));    // 0x0084B9E0
            *static_cast<TreeNode **>(result) = inserted;
            static_cast<std::uint8_t *>(result)[4] = 1;
            return result;
        }
        tree_adjacent_84BB90(&slot);                            // 0x0084BB90
    }
    if (less_461020(value, slot)) {                             // 0x00461020
        TreeNode *inserted = *static_cast<TreeNode **>(
            tree_insert_at(self, position, &value, insertLeft, value)); // 0x0084B9E0
        *static_cast<TreeNode **>(result) = inserted;
        static_cast<std::uint8_t *>(result)[4] = 1;
        return result;
    }

    // Duplicate key: release the value's string, then the value node.
    TreeKeyString *valueKey = reinterpret_cast<TreeKeyString *>(
        static_cast<char *>(value) + 0xC);
    if (valueKey->_Cap >= 0x10) {                               // +0x20
        --g_liveBlockCount;                                    // 0x00EAF02C
        g_opDelete(valueKey->_Ptr);                            // 0x00943480
    }
    --g_liveBlockCount;                                        // 0x00EAF02C
    valueKey->_Cap = 0xF;                                       // +0x20
    valueKey->_Size = 0;                                       // +0x1C
    valueKey->_Buf[0] = 0;                                      // +0x0C
    g_opDelete(value);                                         // 0x00943480
    *static_cast<TreeNode **>(result) = slot;
    static_cast<std::uint8_t *>(result)[4] = 0;
    return result;
}
    }
}
