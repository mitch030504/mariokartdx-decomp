#pragma once
// network_chunk4 - B17-net continuation slice 4c2 (chunk3 remainder).
// Object views, register-argument notes and guest globals used by the
// reconstructed functions in src/net/network_chunk4*.cpp.
//
// Register-argument convention: several guest functions in this subsystem
// receive extra live values in registers besides their stack arguments. The
// reconstruction keeps the stack arguments as C++ parameters and names the
// register inputs in the call comments (or as an explicit context struct when
// the callee itself reads them).
#include <stdint.h>
namespace mkdx {
    namespace net {
// --- guest data ------------------------------------------------------------
extern double g_timerScale;       // 0x00A178F8 timer fraction scale
extern double g_projectionScale;  // 0x00A176C8 projection scale
extern uint32_t g_secCookieSeed;  // 0x00A57ABC /GS cookie seed
// --- 0x004D4CE0 family: 0x1C timer block + per-record callback dispatch ----
struct NetTimerRecord {
    uint32_t reserved_00[7];  // +0x0
    int32_t current_1C;      // +0x1C
    int32_t target_20;       // +0x20
    float fraction_24;       // +0x24
    uint8_t enabled_2C;      // +0x2C
    uint8_t resetFlag_2D;     // +0x2D
    uint8_t scaleFlag_2E;     // +0x2E
};
typedef int32_t (*TimerSpawnFn)(void *object, uint32_t value);
typedef int32_t (*TimerRefillFn)(void *timerBlock, void *target);
struct TimerCallbacks {
    TimerSpawnFn spawn;    // spawn(eaxObject, arg2); callee also reads edi = arg1
    TimerRefillFn refill;  // refill(&record->current_1C, record + 0x14)
};
// --- 0x004DA0C0: per-record transform update -------------------------------
// Outer object (incoming EAX): a type-list counter and pointer array.
struct NetTypeList {
    uint32_t reserved_00[4];  // +0x0
    uint32_t field_10;       // +0x10 entry count (clamped to 0x40)
    uint32_t field_14;       // +0x14 entry pointer array
};
struct NetTransformSource {
    float matrix_00[16];  // +0x0 4x4 source matrix (rows at +0x00/+0x10/+0x20/+0x30)
};
struct NetTransformRecord {
    NetTransformSource *source_00;  // +0x0
    uint32_t field_04;              // +0x4 float vector pointer
    uint32_t reserved_08[8];        // +0x8 .. +0x27
    float field_28;                // +0x28
    uint32_t reserved_2C[5];        // +0x2C .. +0x3F
    float column_40[4];            // +0x40 input column vector
    uint32_t reserved_50[9];        // +0x50 .. +0x73
    float field_74;                // +0x74
    float field_78;                // +0x78
    float field_7C;                // +0x7C
    float field_80;                // +0x80
    uint32_t reserved_84[8];        // +0x84 .. +0xA3
    float cached_A4[4];            // +0xA4 last stored result
    float offset_B4[3];            // +0xB4 translation added to the result
    uint32_t reserved_C0[2];        // +0xC0
    float field_C8;                // +0xC8 sort key delta
};
// Sort context of 0x005C6630: projection rows at +0x38..+0x44 and the
// dot-product rows at +0x50/+0x60/+0x70/+0x80.
struct NetSortContext {
    uint32_t reserved_00[0xE];  // +0x0
    float field_38;  // +0x38
    float field_3C;  // +0x3C
    float field_40;  // +0x40
    float field_44;  // +0x44
    uint32_t reserved_48[2];  // +0x48
    float row_50;  // +0x50
    uint32_t reserved_54[3];  // +0x54
    float row_60;  // +0x60
    uint32_t reserved_64[3];  // +0x64
    float row_70;  // +0x70
    uint32_t reserved_74[3];  // +0x74
    float row_80;  // +0x80
};
// --- 0x005C6030/0x005C6440 projection loops --------------------------------
struct NetProjectionSource {
    uint32_t reserved_00[0x1C];  // +0x0
    uint32_t field_70;          // +0x70 mode word
    float field_74;            // +0x74
    float field_78;            // +0x78
    uint32_t reserved_7C[0x56];  // +0x7C
    uint32_t field_1D4;         // +0x1D4 variant selector (4/5 use the second loop)
};
struct NetProjectionVector {
    float field_00;  // +0x0
    float field_04;  // +0x4
    float field_08;  // +0x8
    float field_0C;  // +0xC
};
struct NetProjectionContext {
    uint32_t reserved_00[0xE];  // +0x0
    NetProjectionVector *field_38;  // +0x38
};
struct NetTransformCounter {
    uint32_t reserved_00[0x45];  // +0x0
    uint32_t field_114;          // +0x114 accumulated size
};
// --- 0x004DA280: render-list build dispatch -------------------------------
struct NetRenderListSource {
    uint32_t reserved_00[0x23];  // +0x0
    uint32_t field_8C;           // +0x8C
    uint32_t field_9C;           // +0x9C
};
struct NetRenderListOwner {
    uint32_t reserved_00[0x3E];  // +0x0
    NetRenderListSource *source_F8;  // +0xF8
};
// --- 0x004E1F51 mid-entry particle batch tail ------------------------------
struct NetParticleBatch {
    uint32_t reserved_00[0x94];  // +0x0
    uint32_t field_250;         // +0x250
    uint32_t field_264;         // +0x264
    uint32_t field_268;         // +0x268
    uint32_t field_26C;         // +0x26C
    uint32_t field_270;         // +0x270
    uint8_t field_274;          // +0x274
    uint32_t reserved_278;      // +0x278
    uint32_t field_280;         // +0x280
    float field_288;           // +0x288
    uint32_t field_28C;         // +0x28C
};
struct NetParticleCar {
    uint32_t reserved_00[2];  // +0x0
    float scale_08;          // +0x8
    uint32_t reserved_0C[0x32];  // +0xC
    float field_C8;          // +0xC8
    float field_CC;          // +0xCC
    float field_D0;          // +0xD0
    float field_D4;          // +0xD4
};
// --- 0x004E22F0: weighted record update ----------------------------------
struct NetHashOwner {
    uint32_t reserved_00[0x1A];  // +0x0
    uint32_t field_68;          // +0x68
    uint32_t reserved_6C[8];    // +0x6C
    uint8_t field_8C;           // +0x8C
    uint32_t reserved_90;       // +0x90
    uint32_t field_94;          // +0x94 element count
    uint32_t field_98;          // +0x98 element base
};
struct NetHashEntry {
    uint32_t count_00;  // +0x0
    float value_04;     // +0x4
};
struct NetHashState {
    uint32_t reserved_00[0x4C];  // +0x0
    uint8_t flag_130;           // +0x130
};
struct NetHashCurve {
    uint32_t reserved_00[6];  // +0x0
    float field_18;          // +0x18
};
struct NetHashValue {
    float field_08;  // +0x8
    float field_0C;  // +0xC
};
// Four dwords pushed by value to the container helpers.
struct NetQuad {
    uint32_t flag;  // +0x0
    float x;        // +0x4
    float y;        // +0x8
    float z;        // +0xC
};
// --- 0x005BB770/0x005BBA20 billboard record dispatch ----------------------
struct NetBillboardType {
    uint32_t field_00;  // +0x0
};
struct NetBillboardList {
    uint32_t reserved_00[4];  // +0x0
    uint32_t count_10;       // +0x10 type count (clamped to 0x40)
    uint32_t array_14;       // +0x14 type object pointer array
};
struct NetBillboardRecord {
    uint32_t field_00;           // +0x0
    uint32_t field_04;           // +0x4 source float vector
    uint32_t reserved_08[8];     // +0x8
    float field_28;              // +0x28
    float field_2C;              // +0x2C
    float field_30;              // +0x30
    uint32_t reserved_34[0x62];  // +0x34 .. +0x1BB
    float field_1BC;             // +0x1BC
    float field_1C0;             // +0x1C0
    float field_1C4;             // +0x1C4
    float field_1C8;             // +0x1C8
};
// --- 0x005C5780 node array builder -----------------------------------------
// One 0x2C-byte node written into the destination buffer.
struct NetNode {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4 running value
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    float field_24;     // +0x24
};
// Slot table reached through NetNodeOwner::holder_148.
struct NetNodeHolder {
    uint32_t field_00;  // +0x0
    uint32_t *base_04;  // +0x4 slot array
    uint32_t count_08;  // +0x8 next free slot
};
struct NetNodeOwner {
    uint32_t reserved_00[0x52];  // +0x0 .. +0x147
    NetNodeHolder *holder_148;   // +0x148
};
// 0x154-stride record addressed by the index array.
struct NetSceneRecord {
    uint32_t reserved_00[0x54];  // +0x0 .. +0x14F
    float field_150;           // +0x150
};
// Two dwords copied into every node (the constant ECX object).
struct NetNodeSourcePair {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
};
struct NetNodeDescriptor {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4 running base
    uint32_t field_08;  // +0x8 running step
    uint32_t field_0C;  // +0xC node field 0x20
};
// --- 0x006F8340/0x006F8390 datagram send -----------------------------------
struct NetSocketObject {
    int32_t handle_00;  // +0x0
};
extern int (*g_ioctlsocket)(uintptr_t s, long cmd, unsigned long *argp);  // 0x009436EC WS2_32!ioctlsocket
extern int (*g_sendto)(uintptr_t s, const void *buf, int len, int flags, const void *to, int tolen);  // 0x009436F0 WS2_32!sendto
extern int *(*g_errno)(void);  // 0x00943350 MSVCR100!_errno
// --- 0x006A0B20 empty string init ------------------------------------------
struct NetStringObject {
    uint8_t field_00;     // +0x0 first character
    uint8_t reserved_01[0xF];  // +0x1
    uint32_t field_10;    // +0x10 length
    uint32_t field_14;    // +0x14 capacity
};
// --- 0x006FE420 request post ----------------------------------------------
struct NetRequestContext {
    uint32_t reserved_00[3];  // +0x0
    uint32_t field_0C;       // +0xC inner object
};
struct NetRequestInner {
    uint32_t reserved_00[0x12];  // +0x0
    uint32_t field_48;         // +0x48 session object
};
struct NetMutexOwner {
    uint32_t reserved_00[0x28];  // +0x0 .. +0x9F
    uint8_t field_A2;          // +0xA2
    uint8_t field_A3;          // +0xA3
    uint32_t reserved_A4[0x1E];  // +0xA4 .. +0x11B
    uint32_t field_11C;        // +0x11C mutex handle
};
// --- 0x005FD190 performance counter object --------------------------------
struct NetPerfCounterObject {
    uint32_t reserved_00[0x26E];  // +0x0 .. +0x9B7
    uint8_t field_9B8;            // +0x9B8
    uint8_t reserved_9B9[7];      // +0x9B9
    uint32_t field_9C0;           // +0x9C0
    uint32_t field_9C4;           // +0x9C4
    uint8_t field_9C8;            // +0x9C8
    uint8_t reserved_9C9[7];      // +0x9C9
    uint32_t field_9D0;           // +0x9D0
    uint32_t field_9D4;           // +0x9D4
    uint32_t field_9D8;           // +0x9D8
    uint32_t field_9DC;           // +0x9DC
    uint16_t field_9E0;           // +0x9E0
    uint8_t field_9E2;            // +0x9E2
    uint8_t reserved_9E3;         // +0x9E3
    uint32_t field_9E4;           // +0x9E4
    uint32_t field_9E8;           // +0x9E8
    uint32_t field_9EC;           // +0x9EC
    uint32_t field_9F0;           // +0x9F0
};
extern int (*g_queryPerformanceCounter)(int64_t *counter);  // 0x00943190 KERNEL32!QueryPerformanceCounter
// --- 0x00610030 UI singleton update ---------------------------------------
struct NetUiManager {
    uint32_t reserved_00[0x3A];  // +0x0
    uint32_t field_EE8;          // +0xEE8
};
struct NetUiSingleton {
    uint32_t reserved_00[0x31E0B];  // +0x0 .. +0xC782B
    uint32_t field_C782C;           // +0xC782C
    uint32_t reserved_C7830[0x11];  // +0xC7830 .. +0xC7873
    uint32_t field_C7874;           // +0xC7874
    uint32_t reserved_C7878[0x1D];  // +0xC7878 .. +0xC78EB
    uint8_t field_C78EC;           // +0xC78EC
    uint8_t field_C78ED;           // +0xC78ED
};
extern uint32_t g_uiManager;  // 0x00EAF4B0
// --- 0x006FE210 session guard ----------------------------------------------
struct NetSession {
    uint32_t reserved_00[0x36C];  // +0x0 .. +0xDAF
    uint32_t field_DB0;         // +0xDB0
};
extern uint32_t g_netState;    // 0x00EC29FC
extern uint32_t g_netRequest;  // 0x00EC2A00
extern uint32_t g_serverObject;  // 0x00EC2A04
extern uint32_t g_syncClockRoot;   // 0x00EC373C
extern int64_t (*g_time64)(int64_t *timer);  // 0x009433AC MSVCR100!_time64
extern uint32_t g_netSession;  // 0x00EC2A0C
// --- 0x006A7BB0 slot state setter ------------------------------------------
struct NetSlotRecord {
    uint32_t reserved_00[0x10];  // +0x0
    uint8_t field_40;           // +0x40
};
struct NetSlotA {
    uint32_t field_00;     // +0x0 record array base
    uint32_t reserved_04[3];  // +0x4
    uint32_t field_10;     // +0x10
};
struct NetSlotB {
    uint32_t reserved_00[0x17];  // +0x0
    uint32_t field_5C;         // +0x5C
};
struct NetSlotC {
    uint32_t field_2A0;       // +0x2A0
    uint32_t reserved_2A4[5]; // +0x2A4
    uint32_t field_2B8;       // +0x2B8
};
struct NetInterface {
    void **vtable_00;  // +0x0
};
typedef void (*NetInterfaceSlot)(NetInterface *self, uint32_t message, uint32_t value);
struct NetSlotStateObject {
    uint32_t reserved_00[0x22];  // +0x0 .. +0x87
    uint32_t field_88;          // +0x88 current state
    uint32_t reserved_8C[0xE];   // +0x8C .. +0xC3
    NetSlotA *field_C4;         // +0xC4
    uint32_t reserved_C8[0x13];  // +0xC8 .. +0x113
    NetInterface *field_114;    // +0x114 interface whose vtable slot 5 is called
};
extern uint32_t g_slotTable;    // 0x00EAEEA0
extern uint32_t g_messageGate;  // 0x00EC2A34
// --- 0x006A1B90 race setting apply -----------------------------------------
extern uint32_t g_effectMode;        // 0x00EB8F88
extern uint32_t g_raceSettingIndex;   // 0x00EAEEA4
extern uint32_t g_raceSetting;        // 0x00A7AF18
extern uint8_t g_raceSettingTable[];  // 0x00EB92D0 0x34-stride records
struct NetRaceSettingInner {
    uint32_t reserved_00[0x35];  // +0x0
    uint32_t field_D4;         // +0xD4
};
struct NetRaceSettingObject {
    uint8_t field_10;          // +0x10
    uint8_t reserved_11[0xB];   // +0x11
    uint32_t field_1C;         // +0x1C inner object
    uint32_t reserved_20[0x13];  // +0x20 .. +0x6B
    uint32_t field_6C;         // +0x6C interface object
    uint32_t reserved_70[7];    // +0x70 .. +0x8B
    uint32_t field_8C;         // +0x8C
    uint32_t reserved_90[4];    // +0x90 .. +0x9F
    uint8_t field_A0;          // +0xA0
    uint8_t reserved_A1;       // +0xA1
    uint8_t field_A2[0x20];    // +0xA2
};
// One 0x34-byte entry of the 0xEB92D0 table: a zero-terminated word run.
struct NetRaceSettingRecord {
    uint16_t words[0x1A];  // +0x0
};
// --- 0x006D8600 transform object update -----------------------------------
extern uint8_t g_stateFlag;      // 0x00EB739D
extern double g_matrixScale;     // 0x00A17868
struct NetTransformUpdateObject {
    void **vtable_00;           // +0x0
    uint32_t reserved_04[0x19];  // +0x4 .. +0x67
    uint32_t field_68;          // +0x68
    uint32_t reserved_6C[0xA];   // +0x6C .. +0x93
    float field_94;             // +0x94
    float field_98;             // +0x98
    float field_9C;             // +0x9C
    float field_A0;             // +0xA0
    float field_A4;             // +0xA4
    float field_A8;             // +0xA8
    uint32_t reserved_AC[3];    // +0xAC .. +0xB7
    float field_B8;             // +0xB8
    uint32_t reserved_BC[0xD];  // +0xBC .. +0xEF
    uint32_t field_F0;          // +0xF0
    uint32_t field_F4;          // +0xF4
    uint32_t reserved_F8[0x33];  // +0xF8 .. +0x1C3
    uint32_t field_1C4;         // +0x1C4
    uint32_t field_1C8;         // +0x1C8
    uint32_t field_1CC;         // +0x1CC
    uint32_t field_1D0;         // +0x1D0
    uint32_t field_1D4;         // +0x1D4
    uint32_t field_1D8;         // +0x1D8
    uint32_t field_1DC;         // +0x1DC
    uint32_t field_1E0;         // +0x1E0
    uint32_t field_1E4;         // +0x1E4
    float field_1E8;           // +0x1E8
    float field_1EC;           // +0x1EC
    uint32_t reserved_1F0;      // +0x1F0
    float field_1F4;           // +0x1F4
};
// --- 0x005D3BF0/0x005D3E80 weighted span variants --------------------------
struct NetHashOwnerVariant {
    uint32_t reserved_00[0x1E];  // +0x0
    uint32_t field_78;         // +0x78
    uint32_t field_7C;         // +0x7C
    uint32_t reserved_80[7];    // +0x80 .. +0x9B
    uint8_t field_9C;          // +0x9C
    uint8_t reserved_9D[3];     // +0x9D .. +0x9F
    uint8_t field_A0;          // +0xA0
    uint8_t reserved_A1[3];     // +0xA1 .. +0xA3
    uint32_t field_A4;         // +0xA4
    uint32_t field_A8;         // +0xA8
    uint32_t field_AC;         // +0xAC
};
// --- 0x005F96E0 game-server checkAlive state machine -----------------------
struct NetGameServerState {
    uint32_t reserved_00[0x6B];  // +0x0
    uint8_t field_1AC;          // +0x1AC
    uint32_t reserved_1AD[4];   // +0x1AD
    uint32_t field_1C0;         // +0x1C0
    uint32_t field_1C4;         // +0x1C4
    uint32_t field_1C8;         // +0x1C8
    uint32_t field_1CC;         // +0x1CC
};
// Object at 0xEC2A00: elapsed counter at +0x10, stored time at +0x38/+0x3C.
struct NetCheckAliveContext {
    uint32_t reserved_00[4];  // +0x0
    uint32_t field_10;       // +0x10
    uint32_t reserved_14[9]; // +0x14
    uint32_t field_38;       // +0x38 stored time low
    uint32_t field_3C;       // +0x3C stored time high
};
struct NetStateRoot {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
};
// --- 0x006FAE60 clNBGPSyncClock init ---------------------------------------
struct ClockTime {
    void **vtable_00;      // +0x0 vtable 0x9ED6B4
    int32_t field_04;      // +0x4
    uint32_t field_08;     // +0x8
    uint32_t reserved_0C[2];  // +0xC
    uint32_t field_14;     // +0x14
    uint32_t field_18;     // +0x18
    uint8_t field_1C;      // +0x1C
    uint16_t field_1D;     // +0x1D
    uint8_t field_1F;      // +0x1F
    uint32_t reserved_20[0x11];  // +0x20 .. +0x63
    uint32_t field_64;     // +0x64
    uint32_t field_68;     // +0x68
    uint8_t field_6C;      // +0x6C
    uint32_t reserved_6D[0x10];  // +0x6D .. +0xAB
    uint32_t field_AC;     // +0xAC
};
// The four-dword time block at [esp+0x20] and its neighbours.
struct ClockParts {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
};
    }
}
