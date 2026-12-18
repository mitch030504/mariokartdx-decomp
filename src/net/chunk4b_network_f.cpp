// chunk4b_network_f - B17-net continuation, second pass over chunk 4.
// Functions: 008CC860, 008D3320 (twin header parsers).
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// @lift 008CC860
// @this ecx
// @class BnsfChunkView
// @branches 5
// @indirect 0
// @extra 0x0 (the source header is stored at offset 0, not measured)
//
// Validates the 'IDSP' header at EAX and an available size of at least 0x40,
// then fills the output view: source header at +0, the first stack argument
// at +4, and the big-endian words of the header at +8/+0xC/+0x10/+0x18/+0x1C/
// +0x64/+0x6C. The declared data size is [+0x6C] * [+0x2C] + [+8]; when the
// available size is smaller the call fails, unless the size word at +0x64 is
// zero (it is then replaced by the +0x2C word). The low three bits of the
// final +0x64 word must be zero. Returns 0 or the HRESULT-style code:
// 0x80000009 bad magic, 0x80000007 short input, 0x8000000B data past the
// buffer, 0x80000008 unaligned size.
uint32_t network__member_008CC860(uint32_t *header, BnsfChunkView *out,
                                  uint32_t arg, uint32_t available)
{
    if (header[0] != 0x50534449u)  // 'IDSP'
        return 0x80000009u;
    if (available < 0x40)
        return 0x80000007u;
    out->field_04 = arg;
    out->header_00 = header;
    out->field_08 = read_be32(header[0x28 / 4]);
    out->field_0C = read_be32(header[0x0C / 4]);
    out->field_10 = read_be32(header[0x10 / 4]);
    out->field_6C = read_be32(header[0x08 / 4]);
    out->field_18 = read_be32(header[0x14 / 4]);
    out->field_1C = read_be32(header[0x18 / 4]);
    uint32_t sizeWord = read_be32(header[0x1C / 4]);
    out->field_64 = sizeWord;
    uint32_t stride = read_be32(header[0x2C / 4]);
    uint32_t total = out->field_6C * stride + out->field_08;
    if (available < total) {
        if (sizeWord != 0)
            goto checkAlign;
        return 0x8000000Bu;
    }
    if (sizeWord == 0)
        out->field_64 = stride;
checkAlign:
    if ((out->field_64 & 7) != 0)
        return 0x80000008u;
    return 0;
}
// @lift 008D3320
// @this ecx
// @class BnsfChunkView
// @branches 5
// @indirect 0
// @extra 0x0 (the source header is stored at offset 0, not measured)
//
// Twin of 0x008CC860 for the 'IVAG' header (Likely a VAG audio header): same
// size checks and same output view, but the final +0x64 word is masked with 0xF
// instead of 7. Returns 0 or the same HRESULT-style error codes.
uint32_t network__member_008D3320(uint32_t *header, BnsfChunkView *out,
                                  uint32_t arg, uint32_t available)
{
    if (header[0] != 0x47415649u)  // 'IVAG'
        return 0x80000009u;
    if (available < 0x40)
        return 0x80000007u;
    out->field_04 = arg;
    out->header_00 = header;
    out->field_08 = read_be32(header[0x28 / 4]);
    out->field_0C = read_be32(header[0x0C / 4]);
    out->field_10 = read_be32(header[0x10 / 4]);
    out->field_6C = read_be32(header[0x08 / 4]);
    out->field_18 = read_be32(header[0x14 / 4]);
    out->field_1C = read_be32(header[0x18 / 4]);
    uint32_t sizeWord = read_be32(header[0x1C / 4]);
    out->field_64 = sizeWord;
    uint32_t stride = read_be32(header[0x2C / 4]);
    uint32_t total = out->field_6C * stride + out->field_08;
    if (available < total) {
        if (sizeWord != 0)
            goto checkAlign;
        return 0x8000000Bu;
    }
    if (sizeWord == 0)
        out->field_64 = stride;
checkAlign:
    if ((out->field_64 & 0xF) != 0)
        return 0x80000008u;
    return 0;
}
    }
}
