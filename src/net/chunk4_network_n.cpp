// chunk4_network_n - B17-net continuation, chunk 4 (record range sort).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void network__helper_0074F350(NetRecord30 *a, NetRecord30 *b,
                              NetRecord30 *c);  // 0x0074F350 (this chunk)
// @lift 0074EED0
// @branches 1
// @indirect 0
//
// Sorts a range of 0x30-byte records with the three-way sorter 0x0074F350.
// Ranges of up to 0x28 records are one call around the middle. Larger ranges
// take a step of (count+1)/8 records: three overlapping triples are sorted at
// begin, mid and end, then the middle triple. `thisEnd` arrives in EAX,
// `begin` in ECX and `mid` on the stack.
void network__helper_0074EED0(NetRecord30 *thisEnd, NetRecord30 *begin,
                              NetRecord30 *mid)
{
    NetRecord30 *end = thisEnd;
    int32_t count = static_cast<int32_t>(
        (reinterpret_cast<intptr_t>(end) - reinterpret_cast<intptr_t>(begin)) / 0x30);
    if (count <= 0x28) {
        network__helper_0074F350(begin, mid, end);
        return;
    }
    int32_t step = (count + 1) / 8;
    network__helper_0074F350(begin, begin + step, begin + step * 2);
    network__helper_0074F350(mid - step, mid, mid + step);
    NetRecord30 *saved = end - step;
    network__helper_0074F350(end - step * 2, saved, end);
    network__helper_0074F350(begin + step, mid, saved);
}
    }
}
