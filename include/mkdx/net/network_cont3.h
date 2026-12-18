#pragma once
// network_cont3 - continuation of the B17-net `network` group: third slice.
// Every declaration carries its VA; field comments give the object offset.
#include <stdint.h>
#include "mkdx/net/network.h"
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// --- object views -----------------------------------------------------------
class AmcusInner;
// --- import pointers used by this slice (IAT slots) -----------------------
extern int32_t (*g_gethostname)(char *name, int32_t namelen);  // 0x0094370C WS2_32!gethostname
extern void *(*g_gethostbyname)(const char *name);             // 0x00943708 WS2_32!gethostbyname
extern int32_t (*g_socket)(int32_t af, int32_t type,
                           int32_t protocol);                  // 0x00943718 WS2_32!socket
extern int32_t (*g_setsockopt)(uint32_t s, int32_t level, int32_t optname,
                               const void *optval,
                               int32_t optlen);                // 0x00943714 WS2_32!setsockopt
extern int32_t (*g_select)(int32_t nfds, void *readfds, void *writefds,
                           void *exceptfds,
                           void *timeval);                     // 0x009436E0 WS2_32!select
extern int32_t (*g_WSAFDIsSet)(uint32_t fd,
                               void *set);                     // 0x009436E4 WS2_32!__WSAFDIsSet
extern int32_t (*g_queryPerformanceCounter)(
    int64_t *count);                                           // 0x00943190 KERNEL32!QueryPerformanceCounter
extern void *g_netStateHolder;  // 0x00EC2A20 holder whose first pointer is the net state owner
// AMCUS wrapper (g_pAmcus, 0x00EC29FC): state byte and the COM interface at +4.
// The three 0x004629x0 getters call vtable slot 9 of the interface with a
// 0xD0-byte out buffer and return one dword of it each.
class AmcusWrapper {
public:
    uint8_t state_00;     // +0x0 non-zero when the wrapper is usable
    AmcusInner *inner_04; // +0x4 COM interface
};
// Interface object reached through AmcusWrapper::inner_04.
class AmcusInner {
public:
    void **vtable_00;  // +0x0 vtable; slot 9 (+0x24) fills the out buffer
};
// Socket wrapper of 0x00719E60: the socket handle and a 16-bit family/port
// value passed straight to socket().
class NetSocketRef {
public:
    bool Open(uint8_t useOption20);

    int32_t handle_00;   // +0x0 socket, opened when non-negative
    uint16_t port_04;    // +0x4 first socket() argument (read as 16 bits)
};
// Resolved-host object of 0x0071B2A0 (returned by gethostbyname): only the
// address-list pointer at +0xC is read.
class HostEnt {
public:
    uint32_t pad_00[3];    // +0x0
    uint32_t *addrList_0C; // +0xC null-terminated address list
};
// Mutex-guarded flag object of 0x004842D0: two mutex handles and two bytes.
class NetSyncGate {
public:
    void SetFlagA0(uint8_t value);

    uint8_t byte_A0;     // +0xA0 flag written from the argument
    uint8_t byte_A1;     // +0xA1 cleared when the flag becomes non-zero
    uint32_t mutex_10C;  // +0x10C outer mutex handle
    uint32_t mutex_114;  // +0x114 inner mutex handle
};
// Snapshot view of 0x005FDD30. The state object at substate_04 is what the
// function fills; fields 0x370/0x9C8/0x9D8 are touched through EAX in the lift
// and 0x8/0x9D0/0x9D4/0x9DC through other registers (second view below).
class SharekManagerView {
public:
    void CaptureSnapshot();

