// chunk4_network_g - B17-net continuation, chunk 4 (slot bitmap allocator,
// record-range sorter, block-owner cleanup).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void network__helper_0074F350(NetRecord30 *a, NetRecord30 *b, NetRecord30 *c);  // 0x0074F350 (this chunk)
void vector3_subtract_00410140(float *out, const void *left,
                               const void *right);  // 0x00410140
// @lift 0072EF60
// @this esi
// @class NetSlotAllocator
// @branches 4
// @indirect 0
// @extra 0x70
//
// Slot allocator: returns early when the bitmap word for slot 3 is taken, the
// pool is empty, or the threshold at +0x70 is unordered. It clears the bit of
// slot 1, computes the squared distance of (+0x48) - (owner+0xEE8), and only
// when that exceeds the threshold sets slot 1's bit again.
void network__member_0072EF60(NetSlotAllocator *allocator)
{
    uint32_t word = 3 / allocator->bitmapWords_A8;
    uint32_t bit = 3 % allocator->bitmapWords_A8;
    uint32_t mask = 1u << bit;
    if ((allocator->bitmap_A4[word] & mask) != 0)
        return;
    if (allocator->field_08 == 0)
        return;
    uint32_t slotWord = 1 / allocator->count_68;
    uint32_t slotBit = 1 % allocator->count_68;
    uint32_t slotMask = 1u << slotBit;
    allocator->slots_64[slotWord] &= ~slotMask;
    float threshold = allocator->threshold_70;
    if (ParityEven(FpuCompareAh(0.0f, threshold) & 0x05))
        return;  // jp: threshold not strictly positive (0.0 < threshold required)
    NetResourceOwner *owner = static_cast<NetResourceOwner *>(g_netResourceOwner);
    float delta[3];
    vector3_subtract_00410140(
        delta, reinterpret_cast<const uint8_t *>(allocator) + 0x48,
        reinterpret_cast<const uint8_t *>(owner) + 0xEE8);
    float sum = delta[1] * delta[1] + delta[0] * delta[0] + delta[2] * delta[2];
    if ((FpuCompareAh(sum, threshold) & 0x41) != 0)
        return;  // jne: only sum > threshold continues
    allocator->slots_64[slotWord] |= slotMask;
}
// @lift 007BAA80
// @this esi
// @class NetBlockOwner
// @branches 7
// @indirect 5
// @delegated 0xFFFFFF88
//
// Releases every block owned by the object: the +4 slot, a 6x5 table at
// +0x80 (each dword freed through g_free after being cleared), then the three
// slots +0x104/+0x108/+0x10C. The live-block counter is decremented per free
// and written back before each individual free and once after the table.
void network__member_007BAA80(NetBlockOwner *object)
{
    uint32_t live = g_liveBlockCount;
    if (object->field_04 != 0) {
        --live;
        g_liveBlockCount = live;
        g_free(reinterpret_cast<void *>(object->field_04));
        object->field_04 = 0;
    }
    uint8_t *base = reinterpret_cast<uint8_t *>(object) + 0x80;
    for (int outer = 6; outer != 0; --outer) {
        for (int inner = 5; inner != 0; --inner) {
            *reinterpret_cast<uint32_t *>(base - 0x78) = 0;
            uint32_t value = *reinterpret_cast<uint32_t *>(base);
            if (value != 0) {
                --live;
                g_free(reinterpret_cast<void *>(value));
                *reinterpret_cast<uint32_t *>(base) = 0;
            }
            base += 4;
        }
    }
    g_liveBlockCount = live;
    if (object->field_104 != 0) {
        --live;
        g_liveBlockCount = live;
        g_free(reinterpret_cast<void *>(object->field_104));
        object->field_104 = 0;
    }
    if (object->field_108 != 0) {
        --live;
        g_liveBlockCount = live;
        g_free(reinterpret_cast<void *>(object->field_108));
        object->field_108 = 0;
    }
    if (object->field_10C != 0) {
        --live;
        g_liveBlockCount = live;
        g_free(reinterpret_cast<void *>(object->field_10C));
        object->field_10C = 0;
    }
}
    }
}
