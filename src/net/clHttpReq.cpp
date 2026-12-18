// clHttpReq - base HTTP request object.
#include "mkdx/net/clHttpReq.h"
namespace mkdx {
    namespace net {
void sub_004047D0(void *self, void *arg0, int arg1, int arg2);  // externals: 0x004047D0
// @lift 006A0740
// @class clHttpReq
// @branches 2
// @indirect 0
//
// Three inputs arrive in registers, not on the stack: source in EAX, end in
// EBX, dest in EDI, and `this` in ECX (unused). They are modelled as
// parameters. For every 0xA8-byte record from src to end it initialises the
// two embedded sub-objects through sub_004047D0 (at +0x00 and +0x1C, with
// arguments 0 and -1) and copies the 27 dwords from +0x38 to +0xA4 one by one.
// Returns the final dest cursor. The loop condition compares src+0x38 (the
// next record) with end.
uint8_t *clHttpReq::CopyRecords(uint8_t *dest, uint8_t *src, uint8_t *end)
{
    if (src == end)
        return dest;
    uint8_t *s = src;
    uint8_t *d = dest;
    do {
        sub_004047D0(d, s, 0, -1);
        sub_004047D0(d + 0x1C, s + 0x1C, 0, -1);
        for (int i = 0; i < 27; ++i)
            *reinterpret_cast<uint32_t *>(d + 0x38 + i * 4) =
                *reinterpret_cast<uint32_t *>(s + 0x38 + i * 4);
        s += 0xA8;
        d += 0xA8;
    } while (s != end);
    return d;
}
    }
}
