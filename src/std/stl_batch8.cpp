// ---------------------------------------------------------------------------
// stl_batch8.cpp - stl functions of the cont-msg10 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Every function is reconstructed from its own lift under
// decomp-batches/B04-std/lift/.  Offsets are guest byte
// offsets; names are CONFIRMED only where the lift shows them, otherwise the
// comment says LIKELY / not established.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/stl_batch8.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Red-black tree erase (LIKELY _Tree::erase).  Erases the position node and
// rebalances; the out slot receives the successor iterator.
//  - The nil position is rejected (0x8B2C13 throws the 0x99C78C message).
//  - position is advanced to the successor first (0x74E0A0).
//  - One child (or none): the child becomes the fix node, the parent's child
//    pointer (or the root) is relinked, and the leftmost/rightmost pointers
//    are repaired with 0x74DEE0 / 0x74DEC0 (or the parent when the fix node
//    is nil).
//  - Two children: the successor is spliced into the erased node's place and
//    the two colour bytes are swapped, so the rebalance starts from the
//    erased node in its new position with the erased colour.
//  - Rebalance while the fix node is black and not the root: a red sibling is
//    recoloured and rotated first; a black sibling with black children turns
//    red and the walk climbs; otherwise one or two rotations finish the job
//    (0x74DE00 is the left rotation, 0x74DE60 the right one).  The fix node
//    is painted black at the end.
//  - Finally the erased node is released (--0xEAF02C, delete 0x943480), the
//    tree count is decremented when non-zero, and the successor is stored
//    through the out pointer.
// The lift carries the fix node's parent in esi because the nil sentinel's
// parent is not maintained; it is kept as an explicit local here.
// @lift 0074D7D0
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 31
// @indirect 1
void tree_erase(TreeObject218 *tree, MapNode218 **out, MapNode218 *position)
{
    if (position->_IsNil219 != 0)                             // +0x219
        throw_out_of_range(g_invalidIteratorMessage);         // 0x008B2C13, 0x0099C78C

    MapNode218 *erased = position;                            // ebx, [ebp-4]
    tree_iterator_increment(&position);                       // 0x0074E0A0

    MapNode218 *fix;
    MapNode218 *parent = 0;                                   // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil219 == 0) {                      // left child present
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil219 == 0) {              // right child present
        fix = erased->_Left0;
    } else {
        // two children: position is now the successor
        fix = position->_Right8;
        if (position != erased) {
            erased->_Left0->_Parent4 = position;
            position->_Left0 = erased->_Left0;
            if (position == erased->_Right8) {
                parent = position;
            } else {
                parent = position->_Parent4;
                if (position->_Right8->_IsNil219 == 0)
                    position->_Right8->_Parent4 = parent;
                parent->_Left0 = position->_Right8;
                position->_Right8 = erased->_Right8;
                erased->_Right8->_Parent4 = position;
            }
            MapNode218 *head = tree->_Head4;                   // +0x04
            if (head->_Parent4 == erased)
                head->_Parent4 = position;
            else if (erased->_Parent4->_Left0 == erased)
                erased->_Parent4->_Left0 = position;
            else
                erased->_Parent4->_Right8 = position;
            position->_Parent4 = erased->_Parent4;
            unsigned char erasedColor = erased->_Color218;
            erased->_Color218 = position->_Color218;
            position->_Color218 = erasedColor;
            spliced = true;
        }
    }
    if (!spliced) {
        parent = erased->_Parent4;
        if (fix->_IsNil219 == 0)
            fix->_Parent4 = parent;
        MapNode218 *head = tree->_Head4;                       // +0x04
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                          // leftmost repair
            head->_Left0 =
                fix->_IsNil219 != 0 ? parent : tree_min_node(fix); // 0x0074DEE0
        }
        if (head->_Right8 == erased) {                         // rightmost repair
            head->_Right8 =
                fix->_IsNil219 != 0 ? parent : tree_max_node(fix); // 0x0074DEC0
        }
    }

    if (erased->_Color218 == 1) {                              // erased was black
        MapNode218 *x = fix;                                  // edi
        while (x != tree->_Head4->_Parent4 && x->_Color218 == 1) {
            MapNode218 *sibling;
            if (x == parent->_Left0) {
                sibling = parent->_Right8;
                if (sibling->_Color218 == 0) {                 // red sibling
                    sibling->_Color218 = 1;
                    parent->_Color218 = 0;
                    tree_rotate_left_74DE00(parent);           // 0x0074DE00
                    sibling = parent->_Right8;
                }
                if (sibling->_IsNil219 == 0) {
                    if (sibling->_Left0->_Color218 == 1 &&
                        sibling->_Right8->_Color218 == 1) {
                        sibling->_Color218 = 0;
                    } else {
                        if (sibling->_Right8->_Color218 == 1) {
                            sibling->_Left0->_Color218 = 1;
                            sibling->_Color218 = 0;
                            tree_rotate_right_74DE60(sibling); // 0x0074DE60
                            sibling = parent->_Right8;
                        }
                        sibling->_Color218 = parent->_Color218;
                        parent->_Color218 = 1;
                        sibling->_Right8->_Color218 = 1;
                        tree_rotate_left_74DE00(parent);
                        break;
                    }
                }
            } else {
                sibling = parent->_Left0;
                if (sibling->_Color218 == 0) {                 // red sibling
                    sibling->_Color218 = 1;
                    parent->_Color218 = 0;
                    tree_rotate_right_74DE60(parent);          // 0x0074DE60
                    sibling = parent->_Left0;
                }
                if (sibling->_IsNil219 == 0) {
                    if (sibling->_Right8->_Color218 == 1 &&
                        sibling->_Left0->_Color218 == 1) {
                        sibling->_Color218 = 0;
                    } else {
                        if (sibling->_Left0->_Color218 == 1) {
                            sibling->_Right8->_Color218 = 1;
                            sibling->_Color218 = 0;
                            tree_rotate_left_74DE00(sibling);  // 0x0074DE00
                            sibling = parent->_Left0;
                        }
                        sibling->_Color218 = parent->_Color218;
                        parent->_Color218 = 1;
                        sibling->_Left0->_Color218 = 1;
                        tree_rotate_right_74DE60(parent);
                        break;
                    }
                }
            }
            x = parent;
            parent = x->_Parent4;
        }
        x->_Color218 = 1;
    }

    --g_liveBlockCount;                                       // 0x00EAF02C
    g_opDelete(erased);                                       // 0x00943480
    if (tree->_Size8 != 0)                                     // +0x08
        --tree->_Size8;
    *out = position;
}
// ---------------------------------------------------------------------------
// The same _Tree::erase algorithm for the node with colour at +0x38 and nil
// at +0x39 (partition name for this family: msg_invalid_map_set_t_iterator).
// Differences from 0074D7D0, read from this lift: the leftmost repair is
// inlined (descend left while non-nil) while the rightmost repair calls the
// max-node helper 0x008894E0; the rotations are 0x00889420 (left) and
// 0x00889480 (right); the successor helper is 0x00889500.
// @lift 00889170
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 33
// @indirect 1
void tree_erase_39(TreeObject39E *tree, MapNode39E **out,
                   MapNode39E *position)
{
    if (position->_IsNil39 != 0)                              // +0x39
        throw_out_of_range(g_invalidIteratorMessage);         // 0x008B2C13, 0x0099C78C

    MapNode39E *erased = position;                           // ebx, [ebp-4]
    tree_increment_39(&position);                            // 0x00889500

    MapNode39E *fix;
    MapNode39E *parent = 0;                                  // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil39 == 0) {                      // left child present
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil39 == 0) {              // right child present
        fix = erased->_Left0;
    } else {
        // two children: position is now the successor
        fix = position->_Right8;
        if (position != erased) {
            erased->_Left0->_Parent4 = position;
            position->_Left0 = erased->_Left0;
            if (position == erased->_Right8) {
                parent = position;
            } else {
                parent = position->_Parent4;
                if (position->_Right8->_IsNil39 == 0)
                    position->_Right8->_Parent4 = parent;
                parent->_Left0 = position->_Right8;
                position->_Right8 = erased->_Right8;
                erased->_Right8->_Parent4 = position;
            }
            MapNode39E *head = tree->_Head4;                  // +0x04
            if (head->_Parent4 == erased)
                head->_Parent4 = position;
            else if (erased->_Parent4->_Left0 == erased)
                erased->_Parent4->_Left0 = position;
            else
                erased->_Parent4->_Right8 = position;
            position->_Parent4 = erased->_Parent4;
            unsigned char erasedColor = erased->_Color38;
            erased->_Color38 = position->_Color38;
            position->_Color38 = erasedColor;
            spliced = true;
        }
    }
    if (!spliced) {
        parent = erased->_Parent4;
        if (fix->_IsNil39 == 0)
            fix->_Parent4 = parent;
        MapNode39E *head = tree->_Head4;                       // +0x04
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                          // leftmost repair
            MapNode39E *leftmost;
            if (fix->_IsNil39 != 0) {
                leftmost = parent;
            } else {
                leftmost = fix;
                MapNode39E *next = fix->_Left0;
                while (next->_IsNil39 == 0) {
                    leftmost = next;
                    next = leftmost->_Left0;
                }
            }
            head->_Left0 = leftmost;
        }
        if (head->_Right8 == erased) {                         // rightmost repair
            head->_Right8 =
                fix->_IsNil39 != 0 ? parent : tree_max_39(fix); // 0x008894E0
        }
    }

    if (erased->_Color38 == 1) {                               // erased was black
        MapNode39E *x = fix;                                  // edi
        while (x != tree->_Head4->_Parent4 && x->_Color38 == 1) {
            MapNode39E *sibling;
            if (x == parent->_Left0) {
                sibling = parent->_Right8;
                if (sibling->_Color38 == 0) {                  // red sibling
                    sibling->_Color38 = 1;
                    parent->_Color38 = 0;
                    tree_rotate_left_39(parent);              // 0x00889420
                    sibling = parent->_Right8;
                }
                if (sibling->_IsNil39 == 0) {
                    if (sibling->_Left0->_Color38 == 1 &&
                        sibling->_Right8->_Color38 == 1) {
                        sibling->_Color38 = 0;
                    } else {
                        if (sibling->_Right8->_Color38 == 1) {
                            sibling->_Left0->_Color38 = 1;
                            sibling->_Color38 = 0;
                            tree_rotate_right_39(sibling);     // 0x00889480
                            sibling = parent->_Right8;
                        }
                        sibling->_Color38 = parent->_Color38;
                        parent->_Color38 = 1;
                        sibling->_Right8->_Color38 = 1;
                        tree_rotate_left_39(parent);
                        break;
                    }
                }
            } else {
                sibling = parent->_Left0;
                if (sibling->_Color38 == 0) {                  // red sibling
                    sibling->_Color38 = 1;
                    parent->_Color38 = 0;
                    tree_rotate_right_39(parent);              // 0x00889480
                    sibling = parent->_Left0;
                }
                if (sibling->_IsNil39 == 0) {
                    if (sibling->_Right8->_Color38 == 1 &&
                        sibling->_Left0->_Color38 == 1) {
                        sibling->_Color38 = 0;
                    } else {
                        if (sibling->_Left0->_Color38 == 1) {
                            sibling->_Right8->_Color38 = 1;
                            sibling->_Color38 = 0;
                            tree_rotate_left_39(sibling);      // 0x00889420
                            sibling = parent->_Left0;
                        }
                        sibling->_Color38 = parent->_Color38;
                        parent->_Color38 = 1;
                        sibling->_Left0->_Color38 = 1;
                        tree_rotate_right_39(parent);
                        break;
                    }
                }
            }
            x = parent;
            parent = x->_Parent4;
        }
        x->_Color38 = 1;
    }

    --g_liveBlockCount;                                       // 0x00EAF02C
    g_opDelete(erased);                                       // 0x00943480
    if (tree->_Size8 != 0)                                     // +0x08
        --tree->_Size8;
    *out = position;
}
// ---------------------------------------------------------------------------
// The same _Tree::erase algorithm for the node with colour at +0x18 and nil
// at +0x19.  Read from its own lift: leftmost repair inlined, rightmost repair
// through the max-node helper 0x0088F720, rotations 0x0088F660 (left) and
// 0x0088F6C0 (right), successor helper 0x0088F2A0.
// @lift 0088C330
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 33
// @indirect 1
void tree_erase_19(TreeObject19E *tree, MapNode19E **out,
                   MapNode19E *position)
{
    if (position->_IsNil19 != 0)                              // +0x19
        throw_out_of_range(g_invalidIteratorMessage);         // 0x008B2C13, 0x0099C78C

    MapNode19E *erased = position;                           // ebx, [ebp-4]
    tree_increment_19(&position);                            // 0x0088F2A0

    MapNode19E *fix;
    MapNode19E *parent = 0;                                  // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil19 == 0) {                      // left child present
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil19 == 0) {              // right child present
        fix = erased->_Left0;
    } else {
        // two children: position is now the successor
        fix = position->_Right8;
        if (position != erased) {
            erased->_Left0->_Parent4 = position;
            position->_Left0 = erased->_Left0;
            if (position == erased->_Right8) {
                parent = position;
            } else {
                parent = position->_Parent4;
                if (position->_Right8->_IsNil19 == 0)
                    position->_Right8->_Parent4 = parent;
                parent->_Left0 = position->_Right8;
                position->_Right8 = erased->_Right8;
                erased->_Right8->_Parent4 = position;
            }
            MapNode19E *head = tree->_Head4;                  // +0x04
            if (head->_Parent4 == erased)
                head->_Parent4 = position;
            else if (erased->_Parent4->_Left0 == erased)
                erased->_Parent4->_Left0 = position;
            else
                erased->_Parent4->_Right8 = position;
            position->_Parent4 = erased->_Parent4;
            unsigned char erasedColor = erased->_Color18;
            erased->_Color18 = position->_Color18;
            position->_Color18 = erasedColor;
            spliced = true;
        }
    }
    if (!spliced) {
        parent = erased->_Parent4;
        if (fix->_IsNil19 == 0)
            fix->_Parent4 = parent;
        MapNode19E *head = tree->_Head4;                       // +0x04
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                          // leftmost repair
            MapNode19E *leftmost;
            if (fix->_IsNil19 != 0) {
                leftmost = parent;
            } else {
                leftmost = fix;
                MapNode19E *next = fix->_Left0;
                while (next->_IsNil19 == 0) {
                    leftmost = next;
                    next = leftmost->_Left0;
                }
            }
            head->_Left0 = leftmost;
        }
        if (head->_Right8 == erased) {                         // rightmost repair
            head->_Right8 =
                fix->_IsNil19 != 0 ? parent : tree_max_19(fix); // 0x0088F720
        }
    }

    if (erased->_Color18 == 1) {                               // erased was black
        MapNode19E *x = fix;                                  // edi
        while (x != tree->_Head4->_Parent4 && x->_Color18 == 1) {
            MapNode19E *sibling;
            if (x == parent->_Left0) {
                sibling = parent->_Right8;
                if (sibling->_Color18 == 0) {                  // red sibling
                    sibling->_Color18 = 1;
                    parent->_Color18 = 0;
                    tree_rotate_left_19(parent);              // 0x0088F660
                    sibling = parent->_Right8;
                }
                if (sibling->_IsNil19 == 0) {
                    if (sibling->_Left0->_Color18 == 1 &&
                        sibling->_Right8->_Color18 == 1) {
                        sibling->_Color18 = 0;
                    } else {
                        if (sibling->_Right8->_Color18 == 1) {
                            sibling->_Left0->_Color18 = 1;
                            sibling->_Color18 = 0;
                            tree_rotate_right_19(sibling);     // 0x0088F6C0
                            sibling = parent->_Right8;
                        }
                        sibling->_Color18 = parent->_Color18;
                        parent->_Color18 = 1;
                        sibling->_Right8->_Color18 = 1;
                        tree_rotate_left_19(parent);
                        break;
                    }
                }
            } else {
                sibling = parent->_Left0;
                if (sibling->_Color18 == 0) {                  // red sibling
                    sibling->_Color18 = 1;
                    parent->_Color18 = 0;
                    tree_rotate_right_19(parent);              // 0x0088F6C0
                    sibling = parent->_Left0;
                }
                if (sibling->_IsNil19 == 0) {
                    if (sibling->_Right8->_Color18 == 1 &&
                        sibling->_Left0->_Color18 == 1) {
                        sibling->_Color18 = 0;
                    } else {
                        if (sibling->_Left0->_Color18 == 1) {
                            sibling->_Right8->_Color18 = 1;
                            sibling->_Color18 = 0;
                            tree_rotate_left_19(sibling);      // 0x0088F660
                            sibling = parent->_Left0;
                        }
                        sibling->_Color18 = parent->_Color18;
                        parent->_Color18 = 1;
                        sibling->_Left0->_Color18 = 1;
                        tree_rotate_right_19(parent);
                        break;
                    }
                }
            }
            x = parent;
            parent = x->_Parent4;
        }
        x->_Color18 = 1;
    }

    --g_liveBlockCount;                                       // 0x00EAF02C
    g_opDelete(erased);                                       // 0x00943480
    if (tree->_Size8 != 0)                                     // +0x08
        --tree->_Size8;
    *out = position;
}
// ---------------------------------------------------------------------------
// The same _Tree::erase algorithm for the node with colour at +0x14 and nil
// at +0x15.  Read from its own lift: leftmost repair inlined, rightmost repair
// through the max-node helper 0x00485D70, rotations 0x00485D10 (left) and
// 0x00891890 (right), successor helper 0x00485CC0.
// @lift 00891620
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 33
// @indirect 1
void tree_erase_15(TreeObject15E *tree, MapNode15E **out,
                   MapNode15E *position)
{
    if (position->_IsNil15 != 0)                              // +0x15
        throw_out_of_range(g_invalidIteratorMessage);         // 0x008B2C13, 0x0099C78C

    MapNode15E *erased = position;                           // ebx, [ebp-4]
    tree_increment_15(&position);                            // 0x00485CC0

    MapNode15E *fix;
    MapNode15E *parent = 0;                                  // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil15 == 0) {                      // left child present
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil15 == 0) {              // right child present
        fix = erased->_Left0;
    } else {
        // two children: position is now the successor
        fix = position->_Right8;
        if (position != erased) {
            erased->_Left0->_Parent4 = position;
            position->_Left0 = erased->_Left0;
            if (position == erased->_Right8) {
                parent = position;
            } else {
                parent = position->_Parent4;
                if (position->_Right8->_IsNil15 == 0)
                    position->_Right8->_Parent4 = parent;
                parent->_Left0 = position->_Right8;
                position->_Right8 = erased->_Right8;
                erased->_Right8->_Parent4 = position;
            }
            MapNode15E *head = tree->_Head4;                  // +0x04
            if (head->_Parent4 == erased)
                head->_Parent4 = position;
            else if (erased->_Parent4->_Left0 == erased)
                erased->_Parent4->_Left0 = position;
            else
                erased->_Parent4->_Right8 = position;
            position->_Parent4 = erased->_Parent4;
            unsigned char erasedColor = erased->_Color14;
            erased->_Color14 = position->_Color14;
            position->_Color14 = erasedColor;
            spliced = true;
        }
    }
    if (!spliced) {
        parent = erased->_Parent4;
        if (fix->_IsNil15 == 0)
            fix->_Parent4 = parent;
        MapNode15E *head = tree->_Head4;                       // +0x04
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                          // leftmost repair
            MapNode15E *leftmost;
            if (fix->_IsNil15 != 0) {
                leftmost = parent;
            } else {
                leftmost = fix;
                MapNode15E *next = fix->_Left0;
                while (next->_IsNil15 == 0) {
                    leftmost = next;
                    next = leftmost->_Left0;
                }
            }
            head->_Left0 = leftmost;
        }
        if (head->_Right8 == erased) {                         // rightmost repair
            head->_Right8 =
                fix->_IsNil15 != 0 ? parent : tree_max_15(fix); // 0x00485D70
        }
    }

    if (erased->_Color14 == 1) {                               // erased was black
        MapNode15E *x = fix;                                  // edi
        while (x != tree->_Head4->_Parent4 && x->_Color14 == 1) {
            MapNode15E *sibling;
            if (x == parent->_Left0) {
                sibling = parent->_Right8;
                if (sibling->_Color14 == 0) {                  // red sibling
                    sibling->_Color14 = 1;
                    parent->_Color14 = 0;
                    tree_rotate_left_15(parent);              // 0x00485D10
                    sibling = parent->_Right8;
                }
                if (sibling->_IsNil15 == 0) {
                    if (sibling->_Left0->_Color14 == 1 &&
                        sibling->_Right8->_Color14 == 1) {
                        sibling->_Color14 = 0;
                    } else {
                        if (sibling->_Right8->_Color14 == 1) {
                            sibling->_Left0->_Color14 = 1;
                            sibling->_Color14 = 0;
                            tree_rotate_right_15(sibling);     // 0x00891890
                            sibling = parent->_Right8;
                        }
                        sibling->_Color14 = parent->_Color14;
                        parent->_Color14 = 1;
                        sibling->_Right8->_Color14 = 1;
                        tree_rotate_left_15(parent);
                        break;
                    }
                }
            } else {
                sibling = parent->_Left0;
                if (sibling->_Color14 == 0) {                  // red sibling
                    sibling->_Color14 = 1;
                    parent->_Color14 = 0;
                    tree_rotate_right_15(parent);              // 0x00891890
                    sibling = parent->_Left0;
                }
                if (sibling->_IsNil15 == 0) {
                    if (sibling->_Right8->_Color14 == 1 &&
                        sibling->_Left0->_Color14 == 1) {
                        sibling->_Color14 = 0;
                    } else {
                        if (sibling->_Left0->_Color14 == 1) {
                            sibling->_Right8->_Color14 = 1;
                            sibling->_Color14 = 0;
                            tree_rotate_left_15(sibling);      // 0x00485D10
                            sibling = parent->_Left0;
                        }
                        sibling->_Color14 = parent->_Color14;
                        parent->_Color14 = 1;
                        sibling->_Left0->_Color14 = 1;
                        tree_rotate_right_15(parent);
                        break;
                    }
                }
            }
            x = parent;
            parent = x->_Parent4;
        }
        x->_Color14 = 1;
    }

    --g_liveBlockCount;                                       // 0x00EAF02C
    g_opDelete(erased);                                       // 0x00943480
    if (tree->_Size8 != 0)                                     // +0x08
        --tree->_Size8;
    *out = position;
}
// ---------------------------------------------------------------------------
// _Tree insert at a known position for the string-valued node (partition name
// msg_map_set_t_too_long_0084B9E0; called from 0084B730 / 0084B880).  The
// guest receives the tree in edi, the position in eax and (out, flag, value)
// on the stack.
//  - Length check: at 0x6666664 elements the node's key string is destroyed
//    (heap buffer through 0x00943480 when the capacity is not SSO), reset to
//    the empty SSO state (+0x20 = 0xF, +0x1C = 0, one zero byte at +0xC),
//    the node is deleted and 0x008B2BC6 throws the 0x99C7A8 message.
//  - The node is linked under the position (empty tree: head's parent and
//    both extreme pointers; left-ish/right-ish updates the matching extreme).
//  - Rebalance while the parent is red: a red uncle is recoloured and the
//    walk moves to the grandparent; a black uncle rotates (0x0084AA00 left,
//    0x0084AA60 right) with the parent painted black and the grandparent red;
//    the root is painted black at the end.
// @lift 0084B9E0
// @this edi   (the tree is already in edi at entry)
// @class Tree
// @branches 16
// @indirect 2
void *tree_insert_at(Tree *self, TreeNode *position, void *out, int flag,
                     void *value)
{
    TreeNode *node = static_cast<TreeNode *>(value);          // ebx
    TreeNode **outSlot = static_cast<TreeNode **>(out);       // [ebp+8]
    if (self->_Size8 >= 0x6666665u) {                          // +0x08
        if (node->_Capacity20 >= 0x10) {                       // heap key string
            --g_liveBlockCount;                               // 0x00EAF02C
            g_opDelete(node->_BufferC);                       // 0x00943480
        }
        --g_liveBlockCount;
        node->_Capacity20 = 0xF;                               // empty SSO string
        node->_Size1C = 0;
        *reinterpret_cast<char *>(&node->_BufferC) = 0;        // the lift stores one byte
        g_opDelete(node);
        length_error_throw(g_treeTooLongMessage);             // 0x008B2BC6, 0x0099C7A8
    }
    ++self->_Size8;                                           // +0x08
    node->_Parent4 = position;                                // node+0x04
    TreeNode *head = self->_Head4;                            // +0x04
    if (position == head) {
        head->_Parent4 = node;                                // head+0x04
        head->_Ptr0 = node;                                   // head+0x00
        head->_Ptr8 = node;                                   // head+0x08
    } else if (flag != 0) {
        position->_Ptr0 = node;                               // position+0x00
        if (position == self->_Head4->_Ptr0)
            self->_Head4->_Ptr0 = node;
    } else {
        position->_Ptr8 = node;                               // position+0x08
        if (position == self->_Head4->_Ptr8)
            self->_Head4->_Ptr8 = node;
    }

    TreeNode *x = node;                                       // esi
    while (x->_Parent4->_Color34 == 0) {                       // parent is red
        TreeNode *parent = x->_Parent4;
        TreeNode *grand = parent->_Parent4;
        if (parent == grand->_Ptr0) {
            TreeNode *uncle = grand->_Ptr8;
            if (uncle->_Color34 == 0) {                        // red uncle
                parent->_Color34 = 1;
                uncle->_Color34 = 1;
                grand->_Color34 = 0;
                x = grand;
                continue;
            }
            if (x == parent->_Ptr8) {
                x = parent;
                tree_rotate_left_84AA00(x);                   // 0x0084AA00
            }
            x->_Parent4->_Color34 = 1;
            x->_Parent4->_Parent4->_Color34 = 0;
            tree_rotate_right_84AA60(x->_Parent4->_Parent4);   // 0x0084AA60
        } else {
            TreeNode *uncle = grand->_Ptr0;
            if (uncle->_Color34 == 0) {                        // red uncle
                parent->_Color34 = 1;
                uncle->_Color34 = 1;
                grand->_Color34 = 0;
                x = grand;
                continue;
            }
            if (x == parent->_Ptr0) {
                x = parent;
                tree_rotate_right_84AA60(x);                  // 0x0084AA60
            }
            x->_Parent4->_Color34 = 1;
            x->_Parent4->_Parent4->_Color34 = 0;
            // rotate left around the grandparent, inlined in the guest:
            TreeNode *grand2 = x->_Parent4->_Parent4;
            TreeNode *right = grand2->_Ptr8;
            grand2->_Ptr8 = right->_Ptr0;
            if (right->_Ptr0->_IsNil35 == 0)
                right->_Ptr0->_Parent4 = grand2;
            right->_Parent4 = grand2->_Parent4;
            if (grand2 == self->_Head4->_Parent4)
                self->_Head4->_Parent4 = right;
            else if (grand2 == grand2->_Parent4->_Ptr0)
                grand2->_Parent4->_Ptr0 = right;
            else
                grand2->_Parent4->_Ptr8 = right;
            right->_Ptr0 = grand2;
            grand2->_Parent4 = right;
        }
    }
    *outSlot = node;
    self->_Head4->_Parent4->_Color34 = 1;                    // root is black
    return outSlot;
}
// ---------------------------------------------------------------------------
// Popup title software-texture record update (partition name
// msg_popup_title_swtex_back).
//  - The dispatch object at [this+0x148]+0x58 gets vtable slot +0x14 called
//    with (0x5568BAFC, 0) first and with (0x2EBF051B, 1) / (0xCBEF2761, 0) at
//    the end.
//  - Between them a 0x14-byte record {dword, 0.0f, 0.0f, 1.0f, 1.0f} is
//    written: the dword is the texture owner's [this+0x168]->+0x40 plus 0x14,
//    the index comes from vtable slot +0x24 of [[this+0x148]+8]->+0x70
//    (format address 0x9F644C) and the record sits at that object's +0x1C.
// @lift 007F91A0
// @this edi   (moved from ecx in the prologue)
// @class MsgRecordState
// @branches 1
// @indirect 4
void popup_title_texture_record_update(MsgRecordState *self)
{
    Sub148Object *sub = self->_Sub148;                         // +0x148
    sub->_Dispatch58._Vtbl0->_Slot14(&sub->_Dispatch58, 0x5568BAFC, 0);
    TextureOwner *texture = self->_Obj168;                     // +0x168
    std::uint32_t value = texture->_Ptr40 + 0x14;              // +0x40
    RecordSub *recordSub = sub->_Ptr8->_Sub70;                 // +0x08, +0x70
    if (recordSub) {
        std::uint32_t index =
            recordSub->_Vtbl0->_Slot24(recordSub, g_recordFormatMsg); // 0x009F644C
        AvatarRecord14 *record = &recordSub->_Records1C[index]; // +0x1C
        record->_Value0 = value;
        record->_Float4 = 0.0f;
        record->_Float8 = 0.0f;
        record->_FloatC = 1.0f;
        record->_Float10 = 1.0f;
    }
    sub->_Dispatch58._Vtbl0->_Slot14(&sub->_Dispatch58, 0x2EBF051B, 1);
    sub->_Dispatch58._Vtbl0->_Slot14(&sub->_Dispatch58, 0xCBEF2761, 0);
}
    }
}
