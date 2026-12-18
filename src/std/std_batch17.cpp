// ---------------------------------------------------------------------------
// std_batch17.cpp - continuation B04-std (cont-msg13), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch17.h"
namespace mkdx {
    namespace stdx {
// @lift 00868770
// @this edi
// @class MapTree
// @branches 15
// @indirect 1
void std_map_insert_rebalance_868770(MapTree *self, RBNode **result,
                                     unsigned char flag, RBNode *node,
                                     RBNode *parent)
{
    if (self->_Size8 >= 0x71C71C6) {                           // max_size, +0x08
        shared_ptr_and_string_dtor_00772970((char *)node + 0xC); // 0x00772970
        g_liveBlockCount -= 1;                                 // 0x00EAF02C
        g_opDelete(node);                                     // 0x00943480
        length_error_throw(g_text99C7A8);                      // 0x008B2BC6, 0x0099C7A8
    }

    self->_Size8 += 1;                                        // +0x08
    node->_Parent4 = parent;                                   // +0x04

    if (parent == ((RBNode *)self->_Root4)) {                              // header
        ((RBNode *)self->_Root4)->_Parent4 = node;
        ((RBNode *)self->_Root4)->_Left0 = node;
        ((RBNode *)self->_Root4)->_Right8 = node;
    } else if (flag != 0) {
        parent->_Left0 = node;
        if (parent == ((RBNode *)self->_Root4)->_Left0)
            ((RBNode *)self->_Root4)->_Left0 = node;
    } else {
        parent->_Right8 = node;
        if (parent == ((RBNode *)self->_Root4)->_Right8)
            ((RBNode *)self->_Root4)->_Right8 = node;
    }

    unsigned char black = 1;                                  // bl
    RBNode *cur = node;                                       // esi
    while (cur->_Parent4->_Color30 == 0) {                     // parent is red
        RBNode *par = cur->_Parent4;                          // eax
        RBNode *grand = par->_Parent4;                         // ecx
        if (par == grand->_Left0) {
            RBNode *uncle = grand->_Right8;
            if (uncle->_Color30 == 0) {
                par->_Color30 = black;
                uncle->_Color30 = black;
                grand->_Color30 = 0;
                cur = grand;
                continue;
            }
            if (cur != par->_Right8) {
                cur = par;
                std_map_helper_00772780(cur, self);            // 0x00772780
            }
            par = cur->_Parent4;
            par->_Color30 = black;
            grand = par->_Parent4;
            grand->_Color30 = 0;
            std_map_helper_007727E0(par, self);                // 0x007727E0
        } else {
            RBNode *uncle = grand->_Left0;
            if (uncle->_Color30 == 0) {
                par->_Color30 = black;
                uncle->_Color30 = black;
                grand->_Color30 = 0;
                cur = grand;
                continue;
            }
            if (cur != par->_Left0) {
                cur = par;
                std_map_helper_007727E0(cur, self);            // 0x007727E0
            }
            par = cur->_Parent4;
            par->_Color30 = black;
            grand = par->_Parent4;
            grand->_Color30 = 0;

            // rotate left(grand) - inlined in the lift
            RBNode *child = grand->_Right8;
            grand->_Right8 = child->_Left0;
            if (child->_Left0->_IsNil31 == 0)
                child->_Left0->_Parent4 = grand;
            child->_Parent4 = grand->_Parent4;
            if (grand == ((RBNode *)self->_Root4)->_Parent4) {
                ((RBNode *)self->_Root4)->_Parent4 = child;
            } else {
                RBNode *up = grand->_Parent4;
                if (grand == up->_Left0)
                    up->_Left0 = child;
                else
                    up->_Right8 = child;
            }
            child->_Left0 = grand;
            grand->_Parent4 = child;
        }
    }

    ((RBNode *)self->_Root4)->_Parent4->_Color30 = black;
    *result = node;
}
    }
}
