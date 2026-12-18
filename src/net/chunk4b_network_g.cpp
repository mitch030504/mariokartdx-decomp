// chunk4b_network_g - B17-net continuation, second pass over chunk 4.
// Functions: 00894B20.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
int32_t stl_map_string_key_compare_008947A0(const void *left /*edx*/, const void *right /*ecx*/); // 0x008947A0
void helper_clHttpReq_CommonInfo_00894840(uint32_t *slot);          // 0x00894840 (slot in EAX)
void stl_tree_iterator_increment_008947F0(uint32_t *slot);          // 0x008947F0
void msg_map_set_t_too_long_00894E00(void *key, uint32_t mode,
                                     uint32_t *out, void *context); // 0x00894E00 (out in ESI)
void std_map_string_insert_00894CB0(TreeMap *self, uint32_t *outSlot,
                                    uint32_t *context);         // 0x00894CB0
// @lift 00894B20
// @this edi
// @class TreeMap
// @branches 12
// @indirect 0
//
// Tree lookup/insert. With no root at +0x8 the pair at +0x4 is inserted
// directly. Otherwise the key (first stack argument) is compared with the
// node's key at +0, then with the node pointer itself, then with the successor
// candidates found by 0x894840 / 0x8947F0; every comparison is the helper
// 0x8947A0. On a hit the record is inserted by 0x894E00 with mode 1 or 0 and
// the ESI output pointer is returned; on a miss 0x894CB0 finds the final slot
// and its dword is stored through ESI. The second stack argument is a context
// pointer compared at +0x10.
uint32_t *net__helper_00894B20(TreeMap *self, uint32_t key, uint32_t *context,
                               uint32_t *out)
{
    if (self->field_08 == 0) {
        msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(self->field_04), 1, out,
                             context);
        return out;
    }
    TreeMapNode *node = reinterpret_cast<TreeMapNode *>(self->field_04);
    uint8_t *contextKey = reinterpret_cast<uint8_t *>(context) + 0x10;
    if (key == node->key_00) {
        if (stl_map_string_key_compare_008947A0(contextKey,
                                      reinterpret_cast<uint8_t *>(key) + 0x10) == 0) {
            msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(key), 1, out, context);
            return out;
        }
    } else if (key == (uint32_t)(uintptr_t)node) {
        TreeMapNode *other = reinterpret_cast<TreeMapNode *>(node->next_08);
        if (stl_map_string_key_compare_008947A0(
                reinterpret_cast<uint8_t *>(other) + 0x10,
                reinterpret_cast<uint8_t *>(self)) == 0) {
            msg_map_set_t_too_long_00894E00(other, 0, out, context);
            return out;
        }
    } else {
        if (stl_map_string_key_compare_008947A0(
                reinterpret_cast<uint8_t *>(key) + 0x10,
                reinterpret_cast<uint8_t *>(self)) != 0)
            goto lowerBound;
        uint32_t slot = key;
        helper_clHttpReq_CommonInfo_00894840(&slot);
        if (stl_map_string_key_compare_008947A0(
                reinterpret_cast<uint8_t *>(slot) + 0x10,
                reinterpret_cast<uint8_t *>(context) + 0x10) != 0)
            goto lowerBound;
        {
            uint8_t *record = *reinterpret_cast<uint8_t **>(slot + 8);
            if (record[0x29] != 0) {
                msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(slot), 1, out,
                                     context);
                return out;
            }
        }
        msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(key), 1, out, context);
        return out;
    }
lowerBound:
    if (stl_map_string_key_compare_008947A0(
            reinterpret_cast<uint8_t *>(key) + 0x10,
            reinterpret_cast<uint8_t *>(context) + 0x10) != 0)
        goto miss;
    {
        uint32_t slot = key;
        stl_tree_iterator_increment_008947F0(&slot);
        uint32_t found = slot;
        if (found != self->field_04) {
            if (stl_map_string_key_compare_008947A0(
                    reinterpret_cast<uint8_t *>(found) + 0x10,
                    reinterpret_cast<uint8_t *>(context) + 0x10) != 0)
                goto miss;
            found = slot;
        }
        uint8_t *record = *reinterpret_cast<uint8_t **>(found + 8);
        if (record[0x29] != 0) {
            msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(found), 0, out,
                                 context);
            return out;
        }
    }
    msg_map_set_t_too_long_00894E00(reinterpret_cast<void *>(key), 1, out, context);
    return out;
miss:
    {
        uint32_t slot;
        std_map_string_insert_00894CB0(self, &slot, context);
        *out = slot;
        return out;
    }
}
    }
}
