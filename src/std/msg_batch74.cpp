// ---------------------------------------------------------------------------
// msg_batch74.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch74.h"
namespace mkdx {
    namespace stdx {
// @lift 0074E4D0
// @this edi
// @class TreeObject218
// @branches 15
// @indirect 1
void tree_insert_0074E4D0(TreeObject218 *self, MapNode218 **out,
                          std::uint8_t addLeft, MapNode218 *node,
                          MapNode218 *parentInEax)
{
    MapNode218 *parent = parentInEax;                       // eax on entry (register argument)
    if (self->_Size8 >= 0x7D1195u) {                        // 0074E4D6: jb skips
        --g_liveBlockCount;                                // 0074E4E1
        g_opDelete(node);                                  // 0074E4E8: call [0x943480]
        length_error_throw(g_treeTooLongMessage);          // 0074E4F6: 0x0099C7A8
        // The guest falls through and keeps linking the node.
    }
    MapNode218 *head = self->_Head4;                        // 0074E505
    ++self->_Size8;                                        // 0074E4FE / 0074E4FF
    node->_Parent4 = parent;                                // 0074E502
    if (parent == head) {                                  // 0074E508 / 0074E50A
        head->_Parent4 = node;                             // 0074E50C
        head->_Left0 = node;                               // 0074E512
        head->_Right8 = node;                              // 0074E517
    } else if (addLeft != 0) {                              // 0074E51C / 0074E520
        parent->_Left0 = node;                             // 0074E522
        if (parent == head->_Left0)                        // 0074E527 / 0074E529
            head->_Left0 = node;                           // 0074E52B
    } else {
        parent->_Right8 = node;                            // 0074E52F
        if (parent == head->_Right8)                       // 0074E535 / 0074E538
            head->_Right8 = node;                          // 0074E53A
    }

    MapNode218 *current = node;                             // 0074E549: esi = edx
    MapNode218 *right = 0;                                  // 0074E5F5
    MapNode218 *head2 = 0;                                  // 0074E611
    MapNode218 *grandParent = 0;                            // 0074E61E
    const unsigned char black = 1;                          // 0074E54B: bl = 1
    if (current->_Parent4->_Color218 != 0)                  // 0074E540 / 0074E54D
        goto L_644;

L_553:                                                     // rebalance while the parent is red
{
    MapNode218 *par = current->_Parent4;                    // 0074E553
    MapNode218 *grand = par->_Parent4;                      // 0074E556
    MapNode218 *uncle;
    if (par != grand->_Left0) {                             // 0074E559 / 0074E55B
        uncle = grand->_Left0;                             // 0074E59F
        if (uncle->_Color218 != 0)                          // 0074E5A1 / 0074E5A8
            goto L_5CB;
        goto L_5AA;
    }
    uncle = grand->_Right8;                                // 0074E55D
    if (uncle->_Color218 == 0)                              // 0074E560 / 0074E567
        goto L_5AA;
    if (current != par->_Right8)                           // 0074E569 / 0074E56C
        goto L_578;
    current = par;                                         // 0074E56E
    tree_rotate_left_74DE00(current);                       // 0074E573
L_578:
    par = current->_Parent4;                               // 0074E578
    par->_Color218 = black;                                // 0074E57B
    par = current->_Parent4;                               // 0074E581
    grand = par->_Parent4;                                 // 0074E584
    grand->_Color218 = 0;                                  // 0074E587
    par = current->_Parent4;                               // 0074E58E
    tree_rotate_right_74DE60(par->_Parent4);                // 0074E595
    goto L_631;

L_5AA:
    par->_Color218 = black;                                // 0074E5AA
    uncle->_Color218 = black;                              // 0074E5B0
    par = current->_Parent4;                               // 0074E5B6
    grand = par->_Parent4;                                 // 0074E5B9
    grand->_Color218 = 0;                                  // 0074E5BC
    par = current->_Parent4;                               // 0074E5C3
    current = par->_Parent4;                               // 0074E5C6
    goto L_634;

L_5CB:
    if (current != par->_Left0)                            // 0074E5CB / 0074E5CD
        goto L_5D9;
    current = par;                                         // 0074E5CF
    tree_rotate_right_74DE60(current);                      // 0074E5D4
L_5D9:
    par = current->_Parent4;                               // 0074E5D9
    par->_Color218 = black;                                // 0074E5DC
    par = current->_Parent4;                               // 0074E5E2
    grand = par->_Parent4;                                 // 0074E5E5
    grand->_Color218 = 0;                                  // 0074E5E8
    // 0074E5EF..0074E62E: the rotate-left of the grandparent is inlined here.
    par = current->_Parent4;                               // 0074E5EF
    grand = par->_Parent4;                                 // 0074E5F2
    right = grand->_Right8;                                // 0074E5F5
    grand->_Right8 = right->_Left0;                        // 0074E5F8 / 0074E5FA
    if (right->_Left0->_IsNil219 == 0)                      // 0074E5FD / 0074E606
        right->_Left0->_Parent4 = grand;                    // 0074E608
    right->_Parent4 = grand->_Parent4;                      // 0074E60B / 0074E60E
    head2 = self->_Head4;                                  // 0074E611
    if (grand == head2->_Parent4) {                         // 0074E614 / 0074E617
        head2->_Parent4 = right;                            // 0074E619
    } else {
        grandParent = grand->_Parent4;                     // 0074E61E
        if (grand == grandParent->_Left0)                   // 0074E621 / 0074E623
            grandParent->_Left0 = right;                    // 0074E625
        else
            grandParent->_Right8 = right;                   // 0074E629
    }
    right->_Left0 = grand;                                  // 0074E62C
    grand->_Parent4 = right;                                // 0074E62E
L_631:
    // 0074E631: edx = [ebp+0x10] (the new node).
L_634:
    if (current->_Parent4->_Color218 == 0)                  // 0074E634 / 0074E63E
        goto L_553;
}
L_644:
    {
        MapNode218 *head3 = self->_Head4;                   // 0074E644
        head3->_Parent4->_Color218 = black;                 // 0074E64A (root)
        // 0074E654: the out slot receives edx.  It is the new node on the
        // main path (reloaded at L_631); on the rebalance-loop path edx is
        // not re-established, so the register tracking is uncertain.
        *out = node;
    }
}
    }
}
