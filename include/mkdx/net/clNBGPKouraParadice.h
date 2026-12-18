#pragma once
// clNBGPKouraParadice - NBGP "Koura Paradise" packet object (RTTI vtable
// 0x009ED6F0, 4 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPKouraParadice {
public:
    // vtable slot 1 (0x009ED6F0): import the 0xD4-byte payload from a source.
    int ImportPayload(const void *src, int available);
    // vtable slot 2 (0x009ED6F0): export the payload to a destination.
    int ExportPayload(void *dst, int available);
    // vtable slot 3 (0x009ED6F0): payload size in bytes.
    int PayloadSize();
    // 0x006FB2F0: build a payload via 0x006F83F0 and store it in a slot.
    void ConstructSlot(int index, int unused, uint32_t arg);

    uint32_t vtable;    // +0x0
    uint32_t field_04;  // +0x4  state; must be 0x13 for a payload transfer
    uint8_t payload[0xD4];  // +0xC  0xD4-byte payload block
    void *slots[1];     // +0x140 slot pointer table indexed by the first argument (extent not established)
};
    }
}
