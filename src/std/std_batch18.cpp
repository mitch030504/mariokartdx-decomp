// ---------------------------------------------------------------------------
// std_batch18.cpp - continuation B04-std (cont-msg13), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch18.h"
namespace mkdx {
    namespace stdx {
// @lift 007F1400
// @this edi
// @class MapTree
// @branches 15
// @indirect 1
void msg_map_insert_rebalance_7F1400(MapTree *self, MsgTreeNode **result,
                                     unsigned char flag, MsgTreeNode *node,
                                     MsgTreeNode *parent)
{
    if (self->_Size8 >= 0x3C3C3C2) {                           // max_size, +0x08
        g_liveBlockCount -= 1;                                 // 0x00EAF02C
        g_opDelete(node);                                     // 0x00943480
        length_error_throw(g_text99C7A8);                      // 0x008B2BC6, 0x0099C7A8
    }

    self->_Size8 += 1;                                        // +0x08
    node->_Parent4 = parent;                                   // +0x04

    if (parent == (MsgTreeNode *)self->_Root4) {               // header
        ((MsgTreeNode *)self->_Root4)->_Parent4 = node;
        ((MsgTreeNode *)self->_Root4)->_Left0 = node;
        ((MsgTreeNode *)self->_Root4)->_Right8 = node;
    } else if (flag != 0) {
        parent->_Left0 = node;
        if (parent == ((MsgTreeNode *)self->_Root4)->_Left0)
            ((MsgTreeNode *)self->_Root4)->_Left0 = node;
    } else {
        parent->_Right8 = node;
        if (parent == ((MsgTreeNode *)self->_Root4)->_Right8)
            ((MsgTreeNode *)self->_Root4)->_Right8 = node;
    }

    unsigned char black = 1;                                  // bl
    MsgTreeNode *cur = node;                                  // esi
    while (cur->_Parent4->_Color50 == 0) {                     // parent is red
        MsgTreeNode *par = cur->_Parent4;                      // eax
        MsgTreeNode *grand = par->_Parent4;                    // ecx
        if (par == grand->_Left0) {
            MsgTreeNode *uncle = grand->_Right8;
            if (uncle->_Color50 == 0) {
                par->_Color50 = black;
                uncle->_Color50 = black;
                grand->_Color50 = 0;
                cur = grand;
                continue;
            }
            if (cur != par->_Right8) {
                cur = par;
                std_map_helper_007F11B0(cur, self);            // 0x007F11B0
            }
            par = cur->_Parent4;
            par->_Color50 = black;
            grand = par->_Parent4;
            grand->_Color50 = 0;
            std_map_helper_007F1210(par, self);                // 0x007F1210
        } else {
            MsgTreeNode *uncle = grand->_Left0;
            if (uncle->_Color50 == 0) {
                par->_Color50 = black;
                uncle->_Color50 = black;
                grand->_Color50 = 0;
                cur = grand;
                continue;
            }
            if (cur != par->_Left0) {
                cur = par;
                std_map_helper_007F1210(cur, self);            // 0x007F1210
            }
            par = cur->_Parent4;
            par->_Color50 = black;
            grand = par->_Parent4;
            grand->_Color50 = 0;

            // rotate left(grand) - inlined in the lift
            MsgTreeNode *child = grand->_Right8;
            grand->_Right8 = child->_Left0;
            if (child->_Left0->_IsNil51 == 0)
                child->_Left0->_Parent4 = grand;
            child->_Parent4 = grand->_Parent4;
            if (grand == ((MsgTreeNode *)self->_Root4)->_Parent4) {
                ((MsgTreeNode *)self->_Root4)->_Parent4 = child;
            } else {
                MsgTreeNode *up = grand->_Parent4;
                if (grand == up->_Left0)
                    up->_Left0 = child;
                else
                    up->_Right8 = child;
            }
            child->_Left0 = grand;
            grand->_Parent4 = child;
        }
    }

    ((MsgTreeNode *)self->_Root4)->_Parent4->_Color50 = black;
    *result = node;
}
    }
}
