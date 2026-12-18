#pragma once
// clNBGPSyncFlags - per-slot network sync flags (RTTI vtable 0x009ED6C8,
// 5 functions in this group; 0x00715B64 is a mid-function entry point and is
// not reconstructed).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPSyncFlags {
public:
    int ImportState(const void *src, int available);     // 0x006F8BA0
    int ExportState(void *dst, int available);           // 0x006F8BD0
    void StoreSlot(int index, int unused, uint32_t value);  // 0x006FB0B0
    void UpdateSlots();  // 0x00715B10 (object arrives in EDI)

    uint32_t field_04;   // +0x4  state; must be 0x11 for a transfer
    int32_t field_0C;    // +0xC  state word
    void *table_124[4];  // +0x124 slot pointers
    uint8_t byte_33D;    // +0x33D previous flag snapshot
    uint8_t byte_33E;    // +0x33E current flag
    uint32_t dword_340;  // +0x340 bit 0 mirrored from byte_33D
    uint8_t byte_354[4]; // +0x354 slot-active bytes
};
    }
}
