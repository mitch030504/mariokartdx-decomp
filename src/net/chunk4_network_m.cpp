// chunk4_network_m - B17-net continuation, chunk 4 (slot average).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// @lift 008055E0
// @this ecx
// @class NetStatObject
// @branches 21
// @indirect 0
// @delegated 0xD58 0xD5C 0xD60 0xD64 0xD68 0xD6C 0xD70 0xD74 0xD78 0xD7C 0xD80 0xD84 0xD88 0xD8C 0xD90 0xD94 0xD98 0xD9C 0xDA0 0xDA4
//
// Averages the ten slot pairs at +0xD58..+0xDA4: the first non-empty pair
// seeds the sums, every later pair adds both dwords and counts one more. With
// a non-empty count it divides both sums by the count and subtracts half of
// the table dwords at +0x3C/+0x40 (from [g_netStatRoot]), storing the results
// at +0xDA8/+0xDAC and returning &+0xDA8.
uint32_t *network__member_008055E0(NetStatObject *object)
{
    uint32_t table = *static_cast<uint32_t *>(g_netStatRoot);
    uint32_t base = *reinterpret_cast<uint32_t *>(table + 0x3C);
    uint32_t other = *reinterpret_cast<uint32_t *>(table + 0x40);
    NetSlotTable *slots = reinterpret_cast<NetSlotTable *>(object);
    uint32_t sum = 0;
    uint32_t sum2 = 0;
    uint32_t count = 0;
    if (slots->slots[0] != 0 && slots->slots[1] != 0) {
        sum2 = slots->slots[1];
        count = 1;
        sum = slots->slots[0];
    }
    for (int i = 1; i < 10; ++i) {
        uint32_t a = slots->slots[i * 2];
        uint32_t b = slots->slots[i * 2 + 1];
        if (a != 0 && b != 0) {
            sum += a;
            ++count;
            sum2 += b;
        }
    }
    if (static_cast<int32_t>(count) > 0) {
        uint32_t avg = sum / count;
        uint32_t avg2 = sum2 / count;
        uint32_t halfBase = base >> 1;
        uint32_t halfOther = other >> 1;
        object->field_DA8 = avg - halfBase;
        object->field_DAC = avg2 - halfOther;
    }
    return &object->field_DA8;
}
    }
}
