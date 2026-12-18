#pragma once
// clNBGPSyncClock - sync clock record (5 of 6 functions reconstructed;
// 0x006FAE60 deferred). Four dwords at +0x10, state field_04 must be 0x10.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPSyncClock {
public:
    int ImportTime(const void *src, int available);  // 0x006F8AF0
    int ExportTime(void *dst, int available);        // 0x006F8B40
    int TimeSize();                                 // 0x006F8B90
    void InitObject();                              // 0x006FB080 (object in EAX)

    uint32_t vtable;   // +0x0
    uint32_t field_04; // +0x4  state; must be 0x10 for a transfer
    uint32_t field_08; // +0x8
    uint32_t field_10; // +0x10 time dword 0
    uint32_t field_14; // +0x14 time dword 1
    uint32_t field_18; // +0x18 time dword 2
    uint32_t field_1C; // +0x1C time dword 3
    uint8_t byte_18;   // +0x18 (overlaps field_18's low byte in the init path)
    uint16_t word_19;  // +0x19
    uint8_t byte_1B;   // +0x1B
};
// 0x0071CEB0: index of the first ready network slot, or the slot count.
int FindReadySlot();
    }
}
