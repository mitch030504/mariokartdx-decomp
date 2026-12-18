// ---------------------------------------------------------------------------
// msg_batch30.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch30.h"
namespace mkdx {
    namespace stdx {
// @lift 005F9AC0
// @this esi
// @class NetCheckObj
// @branches 6
// @indirect 0
void game_server_check_error_5F9AC0(NetCheckObj *self)
{
    self->_Word1B4 += 1;                                       // +0x1B4
    std::int32_t count = (std::int32_t)self->_Word1B4;

    // 1..3: the check is retried.
    if (count >= 1 && count <= 3) {
        error_helper(g_text9B51C8, count);                     // 0x00830E90, 0x009B51C8
        network_seen_in_caller_cluster_00464670(
            g_text9B51E0, self->_Word1B4);                     // 0x00464670, 0x009B51E0
        self->_Word1C0 = 1;                                    // +0x1C0
        network_seen_in_caller_cluster_00464670(g_text9B5210); // 0x009B5210
        return;
    }

    std::int32_t state = 0;                                    // ebx = 0 on the >3 path

    // >= 4: the server is considered offline.
    if (count >= 4) {
        error_helper(g_text9B523C, self->_Word1B4);           // 0x009B523C
        network_seen_in_caller_cluster_00464670(
            g_text9B5270, self->_Word1B4);                     // 0x009B5270
        self->_Byte1AB = 0;                                    // +0x1AB
        NetCheckMgr *mgr = (NetCheckMgr *)
            g_msgEC2A28->_ConnC->_Ptr54;                        // 0x00EC2A28 +0xC, +0x54
        error_helper(g_text9B0E88, g_text9B2338);              // 0x009B0E88, 0x009B2338
        mgr->_Byte13B4 = 0;                                     // +0x13B4
    }

    self->_Word1B0 = (std::uint32_t)state;                     // +0x1B0
    self->_Word1BC = (std::uint32_t)state;                     // +0x1BC
    if (self->_Byte1AC == (unsigned char)state) {              // +0x1AC
        self->_Word1C0 = 3;                                   // +0x1C0
        network_seen_in_caller_cluster_00464670(g_text9B52CC); // 0x009B52CC
    } else {
        self->_Word1C0 = (std::uint32_t)state;
        network_seen_in_caller_cluster_00464670(g_text9B52A8); // 0x009B52A8
    }

    std::uint32_t flag = (self->_Byte1AB == (unsigned char)state) ? 1 : 0;
    if (g_checkEC2A00->_Word2C >= 3)                           // 0x00EC2A00 +0x2C
        flag = 1;                                             // stored as a byte in the lift
    if (g_atEC2A0C != 0)                                       // 0x00EC2A0C
        asset_boot_limit_bin_004681D0(g_atEC2A0C, flag, 1);   // 0x004681D0
}
    }
}
