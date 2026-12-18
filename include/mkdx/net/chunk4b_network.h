#pragma once
// chunk4b_network - shared declarations for the second continuation of
// B17-net chunk 4 (cont-network4-d2). Field comments carry the guest offset
// (`// +0xNN`) because the self-check links names to offsets through them.
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
// --- import pointers (IAT slots) ------------------------------------------
// Names come from docs/validation/C12/imports.tsv; the slot address is the
// guest global that the lift reads.
extern void (*g_free)(void *p);                                  // 0x00943480 MSVCR100!free
extern void (*g_enterCriticalSection)(void *cs);                 // 0x00943170 KERNEL32!EnterCriticalSection
extern void (*g_leaveCriticalSection)(void *cs);                 // 0x0094316C KERNEL32!LeaveCriticalSection
extern uint32_t (*g_waitForSingleObject)(void *handle, uint32_t ms); // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(void *mutex);                  // 0x00943180 KERNEL32!ReleaseMutex
extern int (*g_deviceIoControl)(void *device, uint32_t code, void *in,
                                uint32_t inSize, void *out, uint32_t outSize,
                                uint32_t *returned, void *overlapped); // 0x00943080 KERNEL32!DeviceIoControl
extern wchar_t *(*g_wcsncpy)(wchar_t *dst, const wchar_t *src, uint32_t n); // 0x0094334C MSVCR100!wcsncpy
extern int (*g_getClientRect)(void *hwnd, void *rect);           // 0x00943654 USER32!GetClientRect
// --- guest data ------------------------------------------------------------
extern int32_t g_liveBlockCount;                  // 0x00EAF02C live guest block counter
extern void *g_playDataPlayerAll;                  // 0x00EC2A14 clPlayData_PlayerAll (0xB80)
extern void *g_httpAdministrator;                  // 0x00EC2A28 clHttpAdministrator
extern uint8_t g_windowLockEnabled;                // 0x00A5C33F LIKELY: nonzero enables the d3d10 window lock
extern uint8_t g_windowCriticalSection[0x18];      // 0x00EABAAC d3d10 window critical section
extern void *g_sequenceManager;                    // 0x00EAEE58 clSequenceManager pointer (pilot)
extern void *g_playData;                           // 0x00EAEE5C playdata object pointer
extern void *g_sceneManager;                       // 0x00EAEE6C scene/UI manager pointer (docs/plans/re)
extern uint32_t g_playerClass;                     // 0x00EB8F88 player class index (race-state docs)
extern uint8_t g_sceneFlagA;                       // 0x00EB90A8 scene one-shot flag A
extern uint8_t g_sceneFlagB;                       // 0x00EB90AC scene one-shot flag B
extern void *g_testModeState;                      // 0x00EC29C8 test-mode menu state object
extern void *g_amcusState;                         // 0x00EC29FC AMCUS state object (0x30 bytes)
extern void *g_networkObject;                      // 0x00EC2A00 network object (runtime string root)
extern void *g_datagramSource;                     // 0x00EC2A04 datagram source pointer
extern int *(*g_errno)(void);                       // 0x00943350 MSVCR100!_errno
extern int (*g_sendto)(void *socket, const void *buf, int len, int flags,
                       const void *addr, int addrLen); // 0x009436F0 WS2_32!sendto
