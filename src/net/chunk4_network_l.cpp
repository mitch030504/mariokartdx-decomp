// chunk4_network_l - B17-net continuation, chunk 4 (device IOCTL query).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void guest_memset(void *dst, int32_t value, uint32_t count);  // 0x008C6F7E
void *operator_new(uint32_t size);                            // 0x00830CA0
namespace {

// Request/response block the two IOCTL calls share (0x15 bytes).
struct __attribute__((packed)) IoctlRequest {
    uint32_t input;     // +0x0
    uint16_t field_04;  // +0x4
    uint16_t sizeA;     // +0x6 set to 0x200
    uint16_t field_08;  // +0x8
    uint16_t sizeB;     // +0xA set to 9
    uint16_t field_0C;  // +0xC
    uint16_t returned;  // +0xE reported size
    uint32_t field_10;  // +0x10
    uint8_t field_14;   // +0x14
};

}  // namespace
// @lift 008B0870
// @this esi
// @class IoBlock
// @branches 7
// @indirect 3
// @delegatedGlobals 0x00A57ABC
//
// Queries a device with IOCTL 0x220410: a 0x15-byte request (input dword from
// the stack, size fields 0x200 and 9) is sent with the same buffer as output.
// On success (returned size 0x15 and reported size >= 9) it allocates
// size+0xC bytes, zeroes them, stores the input dword and repeats the IOCTL
// with the block as both buffers. The block is returned only when the second
// call reports the same size and the +0xE word equals size. Otherwise the
// block is freed (live-block counter decremented) and null is returned.
// The /GS cookie check is elided.
IoBlock *network__member_008B0870(void *device, uint32_t input)
{
    uint32_t bytesReturned = 0;
    IoctlRequest request;
    request.input = input;
    request.field_04 = 0;
    request.sizeA = 0x200;
    request.field_08 = 0;
    request.sizeB = 9;
    request.field_0C = 0;
    request.field_10 = 0;
    request.field_14 = 0;
    if (g_deviceIoControl(device, 0x220410, &request, 0x15, &request, 0x15,
                          &bytesReturned, nullptr) == 0)
        return nullptr;
    if (bytesReturned != 0x15)
        return nullptr;
    if (request.returned < 9)
        return nullptr;
    uint32_t size = request.returned + 0xC;
    IoBlock *block = static_cast<IoBlock *>(operator_new(size));
    if (block == nullptr)
        return nullptr;
    guest_memset(block, 0, size);
    *reinterpret_cast<uint32_t *>(block) = input;
    block->word_06 = 0x200;
    block->word_0A = static_cast<uint16_t>(size - 0xC);
    if (g_deviceIoControl(device, 0x220410, block, size, block, size,
                          &bytesReturned, nullptr) == 0)
        goto cleanup;
    if (size != bytesReturned)
        goto cleanup;
    if (block->word_0E != size - 0xC)
        goto cleanup;
    return block;
cleanup:
    --g_liveBlockCount;
    g_free(block);
    return nullptr;
}
    }
}
