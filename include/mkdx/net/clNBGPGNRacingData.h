#pragma once
// clNBGPGNRacingData - NBGP GN race-setting packet record (4 of 5 functions
// reconstructed). 0x48-byte payload at +0xC, state field_04 must be 9.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGNRacingData {
public:
    int ImportRecord(const void *src, int available);  // 0x006F8D30
    int ExportRecord(void *dst, int available);        // 0x006F8D70
    int RecordSize();                                 // 0x006F8DB0

    void StoreSlot(int index, int unused, uint32_t value);  // 0x006FAA40

    uint32_t field_04;   // +0x4  state; must be 9 for a record transfer
    uint8_t payload[0x48];  // +0xC 0x48-byte payload
    void *slots[1];      // +0xC4 slot pointer table indexed by argument
};
// 0x00721250: publish one racing-data frame through 0x006F8210.
void PublishRacingData(const uint32_t *data);
    }
}
