#pragma once
// clNBGPGNDataDistriSender - NBGP GN data-distribution sender (3 of 5
// functions reconstructed). 0x800-byte payload at +0xC, state field_04
// must be 0xD.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGNDataDistriSender {
public:
    int ImportPayload(const void *src, int available);  // 0x006F8E50
    int ExportPayload(void *dst, int available);        // 0x006F8E90
    int PayloadSize();                                 // 0x006F8ED0
    void Dispatch(void *object, void *frame);           // 0x006FC6C0

    uint32_t field_04;      // +0x4  state; must be 0xD for a transfer
    uint8_t payload[0x800]; // +0xC  0x800-byte payload
};
// 0x006FAC40: build a frame from arg2 and dispatch it with arg0.
void StoreSlot(void *object, int unused, uint32_t value);
    }
}
