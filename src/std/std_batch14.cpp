// ---------------------------------------------------------------------------
// std_batch14.cpp - continuation B04-std (cont-msg11), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch14.h"
namespace mkdx {
    namespace stdx {
namespace {
// The walk inlines this compare: if the value's data pointer is null the two
// +0x04 words are compared signed; otherwise the data is compared byte-wise
// against the node's data pointer (which the guest does not null-check).
bool walk_less(const Key28 *valueKey, const Key28 *nodeKey)
{
    const unsigned char *a =
        reinterpret_cast<const unsigned char *>(valueKey->_Data0);
    if (a == 0)
        return valueKey->_Word4 < nodeKey->_Word4;
    const unsigned char *b =
        reinterpret_cast<const unsigned char *>(nodeKey->_Data0);
    for (;;) {
        unsigned char al = *a;
        if (al != *b)
            return al < *b;
        if (al == 0)
            return false;
        unsigned char ah = a[1];
        if (ah != b[1])
            return ah < b[1];
        a += 2;
        b += 2;
        if (ah == 0)
            return false;
    }
}
} // namespace
// @lift 00894CB0
// @this none   (tree at [ebp+8], result at [ebp+0xC], value at [ebp+0x10])
// @branches 11
// @indirect 1
InsertResult28 *map_insert_value28(TreeObject28D *tree,
                                   InsertResult28 *result,
                                   MapNode28D *value)
{
    MapNode28D *node = tree->_Head4->_Parent4;                // root
    MapNode28D *position = tree->_Head4;                      // edi, last visited
    bool goLeft = true;                                      // al, [ebp-4]
    while (node->_IsNil29 == 0) {
        position = node;
        goLeft = walk_less(&value->_Key10, &node->_Key10);
        node = goLeft ? node->_Left0 : node->_Right8;
    }

    MapNode28D *slot = value;                                // out slot
    if (goLeft) {
        if (position == tree->_Head4->_Left0) {               // leftmost
            tree_insert_at_28(position, tree, &slot, 1, value); // 0x00894E00
            result->_Node0 = slot;
            result->_Inserted4 = 1;
            return result;
        }
        tree_decrement_28(&slot);                            // 0x00894840
    }
    if (key_less_28(&slot->_Key10, &value->_Key10)) {         // 0x008947A0
        tree_insert_at_28(position, tree, &slot, goLeft, value); // 0x00894E00
        result->_Node0 = slot;
        result->_Inserted4 = 1;
        return result;
    }
    // the key already exists: release the value's key and free the value
    subobject_release(&value->_Key10);                       // 0x00893A30
    --g_liveBlockCount;                                      // 0x00EAF02C
    g_opDelete(value);                                       // 0x00943480
    result->_Node0 = slot;
    result->_Inserted4 = 0;
    return result;
}
    }
}
