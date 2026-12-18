// ---------------------------------------------------------------------------
// std_batch13.cpp - continuation B04-std (cont-msg11), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch13.h"
namespace mkdx {
    namespace stdx {
namespace {
// The walk inlines this compare: unsigned byte-wise less with the guest's
// null handling (a null key always counts as less, even against null).
bool key_less(const char *left, const char *right)
{
    if (left == 0)
        return true;
    if (right == 0)
        return false;
    const unsigned char *a = reinterpret_cast<const unsigned char *>(left);
    const unsigned char *b = reinterpret_cast<const unsigned char *>(right);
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
// @lift 0088DA30
// @this none   (tree at [ebp+8], result at [ebp+0xC], value at [ebp+0x10])
// @branches 12
// @indirect 1
InsertResult15 *map_insert_value15(TreeObject15Key *tree,
                                   InsertResult15 *result,
                                   MapNode15Key *value)
{
    MapNode15Key *node = tree->_Head4->_Parent4;             // root
    MapNode15Key *position = tree->_Head4;                    // edi, last visited
    const char *key = value->_KeyC;                           // [ebp+0xC] local
    bool goLeft = true;                                      // al, [ebp-4]
    while (node->_IsNil15 == 0) {
        position = node;
        goLeft = key_less(key, node->_KeyC);
        node = goLeft ? node->_Left0 : node->_Right8;
    }

    MapNode15Key *slot = value;                              // out slot
    if (goLeft) {
        if (position == tree->_Head4->_Left0) {              // leftmost
            tree_insert_at_15(position, tree, &slot, 1, value); // 0x008919C0
            result->_Node0 = slot;
            result->_Inserted4 = 1;
            return result;
        }
        tree_decrement_15(&slot);                            // 0x0088DD80
    }
    if (wstring_less(slot->_KeyC, value->_KeyC)) {            // 0x0088D7F0
        tree_insert_at_15(position, tree, &slot, goLeft, value); // 0x008919C0
        result->_Node0 = slot;
        result->_Inserted4 = 1;
        return result;
    }
    // the key already exists: free the value and report the existing node
    --g_liveBlockCount;                                      // 0x00EAF02C
    g_opDelete(value);                                       // 0x00943480
    result->_Node0 = slot;                                   // the slot may be the predecessor
    result->_Inserted4 = 0;
    return result;
}
// @lift 0088D8A0
// @this edi   (tree arrives in eax and is moved to edi; out slot in esi)
// @class TreeObject15Key
// @branches 12
// @indirect 0
MapNode15Key **map_insert_hint15(TreeObject15Key *tree, MapNode15Key **out,
                                 MapNode15Key *hint, MapNode15Key *value)
{
    if (tree->_Size8 == 0) {                                 // +0x08
        tree_insert_at_15(tree->_Head4, tree, out, 1, value); // 0x008919C0
        return out;
    }
    MapNode15Key *head = tree->_Head4;                       // +0x04
    if (hint == head->_Left0) {                              // hint is leftmost
        if (wstring_less(value->_KeyC, hint->_KeyC)) {       // 0x0088D7F0
            tree_insert_at_15(hint, tree, out, 1, value);    // 0x008919C0
            return out;
        }
    } else if (hint == head) {                               // hint is end()
        if (wstring_less(head->_Right8->_KeyC, value->_KeyC)) { // 0x0088D7F0
            tree_insert_at_15(head->_Right8, tree, out, 0, value); // 0x008919C0
            return out;
        }
    } else if (wstring_less(value->_KeyC, hint->_KeyC)) {    // 0x0088D7F0
        MapNode15Key *prev = hint;
        tree_decrement_15(&prev);                           // 0x0088DD80
        if (wstring_less(prev->_KeyC, value->_KeyC)) {       // 0x0088D7F0
            if (prev->_Right8->_IsNil15 == 0)
                tree_insert_at_15(hint, tree, out, 1, value);   // 0x008919C0
            else
                tree_insert_at_15(prev, tree, out, 0, value);   // 0x008919C0
            return out;
        }
    }
    if (wstring_less(hint->_KeyC, value->_KeyC)) {           // 0x0088D7F0
        MapNode15Key *next = hint;
        tree_increment_15(&next);                           // 0x00485CC0
        if (next == tree->_Head4 ||
            wstring_less(value->_KeyC, next->_KeyC)) {       // 0x0088D7F0
            if (hint->_Right8->_IsNil15 != 0)
                tree_insert_at_15(hint, tree, out, 0, value);   // 0x008919C0
            else
                tree_insert_at_15(next, tree, out, 1, value);   // 0x008919C0
            return out;
        }
    }
    InsertResult15 result;
    map_insert_value15(tree, &result, value);                // 0x0088DA30
    *out = result._Node0;
    return out;
}
    }
}
