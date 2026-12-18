// ---------------------------------------------------------------------------
// CHandle.h - the 0x0075xxxx/0x007Dxxxx/0x007Fxxxx engine object family and
// its singleton (group CHandle of the B09-core partition).
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md. The symbol map
// files these under "CHandle"; the roles below are LIKELY, named from the
// fields each function touches. The singleton at 0x00EAEE6C and the render
// global at 0x00EC2A08 are reached by address, with their offsets kept in
// comments (the checker only verifies this-relative offsets).
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
struct SlotProviderVtable;
// Engine singleton (identity not established) and the render global.
extern void *g_engine;                 // 0x00EAEE6C
extern void *g_renderGlobal;           // 0x00EC2A08
// Virtual function slots reached through fixed table addresses.
extern void (*g_vfnA6214C)();          // 0x00A6214C
extern void (*g_vfnA62148)();          // 0x00A62148
extern void *g_dispatchA621D8[];       // 0x00A621D8
void Sub790F40();                     // 0x00790F40
s32 Sub7B65C0();                      // 0x007B65C0
void Sub7FB330(u32 stackArg);          // 0x007FB330 (EAX = 2 at the call)
// Polymorphic view of an object whose vtable slot is called through a table.
struct VfnObject {
    virtual void Slot();
};
// ---------------------------------------------------------------------------
// EngineSub - one broad layout mirror for the objects these functions run on
// (0x0075xxxx / 0x007Dxxxx / 0x007Fxxxx). Only the offsets each function
// touches are named.
// ---------------------------------------------------------------------------
struct EngineSub {
    void SetMode3();                   // 0x007D58B0 (this in ESI = singleton+0x14)
    void SetMode2();                   // 0x007D5DB0 (this in ESI = singleton+0x14)
    void ResetMarker();                // 0x00786F00 (this in EAX)
    void CheckSlotState();             // 0x0075E2F0 (this in ECX)
    void AdvanceCounter();             // 0x00763900 (this in EDI)
    void CheckSubState();              // 0x0075A7E0 (this in ECX)
    void NotifySubsystem();            // 0x007FC410 (this in ESI = eax at entry)

