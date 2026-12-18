#pragma once
// clHttpReq - base HTTP request object (1 function in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// 0xA8-byte element copied by the range copier: two sub-objects initialised
// through 0x004047D0 (offsets +0x00 and +0x1C) and a data tail from +0x38.
class clHttpReq {
public:
    // 0x006A0740: copy [src,end) into dest, returns the dest cursor.
    uint8_t *CopyRecords(uint8_t *dest, uint8_t *src, uint8_t *end);
};
    }
}
