#pragma once
// clNBGPHeader - NBGP packet header object (3 of 4 functions reconstructed;
// 0x00717B70 deferred). RTTI vtables 0x009ED34C / 0x009ED664.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPHeader {
public:
    // 0x006FA910 - plain vtable install, object in EAX.
    void InstallVtable_009ED34C();
    // 0x006FA920 - vtable install plus conditional free; `ret 4`.
    clNBGPHeader *VtableInit(bool freeObject);
    // 0x006F9A20 - match a record against a value and probe the slot objects.
    bool CheckRecord(uint32_t arg1, uint32_t arg8);

    uint32_t vtable;   // +0x0
    uint32_t field_04; // +0x4  index of the current record
    uint32_t field_08; // +0x8  record/slot count
    uint32_t field_10; // +0x10 mutex handle
    uint32_t records[1];  // +0x74 record table, stride 0x14
};
// 0x006F9A20: takes the object at [owner + 4] (passed in ESI).
void clNBGPHeader__helper_006F9A20(void *self);
// 0x00717B70: builds a 0xA4-byte application-info message and hands it to
// 0x006F9A20.
void clNBGPGNAppInfo__build_00717B70(void *owner, uint32_t p1, uint32_t p2,
                                     uint32_t p3, uint32_t p4, uint32_t p5,
                                     uint32_t p6, uint32_t p7, uint32_t p8,
                                     uint32_t p9, const void *p10);
    }
}
