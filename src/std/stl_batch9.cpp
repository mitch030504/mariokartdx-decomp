// ---------------------------------------------------------------------------
// stl_batch9.cpp - continuation B04-std (cont-msg11), stl group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/stl_batch9.h"
namespace mkdx {
    namespace stdx {
// @lift 0088F2F0
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 38
// @indirect 3
void tree_erase_rc19(TreeObject19Rc *tree, MapNode19Rc **out,
                     MapNode19Rc *position)
{
    if (position->_IsNil19 != 0)
        throw_out_of_range(g_invalidIteratorMessage);        // 0x008B2C13, 0x0099C78C

    MapNode19Rc *erased = position;                          // ebx, [ebp-4]
    tree_increment_19(&position);                            // 0x0088F2A0: position = successor

    MapNode19Rc *fix;
    MapNode19Rc *parent = 0;                                 // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil19 != 0) {                     // left child is nil
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil19 != 0) {             // right child is nil
        fix = erased->_Left0;
    } else {                                                // two children
        fix = position->_Right8;
        spliced = position != erased;
        // NOTE: position is the successor, so with two children it never
        // equals erased in a valid tree; the lift still tests it and would
        // fall into the single-child relink below.  Reproduced, not "fixed".
    }
    if (!spliced) {
        // relink the single child (or the successor's right child)
        parent = erased->_Parent4;
        if (fix->_IsNil19 == 0)
            fix->_Parent4 = parent;
        MapNode19Rc *head = tree->_Head4;                    // +0x04
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                        // leftmost repair
            MapNode19Rc *leftmost;
            if (fix->_IsNil19 != 0) {
                leftmost = parent;
            } else {
                leftmost = fix;
                MapNode19Rc *next = fix->_Left0;
                while (next->_IsNil19 == 0) {
                    leftmost = next;
                    next = leftmost->_Left0;
                }
            }
            head->_Left0 = leftmost;
        }
        if (head->_Right8 == erased) {                       // rightmost repair
            if (fix->_IsNil19 != 0)
                head->_Right8 = parent;
            else
                head->_Right8 = tree_max_19(fix);           // 0x0088F720
        }
    } else {
        // splice the successor into the erased node's place
        erased->_Left0->_Parent4 = position;
        position->_Left0 = erased->_Left0;
        if (position == erased->_Right8) {
            parent = position;
        } else {
            parent = position->_Parent4;
            if (fix->_IsNil19 == 0)
                fix->_Parent4 = parent;
            parent->_Left0 = fix;
            position->_Right8 = erased->_Right8;
            erased->_Right8->_Parent4 = position;
        }
        MapNode19Rc *head = tree->_Head4;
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
    }

    if (erased->_Color18 == 1) {                             // the removed colour was black
        MapNode19Rc *x = fix;                                // edi
        MapNode19Rc *xp = parent;                            // esi
        while (x != tree->_Head4->_Parent4 && x->_Color18 == 1) {
            MapNode19Rc *sibling;
            if (x == xp->_Left0) {
                sibling = xp->_Right8;
                if (sibling->_Color18 == 0) {                // red sibling
                    sibling->_Color18 = 1;
                    xp->_Color18 = 0;
                    tree_rotate_left_19(xp);                // 0x0088F660
                    sibling = xp->_Right8;
                }
                if (sibling->_IsNil19 == 0) {
                    if (sibling->_Left0->_Color18 == 1 &&
                        sibling->_Right8->_Color18 == 1) {
                        sibling->_Color18 = 0;
                    } else {
                        if (sibling->_Right8->_Color18 == 1) {
                            sibling->_Left0->_Color18 = 1;
                            sibling->_Color18 = 0;
                            tree_rotate_right_19(sibling);  // 0x0088F6C0
                            sibling = xp->_Right8;
                        }
                        sibling->_Color18 = xp->_Color18;
                        xp->_Color18 = 1;
                        sibling->_Right8->_Color18 = 1;
                        tree_rotate_left_19(xp);            // 0x0088F660
                        break;
                    }
                }
            } else {
                sibling = xp->_Left0;
                if (sibling->_Color18 == 0) {                // red sibling
                    sibling->_Color18 = 1;
                    xp->_Color18 = 0;
                    tree_rotate_right_19(xp);               // 0x0088F6C0
                    sibling = xp->_Left0;
                }
                if (sibling->_IsNil19 == 0) {
                    if (sibling->_Right8->_Color18 == 1 &&
                        sibling->_Left0->_Color18 == 1) {
                        sibling->_Color18 = 0;
                    } else {
                        if (sibling->_Left0->_Color18 == 1) {
                            sibling->_Right8->_Color18 = 1;
                            sibling->_Color18 = 0;
                            tree_rotate_left_19(sibling);   // 0x0088F660
                            sibling = xp->_Left0;
                        }
                        sibling->_Color18 = xp->_Color18;
                        xp->_Color18 = 1;
                        sibling->_Left0->_Color18 = 1;
                        tree_rotate_right_19(xp);           // 0x0088F6C0
                        break;
                    }
                }
            }
            x = xp;
            xp = xp->_Parent4;
        }
        x->_Color18 = 1;
    }

