#pragma once
// clNBGPGNRequestRoom - GN matchmaking "RequestRoom" message family
// (RTTI vtable 0x009ED628). The message record is the vtable object; the
// senders work on a shared state record reached through [owner + 4] and
// through the network-sync object ([0xEC3750] + 4), protected by a mutex.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// The vtable 0x009ED628 record (state word at +4, imported value at +0xC).
class clNBGPGNRequestMessage {
public:
    int ImportRecord(const uint8_t *src, int available);  // 0x006F8500 vtable slot 1
    int ExportRecord(uint8_t *dst, int available);        // 0x006F8530 vtable slot 2

    uint32_t vtable;    // +0x0  vtable 0x009ED628
    uint32_t field_04;  // +0x4  state; RequestRoom transfers require 4
    uint32_t field_0C;  // +0xC  imported signed byte
};
// Shared per-room state, reached as [owner + 4] and [0xEC3750] object + 4.
// The mutex-protected arrays are four groups of four bytes at +0x18.
class clNBGPGNRequestState {
public:
    void SetValue(float value, int index);      // 0x006F9AE0
    bool CheckFlags(int index);                 // 0x006F9C30
    int CountFlags(int index);                  // 0x006F9CD0
    bool PickSlot(uint32_t index, uint8_t flag, uint8_t strict);  // 0x006F9F20 ret 0x10
    void Dispatch(uint32_t value, uint32_t data, uint32_t length);  // 0x006FA160 ret 0xC

    uint32_t field_04;       // +0x4  column used by the dispatcher tail

    uint32_t field_10;       // +0x10 mutex handle
    uint32_t field_14;       // +0x14 value carried by the senders
    uint8_t flags_18[0x10];  // +0x18 four 4-byte slot flag groups (bit0 busy, bit1 kind)
    uint32_t field_28;       // +0x28 last slot index
    float values_2C[4];      // +0x2C per-slot float payload
    uint8_t field_3C[4];     // +0x3C per-slot kind byte
    uint8_t field_40[4];     // +0x40 per-slot acknowledged byte
    uint32_t field_58[4];    // +0x58 per-slot comparison values
};
// Slot / flag helpers over a 16-byte flag base.
int slot_flag_count(int index, uint8_t *base);          // 0x006FB550
int slot_first_free(int index, uint8_t *base);          // 0x006FB580
int slot_acquire(uint8_t *base, int index, int other);  // 0x006FB5E0
int slot_find(uint8_t *base, int index);                // 0x006FB670
int slot_clear(int index, uint8_t *base);              // 0x006FB730 returns the cleared group or -1
// The eight room-request senders. Each locks the state mutex, reads the slot
// index and value, unlocks, queues one frame through 0x006F8210 and touches
// the slot flags.
void SendRoomRequest1(void *owner);  // 0x00717C40
void SendRoomRequest2(void *owner);  // 0x00717E30
void SendRoomRequest3(void *owner);  // 0x00717ED0
void SendRoomRequest4(void *owner);  // 0x00717F80
void SendRoomRequest5(void *owner);  // 0x0071D5E0
void SendRoomRequest6(void *owner);  // 0x0071D660
void SendRoomRequest7(void *owner);  // 0x00717CF0
void SendRoomRequest8(void *owner);  // 0x00717D90
    }
}
