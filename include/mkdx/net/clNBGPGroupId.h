#pragma once
// clNBGPGroupId - NBGP group-id holder (RTTI vtable 0x009EDE14, 2 functions
// in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPGroupId {
public:
    // vtable slot 1 (0x009EDE14): import a group id from a buffer.
    int SetGroupIdFromBuffer(const uint8_t *src, int step);
    // vtable slot 2 (0x009EDE14): export the group id to a buffer.
    int StoreGroupIdToBuffer(uint8_t *dst, int step);

    uint32_t field_04;  // +0x4  state; must be 1 for the exchange to happen
    uint32_t group_id;  // +0xC  group id (stored as a sign-extended byte)
};
    }
}
