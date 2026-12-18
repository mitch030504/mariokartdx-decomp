// chunk4b_network_h - B17-net continuation, second pass over chunk 4.
// Functions: 008D3CA0.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// 0x008CC120 reader, declared here with the register convention it uses.
uint32_t riff_chunk_header_read_008CC120(BnsfChunkHeader *header,
                                         uint32_t available,
                                         uint32_t *outMagic,
                                         uint32_t *outField, uintptr_t mode,
                                         uint32_t *outSize);
// @lift 008D3CA0
// @branches 27
// @indirect 0
// @delegatedGlobals 0x00A58964
//
// RIFF/WAVE chunk walker. The output structure is the first stack argument
// (kept in EBP), the RIFF buffer the second (EBX) and the remaining byte count
// arrives in ECX (ESI). When the buffer starts with 'RIFF' the size is
// clamped to the declared RIFF size. Each iteration reads one chunk header
// with 0x008CC120 (the magic goes to a stack slot, the payload size to
// another), dispatches on the chunk id and advances by the aligned chunk
// size:
//   'WAVE' resets the format fields and marks the container,
//   'fmt '  records block align, channels, bit depth and the PCM flag
//           (a 0xFFFE format compares its GUID tail with the PCM GUID),
//   'data'  records the data offset and the block count,
//   'cue '  records the cue table,
//   'smpl'  records the loop start/end when the loop count is one.
// At the end the stream descriptor can clamp the loop fields, and the result
// is 0, 0x80000007 (no data), 0x80000008 (no blocks) or 0x80000009 (not a
// supported WAVE). No frame pointer is used: EBP is an argument.
uint32_t riff_wave_parse_008D3CA0(RiffWaveInfo *out, const uint8_t *data,
                                  uint32_t size, uint32_t arg2, RiffStreamInfo *stream)
{
    uint8_t formatMatched = 0;
    uint8_t pcmFlag = 0;
    if (*reinterpret_cast<const uint32_t *>(data) == 0x46464952u) {  // 'RIFF'
        uint32_t limit = *reinterpret_cast<const uint32_t *>(data + 4) + 8;
        if (size > limit)
            size = limit;
    }
    if (size == 0)
        goto returned;
    do {
        uint32_t magicSlot = 0;
        uint32_t fieldSlot = 0;
        uint32_t sizeSlot = 0;
        uint32_t result = riff_chunk_header_read_008CC120(
            reinterpret_cast<BnsfChunkHeader *>(const_cast<uint8_t *>(data)),
            size, &magicSlot, &fieldSlot,
            reinterpret_cast<uintptr_t>(&magicSlot), &sizeSlot);
        if (result != 0 && result != 0x80000001u)
            goto returned;
        switch (magicSlot) {
        case 0x61746164u: {  // 'data'
            out->dataOffset_08 = (uint32_t)(data - out->buffer_00) + 8;
            uint32_t blocks = fieldSlot / out->blockAlign_14;
            out->blockCount_20 = blocks;
            --blocks;
            if (out->field_2C > blocks)
                out->field_2C = blocks;
            break;
        }
        case 0x20657563u:  // 'cue '
            out->cueOffset_34 = *reinterpret_cast<const uint32_t *>(data + 8);
            out->cueData_38 = (uint32_t)(uintptr_t)(data + 0xC);
            break;
        case 0x20746D66u: {  // 'fmt '
            uint16_t format = *reinterpret_cast<const uint16_t *>(data + 8);
            if (format == 1)
                pcmFlag = 1;
            if (format == 0xFFFEu) {
                const uint8_t *guid = g_pcmSubformatGuid;
                const uint8_t *tail = data + 0x20;
                uint32_t count = 0x10;
                do {
                    if (*reinterpret_cast<const uint32_t *>(guid) !=
                        *reinterpret_cast<const uint32_t *>(tail))
                        goto fmtDone;
                    count -= 4;
                    guid += 4;
                    tail += 4;
                } while (count >= 4);
                formatMatched = 1;
            }
        fmtDone:
            out->field_18 = *reinterpret_cast<const uint32_t *>(data + 0xC);
            out->field_1C = *reinterpret_cast<const uint16_t *>(data + 0xA);
            out->field_24 = *reinterpret_cast<const uint16_t *>(data + 0x16) >> 3;
            out->blockAlign_14 = *reinterpret_cast<const uint16_t *>(data + 0x14);
            break;
        }
        case 0x45564157u:  // 'WAVE'
            out->buffer_00 = (uint32_t)(uintptr_t)data;
            out->field_04 = arg2;
            out->blockCount_20 = 0;
            out->field_1C = 0;
            out->field_18 = 0;
            out->field_28 = 0;
            out->cueOffset_34 = 0;
            out->field_3C = 0;
            out->cueData_38 = 0;
            formatMatched = 1;
            out->field_2C = 0;
            break;
        case 0x6C706D73u: {  // 'smpl'
            uint32_t start = *reinterpret_cast<uint32_t *>(const_cast<uint8_t *>(data) + 0x34);
            uint32_t end = *reinterpret_cast<uint32_t *>(const_cast<uint8_t *>(data) + 0x38);
            if (*reinterpret_cast<uint32_t *>(const_cast<uint8_t *>(data) + 0x24) == 1 &&
                (int32_t)start < (int32_t)end) {
                out->field_28 = start;
                out->field_2C = end;
            }
            break;
        }
        case 0x6C746461u:  // 'adtl'
            out->field_3C = (uint32_t)(uintptr_t)(data + 0xC);
            break;
        default:
            break;
        }
        data += sizeSlot;
        if (size < sizeSlot)
            goto returned;
        size -= sizeSlot;
    } while (size != 0);
returned:
    if (stream != nullptr) {
        uint32_t first = stream->field_0C;
        if (first < stream->field_10) {
            out->field_28 = first;
            uint32_t limit = out->blockCount_20 - 1;
            uint32_t second = stream->field_10;
            out->field_2C = second;
            if (second > limit)
                out->field_2C = limit;
        }
    }
    if (formatMatched == 0 || pcmFlag == 0)
        return 0x80000009u;
    if (out->blockCount_20 == 0)
        return 0x80000008u;
    if (out->dataOffset_08 != 0)
        return 0;
    return 0x80000007u;
}
    }
}
