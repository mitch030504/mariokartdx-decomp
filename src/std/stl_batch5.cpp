// ---------------------------------------------------------------------------
// stl_batch5.cpp - stl slice of the cont-msg8 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/stl_batch5.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Six handler registrations, then three virtual calls.
//  - owner = [this+0xD0].  Before each registration the lift reloads
//    [owner+8] and [context+0xD4]; when the table pointer is non-null it adds
//    0x20 and calls 0x891070 with a magic key (address of a stack slot in edx)
//    and stores one global address into the returned slot.
//  - The keys are 0xE506696D / 0x7CE40F6C / 0xBD6AD0AC -> 0x9BA8E4, then
//    0x3CA4B140 / 0x4B3A63B0 / 0xD09F2FDF -> 0xA062E4.
//  - Finally the sub-object at owner+0x58 is used as `this` for vtable slot 5
//    three times, with (magic, 1) arguments: 0x49726861 / 0x789A72FC /
//    0xDEED7948.
// @lift 007DC510
// @this ecx
// @class TableDispatch
// @branches 6
// @indirect 3
void table_dispatch(TableDispatch *self)
{
    DispatchOwner *owner = self->_OwnerD0;                    // +0xD0

    if (owner->_Context8->_TableD4) {                          // +0x08, +0xD4
        std::uint32_t key = 0xE506696D;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationA_9BA8E4;                           // 0x009BA8E4
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0x7CE40F6C;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationA_9BA8E4;                           // 0x009BA8E4
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0xBD6AD0AC;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationA_9BA8E4;                           // 0x009BA8E4
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0x3CA4B140;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationB_A062E4;                           // 0x00A062E4
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0x4B3A63B0;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationB_A062E4;                           // 0x00A062E4
    }
    if (owner->_Context8->_TableD4) {
        std::uint32_t key = 0xD09F2FDF;
        *std_map_get_or_insert(&owner->_Context8->_TableD4->_Map20, &key) =
            &g_registrationB_A062E4;                           // 0x00A062E4
    }

    HandlerTarget *target = &owner->_Target58;                // +0x58
    target->_Vtbl0->_Slot14(target, 0x49726861, 1);           // vtable +0x14
    target->_Vtbl0->_Slot14(target, 0x789A72FC, 1);
    target->_Vtbl0->_Slot14(target, 0xDEED7948, 1);
}
// ---------------------------------------------------------------------------
// Map/set tree insert.  Walk from the head sentinel's parent, keeping the last
// non-nil node and the last signed key comparison (`left`, [ebp-8]).
//  - left && position is the leftmost node: insert at the front with flag 1.
//  - left && not leftmost: decrement the position iterator (0x889920) first.
//  - if position's key is still smaller than the key: insert with the saved
//    flag.
//  - otherwise the key is a duplicate: destroy it (--0xEAF02C, delete pointer
//    0x943480) and report the old position with flag 0.
// @lift 008896E0
// @this none   (free function: map at [ebp+8], key at [ebp+0xC], result in esi)
// @branches 6
// @indirect 1
InsertResult39 *map_insert_node(MapObject39 *map, Key39 *key,
                                InsertResult39 *out)
{
    MapNode39 *position = map->_Head4;                        // +0x04
    MapNode39 *node = position->_Parent4;                     // +0x04
    unsigned char left = 1;                                   // [ebp-8]
    if (!node->_IsNil39) {                                    // +0x39
        std::int32_t keyValue = static_cast<std::int32_t>(key->_ValueC);
        do {
            left = keyValue <
                   static_cast<std::int32_t>(node->_KeyC) ? 1 : 0; // signed setl
            position = node;
            node = left ? node->_Left0 : node->_Right8;        // +0x00 / +0x08
        } while (!node->_IsNil39);
    }
    MapNode39 *insertPos = position;                          // [ebp-4]
    if (left) {
        if (position == map->_Head4->_Left0) {                 // head+0x00
            MapNode39 **slot = tree_insert(position, &key, 1u, key);
            out->_Node0 = *slot;
            out->_Flag4 = 1;
            return out;
        }
        stl_tree_iterator_decrement(&insertPos);              // 0x00889920
    }
    if (static_cast<std::int32_t>(insertPos->_KeyC) <
        static_cast<std::int32_t>(key->_ValueC)) {             // signed jge skips
        MapNode39 **slot = tree_insert(insertPos, &key, left);
        out->_Node0 = *slot;
        out->_Flag4 = 1;
        return out;
    }
    --g_liveBlockCount;                                       // 0x00EAF02C
    g_opDelete(insertPos);                                    // 0x00943480
    out->_Node0 = insertPos;
    out->_Flag4 = 0;
    return out;
}
// ---------------------------------------------------------------------------
// List node assignment/insert.  The value and count are stored into the first
// node and the old pair is released: when the old count drops to zero the old
// object is released through vtable slot 0 (argument 1) and the count block is
// freed when both its words are zero (--0xEAF02C, delete pointer 0x943480).
// A new node is then obtained (0x88D330; this word = firstNode+0x10 plus the
// value's +0x2C->+0x04 when its +0x28 byte is set; head and first node pushed;
// 8-byte output buffer in esi) after the max-size check (0x15555554),
// spliced in after the head, and the size is incremented.  Finally the new
// count is released the same way.  The SEH frame and cookie are scaffolding
// and are not reproduced.
// @lift 0088CD90
// @this ebx   (the list, from [ebp+8])
// @class ListObject
// @branches 13
// @indirect 4
void list_insert(ListObject *list, ValueObj *value, RefCount *count)
{
    if (count)                                                // [ebp+0x10]
        ++count->_Count0;                                     // +0x00
    RefNode *node = list->_Head4->_Next4;                      // +0x04, +0x04
    RefObject *oldObject = node->_Object8;                     // +0x08
    RefCount *oldCount = node->_CountC;                        // +0x0C
    node->_Object8 = value;
    node->_CountC = count;
    if (oldCount) {
        if (--oldCount->_Count0 == 0) {
            if (oldObject)
                oldObject->_Vtbl0->_Slot0(oldObject, 1);
            if (oldCount->_Count0 == 0 && oldCount->_Field4 == 0) {
                --g_liveBlockCount;                           // 0x00EAF02C
                g_opDelete(oldCount);                         // 0x00943480
            }
        }
    }
    Pair8 pair;
    pair._Word0 = 0;
    pair._Word4 = 0;
    std::uint32_t exp = 0;
    if (value->_Byte28 != 0) {                                 // +0x28
        exp = value->_Ptr2C->_Value4;                          // +0x2C, +0x04
    }
    ListHead *head = list->_Head4;                             // +0x04
    RefNode *first = head->_Next4;                             // +0x04
    RefNode *newNode = helper_88D330(first->_Field10 + exp,    // this in ecx
                                    head, first, &pair);      // 0x0088D330
    if (0x15555554u - list->_Size8 < 1u)                       // +0x08
        length_error_throw(g_listTooLongMessage);              // 0x008B2BC6, 0x0099C778
    ++list->_Size8;
    head->_Next4 = newNode;                                    // [edi+4]
    newNode->_Prev4->_Next0 = newNode;
    if (count) {
        if (--count->_Count0 == 0) {
            if (value)
                value->_Vtbl0->_Slot0(value, 1);
            value = 0;
            if (count->_Count0 == 0 && count->_Field4 == 0) {
                --g_liveBlockCount;                           // 0x00EAF02C
                g_opDelete(count);                            // 0x00943480
            }
        }
    }
}
// ---------------------------------------------------------------------------
// Second counted list insert (same shape as 0088CD90, different list layout:
// head at list+0x10, size at +0x14).  The this word for the allocation is
// firstNode+0x10 plus value->_Ptr34->_Value4, unconditionally.  Max size
// 0xFFFFFFE.
// @lift 0088CEF0
// @this ebx   (the list, from [ebp+8])
// @class ListObject2
// @branches 12
// @indirect 4
void list_insert2(ListObject2 *list, ValueObj2 *value, RefCount *count)
{
    if (count)                                                // [ebp+0x10]
        ++count->_Count0;                                     // +0x00
    RefNode *node = list->_Head10->_Next4;                     // +0x10, +0x04
    RefObject *oldObject = node->_Object8;                     // +0x08
    RefCount *oldCount = node->_CountC;                        // +0x0C
    node->_Object8 = value;
    node->_CountC = count;
    if (oldCount) {
        if (--oldCount->_Count0 == 0) {
            if (oldObject)
                oldObject->_Vtbl0->_Slot0(oldObject, 1);
            if (oldCount->_Count0 == 0 && oldCount->_Field4 == 0) {
                --g_liveBlockCount;                           // 0x00EAF02C
                g_opDelete(oldCount);                         // 0x00943480
            }
        }
    }
    Pair8 pair;
    pair._Word0 = 0;
    pair._Word4 = 0;
    ListHead *head = list->_Head10;                            // +0x10
    RefNode *first = head->_Next4;                             // +0x04
    std::uint32_t exp = value->_Ptr34->_Value4;                // +0x34, +0x04
    RefNode *newNode = helper_88D430(first->_Field10 + exp,    // this in ecx
                                    head, first, &pair);      // 0x0088D430
    if (0xFFFFFFEu - list->_Size14 < 1u)                       // +0x14
        length_error_throw(g_listTooLongMessage);              // 0x008B2BC6, 0x0099C778
    ++list->_Size14;
    head->_Next4 = newNode;                                    // [edi+4]
    newNode->_Prev4->_Next0 = newNode;
    if (count) {
        if (--count->_Count0 == 0) {
            if (value)
                value->_Vtbl0->_Slot0(value, 1);
            value = 0;
            if (count->_Count0 == 0 && count->_Field4 == 0) {
                --g_liveBlockCount;                           // 0x00EAF02C
                g_opDelete(count);                            // 0x00943480
            }
        }
    }
}
    }
}
