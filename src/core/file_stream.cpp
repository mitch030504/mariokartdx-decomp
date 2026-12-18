// file_stream.cpp - see include/mkdx/core/file_stream.h.
#include "mkdx/core/file_stream.h"
namespace mkdx {
// 0x00854FB0 - table-driven CRC over `count` bytes. The direction flag picks
// the reflected (right-shift) or the straight (left-shift) recurrence.
// @lift 00854FB0
// @this eax
// @class CrcState
// @branches 11
// @indirect 0
// @extra 0x00 (the width is read as [eax], with no explicit +0 offset)
void CrcState::UpdateTable(const u8 *data, u32 count)
{
    if (table != nullptr) {                  // +0x04
        if (reversed == 0) {                // +0x14
            if (count == 0)
                return;
            u32 value = crc;                // +0x0C
            int shift = (int)width - 8;      // +0x00
            do {
                u32 index = (u8)(value >> shift);
                value <<= 8;
                index ^= *data++;
                value ^= table[index];
                crc = value;
                --count;
            } while (count != 0);
        } else {
            if (count == 0)
                return;
            u32 value = crc;
            do {
                u32 index = *data++ ^ (u8)value;
                value >>= 8;
                value ^= table[index];
                --count;
                crc = value;
            } while (count != 0);
        }
        return;
    }
    // no table: fall back to the bitwise steps (calls 0x00855070/0x00855160)
    if (reversed == 0) {
        if (count == 0)
            return;
        do {
            StepForward(*data++);
        } while (--count != 0);
        return;
    }
    if (count == 0)
        return;
    do {
        StepReverse(*data++);
    } while (--count != 0);
}
// 0x00855070 - one bitwise forward step: fold the byte in at the top, then
// reduce 8 times against the polynomial mask at +0x08.
// @lift 00855070
// @this eax
// @class CrcState
// @branches 8
// @indirect 0
// @extra 0x00 (the width is read as [eax], with no explicit +0 offset)
void CrcState::StepForward(u8 byte)
{
    int shift = (int)width - 8;              // +0x00
    crc ^= (u32)byte << shift;               // +0x0C
    u32 top = 1u << ((int)width - 1);
    for (int i = 0; i < 8; ++i) {
        bool carry = (crc & top) != 0;
        crc <<= 1;
        if (carry)
            crc ^= poly;                    // +0x08
    }
}
// 0x00855160 - one bitwise reverse step: fold the byte in at the bottom, then
// reduce 8 times against the polynomial mask.
// @lift 00855160
// @this eax
// @class CrcState
// @branches 8
// @indirect 0
// @extra 0x00 (the width is read as [eax], with no explicit +0 offset)
void CrcState::StepReverse(u8 byte)
{
    crc ^= (u32)byte;                       // +0x0C
    for (int i = 0; i < 8; ++i) {
        bool carry = (crc & 1u) != 0;
        crc >>= 1;
        if (carry)
            crc ^= poly;                    // +0x08
    }
}
}
