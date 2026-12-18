// ---------------------------------------------------------------------------
// stl_map.cpp - MSVC _Tree destructors, range erase (D1 instantiation) and the
// map lookup-or-insert helper, reconstructed from the stl group of the
// B04-std batch (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// _Tree::~_Tree (D1 instantiation, header at +0x04): erase everything, then
// free the header node.  The SEH frame around the body is compiler scaffolding
// and is not reproduced.
// @lift 008555F0
// @this esi   (the tree, loaded from the stack argument)
// @class Tree
// @branches 0
// @indirect 1
void tree_dtor_d1(Tree<RbNodeD1> *tree)
{
    RbNodeD1 *header = tree->header;
    RbNodeD1 *result;
    tree_erase_range_d1(tree, &result, header->left, header);   // 0x00855800
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
// Owner destructor: the deque of strings at +0x2C is cleared first, then the
// tree at +0x18 is destroyed exactly as tree_dtor_d1 does it (inlined).
// @lift 00855660
// @this edi   (the owner object)
// @class RbTreeOwnerD1
// @branches 0
// @indirect 2
// @extra 0x18,0x2C (sub-objects addressed by lea only, never rd/wr on edi)
void tree_owner_dtor_d1(RbTreeOwnerD1 *owner)
{
    char *const base = reinterpret_cast<char *>(owner);
    DequeString *strings = reinterpret_cast<DequeString *>(base + 0x2C);
    deque_string_clear(strings);                               // 0x00855750
    void *slot = *reinterpret_cast<void **>(base + 0x2C);
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(slot);                                          // [0x00943480]
    *reinterpret_cast<void **>(base + 0x2C) = nullptr;

    Tree<RbNodeD1> *tree = reinterpret_cast<Tree<RbNodeD1> *>(base + 0x18);
    RbNodeD1 *header = tree->header;
    RbNodeD1 *result;
    tree_erase_range_d1(tree, &result, header->left, header);   // 0x00855800
    header = tree->header;
    --g_liveBlockCount;                                        // 0x00EAF02C
    g_opDelete(header);                                        // [0x00943480]
}
// Clears every live 0x20-byte string in a deque-like slot array (ring buffer:
// slots + capacity + start index + size), frees the slots, resets the header.
// Each string is reset to the empty SSO state (capacity 0xF, size 0, byte 0).
// @lift 00855750
// @this esi   (the deque object)
// @class DequeString
// @branches 10
// @indirect 3
void deque_string_clear(DequeString *self)
{
    while (self->size != 0) {
        std::uint32_t index = self->size + self->start - 1;
        if (self->capacity > index)
            index -= self->capacity;                 // ring wrap
        String20 *element = static_cast<String20 *>(self->slots[index]);
        if (element->stringCapacity >= 0x10) {
            char *buffer = element->buffer;
            --g_liveBlockCount;                      // 0x00EAF02C
            g_opDelete(buffer);                      // [0x00943480]
        }
        element->stringCapacity = 0xF;               // back to SSO empty
        element->stringSize = 0;
        element->buffer[0] = 0;
        if (--self->size == 0)
            self->start = 0;
    }
    for (std::uint32_t remaining = self->capacity; remaining > 0; ) {
        --remaining;
        void *slot = self->slots[remaining];
        if (slot != nullptr) {
            --g_liveBlockCount;                      // 0x00EAF02C
            g_opDelete(slot);                        // [0x00943480]
        }
    }
    if (self->slots != nullptr) {
        --g_liveBlockCount;                          // 0x00EAF02C
        g_opDelete(self->slots);                     // [0x00943480]
    }
    self->slots = nullptr;
    self->capacity = 0;
}
// _Tree::erase(first, last), D1 instantiation: fast path destroys the whole
// tree; otherwise the successor is computed by the real _Inc function and each
// node is erased through tree_erase_node_d1.
// @lift 00855800
// @this esi   (the tree; first/last on the stack, result through [ebp+8])
// @class Tree
// @branches 4
// @indirect 0
RbNodeD1 **tree_erase_range_d1(Tree<RbNodeD1> *tree, RbNodeD1 **result,
                               RbNodeD1 *first, RbNodeD1 *last)
{
    RbNodeD1 *header = tree->header;
    if (first == header->left && last == header) {
        tree_destroy_d1(tree, header->parent);          // 0x00855BF0
        header = tree->header;
        header->parent = header;
        header->left = header;
        header->right = header;
        tree->size = 0;
        *result = header->left;
        return result;
    }
    while (first != last) {
        RbNodeD1 *node = first;
        tree_increment_d1(&first);                      // 0x00855B90
        RbNodeD1 *erased;
        tree_erase_node_d1(tree, &erased, node);         // 0x00855880
    }
    *result = first;
    return result;
}
// Recursive node destroy, D1: recurse on the right subtree, free the node,
// then walk left.  (The tree argument is only forwarded.)
// @lift 00855BF0
// @this ecx   (the tree; the first node is a stack argument)
// @class Tree
// @branches 3
// @indirect 2
void tree_destroy_d1(Tree<RbNodeD1> *tree, RbNodeD1 *node)
{
    RbNodeD1 *current = node;
    if (current->isNil)
        return;
    do {
        tree_destroy_d1(tree, current->right);           // 0x00855BF0
        current = current->left;
        --g_liveBlockCount;                             // 0x00EAF02C
        g_opDelete(node);                               // [0x00943480]
        node = current;
    } while (!current->isNil);
}
// Recursive node destroy (sentinel 0x39), same shape as tree_destroy_d1.
// @lift 008893E0
// @this ebx   (the tree, moved from ecx; the first node is a stack argument)
// @class Tree
// @branches 2
// @indirect 1
void tree_destroy_39(Tree<RbNode39> *tree, RbNode39 *node)
{
    RbNode39 *current = node;
    if (current->isNil)
        return;
    do {
        tree_destroy_39(tree, current->right);           // 0x008893E0
        current = current->left;
        --g_liveBlockCount;                             // 0x00EAF02C
        g_opDelete(node);                               // [0x00943480]
        node = current;
    } while (!current->isNil);
}
// Map lookup-or-insert: walks the tree comparing the node key at +0x0C with
// *key; if the key exists the address of the value (+0x10) is returned,
// otherwise a new node holding {*key, 0} is inserted at the hint.
// @lift 00891070
// @this esi   (the map, moved from eax at entry)
// @class Tree
// @branches 5
// @indirect 0
void *map_get_or_insert(Tree<RbNode15> *map, const int *key)
{
    RbNode15 *header = map->header;
    RbNode15 *node = header->parent;
    RbNode15 *hint = header;
    if (!node->isNil) {
        do {
            int nodeKey = *reinterpret_cast<const int *>(
                reinterpret_cast<const char *>(node) + 0x0C);
            if (nodeKey >= *key) {
                hint = node;
                node = node->left;
            } else {
                node = node->right;
            }
        } while (!node->isNil);
    }
    if (hint != map->header) {
        if (*key >= *reinterpret_cast<const int *>(
                reinterpret_cast<const char *>(hint) + 0x0C))
            return reinterpret_cast<char *>(hint) + 0x10;
    }
    int pair[2] = { *key, 0 };
    insert_pair_helper(pair[0], pair);                    // 0x00485F10
    void *inserted = nullptr;
    tree_insert_node(map, &inserted, hint);               // 0x00831360
    return reinterpret_cast<char *>(inserted) + 0x10;
}
// _Tree::erase(iterator): erases one node and returns the successor iterator.
// The two-children case relinks the successor into the erased node's place and
// swaps their colours; then the red-black fixup restores the invariants and the
// node (with its string payload) is freed.  The SEH frame is scaffolding.
// @lift 00855880
// @this ebx   (the erased node; the tree is the [ebp+8] argument, the result [ebp+0xC])
// @class RbNodeD1
// @branches 32
// @indirect 2
// @extra 0x00 (left child: the lift addresses it as [reg] with no displacement)
void tree_erase_node_d1(Tree<RbNodeD1> *tree, RbNodeD1 **result, RbNodeD1 *node)
{
    if (node->isNil)
        throw_out_of_range(g_msgInvalidIterator);    // 0x008B2C13
    RbNodeD1 *where = node;
    tree_increment_d1(&where);                        // 0x00855B90: ++_Where in place
    RbNodeD1 *fixnode;
    // The lift tests left-nil, then right-nil, then two children; the same
    // decision is written here as one two-children test.
    if (!node->left->isNil && !node->right->isNil) {
        fixnode = where->right;
        // relink the successor where the erased node was
        node->left->parent = where;
        where->left = node->left;
        if (where != node->right) {
            RbNodeD1 *relinkParent = where->parent;
            if (!fixnode->isNil)
                fixnode->parent = relinkParent;
            relinkParent->left = fixnode;
            where->right = node->right;
            node->right->parent = where;
        }
        RbNodeD1 *header = tree->header;
        if (header->parent == node)
            header->parent = where;
        else if (node->parent->left == node)
            node->parent->left = where;
        else
            node->parent->right = where;
        where->parent = node->parent;
        std::uint8_t whereColor = where->color;
        where->color = node->color;
        node->color = whereColor;
    } else {
        fixnode = node->left->isNil ? node->right : node->left;
        RbNodeD1 *parent = node->parent;
        if (!fixnode->isNil)
            fixnode->parent = parent;
        RbNodeD1 *header = tree->header;
        if (header->parent == node)
            header->parent = fixnode;
        else if (parent->left == node)
            parent->left = fixnode;
        else
            parent->right = fixnode;
        if (header->left == node) {
            if (fixnode->isNil)
                header->left = parent;
            else
                header->left = tree_min_d1(fixnode);       // 0x00855D50
        }
        if (header->right == node) {
            if (fixnode->isNil)
                header->right = parent;
            else
                header->right = tree_max_d1(fixnode);      // 0x00855D30
        }
    }
    // red-black fixup on the erased node (it carries the relinked successor's
    // old colour after a two-children erase)
    if (node->color == 1) {
        if (fixnode != tree->header->parent) {
            for (;;) {
                if (fixnode->color != 1)
                    break;
                RbNodeD1 *parent = fixnode->parent;
                if (fixnode == parent->left) {
                    RbNodeD1 *sibling = parent->right;
                    if (sibling->color == 0) {
                        sibling->color = 1;
                        parent->color = 0;
                        tree_rotate_left_d1(tree, parent);       // 0x00855C70
                        sibling = parent->right;
                    }
                    if (!sibling->isNil) {
                        if (sibling->left->color == 1 &&
                            sibling->right->color == 1) {
                            sibling->color = 0;
                        } else {
                            if (sibling->right->color == 1) {
                                sibling->left->color = 1;
                                sibling->color = 0;
                                tree_rotate_right_d1(tree, sibling); // 0x00855CD0
                                sibling = parent->right;
                            }
                            sibling->color = parent->color;
                            parent->color = 1;
                            sibling->right->color = 1;
                            tree_rotate_left_d1(tree, parent);       // 0x00855C70
                            break;
                        }
                    }
                } else {
                    RbNodeD1 *sibling = parent->left;
                    if (sibling->color == 0) {
                        sibling->color = 1;
                        parent->color = 0;
                        tree_rotate_right_d1(tree, parent);      // 0x00855CD0
                        sibling = parent->left;
                    }
                    if (!sibling->isNil) {
                        if (sibling->right->color == 1 &&
                            sibling->left->color == 1) {
                            sibling->color = 0;
                        } else {
                            if (sibling->left->color == 1) {
                                sibling->right->color = 1;
                                sibling->color = 0;
                                tree_rotate_left_d1(tree, sibling);  // 0x00855C70
                                sibling = parent->left;
                            }
                            sibling->color = parent->color;
                            parent->color = 1;
                            sibling->left->color = 1;
                            tree_rotate_right_d1(tree, parent);      // 0x00855CD0
                            break;
                        }
                    }
                }
                fixnode = parent;
                parent = fixnode->parent;
                if (fixnode == tree->header->parent)
                    break;
            }
            fixnode->color = 1;
        }
    }
    // destroy the string payload, release the node, shrink the tree
    if (node->stringCapacity >= 0x10) {
        char *buffer = node->stringBuffer;
        --g_liveBlockCount;                          // 0x00EAF02C
        g_opDelete(buffer);                          // [0x00943480]
    }
    --g_liveBlockCount;                              // 0x00EAF02C
    node->stringCapacity = 0xF;
    node->stringSize = 0;
    node->stringBuffer[0] = 0;   // NOTE: lift stores one byte at +0x10, after the free above
    g_opDelete(node);                               // [0x00943480]
    if (tree->size != 0)
        --tree->size;
    *result = where;
}
    }
}
