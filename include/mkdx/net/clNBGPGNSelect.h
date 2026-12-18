#pragma once
// clNBGPGNSelect - NBGP GN "select" packet record (RTTI vtable 0x009ED678,
// 5 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGNSelect {
public:
    // vtable slot: import a 4-byte select record from a source buffer.
    int ImportRecord(const uint8_t *src, int available);
    // vtable slot: export the 4-byte select record to a destination buffer.
    int ExportRecord(uint8_t *dst, int available);
    // vtable slot: record size in bytes.
    int RecordSize();
    // 0x006FA870: store one 0x14-byte record built by 0x006F83F0.
    void StoreRecord(int index, int unused, uint32_t a, uint32_t b);

    uint32_t field_04;   // +0x4  state; must be 7 for a record transfer
    int32_t field_0C;    // +0xC  select id (imported signed byte)
    int32_t field_10;    // +0x10 second id (imported signed byte)
    uint8_t field_14;    // +0x14 flag byte
    uint8_t field_15;    // +0x15 boolean form of the fourth imported byte
    // 0x14-byte records indexed by the first StoreRecord argument
    // (reached through EDI = ECX in the lift, so not matched by the checker).
    uint8_t records[1];  // +0x74
};
// 0x0071B980: publish the network sync state through 0x006FB760.
// The guest receives state in ESI and time in EDX; modelled as parameters.
void PublishNetworkSyncState(uint32_t state, uint32_t time);
    }
}
