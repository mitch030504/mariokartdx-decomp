// ---------------------------------------------------------------------------
// msg_batch76.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch76.h"
namespace mkdx {
    namespace stdx {
// @lift 008919C0
// @this edi
// @class TreeObject15E
// @branches 15
// @indirect 1
void tree_insert_008919C0(TreeObject15E *self, MapNode15E **out,
                          std::uint8_t addLeft, MapNode15E *node,
                          MapNode15E *parentInEax)
{
    MapNode15E *parent = parentInEax;                       // eax on entry (register argument)
    if (self->_Size8 >= 0x1FFFFFFEu) {                        // 008919C6: jb skips
        --g_liveBlockCount;                                // 008919D1
        g_opDelete(node);                                  // 008919D8: call [0x943480]
        length_error_throw(g_treeTooLongMessage);          // 008919E6: 0x0099C7A8
        // The guest falls through and keeps linking the node.
    }
    MapNode15E *head = self->_Head4;                        // 008919F5
    ++self->_Size8;                                        // 008919EE / 008919EF
    node->_Parent4 = parent;                                // 008919F2
    if (parent == head) {                                  // 008919F8 / 008919FA
        head->_Parent4 = node;                             // 008919FC
        head->_Left0 = node;                               // 00891A02
        head->_Right8 = node;                              // 00891A07
    } else if (addLeft != 0) {                              // 00891A0C / 00891A10
        parent->_Left0 = node;                             // 00891A12
        if (parent == head->_Left0)                        // 00891A17 / 00891A19
            head->_Left0 = node;                           // 00891A1B
    } else {
        parent->_Right8 = node;                            // 00891A1F
        if (parent == head->_Right8)                       // 00891A25 / 00891A28
            head->_Right8 = node;                          // 00891A2A
    }

    MapNode15E *current = node;                             // 00891A39: esi = edx
    MapNode15E *right = 0;                                  // 00891AE5
    MapNode15E *head2 = 0;                                  // 00891B01
    MapNode15E *grandParent = 0;                            // 00891B0E
    const unsigned char black = 1;                          // 00891A3B: bl = 1
    if (current->_Parent4->_Color14 != 0)                  // 00891A30 / 00891A3D
        goto L_644;

L_553:                                                     // rebalance while the parent is red
{
    MapNode15E *par = current->_Parent4;                    // 00891A43
    MapNode15E *grand = par->_Parent4;                      // 00891A46
    MapNode15E *uncle;
    if (par != grand->_Left0) {                             // 00891A49 / 00891A4B
        uncle = grand->_Left0;                             // 00891A8F
        if (uncle->_Color14 != 0)                          // 00891A91 / 00891A98
            goto L_5CB;
        goto L_5AA;
    }
    uncle = grand->_Right8;                                // 00891A4D
    if (uncle->_Color14 == 0)                              // 00891A50 / 00891A57
        goto L_5AA;
    if (current != par->_Right8)                           // 00891A59 / 00891A5C
        goto L_578;
    current = par;                                         // 00891A5E
    tree_rotate_left_15(current);                       // 00891A63
L_578:
    par = current->_Parent4;                               // 00891A68
    par->_Color14 = black;                                // 00891A6B
    par = current->_Parent4;                               // 00891A71
    grand = par->_Parent4;                                 // 00891A74
    grand->_Color14 = 0;                                  // 00891A77
    par = current->_Parent4;                               // 00891A7E
    tree_rotate_right_15(par->_Parent4);                // 00891A85
    goto L_631;

L_5AA:
    par->_Color14 = black;                                // 00891A9A
    uncle->_Color14 = black;                              // 00891AA0
    par = current->_Parent4;                               // 00891AA6
    grand = par->_Parent4;                                 // 00891AA9
    grand->_Color14 = 0;                                  // 00891AAC
    par = current->_Parent4;                               // 00891AB3
    current = par->_Parent4;                               // 00891AB6
    goto L_634;

L_5CB:
    if (current != par->_Left0)                            // 00891ABB / 00891ABD
        goto L_5D9;
    current = par;                                         // 00891ABF
    tree_rotate_right_15(current);                      // 00891AC4
L_5D9:
    par = current->_Parent4;                               // 00891AC9
    par->_Color14 = black;                                // 00891ACC
    par = current->_Parent4;                               // 00891AD2
    grand = par->_Parent4;                                 // 00891AD5
    grand->_Color14 = 0;                                  // 00891AD8
    // 00891ADF..00891B1E: the rotate-left of the grandparent is inlined here.
    par = current->_Parent4;                               // 00891ADF
    grand = par->_Parent4;                                 // 00891AE2
    right = grand->_Right8;                                // 00891AE5
    grand->_Right8 = right->_Left0;                        // 00891AE8 / 00891AEA
    if (right->_Left0->_IsNil15 == 0)                      // 00891AED / 00891AF6
        right->_Left0->_Parent4 = grand;                    // 00891AF8
    right->_Parent4 = grand->_Parent4;                      // 00891AFB / 00891AFE
    head2 = self->_Head4;                                  // 00891B01
    if (grand == head2->_Parent4) {                         // 00891B04 / 00891B07
        head2->_Parent4 = right;                            // 00891B09
    } else {
        grandParent = grand->_Parent4;                     // 00891B0E
        if (grand == grandParent->_Left0)                   // 00891B11 / 00891B13
            grandParent->_Left0 = right;                    // 00891B15
        else
            grandParent->_Right8 = right;                   // 00891B19
    }
    right->_Left0 = grand;                                  // 00891B1C
    grand->_Parent4 = right;                                // 00891B1E
L_631:
    // 00891B21: edx = [ebp+0x10] (the new node).
L_634:
    if (current->_Parent4->_Color14 == 0)                  // 00891B24 / 00891B2E
        goto L_553;
}
L_644:
    {
        MapNode15E *head3 = self->_Head4;                   // 00891B34
        head3->_Parent4->_Color14 = black;                 // 00891B3A (root)
        // 00891B44: the out slot receives edx.  It is the new node on the
        // main path (reloaded at L_631); on the rebalance-loop path edx is
        // not re-established, so the register tracking is uncertain.
        *out = node;
    }
}
    }
}
