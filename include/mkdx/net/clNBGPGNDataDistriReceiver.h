#pragma once
// clNBGPGNDataDistriReceiver - NBGP GN data-distribution receiver (3 of 4
// functions reconstructed). Five-dword record starting at +0xC, state
// field_04 must be 0xE.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGNDataDistriReceiver {
public:
    int ImportRecord(const void *src, int available);  // 0x006F8EE0
    int ExportRecord(void *dst, int available);        // 0x006F8F30
    void StoreSlot(int index, int unused, uint32_t value);  // 0x006FAD10

    uint32_t field_04;   // +0x4  state; must be 0xE for a transfer
    void *slots[1];      // +0x104 slot pointer table indexed by argument
    uint32_t field_0C;   // +0xC
    uint32_t field_10;   // +0x10
    uint32_t field_14;   // +0x14
    uint32_t field_18;   // +0x18
    uint32_t field_1C;   // +0x1C
};
// 0x006FBD60: queue the record at records+0x800+index*0x14 (index in ECX).
void QueueRecord(int index, void *records);
    }
}