    SharekManagerView *substate_04;  // +0x4 state object
    uint32_t field_370;              // +0x370
    uint8_t byte_9C8;                // +0x9C8
    uint32_t field_9D8;              // +0x9D8
};
// Fields of the same state object reached through ESI/EDI in 0x005FDD30.
class SharekRuntimeState {
public:
    uint32_t field_08;   // +0x8
    uint32_t field_9D0;  // +0x9D0 performance-counter low dword
    uint32_t field_9D4;  // +0x9D4 performance-counter high dword
    uint32_t field_9DC;  // +0x9DC
};
// Trail state of 0x008A5270: integer words and a float block.
class VfxTrailState {
public:
    void Reset();

    uint32_t field_F8;   // +0xF8
    float field_FC;      // +0xFC
    uint32_t field_104;  // +0x104
    uint32_t field_108;  // +0x108
    float field_110;     // +0x110
    float field_114;     // +0x114
    float field_118;     // +0x118
    float field_11C;     // +0x11C
    float field_120;     // +0x120
    float field_124;     // +0x124
    float field_128;     // +0x128
    float field_12C;     // +0x12C
    uint32_t field_130;  // +0x130
    uint32_t field_13C;  // +0x13C
    uint32_t field_140;  // +0x140
    uint32_t field_144;  // +0x144
    uint32_t field_148;  // +0x148
    uint32_t field_14C;  // +0x14C
    uint32_t field_150;  // +0x150
    uint32_t field_154;  // +0x154
    uint32_t field_158;  // +0x158
    uint32_t field_15C;  // +0x15C
    uint32_t field_160;  // +0x160
};
// Range queue of 0x004716B0: three (begin, end) dword pairs.
class NetRangeQueue {
public:
    void ClearPendingRange();

    uint32_t field_2C;  // +0x2C
    uint32_t field_30;  // +0x30
    uint32_t field_4C;  // +0x4C
    uint32_t field_50;  // +0x50
    uint32_t field_5C;  // +0x5C
    uint32_t field_60;  // +0x60
};
// Net state owner reached through g_netStateHolder by 0x0047DEE0: a mirrored
// block pair and the published dword.
class NetStateOwner {
public:
    uint32_t field_2B0[0xAC];  // +0x2B0 source block (0xAC dwords)
    uint32_t field_560[0xAC];  // +0x560 destination block (0xAC dwords)
    uint32_t field_AC0;        // +0xAC0 published value
};
// --- free functions --------------------------------------------------------
uint32_t AmcusQueryResult2();  // 0x00462970 AMCUS slot-9 buffer dword +8 (8 when absent)
uint32_t AmcusQueryResult0();  // 0x004629D0 AMCUS slot-9 buffer dword +0 (0 when absent)
uint32_t AmcusQueryResult1();  // 0x00462A30 AMCUS slot-9 buffer dword +4 (-1 when absent)
uint32_t ScanHostAddressList();  // 0x0071B2A0
bool SocketReadable(uint32_t socket);  // 0x0046C0F0
// 0x006204E0: builds a 0x2C-byte packed message record and forwards it.
struct __attribute__((packed)) NetMessageRecord {
    uint32_t field_00;  // +0x00 stack arg 1
    uint32_t field_04;  // +0x04 stack arg 2
    uint32_t field_08;  // +0x08 zero
    uint32_t field_0C;  // +0x0C stack arg 4
    uint32_t field_10;  // +0x10 untouched (zeroed by the memset)
    uint32_t field_14;  // +0x14 ESI register value
    uint8_t byte_18;    // +0x18 zero
    uint8_t byte_19;    // +0x19 (ESI != 0)
    uint32_t field_1A;  // +0x1A unaligned zero dword
    uint16_t pad_1E;    // +0x1E untouched
    uint32_t field_20;  // +0x20 stack arg 3
    uint32_t field_24;  // +0x24 untouched
    uint32_t field_28;  // +0x28 untouched
};
void BuildDrawCarRecord(uint32_t owner, uint32_t arg1, uint32_t arg2,
                        uint32_t arg3, uint32_t arg4,
                        uint32_t esiValue);  // 0x006204E0
void PublishNetState(uint32_t value);  // 0x0047DEE0 value arrives in ECX
    }
}
