// ---------------------------------------------------------------------------
// file_stream.h - table- and bit-driven CRC/checksum state.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// State shared by the three step functions: `width` bits of CRC, a lookup
// table, the polynomial mask used by the bitwise steps, and a direction flag.
class CrcState {
public:
    void UpdateTable(const u8 *data, u32 count);   // 0x00854FB0 (this in EAX)
    void StepForward(u8 byte);                     // 0x00855070 (this in EAX)
    void StepReverse(u8 byte);                     // 0x00855160 (this in EAX)

    u32 width;                          // +0x00
    u32 *table;                         // +0x04
    u32 poly;                           // +0x08
    u32 crc;                            // +0x0C
    u8 pad10[4];
    u8 reversed;                        // +0x14
};

} // namespace mkdx
