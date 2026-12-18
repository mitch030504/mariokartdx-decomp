// chunk4_network_j - B17-net continuation, chunk 4 (VAG header parse and the
// packet writer).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void clNamCamSelectScene__helper_008B02B0(void *self);  // 0x008B02B0
// @lift 008D2710
// @this esi
// @class VagOut
// @branches 9
// @indirect 0
// @extra 0x0
//
// Parses a VAG audio header (magic "VAGp" at +0). Fills the output record:
// source header, caller size, payload start 0x30, the byte-swapped version
// dwords (from +0x10/+0x13 and +0xC/+0xF) and a derived frame size. When the
// loop object is present its two dwords seed the loop range, otherwise the
// 0x10-byte blocks from header+0x30 to header+size are scanned: flag 3 bytes
// raise the loop end, flag 6 bytes the loop start. Returns 0, 0x80000007 for
// a short buffer, 0x80000009 for a bad magic.
int32_t network__member_008D2710(VagHeader *header, VagOut *out,
                                 VagLoop *loop, uint32_t argA, uint32_t argB)
{
    if (header->magic_00 != 0x70474156)
        return static_cast<int32_t>(0x80000009);
    if (argB < 0x30)
        return static_cast<int32_t>(0x80000007);
    out->field_04 = argA;
    out->field_00 = reinterpret_cast<uint32_t>(header);
    out->field_08 = 0x30;
    {
        uint32_t v = header->field_10;
        uint32_t packed = (v << 16) | (v & 0xFF00);
        packed <<= 8;
        packed |= (v >> 8) & 0xFF00;
        packed |= header->byte_13;
        out->field_0C = packed;
    }
    {
        uint32_t v = header->field_0C;
        uint32_t packed = v << 16;
        uint32_t shifted = (v >> 8) & 0xFF00;
        packed |= v & 0xFF00;
        packed <<= 8;
        packed |= shifted;
        packed |= header->byte_0F;
        out->field_10 = ((packed * 7) * 4) >> 4;
    }
    out->field_18 = 0;
    out->field_1C = 0;
    if (loop != nullptr) {
        if (loop->field_0C < loop->field_10) {
            out->field_18 = loop->field_0C;
            out->field_1C = loop->field_10;
            return 0;
        }
    }
    uint8_t *block = reinterpret_cast<uint8_t *>(header) + 0x30;
    uint8_t *end = reinterpret_cast<uint8_t *>(header) + argB;
    uint32_t start = 0;
    uint32_t stop = 0;
    if (block < end) {
        uint32_t progress = 0;
        do {
            uint32_t flag = block[1] & 7;
            if (flag == 3) {
                stop = ((progress + 1) >> 4) - 1;
            } else if (flag == 6) {
                start = progress >> 4;
            }
            block += 0x10;
            progress += 0x1C0;
        } while (block < end);
        if (start < stop) {
            out->field_18 = start;
            out->field_1C = stop;
        }
    }
    return 0;
}
// @lift 008B05F0
// @this esi
// @class NetPacketWriter
// @branches 9
// @indirect 2
// @extra 0x0
//
// Serialises one packet into `out` at `offset` and returns the new offset.
// Byte_01 == 1 writes a 0x1670 header plus two bytes and moves to state 2.
// Bit 0 writes a 0x570 header with up to 0x20 ring-buffer bytes copied one by
// one under mutex_10C (index sign-extended from the low byte of
// word_108 + i). Bit 1 writes a 0x1570 header with either the 0xFF00 marker and
// a call to 0x008B02B0 on the +0x114 subobject, or the two bytes at +0x221 and
// 0x20.
uint32_t network__member_008B05F0(NetPacketWriter *self, uint8_t *out,
                                  uint32_t offset)
{
    if (self->byte_01 == 1) {
        *reinterpret_cast<uint16_t *>(out + offset) = 0x1670;
        out[offset + 2] = self->byte_02;
        out[offset + 3] = self->byte_03;
        self->byte_01 = 2;
        return offset + 4;
    }
    if ((*reinterpret_cast<uint8_t *>(self) & 1) != 0) {
        int32_t count = self->word_104;
        if (count > 0) {
            if (count > 0x20)
                count = 0x20;
            *reinterpret_cast<uint16_t *>(out + offset) = 0x570;
            out[offset + 2] = static_cast<uint8_t>(count);
            offset += 3;
            for (int32_t i = 0; i < count; ++i) {
                g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_10C),
                                      0xFFFFFFFF);
                int32_t index = static_cast<int16_t>(self->word_108) + i;
                index &= 0x800000FF;
                if (index < 0)
                    index = ((index - 1) | 0xFFFFFF00) + 1;
                uint8_t value = reinterpret_cast<uint8_t *>(self)[index + 4];
                g_releaseMutex(reinterpret_cast<void *>(self->mutex_10C));
                out[offset] = value;
                ++offset;
            }
            self->byte_110 = static_cast<uint8_t>(count);
        }
    }
    if ((*reinterpret_cast<uint8_t *>(self) & 2) != 0) {
        *reinterpret_cast<uint16_t *>(out + offset) = 0x1570;
        if (self->byte_220 != 0) {
            *reinterpret_cast<uint16_t *>(out + offset + 2) = 0xFF00;
            clNamCamSelectScene__helper_008B02B0(
                reinterpret_cast<uint8_t *>(self) + 0x114);
            return offset + 4;
        }
        out[offset + 2] = self->byte_221;
        out[offset + 3] = 0x20;
        return offset + 4;
    }
    return offset;
}
    }
}