    // release the value sub-object, then the node
    RcControlBlock *control = erased->_Control14;
    if (control != 0) {
        if (--control->_Uses0 == 0) {
            if (erased->_Value10 != 0) {
                void **vtable = *reinterpret_cast<void ***>(erased->_Value10);
                reinterpret_cast<void (*)(void *, int)>(vtable[0])(erased->_Value10, 1);
            }
            erased->_Value10 = 0;
            control = erased->_Control14;                   // re-read as the lift does
            if (control->_Uses0 == 0 && control->_Weaks4 == 0) {
                --g_liveBlockCount;                         // 0x00EAF02C
                g_opDelete(control);                        // 0x00943480
            }
            erased->_Control14 = 0;
        }
    }
    --g_liveBlockCount;                                     // 0x00EAF02C
    g_opDelete(erased);                                     // 0x00943480
    if (tree->_Size8 > 0)                                    // unsigned jbe
        --tree->_Size8;
    *out = position;
}
// @lift 008940B0
// @this none   (free function: tree at [ebp+8], out at [ebp+0xC], position at [ebp+0x10])
// @branches 33
// @indirect 1
void tree_erase_28(TreeObject28D *tree, MapNode28D **out,
                   MapNode28D *position)
{
    if (position->_IsNil29 != 0)
        throw_out_of_range(g_invalidIteratorMessage);        // 0x008B2C13, 0x0099C78C

    MapNode28D *erased = position;                          // ebx, [ebp-4]
    tree_increment_28(&position);                            // 0x008947F0: position = successor

    MapNode28D *fix;
    MapNode28D *parent = 0;                                 // esi
    bool spliced = false;
    if (erased->_Left0->_IsNil29 != 0) {
        fix = erased->_Right8;
    } else if (erased->_Right8->_IsNil29 != 0) {
        fix = erased->_Left0;
    } else {
        fix = position->_Right8;
        spliced = position != erased;
        // NOTE: the successor of a node with two children is never the node,
        // so the !spliced path below is unreachable in a valid tree; the lift
        // still contains the test.
    }
    if (!spliced) {
        parent = erased->_Parent4;
        if (fix->_IsNil29 == 0)
            fix->_Parent4 = parent;
        MapNode28D *head = tree->_Head4;
        if (head->_Parent4 == erased)
            head->_Parent4 = fix;
        else if (parent->_Left0 == erased)
            parent->_Left0 = fix;
        else
            parent->_Right8 = fix;
        if (head->_Left0 == erased) {                        // leftmost repair
            MapNode28D *leftmost;
            if (fix->_IsNil29 != 0) {
                leftmost = parent;
            } else {
                leftmost = fix;
                MapNode28D *next = fix->_Left0;
                while (next->_IsNil29 == 0) {
                    leftmost = next;
                    next = leftmost->_Left0;
                }
            }
            head->_Left0 = leftmost;
        }
        if (head->_Right8 == erased) {                       // rightmost repair
            if (fix->_IsNil29 != 0)
                head->_Right8 = parent;
            else
                head->_Right8 = tree_max_28(fix);           // 0x00894780
        }
    } else {
        erased->_Left0->_Parent4 = position;
        position->_Left0 = erased->_Left0;
        if (position == erased->_Right8) {
            parent = position;
        } else {
            parent = position->_Parent4;
            if (fix->_IsNil29 == 0)
                fix->_Parent4 = parent;
            parent->_Left0 = fix;
            position->_Right8 = erased->_Right8;
            erased->_Right8->_Parent4 = position;
        }
        MapNode28D *head = tree->_Head4;
        if (head->_Parent4 == erased)
            head->_Parent4 = position;
        else if (erased->_Parent4->_Left0 == erased)
            erased->_Parent4->_Left0 = position;
        else
            erased->_Parent4->_Right8 = position;
        position->_Parent4 = erased->_Parent4;
        unsigned char erasedColor = erased->_Color28;
        erased->_Color28 = position->_Color28;
        position->_Color28 = erasedColor;
    }

    if (erased->_Color28 == 1) {                             // the removed colour was black
        MapNode28D *x = fix;                                // edi
        MapNode28D *xp = parent;                            // esi
        while (x != tree->_Head4->_Parent4 && x->_Color28 == 1) {
            MapNode28D *sibling;
            if (x == xp->_Left0) {
                sibling = xp->_Right8;
                if (sibling->_Color28 == 0) {                // red sibling
                    sibling->_Color28 = 1;
                    xp->_Color28 = 0;
                    tree_rotate_left_28(xp);                // 0x008946C0
                    sibling = xp->_Right8;
                }
                if (sibling->_IsNil29 == 0) {
                    if (sibling->_Left0->_Color28 == 1 &&
                        sibling->_Right8->_Color28 == 1) {
                        sibling->_Color28 = 0;
                    } else {
                        if (sibling->_Right8->_Color28 == 1) {
                            sibling->_Left0->_Color28 = 1;
                            sibling->_Color28 = 0;
                            tree_rotate_right_28(sibling);  // 0x00894720
                            sibling = xp->_Right8;
                        }
                        sibling->_Color28 = xp->_Color28;
                        xp->_Color28 = 1;
                        sibling->_Right8->_Color28 = 1;
                        tree_rotate_left_28(xp);            // 0x008946C0
                        break;
                    }
                }
            } else {
                sibling = xp->_Left0;
                if (sibling->_Color28 == 0) {                // red sibling
                    sibling->_Color28 = 1;
                    xp->_Color28 = 0;
                    tree_rotate_right_28(xp);               // 0x00894720
                    sibling = xp->_Left0;
                }
                if (sibling->_IsNil29 == 0) {
                    if (sibling->_Right8->_Color28 == 1 &&
                        sibling->_Left0->_Color28 == 1) {
                        sibling->_Color28 = 0;
                    } else {
                        if (sibling->_Left0->_Color28 == 1) {
                            sibling->_Right8->_Color28 = 1;
                            sibling->_Color28 = 0;
                            tree_rotate_left_28(sibling);   // 0x008946C0
                            sibling = xp->_Left0;
                        }
                        sibling->_Color28 = xp->_Color28;
                        xp->_Color28 = 1;
                        sibling->_Left0->_Color28 = 1;
                        tree_rotate_right_28(xp);           // 0x00894720
                        break;
                    }
                }
            }
            x = xp;
            xp = xp->_Parent4;
        }
        x->_Color28 = 1;
    }

    // release the key sub-object at +0x10, then the node
    subobject_release(&erased->_Key10);                    // 0x00893A30
    // the lift subtracts ebx, which holds 1 (the black constant) here
    g_liveBlockCount -= 1;                                   // 0x00EAF02C
    g_opDelete(erased);                                     // 0x00943480
    if (tree->_Size8 != 0)
        --tree->_Size8;
    *out = position;
}
    }
}
