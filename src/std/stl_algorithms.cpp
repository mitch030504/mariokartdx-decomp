// ---------------------------------------------------------------------------
// stl_algorithms.cpp - two small STL algorithms from the stl group of the
// B04-std batch (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// Counts the elements of two maps (trees embedded in one object at +0x04 and
// +0x14) matching a predicate on the value at node+0x28:
//  - first tree: value non-null, byte +0x10 set, word +0x04 non-null,
//    word +0x08 positive, byte +0x10 set again (the lift tests it twice);
//  - second tree: value non-null and word +0x130 non-negative.
// The tree walks are the inlined successor (_Inc) walks.
// @lift 00460100
// @this edi   (the object holding the two trees)
// @class DualTree
// @branches 25
// @indirect 0
int stl_count_if(DualTree<RbNode2D> *pair)
{
    int count = 0;
    RbNode2D *header = pair->headerA;
    for (RbNode2D *node = header->left; node != header; ) {
        char *value = *reinterpret_cast<char **>(reinterpret_cast<char *>(node) + 0x28);
        if (value != nullptr &&
            *reinterpret_cast<unsigned char *>(value + 0x10) != 0 &&
            *reinterpret_cast<int *>(value + 0x04) != 0 &&
            *reinterpret_cast<int *>(value + 0x08) > 0 &&
            *reinterpret_cast<unsigned char *>(value + 0x10) != 0)
            ++count;
        // successor (_Inc, inlined)
        if (node->right->isNil) {
            RbNode2D *parent = node->parent;
            while (!parent->isNil && node == parent->right) {
                node = parent;
                parent = node->parent;
            }
            node = parent;
        } else {
            RbNode2D *next = node->right;
            while (!next->left->isNil)
                next = next->left;
            node = next;
        }
    }
    header = pair->headerB;
    for (RbNode2D *node = header->left; node != header; ) {
        char *value = *reinterpret_cast<char **>(reinterpret_cast<char *>(node) + 0x28);
        if (value != nullptr &&
            *reinterpret_cast<int *>(value + 0x130) >= 0)
            ++count;
        if (node->right->isNil) {
            RbNode2D *parent = node->parent;
            while (!parent->isNil && node == parent->right) {
                node = parent;
                parent = node->parent;
            }
            node = parent;
        } else {
            RbNode2D *next = node->right;
            while (!next->left->isNil)
                next = next->left;
            node = next;
        }
    }
    return count;
}
// Byte binary search over [first, last): halves the range while
// first[half] < *value (all byte compares are signed); then reports whether
// *first <= *value at the stopping position.  The lift's final store of the
// cursor back into the [ebp+8] argument slot is dead and not reproduced.
// @lift 004BD330
// @this none  (free function, arguments on the stack)
// @branches 5
// @indirect 0
int binary_search_byte(const unsigned char *first, const unsigned char *last,
                       const unsigned char *value)
{
    std::ptrdiff_t count = last - first;
    if (count > 0) {
        signed char target = static_cast<signed char>(*value);
        do {
            std::ptrdiff_t half = count / 2;
            if (static_cast<signed char>(first[half]) < target) {
                first += half + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    if (first == last)
        return 0;
    if (static_cast<signed char>(*value) < static_cast<signed char>(*first))
        return 0;
    return 1;
}
    }
}