    u32 field14;                       // +0x14 (singleton sub-object pointer)
    u32 field34;                       // +0x34
    u32 field38;                       // +0x38
    u32 field3C;                       // +0x3C
    u32 field40;                       // +0x40
    u32 field470;                      // +0x470
    float field47Cf;                   // +0x47C
    u8 field480;                       // +0x480
    u8 field481;                       // +0x481
    float field84f;                    // +0x84
    u8 field88;                        // +0x88
    u8 field89;                        // +0x89
    u32 fieldC0;                       // +0xC0
    u32 fieldC4;                       // +0xC4
    u8 fieldEBD;                       // +0xEBD
    u8 fieldEC0;                       // +0xEC0
    u8 fieldEC2;                       // +0xEC2
    u32 field1088;                     // +0x1088
    u32 field1090;                     // +0x1090
    u32 field1098;                     // +0x1098
    u32 field10A0;                     // +0x10A0
};
// 0x005F9D10 - increments the counter at [[[0x00EC2A08]+0x190]+0x3C]+0x7AC
// and clamps it to 0x3E7. No this register: every object is reached from the
// render global.
void BumpCounter();
// ---------------------------------------------------------------------------
// Guest globals (one spelling per address across the batch)
// ---------------------------------------------------------------------------
extern void *g_sequenceManager;        // 0x00EAEE58  clSequenceManager (pilot)
extern void *g_playdata;               // 0x00EAEE5C  play-data singleton
extern void *g_sceneManager;           // 0x00EAEE6C  clSceneManager (pilot)
extern void *g_netService;             // 0x00EAEE70  net/menu service object
extern void *g_usbDongle;              // 0x00EC2A04
extern void *g_cardService;            // 0x00EC2A0C  card service (D09)
extern void *g_raceSettings;           // 0x00EC2A28  race settings (see RaceSettings)
extern void *g_netGlobalA;             // 0x00EC2A34  handle-table owner
extern void *g_displayConfig;          // 0x00EC3738
extern void *g_cardVendor;             // 0x00EC3734
extern void *g_bootGateObject;         // 0x00EAF4BC
extern void *g_errorQueue;             // 0x00AAAC3C
extern void *g_globalEC3758;           // 0x00EC3758
extern void *g_eaeeb8;                // 0x00EAEEB8  sound-event record target
extern u32 g_eaef64;                  // 0x00EAEF64
extern float g_ebf328[];              // 0x00EBF328  per-index float table
extern u8 g_eventMode;                 // 0x00EAD0D0  event/offline mode byte
extern u32 g_chandleTypeId;            // 0x00EAFA0C  type id compared by CHandle
extern u8 g_soundEnabled;              // 0x00EAF507  audio feature byte
extern u32 g_displayState;             // 0x00EB8FE4  base of the state block
extern void *g_eaf4a4;                // 0x00EAF4A4
extern void (*g_sceneDispatchTable[])(); // 0x00A77B94  [scene mode] -> slot
// Virtual slots reached through fixed table addresses (guest thiscall, ECX).
extern void (*g_modeTable[])(void *); // 0x00A621D8  [mode] -> slot (this in ECX)
extern void (*g_modeSlotA6214C)();     // 0x00A6214C
extern void (*g_modeSlotA62148)();     // 0x00A62148
extern void (*g_modeSlotA62150)();     // 0x00A62150
extern void (*g_modeSlotA62154)();     // 0x00A62154
extern void (*g_modeSlotA6215C)();     // 0x00A6215C
extern void (*g_modeSlotA62164)();     // 0x00A62164
extern void (*g_modeSlotA62168)();     // 0x00A62168
extern void (*g_modeSlotA6216C)();     // 0x00A6216C
extern void (*g_modeSlotA62184)();     // 0x00A62184
extern void (*g_modeSlotA62194)();     // 0x00A62194
extern void (*g_modeSlotA6219C)();     // 0x00A6219C
extern void (*g_modeSlotA621BC)();     // 0x00A621BC
// ---------------------------------------------------------------------------
// nus3::CHandle - CONFIRMED 0x14-byte handle (type corpus).
//
//   +0x00 vtable      live table 0x009B3708, base 0x009B3700 after release
//   +0x04 target      refcounted target object; its refcount is at +0x1C
//   +0x08 target_type type/class id, compared with g_chandleTypeId
//   +0x0C magic       0x00876500 written by every constructor
//   +0x10 valid       byte flag, cleared by ctor and release
// ---------------------------------------------------------------------------
struct CHandle {
    void *vtable;                     // +0x00
    void *target;                     // +0x04
    u32 target_type;                  // +0x08
    u32 magic;                        // +0x0C
    u8 valid;                         // +0x10
    u8 pad[3];                        // +0x11..0x14
};
constexpr u32 kCHandleMagic = 0x00876500;
constexpr u32 kCHandleVtableBase = 0x009B3700;
constexpr u32 kCHandleVtableLive = 0x009B3708;
constexpr u32 kCHandleError = 0x80000019;
// The target's refcount word (type corpus: [target+0x1C]).
struct CHandleTarget {
    void *targetVtable;               // +0x00
    u32 field04;                      // +0x04
    u32 field08;                      // +0x08
    u32 pad0C[4];                     // +0x0C
    u32 refCount;                     // +0x1C
};
// Target-side interface the handle calls through its vtable (guest slot
// indices in the comments; only the slots this group uses are named).
struct CHandleTargetVtable {
    void (*release)(CHandleTarget *self);              // slot 0
    void (*slot1)(CHandleTarget *self);                // slot 1
    bool (*isLive)(CHandleTarget *self);               // slot 2
    void (*slot3)(CHandleTarget *self);                // slot 3
    void (*slot4)(CHandleTarget *self);                // slot 4
    void (*slot5)(CHandleTarget *self);                // slot 5
    void (*slot6[31])(CHandleTarget *self);            // slots 6..36
    s32 (*acquire)(CHandleTarget *self, ...); // slot 37 (byte 0x94): call sites differ in argument count
};
// ---------------------------------------------------------------------------
// Render global [0x00EC2A08]
// ---------------------------------------------------------------------------
struct RenderNode {
    u8 flag19;                        // +0x19
    u8 flag1A;                        // +0x1A
    u8 pad1B[5];                      // +0x1B
    u32 field20;                      // +0x20
};
struct RenderCounter {
    u32 frame7AC;                     // +0x7AC
    u32 counter3AC;                   // +0x3AC
    u32 field798;                     // +0x798
    u8 flag9E0;                       // +0x9E0
    u8 flag9E1;                       // +0x9E1
};
struct RenderSlot {
    RenderNode *node34;               // +0x34
    u8 pad38[4];                      // +0x38
    RenderCounter *counter3C;         // +0x3C
};
struct RenderGlobal {
    u8 flag165;                       // +0x165
    u32 mode16C;                      // +0x16C
    RenderSlot *slot190;              // +0x190
    u8 flag198;                       // +0x198
    u8 flag1A8;                       // +0x1A8
    u8 flag1AA;                       // +0x1AA
    u8 flag1AB;                       // +0x1AB
};
// ---------------------------------------------------------------------------
// Scene manager [0x00EAEE6C] and its state sub-object at +0x14.
// The sub-object is the receiver of the mode dispatch table and of the
// 0x007FB820 / 0x007FC410 / 0x007FC470 helpers.
// ---------------------------------------------------------------------------
struct SceneState {
    u8 pad00[0x1C];                   // +0x00
    void *field1C;                    // +0x1C  back pointer to this object
    u8 pad20[0xA4];                   // +0x20
    void *fieldC4;                    // +0xC4  waitable handle (wait/release)
    u8 padC8[0x388];                  // +0xC8
    void *field450;                   // +0x450  sub-object with a vtable at +0x00
    u8 pad454[0x1C];                  // +0x454
    u32 field470;                     // +0x470  last reported value
    u8 pad474[0xC];                   // +0x474
    u16 word480;                      // +0x480
    u8 flag482;                       // +0x482
    u8 flag483;                       // +0x483
    u8 pad484[0xA30];                 // +0x484
    u32 fieldEB4;                     // +0xEB4  pending value
    u8 padEB8[5];                     // +0xEB8
    u8 fieldEBD;                      // +0xEBD
    u8 padEBE[2];                     // +0xEBE
    u8 flagEC0;                       // +0xEC0
    u8 padEC1[1];                     // +0xEC1
    u8 flagEC2;                       // +0xEC2
    u8 padEC3[1];                     // +0xEC3
    u8 flagEC4;                       // +0xEC4
    u8 padEC5[0x1C3];                 // +0xEC5
    u32 state1088;                    // +0x1088
    u32 state1090;                    // +0x1090
    u32 state1098;                    // +0x1098
    s32 mode10A0;                     // +0x10A0
    u8 pad10A4[0x7DC];                // +0x10A4
    u32 *vectorA_begin;               // +0x1880  stride 0x14
    u32 *vectorA_end;                 // +0x1884
    u32 *vectorB_begin;               // +0x1890  stride 0x14
    u32 *vectorB_end;                 // +0x1894
    u32 *vectorC_begin;               // +0x18A0  stride 0x08
    u32 *vectorC_end;                 // +0x18A4
    u32 *vectorD_begin;               // +0x18B0  stride 0x08
    u32 *vectorD_end;                 // +0x18B4

