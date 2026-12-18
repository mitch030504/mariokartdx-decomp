#pragma once
// network_chunk4c3 - B17-net continuation slice 4c3 (chunk3 remainder, 23
// functions). Object views, register-argument notes and guest globals used by
// the reconstructed functions in src/net/network_chunk4*.cpp.
//
// Register-argument convention: several guest functions receive extra live
// values in registers besides their stack arguments. The reconstruction keeps
// the stack arguments as C++ parameters and names the register inputs in the
// call comments (or as an explicit context struct when the callee reads them).
// Every field offset is the literal [base + 0xNN] of the lifted body.
#include <stdint.h>
namespace mkdx {
    namespace net {
// Guest objects are views over fixed memory: every struct is byte-exact.
#pragma pack(push, 1)
// --- 0x005BBA20 billboard slot filler (sibling of 0x005BB770) --------------
struct NetBillboardType {
    uint32_t field_00;  // +0x0 object whose +0x5BBCA1 byte is the case selector
};
struct NetBillboardList {
    uint32_t reserved_00[4];  // +0x0
    uint32_t count_10;       // +0x10 type count (clamped to 0x40)
    uint32_t array_14;       // +0x14 type object pointer array
};
struct NetBillboardRecord {
    uint32_t field_00;      // +0x0 source float vector
    uint32_t field_04;      // +0x4 source float vector (same pointer in case 5)
    float field_28;         // +0x28 x scale
    float field_2C;         // +0x2C y scale
    float field_30;         // +0x30 z scale
    uint32_t reserved_34[0x62];  // +0x34 .. +0x1BB
    float field_1BC;        // +0x1BC
    float field_1C0;        // +0x1C0
    float field_1C4;        // +0x1C4
    float field_1C8;        // +0x1C8
};
// --- 0x005D6C80 / 0x005DA0D0 projector helpers -----------------------------
struct NetProjectorGate {
    uint32_t reserved_00[0xB];  // +0x0
    uint8_t field_2C;        // +0x2C enable byte
};
struct NetProjectorAxis {
    uint32_t reserved_00[0x26];  // +0x0
    float axis_98;          // +0x98
    float axis_9C;          // +0x9C
    float axis_A0;          // +0xA0
};
struct NetProjectorScale {
    uint32_t reserved_00[6];  // +0x0
    float field_18;         // +0x18
};
struct NetProjectorInput {
    float scalar_00;        // +0x0 drives the axis bias
    float offset_04;        // +0x4
    float offset_08;        // +0x8
    float offset_0C;        // +0xC
    uint32_t field_10;      // +0x10
};
struct NetVector3 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
};
extern void vec3_normalize(float *vector);  // 0x004BE280
// --- 0x005C7010 render command writer -------------------------------------
// One 0x18C-byte command block. Three are written into the packet object:
// +0x0 (state 0 only), +0x18C (state 1 only) and +0x318 (always).
struct NetCommandBlock {
    uint32_t reserved_00[3];  // +0x0 .. +0xB
    uint32_t field_0C;       // +0xC always 8
    uint32_t field_10;       // +0x10 record +0x10 or +0x14
    uint32_t reserved_14[6];  // +0x14 .. +0x2B
    uint32_t field_2C;       // +0x2C command kind
    uint32_t payload_30[0x13];  // +0x30 .. +0x7B
    uint32_t field_7C;       // +0x7C
    uint32_t field_80;       // +0x80
    uint32_t field_84;       // +0x84
    uint32_t field_88[0x10];  // +0x88 .. +0xC7
    uint32_t field_C8;       // +0xC8
    uint32_t field_CC;       // +0xCC
    uint32_t field_D0;       // +0xD0
    uint32_t field_D4;       // +0xD4
    uint32_t field_D8;       // +0xD8
    uint32_t field_DC;       // +0xDC
    uint32_t field_E0;       // +0xE0
    uint32_t field_E4;       // +0xE4
    uint32_t field_E8[0x20];  // +0xE8 .. +0x167
    uint8_t field_168;       // +0x168
    uint32_t reserved_169[3];  // +0x169 .. +0x175 (unaligned tail of the copy)
    uint32_t field_16C;      // +0x16C
    uint32_t field_170;      // +0x170
    uint32_t field_174;      // +0x174
    uint32_t field_178;      // +0x178
    uint32_t field_17C;      // +0x17C
    uint32_t field_180;      // +0x180
    uint32_t field_184;      // +0x184
    uint32_t field_188;      // +0x188
};
// Packet of three command blocks at +0x0, +0x18C, +0x318.
struct NetCommandPacket {
    uint8_t bytes_00[0x18C * 3];  // +0x0 .. +0x4A3
};
// Car record passed in [ebp+8] and read through EBX.
struct NetCarRecord {
    uint8_t reserved_00;    // +0x0
    uint8_t field_01;       // +0x1 emission state
    uint32_t reserved_02[2];  // +0x2 .. +0x9 (field at +0x8 read by fild)
    uint32_t field_08;      // +0x8 converted to double and scaled
    uint32_t field_10;      // +0x10
    uint32_t field_14;      // +0x14
    uint32_t reserved_18;   // +0x18
    uint32_t field_1C;      // +0x1C
    uint32_t reserved_20;   // +0x20
    uint32_t field_24;      // +0x24 toggled at the end when source byte 0x74 is set
    uint32_t payload_28[0x13];  // +0x28 .. +0x73 19 dwords copied to every block
    uint32_t field_74;      // +0x74 slot array
    uint32_t reserved_78;   // +0x78
    uint32_t field_7C;      // +0x7C
    uint32_t field_80;      // +0x80
    uint32_t field_84;      // +0x84
    uint32_t field_88;      // +0x88
    uint32_t field_8C;      // +0x8C
    uint32_t field_90;      // +0x90
    uint32_t field_94;      // +0x94
    uint32_t field_98;      // +0x98
};
// Second record [ebp+0xC]: vector pointer at +0x0, header dwords at +0x4 and
// a flag byte at +0x74.
struct NetCarAuxRecord {
    uint32_t *vector_00;   // +0x0 0x30-dword vector
    uint32_t field_04;     // +0x4
    uint32_t field_08;     // +0x8
    uint32_t field_0C;     // +0xC
    uint32_t field_10;     // +0x10
    uint32_t reserved_14[0x18];  // +0x14 .. +0x73
    uint8_t field_74;      // +0x74 toggles the record's +0x24 flag
};
// Descriptor [ebp+0x18]: flag byte at +0x14, pointer at +0x18.
struct NetCommandDescriptor {
    uint32_t reserved_00[5];  // +0x0
    uint8_t field_14;       // +0x14
    uint32_t reserved_15;   // +0x15
    uint32_t field_18;      // +0x18 points at the 4-dword block copied to +0xD8
};
struct NetCommandSource {
    uint32_t reserved_00[5];  // +0x0
    uint32_t field_14;       // +0x14
    uint32_t reserved_18[0x17];  // +0x18
    uint8_t field_74;       // +0x74
};
// Slot node: array pointer +0x4, next index +0x8.
struct NetSlotNode {
    uint32_t reserved_00;   // +0x0
    uint32_t *field_04;     // +0x4
    uint32_t field_08;      // +0x8
};
// Holder [ebp+0x14] with the two registered lists at +0x140 and +0x148.
struct NetSlotHolder {
    uint32_t reserved_00[0x50];  // +0x0 .. +0x13F
    NetSlotNode *field_140;  // +0x140
    uint32_t reserved_144;  // +0x144
    NetSlotNode *field_148;  // +0x148
    NetSlotNode *field_14C;  // +0x14C
};
// Object [ebp+0x10] whose +0x118 counter indexes the record's 0x74 array.
struct NetSlotIndex {
    uint32_t reserved_00[0x46];  // +0x0
    uint32_t field_118;      // +0x118
};
extern int32_t __ftol2(float value);  // 0x008F1A20
// --- 0x005F98B0 checkAlive poll --------------------------------------------
struct NetGameServerState {
    uint32_t reserved_00;        // +0x0
    uint32_t field_04;           // +0x4
    uint32_t reserved_08[0xC];    // +0x8 .. +0x37
    uint32_t field_38;           // +0x38 time low
    uint32_t field_3C;           // +0x3C time high
    uint32_t reserved_40[5];     // +0x40 .. +0x53
    uint32_t field_54;           // +0x54
    uint32_t reserved_58[1];    // +0x58
    uint32_t reserved_5C;       // +0x5C
    uint8_t field_5E;           // +0x5E
    uint8_t reserved_5F;        // +0x5F
    uint32_t field_60;           // +0x60
    uint32_t field_64;           // +0x64 boot phase
    uint32_t field_68;           // +0x68 sub-state
    uint32_t reserved_6C;        // +0x6C
    uint32_t field_70;           // +0x70
    uint32_t field_74;           // +0x74
    uint32_t field_78;           // +0x78
    uint32_t reserved_7C[0x3A];  // +0x7C .. +0x163
    uint8_t field_165;           // +0x165
    uint8_t reserved_166[6];     // +0x166 .. +0x16B
    uint32_t field_16C;          // +0x16C
    uint32_t reserved_170_0;     // +0x170
    uint8_t field_172;           // +0x172 (the +0x170 dword above overlaps it)
    uint8_t reserved_173[0x1D];  // +0x173 .. +0x18F
    uint32_t field_190;          // +0x190
    uint8_t reserved_194[0xE];   // +0x194 .. +0x1A1
    uint8_t field_1A2;           // +0x1A2
    uint8_t reserved_1A3[8];     // +0x1A3 .. +0x1AA
    uint8_t field_1AB;           // +0x1AB
    uint8_t field_1AC;           // +0x1AC
    uint8_t reserved_1AD[3];     // +0x1AD
    uint32_t field_1B0;          // +0x1B0 elapsed counter
    uint32_t field_1B4;          // +0x1B4
    uint32_t reserved_1B8;       // +0x1B8
    uint32_t field_1BC;          // +0x1BC poll counter
    uint32_t field_1C0;          // +0x1C0 state
    uint32_t reserved_1C4[0x22E];  // +0x1C4 .. +0xA7B
    uint32_t field_A7C;          // +0xA7C error record index
    uint32_t field_A80;          // +0xA80
    uint32_t field_A84;          // +0xA84
    uint32_t reserved_A88;       // +0xA88
    uint32_t field_A8C;          // +0xA8C
    uint32_t reserved_A90[0x11];  // +0xA90 .. +0xAD3
    uint32_t field_AD4;          // +0xAD4
    uint32_t field_AD8;          // +0xAD8
    uint32_t field_ADC;          // +0xADC
    uint32_t field_AE0;          // +0xAE0
    uint32_t reserved_AE4[0x2C];  // +0xAE4 .. +0xB93
    uint32_t field_B94;          // +0xB94
    uint32_t field_B98;          // +0xB98 task/progress object
    uint32_t field_B9C;          // +0xB9C primary state
    uint32_t field_BA0;          // +0xBA0 shutdown counter
    uint32_t field_BA4;          // +0xBA4
    uint8_t field_BA8;           // +0xBA8
    uint8_t field_BA9;           // +0xBA9
    uint8_t reserved_BAA[2];     // +0xBAA
    uint32_t field_BAC;          // +0xBAC
    uint32_t field_BB0;          // +0xBB0
    uint32_t field_BB4;          // +0xBB4
    uint32_t field_BB8;          // +0xBB8
    uint8_t reserved_BBC[8];     // +0xBBC .. +0xBC3
    uint8_t field_BC4;           // +0xBC4
    uint8_t field_BC5;           // +0xBC5
    uint8_t reserved_BC6[0xE];   // +0xBC6 .. +0xBD3
    uint8_t field_BD4;           // +0xBD4
    uint8_t reserved_BD5[3];     // +0xBD5 .. +0xBD7
    uint32_t field_BD8;          // +0xBD8
};
struct NetSessionObject {
    uint32_t field_00;  // +0x0
};
struct NetServerRoot {
    uint32_t reserved_00[3];  // +0x0
    uint32_t field_0C;       // +0xC
};
struct NetServerSession {
    uint32_t reserved_00[0x15];  // +0x0
    uint32_t waitSlot_54;   // +0x54
};
struct NetWaitState {
    uint32_t reserved_00[7];  // +0x0
    uint32_t field_1C;      // +0x1C result code
    uint32_t reserved_20[0x69];  // +0x20 .. +0xC3
    uint32_t field_C4;      // +0xC4 wait handle
    uint32_t reserved_C8[0x421];  // +0xC8 .. +0x114F
    uint32_t field_114C;    // +0x114C
};
struct NetRequestObject {
    uint32_t reserved_00[0xB];  // +0x0
    uint32_t field_2C;      // +0x2C
};
extern int (*g_waitForSingleObject)(uint32_t handle, uint32_t milliseconds);  // 0x009431C0
extern int (*g_releaseMutex)(uint32_t handle);  // 0x00943180
extern uint32_t g_serverRoot;   // 0x00EC2A28
extern uint32_t g_netRequest;   // 0x00EC2A00
extern uint32_t g_netSession;   // 0x00EC2A0C
extern uint32_t g_raceSetting;  // 0x00A7AF18
extern const char g_logCheckAlive[];  // 0x009B50B8
extern const char g_logBootTimeout[];  // 0x009B50E0
extern const char g_logAliveOk[];  // 0x009B510C
extern const char g_logAliveFail[];  // 0x009B5134
extern const char g_logStateError[];  // 0x009B5158
extern const char g_logPollTimeout[];  // 0x009B5188
extern const char g_logError[];  // 0x009B508C
extern uint32_t g_manager;     // 0x00EAF4B4
extern uint32_t g_serverState;  // 0x00EC2A08
// --- 0x00601EC0 game-server state init --------------------------------------
// 0x1C-byte event node allocated in the init and linked into the queue.
struct NetEventNode {
    uint32_t field_00;  // +0x0 kind 0x1E
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8 previous link
    uint32_t field_0C;  // +0xC next link
    uint32_t field_10;  // +0x10 owning state object
    uint32_t field_14;  // +0x14 handler 0x00604920
    uint32_t field_18;  // +0x18
};
struct NetEventQueue {
    uint32_t reserved_00[0x400];  // +0x0 .. +0xFFF
    uint32_t field_F00;  // +0xF00 head
    uint32_t field_F04;  // +0xF04 tail
};
struct NetManager {
    uint32_t reserved_00;  // +0x0
    uint32_t field_04;     // +0x4 event queue owner
};
// [state+0x190] -> +0x34 -> four bytes at +0x19..+0x1C.
struct NetStateVector {
    uint32_t reserved_00[0xD];  // +0x0
    uint32_t field_34;      // +0x34
};
struct NetStateHeader {
    uint32_t reserved_00[6];  // +0x0
    uint8_t field_19;       // +0x19
    uint8_t field_1A;       // +0x1A
    uint8_t field_1B;       // +0x1B
    uint8_t field_1C;       // +0x1C
};
// --- 0x00603830 boot privilege elevation / server-state machine -------------
// g_networkRoot object: float time at +0xC and +0x10.
struct NetNetworkRoot {
    uint32_t reserved_00[3];  // +0x0
    float field_0C;          // +0xC
    float field_10;         // +0x10
};
// g_authContext object: flag byte at +0x35.
struct NetAuthContext {
    uint32_t reserved_00[0xD];  // +0x0
    uint8_t field_35;        // +0x35
};
// g_serverObject -> [0] -> +0xCDC.
struct NetServerChild {
    uint32_t reserved_00[0x337];  // +0x0 .. +0xCDB
    uint8_t field_CDC;      // +0xCDC
};
// g_eventObject -> vtable -> slot 3 at +0xC.
struct NetVtableHolder {
    void **vtable_00;  // +0x0
};
extern uint32_t (*g_getCurrentProcess)();  // 0x009431F8
extern int (*g_openProcessToken)(uint32_t process, uint32_t access, void *token);  // 0x00943000
extern int (*g_closeHandle)(uint32_t handle);  // 0x009431A4
extern int (*g_lookupPrivilegeValueW)(const wchar_t *system, const wchar_t *name,
                                      void *luid);  // 0x00943004
extern int (*g_adjustTokenPrivileges)(void *token, int disableAll, void *newState,
                                      uint32_t bufferLength, void *prevState,
                                      uint32_t *returnLength);  // 0x00943008
extern int (*g_exitWindowsEx)(uint32_t flags, uint32_t reason);  // 0x00943668
extern int64_t (*g_time64)(int64_t *timer);  // 0x009433AC
extern const char g_text_9B2398[];  // 0x009B2398
extern const char g_text_9B599C[];  // 0x009B599C
extern const char g_text_9B59A4[];  // 0x009B59A4
extern const char g_text_9B59D0[];  // 0x009B59D0
extern const char g_text_9B59E4[];  // 0x009B59E4
extern const char g_text_9B5A10[];  // 0x009B5A10
extern const char g_text_9B5A3C[];  // 0x009B5A3C
extern const char g_text_9B5A50[];  // 0x009B5A50
extern double g_timeThreshold;  // 0x00A178D0 compared with the +0xC time
extern uint32_t g_objectList;    // 0x00AAAC3C
extern uint32_t g_eventObject;   // 0x00EAEE60
extern uint32_t g_authContext;   // 0x00EC29C8
extern uint32_t g_serverObject;  // 0x00EC2A04
extern uint32_t g_playerState;   // 0x00EC2A10
extern uint32_t g_networkRoot;   // 0x00EC29FC
// --- 0x00621FF0 proximity mix update ---------------------------------------
struct NetMixObject {
    void **vtable_00;       // +0x0
    uint32_t reserved_04[0xC9];  // +0x4 .. +0x327
    uint32_t field_328;     // +0x328
    uint32_t reserved_32C[0xA];  // +0x32C .. +0x353
    float field_354[3];     // +0x354
};
struct NetProximityEntry {
    NetMixObject *field_00;  // +0x0
    NetMixObject *field_04;  // +0x4
};
struct NetProximityOwner {
    uint32_t reserved_00[0x26];  // +0x0 .. +0x97
    NetProximityEntry entries_98[4];  // +0x98 .. +0xB7
    float field_B8;         // +0xB8 written back with the attenuation
};
struct NetAudioObject {
    uint32_t reserved_00[0xA7];  // +0x0 .. +0x29B
    float field_29C;        // +0x29C radius squared
    float field_2A0;        // +0x2A0 reference gain
};
extern uint32_t g_audioObject;  // 0x00EAED9C
// --- 0x0065B540 car-base update --------------------------------------------
struct clMakeCarBase {
    void **vtable_00;       // +0x0
    uint32_t reserved_04[0x32];  // +0x4 .. +0xCB
    uint32_t field_CC;      // +0xCC object holding the speed source
    uint32_t reserved_D0[7];  // +0xD0 .. +0xEB
    uint32_t field_EC;      // +0xEC bit-array base
    uint32_t field_F0;      // +0xF0 bit-array divisor
    uint32_t reserved_F4[0x95];  // +0xF4 .. +0x347
    uint8_t field_348;      // +0x348
    uint8_t reserved_349[0x5F];  // +0x349 .. +0x3A7
    uint32_t field_3A8;     // +0x3A8 mode
    uint32_t reserved_3AC[2];  // +0x3AC .. +0x3B3
    float field_3B4;       // +0x3B4
    uint32_t reserved_3B8;  // +0x3B8
    float field_3BC;       // +0x3BC
    uint32_t reserved_3C0[0xA];  // +0x3C0 .. +0x3E7
    uint32_t field_3E8;     // +0x3E8 counter low
    uint32_t field_3EC;     // +0x3EC counter high
    uint8_t field_3F0;      // +0x3F0
    uint8_t reserved_3F1[0x3F];  // +0x3F1 .. +0x42F
    float field_430;       // +0x430
    uint8_t field_434;      // +0x434
    uint8_t reserved_435[0x57];  // +0x435 .. +0x48B
    uint32_t field_48C;     // +0x48C
    uint32_t field_490;     // +0x490
    uint32_t reserved_494[0xDF];  // +0x494 .. +0x80F
    uint32_t field_810;     // +0x810
    uint32_t reserved_814[0xBA];  // +0x814 .. +0xAFB
    uint32_t field_AFC;     // +0xAFC
    uint32_t field_B00;     // +0xB00
    uint32_t reserved_B04[1];  // +0xB04
    uint32_t field_B08;     // +0xB08
};
struct clMakeCarBaseLink {
    uint32_t reserved_00[0x1F];  // +0x0 .. +0x7B
    uint32_t field_7C;     // +0x7C
};
struct NetCarSetting {
    uint32_t reserved_00[8];  // +0x0
    uint32_t field_20;     // +0x20
};
struct NetCarTracker {
    uint32_t reserved_00[0x9B];  // +0x0 .. +0x26B
    uint32_t field_26C;    // +0x26C
};
struct NetCarDisplay {
    uint32_t reserved_00[0x9F];  // +0x0 .. +0x27B
    uint32_t field_27C;    // +0x27C
};
extern int (*g_queryPerformanceCounter)(int64_t *counter);  // 0x00943190
extern float g_float991618;  // 0x00991618
extern float g_float992374;  // 0x00992374
extern float g_float99239C;  // 0x0099239C
extern float g_float992668;  // 0x00992668
extern double g_doubleA17880;  // 0x00A17880
extern double g_doubleA17898;  // 0x00A17898
extern uint32_t g_carSetting;  // 0x00EAEEA4
extern uint32_t g_carTracker;  // 0x00EAEEB8
extern uint32_t g_carDisplay;  // 0x00EAEE5C
extern uint8_t g_modeFlag;      // 0x00EB90A8
// --- 0x00667FE0 rival-car item update ---------------------------------------
struct clRivalCarItem {
    uint32_t reserved_00[0x75];  // +0x0 .. +0x1D3
    uint32_t field_1D4;     // +0x1D4
};
struct clRivalCarSource {
    void **vtable_00;       // +0x0
    uint32_t reserved_04[0x10];  // +0x4 .. +0x43
    uint32_t field_44;      // +0x44
    uint32_t reserved_48[6];  // +0x48 .. +0x5F
    uint32_t field_60;      // +0x60
};
struct clRivalCar {
    uint32_t reserved_00[0x33];  // +0x0 .. +0xCB
    uint32_t field_CC;      // +0xCC clRivalCarItem or null
    uint32_t reserved_D0[0x2DD];  // +0xD0 .. +0xC43
    uint32_t field_C44;     // +0xC44 clRivalCarSource
    uint32_t reserved_C48[0x36];  // +0xC48 .. +0xD1F
    uint32_t field_D20;     // +0xD20
    uint32_t reserved_D24[3];  // +0xD24 .. +0xD2F
    uint32_t field_D30;     // +0xD30 item count
};
struct clRivalCarArg {
    uint32_t reserved_00[0x33];  // +0x0 .. +0xCB
    uint32_t field_CC;      // +0xCC
};
struct NetCarEffectVec {
    float field_00;  // +0x0
    float field_04;  // +0x4
    float field_08;  // +0x8
    float field_0C;  // +0xC
    float field_10;  // +0x10
    float field_14;  // +0x14
    float field_18;  // +0x18
    float field_1C;  // +0x1C
};
extern uint32_t g_carObject;   // 0x00EAEE98
extern double g_doubleA177D8;  // 0x00A177D8
// --- 0x006756A0 clone-kart profile dump format strings ---------------------
extern const char g_text9BEC20[];  // 0x009BEC20
extern const char g_text9BEC70[];  // 0x009BEC70
extern const char g_text9BEC88[];  // 0x009BEC88
extern const char g_text9BEC9C[];  // 0x009BEC9C
extern const char g_text9BECB0[];  // 0x009BECB0
extern const char g_text9BECC4[];  // 0x009BECC4
extern const char g_text9BECD8[];  // 0x009BECD8
extern const char g_text9BECEC[];  // 0x009BECEC
extern const char g_text9BED00[];  // 0x009BED00
extern const char g_text9BED14[];  // 0x009BED14
extern const char g_text9BED28[];  // 0x009BED28
extern const char g_text9BED3C[];  // 0x009BED3C
extern const char g_text9BED50[];  // 0x009BED50
extern const char g_text9BED64[];  // 0x009BED64
extern const char g_text9BED78[];  // 0x009BED78
extern const char g_text9BED8C[];  // 0x009BED8C
extern const char g_text9BEDA0[];  // 0x009BEDA0
extern const char g_text9BEDB4[];  // 0x009BEDB4
extern const char g_text9BEDC8[];  // 0x009BEDC8
extern const char g_text9BEDDC[];  // 0x009BEDDC
extern const char g_text9BEDF8[];  // 0x009BEDF8
extern const char g_text9BEE0C[];  // 0x009BEE0C
extern const char g_text9BEE20[];  // 0x009BEE20
extern const char g_text9BEE34[];  // 0x009BEE34
extern const char g_text9BEE48[];  // 0x009BEE48
extern const char g_text9BEE5C[];  // 0x009BEE5C
// --- 0x0069FE40 play-data object constructor -----------------------------
struct NetPlaydataObject {
    uint32_t reserved_000[50];  // +0x0 .. +0xC7
    uint32_t field_C8;  // +0xC8
    uint32_t field_CC;  // +0xCC
    uint32_t field_D0;  // +0xD0
    uint32_t field_D4;  // +0xD4
    uint32_t field_D8;  // +0xD8
    uint32_t reserved_0DC[1];  // +0xDC .. +0xDF
    uint32_t field_E0;  // +0xE0
    uint32_t field_E4;  // +0xE4
    uint32_t field_E8;  // +0xE8
    uint32_t field_EC;  // +0xEC
    uint32_t field_F0;  // +0xF0
    uint32_t field_F4;  // +0xF4
    uint32_t field_F8;  // +0xF8
    uint32_t reserved_0FC[8];  // +0xFC .. +0x11B
    uint32_t field_11C;  // +0x11C
    uint32_t field_120;  // +0x120
    uint32_t field_124;  // +0x124
    uint32_t field_128;  // +0x128
    uint32_t field_12C;  // +0x12C
    uint32_t field_130;  // +0x130
    uint32_t field_134;  // +0x134
    uint32_t field_138;  // +0x138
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
    uint32_t field_164;  // +0x164
    uint32_t field_168;  // +0x168
    uint32_t field_16C;  // +0x16C
    uint32_t field_170;  // +0x170
    uint32_t field_174;  // +0x174
    uint32_t field_178;  // +0x178
    uint32_t field_17C;  // +0x17C
    uint32_t field_180;  // +0x180
    uint32_t field_184;  // +0x184
    float field_188;  // +0x188
    uint32_t field_18C;  // +0x18C
    uint32_t field_190;  // +0x190
    uint32_t field_194;  // +0x194
    uint32_t field_198;  // +0x198
    uint32_t field_19C;  // +0x19C
    uint32_t field_1A0;  // +0x1A0
    uint32_t field_1A4;  // +0x1A4
    uint32_t field_1A8;  // +0x1A8
    uint32_t field_1AC;  // +0x1AC
    uint32_t field_1B0;  // +0x1B0
    uint32_t reserved_1B4[2];  // +0x1B4 .. +0x1BB
    uint32_t field_1BC;  // +0x1BC
    uint32_t field_1C0;  // +0x1C0
    uint32_t field_1C4;  // +0x1C4
    uint32_t field_1C8;  // +0x1C8
    uint32_t field_1CC;  // +0x1CC
    uint32_t field_1D0;  // +0x1D0
    uint32_t field_1D4;  // +0x1D4
    uint32_t reserved_1D8[2];  // +0x1D8 .. +0x1DF
    uint32_t field_1E0;  // +0x1E0
    uint32_t field_1E4;  // +0x1E4
    uint32_t field_1E8;  // +0x1E8
    uint32_t field_1EC;  // +0x1EC
    uint32_t field_1F0;  // +0x1F0
    uint32_t field_1F4;  // +0x1F4
    uint32_t field_1F8;  // +0x1F8
    uint32_t field_1FC;  // +0x1FC
    uint32_t field_200;  // +0x200
    uint32_t field_204;  // +0x204
    uint32_t field_208;  // +0x208
    uint32_t field_20C;  // +0x20C
    uint32_t field_210;  // +0x210
    uint32_t field_214;  // +0x214
    uint32_t field_218;  // +0x218
    uint32_t field_21C;  // +0x21C
    uint32_t field_220;  // +0x220
    uint32_t field_224;  // +0x224
    uint32_t field_228;  // +0x228
    uint32_t field_22C;  // +0x22C
    uint32_t field_230;  // +0x230
    uint32_t field_234;  // +0x234
    uint32_t field_238;  // +0x238
    uint32_t field_23C;  // +0x23C
    uint32_t field_240;  // +0x240
    uint32_t field_244;  // +0x244
    uint32_t field_248;  // +0x248
    uint32_t field_24C;  // +0x24C
    uint32_t field_250;  // +0x250
    uint32_t field_254;  // +0x254
    uint32_t field_258;  // +0x258
    uint32_t field_25C;  // +0x25C
    uint32_t field_260;  // +0x260
    uint32_t field_264;  // +0x264
    uint32_t field_268;  // +0x268
    uint32_t field_26C;  // +0x26C
    uint32_t field_270;  // +0x270
    uint32_t field_274;  // +0x274
    uint32_t field_278;  // +0x278
    uint32_t field_27C;  // +0x27C
    uint32_t field_280;  // +0x280
    uint32_t field_284;  // +0x284
    uint32_t field_288;  // +0x288
    uint32_t field_28C;  // +0x28C
    uint32_t field_290;  // +0x290
    uint32_t field_294;  // +0x294
    uint32_t field_298;  // +0x298
    uint32_t field_29C;  // +0x29C
    uint32_t field_2A0;  // +0x2A0
    uint32_t field_2A4;  // +0x2A4
    uint32_t field_2A8;  // +0x2A8
    uint32_t field_2AC;  // +0x2AC
    uint32_t field_2B0;  // +0x2B0
    uint32_t reserved_2B4[7];  // +0x2B4 .. +0x2CF
    uint32_t field_2D0;  // +0x2D0
    uint32_t reserved_2D4[2];  // +0x2D4 .. +0x2DB
    uint32_t field_2DC;  // +0x2DC
    uint32_t field_2E0;  // +0x2E0
    uint32_t field_2E4;  // +0x2E4
    uint32_t field_2E8;  // +0x2E8

};
extern const char g_emptyString[];  // 0x0099CEA0
extern void *(*g_memmove)(void *dst, const void *src, uint32_t len);  // 0x009434BC
// --- 0x00707A60 network request configuration -------------------------------
struct NetRequestObject2 {
    uint32_t reserved_00[5];  // +0x0 .. +0x13
    uint32_t field_14;     // +0x14
    uint32_t field_18;     // +0x18
    uint32_t reserved_1C[0x44D];  // +0x1C .. +0x114F
    uint32_t field_1150;   // +0x1150
    uint32_t field_1154;   // +0x1154
    uint32_t field_1158;   // +0x1158
    uint32_t field_115C;   // +0x115C
    uint32_t reserved_1160[0x707];  // +0x1160 .. +0x187F
    uint32_t field_1880;   // +0x1880
    uint32_t field_1884;   // +0x1884
    uint32_t reserved_1888[2];  // +0x1888
    uint32_t field_1890;   // +0x1890
    uint32_t field_1894;   // +0x1894
    uint32_t reserved_1898[2];  // +0x1898
    uint32_t field_18A0;   // +0x18A0
    uint32_t field_18A4;   // +0x18A4
    uint32_t reserved_18A8[2];  // +0x18A8
    uint32_t field_18B0;   // +0x18B0
    uint32_t field_18B4;   // +0x18B4
};
extern void (*g_free)(uint32_t block);  // 0x00943480
extern uint32_t g_liveBlockCount;  // 0x00EAF02C
extern const char g_text_9B0E60[];  // 0x009B0E60
extern const char g_text_9B3404[];  // 0x009B3404
// --- 0x006C6720 scene-root initialiser --------------------------------------
struct NetSceneRoot {
    uint32_t reserved_00[5];   // +0x0 .. +0x13
    uint32_t field_14;         // +0x14
    uint32_t reserved_18[0x13];  // +0x18 .. +0x63
    uint32_t field_64;         // +0x64
    uint32_t reserved_68[0xB];  // +0x68 .. +0x93
    uint32_t field_94;         // +0x94
    uint32_t reserved_98[0x1B];  // +0x98 .. +0x103
    uint32_t field_104;        // +0x104
    uint32_t reserved_108[0x1A];  // +0x108 .. +0x16F
    uint32_t field_170;        // +0x170
    uint32_t reserved_174[0x2E];  // +0x174 .. +0x22B
    uint8_t field_22C;         // +0x22C
    uint8_t reserved_22D[0x10];  // +0x22D .. +0x23C
    uint32_t field_23D;        // +0x23D unaligned dword
    uint8_t field_241;         // +0x241
    uint32_t field_242;        // +0x242 unaligned dword
    uint16_t field_246;        // +0x246
    uint8_t field_248;         // +0x248
    uint8_t reserved_249;      // +0x249
    uint16_t field_24A;        // +0x24A
    uint32_t field_24C;        // +0x24C
    uint32_t field_250;        // +0x250
    uint16_t field_254;        // +0x254
    uint8_t field_256;         // +0x256
    uint8_t reserved_257[0x399];  // +0x257 .. +0x5EF
    uint32_t field_5F0;        // +0x5F0
    uint32_t field_5F4;        // +0x5F4
    uint32_t field_5F8;        // +0x5F8
    uint32_t field_5FC;        // +0x5FC
    uint32_t field_600;        // +0x600
    uint32_t field_604;        // +0x604
    uint32_t field_608;        // +0x608
    uint32_t field_60C;        // +0x60C
    uint32_t field_610;        // +0x610
    uint32_t field_614;        // +0x614
    uint32_t field_618;        // +0x618
    uint32_t field_61C;        // +0x61C
};
// --- 0x00677690 draw-object update -----------------------------------------
struct NetDrawObj {
    uint32_t field_00;     // +0x0
    uint32_t field_04;     // +0x4
    uint8_t field_08;      // +0x8
    uint8_t field_09;      // +0x9
    uint8_t reserved_0A[2];  // +0xA
    uint32_t field_0C;     // +0xC
    uint8_t field_10;      // +0x10
    uint8_t reserved_11[3];  // +0x11
    float field_14;       // +0x14
    float field_18;       // +0x18
    uint32_t reserved_1C[3];  // +0x1C .. +0x27
    float field_28;       // +0x28
    float field_2C;       // +0x2C
    float field_30;       // +0x30
};
struct NetDrawInner {
    uint32_t field_00;  // +0x0
};
struct NetDrawNode {
    void **vtable_00;   // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint8_t reserved_0C[0xD];  // +0xC .. +0x18
    uint8_t field_19;   // +0x19
};
struct NetDrawContext {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint8_t reserved_0C[0xD];  // +0xC .. +0x18
    uint8_t field_19;   // +0x19
};
// --- 0x00678180 car-model string copy --------------------------------------
struct NetCarRecord2 {
    uint32_t reserved_00[0x42];  // +0x0 .. +0x107
    uint32_t field_108;    // +0x108
    uint32_t reserved_10C[0x11];  // +0x10C .. +0x14F
    uint32_t field_150;    // +0x150 model mode
    uint32_t reserved_154[3];  // +0x154 .. +0x15F
    uint32_t field_160;    // +0x160 sub-key
};
struct NetModelSource {
    uint32_t field_00;  // +0x0
};
extern uint32_t g_modelTable[];        // 0x00A91820
extern uint32_t g_modelName_A91088[];  // 0x00A91088
extern uint32_t g_modelName_A910D0[];  // 0x00A910D0
extern uint32_t g_modelName_A91208[];  // 0x00A91208
extern uint32_t g_modelName_A91250[];  // 0x00A91250
extern uint32_t g_modelName_A91358[];  // 0x00A91358
extern uint32_t g_modelName_A913E8[];  // 0x00A913E8
extern uint32_t g_modelName_A91478[];  // 0x00A91478
extern uint32_t g_sequenceList[];      // 0x00A77D80
extern uint32_t g_netSequenceObject;   // 0x00EAEE58
extern uint32_t g_netModeObject;       // 0x00EAEE6C
extern uint32_t g_netJsonObject;       // 0x00EC29D0
// --- 0x00682A10 billboard matrix update -------------------------------------
struct NetBillboardOwner {
    uint32_t reserved_00[0x42];  // +0x0 .. +0x107
    uint32_t field_108;    // +0x108
};
extern uint32_t g_billboardIndex[];  // 0x009CD3D0
// --- 0x006A2970 pie-kart item act update ------------------------------------
struct NetPieKartAct {
    uint32_t reserved_00;   // +0x0
    uint8_t field_01;       // +0x1
    uint8_t reserved_02[2];  // +0x2
    uint32_t field_04;      // +0x4 current act kind
    uint8_t field_08;       // +0x8
    uint8_t reserved_09[3];  // +0x9
    uint32_t field_0C;      // +0xC
    uint32_t reserved_10[0x25];  // +0x10 .. +0xA3
    uint32_t field_A4;      // +0xA4
    uint32_t reserved_A8[0x23];  // +0xA8 .. +0x133
    uint32_t field_134;     // +0x134
    uint32_t reserved_138[0xD];  // +0x138 .. +0x16B
    uint32_t field_16C;     // +0x16C
    uint32_t reserved_170[0x1A];  // +0x170 .. +0x1D7
    uint32_t field_1D8;     // +0x1D8
    uint32_t reserved_1DC[7];  // +0x1DC .. +0x1F7
    uint32_t field_1F8;     // +0x1F8
    uint32_t reserved_1FC[0x72];  // +0x1FC .. +0x3C3
    uint32_t field_3C4;     // +0x3C4 state
};
struct NetItemSub {
    uint32_t reserved_00[0x11];  // +0x0 .. +0x43
    uint32_t field_44;      // +0x44 act kind
    uint32_t reserved_48[2];  // +0x48
    uint32_t field_50;      // +0x50 probed object
};
struct NetItemObsess {
    uint32_t reserved_00[0xD];  // +0x0 .. +0x33
    uint32_t field_34;      // +0x34
};
struct NetRoomObject {
    uint32_t reserved_00[0x539];  // +0x0 .. +0x14E3
    uint32_t field_14E4;     // +0x14E4
};
struct NetHudObject {
    uint32_t reserved_00[0x71];  // +0x0 .. +0x1C3
    uint32_t field_1C4;     // +0x1C4
};
extern uint32_t g_itemManager;   // 0x00EAEE90
extern uint32_t g_itemState;     // 0x00EAEE9C
extern uint32_t g_roomObject;    // 0x00EC2A3C
extern uint32_t g_hudObject;     // 0x00EBA760
extern uint32_t g_itemKindTable[];  // 0x009923D8
// --- 0x0066C750 car effect update -------------------------------------------
struct NetCarInner {
    uint32_t reserved_00[0x21A];  // +0x0 .. +0x867
    float field_868;       // +0x868
    float field_86C;       // +0x86C
    uint32_t reserved_870[2];  // +0x870
    uint32_t field_878;    // +0x878
};
struct NetCarEffectObject {
    uint32_t field_00;     // +0x0
    uint32_t reserved_04;  // +0x4
    uint32_t field_08;     // +0x8
    uint32_t field_0C;     // +0xC
    uint32_t reserved_10[0x23];  // +0x10 .. +0x9B
    uint32_t field_9C;     // +0x9C bit array
    uint32_t field_A0;     // +0xA0 divisor
    uint32_t field_A4;     // +0xA4
    uint32_t field_A8;     // +0xA8
    uint32_t field_AC;     // +0xAC
    uint32_t reserved_B0[0x85];  // +0xB0 .. +0x2C3
    uint32_t field_C4;     // +0xC4
    uint32_t field_C8;     // +0xC8
    uint32_t reserved_CC[0x98];  // +0xCC .. +0x32B
    uint32_t field_32C;    // +0x32C
    uint32_t field_330;    // +0x330
    uint32_t field_334;    // +0x334
    uint32_t field_338;    // +0x338
    uint32_t field_33C;    // +0x33C
    uint32_t field_340;    // +0x340
    uint32_t field_344;    // +0x344
    uint32_t field_348;    // +0x348
    uint32_t field_34C;    // +0x34C
    uint32_t field_350;    // +0x350
    uint32_t field_354;    // +0x354
    uint32_t field_358;    // +0x358
};
// Parameter block written at [esp+0x1C] (the 0x14/0x186 markers).
struct NetEffectParams {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t reserved_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    uint32_t field_24;  // +0x24
    uint32_t field_28;  // +0x28
    uint32_t field_2C;  // +0x2C
    uint32_t field_30;  // +0x30
    uint32_t reserved_34;  // +0x34
    float field_38;     // +0x38
    float field_3C;     // +0x3C
};
// --- 0x006B75D0 HUD effect base init ----------------------------------------
struct NetHudChild {
    uint32_t reserved_00[0x35];  // +0x0 .. +0xD3
    uint32_t field_D4;     // +0xD4
};
struct NetHudEffectBase {
    uint32_t reserved_00[5];  // +0x0 .. +0x13
    uint32_t field_14;      // +0x14
    uint32_t reserved_18[0x13];  // +0x18 .. +0x63
    uint32_t field_64;      // +0x64
    uint32_t reserved_68[0xD];  // +0x68 .. +0x9B
    uint32_t field_9C;      // +0x9C
    uint32_t field_A0;      // +0xA0
    uint32_t field_A4;      // +0xA4
    uint32_t field_A8;      // +0xA8
    uint32_t reserved_AC[0x48];  // +0xAC .. +0x1CB
    uint32_t field_1CC;     // +0x1CC
    uint32_t field_1D0;     // +0x1D0
    uint32_t field_1D4;     // +0x1D4
    uint32_t field_1D8;     // +0x1D8
    uint32_t reserved_1DC[2];  // +0x1DC
    uint32_t field_1E4;     // +0x1E4
    uint32_t reserved_1E8[8];  // +0x1E8 .. +0x207
    uint32_t field_208;     // +0x208
    uint32_t reserved_20C[2];  // +0x20C
    uint32_t field_214;     // +0x214
    uint32_t reserved_218[0xE];  // +0x218 .. +0x24F
    uint8_t reserved_250;    // +0x250
    uint8_t field_251;      // +0x251
    uint32_t reserved_252[0x20];  // +0x252 .. +0x2D1
    uint32_t field_2D4;     // +0x2D4
    uint32_t reserved_2D8[2];  // +0x2D8
    uint32_t field_2E0;     // +0x2E0
    uint32_t field_2E4;     // +0x2E4
    uint32_t reserved_2E8[5];  // +0x2E8 .. +0x2FB
    uint32_t field_2FC;     // +0x2FC
    uint32_t reserved_300[0xA];  // +0x300 .. +0x327
    uint32_t field_328;     // +0x328
};
extern uint32_t g_effectMode;    // 0x00EB8F88
extern uint32_t g_effectModeAux;  // 0x00EB8FA8
extern uint32_t g_effectTable_A9AEA8;  // 0x00A9AEA8
extern uint32_t g_effectTable_A9B0F0;  // 0x00A9B0F0
extern uint32_t g_effectTable_A9B338;  // 0x00A9B338
extern uint32_t g_effectTable_A9B390;  // 0x00A9B390
extern uint32_t g_keyTable_A9B3E8;  // 0x00A9B3E8
extern uint32_t g_keyTable_A9B3EC;  // 0x00A9B3EC
extern uint32_t g_keyTable_A9B3F0;  // 0x00A9B3F0
extern uint32_t g_keyTable_A9B3F4;  // 0x00A9B3F4
extern uint32_t g_modelTable_98EBE8;  // 0x0098EBE8
extern uint32_t g_netObject;     // 0x00EC3840
extern uint8_t g_raceSettingTable[];  // 0x00EB92D0
extern uint32_t g_itemManager2;  // 0x00EAEE7C
extern uint32_t g_itemManager3;  // 0x00EAEE80
extern uint32_t g_itemManager4;  // 0x00EAEEA0
extern const char g_text9B0EB4[];  // 0x009B0EB4
#pragma pack(pop)
    }
}
