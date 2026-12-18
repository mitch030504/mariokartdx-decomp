#pragma once
// chunk4_network - B17-net continuation, chunk 4 of the split work list.
// Object views, import pointers and guest globals used by the chunk-4
// reconstructions. Every declaration carries its VA; field comments give the
// object offset read by the structural self-check.
#include <stdint.h>
#include "mkdx/net/net_globals.h"
#include "mkdx/net/network.h"
#include "mkdx/net/network_cont3.h"
namespace mkdx {
    namespace net {
// Lobby root read by 0x0071D2C0 (g_netLobbyRoot).
class NetLobbyChild;
// --- import pointers (IAT slots) -------------------------------------------
extern uint16_t (*g_htons)(uint16_t port);         // 0x00943704 WS2_32!htons
extern uint32_t (*g_inet_addr)(const char *addr);  // 0x009436DC WS2_32!inet_addr
// --- guest data ------------------------------------------------------------
extern uint8_t g_netInitFlag;      // 0x00EAEECF set to 1 by 0x0071BAB0
extern uint32_t g_netConfigState;  // 0x00EAEEDC non-zero once the config is loaded
extern void *g_netBootRoot;        // 0x00EC2A04 root object of the network boot
extern void *g_menuTickOwner;      // 0x00EC2A34 owner notified by 0x007909B0/0x0079C730
extern void *g_audioManager;       // 0x00EAEE70 audio manager singleton
extern void *g_netManager;         // 0x00EAEE5C network manager read by 0x007EA020
extern uint8_t *g_netSlotTable;    // 0x00EB9017 first 0x2C-byte slot entry
extern uint8_t *g_netSlotTableEnd; // 0x00EB90C7 one past the last slot entry
extern uint8_t g_netModeByte;      // 0x00EAD0D0 mode byte compared to 1
extern void *g_netLobbyRoot;       // 0x00EC2A08 lobby root of 0x0071D2C0
extern void *g_netEventObject;     // 0x00EAEE6C event object of 0x0071D2C0
extern uint32_t g_netRaceState;    // 0x00EB8F88 race sound state selector
extern uint8_t g_netReadyA8;       // 0x00EB90A8 readiness byte
extern uint8_t g_netReadyAA;       // 0x00EB90AA readiness byte
extern uint8_t g_netReadyAB;       // 0x00EB90AB readiness byte
extern uint32_t g_netStateB8;     // 0x00EB90B8 status dword
extern uint32_t g_netStateBC;     // 0x00EB90BC status dword
extern uint32_t g_netStateC0;     // 0x00EB90C0 status dword
extern uint32_t g_netStateC4;     // 0x00EB90C4 status dword
extern uint32_t g_netStateC8;     // 0x00EB90C8 status dword
extern uint32_t g_netStateCC;     // 0x00EB90CC status dword
extern uint32_t g_netStateFBC;    // 0x00EB8FBC status dword
extern void *g_netUpdateObject;    // 0x00EC3734 owner updated by 0x00756EE0
extern void *g_netErrorOwner;      // 0x00AAAC3C error queue owner
extern void *g_netStringOwner;     // 0x00EAF4A4 loaded but unused by 0x00756EE0
extern const char g_netRenderType[];  // 0x009F49F0 type descriptor pushed to vsprintf
extern uint8_t g_eccLogTable[];    // 0x00EABBD8 ECC log table
extern uint8_t g_eccParityIndex[]; // 0x00EABED7 ECC parity index table
extern void *g_netResourceOwner;   // 0x00EAF4B0 owner read by 0x0072EF60
extern void *g_netStatRoot;        // 0x00EC29EC root of the statistics table
extern float g_menuThresholdA;     // 0x00A180DC float threshold compared to +4
extern float g_menuThresholdB;     // 0x00A180D8 float threshold compared to +4
extern float g_menuThresholdC;     // 0x0098C61C float threshold compared to +4
extern float g_menuThresholdD;     // 0x00A17780 float threshold compared to +4
extern uint32_t g_menuKeyTable[];  // 0x00A9CB48 ten key constants
extern uint32_t g_quatTable[];     // 0x00A798A0 argument table of 0x0077B0E0
extern uint32_t g_keyTable[];      // 0x00A9C070 key table of 0x0077B0E0
extern void *(*g_malloc)(uint32_t size);  // 0x00943374 MSVCR100!malloc
extern int32_t (*g_sprintf)(char *dst, const char *fmt, ...);  // 0x009434CC MSVCR100!sprintf
extern int32_t (*g_changeDisplaySettingsW)(void *mode, uint32_t flags);  // 0x0094365C USER32!ChangeDisplaySettingsW
extern int32_t (*g_messageBoxA)(void *hwnd, const char *text,
                                const char *caption, uint32_t type);  // 0x00943658 USER32!MessageBoxA
extern char g_errorBuffer[];      // 0x00EAB8A0 message buffer
extern const char g_errorFormat[];  // 0x00A10178 format string
extern const char g_errorCaption[]; // 0x00A10168 caption string
extern int32_t (*g_deviceIoControl)(void *device, uint32_t code,
                                    void *inBuffer, uint32_t inSize,
                                    void *outBuffer, uint32_t outSize,
                                    uint32_t *returned,
                                    void *overlapped);  // 0x00943080 KERNEL32!DeviceIoControl
// --- x87 flag model ---------------------------------------------------------
// AH after `fnstsw ax` following an fcomp of `left` with `right`: C3 in 0x40,
// C2 in 0x04 (unordered) and C0 in 0x01.
inline uint8_t FpuCompareAh(float left, float right)
{
    if (left != left || right != right)
        return 0x45;  // unordered: C3 = C2 = C0 = 1
    if (left < right)
        return 0x01;  // C0
    if (left == right)
        return 0x40;  // C3
    return 0x00;      // greater
}
// Parity flag of a byte value (even number of set bits).
inline bool ParityEven(uint8_t value)
{
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1) == 0;
}
// --- object views -----------------------------------------------------------
// Slot object reached through g_netSyncObject by 0x0071D9E0.
class NetSyncRoot {
public:
    void *slot_04;  // +0x4 active slot object
};
class NetSyncSlot {
public:
    uint32_t mutex_10;   // +0x10 mutex guarding the slot
    int32_t field_28;    // +0x28 slot value handed to the flag getter
    uint8_t flags_3C[1];  // +0x3C per-index flag bytes
};
// Boot root reached through g_netBootRoot by 0x0071BAB0.
class NetBootRoot {
public:
    uint8_t byte_CDC;  // +0xCDC ready byte
};
// Socket record of 0x00719210: handle, family, network-order port and the
// resolved address. Field names family/port follow the socket() call in
// NetSocketRef::Open, which receives this same object.
class NetSocketAddrView {
public:
    int32_t handle_00;   // +0x0
    uint16_t family_04;  // +0x4 first socket() argument
    uint16_t port_06;    // +0x6 htons(port)
    uint32_t addr_08;    // +0x8 inet_addr(host), 0 when no host
    uint32_t field_0C;   // +0xC
    uint32_t field_10;   // +0x10
};
// Audio manager singleton (g_audioManager): only the dword at +0x90 is read by
// the menu notifications.
class AudioManagerView {
public:
    uint32_t field_90;  // +0x90
};
// Key handler object at Chunk4MenuPanel::field_64: the function pointer at
// +0x14 is invoked with the panel's +0x64 slice as its receiver.
class KeyHandler {
public:
    void *handler_14;  // +0x14 setter function pointer
};
// Menu panel of 0x007909B0 and 0x0079C730.
class Chunk4MenuPanel {
public:
    KeyHandler *field_64;  // +0x64 key handler object
    uint8_t byte_A2;       // +0xA2
    uint32_t field_11C;    // +0x11C index into the flag table
    uint8_t byte_19C;      // +0x19C
    uint32_t field_1A0;    // +0x1A0 flag table base
};
// State object of the 0x00887EB0/0x00887F40/0x00887FD0 family.
class NetMenuStateObject {
public:
    uint8_t byte_00;     // +0x0 active byte
    void *field_3C;      // +0x3C dispatcher object
    uint32_t field_158;  // +0x158 argument of the first call (00887EB0 only)
    uint32_t field_198;  // +0x198 published state 0/2/3/4
    uint32_t field_19C;  // +0x19C busy flag
    void *field_1B8;     // +0x1B8 first child object
    void *field_1BC;     // +0x1BC first child object (00887FD0 only)
};
// Auxiliary object received in EDX by 0x00887FD0.
class NetMenuAux {
public:
    uint32_t field_10C;  // +0x10C
};
// Network manager singleton read by 0x007EA020 (g_netManager).
class NetManagerView {
public:
    uint32_t field_108;   // +0x108
    uint32_t field_2764;  // +0x2764
};
// Sequence manager view used by 0x0071D2C0 (g_sequenceManager is in net.h).
class SeqManagerView {
public:
    int32_t field_3C;  // +0x3C current sequence id
};
// Event object read by 0x0071D2C0 (g_netEventObject).
class NetEventView {
public:
    void *field_14;  // +0x14
};
class NetLobbyRoot {
public:
    NetLobbyChild *field_04;  // +0x4
    uint8_t byte_165;         // +0x165
};
class NetLobbyChild {
public:
    uint8_t byte_14;  // +0x14
};
// Sync object seen as a plain dword block (g_netSyncObject).
class NetSyncCountView {
public:
    uint32_t field_08;  // +0x8
};
// Object of 0x0079B870: the key-setter host is at +0x84.
class ItemSelectAnimObject {
public:
    void *field_84;  // +0x84 key-setter host
};
// 0x30-byte record reordered by 0x0074F350.
struct NetRecord30 {
    uint32_t words[12];
};
// Object of 0x00756EE0 reached through g_netUpdateObject.
class NetUpdateObject {
public:
    uint32_t field_04;  // +0x4 state
    uint8_t byte_118;   // +0x118 active byte
    uint8_t byte_11A;   // +0x11A cleared on the state-6 transition
};
// Counter object received in ECX by 0x00756EE0.
class UpdateCounterObject {
public:
    uint32_t field_2C;  // +0x2C frame counter
    uint32_t field_3C;  // +0x3C state, set to 4 by 0x00759710
    uint32_t field_44;  // +0x44 state, set to 6 by 0x00756EE0
};
// Vector of 0x30-byte records handled by 0x0074D060 (capacity limit 10).
class NetVector30 {
public:
    NetRecord30 *begin_00;  // +0x0
    NetRecord30 *end_04;    // +0x4
};
// Position object of 0x0084D5E0: three floats and a radius.
class NetPosition {
public:
    float field_78;   // +0x78
    float field_7C;   // +0x7C (loaded but unused by the lift)
    float field_80;   // +0x80
    float field_134;  // +0x134 radius
};
// Slot bitmap allocator of 0x0072EF60.
class NetSlotAllocator {
public:
    uint32_t field_08;        // +0x8
    uint32_t *slots_64;       // +0x64 slot bitmap
    uint32_t count_68;        // +0x68 slot count
    float threshold_70;       // +0x70 distance threshold
    uint32_t *bitmap_A4;      // +0xA4 second bitmap
    uint32_t bitmapWords_A8;  // +0xA8 second bitmap word count
};
// Resource owner reached through g_netResourceOwner by 0x0072EF60.
class NetResourceOwner {
public:
    uint32_t field_EE8;  // +0xEE8
};
// Block owner destroyed by 0x007BAA80: one slot at +4 and three at +0x104.
class NetBlockOwner {
public:
    uint32_t field_04;   // +0x4
    uint32_t field_104;  // +0x104
    uint32_t field_108;  // +0x108
    uint32_t field_10C;  // +0x10C
};
// Large owner object of 0x0077B0E0.
class Chunk4BigObject {
public:
    void *field_14;     // +0x14 holder of the +0x70 lookup object
    uint32_t field_64;  // +0x64 key handler host
    void *field_A0;     // +0xA0 holder of the entry table
    uint32_t field_2A0; // +0x2A0 base entry index
};
// VAG header parsed by 0x008D2710.
class VagHeader {
public:
    uint32_t magic_00;  // +0x0 "VAGp"
    uint32_t field_0C;  // +0xC
    uint8_t byte_0F;    // +0xF
    uint32_t field_10;  // +0x10
    uint8_t byte_13;    // +0x13
};
// Output record filled by 0x008D2710.
class VagOut {
public:
    uint32_t field_00;  // +0x0 source header
    uint32_t field_04;  // +0x4 caller size
    uint32_t field_08;  // +0x8 payload start (0x30)
    uint32_t field_0C;  // +0xC packed version from +0x10/+0x13
    uint32_t field_10;  // +0x10 frame size from +0xC/+0xF
    uint32_t field_18;  // +0x18 loop start
    uint32_t field_1C;  // +0x1C loop end
};
// Optional loop object of 0x008D2710.
class VagLoop {
public:
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
};
// Packet writer of 0x008B05F0.
class NetPacketWriter {
public:
    uint8_t byte_01;      // +0x1 state
    uint8_t byte_02;      // +0x2
    uint8_t byte_03;      // +0x3
    int16_t word_104;     // +0x104 byte count
    int16_t word_108;     // +0x108 ring-buffer index
    uint32_t mutex_10C;   // +0x10C ring-buffer mutex
    uint8_t byte_110;     // +0x110 copied count
    uint8_t byte_220;     // +0x220
    uint8_t byte_221;     // +0x221
};
// Block allocated by 0x008B0870.
class IoBlock {
public:
    uint16_t word_06;  // +0x6
    uint16_t word_0A;  // +0xA
    uint16_t word_0E;  // +0xE
};
// Slot array view of 0x008055E0 (20 dwords at +0xD58).
class NetSlotTable {
public:
    uint32_t slots[20];
};
// Statistics object written by 0x008055E0.
class NetStatObject {
public:
    uint32_t field_DA8;  // +0xDA8
    uint32_t field_DAC;  // +0xDAC
};
// Menu update object of 0x007768C0.
class MenuUpdateObject {
public:
    float field_04;      // +0x4 compared with the three thresholds
    void *field_84;      // +0x84 key handler host
    uint32_t field_8C;   // +0x8C state, set to 8
    uint32_t field_98;   // +0x98 state compared to 2..6
    uint32_t field_9C;   // +0x9C selected index
    uint8_t byte_A0;     // +0xA0
    uint8_t byte_A2;     // +0xA2
    uint8_t byte_A3;     // +0xA3
    uint8_t byte_A4;     // +0xA4
    uint8_t byte_A5;     // +0xA5
};
// Large block owner cleared by 0x008C9D10.
class NetClearTarget {
public:
    uint8_t byte_24;      // +0x24 early-out byte
    uint32_t field_268;   // +0x268
    uint32_t field_270;   // +0x270 element count
    uint32_t field_274;   // +0x274 buffer address
    float float_278;     // +0x278
    float float_27C;     // +0x27C
    float float_280;     // +0x280
    float float_284;     // +0x284
};
// Resource loader owner of 0x00723490.
class NetLoadOwner {
public:
    uint32_t field_4C;   // +0x4C
    uint32_t field_58;   // +0x58 entry count
    uint32_t field_17C;  // +0x17C entry base
    uint32_t field_188;  // +0x188 kind table
    uint32_t field_1B8;  // +0x1B8 record table
};
class NetLoadTable {
public:
    uint32_t field_1A8;  // +0x1A8 record array
};
// Object received in EDI by 0x00803330.
class Object803330 {
public:
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_54;  // +0x54
};
    }
}
