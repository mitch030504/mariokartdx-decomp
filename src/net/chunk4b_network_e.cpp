// chunk4b_network_e - B17-net continuation, second pass over chunk 4.
// Functions: 0074BB70, 0074E6E0.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
void network__helper_0074C7C0(NetVector30 *vector);                 // 0x0074C7C0
void network__helper_0074D060(NetVector30 *vector);                 // 0x0074D060 (vector in ESI)
void network__helper_0074E6E0(NetVector30 *vector, SortRecord *position,
                              SortRecord *first, SortRecord *last);  // 0x0074E6E0
void asset_recordranking_02d_01d_02d__0074BF10(uint32_t ten, void *self,
                                               SortRecord *begin, uint32_t a10,
                                               uint32_t a14, uint32_t a18,
                                               uint32_t a1C);        // 0x0074BF10 (ten in ECX, self in EDX)
uint8_t asset_recordranking_02d_01d_02d__0074BC90(SortRecord *begin,
                                                  uint32_t a10, uint32_t a14,
                                                  uint32_t a18, uint32_t a1C,
                                                  void *self);       // 0x0074BC90
SortRecord *get_field_0x8_0074E000(NetVector30 *vector);            // 0x0074E000
SortRecord *bad_alloc__vtable_init_0074E040(SortRecord *oldBegin);  // 0x0074E040 (old begin in ECX)
void alias_of_addr_taken_0074E830_0074E84C();                        // 0x0074E84C shared tail
void alias_of_addr_taken_0074E830_0074E87A();                        // 0x0074E87A shared tail
void mem_copy_0074F210(void *dst, void *src, void *count);          // 0x0074F210 (dst in EDX)
void length_error__vtable_init_008B2BC6(const char *message);       // 0x008B2BC6
// @lift 0074BB70
// @branches 3
// @indirect 1
// @delegatedGlobals 0x00908A08 0x00A57ABC
//
// Rebuilds the ten-entry match record vector owned by this (EDI) and fills it.
// The vector is clamped to ten entries by 0x74D060, every record gets its
// default field set (a -1 dword at +0x20), then the range described by
// [ebp+8]/[esp+0xC] is appended by 0x74E6E0 with the vector's end as insert
// position. After the vector helper 0x74C7C0, 0x74BC90 finalises the records
// and its low byte is returned; the vector buffer is freed under the live
// block counter. SEH is compiler scaffolding (elided).
uint8_t network__member_0074BB70(void *self, uint32_t a8, uint32_t aC,
                                 uint32_t a10, uint32_t a14, uint32_t a18,
                                 uint32_t a1C)
{
    NetVector30 vector;
    vector.begin_00 = nullptr;
    vector.end_04 = nullptr;
    vector.cap_08 = nullptr;
    network__helper_0074D060(&vector);
    SortRecord *begin = vector.begin_00;
    SortRecord *end = vector.end_04;
    if (begin != end) {
        for (SortRecord *entry = begin; entry != end; ++entry) {
            entry->byte_00 = 0;
            entry->dword_11 = 0;
            entry->byte_15 = 0;
            entry->dword_16 = 0;
            entry->word_1A = 0;
            entry->byte_1C = 0;
            entry->word_1E = 0;
            entry->dword_20 = 0xFFFFFFFFu;
            entry->word_28 = 0;
            entry->byte_2A = 0;
        }
    }
    asset_recordranking_02d_01d_02d__0074BF10(0xA, self, begin, a10, a14, a18,
                                              a1C);
    network__helper_0074E6E0(&vector, end, reinterpret_cast<SortRecord *>(a8),
                              reinterpret_cast<SortRecord *>(a8 + aC * 0x30));
    network__helper_0074C7C0(&vector);
    uint8_t result = asset_recordranking_02d_01d_02d__0074BC90(
        begin, a10, a14, a18, a1C, self);
    if (begin != nullptr) {
        --g_liveBlockCount;
        g_free(begin);
    }
    return result;
}
// @lift 0074E6E0
// @this edi
// @class NetVector30
// @branches 2
// @indirect 1
// @delegatedGlobals 0x008F4ED0 0x0099C72C 0x00A57ABC
// @extra 0x0 (begin is reached without a +0xNN displacement)
//
// Inserts the range [first, last) into the 0x30-byte record vector at the
// position [ebp+8]. Zero elements take the shared tail 0x74E87A; when the
// spare capacity already fits, the shared tail 0x74E84C. Otherwise the vector
// grows through 0x74E000/0x74E040, three 0x74F210 copies move the elements
// around the insert point, the old buffer is freed and the three vector
// pointers are rewritten. A too-large insert raises the length error with the
// message at 0x99C72C. `this` arrives in ECX.
void network__helper_0074E6E0(NetVector30 *vector, SortRecord *position,
                              SortRecord *first, SortRecord *last)
{
    int32_t incoming =
        (int32_t)(((uintptr_t)last - (uintptr_t)first) / 0x30);
    if (incoming == 0) {
        alias_of_addr_taken_0074E830_0074E87A();
        return;
    }
    int32_t size = (int32_t)(((uintptr_t)vector->end_04 -
                              (uintptr_t)vector->begin_00) / 0x30);
    int32_t spare = 0x5555555 - size;
    if (spare < incoming)
        length_error__vtable_init_008B2BC6((const char *)0x0099C72Cu);
    int32_t newSize = size + incoming;
    int32_t capSlots = (int32_t)(((uintptr_t)vector->cap_08 -
                                  (uintptr_t)vector->begin_00) / 0x30);
    if (capSlots >= newSize) {
        alias_of_addr_taken_0074E830_0074E84C();
        return;
    }
    SortRecord *grownCapacity = get_field_0x8_0074E000(vector);
    SortRecord *base = bad_alloc__vtable_init_0074E040(grownCapacity);
    // The three copies move the elements around the insert point; their
    // parameter roles are taken from the lift, not established further.
    mem_copy_0074F210(vector->begin_00, position, last);
    mem_copy_0074F210(first, last, last);
    mem_copy_0074F210(position, vector->end_04, last);
    int32_t extra = (int32_t)(((uintptr_t)vector->end_04 -
                               (uintptr_t)vector->begin_00) / 0x30);
    SortRecord *oldBegin = vector->begin_00;
    newSize += extra;
    if (oldBegin != nullptr) {
        --g_liveBlockCount;
        g_free(oldBegin);
    }
    vector->begin_00 = base;
    vector->end_04 = reinterpret_cast<SortRecord *>(
        (uintptr_t)base + 0x30 * newSize);
    vector->cap_08 = reinterpret_cast<SortRecord *>(
        (uintptr_t)base + 0x30 * (int32_t)(uintptr_t)grownCapacity);
}
    }
}
