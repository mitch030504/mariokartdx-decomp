// ---------------------------------------------------------------------------
// msg_batch75.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch75.h"
namespace mkdx {
    namespace stdx {
// @lift 008897B0
// @this edi
// @class TreeObject39E
// @branches 15
// @indirect 1
void tree_insert_008897B0(TreeObject39E *self, MapNode39E **out,
                          std::uint8_t addLeft, MapNode39E *node,
                          MapNode39E *parentInEax)
{
    MapNode39E *parent = parentInEax;                       // eax on entry (register argument)
    if (self->_Size8 >= 0x5D1745Cu) {                        // 008897B6: jb skips
        --g_liveBlockCount;                                // 008897C1
        g_opDelete(node);                                  // 008897C8: call [0x943480]
        length_error_throw(g_treeTooLongMessage);          // 008897D6: 0x0099C7A8
        // The guest falls through and keeps linking the node.
    }
    MapNode39E *head = self->_Head4;                        // 008897E5
    ++self->_Size8;                                        // 008897DE / 008897DF
    node->_Parent4 = parent;                                // 008897E2
    if (parent == head) {                                  // 008897E8 / 008897EA
        head->_Parent4 = node;                             // 008897EC
        head->_Left0 = node;                               // 008897F2
        head->_Right8 = node;                              // 008897F7
    } else if (addLeft != 0) {                              // 008897FC / 00889800
        parent->_Left0 = node;                             // 00889802
        if (parent == head->_Left0)                        // 00889807 / 00889809
            head->_Left0 = node;                           // 0088980B
    } else {
        parent->_Right8 = node;                            // 0088980F
        if (parent == head->_Right8)                       // 00889815 / 00889818
            head->_Right8 = node;                          // 0088981A
    }

    MapNode39E *current = node;                             // 00889829: esi = edx
    MapNode39E *right = 0;                                  // 008898D5
    MapNode39E *head2 = 0;                                  // 008898F1
    MapNode39E *grandParent = 0;                            // 008898FE
    const unsigned char black = 1;                          // 0088982B: bl = 1
    if (current->_Parent4->_Color38 != 0)                  // 00889820 / 0088982D
        goto L_644;

L_553:                                                     // rebalance while the parent is red
{
    MapNode39E *par = current->_Parent4;                    // 00889833
    MapNode39E *grand = par->_Parent4;                      // 00889836
    MapNode39E *uncle;
    if (par != grand->_Left0) {                             // 00889839 / 0088983B
        uncle = grand->_Left0;                             // 0088987F
        if (uncle->_Color38 != 0)                          // 00889881 / 00889888
            goto L_5CB;
        goto L_5AA;
    }
    uncle = grand->_Right8;                                // 0088983D
    if (uncle->_Color38 == 0)                              // 00889840 / 00889847
        goto L_5AA;
    if (current != par->_Right8)                           // 00889849 / 0088984C
        goto L_578;
    current = par;                                         // 0088984E
    tree_rotate_left_39(current);                       // 00889853
L_578:
    par = current->_Parent4;                               // 00889858
    par->_Color38 = black;                                // 0088985B
    par = current->_Parent4;                               // 00889861
    grand = par->_Parent4;                                 // 00889864
    grand->_Color38 = 0;                                  // 00889867
    par = current->_Parent4;                               // 0088986E
    tree_rotate_right_39(par->_Parent4);                // 00889875
    goto L_631;

L_5AA:
    par->_Color38 = black;                                // 0088988A
    uncle->_Color38 = black;                              // 00889890
    par = current->_Parent4;                               // 00889896
    grand = par->_Parent4;                                 // 00889899
    grand->_Color38 = 0;                                  // 0088989C
    par = current->_Parent4;                               // 008898A3
    current = par->_Parent4;                               // 008898A6
    goto L_634;

L_5CB:
    if (current != par->_Left0)                            // 008898AB / 008898AD
        goto L_5D9;
    current = par;                                         // 008898AF
    tree_rotate_right_39(current);                      // 008898B4
L_5D9:
    par = current->_Parent4;                               // 008898B9
    par->_Color38 = black;                                // 008898BC
    par = current->_Parent4;                               // 008898C2
    grand = par->_Parent4;                                 // 008898C5
    grand->_Color38 = 0;                                  // 008898C8
    // 008898CF..0088990E: the rotate-left of the grandparent is inlined here.
    par = current->_Parent4;                               // 008898CF
    grand = par->_Parent4;                                 // 008898D2
    right = grand->_Right8;                                // 008898D5
    grand->_Right8 = right->_Left0;                        // 008898D8 / 008898DA
    if (right->_Left0->_IsNil39 == 0)                      // 008898DD / 008898E6
        right->_Left0->_Parent4 = grand;                    // 008898E8
    right->_Parent4 = grand->_Parent4;                      // 008898EB / 008898EE
    head2 = self->_Head4;                                  // 008898F1
    if (grand == head2->_Parent4) {                         // 008898F4 / 008898F7
        head2->_Parent4 = right;                            // 008898F9
    } else {
        grandParent = grand->_Parent4;                     // 008898FE
        if (grand == grandParent->_Left0)                   // 00889901 / 00889903
            grandParent->_Left0 = right;                    // 00889905
        else
            grandParent->_Right8 = right;                   // 00889909
    }
    right->_Left0 = grand;                                  // 0088990C
    grand->_Parent4 = right;                                // 0088990E
L_631:
    // 00889911: edx = [ebp+0x10] (the new node).
L_634:
    if (current->_Parent4->_Color38 == 0)                  // 00889914 / 0088991E
        goto L_553;
}
L_644:
    {
        MapNode39E *head3 = self->_Head4;                   // 00889924
        head3->_Parent4->_Color38 = black;                 // 0088992A (root)
        // 00889934: the out slot receives edx.  It is the new node on the
        // main path (reloaded at L_631); on the rebalance-loop path edx is
        // not re-established, so the register tracking is uncertain.
        *out = node;
    }
}
    }
}
