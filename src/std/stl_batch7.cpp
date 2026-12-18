// ---------------------------------------------------------------------------
// stl_batch7.cpp - stl functions of the cont-msg10 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Every function is reconstructed from its own lift under
// decomp-batches/B04-std/lift/.  Offsets are guest byte
// offsets; names are CONFIRMED only where the lift shows them, otherwise the
// comment says LIKELY / not established.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/stl_batch7.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Red-black tree insert core (LIKELY _Tree::_Insert).  Links an already
// allocated node under a known position, then rebalances:
//   - when the position is the head sentinel (empty tree) the node becomes
//     root, leftmost and rightmost;
//   - a left-ish insert also updates the leftmost pointer when the position
//     was leftmost, a right-ish insert the rightmost pointer;
//   - the rebalance loop runs while the parent is red (colour 0): a red uncle
//     is recoloured (parent/uncle black, grandparent red) and the walk moves
//     to the grandparent; a black uncle triggers the zig-zag/zig-zig
//     rotations (0x88F660 left, 0x88F6C0 right) with the parent painted black
//     and the grandparent red;
//   - the root is painted black at the end.
// The guest passes the position in eax and returns the out slot address;
// callers only read the slot, so the node is returned here.
// @lift 0088F940
// @this edi   (the tree: ecx is moved to edi in the prologue)
// @class MapObject19
// @branches 15
// @indirect 1
MapNode19 *tree_link_and_rebalance(MapObject19 *tree, MapNode19 *position,
                            MapNode19 **out, std::uint32_t leftish,
                            MapNode19 *node)
{
    if (tree->_Size8 >= 0x15555554u) {                        // +0x08
        helper_8869C0(node->_Reserved10);                     // 0x008869C0 on node+0x10
        --g_liveBlockCount;                                  // 0x00EAF02C
        g_opDelete(node);                                    // 0x00943480
        length_error_throw(g_treeTooLongMessage);             // 0x008B2BC6, 0x0099C7A8
    }
    ++tree->_Size8;                                          // +0x08
    node->_Parent4 = position;                               // node+0x04
    MapNode19 *head = tree->_Head4;                          // +0x04
    if (position == head) {
        head->_Parent4 = node;                               // head+0x04
        head->_Left0 = node;                                 // head+0x00
        head->_Right8 = node;                                // head+0x08
    } else if (leftish) {
        position->_Left0 = node;                             // position+0x00
        if (position == tree->_Head4->_Left0)
            tree->_Head4->_Left0 = node;
    } else {
        position->_Right8 = node;                            // position+0x08
        if (position == tree->_Head4->_Right8)
            tree->_Head4->_Right8 = node;
    }

    const unsigned char black = 1;                           // bl
    MapNode19 *x = node;                                     // esi
    while (x->_Parent4->_Color18 == 0) {                      // parent is red
        MapNode19 *parent = x->_Parent4;                      // eax
        MapNode19 *grand = parent->_Parent4;                  // ecx
        if (parent == grand->_Left0) {
            MapNode19 *uncle = grand->_Right8;                // ecx
            if (uncle->_Color18 == 0) {                       // red uncle
                parent->_Color18 = black;
                uncle->_Color18 = black;
                grand->_Color18 = 0;
                x = grand;
            } else {
                if (x == parent->_Right8) {
                    x = parent;
                    tree_relink_left_19(x, tree);             // 0x0088F660
                }
                x->_Parent4->_Color18 = black;
                x->_Parent4->_Parent4->_Color18 = 0;
                tree_relink_right_19(x->_Parent4->_Parent4, tree); // 0x0088F6C0
            }
        } else {
            MapNode19 *uncle = grand->_Left0;                 // ecx
            if (uncle->_Color18 == 0) {                       // red uncle
                parent->_Color18 = black;
                uncle->_Color18 = black;
                grand->_Color18 = 0;
                x = grand;
            } else {
                if (x == parent->_Left0) {
                    x = parent;
                    tree_relink_right_19(x, tree);            // 0x0088F6C0
                }
                x->_Parent4->_Color18 = black;
                x->_Parent4->_Parent4->_Color18 = 0;
                // rotate left around the grandparent, inlined in the guest:
                MapNode19 *grand2 = x->_Parent4->_Parent4;    // eax
                MapNode19 *right = grand2->_Right8;           // ecx
                grand2->_Right8 = right->_Left0;
                if (!right->_Left0->_IsNil19)
                    right->_Left0->_Parent4 = grand2;
                right->_Parent4 = grand2->_Parent4;
                if (grand2 == tree->_Head4->_Parent4) {
                    tree->_Head4->_Parent4 = right;
                } else if (grand2 == grand2->_Parent4->_Left0) {
                    grand2->_Parent4->_Left0 = right;
                } else {
                    grand2->_Parent4->_Right8 = right;
                }
                right->_Left0 = grand2;
                grand2->_Parent4 = right;
            }
        }
    }
    tree->_Head4->_Parent4->_Color18 = black;                 // root is black
    *out = node;
    return node;
}
// ---------------------------------------------------------------------------
// Avatar record update (partition name msg_state01_avatar_tex).
//  - Three magic keys (0x60F59C05 / 0xF917FA04 / 0x389925C4) are registered
//    in the table at [owner+8]->+0xD4: the +0x20 map is looked up with the key
//    address and the returned slot receives the address of this+0xF0.
//  - The record dword is [this+0xD8]->+0x40 plus 0x3C or 0x190: the element
//    word at [this+0xEC]->0x40 + [this+0xE0]*0x50 is tested and the
//    neg/sbb/and 0xFFFFFFEF idiom yields -0x11, so (x*5 + 0x64)*4 is 0x3C
//    for a zero word and 0x190 otherwise.
//  - Three times: the sub-object at context+0x70 is asked through vtable
//    slot +0x24 for an index (format address argument 0x9F68B0 / 0x9F689C /
//    0x9F6888) and record[index] = {value, 0.0f, 0.0f, 1.0f, 1.0f}.
// @lift 007DC6E0
// @this esi   (the state object; esi is reloaded with the record sub-object at 0x7DC874)
// @class AvatarState
// @branches 6
// @indirect 3
// @delegated 0x0, 0x1C   (record sub-object accesses after esi is reloaded: vtable and records base)
// @extra 0xF0           (lea only: the registered object address)
void avatar_record_update(AvatarState *self)
{
    AvatarOwner *owner = self->_OwnerD0;                       // +0xD0

    if (owner->_Context8->_TableD4) {                          // +0x08, +0xD4
        std::uint32_t key = 0x60F59C05;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &self->_ObjectF0;                                 // +0xF0
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0xF917FA04;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &self->_ObjectF0;
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0x389925C4;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &self->_ObjectF0;
    }

    std::uint32_t value = self->_SourceD8->_Depth40;           // +0xD8, +0x40
    std::int32_t adjust =
        self->_ArrayEC->_Elements40[self->_IndexE0]._Word0 == 0
            ? -0x11 : 0;                                      // neg/sbb/and 0xFFFFFFEF
    std::uint32_t depthOffset =
        static_cast<std::uint32_t>((adjust * 5 + 0x64) * 4);   // 0x3C or 0x190
    value += depthOffset;

    RecordSub *sub = owner->_Context8->_Sub70;                 // +0x70
    if (sub) {
        std::uint32_t index =
            sub->_Vtbl0->_Slot24(sub, g_recordFormatA);        // 0x009F68B0
        AvatarRecord14 *record = &sub->_Records1C[index];            // +0x1C
        record->_Value0 = value;
        record->_Float4 = 0.0f;
        record->_Float8 = 0.0f;
        record->_FloatC = 1.0f;
        record->_Float10 = 1.0f;
    }

    sub = owner->_Context8->_Sub70;
    if (sub) {
        std::uint32_t index =
            sub->_Vtbl0->_Slot24(sub, g_recordFormatB);        // 0x009F689C
        AvatarRecord14 *record = &sub->_Records1C[index];
        record->_Value0 = value;
        record->_Float4 = 0.0f;
        record->_Float8 = 0.0f;
        record->_FloatC = 1.0f;
        record->_Float10 = 1.0f;
    }

    sub = owner->_Context8->_Sub70;
    if (sub) {
        std::uint32_t index =
            sub->_Vtbl0->_Slot24(sub, g_recordFormatC);        // 0x009F6888
        AvatarRecord14 *record = &sub->_Records1C[index];
        record->_Value0 = value;
        record->_Float4 = 0.0f;
        record->_Float8 = 0.0f;
        record->_FloatC = 1.0f;
        record->_Float10 = 1.0f;
    }
}
    }
}
