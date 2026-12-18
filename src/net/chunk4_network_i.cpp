// chunk4_network_i - B17-net continuation, chunk 4 (record equality compare
// and the six-entry table update).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// 0x00943358 MSVCR100!strncmp
extern int (*g_strncmp)(const char *left, const char *right, uint32_t count);
namespace {

template <typename T>
bool Same(const uint8_t *left, const uint8_t *right, int32_t offset)
{
    return *reinterpret_cast<const T *>(left + offset) ==
           *reinterpret_cast<const T *>(right + offset);
}

// Pushes `key` and `flag` through the handler at +0x14 of the object
// referenced by object+0x64; the receiver is object+0x64 itself.
void NotifyKey(Chunk4BigObject *object, uint32_t key, uint32_t flag)
{
    void *slice = &object->field_64;
    void *inner = *reinterpret_cast<void **>(slice);
    void (*handler)(void *, uint32_t, uint32_t) =
        *reinterpret_cast<void (**)(void *, uint32_t, uint32_t)>(
            static_cast<uint8_t *>(inner) + 0x14);
    handler(slice, key, flag);
}

}  // namespace
// @lift 0074E890
// @branches 22
// @indirect 1
//
// Equality comparator for two parallel arrays of 0x30-byte records: compares
// the first 0x11 bytes with strncmp, then every field of the record body up to
// +0x18 (byte, word and dword widths as in the lift), and advances both
// pointers by one record until the left pointer reaches `end`. Returns true
// when every record compared equal.
bool network__member_0074E890(NetRecord30 *left, NetRecord30 *right,
                              NetRecord30 *end)
{
    if (left == end)
        return true;
    uint8_t *l = reinterpret_cast<uint8_t *>(left) + 0x12;
    uint8_t *r = reinterpret_cast<uint8_t *>(right) + 0x12;
    intptr_t delta = reinterpret_cast<uint8_t *>(left) -
                     reinterpret_cast<uint8_t *>(right) - 0x12;
    for (;;) {
        if (g_strncmp(reinterpret_cast<const char *>(r + delta),
                      reinterpret_cast<const char *>(r - 0x12), 0x11) != 0)
            return false;
        {
            bool same = Same<uint8_t>(l, r, -1) && Same<uint8_t>(l, r, 0) &&
                        Same<uint8_t>(l, r, 1) && Same<uint8_t>(l, r, 2) &&
                        Same<uint8_t>(l, r, 3) && Same<uint16_t>(l, r, 4) &&
                        Same<uint8_t>(l, r, 6) && Same<uint8_t>(l, r, 7) &&
                        Same<uint8_t>(l, r, 8) && Same<uint8_t>(l, r, 9) &&
                        Same<uint8_t>(l, r, 0xA) && Same<uint16_t>(l, r, 0xC) &&
                        Same<uint32_t>(l, r, 0xE) && Same<uint16_t>(l, r, 0x12) &&
                        Same<uint8_t>(l, r, 0x14) && Same<uint8_t>(l, r, 0x15) &&
                        Same<uint8_t>(l, r, 0x16) && Same<uint8_t>(l, r, 0x17) &&
                        Same<uint8_t>(l, r, 0x18);
            if (!same)
                return false;
        }
        r += 0x30;
        l += 0x30;
        if (r + delta == reinterpret_cast<uint8_t *>(end))
            return true;
    }
}
// @lift 0077B0E0
// @this ebx
// @class Chunk4BigObject
// @branches 3
// @indirect 3
//
// Six-entry table update: for each index i the entry index is field_2A0 + i;
// entries beyond 0x3B only push flag 1. Otherwise the record at
// [[field_A0]+0x40] + index*5 is filled (entry pointer, 0, 0, 1, 1) after a
// virtual +0x24 lookup on [field_14]+0x70 (when present), then the +0x64
// handler receives the key table value and the flag. A final call passes
// 0xDB8DAA25 and field_2A0.
void network__member_0077B0E0(Chunk4BigObject *object)
{
    for (int i = 0; i < 6; ++i) {
        uint32_t index = object->field_2A0 + static_cast<uint32_t>(i);
        if (static_cast<int32_t>(index) > 0x3B) {
            NotifyKey(object, g_keyTable[i], 1);
            continue;
        }
        void *host = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(object->field_A0) + 0x40);
        uint32_t *entry = reinterpret_cast<uint32_t *>(host) + index * 5;
        void *lookup = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(object->field_14) + 0x70);
        if (lookup != nullptr) {
            void *vtable = *reinterpret_cast<void **>(lookup);
            uint32_t result = reinterpret_cast<uint32_t (*)(void *, uint32_t)>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(vtable) + 0x24))(
                lookup, g_quatTable[i]);
            uint32_t *slot = reinterpret_cast<uint32_t *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(lookup) + 0x1C)) +
                result * 5;
            slot[0] = reinterpret_cast<uint32_t>(entry);
            slot[1] = 0;
            slot[2] = 0;
            slot[3] = 0x3F800000u;  // 1.0f
            slot[4] = 0x3F800000u;  // 1.0f
        }
        NotifyKey(object, g_keyTable[i], 0);
    }
    void *vtable = *reinterpret_cast<void **>(&object->field_64);
    reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vtable) + 0x14))(
        &object->field_64, 0xDB8DAA25, object->field_2A0);
}
    }
}