    // Dispatch g_modeTable[mode] with this in ECX when a mode is set.
    void DispatchModeSlot();
};
struct SceneManager {
    void *sub14;                      // +0x14  SceneState *
    u8 flag6B;                        // +0x6B
    u8 flag7D;                        // +0x7D
    u8 flagC5;                        // +0xC5
    u32 fieldD4;                      // +0xD4
};
// ---------------------------------------------------------------------------
// Sequence manager [0x00EAEE58] (clSequenceManager, pilot layout).
// ---------------------------------------------------------------------------
struct SequenceManager {
    u32 selector40;                   // +0x40
    u8 flag50;                        // +0x50
};
// ---------------------------------------------------------------------------
// Play data [0x00EAEE5C] - the handle table lives at +0xF5C (dword indices).
// ---------------------------------------------------------------------------
struct Playdata {
    u32 field94;                      // +0x94
    u32 field98;                      // +0x98
    u32 field108;                     // +0x108
    u32 table2278[0x15];              // +0x2278  index -> value
    u32 table22CC[0x15];              // +0x22CC  index -> value
    u32 table231C[0x15];              // +0x231C  index -> value
    u32 table2534[0x1E];              // +0x2534  index -> value
    u32 table25AC[0x52];              // +0x25AC  index -> value
    u8 flag26F4;                      // +0x26F4
};
// ---------------------------------------------------------------------------
// Display configuration [0x00EC3738]
// ---------------------------------------------------------------------------
struct DisplayConfig {
    u8 pad00[0x20];                   // +0x00
    void *buffer20;                   // +0x20
    u8 pad24[0xCC];                   // +0x24
    u32 fieldF0;                      // +0xF0
    u32 fieldFC;                      // +0xFC
    u32 field108;                     // +0x108
};
// ---------------------------------------------------------------------------
// Card vendor [0x00EC3734]
// ---------------------------------------------------------------------------
struct CardVendor {
    u32 field04;                      // +0x04
    u8 flag116;                       // +0x116
    u8 flag11A;                       // +0x11A
};
// ---------------------------------------------------------------------------
// Net service [0x00EAEE70]
// ---------------------------------------------------------------------------
struct NetService {
    u32 field90;                      // +0x90
    u32 field98;                      // +0x98
};
struct NetGlobalA {
    float field18f;                   // +0x18
};
// ---------------------------------------------------------------------------
// Boot gate object [0x00EAF4BC]
// ---------------------------------------------------------------------------
struct BootGateObject {
    u8 flag19;                        // +0x19
    u8 flag1A;                        // +0x1A
};
// ---------------------------------------------------------------------------
// Display state block [0x00EB8FE4]
// ---------------------------------------------------------------------------
struct DisplayState {
    u32 field00;                      // +0x00
    u32 field04;                      // +0x04
    u32 field08;                      // +0x08
    u8 flag0C;                        // +0x0C
    u8 flag0D;                        // +0x0D
    u8 flag0E;                        // +0x0E
};
// ---------------------------------------------------------------------------
// Shared step object of the 0x0075xxxx family: a counter pair, a state word
// and a state code.  Every function in the family reads a counter, compares
// it with a threshold, drives the scene mode and writes a state code.
// ---------------------------------------------------------------------------
struct CHandleStep {
    u32 counter2C;                    // +0x2C
    u8 flag32;                        // +0x32
    u32 counter34;                    // +0x34
    u32 counter38;                    // +0x38
    u32 state3C;                      // +0x3C
    u32 counter40;                    // +0x40
    u8 flag41;                        // +0x41
    u8 flag42;                        // +0x42
    u32 state44;                      // +0x44
    u32 stateC4;                      // +0xC4
};
// 0x00EC2A34 handle-table entry: stride 0x54, entries carry a 0x14 CHandle.
struct HandleTableEntry {
    u8 pad00[0x08];                   // +0x00
    void *handle08;                   // +0x08
    u8 pad0C[0x44];                   // +0x0C
    void *slot50;                     // +0x50
};
// ---------------------------------------------------------------------------
// Card-event object (0x006FD7F0): the service record at +0x0C owns the string
// and HTTP-path members.
// ---------------------------------------------------------------------------
struct HttpRequestPath {
    u32 field1150;                    // +0x1150
    u32 field1154;                    // +0x1154
};
struct CardEventData {
    void *field18;                    // +0x18
    void *field1C;                    // +0x1C
    void *field20;                    // +0x20
    void *field24;                    // +0x24
    u8 pad28[4];                      // +0x28
    HttpRequestPath *field2C;         // +0x2C
};
struct CardEvent {
    u8 pad00[0x0C];                   // +0x00
    CardEventData *field0C;           // +0x0C
};
// ---------------------------------------------------------------------------
// Card-handle owner (0x007C4B80): the embedded handle/service at +0x64.
// ---------------------------------------------------------------------------
struct CardServiceSlot {
    void (*slot0[5])(void *self);      // slots 0..4
    void (*slot5)(void *self, u32 id, u32 flag); // slot 5 (byte 0x14)
};
struct CardHandleOwner {
    u8 pad00[0x64];                   // +0x00
    void *field64;                    // +0x64
};
// ---------------------------------------------------------------------------
// CHandle event object (0x007A4C80): a service pointer at +0x64 and the
// CHandle-facing state words.
// ---------------------------------------------------------------------------
struct CHandleEvent {
    float field04f;                   // +0x04
    u8 field08;                       // +0x08
    void *field64;                    // +0x64
    u32 field8C;                      // +0x8C
    u32 fieldB8;                      // +0xB8
    u8 fieldBD;                       // +0xBD
    u32 fieldC0;                      // +0xC0
    u8 fieldCC;                       // +0xCC
    u32 fieldD4;                      // +0xD4
};
// ---------------------------------------------------------------------------
// Counter object used by 0x005FFE30.
// ---------------------------------------------------------------------------
struct CounterObject {
    u32 counter30;                    // +0x30
    u32 counter3A8;                   // +0x3A8
};
// ---------------------------------------------------------------------------
// Fade object (0x006F7C40): gate at +0x68, member at +0x4C.
// ---------------------------------------------------------------------------
struct FadeMember {
    u32 field108;                     // +0x108
};
struct FadeObject {
    u8 pad00[0x4C];                   // +0x00
    FadeMember *field4C;              // +0x4C
    u8 pad50[0x18];                   // +0x50
    u32 field68;                      // +0x68
};
// ---------------------------------------------------------------------------
// Step-family entry points (the 0x0075xxxx members of group CHandle).
// ---------------------------------------------------------------------------
void CHandleMember_007561C0(CHandleStep *self);
void CHandleMember_007562C0(CHandleStep *self);
void CHandleMember_00756370(CHandleStep *self);
void CHandleMember_00756FD0(CHandleStep *self);
void CHandleMember_00757400(CHandleStep *self);
void CHandleMember_00757AF0(CHandleStep *self);
void CHandleMember_00758090(CHandleStep *self);
void CHandleMember_007584B0(CHandleStep *self);
void CHandleMember_007585D0(CHandleStep *self);
void CHandleMember_00758750(CHandleStep *self);
void CHandleMember_00758870(CHandleStep *self);
void CHandleMember_00759800(CHandleStep *self);
void CHandleMember_00759F70(CHandleStep *self);
void CHandleMember_0075A350(CHandleStep *self);
void CHandleMember_0075A4F0(CHandleStep *self);
void CHandleMember_0075A6E0(CHandleStep *self);
void CHandleMember_0075ACA0(CHandleStep *self);
void CHandleMember_0075C200(CHandleStep *self);
void CHandleMember_0075DDC0(CHandleStep *self);
void CHandleMember_0075DFB0(CHandleStep *self);
void CHandleMember_0075E160(CHandleStep *self);
void CHandleMember_00763950(CHandleStep *self);
void CHandleVtableInit_007A4C80(CHandleEvent *self);
void CHandleVtableInit_0078A480(void *object);
// ---------------------------------------------------------------------------
// Guest helpers called by this group (stubs; bodies outside the slice).
// ---------------------------------------------------------------------------
void ForwardToSub4B75D0(void *owner, u32 value);  // 0x004B75D0  ECX/EDX carry self/type tag
s32 SceneQueryStatus();                            // 0x007FB820  this = SceneState
void SceneFlushNotify();                           // 0x007FC470  this = SceneState
void NotifySubsystem();                            // 0x007FC410  this = SceneState
bool InputLockedQuery();                           // 0x006CAF80
s32 BootCheckQuery();                              // 0x0071DAD0
void SceneParamOp(void *self, u32 arg, s32 value);  // 0x00786F30
void ScenePostOp();                                // 0x0078C910  this = [0xEAEE6C]+0x1C
void PlaydataFlush(void *playdata);                 // 0x0069EB90  EAX = playdata
void Sub707380(s32 value);                         // 0x00707380
void Sub7053A0(void *value);                       // 0x007053A0
void Sub711A30();                                  // 0x00711A30  ESI = string object
void Sub713230(u32 a, u32 b);                      // 0x00713230
void Sub7132A0(u32 a, u32 b, u32 c);               // 0x007132A0
void *NodeInit(void *block);                       // 0x007E2A00  EAX = block, returns it
void GlobalRelease1(void *value);                  // 0x00464760
bool CHandleSlotCheck(s32 index, void *table);     // 0x004B69C0  ECX = index, EBX = table
void *CHandleSlotBind(void *owner, CHandle *handle); // 0x004B7890
void CHandleDtor(CHandle *handle);                 // 0x00486450
void Sub8EFBE0(void *owner, void *arg);            // 0x008EFBE0
void Sub8F1390(void *a, void *b, void *c, void *d); // 0x008F1390
void DebugStringMember(void *object, const char *text); // 0x00886730
void DebugStringFlush(void *object);               // 0x00886790
void DebugFlush();                                // 0x00403270
void Sub8494D0(void *object);                      // 0x008494D0
void Sub606C50(void *object);                      // 0x00606C50
void Sub60D900(void *object);                      // 0x0060D900
s32 Sub71D870();                                  // 0x0071D870
void *Sub6088C0(void *object);                     // 0x006088C0  EAX = object
void Sub4BA8F0(void *value);                       // 0x004BA8F0
void Sub6FDCC0(void *object);                      // 0x006FDCC0
void Sub8F0CD0(float value);                       // 0x008F0CD0  ECX = CHandle temp
void Sub5FDF60(void *object);                      // 0x005FDF60
void Sub5FE020(void *object);                      // 0x005FE020
void Sub69FCE0();                                 // 0x0069FCE0
void Sub7FB330(u32 value);                         // 0x007FB330
void Sub4047D0(void *self, void *arg0, u32 arg1, s32 arg2); // 0x004047D0  ECX = string
void Sub849910(u32 a, u32 b, void *string, float f0, float f1, float f2, float f3); // 0x00849910
void Sub607A30(void *out, const char *text);       // 0x00607A30
void Sub404710();                                 // 0x00404710
void Sub6095C0(u32 value);                         // 0x006095C0
void StackCookieCheck();                           // 0x008C68A1  /GS epilogue (ECX = cookie)
void Sub606B20(float a, float b);                  // 0x00606B20
void SetMode3();                                  // 0x007D58B0  ECX = scene state
void SetMode2();                                  // 0x007D5DB0  ECX = scene state
void ClampCounters(void *counterObject);          // 0x005FFE30
void CardEventFlush(void *event);                  // 0x006FD7F0
void FadeObjectUpdate(FadeObject *self, u32 index); // 0x006F7C40
extern u32 g_crc32Table[256];          // 0x00A5C3B0  CRC-32 table (poly 0xEDB88320)
extern int (*g_snprintfFn)(char *, u32, const char *, ...); // 0x009434C4  CRT formatting slot
extern void (*IatWaitHandle)(void *handle, s32 timeout);    // 0x009431C0
extern void (*IatReleaseHandle)(void *handle);              // 0x00943180
extern s32 g_modeRemap98F030[0x26];    // 0x0098F030  [scene mode] -> remapped id (-1 = none)
extern void *g_eaeeb4;                // 0x00EAEEB4  menu state object (+0x20/+0x24)
extern u32 g_eb8f88;                  // 0x00EB8F88  display mode
extern u32 g_eb8f90;                  // 0x00EB8F90
extern u32 g_eb8fa4;                  // 0x00EB8FA4
extern u32 g_eb8fac;                  // 0x00EB8FAC
extern void *g_ec372c;                // 0x00EC372C  subsystem object (+0x08 mode)
extern u32 g_menuParamTableA[];       // 0x00A79B60  menu parameter table, stride 0x10
extern u32 g_menuParamTableB[];       // 0x00A79B68  menu parameter table, stride 0x10
extern u32 g_menuCommonTable[];       // 0x00A79CA0  menu common table, stride 0x04
// ===========================================================================
// cont-chandle3 additions - the four resistant CHandle functions.
// ===========================================================================
// ---------------------------------------------------------------------------
// 0x0078A480 is a clCourseSelectAnimation method (type corpus CONFIRMED:
// RTTI clCourseSelectAnimation, vtable 0x009F97A8, base clMenuAnimationBase
// 0x8C bytes).  It reads the animation state at +0x8C and the panel index at
// +0x90, and updates hash-keyed parameters of the ParameterProducer embedded
// at [m_param_map+0x58] (m_param_map is the base shared pointer at +0x84,
// pointing at a SpriteAnimeParameterMapLocal whose +0x58 is a
// ParameterProducer sub-object, vtable 0x0099C824, 17 slots).
// ---------------------------------------------------------------------------
struct ParameterProducer {
    void *vtbl;                       // +0x00  (17-slot interface)
};
struct ParameterProducerVtable {
    void (*slot0)(void *);
    void (*slot1)(void *);
    void (*slot2)(void *);
    void (*slot3)(void *);
    void (*slot4)(void *);
    s32 (*slot5)(void *self, u32 hash, s32 value);   // +0x14
    s32 (*slot6)(void *self, u32 hash);              // +0x18
};
struct clMenuAnimationBase {
    void *vtable;                     // +0x00  RTTI vtable 0x009DAB14
    float m_time;                     // +0x04
    u8 m_advance_time;                 // +0x08
    u8 pad09[3];                      // +0x09
    u8 localParamMap[0x78];            // +0x0C  embedded SpriteAnimeParameterMapLocal
    void *m_param_map;                // +0x84  shared ptr to SpriteAnimeParameterMapLocal
    void *m_param_map_ctrl;           // +0x88
};
struct clCourseSelectAnimation : clMenuAnimationBase {
    u32 m_state;                      // +0x8C
    u32 m_panel_index;                // +0x90
    u8 m_confirm_flag;                // +0x94
    u8 pad95[1];                      // +0x95
    u8 m_arrow_flag;                  // +0x96
    u8 pad97[1];                      // +0x97
    u32 m_panel_table_index;          // +0x98
};
void RefreshPanelSwitches(clCourseSelectAnimation *self); // 0x0078A480
// ---------------------------------------------------------------------------
// 0x00753310 - CHandle slot picker.  [self+8] is an owned-pointer slot whose
// first word is the provider object; provider slot 8 (+0x20) returns the
// object that owns the flag array at +0xEC / +0xF0.
// ---------------------------------------------------------------------------
struct FlagArrayOwner {
    u8 pad00[0xEC];                   // +0x00
    u32 *flagArray;                   // +0xEC  one bit per CHandle slot
    u32 flagWordBits;                 // +0xF0  bits per mask word (32)
};
struct SlotProvider {
    SlotProviderVtable *vtbl;         // +0x00
    u8 pad04[0x18];                   // +0x04
    s32 levelRaw;                     // +0x1C  level in thousandths
};
struct SlotProviderVtable {
    void (*slot0[8])(void *);
    FlagArrayOwner *(*slot8)(SlotProvider *self);   // +0x20
};
struct CHandleSlotPicker {
    u8 pad00[0x08];                   // +0x00
    SlotProvider **providerRef;       // +0x08  slot holding the provider
    u8 pad0C[0x10];                   // +0x0C
    float pickedLevel;                // +0x1C  last picked level (float)
};
void CHandleVtableInit_00753310(CHandleSlotPicker *self); // 0x00753310
// ---------------------------------------------------------------------------
// 0x00753CA0 - CHandle vtable init driven by a float argument.  this is EBX
// ([ebp+8]); the float arrives at [ebp+0xC] (stdcall, ret 8).
// ---------------------------------------------------------------------------
struct Select5AnimState {
    u8 pad00[0x3C];                   // +0x00
    float field3C;                   // +0x3C  animation value written each step
    void *field40;                    // +0x40  fade object
};
struct CHandleVtableInit2 {
    u32 field04;                      // +0x04  object with a state word at +0x3C
    Select5AnimState *field08;        // +0x08
    u8 pad0C[4];                      // +0x0C
    s32 timer10;                      // +0x10
    s32 timerMin14;                   // +0x14
    s32 timerMax18;                   // +0x18
    u8 started1C;                     // +0x1C
    u8 pad1D[3];                      // +0x1D
    float prevLevel20;                // +0x20  previous animation value
};
// Menu slot at [0x00EC2A08]+0x190+0x40.
struct RenderMenuSlot {
    u8 pad00[0x08];                   // +0x00
    u32 menuIndex;                    // +0x08
    u32 menuMode;                     // +0x0C
};
// [0x00EAEEB4] - menu state object.
struct MenuState {
    u8 pad00[0x20];                   // +0x00
    u32 field20;                      // +0x20
    u32 field24;                      // +0x24
};
// [0x00EC372C] - subsystem object with a mode word at +0x08.
struct Subsystem372C {
    u8 pad00[0x08];                   // +0x00
    u32 field08;                      // +0x08
};
// [0x00EC2A28] race settings -> +0x0C manager -> +0x1C scene state.
struct RaceSettings {
    u8 pad00[0x0C];                   // +0x00
    void *manager0C;                  // +0x0C
};
struct RaceManager {
    u8 pad00[0x1C];                   // +0x00
    SceneState *state1C;              // +0x1C
};
// Vector elements copied into the playdata tables by 0075D4E0.
struct RaceVectorElem {               // stride 0x14
    u32 field00;                      // +0x00
    u32 field04;                      // +0x04
    u32 field08;                      // +0x08
    u32 field0C;                      // +0x0C
    u32 field10;                      // +0x10
};
struct RacePairElem {                 // stride 0x08
    u32 field00;                      // +0x00
    u32 field04;                      // +0x04
};
// Sub-object at SceneState+0x3F8 (0075D4E0).
struct SceneSub3F8 {
    u8 pad00[0x84];                   // +0x00
    float field84;                    // +0x84
    u8 field88;                       // +0x88
    u8 field89;                       // +0x89
};
void CHandleVtableInit_00753CA0(CHandleVtableInit2 *self, float value); // 0x00753CA0
// ---------------------------------------------------------------------------
// 0x0075D4E0 - race-scene CHandle step (thiscall, this in ECX).  The scene
// state [SceneState] reached through [g_raceSettings+0xC]+0x1C and through
// [g_sceneManager]+0x14 is the same object; several offsets are reached
// through the reloaded ECX register and are therefore @delegated, not fields
// of the CHandleStep.
// ---------------------------------------------------------------------------
void CHandleVtableInit_0075D4E0(CHandleStep *self); // 0x0075D4E0
// cont-chandle3 helpers.
s32 CHandleAcquire(CHandle *handle, void *owner);  // 0x008F0790  handle=EAX owner=EDI
s32 CHandleAcquire(CHandle *handle, void *owner, void *arg); // 0x008F0790  3-arg ABI
void Select5Decide(u32 action);                   // 0x00789A50
void Select5Arrows(u32 index);                     // 0x00789F30
void Sub4B7AC0(void *owner, u32 a, u32 b);         // 0x004B7AC0
void Sub4B7D00(void *owner, u32 arg);              // 0x004B7D00
u32 Sub69E4F0(u32 value, u32 flag);                // 0x0069E4F0
s32 Ftol2(double value);                           // 0x008F1A20  __ftol2
bool Sub483E50(void *object);                      // 0x00483E50
void Sub786DF0(void *object, u32 arg);             // 0x00786DF0
s32 Sub7B6520();                                  // 0x007B6520
u32 Sub7FB200();                                  // 0x007FB200
}
