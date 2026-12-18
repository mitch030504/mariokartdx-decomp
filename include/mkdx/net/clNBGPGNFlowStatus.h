#pragma once
// clNBGPGNFlowStatus - NBGP GN flow-status table (5 functions in this
// group). A count at +0x8 indexes records of 0x14 bytes starting at +0x74;
// each record owns four sub-slot flag bytes at +0x18.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGNFlowStatus;
// 0x14-byte record at clNBGPGNFlowStatus+0x74.
struct FlowRecord {
    uint32_t value_00;  // +0x0  compared against the requested value
    uint8_t pad_04[6];  // +0x4
    uint8_t flag_0A;    // +0xA  result of the slot match
    uint8_t pad_0B[9];  // +0xB
};
class clNBGPGNFlowStatus {
public:
    int ImportId(const uint8_t *src, int available);  // 0x006F84A0
    int ExportId(uint8_t *dst, int available);        // 0x006F84D0
    // 0x006F9D80: mark the record whose slot matches (slotIndex, value).
    static bool AllocSlot(clNBGPGNFlowStatus *self, int slotIndex, uint32_t value);
    // 0x006F9E20: store one frame payload in a record.
    void AddRecord(int index, int unused, uint32_t value);

    uint32_t field_04;  // +0x4  state; must be 3 for an id transfer
    int32_t field_08;   // +0x8  record count
    int32_t field_0C;   // +0xC  id
    uint8_t sub_slot_flags[1];  // +0x18 four flag bytes per record, stride 4
    uint32_t field_44;  // +0x44 pending flag
    uint32_t field_4C;  // +0x4C last matched value
    FlowRecord records[1];  // +0x74 record table, stride 0x14
};
// 0x0071D340: publish the flow state through 0x006FB760 (state in ECX).
void PublishFlowStatus(uint32_t state);
    }
}