extern int (*g_sprintf)(char *buf, const char *format, ...); // 0x009434CC MSVCR100!sprintf
extern const uint32_t g_syncStateJumpTable[9];      // 0x007193FC selector-to-state targets
extern const uint32_t g_crc32Table[0x100];          // 0x00A5C3B0 CRC32 table of 0x0088DE70
extern const uint8_t g_pcmSubformatGuid[0x10];      // 0x00A58964 KSDATAFORMAT_SUBTYPE_PCM-shaped GUID compared by 0x008D3CA0
extern const double g_amcusCompareConstant;        // 0x00A178D0 double compared by 0x00802D50
extern const char *const g_menuStateNames[0x1C];   // 0x00A77C38 28 fixed 24-byte state names
extern const uint8_t g_menuStateCaseIndex[0x16];   // 0x007F3900 case index per menu state
extern const uint32_t g_menuStateCaseTargets[4];   // 0x007F38F0 four code targets of the dispatch
// Big-endian dword stored at a little-endian guest dword (0x008CC120 family).
static inline uint32_t read_be32(uint32_t le)
{
    return ((le & 0xFFu) << 24) | ((le & 0xFF00u) << 8) |
           ((le >> 8) & 0xFF00u) | (le >> 24);
}
// --- small guest views -----------------------------------------------------
// RIFF-family chunk header read by 0x008CC120 (FORM/RIFF/LIST/BNSF).
struct BnsfChunkHeader {
    uint32_t magic_00;      // +0x00 container magic, little-endian
    uint32_t size_04;       // +0x04 payload size; big-endian when read as bytes
    uint32_t dataSize_08;   // +0x08 second size word of a container chunk
};
// The 0x10B-byte request/response block of the device query in 0x008B0990.
// The same stack buffer is the DeviceIoControl input and output.
struct NetDeviceQueryRequest {
    uint32_t word_00;       // +0x00 caller dword
    uint16_t pad_04;        // +0x04
    uint16_t flags_06;      // +0x06 caller byte | 0x300
    uint16_t field_08;      // +0x08 caller word
    uint16_t field_0A;      // +0x0A 0xFF
};
struct NetDeviceQueryResponse {
    uint32_t word_00;       // +0x00 echo of the request dword
    uint16_t field_04;      // +0x04
    uint16_t field_06;      // +0x06
    uint16_t field_08;      // +0x08
    uint16_t field_0A;      // +0x0A
    uint8_t payloadLength_0C; // +0x0C payload byte count
    uint8_t responseType_0D;  // +0x0D must be 3
    uint8_t payload_0E[0xFD]; // +0x0E payload bytes
};
union NetDeviceQueryBuffer {
    NetDeviceQueryRequest request;
    NetDeviceQueryResponse response;
    uint8_t raw[0x10B];
};
// MSVC std::string layout (0x18 bytes), used where a helper fills one.
struct GuestString {
    union {
        char sso_00[0x10]; // +0x00 small-string buffer
        char *heap_00;     // +0x00 heap buffer
    };
    uint32_t size_10;      // +0x10
    uint32_t capacity_14;  // +0x14
};
// Panel object at clPlayData_PlayerAll + 0xAF0 (0x00761910).
struct NetMenuPanel {
    uint32_t field_08;      // +0x08
    uint32_t field_1C;      // +0x1C
    uint32_t field_2C;      // +0x2C
    uint32_t field_3C;      // +0x3C
    uint32_t field_4C;      // +0x4C
    uint32_t field_50;      // +0x50
    uint32_t field_54;      // +0x54
};
// Sync slot reached through the HTTP administrator (0x00761910).
struct NetSyncSlotView {
    uint8_t pad_00[0xA2];    // +0x00
    uint8_t ready_A2;       // +0xA2
    uint8_t ready_A3;       // +0xA3
    uint8_t pad_A4[0x78];    // +0xA4
    uint32_t mutex_11C;     // +0x11C
};
struct HttpAdministratorView {
    uint8_t pad_00[0xC];     // +0x00
    uint32_t field_0C;      // +0x0C
};
// Window-state record copied out by 0x008462B0 (0x60 bytes, 0x00844EE0).
struct WindowState {
    uint32_t visible_00;      // +0x00 non-zero means "show"
    uint32_t field_04;        // +0x04
    uint32_t field_08;        // +0x08
    uint32_t field_0C;        // +0x0C
    uint32_t field_10;        // +0x10
    uint32_t cachedWidth_14;  // +0x14 compared with the client right edge
    uint32_t cachedHeight_18; // +0x18 compared with the client bottom edge
    uint32_t field_1C[0x11];  // +0x1C .. +0x5F
};
struct GuestRect {
    int32_t left_00;   // +0x00
    int32_t top_04;    // +0x04
    int32_t right_08;  // +0x08
    int32_t bottom_0C; // +0x0C
};
// One 0x30-byte record of the sorted network arrays (0x0074E9A0 family).
// The named fields are the ones the 0x0074BB70 reset loop writes.
struct SortRecord {
    uint8_t byte_00;     // +0x00
    uint8_t pad_01[0x10]; // +0x01
    uint32_t dword_11;   // +0x11
    uint8_t byte_15;     // +0x15
    uint32_t dword_16;   // +0x16
    uint16_t word_1A;    // +0x1A
    uint8_t byte_1C;     // +0x1C
    uint16_t word_1E;    // +0x1E
    uint32_t dword_20;   // +0x20
    uint32_t dword_24;   // +0x24
    uint16_t word_28;    // +0x28
    uint8_t byte_2A;     // +0x2A
    uint8_t pad_2B[5];   // +0x2B
};
// Vector of 0x30-byte records (MSVC vector layout).
struct NetVector30 {
    SortRecord *begin_00; // +0x00
    SortRecord *end_04;   // +0x04
    SortRecord *cap_08;   // +0x08
};
// Menu state object touched by 0x007F3760.
struct NetMenuState {
    uint32_t field_2B8;  // +0x2B8
    uint32_t field_2C4;  // +0x2C4
    uint8_t field_2CC;   // +0x2CC
};
// Per-frame network update object driven by 0x00802D50.
struct NetUpdateObject {
    uint32_t field_30;   // +0x30
    uint8_t field_34;    // +0x34
    uint32_t field_44;   // +0x44
    uint32_t field_48;   // +0x48
    uint32_t field_4C;   // +0x4C
    uint32_t field_50;   // +0x50
    uint8_t field_5C;    // +0x5C
    uint8_t pad_5D[0x15E2]; // +0x5D
    uint8_t field_163F;  // +0x163F
};
// Field block filled by 0x00854810 / 0x00854600 (0x00802D50).
struct GuestTimeFields {
    uint32_t field_00;  // +0x00
    uint32_t field_04;  // +0x04
    uint32_t field_08;  // +0x08
    uint32_t field_0C;  // +0x0C
};
// Address record passed to 0x006F8390 (0x00719280).
struct SlotAddress {
    uint16_t id_00;    // +0x00
    uint8_t kind_02;   // +0x02
};
// One of the four 0x2014-stride slot records behind +0xA110 (0x00719280).
struct NetworkSlotRecord {
    uint8_t active_00;      // +0x00
    uint8_t pad_01[7];      // +0x01
    uint32_t owner_08;      // +0x08
    int32_t count_0C;      // +0x0C
    uint8_t rest_10[0x2004]; // +0x10
};
// Slot array object worked on by 0x00719280 (this in ECX).
struct NetworkSlotArray {
    uint8_t byte_08;       // +0x08
    uint8_t pad_09[3];     // +0x09
    uint8_t byte_0C;       // +0x0C
    uint8_t pad_0D[0xA0FF]; // +0x0D
    uint32_t mutex_A10C;   // +0xA10C
    NetworkSlotRecord slots_A110[4]; // +0xA110 .. +0x11B5F
    uint32_t owner_12160;  // +0x12160
    int32_t counter_12164; // +0x12164
};
// Event sender embedded at +0x64 of the 0x007B1B00 panel.
struct MenuEventObject {
    void **vtable_00;      // +0x00
};
struct MenuEventVtable {
    void *slot_00[5];      // +0x00 .. +0x10
    void (*notify_14)(MenuEventObject *self, uint32_t key, ...); // +0x14
};
// Panel object of 0x007B1B00 (this in ECX).
struct MenuPanel {
    uint8_t pad_00[0x64];   // +0x00
    MenuEventObject event_64; // +0x64
    uint8_t pad_68[0x24];   // +0x68
    int32_t field_8C;      // +0x8C
    uint8_t pad_90[8];      // +0x90
    int32_t field_98;      // +0x98
    int32_t field_9C;      // +0x9C
};
// Date/time-like record compared by 0x0074B8D0 (0x30 bytes).
struct DateTimeRecord {
    uint8_t pad_00[0x1B];  // +0x00
    uint8_t year_1B;      // +0x1B
    uint8_t month_1C;     // +0x1C
    uint16_t pad_1D;      // +0x1D
    uint16_t day_1E;      // +0x1E
    uint32_t field_20;    // +0x20
    uint16_t word_24;     // +0x24
    uint8_t byte_26;      // +0x26
    uint8_t byte_27;      // +0x27
    uint8_t byte_28;      // +0x28
    uint8_t byte_29;      // +0x29
    uint8_t byte_2A;      // +0x2A
    uint8_t pad_2B[5];    // +0x2B
};
// Timer/state block adjusted by 0x0089A850 / 0x0089A9A0.
struct NetTimerBlock {
    uint8_t pad_00[4];    // +0x00
    uint32_t field_04;   // +0x04
    uint8_t pad_08[0xC];  // +0x08
    uint32_t field_14;   // +0x14
    uint32_t field_18;   // +0x18
    uint8_t pad_1C[0x3C]; // +0x1C
    uint32_t field_58;   // +0x58
    uint32_t field_5C;   // +0x5C
    uint8_t pad_60[0xC];  // +0x60
    uint32_t field_6C;   // +0x6C
    uint8_t pad_70[0x30]; // +0x70
    uint32_t field_A0;   // +0xA0
    uint8_t pad_A4[8];    // +0xA4
    uint32_t field_AC;   // +0xAC
    uint32_t field_B0;   // +0xB0
    uint8_t pad_B4[0x14]; // +0xB4
    uint32_t field_C8;   // +0xC8
    uint8_t pad_CC[8];    // +0xCC
    uint32_t field_D4;   // +0xD4
    uint32_t field_D8;   // +0xD8
    uint8_t pad_DC[0x44]; // +0xDC
    uint32_t field_120;  // +0x120
    uint8_t pad_124[0x24]; // +0x124
    uint32_t field_148;  // +0x148
    uint8_t pad_14C[0x24]; // +0x14C
    uint32_t field_170;  // +0x170
    uint8_t pad_174[0x20]; // +0x174
    uint32_t field_194;  // +0x194
    uint8_t pad_198[0x24]; // +0x198
    uint32_t field_1BC;  // +0x1BC
    uint8_t pad_1C0[0x24]; // +0x1C0
    uint32_t field_1E4;  // +0x1E4
    uint8_t pad_1E8[0x24]; // +0x1E8
    uint32_t field_20C;  // +0x20C
    uint8_t pad_210[0x24]; // +0x210
    uint32_t field_234;  // +0x234
    uint8_t pad_238[0x24]; // +0x238
    uint32_t field_25C;  // +0x25C
    uint8_t pad_260[0x24]; // +0x260
    uint32_t field_284;  // +0x284
    uint8_t pad_288[0x10]; // +0x288
    uint32_t field_298;  // +0x298
    uint8_t pad_29C[0x10]; // +0x29C
    uint32_t field_2AC;  // +0x2AC
    uint8_t pad_2B0[0x10]; // +0x2B0
    uint32_t field_2C0;  // +0x2C0
};
// One 0x10-byte name/value entry built by 0x0088DE70.
struct PlaydataNameEntry {
    uint32_t field_00;  // +0x00
    uint32_t hash_04;   // +0x04 CRC32 of the name
    uint32_t value_08;  // +0x08 parsed value
    uint32_t field_0C;  // +0x0C
};
// Binary search tree behind 0x00894B20.
struct TreeMapNode {
    uint32_t key_00;   // +0x00
    uint8_t pad_04[4]; // +0x04
    uint32_t next_08;  // +0x08
};
struct TreeMap {
    uint8_t pad_00[4]; // +0x00
    uint32_t field_04; // +0x04 root node
    uint32_t field_08; // +0x08 node count
};
// Output view filled by the two header parsers 0x008CC860 / 0x008D3320.
struct BnsfChunkView {
    uint32_t *header_00; // +0x00 source header pointer
    uint32_t field_04;  // +0x04 caller dword
    uint32_t field_08;  // +0x08
    uint32_t field_0C;  // +0x0C
    uint32_t field_10;  // +0x10
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_64;  // +0x64
    uint32_t field_6C;  // +0x6C
};
// Output structure of the RIFF/WAVE parser 0x008D3CA0 (address in EBP).
struct RiffWaveInfo {
    uint32_t buffer_00;     // +0x00 RIFF buffer pointer
    uint32_t field_04;     // +0x04 second caller argument
    uint32_t dataOffset_08; // +0x08 data chunk offset, 0 when absent
    uint8_t pad_0C[8];      // +0x0C
    uint32_t blockAlign_14; // +0x14 fmt block align
    uint32_t field_18;     // +0x18 fmt dword at +0xC
    uint32_t field_1C;     // +0x1C fmt word at +0xA
    uint32_t blockCount_20; // +0x20 data size / block align
    uint32_t field_24;     // +0x24 fmt word at +0x16 shifted right 3
    uint32_t field_28;     // +0x28
    uint32_t field_2C;     // +0x2C
    uint8_t pad_30[4];      // +0x30
    uint32_t cueOffset_34; // +0x34 'cue ' dword at +8
    uint32_t cueData_38;   // +0x38 'cue ' body pointer
    uint32_t field_3C;     // +0x3C 'adtl' body pointer
};
// Stream descriptor consulted at the end of 0x008D3CA0.
struct RiffStreamInfo {
    uint8_t pad_00[0xC]; // +0x00
    uint32_t field_0C;  // +0x0C
    uint32_t field_10;  // +0x10
};
// Root of the name table walked by 0x0088DE70.
struct PlaydataNameTable {
    uint8_t pad_00[0x1C]; // +0x00
    int32_t count_1C;   // +0x1C
    uint32_t stride_20; // +0x20
};
// Caller descriptor of 0x0088DE70: root pointer at +0, base pointer at +0x1C,
// rebuilt table pointer at +0x50.
struct PlaydataNameArg {
    PlaydataNameTable *table_00; // +0x00
    uint8_t pad_04[0x18]; // +0x04
    uint8_t *base_1C;    // +0x1C
    uint8_t pad_20[0x30]; // +0x20
    uint32_t field_50;  // +0x50
};
struct ItemSelectHost {
    uint32_t field_08;       // +0x08
    uint8_t pad_0C[0x4C];    // +0x0C
    MenuEventObject sender_58; // +0x58
};
// Item-select panel of 0x0079B190 (this in EAX). Only the offsets that the
// lift measures on EDI are listed.
struct ItemSelectPanel {
    uint8_t pad_00[0x84];   // +0x00
    uint32_t field_84;     // +0x84
    uint8_t pad_88[0x7C];   // +0x88
    uint32_t field_104;    // +0x104
    uint32_t field_108;    // +0x108
    uint32_t field_10C;    // +0x10C
    uint32_t field_110;    // +0x110 (reached by lea only)
    uint32_t field_114;    // +0x114
    uint8_t pad_118[4];     // +0x118
    uint32_t field_11C;    // +0x11C
    uint8_t pad_120[0x80];  // +0x120
    uint32_t field_1A0;    // +0x1A0
};
    }
}
