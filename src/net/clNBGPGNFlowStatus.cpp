// clNBGPGNFlowStatus - NBGP GN flow-status table.
#include "mkdx/net/clNBGPGNFlowStatus.h"
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
void gn_frame_write_006FB760(void *owner);     // externals: 0x006FB760
// @lift 006F84A0
// @this ecx
// @class clNBGPGNFlowStatus
// @branches 2
// @indirect 0
//
// `ret 8` (object + two stack arguments).
//   if (available < 1) return available - 1;
//   if (field_04 != 3) return 0;
//   field_0C = (int8_t)src[0];
//   return 1;
int clNBGPGNFlowStatus::ImportId(const uint8_t *src, int available)
{
    if (available < 1)
        return available - 1;
    if (field_04 != 3)
        return 0;
    field_0C = static_cast<int8_t>(src[0]);
    return 1;
}
// @lift 006F84D0
// @this ecx
// @class clNBGPGNFlowStatus
// @branches 2
// @indirect 0
//
// `ret 8`: the reverse of ImportId, writing the low byte of field_0C.
int clNBGPGNFlowStatus::ExportId(uint8_t *dst, int available)
{
    if (available < 1)
        return available - 1;
    if (field_04 != 3)
        return 0;
    *dst = static_cast<uint8_t>(field_0C);
    return 1;
}
// First k in 0..3 whose flag byte at self+0x18+i+4*k has bit 0 set, or -1.
static int32_t FindFlaggedSlot(clNBGPGNFlowStatus *self, int32_t i)
{
    for (int32_t k = 0; k < 4; ++k)
        if ((self->sub_slot_flags[i + 4 * k] & 1) != 0)
            return k;
    return -1;
}
// @lift 006F9D80
// @branches 13
// @indirect 0
//
// `ret 0xC` (three stack arguments; ECX is not used). self = arg0,
// slotIndex = arg1, value = arg2.
//   found = true;
//   if (self->count <= 0) return found;
//   for (i = 0; i < count; ++i)
//       if (FindFlaggedSlot(self, i) == slotIndex && records[i].value_00 != value)
//           { found = false; break; }
//   for (i = 0; i < count; ++i)
//       if (FindFlaggedSlot(self, i) == slotIndex)
//           records[i].flag_0A = found;
//   return found;
// The two scans walk the record table with a 0x14 stride; the flag scan is
// the same four-byte probe inlined twice.
bool clNBGPGNFlowStatus::AllocSlot(clNBGPGNFlowStatus *self, int slotIndex, uint32_t value)
{
    uint8_t found = 1;
    int32_t count = self->field_08;
    if (count <= 0)
        return found != 0;
    for (int32_t i = 0; i < count; ++i) {
        if (FindFlaggedSlot(self, i) == slotIndex && self->records[i].value_00 != value) {
            found = 0;
            break;
        }
    }
    for (int32_t i = 0; i < count; ++i) {
        if (FindFlaggedSlot(self, i) == slotIndex)
            self->records[i].flag_0A = found;
    }
    return found != 0;
}
// Local frame built by gn_frame_parser_006F83F0; only the fields read back
// by AddRecord are named.
struct GnFlowFrame {
    uint32_t vtable;   // 0x009ED614
    int32_t status;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint32_t payload;
    uint32_t a7;
    uint32_t a8;
};
// @lift 006F9E20
// @this ecx
// @class clNBGPGNFlowStatus
// @branches 7
// @indirect 0
// @extra 0x4 0x18 0x44 0x4C 0x74 0x7E (this is copied to EDI; record base reached through EBX)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments). Builds a local frame (vtable 0x009ED614)
// and fills it from arg2 with gn_frame_parser_006F83F0. When field_04 equals
// owner+0x12170 (owner = [0xEC373C]) and field_44 is not positive, it stores
// the frame payload in records[index].value_00, finds the first flagged
// sub-slot of that record (-1 when index > 3 or none), calls
// AllocSlot(this, slot, payload) and, when that returns true, clears field_44
// and - if index equals field_04 - copies the record value to field_4C.
// When field_04 does not match, the payload is stored in the record
// unconditionally. The SEH registration is compiler scaffolding and is not
// reproduced.
void clNBGPGNFlowStatus::AddRecord(int index, int unused, uint32_t value)
{
    (void)unused;
    GnFlowFrame frame = {0x009ED614, -1, 0, 0, 0, 0, 0, 0, 0};
    gn_frame_parser_006F83F0(value);
    uint32_t payload = frame.payload;
    if (field_04 == *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(g_netSyncOwner) + 0x12170)) {
        if (static_cast<int32_t>(field_44) > 0)
            return;
        FlowRecord *rec = &records[index];
        rec->value_00 = payload;
        int32_t slot = -1;
        if (index <= 3) {
            slot = 0;
            while ((sub_slot_flags[index + 4 * slot] & 1) == 0) {
                ++slot;
                if (slot >= 4) {
                    slot = -1;
                    break;
                }
            }
        }
        if (AllocSlot(this, slot, payload)) {
            field_44 = 0;
            if (index == static_cast<int>(field_04))
                field_4C = rec->value_00;
        }
    } else {
        records[index].value_00 = payload;
    }
}
// @lift 0071D340
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Free function, no stack arguments; the state arrives in ECX (modelled as
// the parameter). When g_netSyncFlag and g_netSyncObject are both non-zero it
// builds a local frame (vtable 0x009ED614, slot field 3), publishes the state
// in g_testModeNetworkState and calls gn_frame_write_006FB760(g_netSyncOwner).
void PublishFlowStatus(uint32_t state)
{
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    GnFlowFrame frame = {0x009ED614, 0, 3, 0, 0, 0, 0, 0, 0};
    (void)frame;
    g_testModeNetworkState = state;
    gn_frame_write_006FB760(g_netSyncOwner);
}
    }
}
