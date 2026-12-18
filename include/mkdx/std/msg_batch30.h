#pragma once
// ---------------------------------------------------------------------------
// msg_batch30.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 005F9AC0 - game-server check error handler (`this` in esi).
//   [esi+0x1B4] is incremented and read as a signed count.
//   - count 1..3: failure-count logs, [esi+0x1C0] = 1, "next CheckRequest",
//     return;
//   - count >= 4: failure logs, [esi+0x1AB] = 0, the network manager reached
//     through [0xEC2A28]+0xC then +0x54 logs its connection text and clears
//     its +0x13B4 byte;
//   - tail: [esi+0x1B0] = [esi+0x1BC] = 0; if [esi+0x1AC] == 0 then
//     [esi+0x1C0] = 3 and "next None" is logged, else [esi+0x1C0] = 0 and
//     "next Wait" is logged; then, when [0xEC2A00]+0x2C >= 3 or
//     [esi+0x1AB] == 0, the flag passed to 0x004681D0 (along with
//     [0xEC2A0C] and 1) is 1.
// The Japanese literals identify the messages; every role beyond what the
// code does is LIKELY.  On the count < 1 path the lift stores the incoming
// ebx register (callee-saved artifact); it is modelled as 0 here.
// ---------------------------------------------------------------------------
class NetCheckMgr {
public:
    char _Reserved0[0x13B4];
    unsigned char _Byte13B4;                                   // +0x13B4
};
class NetCheckConn {
public:
    char _Reserved0[0x54];
    void *_Ptr54;                                              // +0x54
};
class NetCheckEC2A28 {
public:
    char _Reserved0[0xC];
    NetCheckConn *_ConnC;                                      // +0x0C
};
class NetCheckEC2A00 {
public:
    char _Reserved0[0x2C];
    std::int32_t _Word2C;                                      // +0x2C
};
class NetCheckObj {
public:
    char _Reserved0[0x1AB];
    unsigned char _Byte1AB;                                    // +0x1AB
    unsigned char _Byte1AC;                                    // +0x1AC
    char _Reserved1AD[0x1B0 - 0x1AD];
    std::uint32_t _Word1B0;                                    // +0x1B0
    std::uint32_t _Word1B4;                                    // +0x1B4
    char _Reserved1B8[0x1BC - 0x1B8];
    std::uint32_t _Word1BC;                                    // +0x1BC
    std::uint32_t _Word1C0;                                    // +0x1C0
};
extern NetCheckEC2A28 *g_msgEC2A28;                            // 0x00EC2A28
extern NetCheckEC2A00 *g_checkEC2A00;                          // 0x00EC2A00
extern void *g_atEC2A0C;                                       // 0x00EC2A0C
extern char g_text9B51C8[];                                    // 0x009B51C8
extern char g_text9B51E0[];                                    // 0x009B51E0
extern char g_text9B5210[];                                    // 0x009B5210
extern char g_text9B523C[];                                    // 0x009B523C
extern char g_text9B5270[];                                    // 0x009B5270
extern char g_text9B52A8[];                                    // 0x009B52A8
extern char g_text9B52CC[];                                    // 0x009B52CC
extern char g_text9B0E88[];                                    // 0x009B0E88
extern char g_text9B2338[];                                    // 0x009B2338
// 0x00830E90 - variadic log/print helper.  The lift also puts a small value
// (1 or 3) in eax before each call; its role is not established.
void error_helper(const char *format, ...);                    // 0x00830E90
// 0x00464670 - variadic log helper (symbol map name kept).
void network_seen_in_caller_cluster_00464670(const char *format, ...);
// 0x004681D0 - three-argument boot/asset helper (symbol map name kept).
void asset_boot_limit_bin_004681D0(void *object, std::uint32_t flag,
                                   std::uint32_t one);
void game_server_check_error_5F9AC0(NetCheckObj *self);
    }
}
#pragma pack(pop)
